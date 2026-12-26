/** Docstring: RISC-V platform: traps, SBI firmware calls, the 16550 serial
 * line and the Goldfish clock. Every base address comes from the device tree.
 *
 * The only interrupt used is the supervisor timer, which reaches the processor
 * directly; devices are polled on the tick, so the PLIC stays untouched. */
#include "kernel.h"
#include "sched.h"
#include "fdt.h"
#include "arch/hal_io.h"
#include "arch/common/user.h"

#define UART_DATA 0
#define UART_LSR 5
#define UART_LSR_RX_READY 0x01u
#define UART_LSR_TX_EMPTY 0x20u
/** Docstring: Polls before a byte is dropped on a line that never drains. */
#define UART_POLLS 1000000u

#define SBI_EXT_BASE 0x10UL
#define SBI_BASE_PROBE 3UL
#define SBI_EXT_TIME 0x54494D45UL
#define SBI_EXT_RESET 0x53525354UL
#define SBI_RESET_SHUTDOWN 0UL
#define SBI_RESET_COLD 1UL

/** Docstring: Goldfish clock: nanoseconds since 1970; reading the low half
 * latches the high one. */
#define RTC_TIME_LOW 0x0
#define RTC_TIME_HIGH 0x4
#define NS_PER_S 1000000000UL
#define ALIAS_BASE (PORT_ALIAS_GB << 30)
#define ALIAS_BYTES (1UL << 30)

#define REGISTERS 32

static volatile unsigned char *uart;
static unsigned long next_tick;

typedef struct {
    long error;
    long value;
} sbi_result_t;

static sbi_result_t sbi_call(unsigned long extension, unsigned long function, unsigned long arg0) {
    register unsigned long a0 __asm__("a0") = arg0;
    register unsigned long a1 __asm__("a1") = 0;
    register unsigned long a2 __asm__("a2") = 0;
    register unsigned long a6 __asm__("a6") = function;
    register unsigned long a7 __asm__("a7") = extension;
    sbi_result_t r;
    __asm__ volatile("ecall" : "+r"(a0), "+r"(a1) : "r"(a2), "r"(a6), "r"(a7) : "memory");
    r.error = (long)a0;
    r.value = (long)a1;
    return r;
}

static int sbi_has(unsigned long extension) {
    sbi_result_t r = sbi_call(SBI_EXT_BASE, SBI_BASE_PROBE, extension);
    return r.error == 0 && r.value != 0;
}

void port_uart_init(void) {
    unsigned long base, size;
    if (fdt_find_compatible(port_fdt, "ns16550a", 0, 0, &base, &size))
        uart = (volatile unsigned char *)base;
}

void serial_init(void) {
    port_uart_init();
}

void serial_putc(char c) {
    unsigned polls = UART_POLLS;
    if (!uart) return;
    while (!(hal_mmio_read8(uart + UART_LSR) & UART_LSR_TX_EMPTY) && --polls) arch_cpu_relax();
    hal_mmio_write8(uart + UART_DATA, (unsigned char)c);
}

void serial_puts(const char *s) {
    while (*s) serial_putc(*s++);
}

int serial_available(void) {
    return uart && (hal_mmio_read8(uart + UART_LSR) & UART_LSR_RX_READY);
}

int serial_getc(void) {
    return serial_available() ? (int)hal_mmio_read8(uart + UART_DATA) : -1;
}

/** Docstring: Program the next tick one period after the previous deadline,
 * so a late interrupt does not stretch the clock. */
static void timer_rearm(void) {
    unsigned long period = port_tick_period(), now = arch_cycle_counter();
    next_tick += period;
    if ((long)(next_tick - now) <= 0) next_tick = now + period;
    (void)sbi_call(SBI_EXT_TIME, 0, next_tick);
}

int port_tick_start(void) {
    if (!sbi_has(SBI_EXT_TIME)) return 0;
    next_tick = arch_cycle_counter();
    timer_rearm();
    __asm__ volatile("csrs sie, %0" : : "r"((unsigned long)SIE_TIMER));
    arch_irq_enable();
    return 1;
}

static unsigned long trap_cause(void) {
    unsigned long v;
    __asm__ volatile("csrr %0, scause" : "=r"(v));
    return v;
}

static unsigned long trap_value(void) {
    unsigned long v;
    __asm__ volatile("csrr %0, stval" : "=r"(v));
    return v;
}

void port_irq(port_frame_t *f) {
    (void)f;
    if ((trap_cause() & ~SCAUSE_INTERRUPT) != IRQ_TIMER) return;
    timer_rearm();
    port_tick();
}

/** Docstring: Trap taken by the kernel: the tick, or an error. An error on an
 * address of the running program ends the program; any other is fatal. */
void port_kernel_trap(port_frame_t *f) {
    unsigned long cause = trap_cause(), value = trap_value();
    int i;
    if (cause & SCAUSE_INTERRUPT) {
        port_irq(f);
        return;
    }
    if ((cause == CAUSE_PAGE_LOAD || cause == CAUSE_PAGE_STORE) && port_user_owns(value)) {
        kprintf("\nprogram stopped: the kernel could not use its address 0x%lx\n", value);
        port_user_exit(UEXIT_FAULT);
    }
    kprintf("\n" ARCH_NAME ": fatal exception %lu\n", cause);
    kprintf(ARCH_NAME ": pc 0x%lx address 0x%lx ra 0x%lx\n", f->pc, value, PORT_RETURN_ADDRESS(f));
    for (i = 1; i + 2 < REGISTERS + 1; i += 3)
        kprintf(ARCH_NAME ": x%d 0x%lx 0x%lx 0x%lx\n", i, f->x[i], f->x[i + 1], i + 2 < REGISTERS ? f->x[i + 2] : 0UL);
    for (;;) arch_halt();
}

/** Docstring: Trap taken by a program. */
void port_program_trap(port_frame_t *f) {
    unsigned long cause = trap_cause(), value = trap_value();
    if (cause & SCAUSE_INTERRUPT) {
        port_user_irq(f);
        return;
    }
    switch (cause) {
    case CAUSE_ECALL_USER:
        f->pc += 4;
        port_user_call(f);
        return;
    case CAUSE_PAGE_EXEC: port_user_touch(f, cause, value, UPROT_EXEC); return;
    case CAUSE_PAGE_LOAD: port_user_touch(f, cause, value, UPROT_READ); return;
    case CAUSE_PAGE_STORE: port_user_touch(f, cause, value, UPROT_WRITE); return;
    case CAUSE_ILLEGAL:
    case CAUSE_BREAKPOINT: port_user_fault(f, cause, value, UEXIT_ILLEGAL);
    default: port_user_fault(f, cause, value, UEXIT_FAULT);
    }
}

unsigned long port_timer_hz(void) {
    unsigned hz = 0;
    return fdt_first_cell(port_fdt, "timebase-frequency", &hz) ? hz : 0;
}

unsigned long port_rtc_seconds(void) {
    unsigned long base, size, low;
    if (!fdt_find_compatible(port_fdt, "google,goldfish-rtc", 0, 0, &base, &size)) return 0;
    if (base < ALIAS_BYTES) base += ALIAS_BASE;
    low = hal_mmio_read32((const volatile unsigned *)(base + RTC_TIME_LOW));
    return (((unsigned long)hal_mmio_read32((const volatile unsigned *)(base + RTC_TIME_HIGH)) << 32) | low) / NS_PER_S;
}

void port_firmware_stop(int restart) {
    if (sbi_has(SBI_EXT_RESET)) (void)sbi_call(SBI_EXT_RESET, 0, restart ? SBI_RESET_COLD : SBI_RESET_SHUTDOWN);
}

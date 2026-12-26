/** Docstring: AArch64 platform: PL011 serial line, GIC, the generic timer
 * and PSCI. Every base address comes from the device tree. */
#include "kernel.h"
#include "sched.h"
#include "fdt.h"
#include "ktime.h"
#include "arch/hal_io.h"
#include "arch/arm64/regs.h"
#include "arch/common/user.h"

#define UART_DR 0x00
#define UART_FR 0x18
#define UART_FR_RXFE 0x10u
#define UART_FR_TXFF 0x20u
/** Docstring: Polls before a byte is dropped on a line that never drains. */
#define UART_POLLS 1000000u

#define GICD_CTLR 0x000
#define GICD_ISENABLER 0x100
#define GICD_IPRIORITYR 0x400
#define GICC_CTLR 0x00
#define GICC_PMR 0x04
#define GICC_IAR 0x0c
#define GICC_EOIR 0x10
#define GICD_V3_ENABLE_G1NS 0x12u
#define GICR_WAKER 0x0014
#define GICR_WAKER_SLEEP 0x2u
#define GICR_WAKER_ASLEEP 0x4u
/** Docstring: Second 64 KB frame of a redistributor: private interrupts. */
#define GICR_SGI 0x10000
#define GICR_IGROUPR0 (GICR_SGI + 0x080)
#define GICR_ISENABLER0 (GICR_SGI + 0x100)
#define GICR_IPRIORITYR (GICR_SGI + 0x400)
#define GIC_WAKE_TMO_MS 100UL
#define GIC_SPURIOUS 1020u
#define GIC_PRIORITY 0x80u
/** Docstring: Private interrupt of the virtual timer, fixed by the Arm base
 * system architecture. */
#define TIMER_INTID 27u
/** Docstring: Exception class of a data abort taken in the kernel. */
#define EC_DATA_ABORT_EL1 0x25UL
#define EC_SVC 0x15UL
#define EC_INSN_ABORT 0x20UL
#define EC_DATA_ABORT 0x24UL
#define ESR_WNR (1UL << 6)

#define PSCI_SYSTEM_OFF 0x84000008UL
#define PSCI_SYSTEM_RESET 0x84000009UL

/** Docstring: Set by start.S. Exception level the loader entered at: 2 means
 * the kernel owns the hypervisor level and firmware calls go to EL3 (SMC), 1
 * that a hypervisor answers them (HVC). */
unsigned long arm64_entry_level;
static volatile unsigned char *uart;
static volatile unsigned char *gic_dist;
static volatile unsigned char *gic_cpu;

static unsigned rd(volatile unsigned char *base, unsigned off) {
    return hal_mmio_read32((const volatile unsigned *)(base + off));
}

static void wr(volatile unsigned char *base, unsigned off, unsigned v) {
    hal_mmio_write32((volatile unsigned *)(base + off), v);
}

void port_uart_init(void) {
    unsigned long base, size;
    if (fdt_find_compatible(port_fdt, "arm,pl011", 0, 0, &base, &size))
        uart = (volatile unsigned char *)base;
}

void serial_init(void) {
    port_uart_init();
}

void serial_putc(char c) {
    unsigned polls = UART_POLLS;
    if (!uart) return;
    while ((rd(uart, UART_FR) & UART_FR_TXFF) && --polls) arch_cpu_relax();
    wr(uart, UART_DR, (unsigned char)c);
}

void serial_puts(const char *s) {
    while (*s) serial_putc(*s++);
}

int serial_available(void) {
    return uart && !(rd(uart, UART_FR) & UART_FR_RXFE);
}

int serial_getc(void) {
    return serial_available() ? (int)(rd(uart, UART_DR) & 0xFFu) : -1;
}

/** Docstring: Program the next tick one period after the previous deadline,
 * so a late interrupt does not stretch the clock. */
static void timer_rearm(int first) {
    unsigned long period = port_tick_period();
    if (first) {
        __asm__ volatile("msr cntv_tval_el0, %0" : : "r"(period));
        __asm__ volatile("msr cntv_ctl_el0, %0" : : "r"(1UL));
    } else {
        unsigned long next, now = arch_cycle_counter();
        __asm__ volatile("mrs %0, cntv_cval_el0" : "=r"(next));
        next += period;
        if ((long)(next - now) <= 0) next = now + period;
        __asm__ volatile("msr cntv_cval_el0, %0" : : "r"(next));
    }
    __asm__ volatile("isb");
}

/** Docstring: Memory-mapped controller of generation 2 (Cortex-A15, GIC-400). */
static int gic_v2_start(void) {
    unsigned long dist, cpu, size;
    const char *name = "arm,cortex-a15-gic";
    if (!fdt_find_compatible(port_fdt, name, 0, 0, &dist, &size)) {
        name = "arm,gic-400";
        if (!fdt_find_compatible(port_fdt, name, 0, 0, &dist, &size)) return 0;
    }
    if (!fdt_find_compatible(port_fdt, name, 0, 1, &cpu, &size)) return 0;
    gic_dist = (volatile unsigned char *)dist;
    gic_cpu = (volatile unsigned char *)cpu;
    hal_mmio_write8(gic_dist + GICD_IPRIORITYR + TIMER_INTID, GIC_PRIORITY);
    wr(gic_dist, GICD_ISENABLER, 1u << TIMER_INTID);
    wr(gic_dist, GICD_CTLR, 1);
    wr(gic_cpu, GICC_PMR, 0xFF);
    wr(gic_cpu, GICC_CTLR, 1);
    return 1;
}

/** Docstring: Generation 3: the first redistributor belongs to the boot CPU
 * and the CPU interface is a set of system registers (ICC_*_EL1). */
static int gic_v3_start(void) {
    unsigned long dist, redist, size, deadline;
    volatile unsigned char *r;
    if (!fdt_find_compatible(port_fdt, "arm,gic-v3", 0, 0, &dist, &size) ||
        !fdt_find_compatible(port_fdt, "arm,gic-v3", 0, 1, &redist, &size)) return 0;
    gic_dist = (volatile unsigned char *)dist;
    r = (volatile unsigned char *)redist;
    wr(gic_dist, GICD_CTLR, GICD_V3_ENABLE_G1NS);
    wr(r, GICR_WAKER, rd(r, GICR_WAKER) & ~GICR_WAKER_SLEEP);
    deadline = ktime_ms() + GIC_WAKE_TMO_MS;
    while (rd(r, GICR_WAKER) & GICR_WAKER_ASLEEP)
        if ((long)(ktime_ms() - deadline) >= 0) return 0;
    wr(r, GICR_IGROUPR0, rd(r, GICR_IGROUPR0) | (1u << TIMER_INTID));
    hal_mmio_write8(r + GICR_IPRIORITYR + TIMER_INTID, GIC_PRIORITY);
    wr(r, GICR_ISENABLER0, 1u << TIMER_INTID);
    __asm__ volatile("msr S3_0_C12_C12_5, %0\n\tisb" : : "r"(1UL));
    __asm__ volatile("msr S3_0_C4_C6_0, %0" : : "r"(0xFFUL));
    __asm__ volatile("msr S3_0_C12_C12_7, %0\n\tisb" : : "r"(1UL));
    return 1;
}

int port_tick_start(void) {
    if (!gic_v2_start() && !gic_v3_start()) return 0;
    timer_rearm(1);
    arch_irq_enable();
    return 1;
}

void port_irq(port_frame_t *f) {
    unsigned long iar;
    unsigned id;
    (void)f;
    if (gic_cpu) iar = rd(gic_cpu, GICC_IAR);
    else __asm__ volatile("mrs %0, S3_0_C12_C12_0" : "=r"(iar));
    id = (unsigned)iar & 0x3FFu;
    if (id >= GIC_SPURIOUS) return;
    if (id == TIMER_INTID) {
        timer_rearm(0);
        port_tick();
    }
    if (gic_cpu) wr(gic_cpu, GICC_EOIR, (unsigned)iar);
    else __asm__ volatile("msr S3_0_C12_C12_1, %0" : : "r"(iar));
}

/** Docstring: Fatal exception: report on the serial line and stop. */
void port_fault(port_frame_t *f, unsigned long esr, unsigned long far) {
    int i;
    arch_irq_disable();
    if (((esr >> 26) & 0x3FUL) == EC_DATA_ABORT_EL1 && port_user_owns(far)) {
        kprintf("\nprogram stopped: the kernel could not use its address 0x%lx\n", far);
        port_user_exit(UEXIT_FAULT);
    }
    kprintf("\narm64: fatal exception class 0x%lx esr 0x%lx\n", (esr >> 26) & 0x3FUL, esr);
    kprintf("arm64: pc 0x%lx address 0x%lx lr 0x%lx\n", f->pc, far, PORT_RETURN_ADDRESS(f));
    for (i = 0; i < 30; i += 3)
        kprintf("arm64: x%d 0x%lx 0x%lx 0x%lx\n", i, f->x[i], f->x[i + 1], f->x[i + 2]);
    for (;;) arch_halt();
}

/** Docstring: System call, first touch of a page, or an error. */
void port_user_sync(port_frame_t *f, unsigned long esr, unsigned long far) {
    unsigned long ec = (esr >> 26) & 0x3FUL;
    if (ec == EC_SVC) port_user_call(f);
    else if (ec == EC_INSN_ABORT) port_user_touch(f, ec, far, UPROT_EXEC);
    else if (ec == EC_DATA_ABORT) port_user_touch(f, ec, far, (esr & ESR_WNR) ? UPROT_WRITE : UPROT_READ);
    else port_user_fault(f, ec, far, UEXIT_ILLEGAL);
}

unsigned long port_timer_hz(void) {
    unsigned long hz;
    __asm__ volatile("mrs %0, cntfrq_el0" : "=r"(hz));
    return hz;
}

void port_firmware_stop(int restart) {
    register unsigned long x0 __asm__("x0") = restart ? PSCI_SYSTEM_RESET : PSCI_SYSTEM_OFF;
    if (arm64_entry_level == 2)
        __asm__ volatile("smc #0" : "+r"(x0) : : "x1", "x2", "x3", "memory");
    else
        __asm__ volatile("hvc #0" : "+r"(x0) : : "x1", "x2", "x3", "memory");
}

/** Docstring: Seconds since 1970 from the PL031 clock, 0 without one. */
unsigned long port_rtc_seconds(void) {
    unsigned long base, size;
    if (!fdt_find_compatible(port_fdt, "arm,pl031", 0, 0, &base, &size)) return 0;
    return hal_mmio_read32((const volatile unsigned *)base);
}

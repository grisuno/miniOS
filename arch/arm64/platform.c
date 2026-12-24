/** Docstring: AArch64 platform: memory map, PL011 serial line, GICv2, the
 * generic timer and PSCI. Every base address comes from the device tree. */
#include "kernel.h"
#include "rtc.h"
#include "sched.h"
#include "fdt.h"
#include "ktime.h"
#include "arch/hal_io.h"
#include "arch/arm64/regs.h"
#include "arch/arm64/user.h"

#define GB (1UL << 30)
#define MB2 (2UL << 20)
#define TABLE_ENTRIES 512
/** Docstring: Gigabytes the identity map covers (39-bit addresses). */
#define MAP_GB 512UL

#define PTE_BLOCK 0x1UL
#define PTE_TABLE 0x3UL
#define PTE_ATTR(i) ((unsigned long)(i) << 2)
#define PTE_RO (2UL << 6)
#define PTE_INNER_SHARED (3UL << 8)
#define PTE_ACCESSED (1UL << 10)
#define PTE_NOEXEC (3UL << 53)
#define PTE_NORMAL (PTE_ATTR(ATTR_NORMAL) | PTE_INNER_SHARED | PTE_ACCESSED)
#define PTE_DEVICE (PTE_ATTR(ATTR_DEVICE) | PTE_ACCESSED | PTE_NOEXEC)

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
#define TICK_HZ 100UL
/** Docstring: Exception class of a data abort taken in the kernel. */
#define EC_DATA_ABORT_EL1 0x25UL

extern char arm64_text_end[], arm64_image_start[];

const void *arm64_fdt;
unsigned long arm64_entry_level;
volatile char arm64_text_cells[ARCH_TEXT_CELLS * 2];
static unsigned long ram_start;
static unsigned long ram_end;
static unsigned long l1_table[TABLE_ENTRIES] __attribute__((aligned(4096)));
static unsigned long l2_kernel[TABLE_ENTRIES] __attribute__((aligned(4096)));
static volatile unsigned char *uart;
static volatile unsigned char *gic_dist;
static volatile unsigned char *gic_cpu;
static unsigned long timer_hz;
static unsigned long timer_start;

unsigned long arch_ram_top(void) {
    return ram_end;
}

unsigned long arm64_ram_bytes(void) {
    return ram_end - ram_start;
}

int arm64_memory_init(const void *fdt) {
    unsigned long base = 0, size = 0, here = (unsigned long)arm64_image_start;
    unsigned long g, i;
    unsigned bank;
    int found = 0;
    for (g = 0; g < MAP_GB; g++) l1_table[g] = (g * GB) | PTE_DEVICE | PTE_BLOCK;
    for (bank = 0; fdt_find_memory(fdt, bank, &base, &size); bank++) {
        unsigned long end = base + size;
        if (end < base || end > MAP_GB * GB) continue;
        for (g = base / GB; g * GB < end; g++)
            l1_table[g] = (g * GB) | PTE_NORMAL | PTE_NOEXEC | PTE_BLOCK;
        if (here >= base && here < end) {
            ram_start = base;
            ram_end = end;
            found = 1;
        }
    }
    if (!found) return 0;
    g = here / GB;
    for (i = 0; i < TABLE_ENTRIES; i++) {
        unsigned long pa = g * GB + i * MB2;
        int code = pa >= here && pa < (unsigned long)arm64_text_end;
        l2_kernel[i] = pa | PTE_NORMAL | PTE_BLOCK | (code ? PTE_RO : PTE_NOEXEC);
    }
    l1_table[g] = (unsigned long)l2_kernel | PTE_TABLE;
    arm64_user_tables(l1_table);
    arm64_mmu_on((unsigned long)l1_table);
    return 1;
}

static unsigned rd(volatile unsigned char *base, unsigned off) {
    return hal_mmio_read32((const volatile unsigned *)(base + off));
}

static void wr(volatile unsigned char *base, unsigned off, unsigned v) {
    hal_mmio_write32((volatile unsigned *)(base + off), v);
}

void arm64_uart_init(void) {
    unsigned long base, size;
    if (fdt_find_compatible(arm64_fdt, "arm,pl011", 0, 0, &base, &size))
        uart = (volatile unsigned char *)base;
}

void serial_init(void) {
    arm64_uart_init();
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
    unsigned long period = timer_hz / TICK_HZ;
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
    if (!fdt_find_compatible(arm64_fdt, name, 0, 0, &dist, &size)) {
        name = "arm,gic-400";
        if (!fdt_find_compatible(arm64_fdt, name, 0, 0, &dist, &size)) return 0;
    }
    if (!fdt_find_compatible(arm64_fdt, name, 0, 1, &cpu, &size)) return 0;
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
    if (!fdt_find_compatible(arm64_fdt, "arm,gic-v3", 0, 0, &dist, &size) ||
        !fdt_find_compatible(arm64_fdt, "arm,gic-v3", 0, 1, &redist, &size)) return 0;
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

int arm64_tick_start(void) {
    if (!gic_v2_start() && !gic_v3_start()) return 0;
    (void)ktime_ms();
    timer_rearm(1);
    arch_irq_enable();
    return 1;
}

void arm64_irq(arm64_frame_t *f) {
    unsigned long iar;
    unsigned id;
    (void)f;
    if (gic_cpu) iar = rd(gic_cpu, GICC_IAR);
    else __asm__ volatile("mrs %0, S3_0_C12_C12_0" : "=r"(iar));
    id = (unsigned)iar & 0x3FFu;
    if (id >= GIC_SPURIOUS) return;
    if (id == TIMER_INTID) {
        timer_rearm(0);
        sys_ticks++;
        arm64_input_poll();
    }
    if (gic_cpu) wr(gic_cpu, GICC_EOIR, (unsigned)iar);
    else __asm__ volatile("msr S3_0_C12_C12_1, %0" : : "r"(iar));
}

/** Docstring: Fatal exception: report on the serial line and stop. */
void arm64_fault(arm64_frame_t *f, unsigned long esr, unsigned long far) {
    int i;
    arch_irq_disable();
    if (((esr >> 26) & 0x3FUL) == EC_DATA_ABORT_EL1 && arm64_user_owns(far)) {
        kprintf("\nprogram stopped: the kernel could not use its address 0x%lx\n", far);
        arm64_user_exit(UEXIT_FAULT);
    }
    kprintf("\narm64: fatal exception class 0x%lx esr 0x%lx\n", (esr >> 26) & 0x3FUL, esr);
    kprintf("arm64: pc 0x%lx address 0x%lx lr 0x%lx\n", f->elr, far, f->x[30]);
    for (i = 0; i < 30; i += 3)
        kprintf("arm64: x%d 0x%lx 0x%lx 0x%lx\n", i, f->x[i], f->x[i + 1], f->x[i + 2]);
    for (;;) arch_halt();
}

static void ktime_init(void) {
    __asm__ volatile("mrs %0, cntfrq_el0" : "=r"(timer_hz));
    if (timer_hz < 1000UL) timer_hz = 1000UL;
    timer_start = arch_cycle_counter();
}

unsigned long ktime_ms(void) {
    if (!timer_hz) ktime_init();
    return (arch_cycle_counter() - timer_start) / (timer_hz / 1000UL);
}

unsigned long ktime_us(void) {
    if (!timer_hz) ktime_init();
    return ktime_us_from_delta(arch_cycle_counter() - timer_start, timer_hz / 1000UL);
}

void arm64_psci(unsigned long function) {
    register unsigned long x0 __asm__("x0") = function;
    if (arm64_entry_level == 2)
        __asm__ volatile("smc #0" : "+r"(x0) : : "x1", "x2", "x3", "memory");
    else
        __asm__ volatile("hvc #0" : "+r"(x0) : : "x1", "x2", "x3", "memory");
}

/** Docstring: Seconds since 1970 from the PL031 clock, 0 without one. */
static unsigned long rtc_seconds(void) {
    unsigned long base, size;
    if (!fdt_find_compatible(arm64_fdt, "arm,pl031", 0, 0, &base, &size)) return 0;
    return hal_mmio_read32((const volatile unsigned *)base);
}

int rtc_read_tod(int *hour, int *min, int *sec) {
    unsigned long t = rtc_seconds();
    if (!t || !hour || !min || !sec) return 0;
    *hour = (int)(t / 3600UL % 24UL);
    *min = (int)(t / 60UL % 60UL);
    *sec = (int)(t % 60UL);
    return 1;
}

int rtc_read_date(int *year, int *mon, int *day) {
    unsigned long t = rtc_seconds();
    if (!t || !year || !mon || !day) return 0;
    rtc_civil_from_days((long)(t / 86400UL), year, mon, day);
    return 1;
}

unsigned long wall_us_now(void) {
    static unsigned long boot_seconds;
    if (!boot_seconds) boot_seconds = rtc_seconds() - ktime_ms() / 1000UL;
    return boot_seconds * 1000000UL + ktime_us();
}

void platform_poweroff(void) {
    arm64_psci(PSCI_SYSTEM_OFF);
    for (;;) arch_halt();
}

void platform_reboot(void) {
    arm64_psci(PSCI_SYSTEM_RESET);
    for (;;) arch_halt();
}

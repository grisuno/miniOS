/** Docstring: ACPI platform glue (contract in headers/acpi_hw.h).
 *
 * Locates the RSDP, feeds the pure parser (kernel/acpi.c) a view of
 * physical memory, keeps the result for the rest of the boot, and drives
 * the two actions real hardware needs ACPI for: S5 soft-off and the FADT
 * reset register. Every port write is gated on the parsed tables, every
 * wait is bounded by a named budget on ktime_ms, and every action that
 * returns has failed and says so; the caller owns the fallback. */

#include "kernel.h"
#include "bootdefs.h"
#include "acpi.h"
#include "acpi_hw.h"

/** Docstring: Physical addresses below this are reachable through the boot
 * identity map (PDPT slot 0); anything above goes through a device window. */
#define ACPI_IDENTITY_LIMIT    ((unsigned long)PT_PD_ENTRIES * PT_PD_PAGE_BYTES)
#define ACPI_PAGE_MASK         0xFFFUL
#define ACPI_WINDOW_BYTES      ((unsigned long)PT_PD_PAGE_BYTES - 0x1000UL)
#define ACPI_MAX_WINDOWS       4u
#define ACPI_ENABLE_WAIT_MS    300ul
#define ACPI_SLEEP_WAIT_MS     1000ul
#define ACPI_RESET_WAIT_MS     500ul
#define ACPI_PORT_MAX          0xFFFFull

#define PCI_RESET_PORT         0xCF9u
#define PCI_RESET_SOFT         0x02u
#define PCI_RESET_HARD         0x06u
#define KBC_STATUS_PORT        0x64u
#define KBC_STATUS_IBF         0x02u
#define KBC_CMD_PULSE_RESET    0xFEu
#define KBC_DRAIN_SPINS        100000u
#define QEMU_PM1A_CNT_PORT     0x604u
#define QEMU_SLP_EN_S5         0x2000u

/** Docstring: One cached device window onto firmware memory above the
 * identity limit. Windows are permanent (kmm_map_device has no unmap), so a
 * pointer the view handed out stays valid. */
typedef struct {
    unsigned long phys;
    unsigned long virt;
} acpi_window_t;

static acpi_info_t acpi_state;
static acpi_window_t acpi_windows[ACPI_MAX_WINDOWS];
static unsigned acpi_window_count;
static const char *acpi_source = "none";

/** Docstring: acpi_view_fn for the kernel: identity map below the limit, a
 * cached uncached device window above it, 0 for a range neither covers. */
static const void *acpi_kernel_view(uint64_t phys, uint32_t len, void *ctx) {
    unsigned long base;
    unsigned i;
    (void)ctx;
    if (len == 0 || phys > (uint64_t)-1 - len) return 0;
    if (phys + len <= ACPI_IDENTITY_LIMIT)
        return (const void *)(unsigned long)phys;
    for (i = 0; i < acpi_window_count; i++) {
        if (phys >= acpi_windows[i].phys &&
            phys + len <= acpi_windows[i].phys + ACPI_WINDOW_BYTES)
            return (const void *)(acpi_windows[i].virt +
                                  (unsigned long)(phys - acpi_windows[i].phys));
    }
    if (acpi_window_count >= ACPI_MAX_WINDOWS) return 0;
    base = (unsigned long)phys & ~ACPI_PAGE_MASK;
    if (phys + len > base + ACPI_WINDOW_BYTES) return 0;
    {
        unsigned long virt = kmm_map_device(base, ACPI_WINDOW_BYTES);
        if (!virt) return 0;
        acpi_windows[acpi_window_count].phys = base;
        acpi_windows[acpi_window_count].virt = virt;
        acpi_window_count++;
        return (const void *)(virt + (unsigned long)(phys - base));
    }
}

/** Docstring: Scan [start, end) of low memory for an RSDP; returns its
 * physical address or 0. */
static unsigned long acpi_scan_low(unsigned long start, unsigned long end) {
    long off;
    if (end <= start) return 0;
    off = acpi_rsdp_scan((const void *)start, (uint32_t)(end - start));
    return off < 0 ? 0 : start + (unsigned long)off;
}

/** Docstring: The RSDP candidate in search order: UEFI handoff, the first
 * KB of the EBDA, the BIOS ROM window. Each candidate is validated by the
 * parser, so the handoff is only a hint. */
static unsigned long acpi_locate_rsdp(void) {
    unsigned long ebda;
    unsigned long p;
    if (*(volatile unsigned *)(unsigned long)BOOT_RSDP_MAGIC_ADDR == BOOT_RSDP_MAGIC) {
        p = *(volatile unsigned long *)(unsigned long)BOOT_RSDP_ADDR;
        if (p && acpi_parse(p, acpi_kernel_view, 0, &acpi_state)) {
            acpi_source = "uefi";
            return p;
        }
    }
    ebda = (unsigned long)(*(volatile unsigned short *)(unsigned long)BIOS_EBDA_SEG_ADDR)
           << BIOS_EBDA_SEG_SHIFT;
    if (ebda >= BIOS_EBDA_MIN && ebda + BIOS_EBDA_SCAN_BYTES <= BIOS_EBDA_MAX) {
        p = acpi_scan_low(ebda, ebda + BIOS_EBDA_SCAN_BYTES);
        if (p && acpi_parse(p, acpi_kernel_view, 0, &acpi_state)) {
            acpi_source = "ebda";
            return p;
        }
    }
    p = acpi_scan_low(BIOS_ROM_SCAN_START, BIOS_ROM_SCAN_END);
    if (p && acpi_parse(p, acpi_kernel_view, 0, &acpi_state)) {
        acpi_source = "bios";
        return p;
    }
    return 0;
}

int acpi_init(void) {
    const acpi_info_t *a = &acpi_state;
    if (!acpi_locate_rsdp()) {
        acpi_state.valid = 0;
        kprintf("acpi: no RSDP found, legacy platform defaults\n");
        return 0;
    }
    kprintf("acpi: rev %u oem %s via %s, %u tables, %u CPUs, %u IOAPICs, S5 %s\n",
            (unsigned)a->revision, a->oem, acpi_source, a->table_count,
            a->cpu_count, a->ioapic_count, a->have_s5 ? "ok" : "none");
    return 1;
}

const acpi_info_t *acpi_platform(void) {
    return acpi_state.valid ? &acpi_state : 0;
}

/** Docstring: Spin until `ms` milliseconds of ktime have passed. */
static void acpi_wait_ms(unsigned long ms) {
    unsigned long end = ktime_ms() + ms;
    while ((long)(ktime_ms() - end) < 0) __asm__ volatile("pause");
}

/** Docstring: Switch the chipset from legacy to ACPI mode through the SMI
 * command port when SCI_EN is clear. Returns 1 once SCI_EN reads back set
 * (or no handshake exists because the platform is already in ACPI mode). */
static int acpi_enter_acpi_mode(const acpi_info_t *a) {
    unsigned long end;
    unsigned short port = (unsigned short)a->pm1a_cnt;
    if (inw(port) & ACPI_PM1_SCI_EN) return 1;
    if (a->smi_cmd == 0 || a->acpi_enable == 0 || a->smi_cmd > ACPI_PORT_MAX) return 1;
    outb((unsigned short)a->smi_cmd, a->acpi_enable);
    end = ktime_ms() + ACPI_ENABLE_WAIT_MS;
    while ((long)(ktime_ms() - end) < 0) {
        if (inw(port) & ACPI_PM1_SCI_EN) return 1;
        __asm__ volatile("pause");
    }
    return 0;
}

/** Docstring: Write SLP_TYP then SLP_TYP|SLP_EN to one PM1 control block,
 * preserving the other bits. */
static void acpi_pm1_sleep(unsigned port, unsigned typ) {
    unsigned short v = acpi_pm1_sleep_value(inw((unsigned short)port), (uint8_t)typ);
    outw((unsigned short)port, v);
    outw((unsigned short)port, (unsigned short)(v | ACPI_PM1_SLP_EN));
}

int acpi_poweroff(void) {
    const acpi_info_t *a = acpi_platform();
    if (!a || !a->have_fadt || !a->have_s5) return 0;
    if (a->pm1a_cnt == 0 || a->pm1a_cnt > ACPI_PORT_MAX || a->pm1b_cnt > ACPI_PORT_MAX)
        return 0;
    if (!acpi_enter_acpi_mode(a)) kprintf("acpi: SCI_EN did not latch, trying S5 anyway\n");
    kprintf("acpi: S5 via PM1a 0x%x SLP_TYP %u\n", a->pm1a_cnt, (unsigned)a->slp_typa);
    __asm__ volatile("cli");
    acpi_pm1_sleep(a->pm1a_cnt, a->slp_typa);
    if (a->pm1b_cnt) acpi_pm1_sleep(a->pm1b_cnt, a->slp_typb);
    acpi_wait_ms(ACPI_SLEEP_WAIT_MS);
    return 0;
}

int acpi_reset(void) {
    const acpi_info_t *a = acpi_platform();
    if (!a || !a->reset_supported) return 0;
    if (a->reset_space == ACPI_GAS_SPACE_IO && a->reset_addr <= ACPI_PORT_MAX) {
        kprintf("acpi: reset via io 0x%lx\n", (unsigned long)a->reset_addr);
        outb((unsigned short)a->reset_addr, a->reset_value);
    } else if (a->reset_space == ACPI_GAS_SPACE_MEMORY &&
               a->reset_addr && a->reset_addr < ACPI_IDENTITY_LIMIT) {
        kprintf("acpi: reset via mem 0x%lx\n", (unsigned long)a->reset_addr);
        *(volatile unsigned char *)(unsigned long)a->reset_addr = a->reset_value;
    } else {
        return 0;
    }
    acpi_wait_ms(ACPI_RESET_WAIT_MS);
    return 0;
}

void platform_poweroff(void) {
    acpi_poweroff();
    kprintf("poweroff: legacy QEMU PM port 0x%x\n", QEMU_PM1A_CNT_PORT);
    __asm__ volatile("cli");
    outw(QEMU_PM1A_CNT_PORT, QEMU_SLP_EN_S5);
    for (;;) __asm__ volatile("hlt");
}

void platform_reboot(void) {
    unsigned i;
    acpi_reset();
    kprintf("reboot: legacy reset chain\n");
    __asm__ volatile("cli");
    outb(PCI_RESET_PORT, PCI_RESET_SOFT);
    outb(PCI_RESET_PORT, PCI_RESET_HARD);
    acpi_wait_ms(ACPI_RESET_WAIT_MS);
    for (i = 0; i < KBC_DRAIN_SPINS && (inb(KBC_STATUS_PORT) & KBC_STATUS_IBF); i++)
        __asm__ volatile("pause");
    outb(KBC_STATUS_PORT, KBC_CMD_PULSE_RESET);
    acpi_wait_ms(ACPI_RESET_WAIT_MS);
    {
        struct __attribute__((packed)) { unsigned short limit; unsigned long base; } null_idt = { 0, 0 };
        __asm__ volatile("lidt %0; int3" :: "m"(null_idt));
    }
    for (;;) __asm__ volatile("hlt");
}

/** Docstring: Print the parsed platform description (shell `acpi`). */
void acpi_report(void) {
    const acpi_info_t *a = acpi_platform();
    unsigned i;
    if (!a) {
        vga_puts("acpi: absent (no valid RSDP)\n");
        return;
    }
    kprintf("acpi: rev %u oem %s via %s root %s@0x%lx tables=%u rejected=%u dropped=%u\n",
            (unsigned)a->revision, a->oem, acpi_source,
            a->root_is_xsdt ? "XSDT" : "RSDT", (unsigned long)a->root_phys,
            a->table_count, a->rejected, a->dropped);
    vga_puts("acpi: tables");
    for (i = 0; i < a->table_count; i++) kprintf(" %s", a->sigs[i]);
    vga_puts("\n");
    kprintf("acpi: madt=%d lapic=0x%lx cpus=%u offline=%u ioapics=%u isos=%u pcat=%d\n",
            a->have_madt, (unsigned long)a->lapic_addr, a->cpu_count,
            a->cpu_offline, a->ioapic_count, a->iso_count,
            (a->madt_flags & ACPI_MADT_FLAG_PCAT_COMPAT) ? 1 : 0);
    for (i = 0; i < a->cpu_count; i++)
        kprintf("acpi:   cpu apic=%u uid=%u\n", a->cpus[i].apic_id, a->cpus[i].acpi_uid);
    for (i = 0; i < a->ioapic_count; i++)
        kprintf("acpi:   ioapic id=%u addr=0x%x gsi=%u\n", (unsigned)a->ioapics[i].id,
                a->ioapics[i].addr, a->ioapics[i].gsi_base);
    for (i = 0; i < a->iso_count; i++)
        kprintf("acpi:   iso irq%u->gsi%u flags=0x%x\n", (unsigned)a->isos[i].source,
                a->isos[i].gsi, (unsigned)a->isos[i].flags);
    kprintf("acpi: fadt=%d pm1a_cnt=0x%x pm1b_cnt=0x%x smi=0x%x enable=0x%x 8042=%d\n",
            a->have_fadt, a->pm1a_cnt, a->pm1b_cnt, a->smi_cmd,
            (unsigned)a->acpi_enable, (a->boot_arch & ACPI_BOOT_ARCH_8042) ? 1 : 0);
    if (a->have_s5)
        kprintf("acpi: s5 slp_typa=%u slp_typb=%u\n", (unsigned)a->slp_typa,
                (unsigned)a->slp_typb);
    else
        vga_puts("acpi: s5 none\n");
    if (a->reset_supported)
        kprintf("acpi: reset %s 0x%lx value 0x%x\n",
                a->reset_space == ACPI_GAS_SPACE_IO ? "io" : "mem",
                (unsigned long)a->reset_addr, (unsigned)a->reset_value);
    else
        vga_puts("acpi: reset none\n");
}

/** Docstring: Boot memory map of a device-tree machine: every gigabyte is
 * mapped at its own address, RAM as memory without execute permission, the
 * rest as devices. The kernel's own gigabyte is split in 2 MB blocks so that
 * its code is executable and read-only. */
#include "kernel.h"
#include "fdt.h"
#include "arch/machine.h"
#include "arch/common/user.h"

#define GB (1UL << 30)
#define MB2 (2UL << 20)
#define TABLE_ENTRIES 512UL

extern char port_text_end[], port_image_start[];

const void *port_fdt;
volatile char port_text_cells[ARCH_TEXT_CELLS * 2];
static unsigned long ram_start;
static unsigned long ram_end;
static unsigned long l1_table[TABLE_ENTRIES] __attribute__((aligned(4096)));
static unsigned long l2_kernel[TABLE_ENTRIES] __attribute__((aligned(4096)));

unsigned long arch_ram_top(void) {
    return ram_end;
}

unsigned long port_ram_bytes(void) {
    return ram_end - ram_start;
}

int port_memory_init(const void *fdt) {
    unsigned long base = 0, size = 0, here = (unsigned long)port_image_start;
    unsigned long g, i;
    unsigned bank;
    int found = 0;
    for (g = 0; g < PORT_MAP_GB; g++) l1_table[g] = pte_kernel_device(g * GB);
#ifdef PORT_ALIAS_GB
    l1_table[PORT_ALIAS_GB] = pte_kernel_device(0);
#endif
    for (bank = 0; fdt_find_memory(fdt, bank, &base, &size); bank++) {
        unsigned long end = base + size;
        if (end < base || end > PORT_MAP_GB * GB) continue;
        for (g = base / GB; g * GB < end; g++) l1_table[g] = pte_kernel_data(g * GB);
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
        int code = pa >= here && pa < (unsigned long)port_text_end;
        l2_kernel[i] = code ? pte_kernel_code(pa) : pte_kernel_data(pa);
    }
    l1_table[g] = pte_table(l2_kernel);
    port_user_tables(l1_table);
    port_mmu_on((unsigned long)l1_table);
    return 1;
}

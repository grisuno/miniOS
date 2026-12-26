/** Docstring: Boot sequence of a device-tree machine: the counterpart of kmain
 * in kernel.c.
 *
 * Brings the shared kernel up: console, heap, display, block layer, MiniFS, VFS, settings, desktop and shell.
 */
#include "kernel.h"
#include "sched.h"
#include "fdt.h"
#include "minifs.h"
#include "net.h"
#include "net/net_config.h"
#include "pcache.h"
#include "block.h"
#include "settings.h"
#include "settings_model.h"
#include "tty.h"
#include "vga_fb.h"
#include "arch/common/port.h"
#include "arch/common/user.h"

#define DISPLAY_W 1280
#define DISPLAY_H 800

/** Docstring: Packed data files, embedded by ramdisk.S. */
extern char port_ramdisk[];

/** Docstring: The device tree, moved out of memory the heap will hand out. */
static unsigned char fdt_copy[FDT_MAX_BYTES] __attribute__((aligned(8)));

static void console_echo(int c) {
    vga_putc((char)c);
}

static void stop(const char *why) {
    serial_puts(why);
    for (;;) arch_halt();
}

void port_main(const void *fdt) {
    int inputs;
    unsigned fdt_bytes = fdt_check(fdt);
    if (!fdt_bytes || fdt_bytes > sizeof(fdt_copy)) stop("");
    kmemcpy(fdt_copy, fdt, fdt_bytes);
    fdt = fdt_copy;
    port_fdt = fdt;
    port_uart_init();
    if (!port_memory_init(fdt)) stop(ARCH_NAME ": no usable memory in the device tree\n");
    cpus[0].self = &cpus[0];
    port_percpu_set(&cpus[0]);
    port_tasks_init();
    vga_clear();
    tty_init(&console_tty, console_echo);
    kallocator_init();
    vga_fb_term_ring_init();
    vga_puts("MiniOS Kernel v0.3 (" ARCH_NAME ")\n====================\n");
    ramdisk_init();
    ramdisk_setup_from(port_ramdisk, (unsigned)ramdisk_image_size());
    if (port_display_init(DISPLAY_W, DISPLAY_H))
        kprintf("fb: %dx%d pitch %d bpp %d base 0x%lx\n", fb_width, fb_height, fb_pitch,
                fb_bpp, fb_phys_base);
    else
        kprintf("fb: no display, serial console only\n");
    kprintf("memory: %lu MB, heap %lu MB\n", port_ram_bytes() >> 20, kheap_size >> 20);
    block_init();
    pcache_init();
    minifs_init();
    if (block_disk_sectors() != 0 && minifs_mount() < 0)
        kprintf("minifs: no filesystem found on disk\n");
    vfs_register_builtins();
    net_init();
    inputs = port_input_init();
    kprintf("input: %d virtio devices\n", inputs);
    if (!port_tick_start()) kprintf("timer: no supported interrupt controller, no tick\n");
    else kprintf("timer: 100 Hz\n");
    settings_init();
    if (fb_bpp == 32) vga_fb_init();
    net_config_update(1);
    shell_run();
}

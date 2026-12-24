/** Docstring: bochs_vbe.c - mode setting for the emulated display.
 *
 * QEMU (std, cirrus-less virtio-vga), Bochs and VirtualBox expose the DISPI
 * registers: an index port and a data port that change the linear
 * framebuffer's geometry without any firmware. A real graphics card does not
 * answer the identifier read, and keeps the mode its firmware left. */
#include "drivers/bochs_vbe.h"
#include "arch/hal_io.h"

#define DISPI_INDEX_PORT   0x1CE
#define DISPI_DATA_PORT    0x1CF
#define DISPI_REG_ID       0
#define DISPI_REG_XRES     1
#define DISPI_REG_YRES     2
#define DISPI_REG_BPP      3
#define DISPI_REG_ENABLE   4
#define DISPI_REG_VIRT_W   6
#define DISPI_ID_BASE      0xB0C0
#define DISPI_ID_MASK      0xFFF0
#define DISPI_OFF          0x00
#define DISPI_ON_LINEAR    0x41
#define DISPI_BPP          32

static void dispi_write(unsigned short reg, unsigned short v) {
    hal_outw(DISPI_INDEX_PORT, reg);
    hal_outw(DISPI_DATA_PORT, v);
}

static unsigned short dispi_read(unsigned short reg) {
    hal_outw(DISPI_INDEX_PORT, reg);
    return hal_inw(DISPI_DATA_PORT);
}

int bochs_vbe_present(void) {
    return (dispi_read(DISPI_REG_ID) & DISPI_ID_MASK) == DISPI_ID_BASE;
}

/** Docstring: Program one geometry and read it back. */
static int dispi_try(unsigned short w, unsigned short h, unsigned short bpp) {
    dispi_write(DISPI_REG_ENABLE, DISPI_OFF);
    dispi_write(DISPI_REG_XRES, w);
    dispi_write(DISPI_REG_YRES, h);
    dispi_write(DISPI_REG_BPP, bpp);
    dispi_write(DISPI_REG_ENABLE, DISPI_ON_LINEAR);
    return dispi_read(DISPI_REG_XRES) == w && dispi_read(DISPI_REG_YRES) == h &&
           dispi_read(DISPI_REG_BPP) == bpp && dispi_read(DISPI_REG_VIRT_W) == w;
}

int bochs_vbe_set(int w, int h, int *pitch) {
    unsigned short old_w, old_h, old_bpp;
    if (!bochs_vbe_present()) return -1;
    old_w = dispi_read(DISPI_REG_XRES);
    old_h = dispi_read(DISPI_REG_YRES);
    old_bpp = dispi_read(DISPI_REG_BPP);
    if (!dispi_try((unsigned short)w, (unsigned short)h, DISPI_BPP)) {
        dispi_try(old_w, old_h, old_bpp);
        return -1;
    }
    *pitch = w * (DISPI_BPP / 8);
    return 0;
}

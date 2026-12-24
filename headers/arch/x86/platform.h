/** Docstring: PC platform services behind architecture-neutral names.
 *
 * Text cursor and palette of the VGA, memory size from the CMOS, and bulk
 * copies through the string engine. Included by kernel.h after port_io.h.
 */
#ifndef ARCH_X86_PLATFORM_H
#define ARCH_X86_PLATFORM_H

/** Docstring: Name reported by minifetch and uname. */
#define ARCH_NAME "x86_64"

#include "arch/x86/port_io.h"
#include "arch/x86/boot/bootdefs.h"

/** Docstring: VGA text buffer. */
#define ARCH_TEXT_BASE ((volatile char *)0xB8000)
/** Docstring: Kernel heap window. */
#define ARCH_HEAP_BASE MINIOS_HEAP_BASE

#define VGA_CRTC_INDEX 0x3D4
#define VGA_CRTC_DATA 0x3D5
#define VGA_CRTC_CURSOR_START 0x0A
#define VGA_CRTC_CURSOR_HI 0x0E
#define VGA_CRTC_CURSOR_LO 0x0F
#define VGA_CRTC_CURSOR_OFF 0x20
#define VGA_DAC_READ_INDEX 0x3C7
#define VGA_DAC_WRITE_INDEX 0x3C8
#define VGA_DAC_DATA 0x3C9
#define VGA_DAC_BYTES 768

/** Docstring: Move the hardware text cursor to a cell offset. */
static inline void arch_text_cursor_move(unsigned short pos) {
    outb(VGA_CRTC_INDEX, VGA_CRTC_CURSOR_LO);
    outb(VGA_CRTC_DATA, (unsigned char)(pos & 0xFF));
    outb(VGA_CRTC_INDEX, VGA_CRTC_CURSOR_HI);
    outb(VGA_CRTC_DATA, (unsigned char)(pos >> 8));
}

/** Docstring: Show or hide the hardware text cursor. */
static inline void arch_text_cursor_show(int on) {
    unsigned char v;
    outb(VGA_CRTC_INDEX, VGA_CRTC_CURSOR_START);
    v = inb(VGA_CRTC_DATA);
    v = on ? (unsigned char)(v & ~VGA_CRTC_CURSOR_OFF) : (unsigned char)(v | VGA_CRTC_CURSOR_OFF);
    outb(VGA_CRTC_DATA, v);
}

/** Docstring: Read the 256-entry DAC palette, three bytes per entry. */
static inline void arch_palette_read(unsigned char pal[VGA_DAC_BYTES]) {
    int i;
    outb(VGA_DAC_READ_INDEX, 0);
    for (i = 0; i < VGA_DAC_BYTES; i++) pal[i] = inb(VGA_DAC_DATA);
}

/** Docstring: Load count DAC entries from first on; 8-bit RGB triples are
 * reduced to the six bits the DAC holds. */
static inline void arch_palette_write(int first, const unsigned char *rgb, int count) {
    int i;
    outb(VGA_DAC_WRITE_INDEX, (unsigned char)first);
    for (i = 0; i < count * 3; i++) outb(VGA_DAC_DATA, (unsigned char)(rgb[i] >> 2));
}

/** Docstring: End of installed RAM from the CMOS extended-memory count (the
 * identity map covers the first gigabyte). 0 when the firmware left the count
 * empty. */
static inline unsigned long arch_ram_top(void) {
    unsigned long units;
    outb(CMOS_INDEX_PORT, CMOS_REG_EXTMEM_LO);
    units = inb(CMOS_DATA_PORT);
    outb(CMOS_INDEX_PORT, CMOS_REG_EXTMEM_HI);
    units |= (unsigned long)inb(CMOS_DATA_PORT) << 8;
    if (units == 0) return 0;
    return CMOS_EXTMEM_BASE + units * CMOS_EXTMEM_UNIT;
}

/** Docstring: Copy n bytes between areas that do not overlap: quadwords
 * first, an eighth of the iterations, which is what matters under an emulator
 * that runs every string iteration as its own step, then the byte tail. */
static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n) {
    unsigned long q = n >> 3;
    unsigned long t = n & 7UL;
    __asm__ volatile("cld; rep movsq" : "+D"(dst), "+S"(src), "+c"(q) : : "memory");
    __asm__ volatile("rep movsb" : "+D"(dst), "+S"(src), "+c"(t) : : "memory");
}

/** Docstring: Store q copies of a 64-bit pattern; returns the end. */
static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q) {
    __asm__ volatile("cld; rep stosq" : "+D"(dst), "+c"(q) : "a"(pat) : "memory");
    return dst;
}

#endif

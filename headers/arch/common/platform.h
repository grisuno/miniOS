/** Docstring: Platform services every device-tree port shares.
 *
 * There is no text-mode adapter: the text console draws into a plain memory
 * buffer that nothing displays, and the serial line plus the framebuffer
 * terminal show the output. Memory size comes from the device tree.
 */
#ifndef ARCH_COMMON_PLATFORM_H
#define ARCH_COMMON_PLATFORM_H

#define ARCH_TEXT_CELLS (80 * 25)

/** Docstring: Off-screen stand-in for the text-mode buffer (arch/common/memory.c). */
extern volatile char port_text_cells[ARCH_TEXT_CELLS * 2];
#define ARCH_TEXT_BASE port_text_cells

/** Docstring: First byte past the kernel image, from the linker script. */
extern char port_heap_start[];
#define ARCH_HEAP_BASE ((unsigned long)port_heap_start)

/** Docstring: End of the RAM bank the kernel runs in (arch/common/memory.c). */
unsigned long arch_ram_top(void);

static inline void arch_text_cursor_move(unsigned short pos) {
    (void)pos;
}

static inline void arch_text_cursor_show(int on) {
    (void)on;
}

/** Docstring: No indexed display mode exists: report a grey ramp. */
static inline void arch_palette_read(unsigned char pal[768]) {
    int i;
    for (i = 0; i < 768; i++) pal[i] = (unsigned char)(i / 3);
}

/** Docstring: No indexed display mode: nothing to load. */
static inline void arch_palette_write(int first, const unsigned char *rgb, int count) {
    (void)first;
    (void)rgb;
    (void)count;
}

/** Docstring: Store q copies of a 64-bit pattern; returns the end. Works
 * at any alignment, fastest at eight bytes. */
static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q) {
    if ((unsigned long)dst & 3UL) {
        volatile unsigned char *b = (volatile unsigned char *)dst;
        unsigned i;
        while (q--)
            for (i = 0; i < 64; i += 8) *b++ = (unsigned char)(pat >> i);
        return (void *)b;
    } else if ((unsigned long)dst & 7UL) {
        volatile unsigned *w = (volatile unsigned *)dst;
        while (q--) {
            *w++ = (unsigned)pat;
            *w++ = (unsigned)(pat >> 32);
        }
        return (void *)w;
    } else {
        volatile unsigned long *p = (volatile unsigned long *)dst;
        while (q--) *p++ = pat;
        return (void *)p;
    }
}

#endif

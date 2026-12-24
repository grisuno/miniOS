/** Docstring: AArch64 platform services behind architecture-neutral names.
 *
 * There is no text-mode adapter: the text console draws into a plain memory
 * buffer that nothing displays, and the serial line plus the framebuffer
 * terminal show the output. Memory size comes from the device tree.
 */
#ifndef ARCH_ARM64_PLATFORM_H
#define ARCH_ARM64_PLATFORM_H

/** Docstring: Name reported by minifetch and uname. */
#define ARCH_NAME "arm64"

#define ARCH_TEXT_CELLS (80 * 25)

/** Docstring: Off-screen stand-in for the text-mode buffer (platform.c). */
extern volatile char arm64_text_cells[ARCH_TEXT_CELLS * 2];
#define ARCH_TEXT_BASE arm64_text_cells

/** Docstring: First byte past the kernel image, from the linker script. */
extern char arm64_heap_start[];
#define ARCH_HEAP_BASE ((unsigned long)arm64_heap_start)

/** Docstring: End of the RAM bank the kernel runs in (platform.c). */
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

/** Docstring: Copy n bytes between areas that do not overlap, 16 at a time
 * when both are aligned: the display memory accepts any size, but the kernel
 * is built for strict alignment. */
static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    if ((((unsigned long)d | (unsigned long)s) & 7UL) == 0) {
        while (n >= 16) {
            unsigned long a, b;
            __asm__ volatile("ldp %0, %1, [%2], #16\n\tstp %0, %1, [%3], #16"
                             : "=&r"(a), "=&r"(b), "+r"(s), "+r"(d) : : "memory");
            n -= 16;
        }
    } else if ((((unsigned long)d | (unsigned long)s) & 3UL) == 0) {
        while (n >= 4) {
            *(volatile unsigned *)d = *(const volatile unsigned *)s;
            d += 4;
            s += 4;
            n -= 4;
        }
    }
    while (n--) *(volatile unsigned char *)d++ = *(const volatile unsigned char *)s++;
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

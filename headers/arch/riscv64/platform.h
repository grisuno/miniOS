/** Docstring: RISC-V platform services behind architecture-neutral names. */
#ifndef ARCH_RISCV64_PLATFORM_H
#define ARCH_RISCV64_PLATFORM_H

#include "arch/common/platform.h"

/** Docstring: Name reported by minifetch and uname. */
#define ARCH_NAME "riscv64"

/** Docstring: Copy n bytes between areas that do not overlap, 32 at a time
 * when both are aligned: the kernel is built for strict alignment. */
static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    if ((((unsigned long)d | (unsigned long)s) & 7UL) == 0) {
        while (n >= 32) {
            volatile unsigned long *w = (volatile unsigned long *)d;
            const volatile unsigned long *r = (const volatile unsigned long *)s;
            unsigned long a = r[0], b = r[1], c = r[2], e = r[3];
            w[0] = a;
            w[1] = b;
            w[2] = c;
            w[3] = e;
            d += 32;
            s += 32;
            n -= 32;
        }
    }
    if ((((unsigned long)d | (unsigned long)s) & 3UL) == 0) {
        while (n >= 4) {
            *(volatile unsigned *)d = *(const volatile unsigned *)s;
            d += 4;
            s += 4;
            n -= 4;
        }
    }
    while (n--) *(volatile unsigned char *)d++ = *(const volatile unsigned char *)s++;
}

#endif

/** Docstring: AArch64 platform services behind architecture-neutral names. */
#ifndef ARCH_ARM64_PLATFORM_H
#define ARCH_ARM64_PLATFORM_H

#include "arch/common/platform.h"

/** Docstring: Name reported by minifetch and uname. */
#define ARCH_NAME "arm64"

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

#endif

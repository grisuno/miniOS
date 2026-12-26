/** Docstring: Native MiniOS system calls (progs/minios_abi.h) from a ring-3
 * or EL0 program, on any architecture.
 *
 * x86-64 uses the numbers as they are. On arm64 and riscv64 Linux gives 200-291 another
 * meaning, so the kernel takes the native ones shifted by
 * MINIOS_PORT_CALL_BASE. The result is the kernel's own: negative Linux errno
 * values on failure, errno untouched.
 */
#ifndef MINIOS_CALL_H
#define MINIOS_CALL_H

#include "minios_abi.h"

#if defined(__x86_64__)
static inline long minios_call5(long nr, long a, long b, long c, long d, long e) {
    long ret;
    __asm__ volatile("mov %5, %%r10\n\tmov %6, %%r8\n\tsyscall"
                     : "=a"(ret) : "a"(nr), "D"(a), "S"(b), "d"(c), "r"(d), "r"(e)
                     : "rcx", "r8", "r10", "r11", "memory");
    return ret;
}
#elif defined(__aarch64__)
static inline long minios_call5(long nr, long a, long b, long c, long d, long e) {
    long ret;
    __asm__ volatile("mov x8, %1\n\tmov x0, %2\n\tmov x1, %3\n\tmov x2, %4\n\tmov x3, %5\n\t"
                     "mov x4, %6\n\tsvc #0\n\tmov %0, x0"
                     : "=r"(ret)
                     : "r"(MINIOS_PORT_CALL_BASE + nr), "r"(a), "r"(b), "r"(c), "r"(d), "r"(e)
                     : "x0", "x1", "x2", "x3", "x4", "x8", "memory");
    return ret;
}
#elif defined(__riscv) && __riscv_xlen == 64
static inline long minios_call5(long nr, long a, long b, long c, long d, long e) {
    long ret;
    __asm__ volatile("mv a7, %1\n\tmv a0, %2\n\tmv a1, %3\n\tmv a2, %4\n\tmv a3, %5\n\t"
                     "mv a4, %6\n\tecall\n\tmv %0, a0"
                     : "=r"(ret)
                     : "r"(MINIOS_PORT_CALL_BASE + nr), "r"(a), "r"(b), "r"(c), "r"(d), "r"(e)
                     : "a0", "a1", "a2", "a3", "a4", "a7", "memory");
    return ret;
}
#else
#error "no native system call sequence for this architecture"
#endif

#define minios_call0(nr) minios_call5((nr), 0, 0, 0, 0, 0)
#define minios_call1(nr, a) minios_call5((nr), (long)(a), 0, 0, 0, 0)
#define minios_call2(nr, a, b) minios_call5((nr), (long)(a), (long)(b), 0, 0, 0)
#define minios_call3(nr, a, b, c) minios_call5((nr), (long)(a), (long)(b), (long)(c), 0, 0)
#define minios_call4(nr, a, b, c, d) minios_call5((nr), (long)(a), (long)(b), (long)(c), (long)(d), 0)

#endif

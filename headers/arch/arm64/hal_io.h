/** Docstring: AArch64 device access: register loads and stores plus barriers.
 *
 * There is no port space. The byte accessors exist because the keyboard layer
 * also serves sources that are not a PS/2 controller; a port read answers
 * zero, which every status register reads as "nothing pending".
 */
#ifndef ARCH_ARM64_HAL_IO_H
#define ARCH_ARM64_HAL_IO_H

#include "drivers/ps2_regs.h"
#include "arch/mmio.h"

/** Docstring: Orders prior stores before later stores, memory and device. */
static inline void hal_mmio_wmb(void) {
    __asm__ volatile("dsb st" ::: "memory");
}

/** Docstring: Orders prior loads before later accesses. */
static inline void hal_mmio_rmb(void) {
    __asm__ volatile("dsb ld" ::: "memory");
}

/** Docstring: Orders every prior access before later ones. */
static inline void hal_mmio_mb(void) {
    __asm__ volatile("dsb sy" ::: "memory");
}

static inline void hal_outb(unsigned short port, unsigned char val) {
    (void)port;
    (void)val;
}

static inline unsigned char hal_inb(unsigned short port) {
    (void)port;
    return 0;
}

#endif

/** Docstring: AArch64 device access: register loads and stores plus barriers. */
#ifndef ARCH_ARM64_HAL_IO_H
#define ARCH_ARM64_HAL_IO_H

#include "drivers/ps2_regs.h"
#include "arch/mmio.h"
#include "arch/common/no_ports.h"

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

#endif

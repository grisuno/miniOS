/** Docstring: RISC-V device access: register loads and stores plus fences that
 * order memory and device accesses. */
#ifndef ARCH_RISCV64_HAL_IO_H
#define ARCH_RISCV64_HAL_IO_H

#include "drivers/ps2_regs.h"
#include "arch/mmio.h"
#include "arch/common/no_ports.h"

/** Docstring: Orders prior stores before later stores, memory and device. */
static inline void hal_mmio_wmb(void) {
    __asm__ volatile("fence ow, ow" ::: "memory");
}

/** Docstring: Orders prior loads before later accesses. */
static inline void hal_mmio_rmb(void) {
    __asm__ volatile("fence ir, iorw" ::: "memory");
}

/** Docstring: Orders every prior access before later ones. */
static inline void hal_mmio_mb(void) {
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

#endif

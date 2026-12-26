/** Docstring: Device register access of the architecture being compiled. */
#ifndef ARCH_HAL_IO_H
#define ARCH_HAL_IO_H

#if defined(__aarch64__)
#include "arch/arm64/hal_io.h"
#elif defined(__riscv)
#include "arch/riscv64/hal_io.h"
#else
#include "arch/x86/hal_io.h"
#endif

#endif

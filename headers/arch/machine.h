/** Docstring: What the device-tree ports (arch/common) need to know about the
 * processor being compiled: registers a program enters the kernel with, page
 * table entries and cache maintenance. docs/spec/portability.md. */
#ifndef ARCH_MACHINE_H
#define ARCH_MACHINE_H

#if defined(__aarch64__)
#include "arch/arm64/machine.h"
#elif defined(__riscv)
#include "arch/riscv64/machine.h"
#else
#error "this processor has no device-tree port"
#endif

#endif

/** Docstring: Platform services of the architecture being compiled: text
 * cursor, palette, installed memory, bulk copies and the heap window. */
#ifndef ARCH_PLATFORM_H
#define ARCH_PLATFORM_H

#if defined(__aarch64__)
#include "arch/arm64/platform.h"
#elif defined(__riscv)
#include "arch/riscv64/platform.h"
#else
#include "arch/x86/platform.h"
#endif

#endif

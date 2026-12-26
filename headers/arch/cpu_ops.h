/** Docstring: CPU primitives of the architecture being compiled.
 *
 * The one place that maps the neutral names (arch_cpu_relax, arch_irq_save,
 * ...) to a port. Neutral headers include this file, never a port directly.
 */
#ifndef ARCH_CPU_OPS_H
#define ARCH_CPU_OPS_H

#if defined(__aarch64__)
#include "arch/arm64/cpu_ops.h"
#elif defined(__riscv)
#include "arch/riscv64/cpu_ops.h"
#else
#include "arch/x86/cpu_ops.h"
#endif

#endif

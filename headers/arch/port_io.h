/** Docstring: Port I/O of the architecture being compiled.
 *
 * Only x86 has a port space. Elsewhere this header declares nothing, so a
 * driver that talks to ports fails to compile instead of failing to work.
 */
#ifndef ARCH_PORT_IO_H
#define ARCH_PORT_IO_H

#if !defined(__aarch64__) && !defined(__riscv)
#include "arch/x86/port_io.h"
#endif

#endif

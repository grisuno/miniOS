# Subsystem: arch

## headers/arch/cpu_ops.h
- Doc: Docstring: CPU primitives of the architecture being compiled.
- Layer: utility
- Language: h
- Symbols:
  - `ARCH_CPU_OPS_H` (macro, line 7) `#define ARCH_CPU_OPS_H`
- Depends on: `headers/arch/arm64/cpu_ops.h`, `headers/arch/riscv64/cpu_ops.h`, `headers/arch/x86/cpu_ops.h`
- Imported by: `headers/spinlock.h`, `kernel/cvm_host.c`

## headers/arch/hal_io.h
- Doc: Docstring: Device register access of the architecture being compiled.
- Layer: utility
- Language: h
- Symbols:
  - `ARCH_HAL_IO_H` (macro, line 3) `#define ARCH_HAL_IO_H`
- Depends on: `headers/arch/arm64/hal_io.h`, `headers/arch/riscv64/hal_io.h`, `headers/arch/x86/hal_io.h`
- Imported by: `arch/arm64/platform.c`, `arch/common/devices.c`, `arch/riscv64/platform.c`, `arch/x86/bochs_vbe.c`, `drivers/ahci.c`, `drivers/intel_nic.c`, `drivers/kbd.c`, `drivers/nvme.c`, `drivers/usbhid.c`, `drivers/virtio_mmio.c`, `drivers/xhci.c`, `kernel/syscalls_desktop.c`

## headers/arch/machine.h
- Doc: Docstring: What the device-tree ports (arch/common) need to know about the
- Layer: utility
- Language: h
- Symbols:
  - `ARCH_MACHINE_H` (macro, line 5) `#define ARCH_MACHINE_H`
- Depends on: `headers/arch/arm64/machine.h`, `headers/arch/riscv64/machine.h`
- Imported by: `arch/common/memory.c`, `arch/common/port.h`, `arch/common/user.c`

## headers/arch/mmio.h
- Doc: Docstring: Device register load and store, the same on every architecture.
- Layer: utility
- Language: h
- Symbols:
  - `hal_mmio_read32` (function, line 10) `static inline unsigned hal_mmio_read32(const volatile unsigned *addr)`
  - `hal_mmio_write32` (function, line 15) `static inline void hal_mmio_write32(volatile unsigned *addr, unsigned val)`
  - `hal_mmio_read64` (function, line 20) `static inline unsigned long long hal_mmio_read64(const volatile unsigned long long *addr)`
  - `hal_mmio_write64` (function, line 25) `static inline void hal_mmio_write64(volatile unsigned long long *addr,
                          ...`
  - `hal_mmio_read16` (function, line 31) `static inline unsigned short hal_mmio_read16(const volatile unsigned short *addr)`
  - `hal_mmio_write16` (function, line 36) `static inline void hal_mmio_write16(volatile unsigned short *addr,
                              ...`
  - `hal_mmio_read8` (function, line 42) `static inline unsigned char hal_mmio_read8(const volatile unsigned char *addr)`
  - `hal_mmio_write8` (function, line 47) `static inline void hal_mmio_write8(volatile unsigned char *addr,
                                ...`
  - `ARCH_MMIO_H` (macro, line 7) `#define ARCH_MMIO_H`
- Imported by: `headers/arch/arm64/hal_io.h`, `headers/arch/riscv64/hal_io.h`, `headers/arch/x86/hal_io.h`

## headers/arch/platform.h
- Doc: Docstring: Platform services of the architecture being compiled: text cursor, palette, installed...
- Layer: utility
- Language: h
- Symbols:
  - `ARCH_PLATFORM_H` (macro, line 4) `#define ARCH_PLATFORM_H`
- Depends on: `headers/arch/arm64/platform.h`, `headers/arch/riscv64/platform.h`, `headers/arch/x86/platform.h`
- Imported by: `headers/kernel.h`

## headers/arch/port_io.h
- Doc: Docstring: Port I/O of the architecture being compiled.
- Layer: utility
- Language: h
- Symbols:
  - `ARCH_PORT_IO_H` (macro, line 7) `#define ARCH_PORT_IO_H`
- Depends on: `headers/arch/x86/port_io.h`
- Imported by: `headers/kernel.h`

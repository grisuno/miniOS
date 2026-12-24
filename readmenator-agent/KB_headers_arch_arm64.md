# Subsystem: headers_arch_arm64

## headers/arch/arm64/cpu_ops.h
- Doc: Docstring: AArch64 CPU primitives behind architecture-neutral names.
- Layer: utility
- Language: h
- Symbols:
  - `arch_cpu_relax` (function, line 10) `static inline void arch_cpu_relax(void)`
  - `arch_irq_save` (function, line 19) `static inline unsigned long arch_irq_save(void)`
  - `arch_irq_restore` (function, line 26) `static inline void arch_irq_restore(unsigned long flags)`
  - `arch_irq_disable` (function, line 31) `static inline void arch_irq_disable(void)`
  - `arch_irq_enable` (function, line 36) `static inline void arch_irq_enable(void)`
  - `arch_percpu_self` (function, line 41) `static inline unsigned long arch_percpu_self(void)`
  - `arch_cycle_counter` (function, line 48) `static inline unsigned long arch_cycle_counter(void)`
  - `arch_halt` (function, line 55) `static inline void arch_halt(void)`
  - `arch_stack_pointer` (function, line 60) `static inline unsigned long arch_stack_pointer(void)`
  - `arch_program_counter` (function, line 67) `static inline unsigned long arch_program_counter(void)`
  - `arch_cpu_nop` (function, line 74) `static inline void arch_cpu_nop(void)`
  - `arch_wait` (function, line 16) `void arch_wait(void);`
  - `ARCH_ARM64_CPU_OPS_H` (macro, line 7) `#define ARCH_ARM64_CPU_OPS_H`
- Imported by: `headers/arch/cpu_ops.h`

## headers/arch/arm64/hal_io.h
- Doc: Docstring: AArch64 device access: register loads and stores plus barriers.
- Layer: utility
- Language: h
- Symbols:
  - `hal_mmio_wmb` (function, line 14) `static inline void hal_mmio_wmb(void)`
  - `hal_mmio_rmb` (function, line 19) `static inline void hal_mmio_rmb(void)`
  - `hal_mmio_mb` (function, line 24) `static inline void hal_mmio_mb(void)`
  - `hal_outb` (function, line 28) `static inline void hal_outb(unsigned short port, unsigned char val)`
  - `hal_inb` (function, line 33) `static inline unsigned char hal_inb(unsigned short port)`
  - `ARCH_ARM64_HAL_IO_H` (macro, line 8) `#define ARCH_ARM64_HAL_IO_H`
- Depends on: `headers/arch/mmio.h`, `headers/drivers/ps2_regs.h`
- Imported by: `headers/arch/hal_io.h`

## headers/arch/arm64/platform.h
- Doc: Docstring: AArch64 platform services behind architecture-neutral names.
- Layer: utility
- Language: h
- Symbols:
  - `arch_text_cursor_move` (function, line 26) `static inline void arch_text_cursor_move(unsigned short pos)`
  - `arch_text_cursor_show` (function, line 30) `static inline void arch_text_cursor_show(int on)`
  - `arch_palette_read` (function, line 35) `static inline void arch_palette_read(unsigned char pal[768])`
  - `arch_palette_write` (function, line 41) `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)`
  - `arch_copy_bytes` (function, line 50) `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)`
  - `arch_fill_quads` (function, line 73) `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)`
  - `arch_ram_top` (function, line 24) `unsigned long arch_ram_top(void);`
  - `arm64_text_cells` (variable, line 16) `extern volatile char arm64_text_cells[ARCH_TEXT_CELLS * 2];`
  - `arm64_heap_start` (variable, line 20) `extern char arm64_heap_start[];`
  - `ARCH_ARM64_PLATFORM_H` (macro, line 8) `#define ARCH_ARM64_PLATFORM_H`
  - `ARCH_NAME` (macro, line 11) `#define ARCH_NAME`
  - `ARCH_TEXT_CELLS` (macro, line 13) `#define ARCH_TEXT_CELLS`
  - `ARCH_TEXT_BASE` (macro, line 17) `#define ARCH_TEXT_BASE`
  - `ARCH_HEAP_BASE` (macro, line 21) `#define ARCH_HEAP_BASE`
- Imported by: `headers/arch/platform.h`

## headers/arch/arm64/regs.h
- Doc: Docstring: AArch64 system-register values shared by assembly and C.
- Layer: utility
- Language: h
- Symbols:
  - `ARCH_ARM64_REGS_H` (macro, line 3) `#define ARCH_ARM64_REGS_H`
  - `ARM64_TEXT_OFFSET` (macro, line 7) `#define ARM64_TEXT_OFFSET`
  - `ARM64_IMAGE_FLAGS` (macro, line 8) `#define ARM64_IMAGE_FLAGS`
  - `ARM64_IMAGE_MAGIC` (macro, line 9) `#define ARM64_IMAGE_MAGIC`
  - `HCR_RW` (macro, line 11) `#define HCR_RW`
  - `SPSR_EL1H_MASKED` (macro, line 12) `#define SPSR_EL1H_MASKED`
  - `CPACR_FP_ON` (macro, line 15) `#define CPACR_FP_ON`
  - `SCTLR_EL1_RES1` (macro, line 16) `#define SCTLR_EL1_RES1`
  - `SCTLR_EL1_MMU` (macro, line 18) `#define SCTLR_EL1_MMU`
  - `SCTLR_EL1_EL0` (macro, line 21) `#define SCTLR_EL1_EL0`
  - `SCTLR_EL1_ON` (macro, line 22) `#define SCTLR_EL1_ON`
  - `SCTLR_EL1_A` (macro, line 23) `#define SCTLR_EL1_A`
  - `MAIR_VALUE` (macro, line 26) `#define MAIR_VALUE`
  - `ATTR_DEVICE` (macro, line 27) `#define ATTR_DEVICE`
  - `ATTR_NORMAL` (macro, line 28) `#define ATTR_NORMAL`
  - `TCR_T0SZ` (macro, line 32) `#define TCR_T0SZ`
  - `TCR_VALUE` (macro, line 33) `#define TCR_VALUE`
  - `ICC_SRE_ON` (macro, line 36) `#define ICC_SRE_ON`
  - `ARM64_FRAME_BYTES` (macro, line 39) `#define ARM64_FRAME_BYTES`
  - `ARM64_FP_BYTES` (macro, line 41) `#define ARM64_FP_BYTES`
  - `ARM64_USER_BYTES` (macro, line 43) `#define ARM64_USER_BYTES`
  - `ARM64_SWITCH_BYTES` (macro, line 46) `#define ARM64_SWITCH_BYTES`
  - `ARM64_SWITCH_LR` (macro, line 47) `#define ARM64_SWITCH_LR`
- Imported by: `arch/arm64/clone.c`, `arch/arm64/platform.c`, `arch/arm64/start.S`, `arch/arm64/task.c`, `arch/arm64/user.c`

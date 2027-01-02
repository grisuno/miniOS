# Subsystem: x86

## headers/arch/x86/cpu_ops.h
- Doc: Docstring: x86 CPU primitives behind architecture-neutral names.
- Layer: utility
- Language: h
- Symbols:
  - `header` (function, line 5) `* this header (tools/check_arch_coupling.py). A port supplies
 * headers/arch/<arch>/cpu_ops.h wi...`
  - `arch_wait` (function, line 22) `static inline void arch_wait(void)`
  - `arch_irq_save` (function, line 27) `static inline unsigned long arch_irq_save(void)`
  - `arch_irq_restore` (function, line 34) `static inline void arch_irq_restore(unsigned long flags)`
  - `arch_irq_disable` (function, line 39) `static inline void arch_irq_disable(void)`
  - `arch_irq_enable` (function, line 44) `static inline void arch_irq_enable(void)`
  - `arch_irq_enable_halt` (function, line 50) `static inline void arch_irq_enable_halt(void)`
  - `arch_percpu_self` (function, line 56) `static inline unsigned long arch_percpu_self(void)`
  - `arch_cycle_counter` (function, line 63) `static inline unsigned long arch_cycle_counter(void)`
  - `arch_halt` (function, line 70) `static inline void arch_halt(void)`
  - `arch_stack_pointer` (function, line 75) `static inline unsigned long arch_stack_pointer(void)`
  - `arch_fpu_save` (function, line 82) `static inline void arch_fpu_save(void *area)`
  - `arch_fpu_restore` (function, line 87) `static inline void arch_fpu_restore(const void *area)`
  - `arch_program_counter` (function, line 92) `static inline unsigned long arch_program_counter(void)`
  - `arch_cpu_nop` (function, line 99) `static inline void arch_cpu_nop(void)`
  - `ARCH_X86_CPU_OPS_H` (macro, line 13) `#define ARCH_X86_CPU_OPS_H`
- Imported by: `headers/arch/cpu_ops.h`

## headers/arch/x86/cpu_setup.h
- Doc: per-CPU control-register setup shared by the BSP (kmain)
- Layer: infrastructure
- Language: h
- Symbols:
  - `cpu_enable_write_combining` (function, line 31) `static inline void cpu_enable_write_combining(void)`
  - `cpu_enable_caches` (function, line 43) `static inline void cpu_enable_caches(void)`
  - `ARCH_X86_CPU_SETUP_H` (macro, line 10) `#define ARCH_X86_CPU_SETUP_H`
- Depends on: `headers/arch/x86/boot/bootdefs.h`
- Imported by: `kernel.c`, `smp.c`

## headers/arch/x86/hal_io.h
- Doc: Docstring: x86 port I/O hardware abstraction contract.
- Layer: utility
- Language: h
- Symbols:
  - `hal_inl` (function, line 58) `static inline unsigned hal_inl(unsigned short port)`
  - `hal_mmio_wmb` (function, line 65) `static inline void hal_mmio_wmb(void)`
  - `hal_mmio_rmb` (function, line 70) `static inline void hal_mmio_rmb(void)`
  - `hal_mmio_mb` (function, line 75) `static inline void hal_mmio_mb(void)`
  - `hal_outb` (function, line 93) `static inline void hal_outb(unsigned short port, unsigned char val)`
  - `hal_inb` (function, line 100) `static inline unsigned char hal_inb(unsigned short port)`
  - `hal_outw` (function, line 106) `static inline void hal_outw(unsigned short port, unsigned short val)`
  - `hal_inw` (function, line 113) `static inline unsigned short hal_inw(unsigned short port)`
  - `hal_lapic_eoi` (function, line 119) `static inline void hal_lapic_eoi(void)`
  - `hal_pic_eoi` (function, line 124) `static inline void hal_pic_eoi(int irq)`
  - `hal_outb` (function, line 134) `static inline void hal_outb(unsigned short port, unsigned char val)`
  - `hal_inb` (function, line 139) `static inline unsigned char hal_inb(unsigned short port)`
  - `hal_outw` (function, line 146) `static inline void hal_outw(unsigned short port, unsigned short val)`
  - `hal_inw` (function, line 151) `static inline unsigned short hal_inw(unsigned short port)`
  - `hal_lapic_eoi` (function, line 158) `static inline void hal_lapic_eoi(void)`
  - `hal_pic_eoi` (function, line 163) `static inline void hal_pic_eoi(int irq)`
  - `hal_io_stub_writes` (variable, line 82) `extern unsigned hal_io_stub_writes;`
  - `hal_io_stub_last_port` (variable, line 84) `extern unsigned hal_io_stub_last_port;`
  - `hal_io_stub_last_val` (variable, line 86) `extern unsigned hal_io_stub_last_val;`
  - `hal_io_stub_lapic_eois` (variable, line 88) `extern unsigned hal_io_stub_lapic_eois;`
  - `hal_io_stub_read_val` (variable, line 90) `extern unsigned char hal_io_stub_read_val;`
  - `HAL_IO_H` (macro, line 13) `#define HAL_IO_H`
  - `HAL_PIC1_CMD` (macro, line 19) `#define HAL_PIC1_CMD`
  - `HAL_PIC1_DATA` (macro, line 21) `#define HAL_PIC1_DATA`
  - `HAL_PIC2_CMD` (macro, line 23) `#define HAL_PIC2_CMD`
  - `HAL_PIC2_DATA` (macro, line 25) `#define HAL_PIC2_DATA`
  - `HAL_PIC_EOI` (macro, line 27) `#define HAL_PIC_EOI`
  - `HAL_PIT_CMD` (macro, line 30) `#define HAL_PIT_CMD`
  - `HAL_PIT_CH0` (macro, line 32) `#define HAL_PIT_CH0`
  - `HAL_LAPIC_EOI_ADDR` (macro, line 35) `#define HAL_LAPIC_EOI_ADDR`
- Depends on: `headers/arch/mmio.h`, `headers/drivers/ps2_regs.h`
- Imported by: `drivers/ide.c`, `drivers/mouse.c`, `headers/arch/hal_io.h`, `kernel/sched.c`, `kernel/syscalls.c`, `tests/test_hal_io.c`

## headers/arch/x86/mmu_ops.h
- Doc: Docstring: x86 MMU primitives behind architecture-neutral names.
- Layer: utility
- Language: h
- Symbols:
  - `arch_mmu_root` (function, line 14) `static inline unsigned long arch_mmu_root(void)`
  - `arch_mmu_set_root` (function, line 21) `static inline void arch_mmu_set_root(unsigned long root)`
  - `arch_tlb_flush_page` (function, line 26) `static inline void arch_tlb_flush_page(unsigned long va)`
  - `arch_tlb_flush_all` (function, line 31) `static inline void arch_tlb_flush_all(void)`
  - `arch_mem_fence` (function, line 36) `static inline void arch_mem_fence(void)`
  - `ARCH_X86_MMU_OPS_H` (macro, line 11) `#define ARCH_X86_MMU_OPS_H`
- Imported by: `kernel/mm/cow.c`, `kernel/mm/paging.c`

## headers/arch/x86/msr.h
- Doc: Model-Specific Register access for x86-64.
- Layer: utility
- Language: h
- Symbols:
  - `wrmsr` (function, line 8) `static inline void wrmsr(unsigned msr, unsigned long val)`
  - `rdmsr` (function, line 13) `static inline unsigned long rdmsr(unsigned msr)`
  - `ARCH_X86_MSR_H` (macro, line 2) `#define ARCH_X86_MSR_H`
  - `MSR_STAR` (macro, line 19) `#define MSR_STAR`
  - `MSR_LSTAR` (macro, line 20) `#define MSR_LSTAR`
  - `MSR_SFMASK` (macro, line 21) `#define MSR_SFMASK`
  - `MSR_FSBASE` (macro, line 22) `#define MSR_FSBASE`
  - `MSR_GSBASE` (macro, line 23) `#define MSR_GSBASE`
  - `MSR_KERNEL_GS_BASE` (macro, line 24) `#define MSR_KERNEL_GS_BASE`
- Imported by: `kernel.c`, `kernel/exec.c`, `kernel/mm/paging.c`, `kernel/sched.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `smp.c`

## headers/arch/x86/platform.h
- Doc: Docstring: PC platform services behind architecture-neutral names.
- Layer: utility
- Language: h
- Symbols:
  - `arch_text_cursor_move` (function, line 32) `static inline void arch_text_cursor_move(unsigned short pos)`
  - `arch_text_cursor_show` (function, line 40) `static inline void arch_text_cursor_show(int on)`
  - `arch_palette_read` (function, line 49) `static inline void arch_palette_read(unsigned char pal[VGA_DAC_BYTES])`
  - `arch_palette_write` (function, line 57) `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)`
  - `arch_ram_top` (function, line 66) `static inline unsigned long arch_ram_top(void)`
  - `arch_copy_bytes` (function, line 79) `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)`
  - `arch_fill_quads` (function, line 87) `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)`
  - `ARCH_X86_PLATFORM_H` (macro, line 7) `#define ARCH_X86_PLATFORM_H`
  - `ARCH_NAME` (macro, line 10) `#define ARCH_NAME`
  - `ARCH_TEXT_BASE` (macro, line 16) `#define ARCH_TEXT_BASE`
  - `ARCH_HEAP_BASE` (macro, line 18) `#define ARCH_HEAP_BASE`
  - `VGA_CRTC_INDEX` (macro, line 20) `#define VGA_CRTC_INDEX`
  - `VGA_CRTC_DATA` (macro, line 21) `#define VGA_CRTC_DATA`
  - `VGA_CRTC_CURSOR_START` (macro, line 22) `#define VGA_CRTC_CURSOR_START`
  - `VGA_CRTC_CURSOR_HI` (macro, line 23) `#define VGA_CRTC_CURSOR_HI`
  - `VGA_CRTC_CURSOR_LO` (macro, line 24) `#define VGA_CRTC_CURSOR_LO`
  - `VGA_CRTC_CURSOR_OFF` (macro, line 25) `#define VGA_CRTC_CURSOR_OFF`
  - `VGA_DAC_READ_INDEX` (macro, line 26) `#define VGA_DAC_READ_INDEX`
  - `VGA_DAC_WRITE_INDEX` (macro, line 27) `#define VGA_DAC_WRITE_INDEX`
  - `VGA_DAC_DATA` (macro, line 28) `#define VGA_DAC_DATA`
  - `VGA_DAC_BYTES` (macro, line 29) `#define VGA_DAC_BYTES`
- Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/port_io.h`
- Imported by: `headers/arch/platform.h`

## headers/arch/x86/port_io.h
- Doc: Docstring: x86 port I/O accessors and the deadline-bounded port poll.
- Layer: utility
- Language: h
- Symbols:
  - `outb` (function, line 14) `static inline void outb(unsigned short port, unsigned char val)`
  - `inb` (function, line 17) `static inline unsigned char inb(unsigned short port)`
  - `outw` (function, line 22) `static inline void outw(unsigned short port, unsigned short val)`
  - `inw` (function, line 25) `static inline unsigned short inw(unsigned short port)`
  - `insw` (function, line 35) `static inline void insw(unsigned short port, unsigned short *buf,
                        unsigne...`
  - `outsw` (function, line 42) `static inline void outsw(unsigned short port, const unsigned short *buf,
                        ...`
  - `waits` (function, line 52) `* and mouse_hw_init issues dozens of waits (measured 5 s of boot).  This
 * polls the port once p...`
  - `ktime_ms` (function, line 13) `unsigned long ktime_ms(void);`
  - `PORT_IO_DEFINED` (macro, line 10) `#define PORT_IO_DEFINED`
- Imported by: `headers/arch/port_io.h`, `headers/arch/x86/platform.h`

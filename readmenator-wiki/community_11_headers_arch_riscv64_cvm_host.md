# headers/arch/riscv64: cvm_host

*Community 11 | 5 files | cohesion 0.67*

## Definition

This community groups 5 file(s) rooted at `headers/arch/riscv64` with dominant language h (cohesion 0.67). Central symbols: `ARCH_ARM64_CPU_OPS_H`, `ARCH_CPU_OPS_H`, `ARCH_RISCV64_CPU_OPS_H`, `ARCH_SSTATUS_SIE`, `ARCH_X86_CPU_OPS_H`, `arch_cpu_nop`, `arch_cpu_relax`, `arch_cycle_counter`. Core file: `kernel/cvm_host.c` (70 symbols). Documented purpose: Docstring: AArch64 CPU primitives behind architecture-neutral names..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/arm64/cpu_ops.h` | h | utility | 13 | yes |
| `headers/arch/cpu_ops.h` | h | utility | 1 | yes |
| `headers/arch/riscv64/cpu_ops.h` | h | utility | 14 | yes |
| `headers/arch/x86/cpu_ops.h` | h | utility | 16 | yes |
| `kernel/cvm_host.c` | c | utility | 70 | no |

## Key Symbols

- `ARCH_ARM64_CPU_OPS_H` (macro, `headers/arch/arm64/cpu_ops.h:7`) `#define ARCH_ARM64_CPU_OPS_H`
- `arch_cpu_relax` (function, `headers/arch/arm64/cpu_ops.h:10`) `static inline void arch_cpu_relax(void)` - Docstring: AArch64 CPU primitives behind architecture-neutral names.  Same contract as headers/arch/
- `arch_wait` (function, `headers/arch/arm64/cpu_ops.h:16`) `void arch_wait(void);` - Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here,
- `arch_irq_save` (function, `headers/arch/arm64/cpu_ops.h:19`) `static inline unsigned long arch_irq_save(void)` - Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here,
- `arch_irq_restore` (function, `headers/arch/arm64/cpu_ops.h:26`) `static inline void arch_irq_restore(unsigned long flags)` - Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here,
- `arch_irq_disable` (function, `headers/arch/arm64/cpu_ops.h:31`) `static inline void arch_irq_disable(void)` - /** Docstring: Return DAIF and mask IRQs. static inline unsigned long arch_irq_save(void) { unsigned
- `arch_irq_enable` (function, `headers/arch/arm64/cpu_ops.h:36`) `static inline void arch_irq_enable(void)` - return flags; } /** Docstring: Restore DAIF from a saved value. static inline void arch_irq_restore(
- `arch_percpu_self` (function, `headers/arch/arm64/cpu_ops.h:41`) `static inline unsigned long arch_percpu_self(void)` - __asm__ volatile("msr daif, %0" : : "r"(flags) : "memory"); } /** Docstring: Disable interrupts on t
- `arch_cycle_counter` (function, `headers/arch/arm64/cpu_ops.h:48`) `static inline unsigned long arch_cycle_counter(void)` - /** Docstring: Enable interrupts on this CPU. static inline void arch_irq_enable(void) { __asm__ vol
- `arch_halt` (function, `headers/arch/arm64/cpu_ops.h:55`) `static inline void arch_halt(void)` - static inline unsigned long arch_percpu_self(void) { unsigned long val; __asm__ volatile("mrs %0, tp
- `arch_stack_pointer` (function, `headers/arch/arm64/cpu_ops.h:60`) `static inline unsigned long arch_stack_pointer(void)` - /** Docstring: Read the free-running counter of the generic timer. static inline unsigned long arch_
- `arch_program_counter` (function, `headers/arch/arm64/cpu_ops.h:67`) `static inline unsigned long arch_program_counter(void)` - /** Docstring: Stop this CPU until the next interrupt. static inline void arch_halt(void) { __asm__
- `arch_cpu_nop` (function, `headers/arch/arm64/cpu_ops.h:74`) `static inline void arch_cpu_nop(void)` - static inline unsigned long arch_stack_pointer(void) { unsigned long sp; __asm__ volatile("mov %0, s
- `ARCH_CPU_OPS_H` (macro, `headers/arch/cpu_ops.h:7`) `#define ARCH_CPU_OPS_H`
- `ARCH_RISCV64_CPU_OPS_H` (macro, `headers/arch/riscv64/cpu_ops.h:7`) `#define ARCH_RISCV64_CPU_OPS_H`
- `ARCH_SSTATUS_SIE` (macro, `headers/arch/riscv64/cpu_ops.h:9`) `#define ARCH_SSTATUS_SIE`
- `arch_cpu_relax` (function, `headers/arch/riscv64/cpu_ops.h:13`) `static inline void arch_cpu_relax(void)` - Docstring: Hint that the caller is in a spin-wait loop: the pause * instruction, a fence that does n
- `arch_wait` (function, `headers/arch/riscv64/cpu_ops.h:19`) `void arch_wait(void);` - Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here,
- `arch_irq_save` (function, `headers/arch/riscv64/cpu_ops.h:22`) `static inline unsigned long arch_irq_save(void)` - Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here,
- `arch_irq_restore` (function, `headers/arch/riscv64/cpu_ops.h:29`) `static inline void arch_irq_restore(unsigned long flags)` - Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here,
- `arch_irq_disable` (function, `headers/arch/riscv64/cpu_ops.h:35`) `static inline void arch_irq_disable(void)` - /** Docstring: Return the interrupt mask and disable interrupts. static inline unsigned long arch_ir
- `arch_irq_enable` (function, `headers/arch/riscv64/cpu_ops.h:40`) `static inline void arch_irq_enable(void)` - } /** Docstring: Restore the mask arch_irq_save returned. static inline void arch_irq_restore(unsign
- `arch_percpu_self` (function, `headers/arch/riscv64/cpu_ops.h:45`) `static inline unsigned long arch_percpu_self(void)` - else __asm__ volatile("csrci sstatus, 2" ::: "memory"); } /** Docstring: Disable interrupts on this
- `arch_cycle_counter` (function, `headers/arch/riscv64/cpu_ops.h:52`) `static inline unsigned long arch_cycle_counter(void)` - /** Docstring: Enable interrupts on this CPU. static inline void arch_irq_enable(void) { __asm__ vol
- `arch_halt` (function, `headers/arch/riscv64/cpu_ops.h:59`) `static inline void arch_halt(void)` - static inline unsigned long arch_percpu_self(void) { unsigned long val; __asm__ volatile("mv %0, tp"
- `arch_stack_pointer` (function, `headers/arch/riscv64/cpu_ops.h:64`) `static inline unsigned long arch_stack_pointer(void)` - /** Docstring: Read the free-running time register. static inline unsigned long arch_cycle_counter(v
- `arch_program_counter` (function, `headers/arch/riscv64/cpu_ops.h:71`) `static inline unsigned long arch_program_counter(void)` - /** Docstring: Stop this CPU until the next interrupt. static inline void arch_halt(void) { __asm__
- `arch_cpu_nop` (function, `headers/arch/riscv64/cpu_ops.h:78`) `static inline void arch_cpu_nop(void)` - static inline unsigned long arch_stack_pointer(void) { unsigned long sp; __asm__ volatile("mv %0, sp
- `header` (function, `headers/arch/x86/cpu_ops.h:5`) `* this header (tools/check_arch_coupling.py). A port supplies  * headers/arch/<a`
- `ARCH_X86_CPU_OPS_H` (macro, `headers/arch/x86/cpu_ops.h:13`) `#define ARCH_X86_CPU_OPS_H`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 4
- Cross-boundary resolved imports (EXTRACTED): 2

## Connections

- [EXTRACTED] depends_on community 0 <-> 11 (strength 0.9): Extracted import edge crosses communities: headers/spinlock.h imports headers/arch/cpu_ops.h.
- [EXTRACTED] depends_on community 11 <-> 1 (strength 0.9): Extracted import edge crosses communities: kernel/cvm_host.c imports progs/minios_abi.h.

## Risks

- [taint critical] `kernel/exec_image.c` -> `headers/arch/cpu_ops.h` via `exec` (3 hops)

## Open Questions

- Why do 1 file(s) lack file-level docs (e.g. `kernel/cvm_host.c`)? What purpose do they serve?
- What would break if the most connected file in headers/arch/riscv64: cvm_host changed?
- Should headers/arch/riscv64: cvm_host be split, given cohesion 0.67?

## Sources

- `headers/arch/arm64/cpu_ops.h`
- `headers/arch/cpu_ops.h`
- `headers/arch/riscv64/cpu_ops.h`
- `headers/arch/x86/cpu_ops.h`
- `kernel/cvm_host.c`

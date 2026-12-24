# headers/arch/arm64

*Community 9 | 3 files | cohesion 0.67*

## Definition

This community groups 3 file(s) rooted at `headers/arch/arm64` with dominant language h (cohesion 0.67). Central symbols: `ARCH_ARM64_CPU_OPS_H`, `ARCH_CPU_OPS_H`, `ARCH_X86_CPU_OPS_H`, `arch_cpu_nop`, `arch_cpu_relax`, `arch_cycle_counter`, `arch_fpu_restore`, `arch_fpu_save`. Core file: `headers/arch/x86/cpu_ops.h` (15 symbols). Documented purpose: Docstring: AArch64 CPU primitives behind architecture-neutral names..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/arm64/cpu_ops.h` | h | utility | 13 | yes |
| `headers/arch/cpu_ops.h` | h | utility | 1 | yes |
| `headers/arch/x86/cpu_ops.h` | h | utility | 15 | yes |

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
- `header` (function, `headers/arch/x86/cpu_ops.h:5`) `* this header (tools/check_arch_coupling.py). A port supplies  * headers/arch/<a`
- `ARCH_X86_CPU_OPS_H` (macro, `headers/arch/x86/cpu_ops.h:13`) `#define ARCH_X86_CPU_OPS_H`
- `arch_wait` (function, `headers/arch/x86/cpu_ops.h:22`) `static inline void arch_wait(void)` - Docstring: One round of a loop that waits for input or a device. The timer * preempts the kernel her
- `arch_irq_save` (function, `headers/arch/x86/cpu_ops.h:27`) `static inline unsigned long arch_irq_save(void)` - Docstring: One round of a loop that waits for input or a device. The timer * preempts the kernel her
- `arch_irq_restore` (function, `headers/arch/x86/cpu_ops.h:34`) `static inline void arch_irq_restore(unsigned long flags)` - Docstring: One round of a loop that waits for input or a device. The timer * preempts the kernel her
- `arch_irq_disable` (function, `headers/arch/x86/cpu_ops.h:39`) `static inline void arch_irq_disable(void)` - /** Docstring: Return RFLAGS and disable interrupts. static inline unsigned long arch_irq_save(void)
- `arch_irq_enable` (function, `headers/arch/x86/cpu_ops.h:44`) `static inline void arch_irq_enable(void)` - return flags; } /** Docstring: Restore RFLAGS, including the interrupt flag, from a saved value. sta
- `arch_percpu_self` (function, `headers/arch/x86/cpu_ops.h:50`) `static inline unsigned long arch_percpu_self(void)` - Docstring: Read the per-CPU base word: the first qword at the GS base, * which the scheduler sets to
- `arch_cycle_counter` (function, `headers/arch/x86/cpu_ops.h:57`) `static inline unsigned long arch_cycle_counter(void)` - Docstring: Read the per-CPU base word: the first qword at the GS base, * which the scheduler sets to
- `arch_halt` (function, `headers/arch/x86/cpu_ops.h:64`) `static inline void arch_halt(void)` - static inline unsigned long arch_percpu_self(void) { unsigned long val; __asm__ volatile("mov %%gs:0
- `arch_stack_pointer` (function, `headers/arch/x86/cpu_ops.h:69`) `static inline unsigned long arch_stack_pointer(void)` - /** Docstring: Read the free-running cycle counter (the TSC). static inline unsigned long arch_cycle
- `arch_fpu_save` (function, `headers/arch/x86/cpu_ops.h:76`) `static inline void arch_fpu_save(void *area)` - /** Docstring: Stop this CPU until the next interrupt. static inline void arch_halt(void) { __asm__
- `arch_fpu_restore` (function, `headers/arch/x86/cpu_ops.h:81`) `static inline void arch_fpu_restore(const void *area)` - /** Docstring: Return the current stack pointer. static inline unsigned long arch_stack_pointer(void
- `arch_program_counter` (function, `headers/arch/x86/cpu_ops.h:86`) `static inline unsigned long arch_program_counter(void)` - return sp; } /** Docstring: Save the FPU/SSE state into a 512-byte, 16-byte aligned area. static inl
- `arch_cpu_nop` (function, `headers/arch/x86/cpu_ops.h:93`) `static inline void arch_cpu_nop(void)` - /** Docstring: Restore the FPU/SSE state from an area written by arch_fpu_save. static inline void a

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 2
- Cross-boundary resolved imports (EXTRACTED): 1

## Connections

- [EXTRACTED] depends_on community 0 <-> 9 (strength 0.9): Extracted import edge crosses communities: headers/spinlock.h imports headers/arch/cpu_ops.h.
- [INFERRED] shares_context community 1 <-> 9 (strength 0.5): Inferred shared context (layer utility) with no import path between community 1 (progs/src) and community 9 (headers/arch/arm64).

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in headers/arch/arm64 changed?
- Should headers/arch/arm64 be split, given cohesion 0.67?

## Sources

- `headers/arch/arm64/cpu_ops.h`
- `headers/arch/cpu_ops.h`
- `headers/arch/x86/cpu_ops.h`

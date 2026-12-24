/** Docstring: AArch64 CPU primitives behind architecture-neutral names.
 *
 * Same contract as headers/arch/x86/cpu_ops.h. The kernel runs at EL1; the
 * interrupt mask is PSTATE.DAIF and the per-CPU base lives in TPIDR_EL1.
 */
#ifndef ARCH_ARM64_CPU_OPS_H
#define ARCH_ARM64_CPU_OPS_H

/** Docstring: Hint that the caller is in a spin-wait loop. */
static inline void arch_cpu_relax(void) {
    __asm__ volatile("yield" ::: "memory");
}

/** Docstring: One round of a loop that waits for input or a device; the kernel
 * is not preempted here, so this is where others run (arch/arm64/task.c). */
void arch_wait(void);

/** Docstring: Return DAIF and mask IRQs. */
static inline unsigned long arch_irq_save(void) {
    unsigned long flags;
    __asm__ volatile("mrs %0, daif\n\tmsr daifset, #2" : "=r"(flags) : : "memory");
    return flags;
}

/** Docstring: Restore DAIF from a saved value. */
static inline void arch_irq_restore(unsigned long flags) {
    __asm__ volatile("msr daif, %0" : : "r"(flags) : "memory");
}

/** Docstring: Disable interrupts on this CPU. */
static inline void arch_irq_disable(void) {
    __asm__ volatile("msr daifset, #2" ::: "memory");
}

/** Docstring: Enable interrupts on this CPU. */
static inline void arch_irq_enable(void) {
    __asm__ volatile("msr daifclr, #2" ::: "memory");
}

/** Docstring: Read the per-CPU base word. */
static inline unsigned long arch_percpu_self(void) {
    unsigned long val;
    __asm__ volatile("mrs %0, tpidr_el1" : "=r"(val));
    return val;
}

/** Docstring: Read the free-running counter of the generic timer. */
static inline unsigned long arch_cycle_counter(void) {
    unsigned long val;
    __asm__ volatile("isb\n\tmrs %0, cntvct_el0" : "=r"(val));
    return val;
}

/** Docstring: Stop this CPU until the next interrupt. */
static inline void arch_halt(void) {
    __asm__ volatile("wfi" ::: "memory");
}

/** Docstring: Return the current stack pointer. */
static inline unsigned long arch_stack_pointer(void) {
    unsigned long sp;
    __asm__ volatile("mov %0, sp" : "=r"(sp));
    return sp;
}

/** Docstring: Return the address of the calling code. */
static inline unsigned long arch_program_counter(void) {
    unsigned long pc;
    __asm__ volatile("adr %0, ." : "=r"(pc));
    return pc;
}

/** Docstring: One instruction that does nothing. */
static inline void arch_cpu_nop(void) {
    __asm__ volatile("nop");
}

#endif

/** Docstring: x86 CPU primitives behind architecture-neutral names.
 *
 * The spinlock and every caller that needs to spin politely or mask
 * interrupts use these names, so the one place that knows the instructions is
 * this header (tools/check_arch_coupling.py). A port supplies
 * headers/arch/<arch>/cpu_ops.h with the same functions: relax the pipeline
 * in a spin loop, save and disable interrupts, restore them, unconditionally
 * disable or enable them, read the per-CPU self pointer, the cycle counter and
 * the stack pointer, and halt.
 */

#ifndef ARCH_X86_CPU_OPS_H
#define ARCH_X86_CPU_OPS_H

/** Docstring: Hint that the caller is in a spin-wait loop. */
static inline void arch_cpu_relax(void) {
    __asm__ volatile("pause" ::: "memory");
}

/** Docstring: One round of a loop that waits for input or a device. The timer
 * preempts the kernel here, so it is only a pause. */
static inline void arch_wait(void) {
    arch_cpu_relax();
}

/** Docstring: Return RFLAGS and disable interrupts. */
static inline unsigned long arch_irq_save(void) {
    unsigned long flags;
    __asm__ volatile("pushfq; pop %0; cli" : "=r"(flags));
    return flags;
}

/** Docstring: Restore RFLAGS, including the interrupt flag, from a saved value. */
static inline void arch_irq_restore(unsigned long flags) {
    __asm__ volatile("push %0; popfq" : : "r"(flags) : "memory");
}

/** Docstring: Disable interrupts on this CPU. */
static inline void arch_irq_disable(void) {
    __asm__ volatile("cli");
}

/** Docstring: Enable interrupts on this CPU. */
static inline void arch_irq_enable(void) {
    __asm__ volatile("sti");
}

/** Docstring: Enable interrupts and halt to the next one, with no gap between
 * the two where an interrupt could be missed. */
static inline void arch_irq_enable_halt(void) {
    __asm__ volatile("sti; hlt");
}

/** Docstring: Read the per-CPU base word: the first qword at the GS base,
 * which the scheduler sets to a self-pointer to the executing CPU's record. */
static inline unsigned long arch_percpu_self(void) {
    unsigned long val;
    __asm__ volatile("mov %%gs:0, %0" : "=r"(val));
    return val;
}

/** Docstring: Read the free-running cycle counter (the TSC). */
static inline unsigned long arch_cycle_counter(void) {
    unsigned int lo, hi;
    __asm__ volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((unsigned long)hi << 32) | lo;
}

/** Docstring: Stop this CPU until the next interrupt. */
static inline void arch_halt(void) {
    __asm__ volatile("hlt");
}

/** Docstring: Return the current stack pointer. */
static inline unsigned long arch_stack_pointer(void) {
    unsigned long sp;
    __asm__ volatile("mov %%rsp, %0" : "=r"(sp));
    return sp;
}

/** Docstring: Save the FPU/SSE state into a 512-byte, 16-byte aligned area. */
static inline void arch_fpu_save(void *area) {
    __asm__ volatile("fxsave (%0)" :: "r"(area) : "memory");
}

/** Docstring: Restore the FPU/SSE state from an area written by arch_fpu_save. */
static inline void arch_fpu_restore(const void *area) {
    __asm__ volatile("fxrstor (%0)" :: "r"(area) : "memory");
}

/** Docstring: Return the address of the calling code. */
static inline unsigned long arch_program_counter(void) {
    unsigned long pc;
    __asm__ volatile("leaq 0(%%rip), %0" : "=r"(pc));
    return pc;
}

/** Docstring: One instruction that does nothing. */
static inline void arch_cpu_nop(void) {
    __asm__ volatile("nop");
}

#endif

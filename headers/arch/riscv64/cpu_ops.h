/** Docstring: RISC-V CPU primitives behind architecture-neutral names.
 *
 * Same contract as headers/arch/x86/cpu_ops.h. The kernel runs in supervisor
 * mode; the interrupt mask is sstatus.SIE and tp points at the per-CPU data.
 */
#ifndef ARCH_RISCV64_CPU_OPS_H
#define ARCH_RISCV64_CPU_OPS_H

#define ARCH_SSTATUS_SIE 0x2UL

/** Docstring: Hint that the caller is in a spin-wait loop: the pause
 * instruction, a fence that does nothing on processors without it. */
static inline void arch_cpu_relax(void) {
    __asm__ volatile(".4byte 0x0100000f" ::: "memory");
}

/** Docstring: One round of a loop that waits for input or a device; the kernel
 * is not preempted here, so this is where others run (arch/common/task.c). */
void arch_wait(void);

/** Docstring: Return the interrupt mask and disable interrupts. */
static inline unsigned long arch_irq_save(void) {
    unsigned long flags;
    __asm__ volatile("csrrci %0, sstatus, 2" : "=r"(flags) : : "memory");
    return flags & ARCH_SSTATUS_SIE;
}

/** Docstring: Restore the mask arch_irq_save returned. */
static inline void arch_irq_restore(unsigned long flags) {
    if (flags & ARCH_SSTATUS_SIE) __asm__ volatile("csrsi sstatus, 2" ::: "memory");
    else __asm__ volatile("csrci sstatus, 2" ::: "memory");
}

/** Docstring: Disable interrupts on this CPU. */
static inline void arch_irq_disable(void) {
    __asm__ volatile("csrci sstatus, 2" ::: "memory");
}

/** Docstring: Enable interrupts on this CPU. */
static inline void arch_irq_enable(void) {
    __asm__ volatile("csrsi sstatus, 2" ::: "memory");
}

/** Docstring: Read the per-CPU base word. */
static inline unsigned long arch_percpu_self(void) {
    unsigned long val;
    __asm__ volatile("mv %0, tp" : "=r"(val));
    return val;
}

/** Docstring: Read the free-running time register. */
static inline unsigned long arch_cycle_counter(void) {
    unsigned long val;
    __asm__ volatile("rdtime %0" : "=r"(val));
    return val;
}

/** Docstring: Stop this CPU until the next interrupt. */
static inline void arch_halt(void) {
    __asm__ volatile("wfi" ::: "memory");
}

/** Docstring: Return the current stack pointer. */
static inline unsigned long arch_stack_pointer(void) {
    unsigned long sp;
    __asm__ volatile("mv %0, sp" : "=r"(sp));
    return sp;
}

/** Docstring: Return the address of the calling code. */
static inline unsigned long arch_program_counter(void) {
    unsigned long pc;
    __asm__ volatile("auipc %0, 0" : "=r"(pc));
    return pc;
}

/** Docstring: One instruction that does nothing. */
static inline void arch_cpu_nop(void) {
    __asm__ volatile("nop");
}

#endif

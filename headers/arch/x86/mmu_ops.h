/** Docstring: x86 MMU primitives behind architecture-neutral names.
 *
 * Paging, copy-on-write and the TLB code call these instead of carrying
 * inline assembly, so the one place that knows the instructions is this header
 * (tools/check_arch_coupling.py). A port supplies headers/arch/<arch>/mmu_ops.h
 * with the same functions: read and write the active page-table root, flush
 * one translation, flush every non-global translation, and fence memory.
 */

#ifndef ARCH_X86_MMU_OPS_H
#define ARCH_X86_MMU_OPS_H

/** Docstring: Return the physical address of the active page-table root. */
static inline unsigned long arch_mmu_root(void) {
    unsigned long root;
    __asm__ volatile("mov %%cr3, %0" : "=r"(root));
    return root;
}

/** Docstring: Install a page-table root; the write also flushes the TLB. */
static inline void arch_mmu_set_root(unsigned long root) {
    __asm__ volatile("mov %0, %%cr3" :: "r"(root) : "memory");
}

/** Docstring: Flush the translation of the page holding va on this CPU. */
static inline void arch_tlb_flush_page(unsigned long va) {
    __asm__ volatile("invlpg (%0)" :: "r"(va) : "memory");
}

/** Docstring: Flush every non-global translation on this CPU. */
static inline void arch_tlb_flush_all(void) {
    arch_mmu_set_root(arch_mmu_root());
}

/** Docstring: Order all earlier loads and stores before the later ones. */
static inline void arch_mem_fence(void) {
    __asm__ volatile("mfence" ::: "memory");
}

#endif

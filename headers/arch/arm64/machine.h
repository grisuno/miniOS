/** Docstring: AArch64 behind the names of headers/arch/machine.h. */
#ifndef ARCH_ARM64_MACHINE_H
#define ARCH_ARM64_MACHINE_H

#include "arch/arm64/regs.h"

#define PORT_EM_MACHINE 183
#define PORT_UTS_MACHINE "aarch64"
/** Docstring: Processor features told to programs: floating point and SIMD. */
#define PORT_HWCAP 3UL

/** Docstring: Gigabytes the translation covers from address 0, and the one
 * that holds program mappings: above any RAM or device this port maps. */
#define PORT_MAP_GB 512UL
#define PORT_HIGH_GB 300UL
/** Docstring: First address of the low program window. */
#define PORT_LOW_START 0x400000UL

/** Docstring: Registers saved by the vectors (start.S SAVE_FRAME). */
typedef struct {
    unsigned long x[31];
    unsigned long pc;
    unsigned long status;
} port_frame_t;

/** Docstring: Arguments of a system call, and the place of its number. */
#define PORT_ARGS(f) ((f)->x)
#define PORT_NR_ARG 8
#define PORT_RETURN_ADDRESS(f) ((f)->x[30])

/** Docstring: Stack and thread pointer of the program in the kernel. */
static inline void port_user_regs_get(const port_frame_t *f, unsigned long *sp, unsigned long *tls) {
    (void)f;
    __asm__ volatile("mrs %0, sp_el0\n\tmrs %1, tpidr_el0" : "=r"(*sp), "=r"(*tls));
}

/** Docstring: Make a cleared frame start a program. */
static inline void port_user_regs_start(port_frame_t *f, unsigned long entry, unsigned long sp) {
    f->pc = entry;
    __asm__ volatile("msr sp_el0, %0\n\tmsr tpidr_el0, xzr" : : "r"(sp));
}

#define PTE_VALID 0x1UL
#define PTE_TABLE_BITS 0x3UL
#define PTE_ADDR_BITS 0x0000FFFFFFFFF000UL
#define PTE_ATTR(i) ((unsigned long)(i) << 2)
#define PTE_USER (1UL << 6)
#define PTE_READONLY (1UL << 7)
#define PTE_INNER_SHARED (3UL << 8)
#define PTE_ACCESSED (1UL << 10)
#define PTE_PXN (1UL << 53)
#define PTE_UXN (1UL << 54)
/** Docstring: Software bit: the page is the screen's, not the program's. It is
 * never freed with the program and never writable. */
#define PTE_BORROWED (1UL << 55)
#define PTE_NORMAL (PTE_ATTR(ATTR_NORMAL) | PTE_INNER_SHARED | PTE_ACCESSED)

static inline unsigned long pte_address(unsigned long pte) {
    return pte & PTE_ADDR_BITS;
}

/** Docstring: Entry pointing at the next table. */
static inline unsigned long pte_table(const void *table) {
    return (unsigned long)table | PTE_TABLE_BITS;
}

/** Docstring: The same permissions on another page. */
static inline unsigned long pte_move(unsigned long pte, const void *page) {
    return (unsigned long)page | (pte & ~PTE_ADDR_BITS);
}

static inline int pte_executable(unsigned long pte) {
    return !(pte & PTE_UXN);
}

/** Docstring: Program page; without any permission only the kernel reads it. */
static inline unsigned long pte_user_page(unsigned long pa, int read, int write, int exec) {
    unsigned long d = pa | PTE_NORMAL | PTE_PXN | PTE_TABLE_BITS;
    if (read || write || exec) d |= PTE_USER;
    if (!write) d |= PTE_READONLY;
    if (!exec) d |= PTE_UXN;
    return d;
}

/** Docstring: Kernel blocks of any size a table level offers. */
static inline unsigned long pte_kernel_device(unsigned long pa) {
    return pa | PTE_ATTR(ATTR_DEVICE) | PTE_ACCESSED | PTE_PXN | PTE_UXN | PTE_VALID;
}
static inline unsigned long pte_kernel_data(unsigned long pa) {
    return pa | PTE_NORMAL | PTE_PXN | PTE_UXN | PTE_VALID;
}
static inline unsigned long pte_kernel_code(unsigned long pa) {
    return pa | PTE_NORMAL | PTE_READONLY | PTE_VALID;
}

/** Docstring: Entries went from nothing to something. */
static inline void port_pte_sync(void) {
    __asm__ volatile("dsb ishst\n\tisb");
}

static inline void port_tlb_flush_page(unsigned long va) {
    __asm__ volatile("dsb ishst\n\ttlbi vaae1is, %0\n\tdsb ish\n\tisb" : : "r"(va >> 12));
}

static inline void port_tlb_flush_all(void) {
    __asm__ volatile("dsb ishst\n\ttlbi vmalle1is\n\tdsb ish\n\tisb");
}

/** Docstring: Translate with another table. Spaces carry no hardware tag, so
 * every cached translation is dropped. */
static inline void port_translate_with(const unsigned long *l1) {
    __asm__ volatile("dsb ishst\n\tmsr ttbr0_el1, %0\n\tisb\n\ttlbi vmalle1\n\tdsb ish\n\tisb"
                     : : "r"(l1) : "memory");
}

/** Docstring: Make written instructions visible: clean each page, then once
 * port_code_sync. */
static inline void port_code_clean(const unsigned char *page, unsigned long bytes) {
    unsigned long line;
    for (line = 0; line < bytes; line += 16) __asm__ volatile("dc cvau, %0" : : "r"(page + line));
}
static inline void port_code_sync(void) {
    __asm__ volatile("dsb ish\n\tic ialluis\n\tdsb ish\n\tisb");
}

/** Docstring: Tell the kernel which processor it runs on. */
static inline void port_percpu_set(const void *self) {
    __asm__ volatile("msr tpidr_el1, %0" : : "r"(self));
}

#define ISAR0_RNDR_SHIFT 60
#define ISAR0_FIELD 0xFUL

static inline int port_cpu_random_present(void) {
    unsigned long isar0;
    __asm__ volatile("mrs %0, id_aa64isar0_el1" : "=r"(isar0));
    return ((isar0 >> ISAR0_RNDR_SHIFT) & ISAR0_FIELD) != 0;
}

/** Docstring: One word from the processor's generator. The register's encoding
 * is spelled out because the kernel targets processors without it. The
 * condition flags say whether it had a number ready. */
static inline int port_cpu_random(unsigned long *out) {
    unsigned long v, ok;
    __asm__ volatile("mrs %0, s3_3_c2_c4_0\n\tcset %1, ne" : "=r"(v), "=r"(ok) : : "cc");
    *out = v;
    return ok != 0;
}

/** Docstring: System calls only this processor has: none. */
static inline int port_own_call(long nr, long *result) {
    (void)nr;
    (void)result;
    return 0;
}

#endif

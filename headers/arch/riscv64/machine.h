/** Docstring: RISC-V (RV64GC, Sv39) behind the names of
 * headers/arch/machine.h. */
#ifndef ARCH_RISCV64_MACHINE_H
#define ARCH_RISCV64_MACHINE_H

#include "arch/riscv64/regs.h"

#define PORT_EM_MACHINE 243
#define PORT_UTS_MACHINE "riscv64"
/** Docstring: Processor features told to programs: one bit per extension
 * letter, here I, M, A, F, D and C. */
#define PORT_HWCAP 0x112DUL

/** Docstring: Gigabytes the translation covers from address 0, and the one
 * that holds program mappings: above any RAM or device this port maps. */
#define PORT_MAP_GB 256UL
#define PORT_HIGH_GB 200UL
/** Docstring: First address of the low program window: static Linux
 * executables are linked there. */
#define PORT_LOW_START 0x10000UL
/** Docstring: The first gigabyte again, for devices that sit where programs
 * live. */
#define PORT_ALIAS_GB 128UL

/** Docstring: Registers saved at a trap (start.S); x[0] is unused. */
typedef struct {
    unsigned long x[32];
    unsigned long pc;
    unsigned long status;
} port_frame_t;

/** Docstring: Arguments of a system call (a0) and the place of its number
 * (a7). */
#define PORT_ARGS(f) (&(f)->x[10])
#define PORT_NR_ARG 7
#define PORT_RETURN_ADDRESS(f) ((f)->x[1])
#define PORT_FRAME_SP 2
#define PORT_FRAME_TP 4

/** Docstring: Stack and thread pointer of the program in the kernel. */
static inline void port_user_regs_get(const port_frame_t *f, unsigned long *sp, unsigned long *tls) {
    *sp = f->x[PORT_FRAME_SP];
    *tls = f->x[PORT_FRAME_TP];
}

/** Docstring: Make a cleared frame start a program. */
static inline void port_user_regs_start(port_frame_t *f, unsigned long entry, unsigned long sp) {
    f->pc = entry;
    f->x[PORT_FRAME_SP] = sp;
    f->status = SSTATUS_USER;
}

#define PTE_VALID 0x1UL
#define PTE_READ 0x2UL
#define PTE_WRITE 0x4UL
#define PTE_EXEC 0x8UL
#define PTE_USER 0x10UL
#define PTE_GLOBAL 0x20UL
/** Docstring: Accessed and dirty, set from the start: some processors trap to
 * have them set. */
#define PTE_USED 0xC0UL
/** Docstring: Software bit: the page is the screen's, not the program's. It is
 * never freed with the program and never writable. */
#define PTE_BORROWED 0x100UL
#define PTE_FLAG_BITS 0x3FFUL
#define PTE_FRAME_BITS 0x003FFFFFFFFFFC00UL

static inline unsigned long pte_address(unsigned long pte) {
    return (pte & PTE_FRAME_BITS) << 2;
}

static inline unsigned long pte_frame(unsigned long pa) {
    return (pa >> 2) & PTE_FRAME_BITS;
}

/** Docstring: Entry pointing at the next table. */
static inline unsigned long pte_table(const void *table) {
    return pte_frame((unsigned long)table) | PTE_VALID;
}

/** Docstring: The same permissions on another page. */
static inline unsigned long pte_move(unsigned long pte, const void *page) {
    return pte_frame((unsigned long)page) | (pte & PTE_FLAG_BITS);
}

static inline int pte_executable(unsigned long pte) {
    return (pte & PTE_EXEC) != 0;
}

/** Docstring: Program page; without any permission only the kernel reads it.
 * An entry that cannot be read or executed would mean "next table", and a
 * writable page has to be readable. */
static inline unsigned long pte_user_page(unsigned long pa, int read, int write, int exec) {
    unsigned long d = pte_frame(pa) | PTE_VALID | PTE_USED;
    if (read || write || exec) d |= PTE_USER;
    if (read || write || !exec) d |= PTE_READ;
    if (write) d |= PTE_WRITE;
    if (exec) d |= PTE_EXEC;
    return d;
}

/** Docstring: Kernel blocks of any size a table level offers. The platform,
 * not the entry, says which addresses are devices. */
static inline unsigned long pte_kernel_data(unsigned long pa) {
    return pte_frame(pa) | PTE_VALID | PTE_READ | PTE_WRITE | PTE_GLOBAL | PTE_USED;
}
static inline unsigned long pte_kernel_device(unsigned long pa) {
    return pte_kernel_data(pa);
}
static inline unsigned long pte_kernel_code(unsigned long pa) {
    return pte_frame(pa) | PTE_VALID | PTE_READ | PTE_EXEC | PTE_GLOBAL | PTE_USED;
}

static inline void port_tlb_flush_page(unsigned long va) {
    __asm__ volatile("sfence.vma %0, zero" : : "r"(va) : "memory");
}

static inline void port_tlb_flush_all(void) {
    __asm__ volatile("sfence.vma zero, zero" ::: "memory");
}

/** Docstring: Entries went from nothing to something. A processor may have
 * remembered the nothing. */
static inline void port_pte_sync(void) {
    port_tlb_flush_all();
}

/** Docstring: Translate with another table. Spaces carry no hardware tag, so
 * every cached translation is dropped. */
static inline void port_translate_with(const unsigned long *l1) {
    __asm__ volatile("sfence.vma\n\tcsrw satp, %0\n\tsfence.vma"
                     : : "r"(SATP_SV39 | ((unsigned long)l1 >> 12)) : "memory");
}

/** Docstring: Make written instructions visible: clean each page, then once
 * port_code_sync. fence.i does both here. */
static inline void port_code_clean(const unsigned char *page, unsigned long bytes) {
    (void)page;
    (void)bytes;
}
static inline void port_code_sync(void) {
    __asm__ volatile("fence.i" ::: "memory");
}

/** Docstring: Tell the kernel which processor it runs on. */
static inline void port_percpu_set(const void *self) {
    __asm__ volatile("mv tp, %0" : : "r"(self));
}

/** Docstring: The entropy register belongs to the firmware unless it says
 * otherwise, so randomness comes from a virtio device. */
static inline int port_cpu_random_present(void) {
    return 0;
}
static inline int port_cpu_random(unsigned long *out) {
    *out = 0;
    return 0;
}

/** Docstring: riscv_flush_icache: programs that write code call it. */
#define LINUX_RISCV_FLUSH_ICACHE 259
static inline int port_own_call(long nr, long *result) {
    if (nr != LINUX_RISCV_FLUSH_ICACHE) return 0;
    port_code_sync();
    *result = 0;
    return 1;
}

#endif

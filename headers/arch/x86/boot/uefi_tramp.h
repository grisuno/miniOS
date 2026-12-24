/** Docstring: uefi_tramp.h -- the x86 half of the UEFI loader: the jump into
 * the kernel and the processor check (docs/spec/boot-memory.md, "UEFI loader
 * contract"). Included once, by boot/uefi_stub.c. */
#ifndef UEFI_TRAMP_H
#define UEFI_TRAMP_H

/** Docstring: Kernel entry, where the jump is copied, and the descriptor
 * table pointer it loads. */
#define UBOOT_KERN_BASE 0x100000
#define UBOOT_TRAMP 0x7000
#define UBOOT_GDT_DESC 0x7E40

#define ASM_TEXT_1(x) #x
#define ASM_TEXT(x) ASM_TEXT_1(x)

/** Docstring: Last step, copied to UBOOT_TRAMP and called after the firmware
 * is gone: our page tables, stack and descriptors, then the kernel in 64-bit
 * mode. The first half depends on the mode the firmware runs in. Under 64-bit
 * firmware long mode stays on throughout; under 32-bit firmware paging goes
 * off, long mode is prepared, and paging starts it. Addresses are absolute or
 * relative within the copy, never to the loader. */
__asm__(
    ".pushsection .rodata\n"
#ifdef __i386__
    ".code32\n"
    "uefi_tramp:\n"
    "    cli\n"
    "    movl %cr0, %eax\n"
    "    andl $0x7FFFFFFF, %eax\n"
    "    movl %eax, %cr0\n"
    "    movl %cr4, %eax\n"
    "    orl $0x20, %eax\n"
    "    movl %eax, %cr4\n"
#else
    "uefi_tramp:\n"
    "    cli\n"
#endif
    "    movl $0xC0000080, %ecx\n"
    "    rdmsr\n"
    "    orl $0x100, %eax\n"
    "    wrmsr\n"
    "    movl $0x1000, %eax\n"
#ifdef __i386__
    "    movl %eax, %cr3\n"
    "    movl %cr0, %eax\n"
    "    orl $0x80000000, %eax\n"
    "    movl %eax, %cr0\n"
    "    lgdt " ASM_TEXT(UBOOT_GDT_DESC) "\n"
    "    ljmp $0x08, $" ASM_TEXT(UBOOT_TRAMP) " + 1f - uefi_tramp\n"
    ".code64\n"
    "1:  movl $0x900000, %esp\n"
    "    movl $" ASM_TEXT(UBOOT_KERN_BASE) ", %eax\n"
    "    jmp *%rax\n"
    ".code32\n"
#else
    "    movq %rax, %cr3\n"
    "    movl $0x900000, %esp\n"
    "    lgdt " ASM_TEXT(UBOOT_GDT_DESC) "\n"
    "    pushq $0x08\n"
    "    movl $" ASM_TEXT(UBOOT_KERN_BASE) ", %eax\n"
    "    pushq %rax\n"
    "    lretq\n"
#endif
    "uefi_tramp_end:\n"
    ".popsection\n");
extern const unsigned char uefi_tramp[], uefi_tramp_end[];

/** Docstring: 1 when the processor has the 64-bit mode the kernel needs. Only
 * 32-bit firmware can meet one without it. */
static int processor_ok(void) {
    unsigned a = 0x80000000u, b, c, d;
    __asm__ volatile("cpuid" : "+a"(a), "=b"(b), "=c"(c), "=d"(d));
    if (a < 0x80000001u) return 0;
    a = 0x80000001u;
    __asm__ volatile("cpuid" : "+a"(a), "=b"(b), "=c"(c), "=d"(d));
    return (int)(d >> 29) & 1;
}

#endif

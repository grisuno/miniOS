/** Docstring: AArch64 entry, exception vectors and early mapping.
 *
 * The image follows the arm64 Linux boot protocol (64-byte header, x0 holds
 * the device tree), so QEMU, U-Boot (booti) and other loaders start it as
 * they start a kernel. Entry is at EL2 or EL1 with the MMU off; the kernel
 * runs at EL1. Secondary CPUs are parked: they are never released today.
 */
#include "arch/arm64/regs.h"

    .section .text.boot, "ax"
    .global _start
_start:
    b       1f
    .long   0
    .quad   ARM64_TEXT_OFFSET
    .quad   port_image_size
    .quad   ARM64_IMAGE_FLAGS
    .quad   0
    .quad   0
    .quad   0
    .long   ARM64_IMAGE_MAGIC
    .long   0
1:
    msr     daifset, #0xf
    mov     x19, x0
    mrs     x1, mpidr_el1
    and     x1, x1, #0xff
    cbnz    x1, park
    mrs     x1, CurrentEL
    lsr     x1, x1, #2
    mov     x20, x1
    cmp     x1, #2
    b.ne    at_el1
    mov     x1, #HCR_RW
    msr     hcr_el2, x1
    mrs     x1, cnthctl_el2
    orr     x1, x1, #3
    msr     cnthctl_el2, x1
    msr     cntvoff_el2, xzr
    msr     cptr_el2, xzr
    mrs     x1, id_aa64pfr0_el1
    ubfx    x1, x1, #24, #4
    cbz     x1, 4f
    mrs     x1, S3_4_C12_C9_5
    mov     x2, #ICC_SRE_ON
    orr     x1, x1, x2
    msr     S3_4_C12_C9_5, x1
    isb
4:
    ldr     x1, =SCTLR_EL1_RES1
    msr     sctlr_el1, x1
    mov     x1, #SPSR_EL1H_MASKED
    msr     spsr_el2, x1
    adr     x1, at_el1
    msr     elr_el2, x1
    eret
at_el1:
    msr     spsel, #1
    ldr     x1, =port_stack_top
    mov     sp, x1
    ldr     x1, =__bss_start
    ldr     x2, =__bss_end
2:  cmp     x1, x2
    b.hs    3f
    stp     xzr, xzr, [x1], #16
    b       2b
3:
    ldr     x1, =port_vectors
    msr     vbar_el1, x1
    mov     x1, #CPACR_FP_ON
    msr     cpacr_el1, x1
    isb
    mov     x29, xzr
    mov     x30, xzr
    ldr     x1, =arm64_entry_level
    str     x20, [x1]
    mov     x0, x19
    bl      port_main
park:
    wfe
    b       park

/** Docstring: Turn the MMU and both caches on. x0 = translation table. */
    .text
    .global port_mmu_on
port_mmu_on:
    ldr     x1, =MAIR_VALUE
    msr     mair_el1, x1
    ldr     x1, =TCR_VALUE
    msr     tcr_el1, x1
    msr     ttbr0_el1, x0
    dsb     ish
    tlbi    vmalle1
    dsb     ish
    ic      iallu
    dsb     ish
    isb
    mrs     x1, sctlr_el1
    ldr     x2, =SCTLR_EL1_ON
    orr     x1, x1, x2
    bic     x1, x1, #SCTLR_EL1_A
    msr     sctlr_el1, x1
    isb
    ret

/** Docstring: Save every general register plus the return state; the frame
 * layout is port_frame_t in machine.h. */
    .macro  SAVE_FRAME
    sub     sp, sp, #ARM64_FRAME_BYTES
    stp     x0, x1, [sp, #0]
    stp     x2, x3, [sp, #16]
    stp     x4, x5, [sp, #32]
    stp     x6, x7, [sp, #48]
    stp     x8, x9, [sp, #64]
    stp     x10, x11, [sp, #80]
    stp     x12, x13, [sp, #96]
    stp     x14, x15, [sp, #112]
    stp     x16, x17, [sp, #128]
    stp     x18, x19, [sp, #144]
    stp     x20, x21, [sp, #160]
    stp     x22, x23, [sp, #176]
    stp     x24, x25, [sp, #192]
    stp     x26, x27, [sp, #208]
    stp     x28, x29, [sp, #224]
    mrs     x0, elr_el1
    mrs     x1, spsr_el1
    stp     x30, x0, [sp, #240]
    str     x1, [sp, #256]
    .endm

    .macro  RESTORE_FRAME
    ldr     x1, [sp, #256]
    ldp     x30, x0, [sp, #240]
    msr     elr_el1, x0
    msr     spsr_el1, x1
    ldp     x0, x1, [sp, #0]
    ldp     x2, x3, [sp, #16]
    ldp     x4, x5, [sp, #32]
    ldp     x6, x7, [sp, #48]
    ldp     x8, x9, [sp, #64]
    ldp     x10, x11, [sp, #80]
    ldp     x12, x13, [sp, #96]
    ldp     x14, x15, [sp, #112]
    ldp     x16, x17, [sp, #128]
    ldp     x18, x19, [sp, #144]
    ldp     x20, x21, [sp, #160]
    ldp     x22, x23, [sp, #176]
    ldp     x24, x25, [sp, #192]
    ldp     x26, x27, [sp, #208]
    ldp     x28, x29, [sp, #224]
    add     sp, sp, #ARM64_FRAME_BYTES
    .endm

irq_entry:
    SAVE_FRAME
    mov     x0, sp
    bl      port_irq
    RESTORE_FRAME
    eret

/** Docstring: Every vector register, in pairs, at the stack pointer. */
    .macro  FP_ALL op
    \op     q0, q1, [sp, #0]
    \op     q2, q3, [sp, #32]
    \op     q4, q5, [sp, #64]
    \op     q6, q7, [sp, #96]
    \op     q8, q9, [sp, #128]
    \op     q10, q11, [sp, #160]
    \op     q12, q13, [sp, #192]
    \op     q14, q15, [sp, #224]
    \op     q16, q17, [sp, #256]
    \op     q18, q19, [sp, #288]
    \op     q20, q21, [sp, #320]
    \op     q22, q23, [sp, #352]
    \op     q24, q25, [sp, #384]
    \op     q26, q27, [sp, #416]
    \op     q28, q29, [sp, #448]
    \op     q30, q31, [sp, #480]
    .endm

/** Docstring: Entries from EL0 also keep the program's vector registers: the
 * kernel's vendored PNG decoder is free to use them. */
    .macro  SAVE_USER
    sub     sp, sp, #ARM64_FP_BYTES
    FP_ALL  stp
    SAVE_FRAME
    mrs     x0, fpsr
    mrs     x1, fpcr
    str     x0, [sp, #(ARM64_FRAME_BYTES + 512)]
    str     x1, [sp, #(ARM64_FRAME_BYTES + 520)]
    .endm

    .macro  RESTORE_USER
    ldr     x0, [sp, #(ARM64_FRAME_BYTES + 512)]
    ldr     x1, [sp, #(ARM64_FRAME_BYTES + 520)]
    msr     fpsr, x0
    msr     fpcr, x1
    RESTORE_FRAME
    FP_ALL  ldp
    add     sp, sp, #ARM64_FP_BYTES
    .endm

user_sync_entry:
    SAVE_USER
    mov     x0, sp
    mrs     x1, esr_el1
    mrs     x2, far_el1
    bl      port_user_sync
    RESTORE_USER
    eret

user_irq_entry:
    SAVE_USER
    mov     x0, sp
    bl      port_user_irq
    RESTORE_USER
    eret

/** Docstring: long port_user_enter(entry, sp): run a program at EL0. Returns
 * the value given to port_user_leave. */
    .global port_user_enter
port_user_enter:
    stp     x19, x20, [sp, #-96]!
    stp     x21, x22, [sp, #16]
    stp     x23, x24, [sp, #32]
    stp     x25, x26, [sp, #48]
    stp     x27, x28, [sp, #64]
    stp     x29, x30, [sp, #80]
    msr     daifset, #0xf
    ldr     x9, =port_user_ksp
    mov     x10, sp
    str     x10, [x9]
    msr     elr_el1, x0
    msr     sp_el0, x1
    msr     spsr_el1, xzr
    msr     tpidr_el0, xzr
    msr     fpcr, xzr
    msr     fpsr, xzr
    .irp    n, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30
    mov     x\n, xzr
    .endr
    .irp    n, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    movi    v\n\().2d, #0
    .endr
    eret

/** Docstring: long port_user_resume(frame, sp, tls): like port_user_enter,
 * from a copy of the registers SAVE_USER stores: a forked task goes on where
 * its parent called the kernel. */
    .global port_user_resume
port_user_resume:
    stp     x19, x20, [sp, #-96]!
    stp     x21, x22, [sp, #16]
    stp     x23, x24, [sp, #32]
    stp     x25, x26, [sp, #48]
    stp     x27, x28, [sp, #64]
    stp     x29, x30, [sp, #80]
    msr     daifset, #0xf
    ldr     x9, =port_user_ksp
    mov     x10, sp
    str     x10, [x9]
    msr     sp_el0, x1
    msr     tpidr_el0, x2
    sub     sp, sp, #PORT_USER_BYTES
    mov     x3, sp
    mov     x4, #PORT_USER_BYTES
1:  ldp     x5, x6, [x0], #16
    stp     x5, x6, [x3], #16
    subs    x4, x4, #16
    b.ne    1b
    RESTORE_USER
    eret

/** Docstring: void port_user_leave(code): drop everything above the last
 * port_user_enter and return from it. Interrupts stay masked. */
    .global port_user_leave
port_user_leave:
    ldr     x9, =port_user_ksp
    ldr     x10, [x9]
    mov     sp, x10
    ldp     x21, x22, [sp, #16]
    ldp     x23, x24, [sp, #32]
    ldp     x25, x26, [sp, #48]
    ldp     x27, x28, [sp, #64]
    ldp     x29, x30, [sp, #80]
    ldp     x19, x20, [sp], #96
    ret

/** Docstring: void port_switch(save, next): the registers a C call keeps,
 * plus the program's stack pointer and thread pointer, which the vectors do
 * not save. A new task starts from a frame of the same shape (task.c). */
    .global port_switch
port_switch:
    sub     sp, sp, #PORT_SWITCH_BYTES
    stp     x19, x20, [sp, #0]
    stp     x21, x22, [sp, #16]
    stp     x23, x24, [sp, #32]
    stp     x25, x26, [sp, #48]
    stp     x27, x28, [sp, #64]
    stp     x29, x30, [sp, #80]
    stp     d8, d9, [sp, #96]
    stp     d10, d11, [sp, #112]
    stp     d12, d13, [sp, #128]
    stp     d14, d15, [sp, #144]
    mrs     x9, sp_el0
    mrs     x10, tpidr_el0
    stp     x9, x10, [sp, #160]
    mov     x9, sp
    str     x9, [x0]
    mov     sp, x1
    ldp     x9, x10, [sp, #160]
    msr     sp_el0, x9
    msr     tpidr_el0, x10
    ldp     d14, d15, [sp, #144]
    ldp     d12, d13, [sp, #128]
    ldp     d10, d11, [sp, #112]
    ldp     d8, d9, [sp, #96]
    ldp     x29, x30, [sp, #80]
    ldp     x27, x28, [sp, #64]
    ldp     x25, x26, [sp, #48]
    ldp     x23, x24, [sp, #32]
    ldp     x21, x22, [sp, #16]
    ldp     x19, x20, [sp, #0]
    add     sp, sp, #PORT_SWITCH_BYTES
    ret

    .global port_user_ksp
    .pushsection .bss
    .balign 8
port_user_ksp:
    .skip   8
    .popsection

fault_entry:
    SAVE_FRAME
    mov     x0, sp
    mrs     x1, esr_el1
    mrs     x2, far_el1
    bl      port_fault
    b       park

    .macro  VECTOR target
    .balign 128
    b       \target
    .endm

    .balign 2048
    .global port_vectors
port_vectors:
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR irq_entry
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR user_sync_entry
    VECTOR user_irq_entry
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR fault_entry
    VECTOR fault_entry

/** Docstring: RISC-V entry, trap vector and program entry.
 *
 * The image follows the RISC-V Linux boot protocol (64-byte header, a0 holds
 * the hart, a1 the device tree), so OpenSBI under QEMU, U-Boot (booti) and
 * other loaders start it as they start a kernel. Entry is in supervisor mode
 * with translation off. The firmware starts one hart; the others stay with it.
 *
 * sscratch is 0 while the kernel runs and the kernel stack pointer while a
 * program does: that is how a trap knows where it came from. tp is the per-CPU
 * pointer in the kernel and the thread pointer in a program.
 */
#include "arch/riscv64/regs.h"

    .section .text.boot, "ax"
    .global _start
_start:
    .option push
    .option norvc
    j       1f
    .word   0
    .option pop
    .quad   RISCV_TEXT_OFFSET
    .quad   port_image_size
    .quad   0
    .word   RISCV_IMAGE_VERSION
    .word   0
    .quad   0
    .quad   RISCV_IMAGE_MAGIC
    .word   RISCV_IMAGE_MAGIC2
    .word   0
1:
    csrw    sie, zero
    csrci   sstatus, SSTATUS_SIE
    csrw    satp, zero
    csrw    sscratch, zero
    mv      s1, a1
    la      sp, port_stack_top
    la      t0, __bss_start
    la      t1, __bss_end
2:  bgeu    t0, t1, 3f
    sd      zero, 0(t0)
    sd      zero, 8(t0)
    addi    t0, t0, 16
    j       2b
3:
    la      t0, trap_entry
    csrw    stvec, t0
    li      t0, SSTATUS_SUM | SSTATUS_FS_DIRTY
    csrs    sstatus, t0
    li      t0, SCOUNTEREN_TIME
    csrw    scounteren, t0
    mv      s0, zero
    mv      ra, zero
    mv      a0, s1
    call    port_main
4:  wfi
    j       4b

    .text
/** Docstring: Turn translation on. a0 = table of the first level. */
    .global port_mmu_on
port_mmu_on:
    srli    a0, a0, 12
    li      t0, SATP_SV39
    or      a0, a0, t0
    sfence.vma
    csrw    satp, a0
    sfence.vma
    fence.i
    ret

/** Docstring: Every register but sp (x2), which each path saves by itself. */
    .macro  GENERAL op
    \op     x1, 8(sp)
    .irp    n, 3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    \op     x\n, (\n * 8)(sp)
    .endr
    .endm

    .macro  FLOATING op
    .irp    n, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    \op     f\n, (RISCV_FRAME_BYTES + \n * 8)(sp)
    .endr
    .endm

    .macro  SAVE_STATE
    csrr    t0, sepc
    csrr    t1, sstatus
    sd      t0, RISCV_FRAME_PC(sp)
    sd      t1, RISCV_FRAME_STATUS(sp)
    .endm

    .macro  LOAD_STATE
    ld      t0, RISCV_FRAME_PC(sp)
    ld      t1, RISCV_FRAME_STATUS(sp)
    csrw    sepc, t0
    csrw    sstatus, t1
    .endm

    .balign 4
trap_entry:
    csrrw   sp, sscratch, sp
    bnez    sp, from_program
    csrr    sp, sscratch
    csrw    sscratch, zero
    addi    sp, sp, -RISCV_FRAME_BYTES
    GENERAL sd
    addi    t0, sp, RISCV_FRAME_BYTES
    sd      t0, 16(sp)
    SAVE_STATE
    mv      a0, sp
    call    port_kernel_trap
    LOAD_STATE
    GENERAL ld
    addi    sp, sp, RISCV_FRAME_BYTES
    sret

/** Docstring: Entries from a program also keep its floating-point registers:
 * the kernel's vendored PNG decoder is free to use them. */
from_program:
    addi    sp, sp, -PORT_USER_BYTES
    GENERAL sd
    csrrw   t0, sscratch, zero
    sd      t0, 16(sp)
    SAVE_STATE
    FLOATING fsd
    frcsr   t0
    sd      t0, (RISCV_FRAME_BYTES + 256)(sp)
    la      tp, cpus
    mv      a0, sp
    call    port_program_trap
to_program:
    ld      t0, (RISCV_FRAME_BYTES + 256)(sp)
    fscsr   t0
    FLOATING fld
    LOAD_STATE
    addi    t0, sp, PORT_USER_BYTES
    csrw    sscratch, t0
    GENERAL ld
    ld      sp, 16(sp)
    sret

/** Docstring: What a C call keeps, below the stack pointer the program's
 * entries start from; port_user_leave returns through it. */
    .macro  ENTER_SAVE
    csrci   sstatus, SSTATUS_SIE
    addi    sp, sp, -PORT_SWITCH_BYTES
    CALLEE  sd
    la      t0, port_user_ksp
    sd      sp, 0(t0)
    .endm

    .macro  CALLEE op
    \op     ra, 0(sp)
    \op     s0, 8(sp)
    \op     s1, 16(sp)
    \op     s2, 24(sp)
    \op     s3, 32(sp)
    \op     s4, 40(sp)
    \op     s5, 48(sp)
    \op     s6, 56(sp)
    \op     s7, 64(sp)
    \op     s8, 72(sp)
    \op     s9, 80(sp)
    \op     s10, 88(sp)
    \op     s11, 96(sp)
    .endm

/** Docstring: long port_user_enter(entry, sp): run a program. Returns the
 * value given to port_user_leave. */
    .global port_user_enter
port_user_enter:
    ENTER_SAVE
    addi    sp, sp, -PORT_USER_BYTES
    mv      t0, sp
    addi    t1, sp, PORT_USER_BYTES
1:  sd      zero, 0(t0)
    addi    t0, t0, 8
    bltu    t0, t1, 1b
    sd      a0, RISCV_FRAME_PC(sp)
    sd      a1, 16(sp)
    li      t0, SSTATUS_USER
    sd      t0, RISCV_FRAME_STATUS(sp)
    j       to_program

/** Docstring: long port_user_resume(frame, sp, tls): like port_user_enter,
 * from a copy of the registers a trap stores: a forked task goes on where its
 * parent called the kernel. */
    .global port_user_resume
port_user_resume:
    ENTER_SAVE
    addi    sp, sp, -PORT_USER_BYTES
    mv      t0, sp
    addi    t1, sp, PORT_USER_BYTES
1:  ld      t2, 0(a0)
    sd      t2, 0(t0)
    addi    a0, a0, 8
    addi    t0, t0, 8
    bltu    t0, t1, 1b
    sd      a1, 16(sp)
    sd      a2, 32(sp)
    j       to_program

/** Docstring: void port_user_leave(code): drop everything above the last
 * port_user_enter and return from it. Interrupts stay masked. */
    .global port_user_leave
port_user_leave:
    la      t0, port_user_ksp
    ld      sp, 0(t0)
    CALLEE  ld
    addi    sp, sp, PORT_SWITCH_BYTES
    ret

/** Docstring: void port_switch(save, next): the registers a C call keeps. The
 * program's own are in its trap frame. A new task starts from a frame of the
 * same shape (task.c). */
    .global port_switch
port_switch:
    addi    sp, sp, -PORT_SWITCH_BYTES
    CALLEE  sd
    sd      sp, 0(a0)
    mv      sp, a1
    CALLEE  ld
    addi    sp, sp, PORT_SWITCH_BYTES
    ret

    .global port_user_ksp
    .pushsection .bss
    .balign 8
port_user_ksp:
    .skip   8
    .popsection

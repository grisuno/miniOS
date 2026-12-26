/** Docstring: RISC-V register values shared by assembly and C. */
#ifndef ARCH_RISCV64_REGS_H
#define ARCH_RISCV64_REGS_H

/** Docstring: Linux image header (Documentation/arch/riscv/boot-image-header):
 * load offset from the start of RAM, version 0.2, "RISCV" and "RSC\x05". */
#define RISCV_TEXT_OFFSET 0x200000
#define RISCV_IMAGE_VERSION 2
#define RISCV_IMAGE_MAGIC 0x5643534952
#define RISCV_IMAGE_MAGIC2 0x05435352

/** Docstring: sstatus: interrupts on, on after sret, trap came from the
 * kernel, floating point usable, kernel may use program pages. */
#define SSTATUS_SIE 0x2
#define SSTATUS_SPIE 0x20
#define SSTATUS_SPP 0x100
#define SSTATUS_FS_DIRTY 0x6000
#define SSTATUS_SUM 0x40000
#define SSTATUS_USER (SSTATUS_SPIE | SSTATUS_FS_DIRTY | SSTATUS_SUM)

#define SIE_TIMER 0x20
/** Docstring: Programs may read the time register. */
#define SCOUNTEREN_TIME 0x2
#define SATP_SV39 (8UL << 60)

#define SCAUSE_INTERRUPT (1UL << 63)
#define IRQ_TIMER 5UL
#define CAUSE_ECALL_USER 8UL
#define CAUSE_BREAKPOINT 3UL
#define CAUSE_ILLEGAL 2UL
#define CAUSE_PAGE_EXEC 12UL
#define CAUSE_PAGE_LOAD 13UL
#define CAUSE_PAGE_STORE 15UL

/** Docstring: 32 register slots, pc and sstatus. */
#define RISCV_FRAME_BYTES 272
#define RISCV_FRAME_PC 256
#define RISCV_FRAME_STATUS 264
/** Docstring: 32 floating-point registers and fcsr, padded to 16 bytes. */
#define RISCV_FP_BYTES 272
/** Docstring: Everything an entry from a program stores. */
#define PORT_USER_BYTES (RISCV_FRAME_BYTES + RISCV_FP_BYTES)

/** Docstring: Frame of port_switch and the slot of its return address. */
#define PORT_SWITCH_BYTES 112
#define PORT_SWITCH_LR 0

#endif

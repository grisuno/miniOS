/** Docstring: AArch64 system-register values shared by assembly and C. */
#ifndef ARCH_ARM64_REGS_H
#define ARCH_ARM64_REGS_H

/** Docstring: Image header: load offset from the 2 MB aligned RAM base,
 * little-endian 4 KB pages, and the magic "ARM\x64". */
#define ARM64_TEXT_OFFSET 0x200000
#define ARM64_IMAGE_FLAGS 0x2
#define ARM64_IMAGE_MAGIC 0x644d5241

#define HCR_RW (1 << 31)
#define SPSR_EL1H_MASKED 0x3c5
/** Docstring: Floating point allowed at EL1 for the vendored PNG decoder, the
 * only code built with it; interrupt handlers never touch those registers. */
#define CPACR_FP_ON (3 << 20)
#define SCTLR_EL1_RES1 0x30d00800
/** Docstring: MMU, data cache and instruction cache; alignment checks off. */
#define SCTLR_EL1_MMU 0x1005
/** Docstring: EL0 may read the cache geometry, clear lines and maintain its
 * own instruction memory, which every Linux C library expects. */
#define SCTLR_EL1_EL0 0x0400c000
#define SCTLR_EL1_ON (SCTLR_EL1_MMU | SCTLR_EL1_EL0)
#define SCTLR_EL1_A 0x2

/** Docstring: Attribute 0 is device nGnRE, attribute 1 write-back memory. */
#define MAIR_VALUE 0xff04
#define ATTR_DEVICE 0
#define ATTR_NORMAL 1

/** Docstring: 39-bit addresses in TTBR0, 4 KB granule, inner shareable
 * write-back walks, 40-bit physical, TTBR1 walks disabled. */
#define TCR_T0SZ 25
#define TCR_VALUE (TCR_T0SZ | (1 << 8) | (1 << 10) | (3 << 12) | (25 << 16) | (1 << 23) | (2 << 32))

/** Docstring: GICv3 system-register interface enabled, also for EL1. */
#define ICC_SRE_ON 0x9

/** Docstring: 31 registers, ELR, SPSR, padded to 16 bytes. */
#define ARM64_FRAME_BYTES 272
/** Docstring: 32 vector registers, FPSR and FPCR. */
#define ARM64_FP_BYTES 528
/** Docstring: Everything an entry from EL0 stores. */
#define ARM64_USER_BYTES (ARM64_FRAME_BYTES + ARM64_FP_BYTES)

/** Docstring: Frame of arm64_switch and the slot of its return address. */
#define ARM64_SWITCH_BYTES 176
#define ARM64_SWITCH_LR 11

#endif

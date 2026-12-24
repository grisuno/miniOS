# `headers/arch/arm64/regs.h`

> Source: [headers/arch/arm64/regs.h:1](../../headers/arch/arm64/regs.h#L1) | language `h` | coverage 52.2% | [API index](../index.md)

Docstring: AArch64 system-register values shared by assembly and C.

## Contents

- **Macros:** [`ARM64_TEXT_OFFSET`](#arm64_text_offset), [`ARM64_IMAGE_FLAGS`](#arm64_image_flags), [`ARM64_IMAGE_MAGIC`](#arm64_image_magic), [`HCR_RW`](#hcr_rw), [`SPSR_EL1H_MASKED`](#spsr_el1h_masked), [`CPACR_FP_ON`](#cpacr_fp_on), [`SCTLR_EL1_RES1`](#sctlr_el1_res1), [`SCTLR_EL1_MMU`](#sctlr_el1_mmu), [`SCTLR_EL1_EL0`](#sctlr_el1_el0), [`SCTLR_EL1_ON`](#sctlr_el1_on), [`SCTLR_EL1_A`](#sctlr_el1_a), [`MAIR_VALUE`](#mair_value), [`ATTR_DEVICE`](#attr_device), [`ATTR_NORMAL`](#attr_normal), [`TCR_T0SZ`](#tcr_t0sz), [`TCR_VALUE`](#tcr_value), [`ICC_SRE_ON`](#icc_sre_on), [`ARM64_FRAME_BYTES`](#arm64_frame_bytes), [`ARM64_FP_BYTES`](#arm64_fp_bytes), [`ARM64_USER_BYTES`](#arm64_user_bytes), [`ARM64_SWITCH_BYTES`](#arm64_switch_bytes), [`ARM64_SWITCH_LR`](#arm64_switch_lr)

## Macros

<a id="arm64_text_offset"></a>

### `ARM64_TEXT_OFFSET`

`macro` | [headers/arch/arm64/regs.h:7](../../headers/arch/arm64/regs.h#L7)

```c
#define ARM64_TEXT_OFFSET
```

Docstring: Image header: load offset from the 2 MB aligned RAM base, little-endian 4 KB pages, and the magic "ARM\x64".

---

<a id="arm64_image_flags"></a>

### `ARM64_IMAGE_FLAGS`

`macro` | [headers/arch/arm64/regs.h:8](../../headers/arch/arm64/regs.h#L8)

```c
#define ARM64_IMAGE_FLAGS
```

---

<a id="arm64_image_magic"></a>

### `ARM64_IMAGE_MAGIC`

`macro` | [headers/arch/arm64/regs.h:9](../../headers/arch/arm64/regs.h#L9)

```c
#define ARM64_IMAGE_MAGIC
```

---

<a id="hcr_rw"></a>

### `HCR_RW`

`macro` | [headers/arch/arm64/regs.h:11](../../headers/arch/arm64/regs.h#L11)

```c
#define HCR_RW
```

---

<a id="spsr_el1h_masked"></a>

### `SPSR_EL1H_MASKED`

`macro` | [headers/arch/arm64/regs.h:12](../../headers/arch/arm64/regs.h#L12)

```c
#define SPSR_EL1H_MASKED
```

---

<a id="cpacr_fp_on"></a>

### `CPACR_FP_ON`

`macro` | [headers/arch/arm64/regs.h:15](../../headers/arch/arm64/regs.h#L15)

```c
#define CPACR_FP_ON
```

Docstring: Floating point allowed at EL1 for the vendored PNG decoder, the only code built with it; interrupt handlers never touch those registers.

---

<a id="sctlr_el1_res1"></a>

### `SCTLR_EL1_RES1`

`macro` | [headers/arch/arm64/regs.h:16](../../headers/arch/arm64/regs.h#L16)

```c
#define SCTLR_EL1_RES1
```

---

<a id="sctlr_el1_mmu"></a>

### `SCTLR_EL1_MMU`

`macro` | [headers/arch/arm64/regs.h:18](../../headers/arch/arm64/regs.h#L18)

```c
#define SCTLR_EL1_MMU
```

Docstring: MMU, data cache and instruction cache; alignment checks off.

---

<a id="sctlr_el1_el0"></a>

### `SCTLR_EL1_EL0`

`macro` | [headers/arch/arm64/regs.h:21](../../headers/arch/arm64/regs.h#L21)

```c
#define SCTLR_EL1_EL0
```

Docstring: EL0 may read the cache geometry, clear lines and maintain its own instruction memory, which every Linux C library expects.

---

<a id="sctlr_el1_on"></a>

### `SCTLR_EL1_ON`

`macro` | [headers/arch/arm64/regs.h:22](../../headers/arch/arm64/regs.h#L22)

```c
#define SCTLR_EL1_ON
```

---

<a id="sctlr_el1_a"></a>

### `SCTLR_EL1_A`

`macro` | [headers/arch/arm64/regs.h:23](../../headers/arch/arm64/regs.h#L23)

```c
#define SCTLR_EL1_A
```

---

<a id="mair_value"></a>

### `MAIR_VALUE`

`macro` | [headers/arch/arm64/regs.h:26](../../headers/arch/arm64/regs.h#L26)

```c
#define MAIR_VALUE
```

Docstring: Attribute 0 is device nGnRE, attribute 1 write-back memory.

---

<a id="attr_device"></a>

### `ATTR_DEVICE`

`macro` | [headers/arch/arm64/regs.h:27](../../headers/arch/arm64/regs.h#L27)

```c
#define ATTR_DEVICE
```

---

<a id="attr_normal"></a>

### `ATTR_NORMAL`

`macro` | [headers/arch/arm64/regs.h:28](../../headers/arch/arm64/regs.h#L28)

```c
#define ATTR_NORMAL
```

---

<a id="tcr_t0sz"></a>

### `TCR_T0SZ`

`macro` | [headers/arch/arm64/regs.h:32](../../headers/arch/arm64/regs.h#L32)

```c
#define TCR_T0SZ
```

Docstring: 39-bit addresses in TTBR0, 4 KB granule, inner shareable write-back walks, 40-bit physical, TTBR1 walks disabled.

---

<a id="tcr_value"></a>

### `TCR_VALUE`

`macro` | [headers/arch/arm64/regs.h:33](../../headers/arch/arm64/regs.h#L33)

```c
#define TCR_VALUE
```

---

<a id="icc_sre_on"></a>

### `ICC_SRE_ON`

`macro` | [headers/arch/arm64/regs.h:36](../../headers/arch/arm64/regs.h#L36)

```c
#define ICC_SRE_ON
```

Docstring: GICv3 system-register interface enabled, also for EL1.

---

<a id="arm64_frame_bytes"></a>

### `ARM64_FRAME_BYTES`

`macro` | [headers/arch/arm64/regs.h:39](../../headers/arch/arm64/regs.h#L39)

```c
#define ARM64_FRAME_BYTES
```

Docstring: 31 registers, ELR, SPSR, padded to 16 bytes.

---

<a id="arm64_fp_bytes"></a>

### `ARM64_FP_BYTES`

`macro` | [headers/arch/arm64/regs.h:41](../../headers/arch/arm64/regs.h#L41)

```c
#define ARM64_FP_BYTES
```

Docstring: 32 vector registers, FPSR and FPCR.

---

<a id="arm64_user_bytes"></a>

### `ARM64_USER_BYTES`

`macro` | [headers/arch/arm64/regs.h:43](../../headers/arch/arm64/regs.h#L43)

```c
#define ARM64_USER_BYTES
```

Docstring: Everything an entry from EL0 stores.

---

<a id="arm64_switch_bytes"></a>

### `ARM64_SWITCH_BYTES`

`macro` | [headers/arch/arm64/regs.h:46](../../headers/arch/arm64/regs.h#L46)

```c
#define ARM64_SWITCH_BYTES
```

Docstring: Frame of arm64_switch and the slot of its return address.

---

<a id="arm64_switch_lr"></a>

### `ARM64_SWITCH_LR`

`macro` | [headers/arch/arm64/regs.h:47](../../headers/arch/arm64/regs.h#L47)

```c
#define ARM64_SWITCH_LR
```

---

# `headers/arch/riscv64/regs.h`

> Source: [headers/arch/riscv64/regs.h:1](../../headers/arch/riscv64/regs.h#L1) | language `h` | coverage 27.6% | [API index](../index.md)

Docstring: RISC-V register values shared by assembly and C.

## Contents

- **Macros:** [`RISCV_TEXT_OFFSET`](#riscv_text_offset), [`RISCV_IMAGE_VERSION`](#riscv_image_version), [`RISCV_IMAGE_MAGIC`](#riscv_image_magic), [`RISCV_IMAGE_MAGIC2`](#riscv_image_magic2), [`SSTATUS_SIE`](#sstatus_sie), [`SSTATUS_SPIE`](#sstatus_spie), [`SSTATUS_SPP`](#sstatus_spp), [`SSTATUS_FS_DIRTY`](#sstatus_fs_dirty), [`SSTATUS_SUM`](#sstatus_sum), [`SSTATUS_USER`](#sstatus_user), [`SIE_TIMER`](#sie_timer), [`SCOUNTEREN_TIME`](#scounteren_time), [`SATP_SV39`](#satp_sv39), [`SCAUSE_INTERRUPT`](#scause_interrupt), [`IRQ_TIMER`](#irq_timer), [`CAUSE_ECALL_USER`](#cause_ecall_user), [`CAUSE_BREAKPOINT`](#cause_breakpoint), [`CAUSE_ILLEGAL`](#cause_illegal), [`CAUSE_PAGE_EXEC`](#cause_page_exec), [`CAUSE_PAGE_LOAD`](#cause_page_load), [`CAUSE_PAGE_STORE`](#cause_page_store), [`RISCV_FRAME_BYTES`](#riscv_frame_bytes), [`RISCV_FRAME_PC`](#riscv_frame_pc), [`RISCV_FRAME_STATUS`](#riscv_frame_status), [`RISCV_FP_BYTES`](#riscv_fp_bytes), [`PORT_USER_BYTES`](#port_user_bytes), [`PORT_SWITCH_BYTES`](#port_switch_bytes), [`PORT_SWITCH_LR`](#port_switch_lr)

## Macros

<a id="riscv_text_offset"></a>

### `RISCV_TEXT_OFFSET`

`macro` | [headers/arch/riscv64/regs.h:7](../../headers/arch/riscv64/regs.h#L7)

```c
#define RISCV_TEXT_OFFSET
```

Docstring: Linux image header (Documentation/arch/riscv/boot-image-header): load offset from the start of RAM, version 0.2, "RISCV" and "RSC\x05".

---

<a id="riscv_image_version"></a>

### `RISCV_IMAGE_VERSION`

`macro` | [headers/arch/riscv64/regs.h:8](../../headers/arch/riscv64/regs.h#L8)

```c
#define RISCV_IMAGE_VERSION
```

---

<a id="riscv_image_magic"></a>

### `RISCV_IMAGE_MAGIC`

`macro` | [headers/arch/riscv64/regs.h:9](../../headers/arch/riscv64/regs.h#L9)

```c
#define RISCV_IMAGE_MAGIC
```

---

<a id="riscv_image_magic2"></a>

### `RISCV_IMAGE_MAGIC2`

`macro` | [headers/arch/riscv64/regs.h:10](../../headers/arch/riscv64/regs.h#L10)

```c
#define RISCV_IMAGE_MAGIC2
```

---

<a id="sstatus_sie"></a>

### `SSTATUS_SIE`

`macro` | [headers/arch/riscv64/regs.h:14](../../headers/arch/riscv64/regs.h#L14)

```c
#define SSTATUS_SIE
```

Docstring: sstatus: interrupts on, on after sret, trap came from the kernel, floating point usable, kernel may use program pages.

---

<a id="sstatus_spie"></a>

### `SSTATUS_SPIE`

`macro` | [headers/arch/riscv64/regs.h:15](../../headers/arch/riscv64/regs.h#L15)

```c
#define SSTATUS_SPIE
```

---

<a id="sstatus_spp"></a>

### `SSTATUS_SPP`

`macro` | [headers/arch/riscv64/regs.h:16](../../headers/arch/riscv64/regs.h#L16)

```c
#define SSTATUS_SPP
```

---

<a id="sstatus_fs_dirty"></a>

### `SSTATUS_FS_DIRTY`

`macro` | [headers/arch/riscv64/regs.h:17](../../headers/arch/riscv64/regs.h#L17)

```c
#define SSTATUS_FS_DIRTY
```

---

<a id="sstatus_sum"></a>

### `SSTATUS_SUM`

`macro` | [headers/arch/riscv64/regs.h:18](../../headers/arch/riscv64/regs.h#L18)

```c
#define SSTATUS_SUM
```

---

<a id="sstatus_user"></a>

### `SSTATUS_USER`

`macro` | [headers/arch/riscv64/regs.h:19](../../headers/arch/riscv64/regs.h#L19)

```c
#define SSTATUS_USER
```

---

<a id="sie_timer"></a>

### `SIE_TIMER`

`macro` | [headers/arch/riscv64/regs.h:21](../../headers/arch/riscv64/regs.h#L21)

```c
#define SIE_TIMER
```

---

<a id="scounteren_time"></a>

### `SCOUNTEREN_TIME`

`macro` | [headers/arch/riscv64/regs.h:23](../../headers/arch/riscv64/regs.h#L23)

```c
#define SCOUNTEREN_TIME
```

Docstring: Programs may read the time register.

---

<a id="satp_sv39"></a>

### `SATP_SV39`

`macro` | [headers/arch/riscv64/regs.h:24](../../headers/arch/riscv64/regs.h#L24)

```c
#define SATP_SV39
```

---

<a id="scause_interrupt"></a>

### `SCAUSE_INTERRUPT`

`macro` | [headers/arch/riscv64/regs.h:26](../../headers/arch/riscv64/regs.h#L26)

```c
#define SCAUSE_INTERRUPT
```

---

<a id="irq_timer"></a>

### `IRQ_TIMER`

`macro` | [headers/arch/riscv64/regs.h:27](../../headers/arch/riscv64/regs.h#L27)

```c
#define IRQ_TIMER
```

---

<a id="cause_ecall_user"></a>

### `CAUSE_ECALL_USER`

`macro` | [headers/arch/riscv64/regs.h:28](../../headers/arch/riscv64/regs.h#L28)

```c
#define CAUSE_ECALL_USER
```

---

<a id="cause_breakpoint"></a>

### `CAUSE_BREAKPOINT`

`macro` | [headers/arch/riscv64/regs.h:29](../../headers/arch/riscv64/regs.h#L29)

```c
#define CAUSE_BREAKPOINT
```

---

<a id="cause_illegal"></a>

### `CAUSE_ILLEGAL`

`macro` | [headers/arch/riscv64/regs.h:30](../../headers/arch/riscv64/regs.h#L30)

```c
#define CAUSE_ILLEGAL
```

---

<a id="cause_page_exec"></a>

### `CAUSE_PAGE_EXEC`

`macro` | [headers/arch/riscv64/regs.h:31](../../headers/arch/riscv64/regs.h#L31)

```c
#define CAUSE_PAGE_EXEC
```

---

<a id="cause_page_load"></a>

### `CAUSE_PAGE_LOAD`

`macro` | [headers/arch/riscv64/regs.h:32](../../headers/arch/riscv64/regs.h#L32)

```c
#define CAUSE_PAGE_LOAD
```

---

<a id="cause_page_store"></a>

### `CAUSE_PAGE_STORE`

`macro` | [headers/arch/riscv64/regs.h:33](../../headers/arch/riscv64/regs.h#L33)

```c
#define CAUSE_PAGE_STORE
```

---

<a id="riscv_frame_bytes"></a>

### `RISCV_FRAME_BYTES`

`macro` | [headers/arch/riscv64/regs.h:36](../../headers/arch/riscv64/regs.h#L36)

```c
#define RISCV_FRAME_BYTES
```

Docstring: 32 register slots, pc and sstatus.

---

<a id="riscv_frame_pc"></a>

### `RISCV_FRAME_PC`

`macro` | [headers/arch/riscv64/regs.h:37](../../headers/arch/riscv64/regs.h#L37)

```c
#define RISCV_FRAME_PC
```

---

<a id="riscv_frame_status"></a>

### `RISCV_FRAME_STATUS`

`macro` | [headers/arch/riscv64/regs.h:38](../../headers/arch/riscv64/regs.h#L38)

```c
#define RISCV_FRAME_STATUS
```

---

<a id="riscv_fp_bytes"></a>

### `RISCV_FP_BYTES`

`macro` | [headers/arch/riscv64/regs.h:40](../../headers/arch/riscv64/regs.h#L40)

```c
#define RISCV_FP_BYTES
```

Docstring: 32 floating-point registers and fcsr, padded to 16 bytes.

---

<a id="port_user_bytes"></a>

### `PORT_USER_BYTES`

`macro` | [headers/arch/riscv64/regs.h:42](../../headers/arch/riscv64/regs.h#L42)

```c
#define PORT_USER_BYTES
```

Docstring: Everything an entry from a program stores.

---

<a id="port_switch_bytes"></a>

### `PORT_SWITCH_BYTES`

`macro` | [headers/arch/riscv64/regs.h:45](../../headers/arch/riscv64/regs.h#L45)

```c
#define PORT_SWITCH_BYTES
```

Docstring: Frame of port_switch and the slot of its return address.

---

<a id="port_switch_lr"></a>

### `PORT_SWITCH_LR`

`macro` | [headers/arch/riscv64/regs.h:46](../../headers/arch/riscv64/regs.h#L46)

```c
#define PORT_SWITCH_LR
```

---

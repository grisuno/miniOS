# `arch/x86/bochs_vbe.c`

> Source: [arch/x86/bochs_vbe.c:1](../../arch/x86/bochs_vbe.c#L1) | language `c` | coverage 18.8% | [API index](../index.md)

Docstring: bochs_vbe.c - mode setting for the emulated display.

## Contents

- **Functions:** [`bochs_vbe_present`](#bochs_vbe_present), [`bochs_vbe_set`](#bochs_vbe_set)
- **Macros:** [`DISPI_INDEX_PORT`](#dispi_index_port), [`DISPI_DATA_PORT`](#dispi_data_port), [`DISPI_REG_ID`](#dispi_reg_id), [`DISPI_REG_XRES`](#dispi_reg_xres), [`DISPI_REG_YRES`](#dispi_reg_yres), [`DISPI_REG_BPP`](#dispi_reg_bpp), [`DISPI_REG_ENABLE`](#dispi_reg_enable), [`DISPI_REG_VIRT_W`](#dispi_reg_virt_w), [`DISPI_ID_BASE`](#dispi_id_base), [`DISPI_ID_MASK`](#dispi_id_mask), [`DISPI_OFF`](#dispi_off), [`DISPI_ON_LINEAR`](#dispi_on_linear), [`DISPI_BPP`](#dispi_bpp)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_x86_bochs_vbe_c__bochs_vbe_set(["bochs_vbe_set"])
    n_arch_x86_bochs_vbe_c__bochs_vbe_present(["bochs_vbe_present"])
    n_arch_x86_bochs_vbe_c__DISPI_BPP(["DISPI_BPP"])
    n_headers_arch_x86_hal_io_h__hal_outw["hal_io.hal_outw"]
    n_arch_x86_bochs_vbe_c__bochs_vbe_set --> n_arch_x86_bochs_vbe_c__bochs_vbe_present
    n_arch_x86_bochs_vbe_c__DISPI_BPP -.-> n_headers_arch_x86_hal_io_h__hal_outw
```

## Functions

<a id="bochs_vbe_present"></a>

### `bochs_vbe_present`

`function` | [arch/x86/bochs_vbe.c:34](../../arch/x86/bochs_vbe.c#L34)

```c
int bochs_vbe_present(void)
```

Docstring: 1 when the display answers the DISPI identifier.

**Returns:** `int`

> **Inherited:** Documentation from [`bochs_vbe_present`](#bochs_vbe_present) (headers/drivers/bochs_vbe.h:6).

*Called by:* [`bochs_vbe_set`](#bochs_vbe_set)

---

<a id="bochs_vbe_set"></a>

### `bochs_vbe_set`

`function` | [arch/x86/bochs_vbe.c:49](../../arch/x86/bochs_vbe.c#L49)

```c
int bochs_vbe_set(int w, int h, int *pitch)
```

Docstring: Switch to w x h at 32 bits.

Returns 0 and the row pitch in bytes, or -1 with the previous mode restored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `pitch` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bochs_vbe_set`](#bochs_vbe_set) (headers/drivers/bochs_vbe.h:9).

*Calls:* [`bochs_vbe_present`](#bochs_vbe_present)

---

## Macros

<a id="dispi_index_port"></a>

### `DISPI_INDEX_PORT`

`macro` | [arch/x86/bochs_vbe.c:10](../../arch/x86/bochs_vbe.c#L10)

```c
#define DISPI_INDEX_PORT
```

---

<a id="dispi_data_port"></a>

### `DISPI_DATA_PORT`

`macro` | [arch/x86/bochs_vbe.c:11](../../arch/x86/bochs_vbe.c#L11)

```c
#define DISPI_DATA_PORT
```

---

<a id="dispi_reg_id"></a>

### `DISPI_REG_ID`

`macro` | [arch/x86/bochs_vbe.c:12](../../arch/x86/bochs_vbe.c#L12)

```c
#define DISPI_REG_ID
```

---

<a id="dispi_reg_xres"></a>

### `DISPI_REG_XRES`

`macro` | [arch/x86/bochs_vbe.c:13](../../arch/x86/bochs_vbe.c#L13)

```c
#define DISPI_REG_XRES
```

---

<a id="dispi_reg_yres"></a>

### `DISPI_REG_YRES`

`macro` | [arch/x86/bochs_vbe.c:14](../../arch/x86/bochs_vbe.c#L14)

```c
#define DISPI_REG_YRES
```

---

<a id="dispi_reg_bpp"></a>

### `DISPI_REG_BPP`

`macro` | [arch/x86/bochs_vbe.c:15](../../arch/x86/bochs_vbe.c#L15)

```c
#define DISPI_REG_BPP
```

---

<a id="dispi_reg_enable"></a>

### `DISPI_REG_ENABLE`

`macro` | [arch/x86/bochs_vbe.c:16](../../arch/x86/bochs_vbe.c#L16)

```c
#define DISPI_REG_ENABLE
```

---

<a id="dispi_reg_virt_w"></a>

### `DISPI_REG_VIRT_W`

`macro` | [arch/x86/bochs_vbe.c:17](../../arch/x86/bochs_vbe.c#L17)

```c
#define DISPI_REG_VIRT_W
```

---

<a id="dispi_id_base"></a>

### `DISPI_ID_BASE`

`macro` | [arch/x86/bochs_vbe.c:18](../../arch/x86/bochs_vbe.c#L18)

```c
#define DISPI_ID_BASE
```

---

<a id="dispi_id_mask"></a>

### `DISPI_ID_MASK`

`macro` | [arch/x86/bochs_vbe.c:19](../../arch/x86/bochs_vbe.c#L19)

```c
#define DISPI_ID_MASK
```

---

<a id="dispi_off"></a>

### `DISPI_OFF`

`macro` | [arch/x86/bochs_vbe.c:20](../../arch/x86/bochs_vbe.c#L20)

```c
#define DISPI_OFF
```

---

<a id="dispi_on_linear"></a>

### `DISPI_ON_LINEAR`

`macro` | [arch/x86/bochs_vbe.c:21](../../arch/x86/bochs_vbe.c#L21)

```c
#define DISPI_ON_LINEAR
```

---

<a id="dispi_bpp"></a>

### `DISPI_BPP`

`macro` | [arch/x86/bochs_vbe.c:22](../../arch/x86/bochs_vbe.c#L22)

```c
#define DISPI_BPP
```

*Calls:* [`hal_outw`](headers.arch.x86.hal_io.h.md#hal_outw)

---

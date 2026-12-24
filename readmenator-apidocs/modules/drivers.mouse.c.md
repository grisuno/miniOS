# `drivers/mouse.c`

> Source: [drivers/mouse.c:1](../../drivers/mouse.c#L1) | language `c` | coverage 71.4% | [API index](../index.md)

Docstring: PS/2 mouse device driver (drivers/mouse.c).

## Contents

- **Functions:** [`mouse_hw_init`](#mouse_hw_init), [`wrong`](#wrong), [`mouse_disable`](#mouse_disable), [`mouse_enable`](#mouse_enable)
- **Macros:** [`MOUSE_REPLY_BUDGET_MS`](#mouse_reply_budget_ms), [`MOUSE_SILENT_REPLY_BUDGET_MS`](#mouse_silent_reply_budget_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_drivers_mouse_c__mouse_hw_init(["mouse_hw_init"])
    n_headers_arch_x86_hal_io_h__hal_inb["hal_io.hal_inb"]
    n_headers_arch_x86_hal_io_h__hal_outb["hal_io.hal_outb"]
    n_drivers_mouse_c__mouse_hw_init -.-> n_headers_arch_x86_hal_io_h__hal_inb
    n_drivers_mouse_c__mouse_hw_init -.-> n_headers_arch_x86_hal_io_h__hal_outb
```

## Functions

<a id="mouse_hw_init"></a>

### `mouse_hw_init`

`function` | [drivers/mouse.c:41](../../drivers/mouse.c#L41)

```c
void mouse_hw_init(void)
```

Docstring: Detect the wheel mouse and enable data reporting.

> **Inherited:** Documentation from [`mouse_hw_init`](#mouse_hw_init) (headers/drivers/mouse.h:11).

*Calls:* [`hal_inb`](headers.arch.x86.hal_io.h.md#hal_inb), [`hal_outb`](headers.arch.x86.hal_io.h.md#hal_outb)

---

<a id="wrong"></a>

### `wrong`

`function` | [drivers/mouse.c:88](../../drivers/mouse.c#L88)

```c
* later packet is framed wrong (a left press reads back as bit 1, * motion warps), permanently. */ mouse_write(HAL_MOUSE_CMD_RESET);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bit` | `a left press reads back as 1` |  |  |
| `warps` | `* motion` |  |  |

**Returns:** `* later packet is framed`

---

<a id="mouse_disable"></a>

### `mouse_disable`

`function` | [drivers/mouse.c:124](../../drivers/mouse.c#L124)

```c
void mouse_disable(void)
```

Docstring: Disable mouse data reporting.

> **Inherited:** Documentation from [`mouse_disable`](#mouse_disable) (headers/drivers/mouse.h:14).

---

<a id="mouse_enable"></a>

### `mouse_enable`

`function` | [drivers/mouse.c:125](../../drivers/mouse.c#L125)

```c
void mouse_enable(void)
```

Docstring: Enable mouse data reporting.

> **Inherited:** Documentation from [`mouse_enable`](#mouse_enable) (headers/drivers/mouse.h:17).

---

## Macros

<a id="mouse_reply_budget_ms"></a>

### `MOUSE_REPLY_BUDGET_MS`

`macro` | [drivers/mouse.c:16](../../drivers/mouse.c#L16)

```c
#define MOUSE_REPLY_BUDGET_MS
```

Every wait is deadline-bounded through port_wait_mask (see kernel.h): the old bare 100k-spin polls burned ~200 ms of KVM VM-exits per wait and mouse_hw_init issues dozens of them (measured 5 s of boot).

100 ms is generous: a real controller answers in microseconds.

---

<a id="mouse_silent_reply_budget_ms"></a>

### `MOUSE_SILENT_REPLY_BUDGET_MS`

`macro` | [drivers/mouse.c:17](../../drivers/mouse.c#L17)

```c
#define MOUSE_SILENT_REPLY_BUDGET_MS
```

---

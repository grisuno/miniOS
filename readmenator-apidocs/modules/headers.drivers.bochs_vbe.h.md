# `headers/drivers/bochs_vbe.h`

> Source: [headers/drivers/bochs_vbe.h:1](../../headers/drivers/bochs_vbe.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: bochs_vbe.h - DISPI mode setting (QEMU, Bochs, VirtualBox).

## Contents

- **Functions:** [`bochs_vbe_present`](#bochs_vbe_present), [`bochs_vbe_set`](#bochs_vbe_set)

## Functions

<a id="bochs_vbe_present"></a>

### `bochs_vbe_present`

`function` | [headers/drivers/bochs_vbe.h:6](../../headers/drivers/bochs_vbe.h#L6)

```c
int bochs_vbe_present(void);
```

Docstring: 1 when the display answers the DISPI identifier.

**Returns:** `int`

---

<a id="bochs_vbe_set"></a>

### `bochs_vbe_set`

`function` | [headers/drivers/bochs_vbe.h:9](../../headers/drivers/bochs_vbe.h#L9)

```c
int bochs_vbe_set(int w, int h, int *pitch);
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

*Called by:* [`vga_fb_set_resolution`](kernel.vga_fb.c.md#vga_fb_set_resolution)

---

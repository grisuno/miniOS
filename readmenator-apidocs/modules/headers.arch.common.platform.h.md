# `headers/arch/common/platform.h`

> Source: [headers/arch/common/platform.h:1](../../headers/arch/common/platform.h#L1) | language `h` | coverage 90.0% | [API index](../index.md)

Docstring: Platform services every device-tree port shares.

## Contents

- **Functions:** [`arch_ram_top`](#arch_ram_top), [`arch_text_cursor_move`](#arch_text_cursor_move), [`arch_text_cursor_show`](#arch_text_cursor_show), [`arch_palette_read`](#arch_palette_read), [`arch_palette_write`](#arch_palette_write), [`arch_fill_quads`](#arch_fill_quads)
- **Macros:** [`ARCH_TEXT_CELLS`](#arch_text_cells), [`ARCH_TEXT_BASE`](#arch_text_base), [`ARCH_HEAP_BASE`](#arch_heap_base)
- **Variables:** [`port_text_cells`](#port_text_cells), [`port_heap_start`](#port_heap_start)

## Functions

<a id="arch_ram_top"></a>

### `arch_ram_top`

`function` | [headers/arch/common/platform.h:21](../../headers/arch/common/platform.h#L21)

```c
unsigned long arch_ram_top(void);
```

Docstring: End of the RAM bank the kernel runs in (arch/common/memory.c).

**Returns:** `unsigned long`

---

<a id="arch_text_cursor_move"></a>

### `arch_text_cursor_move`

`function` `inline` `static` | [headers/arch/common/platform.h:23](../../headers/arch/common/platform.h#L23)

```c
static inline void arch_text_cursor_move(unsigned short pos)
```

Docstring: Move the hardware text cursor to a cell offset.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pos` | `unsigned short` |  |  |

> **Inherited:** Documentation from [`arch_text_cursor_move`](#arch_text_cursor_move) (headers/arch/x86/platform.h:32).

---

<a id="arch_text_cursor_show"></a>

### `arch_text_cursor_show`

`function` `inline` `static` | [headers/arch/common/platform.h:27](../../headers/arch/common/platform.h#L27)

```c
static inline void arch_text_cursor_show(int on)
```

Docstring: Show or hide the hardware text cursor.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

> **Inherited:** Documentation from [`arch_text_cursor_show`](#arch_text_cursor_show) (headers/arch/x86/platform.h:40).

---

<a id="arch_palette_read"></a>

### `arch_palette_read`

`function` `inline` `static` | [headers/arch/common/platform.h:32](../../headers/arch/common/platform.h#L32)

```c
static inline void arch_palette_read(unsigned char pal[768])
```

Docstring: No indexed display mode exists: report a grey ramp.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pal` | `unsigned char [768]` |  |  |

---

<a id="arch_palette_write"></a>

### `arch_palette_write`

`function` `inline` `static` | [headers/arch/common/platform.h:38](../../headers/arch/common/platform.h#L38)

```c
static inline void arch_palette_write(int first, const unsigned char *rgb, int count)
```

Docstring: No indexed display mode: nothing to load.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `first` | `int` |  |  |
| `rgb` | `unsigned char *` |  |  |
| `count` | `int` |  |  |

---

<a id="arch_fill_quads"></a>

### `arch_fill_quads`

`function` `inline` `static` | [headers/arch/common/platform.h:46](../../headers/arch/common/platform.h#L46)

```c
static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)
```

Docstring: Store q copies of a 64-bit pattern; returns the end.

Works at any alignment, fastest at eight bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `pat` | `unsigned long` |  |  |
| `q` | `unsigned long` |  |  |

**Returns:** `void *`

---

## Macros

<a id="arch_text_cells"></a>

### `ARCH_TEXT_CELLS`

`macro` | [headers/arch/common/platform.h:10](../../headers/arch/common/platform.h#L10)

```c
#define ARCH_TEXT_CELLS
```

---

<a id="arch_text_base"></a>

### `ARCH_TEXT_BASE`

`macro` | [headers/arch/common/platform.h:14](../../headers/arch/common/platform.h#L14)

```c
#define ARCH_TEXT_BASE
```

Docstring: VGA text buffer.

> **Inherited:** Documentation from [`ARCH_TEXT_BASE`](#arch_text_base) (headers/arch/x86/platform.h:16).

---

<a id="arch_heap_base"></a>

### `ARCH_HEAP_BASE`

`macro` | [headers/arch/common/platform.h:18](../../headers/arch/common/platform.h#L18)

```c
#define ARCH_HEAP_BASE
```

Docstring: Kernel heap window.

> **Inherited:** Documentation from [`ARCH_HEAP_BASE`](#arch_heap_base) (headers/arch/x86/platform.h:18).

---

## Variables

<a id="port_text_cells"></a>

### `port_text_cells`

`variable` `extern` | [headers/arch/common/platform.h:13](../../headers/arch/common/platform.h#L13)

```c
extern volatile char port_text_cells[ARCH_TEXT_CELLS * 2];
```

Docstring: Off-screen stand-in for the text-mode buffer (arch/common/memory.c).

---

<a id="port_heap_start"></a>

### `port_heap_start`

`variable` `extern` | [headers/arch/common/platform.h:17](../../headers/arch/common/platform.h#L17)

```c
extern char port_heap_start[];
```

Docstring: First byte past the kernel image, from the linker script.

---

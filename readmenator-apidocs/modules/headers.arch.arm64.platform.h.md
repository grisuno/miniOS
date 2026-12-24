# `headers/arch/arm64/platform.h`

> Source: [headers/arch/arm64/platform.h:1](../../headers/arch/arm64/platform.h#L1) | language `h` | coverage 91.7% | [API index](../index.md)

Docstring: AArch64 platform services behind architecture-neutral names.

## Contents

- **Functions:** [`arch_ram_top`](#arch_ram_top), [`arch_text_cursor_move`](#arch_text_cursor_move), [`arch_text_cursor_show`](#arch_text_cursor_show), [`arch_palette_read`](#arch_palette_read), [`arch_palette_write`](#arch_palette_write), [`arch_copy_bytes`](#arch_copy_bytes), [`arch_fill_quads`](#arch_fill_quads)
- **Macros:** [`ARCH_NAME`](#arch_name), [`ARCH_TEXT_CELLS`](#arch_text_cells), [`ARCH_TEXT_BASE`](#arch_text_base), [`ARCH_HEAP_BASE`](#arch_heap_base)
- **Variables:** [`arm64_text_cells`](#arm64_text_cells), [`arm64_heap_start`](#arm64_heap_start)

## Functions

<a id="arch_ram_top"></a>

### `arch_ram_top`

`function` | [headers/arch/arm64/platform.h:24](../../headers/arch/arm64/platform.h#L24)

```c
unsigned long arch_ram_top(void);
```

Docstring: End of the RAM bank the kernel runs in (platform.c).

**Returns:** `unsigned long`

---

<a id="arch_text_cursor_move"></a>

### `arch_text_cursor_move`

`function` `inline` `static` | [headers/arch/arm64/platform.h:26](../../headers/arch/arm64/platform.h#L26)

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

`function` `inline` `static` | [headers/arch/arm64/platform.h:30](../../headers/arch/arm64/platform.h#L30)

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

`function` `inline` `static` | [headers/arch/arm64/platform.h:35](../../headers/arch/arm64/platform.h#L35)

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

`function` `inline` `static` | [headers/arch/arm64/platform.h:41](../../headers/arch/arm64/platform.h#L41)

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

<a id="arch_copy_bytes"></a>

### `arch_copy_bytes`

`function` `inline` `static` | [headers/arch/arm64/platform.h:50](../../headers/arch/arm64/platform.h#L50)

```c
static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)
```

Docstring: Copy n bytes between areas that do not overlap, 16 at a time when both are aligned: the display memory accepts any size, but the kernel is built for strict alignment.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

---

<a id="arch_fill_quads"></a>

### `arch_fill_quads`

`function` `inline` `static` | [headers/arch/arm64/platform.h:73](../../headers/arch/arm64/platform.h#L73)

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

<a id="arch_name"></a>

### `ARCH_NAME`

`macro` | [headers/arch/arm64/platform.h:11](../../headers/arch/arm64/platform.h#L11)

```c
#define ARCH_NAME
```

Docstring: Name reported by minifetch and uname.

---

<a id="arch_text_cells"></a>

### `ARCH_TEXT_CELLS`

`macro` | [headers/arch/arm64/platform.h:13](../../headers/arch/arm64/platform.h#L13)

```c
#define ARCH_TEXT_CELLS
```

---

<a id="arch_text_base"></a>

### `ARCH_TEXT_BASE`

`macro` | [headers/arch/arm64/platform.h:17](../../headers/arch/arm64/platform.h#L17)

```c
#define ARCH_TEXT_BASE
```

Docstring: VGA text buffer.

> **Inherited:** Documentation from [`ARCH_TEXT_BASE`](#arch_text_base) (headers/arch/x86/platform.h:16).

---

<a id="arch_heap_base"></a>

### `ARCH_HEAP_BASE`

`macro` | [headers/arch/arm64/platform.h:21](../../headers/arch/arm64/platform.h#L21)

```c
#define ARCH_HEAP_BASE
```

Docstring: Kernel heap window.

> **Inherited:** Documentation from [`ARCH_HEAP_BASE`](#arch_heap_base) (headers/arch/x86/platform.h:18).

---

## Variables

<a id="arm64_text_cells"></a>

### `arm64_text_cells`

`variable` `extern` | [headers/arch/arm64/platform.h:16](../../headers/arch/arm64/platform.h#L16)

```c
extern volatile char arm64_text_cells[ARCH_TEXT_CELLS * 2];
```

Docstring: Off-screen stand-in for the text-mode buffer (platform.c).

---

<a id="arm64_heap_start"></a>

### `arm64_heap_start`

`variable` `extern` | [headers/arch/arm64/platform.h:20](../../headers/arch/arm64/platform.h#L20)

```c
extern char arm64_heap_start[];
```

Docstring: First byte past the kernel image, from the linker script.

---

# `headers/arch/x86/platform.h`

> Source: [headers/arch/x86/platform.h:1](../../headers/arch/x86/platform.h#L1) | language `h` | coverage 52.4% | [API index](../index.md)

Docstring: PC platform services behind architecture-neutral names.

## Contents

- **Functions:** [`arch_text_cursor_move`](#arch_text_cursor_move), [`arch_text_cursor_show`](#arch_text_cursor_show), [`arch_palette_read`](#arch_palette_read), [`arch_palette_write`](#arch_palette_write), [`arch_ram_top`](#arch_ram_top), [`arch_copy_bytes`](#arch_copy_bytes), [`arch_fill_quads`](#arch_fill_quads)
- **Macros:** [`ARCH_NAME`](#arch_name), [`ARCH_TEXT_BASE`](#arch_text_base), [`ARCH_HEAP_BASE`](#arch_heap_base), [`VGA_CRTC_INDEX`](#vga_crtc_index), [`VGA_CRTC_DATA`](#vga_crtc_data), [`VGA_CRTC_CURSOR_START`](#vga_crtc_cursor_start), [`VGA_CRTC_CURSOR_HI`](#vga_crtc_cursor_hi), [`VGA_CRTC_CURSOR_LO`](#vga_crtc_cursor_lo), [`VGA_CRTC_CURSOR_OFF`](#vga_crtc_cursor_off), [`VGA_DAC_READ_INDEX`](#vga_dac_read_index), [`VGA_DAC_WRITE_INDEX`](#vga_dac_write_index), [`VGA_DAC_DATA`](#vga_dac_data), [`VGA_DAC_BYTES`](#vga_dac_bytes)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_arch_x86_platform_h__arch_text_cursor_move(["arch_text_cursor_move"])
    n_headers_arch_x86_port_io_h__outb["port_io.outb"]
    n_headers_arch_x86_platform_h__arch_text_cursor_show(["arch_text_cursor_show"])
    n_headers_arch_x86_port_io_h__inb["port_io.inb"]
    n_headers_arch_x86_platform_h__arch_palette_read(["arch_palette_read"])
    n_headers_arch_x86_platform_h__arch_palette_write(["arch_palette_write"])
    n_headers_arch_x86_platform_h__arch_ram_top(["arch_ram_top"])
    n_headers_arch_x86_platform_h__arch_text_cursor_move -.-> n_headers_arch_x86_port_io_h__outb
    n_headers_arch_x86_platform_h__arch_text_cursor_show -.-> n_headers_arch_x86_port_io_h__inb
    n_headers_arch_x86_platform_h__arch_text_cursor_show -.-> n_headers_arch_x86_port_io_h__outb
    n_headers_arch_x86_platform_h__arch_palette_read -.-> n_headers_arch_x86_port_io_h__inb
    n_headers_arch_x86_platform_h__arch_palette_read -.-> n_headers_arch_x86_port_io_h__outb
    n_headers_arch_x86_platform_h__arch_palette_write -.-> n_headers_arch_x86_port_io_h__outb
    n_headers_arch_x86_platform_h__arch_ram_top -.-> n_headers_arch_x86_port_io_h__inb
    n_headers_arch_x86_platform_h__arch_ram_top -.-> n_headers_arch_x86_port_io_h__outb
```

## Functions

<a id="arch_text_cursor_move"></a>

### `arch_text_cursor_move`

`function` `inline` `static` | [headers/arch/x86/platform.h:32](../../headers/arch/x86/platform.h#L32)

```c
static inline void arch_text_cursor_move(unsigned short pos)
```

Docstring: Move the hardware text cursor to a cell offset.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pos` | `unsigned short` |  |  |

*Calls:* [`outb`](headers.arch.x86.port_io.h.md#outb)

---

<a id="arch_text_cursor_show"></a>

### `arch_text_cursor_show`

`function` `inline` `static` | [headers/arch/x86/platform.h:40](../../headers/arch/x86/platform.h#L40)

```c
static inline void arch_text_cursor_show(int on)
```

Docstring: Show or hide the hardware text cursor.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

*Calls:* [`inb`](headers.arch.x86.port_io.h.md#inb), [`outb`](headers.arch.x86.port_io.h.md#outb)

---

<a id="arch_palette_read"></a>

### `arch_palette_read`

`function` `inline` `static` | [headers/arch/x86/platform.h:49](../../headers/arch/x86/platform.h#L49)

```c
static inline void arch_palette_read(unsigned char pal[VGA_DAC_BYTES])
```

Docstring: Read the 256-entry DAC palette, three bytes per entry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `VGA_DAC_BYTES` | `unsigned char pal[ ]` |  |  |

*Calls:* [`inb`](headers.arch.x86.port_io.h.md#inb), [`outb`](headers.arch.x86.port_io.h.md#outb)

---

<a id="arch_palette_write"></a>

### `arch_palette_write`

`function` `inline` `static` | [headers/arch/x86/platform.h:57](../../headers/arch/x86/platform.h#L57)

```c
static inline void arch_palette_write(int first, const unsigned char *rgb, int count)
```

Docstring: Load count DAC entries from first on; 8-bit RGB triples are reduced to the six bits the DAC holds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `first` | `int` |  |  |
| `rgb` | `unsigned char *` |  |  |
| `count` | `int` |  |  |

*Calls:* [`outb`](headers.arch.x86.port_io.h.md#outb)

---

<a id="arch_ram_top"></a>

### `arch_ram_top`

`function` `inline` `static` | [headers/arch/x86/platform.h:66](../../headers/arch/x86/platform.h#L66)

```c
static inline unsigned long arch_ram_top(void)
```

Docstring: End of installed RAM from the CMOS extended-memory count (the identity map covers the first gigabyte).

0 when the firmware left the count empty.

**Returns:** `unsigned long`

*Calls:* [`inb`](headers.arch.x86.port_io.h.md#inb), [`outb`](headers.arch.x86.port_io.h.md#outb)

---

<a id="arch_copy_bytes"></a>

### `arch_copy_bytes`

`function` `inline` `static` | [headers/arch/x86/platform.h:79](../../headers/arch/x86/platform.h#L79)

```c
static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)
```

Docstring: Copy n bytes between areas that do not overlap: quadwords first, an eighth of the iterations, which is what matters under an emulator that runs every string iteration as its own step, then the byte tail.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

---

<a id="arch_fill_quads"></a>

### `arch_fill_quads`

`function` `inline` `static` | [headers/arch/x86/platform.h:87](../../headers/arch/x86/platform.h#L87)

```c
static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)
```

Docstring: Store q copies of a 64-bit pattern; returns the end.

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

`macro` | [headers/arch/x86/platform.h:10](../../headers/arch/x86/platform.h#L10)

```c
#define ARCH_NAME
```

Docstring: Name reported by minifetch and uname.

---

<a id="arch_text_base"></a>

### `ARCH_TEXT_BASE`

`macro` | [headers/arch/x86/platform.h:16](../../headers/arch/x86/platform.h#L16)

```c
#define ARCH_TEXT_BASE
```

Docstring: VGA text buffer.

---

<a id="arch_heap_base"></a>

### `ARCH_HEAP_BASE`

`macro` | [headers/arch/x86/platform.h:18](../../headers/arch/x86/platform.h#L18)

```c
#define ARCH_HEAP_BASE
```

Docstring: Kernel heap window.

---

<a id="vga_crtc_index"></a>

### `VGA_CRTC_INDEX`

`macro` | [headers/arch/x86/platform.h:20](../../headers/arch/x86/platform.h#L20)

```c
#define VGA_CRTC_INDEX
```

---

<a id="vga_crtc_data"></a>

### `VGA_CRTC_DATA`

`macro` | [headers/arch/x86/platform.h:21](../../headers/arch/x86/platform.h#L21)

```c
#define VGA_CRTC_DATA
```

---

<a id="vga_crtc_cursor_start"></a>

### `VGA_CRTC_CURSOR_START`

`macro` | [headers/arch/x86/platform.h:22](../../headers/arch/x86/platform.h#L22)

```c
#define VGA_CRTC_CURSOR_START
```

---

<a id="vga_crtc_cursor_hi"></a>

### `VGA_CRTC_CURSOR_HI`

`macro` | [headers/arch/x86/platform.h:23](../../headers/arch/x86/platform.h#L23)

```c
#define VGA_CRTC_CURSOR_HI
```

---

<a id="vga_crtc_cursor_lo"></a>

### `VGA_CRTC_CURSOR_LO`

`macro` | [headers/arch/x86/platform.h:24](../../headers/arch/x86/platform.h#L24)

```c
#define VGA_CRTC_CURSOR_LO
```

---

<a id="vga_crtc_cursor_off"></a>

### `VGA_CRTC_CURSOR_OFF`

`macro` | [headers/arch/x86/platform.h:25](../../headers/arch/x86/platform.h#L25)

```c
#define VGA_CRTC_CURSOR_OFF
```

---

<a id="vga_dac_read_index"></a>

### `VGA_DAC_READ_INDEX`

`macro` | [headers/arch/x86/platform.h:26](../../headers/arch/x86/platform.h#L26)

```c
#define VGA_DAC_READ_INDEX
```

---

<a id="vga_dac_write_index"></a>

### `VGA_DAC_WRITE_INDEX`

`macro` | [headers/arch/x86/platform.h:27](../../headers/arch/x86/platform.h#L27)

```c
#define VGA_DAC_WRITE_INDEX
```

---

<a id="vga_dac_data"></a>

### `VGA_DAC_DATA`

`macro` | [headers/arch/x86/platform.h:28](../../headers/arch/x86/platform.h#L28)

```c
#define VGA_DAC_DATA
```

---

<a id="vga_dac_bytes"></a>

### `VGA_DAC_BYTES`

`macro` | [headers/arch/x86/platform.h:29](../../headers/arch/x86/platform.h#L29)

```c
#define VGA_DAC_BYTES
```

---

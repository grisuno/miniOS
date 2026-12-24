# `headers/ui_font.h`

> Source: [headers/ui_font.h:1](../../headers/ui_font.h#L1) | language `h` | coverage 55.0% | [API index](../index.md)

Docstring: ui_font.h -- antialiased interface font (docs/spec/desktop.md,

## Contents

- **Structs:** [`ui_font_t`](#ui_font_t)
- **Functions:** [`ui_font_u16`](#ui_font_u16), [`ui_font_u32`](#ui_font_u32), [`ui_font_parse`](#ui_font_parse), [`ui_font_glyph`](#ui_font_glyph), [`ui_font_is_cell`](#ui_font_is_cell), [`term_font_glyph`](#term_font_glyph), [`ui_text_height`](#ui_text_height), [`ui_text_width`](#ui_text_width), [`ui_text`](#ui_text)
- **Macros:** [`UI_FONT_PATH`](#ui_font_path), [`TERM_FONT_PATH`](#term_font_path), [`TERM_FONT_W`](#term_font_w), [`UI_FONT_MAX_BYTES`](#ui_font_max_bytes), [`UI_FONT_HEADER`](#ui_font_header), [`UI_FONT_GLYPH_REC`](#ui_font_glyph_rec), [`UI_FONT_MAX_CELL`](#ui_font_max_cell), [`UI_FONT_ASCII_FIRST`](#ui_font_ascii_first), [`UI_FONT_LATIN_FIRST`](#ui_font_latin_first)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_ui_font_h__ui_font_u32(["ui_font_u32"])
    n_headers_ui_font_h__ui_font_u16(["ui_font_u16"])
    n_headers_ui_font_h__ui_font_parse(["ui_font_parse"])
    n_headers_ui_font_h__ui_font_glyph(["ui_font_glyph"])
    n_headers_ui_font_h__ui_font_u32 --> n_headers_ui_font_h__ui_font_u16
    n_headers_ui_font_h__ui_font_parse --> n_headers_ui_font_h__ui_font_u16
    n_headers_ui_font_h__ui_font_parse --> n_headers_ui_font_h__ui_font_u32
    n_headers_ui_font_h__ui_font_glyph --> n_headers_ui_font_h__ui_font_u32
```

## Structs

<a id="ui_font_t"></a>

### `ui_font_t`

`struct` | [headers/ui_font.h:24](../../headers/ui_font.h#L24)

```c
typedef struct
```

Docstring: A validated view of a font file in memory.

---

## Functions

<a id="ui_font_u16"></a>

### `ui_font_u16`

`function` `inline` `static` | [headers/ui_font.h:33](../../headers/ui_font.h#L33)

```c
static inline unsigned ui_font_u16(const unsigned char *p)
```

Docstring: Little-endian field reads, alignment free.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned char *` |  |  |

**Returns:** `unsigned`

*Called by:* [`ui_font_parse`](#ui_font_parse), [`ui_font_u32`](#ui_font_u32)

---

<a id="ui_font_u32"></a>

### `ui_font_u32`

`function` `inline` `static` | [headers/ui_font.h:36](../../headers/ui_font.h#L36)

```c
static inline unsigned ui_font_u32(const unsigned char *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned char *` |  |  |

**Returns:** `unsigned`

*Calls:* [`ui_font_u16`](#ui_font_u16)

*Called by:* [`ui_font_glyph`](#ui_font_glyph), [`ui_font_parse`](#ui_font_parse)

---

<a id="ui_font_parse"></a>

### `ui_font_parse`

`function` `inline` `static` | [headers/ui_font.h:42](../../headers/ui_font.h#L42)

```c
static inline int ui_font_parse(const unsigned char *blob, unsigned long len, ui_font_t *f)
```

Docstring: Validate a whole font file: magic, bounds of the glyph table and of every glyph's rows.

Returns 1 and fills f, or 0 leaving it alone.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `unsigned char *` |  |  |
| `len` | `unsigned long` |  |  |
| `f` | `ui_font_t *` |  |  |

**Returns:** `int`

*Calls:* [`ui_font_u16`](#ui_font_u16), [`ui_font_u32`](#ui_font_u32)

*Called by:* [`UI_FONT_ABSENT`](kernel.ui_font.c.md#ui_font_absent), [`nk_ui_font`](progs.nuklear.nuklear_minios.c.md#nk_ui_font)

---

<a id="ui_font_glyph"></a>

### `ui_font_glyph`

`function` `const` `inline` `static` | [headers/ui_font.h:67](../../headers/ui_font.h#L67)

```c
static inline const unsigned char *ui_font_glyph(const ui_font_t *f, unsigned long cp, unsigned *adv)
```

Docstring: Coverage rows and advance of a code point; an unknown one answers the question mark.

Returns 0 when even that is missing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `ui_font_t *` |  |  |
| `cp` | `unsigned long` |  |  |
| `adv` | `unsigned *` |  |  |

**Returns:** `unsigned char *`

*Calls:* [`ui_font_u32`](#ui_font_u32)

*Called by:* [`term_font_glyph`](kernel.ui_font.c.md#term_font_glyph), [`ui_text`](kernel.ui_font.c.md#ui_text), [`ui_text_width`](kernel.ui_font.c.md#ui_text_width)

---

<a id="ui_font_is_cell"></a>

### `ui_font_is_cell`

`function` `inline` `static` | [headers/ui_font.h:85](../../headers/ui_font.h#L85)

```c
static inline int ui_font_is_cell(const ui_font_t *f, unsigned w, unsigned h)
```

Docstring: 1 when every glyph fills a w by h cell, 1 only then: terminal cells are painted without asking each glyph for its width.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `ui_font_t *` |  |  |
| `w` | `unsigned` |  |  |
| `h` | `unsigned` |  |  |

**Returns:** `int`

*Called by:* [`term_font_glyph`](kernel.ui_font.c.md#term_font_glyph)

---

<a id="term_font_glyph"></a>

### `term_font_glyph`

`function` `const` | [headers/ui_font.h:95](../../headers/ui_font.h#L95)

```c
const unsigned char *term_font_glyph(unsigned long cp);
```

Docstring: Coverage of a code point in the terminal font, TERM_FONT_W by TERM_FONT_H bytes; 0 when the font lacks it or is not installed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cp` | `unsigned long` |  |  |

**Returns:** `unsigned char *`

---

<a id="ui_text_height"></a>

### `ui_text_height`

`function` | [headers/ui_font.h:98](../../headers/ui_font.h#L98)

```c
int ui_text_height(void);
```

Docstring: Line height of interface text in pixels.

**Returns:** `int`

*Called by:* [`startmenu_draw`](kernel.startmenu.c.md#startmenu_draw)

---

<a id="ui_text_width"></a>

### `ui_text_width`

`function` | [headers/ui_font.h:100](../../headers/ui_font.h#L100)

```c
int ui_text_width(const char *s);
```

Docstring: Width of a UTF-8 string in pixels.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`TB_GFX_TITLE_PX`](kernel.vga_fb.c.md#tb_gfx_title_px)

---

<a id="ui_text"></a>

### `ui_text`

`function` | [headers/ui_font.h:103](../../headers/ui_font.h#L103)

```c
int ui_text(int x, int y, int max_w, const char *s, unsigned long rgb);
```

Docstring: Draw UTF-8 text over whatever is there, cut at max_w pixels (0 means no limit). rgb is 0xRRGGBB.

Returns the width drawn.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `max_w` | `int` |  |  |
| `s` | `char *` |  |  |
| `rgb` | `unsigned long` |  |  |

**Returns:** `int`

---

## Macros

<a id="ui_font_path"></a>

### `UI_FONT_PATH`

`macro` | [headers/ui_font.h:11](../../headers/ui_font.h#L11)

```c
#define UI_FONT_PATH
```

---

<a id="term_font_path"></a>

### `TERM_FONT_PATH`

`macro` | [headers/ui_font.h:13](../../headers/ui_font.h#L13)

```c
#define TERM_FONT_PATH
```

Docstring: Terminal text: the same format with every glyph one cell.

---

<a id="term_font_w"></a>

### `TERM_FONT_W`

`macro` | [headers/ui_font.h:14](../../headers/ui_font.h#L14)

```c
#define TERM_FONT_W
```

---

<a id="ui_font_max_bytes"></a>

### `UI_FONT_MAX_BYTES`

`macro` | [headers/ui_font.h:16](../../headers/ui_font.h#L16)

```c
#define UI_FONT_MAX_BYTES
```

---

<a id="ui_font_header"></a>

### `UI_FONT_HEADER`

`macro` | [headers/ui_font.h:17](../../headers/ui_font.h#L17)

```c
#define UI_FONT_HEADER
```

---

<a id="ui_font_glyph_rec"></a>

### `UI_FONT_GLYPH_REC`

`macro` | [headers/ui_font.h:18](../../headers/ui_font.h#L18)

```c
#define UI_FONT_GLYPH_REC
```

---

<a id="ui_font_max_cell"></a>

### `UI_FONT_MAX_CELL`

`macro` | [headers/ui_font.h:19](../../headers/ui_font.h#L19)

```c
#define UI_FONT_MAX_CELL
```

---

<a id="ui_font_ascii_first"></a>

### `UI_FONT_ASCII_FIRST`

`macro` | [headers/ui_font.h:20](../../headers/ui_font.h#L20)

```c
#define UI_FONT_ASCII_FIRST
```

---

<a id="ui_font_latin_first"></a>

### `UI_FONT_LATIN_FIRST`

`macro` | [headers/ui_font.h:21](../../headers/ui_font.h#L21)

```c
#define UI_FONT_LATIN_FIRST
```

---

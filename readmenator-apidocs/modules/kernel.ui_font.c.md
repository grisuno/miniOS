# `kernel/ui_font.c`

> Source: [kernel/ui_font.c:1](../../kernel/ui_font.c#L1) | language `c` | coverage 62.5% | [API index](../index.md)

Docstring: ui_font.c -- interface text for the desktop (ui_font.h).

## Contents

- **Functions:** [`term_font_glyph`](#term_font_glyph), [`ui_text_height`](#ui_text_height), [`ui_text_width`](#ui_text_width), [`ui_text`](#ui_text)
- **Macros:** [`UI_FONT_UNTRIED`](#ui_font_untried), [`UI_FONT_READY`](#ui_font_ready), [`UI_FONT_ABSENT`](#ui_font_absent)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_ui_font_c__UI_FONT_ABSENT(["UI_FONT_ABSENT"])
    n_headers_ui_font_h__ui_font_parse["ui_font.ui_font_parse"]
    n_kernel_ui_font_c__term_font_glyph(["term_font_glyph"])
    n_headers_ui_font_h__ui_font_glyph["ui_font.ui_font_glyph"]
    n_headers_ui_font_h__ui_font_is_cell["ui_font.ui_font_is_cell"]
    n_kernel_ui_font_c__ui_text_width(["ui_text_width"])
    n_progs_utf8_h__utf8_next["utf8.utf8_next"]
    n_kernel_ui_font_c__ui_text(["ui_text"])
    n_kernel_ui_font_c__UI_FONT_ABSENT -.-> n_headers_ui_font_h__ui_font_parse
    n_kernel_ui_font_c__term_font_glyph -.-> n_headers_ui_font_h__ui_font_glyph
    n_kernel_ui_font_c__term_font_glyph -.-> n_headers_ui_font_h__ui_font_is_cell
    n_kernel_ui_font_c__ui_text_width -.-> n_headers_ui_font_h__ui_font_glyph
    n_kernel_ui_font_c__ui_text_width -.-> n_progs_utf8_h__utf8_next
    n_kernel_ui_font_c__ui_text -.-> n_headers_ui_font_h__ui_font_glyph
    n_kernel_ui_font_c__ui_text -.-> n_progs_utf8_h__utf8_next
```

## Functions

<a id="term_font_glyph"></a>

### `term_font_glyph`

`function` `const` | [kernel/ui_font.c:49](../../kernel/ui_font.c#L49)

```c
const unsigned char *term_font_glyph(unsigned long cp)
```

Docstring: Coverage of a code point in the terminal font, TERM_FONT_W by TERM_FONT_H bytes; 0 when the font lacks it or is not installed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cp` | `unsigned long` |  |  |

**Returns:** `unsigned char *`

> **Inherited:** Documentation from [`term_font_glyph`](#term_font_glyph) (headers/ui_font.h:95).

*Calls:* [`ui_font_glyph`](headers.ui_font.h.md#ui_font_glyph), [`ui_font_is_cell`](headers.ui_font.h.md#ui_font_is_cell)

---

<a id="ui_text_height"></a>

### `ui_text_height`

`function` | [kernel/ui_font.c:59](../../kernel/ui_font.c#L59)

```c
int ui_text_height(void)
```

Docstring: Line height of interface text in pixels.

**Returns:** `int`

> **Inherited:** Documentation from [`ui_text_height`](#ui_text_height) (headers/ui_font.h:98).

---

<a id="ui_text_width"></a>

### `ui_text_width`

`function` | [kernel/ui_font.c:63](../../kernel/ui_font.c#L63)

```c
int ui_text_width(const char *s)
```

Docstring: Width of a UTF-8 string in pixels.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ui_text_width`](#ui_text_width) (headers/ui_font.h:100).

*Calls:* [`ui_font_glyph`](headers.ui_font.h.md#ui_font_glyph), [`utf8_next`](progs.utf8.h.md#utf8_next)

---

<a id="ui_text"></a>

### `ui_text`

`function` | [kernel/ui_font.c:100](../../kernel/ui_font.c#L100)

```c
int ui_text(int x, int y, int max_w, const char *s, unsigned long rgb)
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

> **Inherited:** Documentation from [`ui_text`](#ui_text) (headers/ui_font.h:103).

*Calls:* [`ui_font_glyph`](headers.ui_font.h.md#ui_font_glyph), [`utf8_next`](progs.utf8.h.md#utf8_next)

---

## Macros

<a id="ui_font_untried"></a>

### `UI_FONT_UNTRIED`

`macro` | [kernel/ui_font.c:16](../../kernel/ui_font.c#L16)

```c
#define UI_FONT_UNTRIED
```

---

<a id="ui_font_ready"></a>

### `UI_FONT_READY`

`macro` | [kernel/ui_font.c:17](../../kernel/ui_font.c#L17)

```c
#define UI_FONT_READY
```

---

<a id="ui_font_absent"></a>

### `UI_FONT_ABSENT`

`macro` | [kernel/ui_font.c:18](../../kernel/ui_font.c#L18)

```c
#define UI_FONT_ABSENT
```

*Calls:* [`ui_font_parse`](headers.ui_font.h.md#ui_font_parse)

---

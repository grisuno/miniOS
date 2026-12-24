# `progs/utf8.h`

> Source: [progs/utf8.h:1](../../progs/utf8.h#L1) | language `h` | coverage 81.8% | [API index](../index.md)

Docstring: UTF-8 decoding with a Latin-1 fallback, shared by the kernel

## Contents

- **Functions:** [`utf8_next`](#utf8_next), [`utf8_len`](#utf8_len)
- **Macros:** [`UTF8_CP_MAX`](#utf8_cp_max), [`UTF8_2_MIN`](#utf8_2_min), [`UTF8_3_MIN`](#utf8_3_min), [`UTF8_4_MIN`](#utf8_4_min), [`UTF8_SURR_MIN`](#utf8_surr_min), [`UTF8_SURR_MAX`](#utf8_surr_max), [`UTF8_CONT_MASK`](#utf8_cont_mask), [`UTF8_CONT_BITS`](#utf8_cont_bits)

## Functions

<a id="utf8_next"></a>

### `utf8_next`

`function` `inline` `static` | [progs/utf8.h:43](../../progs/utf8.h#L43)

```c
static inline int utf8_next(const unsigned char *s, int len, unsigned long *cp)
```

Docstring: Decode the next code point of s (len bytes available).

Returns the bytes consumed, always at least 1 for len at least 1 and 0
for an empty input, and stores the code point in *cp when cp is non-null.
A valid sequence consumes its full length; anything else consumes one
byte and reports it as a Latin-1 code point.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `unsigned char *` |  |  |
| `len` | `int` |  |  |
| `cp` | `unsigned long *` |  |  |

**Returns:** `int`

*Called by:* [`ui_text`](kernel.ui_font.c.md#ui_text), [`ui_text_width`](kernel.ui_font.c.md#ui_text_width), [`vga_fb_str`](kernel.vga_fb.c.md#vga_fb_str)

---

<a id="utf8_len"></a>

### `utf8_len`

`function` `inline` `static` | [progs/utf8.h:105](../../progs/utf8.h#L105)

```c
static inline int utf8_len(unsigned long cp)
```

Docstring: Bytes the code point occupies in canonical UTF-8: 1 for ASCII and Latin-1 fallbacks that a decoder would re-read as one byte, 2..4 for the larger values.

Used to advance a cell grid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cp` | `unsigned long` |  |  |

**Returns:** `int`

---

## Macros

<a id="utf8_cp_max"></a>

### `UTF8_CP_MAX`

`macro` | [progs/utf8.h:17](../../progs/utf8.h#L17)

```c
#define UTF8_CP_MAX
```

Docstring: Largest code point Unicode defines.

---

<a id="utf8_2_min"></a>

### `UTF8_2_MIN`

`macro` | [progs/utf8.h:20](../../progs/utf8.h#L20)

```c
#define UTF8_2_MIN
```

Docstring: First code point of the two-byte form (below is overlong).

---

<a id="utf8_3_min"></a>

### `UTF8_3_MIN`

`macro` | [progs/utf8.h:23](../../progs/utf8.h#L23)

```c
#define UTF8_3_MIN
```

Docstring: First code point of the three-byte form.

---

<a id="utf8_4_min"></a>

### `UTF8_4_MIN`

`macro` | [progs/utf8.h:26](../../progs/utf8.h#L26)

```c
#define UTF8_4_MIN
```

Docstring: First code point of the four-byte form.

---

<a id="utf8_surr_min"></a>

### `UTF8_SURR_MIN`

`macro` | [progs/utf8.h:29](../../progs/utf8.h#L29)

```c
#define UTF8_SURR_MIN
```

Docstring: Surrogate range, never a valid scalar value.

---

<a id="utf8_surr_max"></a>

### `UTF8_SURR_MAX`

`macro` | [progs/utf8.h:30](../../progs/utf8.h#L30)

```c
#define UTF8_SURR_MAX
```

---

<a id="utf8_cont_mask"></a>

### `UTF8_CONT_MASK`

`macro` | [progs/utf8.h:33](../../progs/utf8.h#L33)

```c
#define UTF8_CONT_MASK
```

Docstring: Continuation byte marker: 10xxxxxx.

---

<a id="utf8_cont_bits"></a>

### `UTF8_CONT_BITS`

`macro` | [progs/utf8.h:34](../../progs/utf8.h#L34)

```c
#define UTF8_CONT_BITS
```

---

# `progs/font_ext.h`

> Source: [progs/font_ext.h:1](../../progs/font_ext.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: Extended 8x8 glyphs shared by the kernel text renderer and

## Contents

- **Structs:** [`font_ext_glyph_t`](#font_ext_glyph_t)
- **Functions:** [`font_ext_lookup`](#font_ext_lookup)

## Structs

<a id="font_ext_glyph_t"></a>

### `font_ext_glyph_t`

`struct` | [progs/font_ext.h:15](../../progs/font_ext.h#L15)

```c
typedef struct
```

Docstring: One extended glyph: a code point and its 8 row bytes.

---

## Functions

<a id="font_ext_lookup"></a>

### `font_ext_lookup`

`function` `const` `inline` `static` | [progs/font_ext.h:91](../../progs/font_ext.h#L91)

```c
static inline const unsigned char *font_ext_lookup(unsigned long cp)
```

Docstring: Glyph rows for one code point, or null when the shared set does not carry it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cp` | `unsigned long` |  |  |

**Returns:** `unsigned char *`

*Called by:* [`nk_glyph_cp`](progs.nuklear.font8x8.c.md#nk_glyph_cp)

---

# `progs/nuklear/font8x8.c`

> Source: [progs/nuklear/font8x8.c:1](../../progs/nuklear/font8x8.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

font8x8 - shared 8x8 bitmap font for MiniOS ring-3 graphics programs.

## Contents

- **Functions:** [`nk_glyph_cp`](#nk_glyph_cp)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_nuklear_font8x8_c__nk_glyph_cp(["nk_glyph_cp"])
    n_progs_font_ext_h__font_ext_lookup["font_ext.font_ext_lookup"]
    n_progs_nuklear_font8x8_c__nk_glyph_cp -.-> n_progs_font_ext_h__font_ext_lookup
```

## Functions

<a id="nk_glyph_cp"></a>

### `nk_glyph_cp`

`function` `const` | [progs/nuklear/font8x8.c:114](../../progs/nuklear/font8x8.c#L114)

```c
const uint8_t *nk_glyph_cp(unsigned long cp)
```

Docstring: Resolve one code point to its 8-row glyph: ASCII through the shared 8x8 table, the extended set (font_ext.h) for box drawing, blocks, arrows and accented letters, and '?' for anything else.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cp` | `unsigned long` |  |  |

**Returns:** `uint8_t *`

*Calls:* [`font_ext_lookup`](progs.font_ext.h.md#font_ext_lookup)

---

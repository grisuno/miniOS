# `tools.mk_ui_font`

> Source: [tools/mk_ui_font.py:1](../../tools/mk_ui_font.py#L1) | language `py` | coverage 83.3% | [API index](../index.md)

mk_ui_font.py -- bake a TrueType face into the desktop's UI font file.

Purpose: the kernel draws interface text (taskbar, start menu) from a small
antialiased font it reads at desktop start (kernel/ui_font.c). This tool
rasterizes the face once, on the host, so the kernel carries no TrueType
code.

Usage:   python3 tools/mk_ui_font.py FACE.ttf OUT.fnt [--size PX] [--cell WxH]
         --cell gives every glyph the same cell, for terminal text
         (headers/ui_font.h, TERM_FONT_PATH), the line centred in it.
Inputs:  a TrueType face; FreeType through Pillow.
Output:  the MUF1 file documented in headers/ui_font.h.
Failure: exits 1 with a message when Pillow or the face is missing or a
         glyph does not fit the format; nothing is written.

## Contents

- **Classes:** [`Config`](#config)
- **Functions:** [`rasterize`](#rasterize), [`encode`](#encode), [`parse_cell`](#parse_cell), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_mk_ui_font_py__main(["main"])
    n_tools_mk_ui_font_py__encode(["encode"])
    n_tools_mk_ui_font_py__rasterize(["rasterize"])
    n_tools_mk_ui_font_py__main --> n_tools_mk_ui_font_py__encode
    n_tools_mk_ui_font_py__main --> n_tools_mk_ui_font_py__rasterize
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/mk_ui_font.py:23](../../tools/mk_ui_font.py#L23)

```python
class Config
```

Every tunable of the format; mirrored by headers/ui_font.h.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`MAGIC`](#config-magic) |  | `b'MUF1'` |  |
| [`DEFAULT_SIZE`](#config-default_size) |  | `13` |  |
| [`RANGES`](#config-ranges) |  | `((32, 127), (160, 256))` |  |
| [`MAX_CELL`](#config-max_cell) |  | `32` |  |
| [`HEADER`](#config-header) |  | `'<4sBBHHH'` |  |
| [`GLYPH`](#config-glyph) |  | `'<BBI'` |  |

---

## Functions

<a id="rasterize"></a>

### `rasterize`

`function` | [tools/mk_ui_font.py:34](../../tools/mk_ui_font.py#L34)

```python
def rasterize(face_path, size, fixed=None)
```

Return (height, baseline, [(advance, rows)]) for Config.RANGES. fixed is a (width, height) every glyph gets, or None for the face's own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `face_path` |  |  |  |
| `size` |  |  |  |
| `fixed` |  | `None` |  |

**Raises**

- `ValueError`: (raised in the body, not documented)

*Called by:* [`main`](#main)

---

<a id="encode"></a>

### `encode`

`function` | [tools/mk_ui_font.py:56](../../tools/mk_ui_font.py#L56)

```python
def encode(height, baseline, glyphs)
```

Serialize the font: header, glyph table, coverage rows.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `height` |  |  |  |
| `baseline` |  |  |  |
| `glyphs` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="parse_cell"></a>

### `parse_cell`

`function` | [tools/mk_ui_font.py:69](../../tools/mk_ui_font.py#L69)

```python
def parse_cell(text)
```

Read a WxH argument.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` |  |  |  |

**Raises**

- `ArgumentTypeError`: (raised in the body, not documented)

---

<a id="main"></a>

### `main`

`function` | [tools/mk_ui_font.py:77](../../tools/mk_ui_font.py#L77)

```python
def main()
```

*Calls:* [`encode`](#encode), [`rasterize`](#rasterize)

---

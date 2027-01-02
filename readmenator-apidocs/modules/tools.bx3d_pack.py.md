# `tools.bx3d_pack`

> Source: [tools/bx3d_pack.py:1](../../tools/bx3d_pack.py#L1) | language `py` | coverage 40.0% | [API index](../index.md)

bx3d_pack.py -- reusable BX3D scene-pack codec for MiniOS.

Offline half of the MiniOS BX3D engine: renders or accepts 320x200 RGB views,
reduces them to a 16-colour palette and per-cell glyph bitmaps (each 8x8 cell
is one ink colour on black, upright or inverted, from 512 shared glyphs per
run of views), optionally adds palette-indexed sprites, and writes a `.bx3d`
file that progs/src/bx3d.h plays back as a tile copy.

Formats:
  40x25 cells of 8x8 pixels cover the 320x200 game buffer.
  A view is 1000 codes + 1000 attrs (2 KB); an attribute is
  colour (bits 0-3) | reverse (bit 6) | second glyph page (bit 7).

Class BX3DPackConfig carries every tunable; no magic numbers live in logic.

## Contents

- **Classes:** [`BX3DPackConfig`](#bx3dpackconfig)
- **Functions:** [`fit_palette`](#fit_palette), [`cells_of`](#cells_of), [`dither_cells`](#dither_cells), [`build_library`](#build_library), [`encode_views`](#encode_views), [`pack_glyphs`](#pack_glyphs), [`sprite_from_image`](#sprite_from_image), [`sprite_from_indexed`](#sprite_from_indexed), [`write_pack`](#write_pack), [`decode_view`](#decode_view), [`main`](#main)
- **Constants:** [`DEFAULT_CFG`](#default_cfg), [`BAYER4`](#bayer4)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_bx3d_pack_py__dither_cells(["dither_cells"])
    n_tools_bx3d_pack_py__cells_of(["cells_of"])
    n_tools_bx3d_pack_py__encode_views(["encode_views"])
    n_tools_bx3d_pack_py__build_library(["build_library"])
    n_tools_bx3d_pack_py__write_pack(["write_pack"])
    n_tools_bx3d_pack_py__pack_glyphs(["pack_glyphs"])
    n_headers_sched_h__bytes["sched.bytes"]
    n_tools_bx3d_pack_py__dither_cells --> n_tools_bx3d_pack_py__cells_of
    n_tools_bx3d_pack_py__encode_views --> n_tools_bx3d_pack_py__build_library
    n_tools_bx3d_pack_py__encode_views --> n_tools_bx3d_pack_py__dither_cells
    n_tools_bx3d_pack_py__write_pack --> n_tools_bx3d_pack_py__pack_glyphs
    n_tools_bx3d_pack_py__write_pack -.-> n_headers_sched_h__bytes
```

## Classes

<a id="bx3dpackconfig"></a>

### `BX3DPackConfig`

`class` `dataclass` | [tools/bx3d_pack.py:30](../../tools/bx3d_pack.py#L30)

Decorators: `@dataclass`

```python
class BX3DPackConfig
```

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`width`](#bx3dpackconfig-width) | `int` | `320` |  |
| [`height`](#bx3dpackconfig-height) | `int` | `200` |  |
| [`cell`](#bx3dpackconfig-cell) | `int` | `8` |  |
| [`palette_colors`](#bx3dpackconfig-palette_colors) | `int` | `15` |  |
| [`glyphs`](#bx3dpackconfig-glyphs) | `int` | `512` |  |
| [`views_per_lib`](#bx3dpackconfig-views_per_lib) | `int` | `32` |  |
| [`seed`](#bx3dpackconfig-seed) | `int` | `1` |  |
| [`kmeans_rounds`](#bx3dpackconfig-kmeans_rounds) | `int` | `24` |  |
| [`magic`](#bx3dpackconfig-magic) | `bytes` | `b'BX3D'` |  |
| [`version`](#bx3dpackconfig-version) | `int` | `1` |  |
| [`texture_weight`](#bx3dpackconfig-texture_weight) | `float` | `0.045` |  |
| [`blur_sigma`](#bx3dpackconfig-blur_sigma) | `float` | `2.2` |  |
| [`sharp_weight`](#bx3dpackconfig-sharp_weight) | `float` | `0.35` |  |
| [`blur_weight`](#bx3dpackconfig-blur_weight) | `float` | `1.6` |  |

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`cells_w`](#bx3dpackconfig-cells_w) | property |  |
| [`cells_h`](#bx3dpackconfig-cells_h) | property |  |

<a id="bx3dpackconfig-cells_w"></a>

#### `BX3DPackConfig.cells_w`

`property` | [tools/bx3d_pack.py:47](../../tools/bx3d_pack.py#L47)

Decorators: `@property`

```python
def cells_w(self) -> int
```

**Returns:** `int`

<a id="bx3dpackconfig-cells_h"></a>

#### `BX3DPackConfig.cells_h`

`property` | [tools/bx3d_pack.py:51](../../tools/bx3d_pack.py#L51)

Decorators: `@property`

```python
def cells_h(self) -> int
```

**Returns:** `int`

---

## Functions

<a id="fit_palette"></a>

### `fit_palette`

`function` | [tools/bx3d_pack.py:72](../../tools/bx3d_pack.py#L72)

```python
def fit_palette(views: Iterable[np.ndarray], cfg: BX3DPackConfig = DEFAULT_CFG) -> np.ndarray
```

16x3 uint8 palette: entry 0 black, entries 1..15 k-means over pixels.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `views` | `Iterable[np.ndarray]` |  |  |
| `cfg` | `BX3DPackConfig` | `DEFAULT_CFG` |  |

**Returns:** `np.ndarray`

*Called by:* [`main`](tools.bx3d_render_ride.py.md#main)

---

<a id="cells_of"></a>

### `cells_of`

`function` | [tools/bx3d_pack.py:101](../../tools/bx3d_pack.py#L101)

```python
def cells_of(img: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG) -> np.ndarray
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `np.ndarray` |  |  |
| `cfg` | `BX3DPackConfig` | `DEFAULT_CFG` |  |

**Returns:** `np.ndarray`

*Called by:* [`dither_cells`](#dither_cells)

---

<a id="dither_cells"></a>

### `dither_cells`

`function` | [tools/bx3d_pack.py:107](../../tools/bx3d_pack.py#L107)

```python
def dither_cells(img: np.ndarray, pal: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG)
```

Pick one ink colour and a clean two-tone 8x8 bitmap per cell.

The BX3D cell attribute stores one ink colour on black, so a cell can
only draw that colour (glyph bit 1) or black (bit 0). Choosing the ink
colour by the exact two-tone error gives crisp pixel-art edges instead
of the checkerboard halftone produced by graded dithering.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `np.ndarray` |  |  |
| `pal` | `np.ndarray` |  |  |
| `cfg` | `BX3DPackConfig` | `DEFAULT_CFG` |  |

*Calls:* [`cells_of`](#cells_of)

*Called by:* [`encode_views`](#encode_views)

---

<a id="build_library"></a>

### `build_library`

`function` | [tools/bx3d_pack.py:154](../../tools/bx3d_pack.py#L154)

```python
def build_library(patterns: np.ndarray, weights: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG, seed_off: int = 0) -> np.ndarray
```

512 glyphs (bool [512,64]) from weighted patterns; glyph 0 is blank.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `patterns` | `np.ndarray` |  |  |
| `weights` | `np.ndarray` |  |  |
| `cfg` | `BX3DPackConfig` | `DEFAULT_CFG` |  |
| `seed_off` | `int` | `0` |  |

**Returns:** `np.ndarray`

*Called by:* [`encode_views`](#encode_views)

---

<a id="encode_views"></a>

### `encode_views`

`function` | [tools/bx3d_pack.py:206](../../tools/bx3d_pack.py#L206)

```python
def encode_views(views: np.ndarray, pal: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG)
```

views uint8 [N,H,W,3] -> (libs bool [L,512,64], codes, attrs).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `views` | `np.ndarray` |  |  |
| `pal` | `np.ndarray` |  |  |
| `cfg` | `BX3DPackConfig` | `DEFAULT_CFG` |  |

*Calls:* [`build_library`](#build_library), [`dither_cells`](#dither_cells)

*Called by:* [`main`](tools.bx3d_render_bob.py.md#main), [`main`](tools.bx3d_render_ride.py.md#main), [`main`](tools.bx3d_render_trench.py.md#main), [`build_pack`](tools.bx3d_tilegen.py.md#build_pack)

---

<a id="pack_glyphs"></a>

### `pack_glyphs`

`function` | [tools/bx3d_pack.py:250](../../tools/bx3d_pack.py#L250)

```python
def pack_glyphs(book: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG) -> bytes
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `book` | `np.ndarray` |  |  |
| `cfg` | `BX3DPackConfig` | `DEFAULT_CFG` |  |

**Returns:** `bytes`

*Called by:* [`write_pack`](#write_pack)

---

<a id="sprite_from_image"></a>

### `sprite_from_image`

`function` | [tools/bx3d_pack.py:255](../../tools/bx3d_pack.py#L255)

```python
def sprite_from_image(img: Image.Image, pal: np.ndarray, alpha_cutoff: int = 128) -> tuple[int, int, bytes]
```

RGBA image -> palette indices; alpha < cutoff becomes 255 transparent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `Image.Image` |  |  |
| `pal` | `np.ndarray` |  |  |
| `alpha_cutoff` | `int` | `128` |  |

**Returns:** `tuple[int, int, bytes]`

*Called by:* [`build_sprites`](tools.bx3d_render_bob.py.md#build_sprites), [`main`](tools.bx3d_render_ride.py.md#main), [`build_sprites`](tools.bx3d_render_trench.py.md#build_sprites), [`make_sprites`](tools.bx3d_tilegen.py.md#make_sprites)

---

<a id="sprite_from_indexed"></a>

### `sprite_from_indexed`

`function` | [tools/bx3d_pack.py:267](../../tools/bx3d_pack.py#L267)

```python
def sprite_from_indexed(width: int, height: int, pixels: bytes) -> bytes
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `width` | `int` |  |  |
| `height` | `int` |  |  |
| `pixels` | `bytes` |  |  |

**Returns:** `bytes`

**Raises**

- `ValueError`: (raised in the body, not documented)

---

<a id="write_pack"></a>

### `write_pack`

`function` | [tools/bx3d_pack.py:273](../../tools/bx3d_pack.py#L273)

```python
def write_pack(path: str | Path, pal: np.ndarray, libs: np.ndarray, codes: np.ndarray, attrs: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG, sprites: list[tuple[int, int, bytes]] | None = None) -> None
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `str \| Path` |  |  |
| `pal` | `np.ndarray` |  |  |
| `libs` | `np.ndarray` |  |  |
| `codes` | `np.ndarray` |  |  |
| `attrs` | `np.ndarray` |  |  |
| `cfg` | `BX3DPackConfig` | `DEFAULT_CFG` |  |
| `sprites` | `list[tuple[int, int, bytes]] \| None` | `None` |  |

**Raises**

- `ValueError`: (raised in the body, not documented)

*Calls:* [`bytes`](headers.sched.h.md#bytes), [`pack_glyphs`](#pack_glyphs)

*Called by:* [`main`](tools.bx3d_render_bob.py.md#main), [`main`](tools.bx3d_render_ride.py.md#main), [`main`](tools.bx3d_render_trench.py.md#main), [`build_pack`](tools.bx3d_tilegen.py.md#build_pack)

---

<a id="decode_view"></a>

### `decode_view`

`function` | [tools/bx3d_pack.py:305](../../tools/bx3d_pack.py#L305)

```python
def decode_view(view_idx: int, libs: np.ndarray, codes: np.ndarray, attrs: np.ndarray, pal: np.ndarray, cfg: BX3DPackConfig = DEFAULT_CFG) -> np.ndarray
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view_idx` | `int` |  |  |
| `libs` | `np.ndarray` |  |  |
| `codes` | `np.ndarray` |  |  |
| `attrs` | `np.ndarray` |  |  |
| `pal` | `np.ndarray` |  |  |
| `cfg` | `BX3DPackConfig` | `DEFAULT_CFG` |  |

**Returns:** `np.ndarray`

---

<a id="main"></a>

### `main`

`function` | [tools/bx3d_pack.py:355](../../tools/bx3d_pack.py#L355)

```python
def main() -> int
```

**Returns:** `int`

---

## Constants

<a id="default_cfg"></a>

### `DEFAULT_CFG`

`constant` | [tools/bx3d_pack.py:55](../../tools/bx3d_pack.py#L55)

```python
DEFAULT_CFG = BX3DPackConfig()
```

---

<a id="bayer4"></a>

### `BAYER4`

`constant` | [tools/bx3d_pack.py:57](../../tools/bx3d_pack.py#L57)

```python
BAYER4
```

---

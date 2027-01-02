# `tools.bx3d_render_trench`

> Source: [tools/bx3d_render_trench.py:1](../../tools/bx3d_render_trench.py#L1) | language `py` | coverage 31.2% | [API index](../index.md)

bx3d_render_trench.py -- build the Trench Run scene pack for MiniOS.

Port of chvjak/TrenchRun-Zx-Spectrum into the MiniOS BX3D engine. The
upstream pipeline (canyon.py) pre-renders 276 views: 7 section pairs x 16
phases (112), 6 barriers x 22 distances (132) and 32 way-in pictures. That
renderer is used when a checkout is supplied (--upstream), or an existing
views.npy is read (--views). Every view is cropped to the 32x18 cell game
window, scaled to 320x180 and padded to 320x200 with the HUD strip, then
tile-encoded with the shared BX3D pack codec. Sprites (ship, pods, plasma,
vent) are drawn here and palette-quantized.

Upstream checkout (reference sources, not vendored):
  git clone https://github.com/chvjak/TrenchRun-Zx-Spectrum
  python3 tools/bx3d_render_trench.py --upstream /tmp/trenchrun

## Contents

- **Classes:** [`SpriteArt`](#spriteart)
- **Functions:** [`load_views`](#load_views), [`trench_palette`](#trench_palette), [`convert_view`](#convert_view), [`ship_sprite`](#ship_sprite), [`pod_sprite`](#pod_sprite), [`orb_sprite`](#orb_sprite), [`vent_sprite`](#vent_sprite), [`build_sprites`](#build_sprites), [`main`](#main)
- **Constants:** [`CFG`](#cfg), [`GAME_WINDOW_X`](#game_window_x), [`GAME_WINDOW_Y`](#game_window_y), [`GAME_WINDOW_W`](#game_window_w), [`GAME_WINDOW_H`](#game_window_h), [`SCENE_H`](#scene_h)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_bx3d_render_trench_py__ship_sprite(["ship_sprite"])
    n_tools_bx3d_render_trench_py__SpriteArt___init__(["SpriteArt.__init__"])
    n_tools_bx3d_render_trench_py__SpriteArt_ellipse(["SpriteArt.ellipse"])
    n_tools_bx3d_render_trench_py__SpriteArt_poly(["SpriteArt.poly"])
    n_tools_bx3d_render_trench_py__SpriteArt_rect(["SpriteArt.rect"])
    n_tools_bx3d_render_trench_py__SpriteArt_result(["SpriteArt.result"])
    n_tools_bx3d_render_trench_py__pod_sprite(["pod_sprite"])
    n_tools_bx3d_render_trench_py__orb_sprite(["orb_sprite"])
    n_tools_bx3d_render_trench_py__vent_sprite(["vent_sprite"])
    n_tools_bx3d_render_trench_py__build_sprites(["build_sprites"])
    n_tools_bx3d_render_trench_py__main(["main"])
    n_tools_bx3d_render_trench_py__convert_view(["convert_view"])
    n_tools_bx3d_render_trench_py__ship_sprite --> n_tools_bx3d_render_trench_py__SpriteArt___init__
    n_tools_bx3d_render_trench_py__ship_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_ellipse
    n_tools_bx3d_render_trench_py__ship_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_poly
    n_tools_bx3d_render_trench_py__ship_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_rect
    n_tools_bx3d_render_trench_py__ship_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_result
    n_tools_bx3d_render_trench_py__pod_sprite --> n_tools_bx3d_render_trench_py__SpriteArt___init__
    n_tools_bx3d_render_trench_py__pod_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_ellipse
    n_tools_bx3d_render_trench_py__pod_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_poly
    n_tools_bx3d_render_trench_py__pod_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_rect
    n_tools_bx3d_render_trench_py__pod_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_result
    n_tools_bx3d_render_trench_py__orb_sprite --> n_tools_bx3d_render_trench_py__SpriteArt___init__
    n_tools_bx3d_render_trench_py__orb_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_ellipse
    n_tools_bx3d_render_trench_py__orb_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_poly
    n_tools_bx3d_render_trench_py__orb_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_result
    n_tools_bx3d_render_trench_py__vent_sprite --> n_tools_bx3d_render_trench_py__SpriteArt___init__
    n_tools_bx3d_render_trench_py__vent_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_ellipse
    n_tools_bx3d_render_trench_py__vent_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_poly
    n_tools_bx3d_render_trench_py__vent_sprite --> n_tools_bx3d_render_trench_py__SpriteArt_result
    n_tools_bx3d_render_trench_py__build_sprites --> n_tools_bx3d_render_trench_py__orb_sprite
    n_tools_bx3d_render_trench_py__build_sprites --> n_tools_bx3d_render_trench_py__pod_sprite
    n_tools_bx3d_render_trench_py__build_sprites --> n_tools_bx3d_render_trench_py__ship_sprite
    n_tools_bx3d_render_trench_py__build_sprites --> n_tools_bx3d_render_trench_py__vent_sprite
    n_tools_bx3d_render_trench_py__main --> n_tools_bx3d_render_trench_py__build_sprites
    n_tools_bx3d_render_trench_py__main --> n_tools_bx3d_render_trench_py__convert_view
```

## Classes

<a id="spriteart"></a>

### `SpriteArt`

`class` | [tools/bx3d_render_trench.py:73](../../tools/bx3d_render_trench.py#L73)

```python
class SpriteArt
```

Tiny polygon/ellipse art helper, same silhouette grammar as upstream.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`S`](#spriteart-s) |  | `8` |  |

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`__init__`](#spriteart-__init__) | constructor |  |
| [`poly`](#spriteart-poly) | method |  |
| [`ellipse`](#spriteart-ellipse) | method |  |
| [`rect`](#spriteart-rect) | method |  |
| [`result`](#spriteart-result) | method |  |

<a id="spriteart-__init__"></a>

#### `SpriteArt.__init__`

`constructor` | [tools/bx3d_render_trench.py:77](../../tools/bx3d_render_trench.py#L77)

```python
def __init__(self, w: int, h: int)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int` |  |  |
| `h` | `int` |  |  |

*Called by:* [`orb_sprite`](#orb_sprite), [`pod_sprite`](#pod_sprite), [`ship_sprite`](#ship_sprite), [`vent_sprite`](#vent_sprite)

<a id="spriteart-poly"></a>

#### `SpriteArt.poly`

`method` | [tools/bx3d_render_trench.py:82](../../tools/bx3d_render_trench.py#L82)

```python
def poly(self, pts, fill, outline=(0, 0, 0, 255))
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pts` |  |  |  |
| `fill` |  |  |  |
| `outline` |  | `(0, 0, 0, 255)` |  |

*Called by:* [`orb_sprite`](#orb_sprite), [`pod_sprite`](#pod_sprite), [`ship_sprite`](#ship_sprite), [`vent_sprite`](#vent_sprite)

<a id="spriteart-ellipse"></a>

#### `SpriteArt.ellipse`

`method` | [tools/bx3d_render_trench.py:88](../../tools/bx3d_render_trench.py#L88)

```python
def ellipse(self, x, y, r, fill, outline=None)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `y` |  |  |  |
| `r` |  |  |  |
| `fill` |  |  |  |
| `outline` |  | `None` |  |

*Called by:* [`orb_sprite`](#orb_sprite), [`pod_sprite`](#pod_sprite), [`ship_sprite`](#ship_sprite), [`vent_sprite`](#vent_sprite)

<a id="spriteart-rect"></a>

#### `SpriteArt.rect`

`method` | [tools/bx3d_render_trench.py:92](../../tools/bx3d_render_trench.py#L92)

```python
def rect(self, x0, y0, x1, y1, fill, outline=None)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x0` |  |  |  |
| `y0` |  |  |  |
| `x1` |  |  |  |
| `y1` |  |  |  |
| `fill` |  |  |  |
| `outline` |  | `None` |  |

*Called by:* [`pod_sprite`](#pod_sprite), [`ship_sprite`](#ship_sprite)

<a id="spriteart-result"></a>

#### `SpriteArt.result`

`method` | [tools/bx3d_render_trench.py:96](../../tools/bx3d_render_trench.py#L96)

```python
def result(self) -> Image.Image
```

**Returns:** `Image.Image`

*Called by:* [`orb_sprite`](#orb_sprite), [`pod_sprite`](#pod_sprite), [`ship_sprite`](#ship_sprite), [`vent_sprite`](#vent_sprite)

---

## Functions

<a id="load_views"></a>

### `load_views`

`function` | [tools/bx3d_render_trench.py:38](../../tools/bx3d_render_trench.py#L38)

```python
def load_views(path: str | None, upstream: str | None) -> np.ndarray
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `str \| None` |  |  |
| `upstream` | `str \| None` |  |  |

**Returns:** `np.ndarray`

**Raises**

- `SystemExit`: (raised in the body, not documented)

*Called by:* [`main`](#main)

---

<a id="trench_palette"></a>

### `trench_palette`

`function` | [tools/bx3d_render_trench.py:48](../../tools/bx3d_render_trench.py#L48)

```python
def trench_palette() -> np.ndarray
```

Fixed 16-colour palette: six grey levels for the canyon, ten accents.

**Returns:** `np.ndarray`

*Called by:* [`main`](#main)

---

<a id="convert_view"></a>

### `convert_view`

`function` | [tools/bx3d_render_trench.py:60](../../tools/bx3d_render_trench.py#L60)

```python
def convert_view(v: np.ndarray) -> np.ndarray
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `np.ndarray` |  |  |

**Returns:** `np.ndarray`

*Called by:* [`main`](#main)

---

<a id="ship_sprite"></a>

### `ship_sprite`

`function` | [tools/bx3d_render_trench.py:100](../../tools/bx3d_render_trench.py#L100)

```python
def ship_sprite(roll: int) -> Image.Image
```

Cross-wing interceptor seen from behind; roll in -1, 0, +1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `roll` | `int` |  |  |

**Returns:** `Image.Image`

*Calls:* [`SpriteArt.__init__`](#spriteart-__init__), [`SpriteArt.ellipse`](#spriteart-ellipse), [`SpriteArt.poly`](#spriteart-poly), [`SpriteArt.rect`](#spriteart-rect), [`SpriteArt.result`](#spriteart-result)

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="pod_sprite"></a>

### `pod_sprite`

`function` | [tools/bx3d_render_trench.py:123](../../tools/bx3d_render_trench.py#L123)

```python
def pod_sprite(floor: int) -> Image.Image
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `floor` | `int` |  |  |

**Returns:** `Image.Image`

*Calls:* [`SpriteArt.__init__`](#spriteart-__init__), [`SpriteArt.ellipse`](#spriteart-ellipse), [`SpriteArt.poly`](#spriteart-poly), [`SpriteArt.rect`](#spriteart-rect), [`SpriteArt.result`](#spriteart-result)

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="orb_sprite"></a>

### `orb_sprite`

`function` | [tools/bx3d_render_trench.py:144](../../tools/bx3d_render_trench.py#L144)

```python
def orb_sprite() -> Image.Image
```

**Returns:** `Image.Image`

*Calls:* [`SpriteArt.__init__`](#spriteart-__init__), [`SpriteArt.ellipse`](#spriteart-ellipse), [`SpriteArt.poly`](#spriteart-poly), [`SpriteArt.result`](#spriteart-result)

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="vent_sprite"></a>

### `vent_sprite`

`function` | [tools/bx3d_render_trench.py:152](../../tools/bx3d_render_trench.py#L152)

```python
def vent_sprite() -> Image.Image
```

**Returns:** `Image.Image`

*Calls:* [`SpriteArt.__init__`](#spriteart-__init__), [`SpriteArt.ellipse`](#spriteart-ellipse), [`SpriteArt.poly`](#spriteart-poly), [`SpriteArt.result`](#spriteart-result)

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="build_sprites"></a>

### `build_sprites`

`function` | [tools/bx3d_render_trench.py:167](../../tools/bx3d_render_trench.py#L167)

```python
def build_sprites(pal: np.ndarray)
```

Ids: 0..2 ship rolls, 3..5 wall pod tiers, 6..8 floor pod tiers, 9..11 plasma tiers, 12..14 vent tiers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pal` | `np.ndarray` |  |  |

*Calls:* [`sprite_from_image`](tools.bx3d_pack.py.md#sprite_from_image), [`orb_sprite`](#orb_sprite), [`pod_sprite`](#pod_sprite), [`ship_sprite`](#ship_sprite), [`vent_sprite`](#vent_sprite)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/bx3d_render_trench.py:182](../../tools/bx3d_render_trench.py#L182)

```python
def main() -> int
```

**Returns:** `int`

*Calls:* [`encode_views`](tools.bx3d_pack.py.md#encode_views), [`write_pack`](tools.bx3d_pack.py.md#write_pack), [`build_sprites`](#build_sprites), [`convert_view`](#convert_view), [`load_views`](#load_views), [`trench_palette`](#trench_palette)

---

## Constants

<a id="cfg"></a>

### `CFG`

`constant` | [tools/bx3d_render_trench.py:30](../../tools/bx3d_render_trench.py#L30)

```python
CFG = BX3DPackConfig(views_per_lib=32, kmeans_rounds=18, seed=2)
```

---

<a id="game_window_x"></a>

### `GAME_WINDOW_X`

`constant` | [tools/bx3d_render_trench.py:31](../../tools/bx3d_render_trench.py#L31)

```python
GAME_WINDOW_X = 16
```

---

<a id="game_window_y"></a>

### `GAME_WINDOW_Y`

`constant` | [tools/bx3d_render_trench.py:32](../../tools/bx3d_render_trench.py#L32)

```python
GAME_WINDOW_Y = 16
```

---

<a id="game_window_w"></a>

### `GAME_WINDOW_W`

`constant` | [tools/bx3d_render_trench.py:33](../../tools/bx3d_render_trench.py#L33)

```python
GAME_WINDOW_W = 256
```

---

<a id="game_window_h"></a>

### `GAME_WINDOW_H`

`constant` | [tools/bx3d_render_trench.py:34](../../tools/bx3d_render_trench.py#L34)

```python
GAME_WINDOW_H = 144
```

---

<a id="scene_h"></a>

### `SCENE_H`

`constant` | [tools/bx3d_render_trench.py:35](../../tools/bx3d_render_trench.py#L35)

```python
SCENE_H = 180
```

---

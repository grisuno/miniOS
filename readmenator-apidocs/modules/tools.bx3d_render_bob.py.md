# `tools.bx3d_render_bob`

> Source: [tools/bx3d_render_bob.py:1](../../tools/bx3d_render_bob.py#L1) | language `py` | coverage 3.8% | [API index](../index.md)

bx3d_render_bob.py -- render the Bob-omb Battlefield level pack.

A Mario 64 homage on the BX3D pre-rendered tile engine: 11x11 camera cells x
4 headings (484 views) of a detailed battlefield with a stone castle gate,
spring bridge over the moat, pond, flowered meadow, a terraced spiral trail
to the King Bob-omb summit, a fenced Chain Chomp pen, a Bob-omb Buddy
cannon and a floating cloud island. Dynamic actors (Mario, eight Red Coins,
Chain Chomp, King Bob-omb and three Power Stars) are palette-indexed sprites
overlaid by progs/src/bob.c with the same camera projection. Hero sprites
and the icon are cut from tools/assets/mario64_sprites_mfgg.png (Mario 64
Sprite Pack conversion by Thund3r Dragon, MFGG; see PROVENANCE.json). Writes
progs/bx3d_bob.bx3d, progs/src/bobmap.h and progs/icons/mario.png.

## Contents

- **Functions:** [`on_bridge`](#on_bridge), [`in_moat`](#in_moat), [`terrain_h`](#terrain_h), [`dist_path`](#dist_path), [`sky_colors`](#sky_colors), [`build_objects`](#build_objects), [`render_view`](#render_view), [`sprite_canvas`](#sprite_canvas), [`sp_poly`](#sp_poly), [`sp_ellipse`](#sp_ellipse), [`sp_rect`](#sp_rect), [`finish`](#finish), [`mario_sprite`](#mario_sprite), [`write_mario_icon`](#write_mario_icon), [`coin_sprite`](#coin_sprite), [`chomp_sprite`](#chomp_sprite), [`king_sprite`](#king_sprite), [`star_sprite`](#star_sprite), [`build_sprites`](#build_sprites), [`cell_index`](#cell_index), [`cell_xy`](#cell_xy), [`world_cell`](#world_cell), [`build_visibility`](#build_visibility), [`write_bobmap`](#write_bobmap), [`main`](#main)
- **Constants:** [`NGRID`](#ngrid), [`CELL`](#cell), [`VIEWS`](#views), [`FOCAL`](#focal), [`HORIZON_Y`](#horizon_y), [`EYE`](#eye), [`CFG`](#cfg), [`CFG_COLORS`](#cfg_colors), [`PALETTE`](#palette), [`SUMMIT`](#summit), [`PEN`](#pen), [`POND`](#pond), [`CASTLE_Z`](#castle_z), [`TRAIL`](#trail), [`SUN_AZ`](#sun_az), [`SUN_ELEV`](#sun_elev), [`SUN_DIR`](#sun_dir), [`REF_SHEET`](#ref_sheet), [`REF_BG_TOLERANCE`](#ref_bg_tolerance), [`MARIO_REF_BOXES`](#mario_ref_boxes), [`MARIO_ICON_BOX`](#mario_icon_box), [`MARIO_SPRITE_W`](#mario_sprite_w), [`MARIO_SPRITE_H`](#mario_sprite_h), [`P`](#p)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_bx3d_render_bob_py__in_moat(["in_moat"])
    n_tools_bx3d_render_bob_py__on_bridge(["on_bridge"])
    n_tools_bx3d_render_bob_py__terrain_h(["terrain_h"])
    n_tools_bx3d_render_bob_py__render_view(["render_view"])
    n_tools_bx3d_render_bob_py__build_objects(["build_objects"])
    n_tools_bx3d_render_bob_py__dist_path(["dist_path"])
    n_tools_bx3d_render_bob_py__sky_colors(["sky_colors"])
    n_tools_bx3d_render_bob_py__coin_sprite(["coin_sprite"])
    n_tools_bx3d_render_bob_py__finish(["finish"])
    n_tools_bx3d_render_bob_py__sp_ellipse(["sp_ellipse"])
    n_tools_bx3d_render_bob_py__sp_rect(["sp_rect"])
    n_tools_bx3d_render_bob_py__sprite_canvas(["sprite_canvas"])
    n_tools_bx3d_render_bob_py__chomp_sprite(["chomp_sprite"])
    n_tools_bx3d_render_bob_py__sp_poly(["sp_poly"])
    n_tools_bx3d_render_bob_py__king_sprite(["king_sprite"])
    n_tools_bx3d_render_bob_py__star_sprite(["star_sprite"])
    n_tools_bx3d_render_bob_py__in_moat --> n_tools_bx3d_render_bob_py__on_bridge
    n_tools_bx3d_render_bob_py__terrain_h --> n_tools_bx3d_render_bob_py__in_moat
    n_tools_bx3d_render_bob_py__terrain_h --> n_tools_bx3d_render_bob_py__on_bridge
    n_tools_bx3d_render_bob_py__render_view --> n_tools_bx3d_render_bob_py__build_objects
    n_tools_bx3d_render_bob_py__render_view --> n_tools_bx3d_render_bob_py__dist_path
    n_tools_bx3d_render_bob_py__render_view --> n_tools_bx3d_render_bob_py__in_moat
    n_tools_bx3d_render_bob_py__render_view --> n_tools_bx3d_render_bob_py__on_bridge
    n_tools_bx3d_render_bob_py__render_view --> n_tools_bx3d_render_bob_py__sky_colors
    n_tools_bx3d_render_bob_py__render_view --> n_tools_bx3d_render_bob_py__terrain_h
    n_tools_bx3d_render_bob_py__coin_sprite --> n_tools_bx3d_render_bob_py__finish
    n_tools_bx3d_render_bob_py__coin_sprite --> n_tools_bx3d_render_bob_py__sp_ellipse
    n_tools_bx3d_render_bob_py__coin_sprite --> n_tools_bx3d_render_bob_py__sp_rect
    n_tools_bx3d_render_bob_py__coin_sprite --> n_tools_bx3d_render_bob_py__sprite_canvas
    n_tools_bx3d_render_bob_py__chomp_sprite --> n_tools_bx3d_render_bob_py__finish
    n_tools_bx3d_render_bob_py__chomp_sprite --> n_tools_bx3d_render_bob_py__sp_ellipse
    n_tools_bx3d_render_bob_py__chomp_sprite --> n_tools_bx3d_render_bob_py__sp_poly
    n_tools_bx3d_render_bob_py__chomp_sprite --> n_tools_bx3d_render_bob_py__sprite_canvas
    n_tools_bx3d_render_bob_py__king_sprite --> n_tools_bx3d_render_bob_py__finish
    n_tools_bx3d_render_bob_py__king_sprite --> n_tools_bx3d_render_bob_py__sp_ellipse
    n_tools_bx3d_render_bob_py__king_sprite --> n_tools_bx3d_render_bob_py__sp_poly
    n_tools_bx3d_render_bob_py__king_sprite --> n_tools_bx3d_render_bob_py__sp_rect
    n_tools_bx3d_render_bob_py__king_sprite --> n_tools_bx3d_render_bob_py__sprite_canvas
    n_tools_bx3d_render_bob_py__star_sprite --> n_tools_bx3d_render_bob_py__finish
    n_tools_bx3d_render_bob_py__star_sprite --> n_tools_bx3d_render_bob_py__sp_ellipse
```

## Functions

<a id="on_bridge"></a>

### `on_bridge`

`function` | [tools/bx3d_render_bob.py:83](../../tools/bx3d_render_bob.py#L83)

```python
def on_bridge(x, z)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `z` |  |  |  |

*Called by:* [`in_moat`](#in_moat), [`render_view`](#render_view), [`terrain_h`](#terrain_h)

---

<a id="in_moat"></a>

### `in_moat`

`function` | [tools/bx3d_render_bob.py:87](../../tools/bx3d_render_bob.py#L87)

```python
def in_moat(x, z)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `z` |  |  |  |

*Calls:* [`on_bridge`](#on_bridge)

*Called by:* [`render_view`](#render_view), [`terrain_h`](#terrain_h), [`write_bobmap`](#write_bobmap)

---

<a id="terrain_h"></a>

### `terrain_h`

`function` | [tools/bx3d_render_bob.py:92](../../tools/bx3d_render_bob.py#L92)

```python
def terrain_h(x, z)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `z` |  |  |  |

*Calls:* [`in_moat`](#in_moat), [`on_bridge`](#on_bridge)

*Called by:* [`build_visibility`](#build_visibility), [`render_view`](#render_view), [`write_bobmap`](#write_bobmap)

---

<a id="dist_path"></a>

### `dist_path`

`function` | [tools/bx3d_render_bob.py:111](../../tools/bx3d_render_bob.py#L111)

```python
def dist_path(x, z)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `z` |  |  |  |

*Called by:* [`render_view`](#render_view)

---

<a id="sky_colors"></a>

### `sky_colors`

`function` | [tools/bx3d_render_bob.py:122](../../tools/bx3d_render_bob.py#L122)

```python
def sky_colors(az, el)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `az` |  |  |  |
| `el` |  |  |  |

*Called by:* [`render_view`](#render_view)

---

<a id="build_objects"></a>

### `build_objects`

`function` | [tools/bx3d_render_bob.py:148](../../tools/bx3d_render_bob.py#L148)

```python
def build_objects()
```

*Called by:* [`render_view`](#render_view)

---

<a id="render_view"></a>

### `render_view`

`function` | [tools/bx3d_render_bob.py:274](../../tools/bx3d_render_bob.py#L274)

```python
def render_view(job)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `job` |  |  |  |

*Calls:* [`build_objects`](#build_objects), [`dist_path`](#dist_path), [`in_moat`](#in_moat), [`on_bridge`](#on_bridge), [`sky_colors`](#sky_colors), [`terrain_h`](#terrain_h)

---

<a id="sprite_canvas"></a>

### `sprite_canvas`

`function` | [tools/bx3d_render_bob.py:823](../../tools/bx3d_render_bob.py#L823)

```python
def sprite_canvas(w, h, scale=4)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` |  |  |  |
| `h` |  |  |  |
| `scale` |  | `4` |  |

*Called by:* [`chomp_sprite`](#chomp_sprite), [`coin_sprite`](#coin_sprite), [`king_sprite`](#king_sprite), [`star_sprite`](#star_sprite)

---

<a id="sp_poly"></a>

### `sp_poly`

`function` | [tools/bx3d_render_bob.py:828](../../tools/bx3d_render_bob.py#L828)

```python
def sp_poly(d, s, pts, col, outline='k', width=1)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` |  |  |  |
| `s` |  |  |  |
| `pts` |  |  |  |
| `col` |  |  |  |
| `outline` |  | `'k'` |  |
| `width` |  | `1` |  |

*Called by:* [`chomp_sprite`](#chomp_sprite), [`king_sprite`](#king_sprite), [`star_sprite`](#star_sprite)

---

<a id="sp_ellipse"></a>

### `sp_ellipse`

`function` | [tools/bx3d_render_bob.py:835](../../tools/bx3d_render_bob.py#L835)

```python
def sp_ellipse(d, s, box, col, outline='k', width=1)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` |  |  |  |
| `s` |  |  |  |
| `box` |  |  |  |
| `col` |  |  |  |
| `outline` |  | `'k'` |  |
| `width` |  | `1` |  |

*Called by:* [`chomp_sprite`](#chomp_sprite), [`coin_sprite`](#coin_sprite), [`king_sprite`](#king_sprite), [`star_sprite`](#star_sprite)

---

<a id="sp_rect"></a>

### `sp_rect`

`function` | [tools/bx3d_render_bob.py:840](../../tools/bx3d_render_bob.py#L840)

```python
def sp_rect(d, s, box, col, outline=None)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` |  |  |  |
| `s` |  |  |  |
| `box` |  |  |  |
| `col` |  |  |  |
| `outline` |  | `None` |  |

*Called by:* [`coin_sprite`](#coin_sprite), [`king_sprite`](#king_sprite)

---

<a id="finish"></a>

### `finish`

`function` | [tools/bx3d_render_bob.py:844](../../tools/bx3d_render_bob.py#L844)

```python
def finish(im, w, h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `im` |  |  |  |
| `w` |  |  |  |
| `h` |  |  |  |

*Called by:* [`chomp_sprite`](#chomp_sprite), [`coin_sprite`](#coin_sprite), [`king_sprite`](#king_sprite), [`star_sprite`](#star_sprite)

---

<a id="mario_sprite"></a>

### `mario_sprite`

`function` | [tools/bx3d_render_bob.py:848](../../tools/bx3d_render_bob.py#L848)

```python
def mario_sprite(pose=0)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pose` |  | `0` |  |

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="write_mario_icon"></a>

### `write_mario_icon`

`function` | [tools/bx3d_render_bob.py:859](../../tools/bx3d_render_bob.py#L859)

```python
def write_mario_icon(path: Path)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `Path` |  |  |

*Called by:* [`main`](#main)

---

<a id="coin_sprite"></a>

### `coin_sprite`

`function` | [tools/bx3d_render_bob.py:864](../../tools/bx3d_render_bob.py#L864)

```python
def coin_sprite(size, frame)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` |  |  |  |
| `frame` |  |  |  |

*Calls:* [`finish`](#finish), [`sp_ellipse`](#sp_ellipse), [`sp_rect`](#sp_rect), [`sprite_canvas`](#sprite_canvas)

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="chomp_sprite"></a>

### `chomp_sprite`

`function` | [tools/bx3d_render_bob.py:891](../../tools/bx3d_render_bob.py#L891)

```python
def chomp_sprite(size, mouth)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` |  |  |  |
| `mouth` |  |  |  |

*Calls:* [`finish`](#finish), [`sp_ellipse`](#sp_ellipse), [`sp_poly`](#sp_poly), [`sprite_canvas`](#sprite_canvas)

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="king_sprite"></a>

### `king_sprite`

`function` | [tools/bx3d_render_bob.py:917](../../tools/bx3d_render_bob.py#L917)

```python
def king_sprite(size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` |  |  |  |

*Calls:* [`finish`](#finish), [`sp_ellipse`](#sp_ellipse), [`sp_poly`](#sp_poly), [`sp_rect`](#sp_rect), [`sprite_canvas`](#sprite_canvas)

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="star_sprite"></a>

### `star_sprite`

`function` | [tools/bx3d_render_bob.py:948](../../tools/bx3d_render_bob.py#L948)

```python
def star_sprite(size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` |  |  |  |

*Calls:* [`finish`](#finish), [`sp_ellipse`](#sp_ellipse), [`sp_poly`](#sp_poly), [`sprite_canvas`](#sprite_canvas)

*Called by:* [`build_sprites`](#build_sprites)

---

<a id="build_sprites"></a>

### `build_sprites`

`function` | [tools/bx3d_render_bob.py:974](../../tools/bx3d_render_bob.py#L974)

```python
def build_sprites(pal)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pal` |  |  |  |

*Calls:* [`sprite_from_image`](tools.bx3d_pack.py.md#sprite_from_image), [`chomp_sprite`](#chomp_sprite), [`coin_sprite`](#coin_sprite), [`king_sprite`](#king_sprite), [`mario_sprite`](#mario_sprite), [`star_sprite`](#star_sprite)

*Called by:* [`main`](#main)

---

<a id="cell_index"></a>

### `cell_index`

`function` | [tools/bx3d_render_bob.py:991](../../tools/bx3d_render_bob.py#L991)

```python
def cell_index(gx, gz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `gx` |  |  |  |
| `gz` |  |  |  |

*Called by:* [`write_bobmap`](#write_bobmap)

---

<a id="cell_xy"></a>

### `cell_xy`

`function` | [tools/bx3d_render_bob.py:995](../../tools/bx3d_render_bob.py#L995)

```python
def cell_xy(gx, gz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `gx` |  |  |  |
| `gz` |  |  |  |

*Called by:* [`build_visibility`](#build_visibility), [`write_bobmap`](#write_bobmap)

---

<a id="world_cell"></a>

### `world_cell`

`function` | [tools/bx3d_render_bob.py:1000](../../tools/bx3d_render_bob.py#L1000)

```python
def world_cell(x, z)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `z` |  |  |  |

*Called by:* [`write_bobmap`](#write_bobmap)

---

<a id="build_visibility"></a>

### `build_visibility`

`function` | [tools/bx3d_render_bob.py:1006](../../tools/bx3d_render_bob.py#L1006)

```python
def build_visibility()
```

*Calls:* [`cell_xy`](#cell_xy), [`terrain_h`](#terrain_h)

*Called by:* [`write_bobmap`](#write_bobmap)

---

<a id="write_bobmap"></a>

### `write_bobmap`

`function` | [tools/bx3d_render_bob.py:1034](../../tools/bx3d_render_bob.py#L1034)

```python
def write_bobmap(path: Path)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `Path` |  |  |

**Raises**

- `SystemExit`: (raised in the body, not documented)

*Calls:* [`build_visibility`](#build_visibility), [`cell_index`](#cell_index), [`cell_xy`](#cell_xy), [`in_moat`](#in_moat), [`terrain_h`](#terrain_h), [`world_cell`](#world_cell)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/bx3d_render_bob.py:1117](../../tools/bx3d_render_bob.py#L1117)

```python
def main()
```

*Calls:* [`encode_views`](tools.bx3d_pack.py.md#encode_views), [`write_pack`](tools.bx3d_pack.py.md#write_pack), [`build_sprites`](#build_sprites), [`write_bobmap`](#write_bobmap), [`write_mario_icon`](#write_mario_icon)

---

## Constants

<a id="ngrid"></a>

### `NGRID`

`constant` | [tools/bx3d_render_bob.py:29](../../tools/bx3d_render_bob.py#L29)

```python
NGRID = 11
```

---

<a id="cell"></a>

### `CELL`

`constant` | [tools/bx3d_render_bob.py:30](../../tools/bx3d_render_bob.py#L30)

```python
CELL = 8.0
```

---

<a id="views"></a>

### `VIEWS`

`constant` | [tools/bx3d_render_bob.py:31](../../tools/bx3d_render_bob.py#L31)

```python
VIEWS = NGRID * NGRID * 4
```

---

<a id="focal"></a>

### `FOCAL`

`constant` | [tools/bx3d_render_bob.py:33](../../tools/bx3d_render_bob.py#L33)

```python
FOCAL = 220.0
```

---

<a id="horizon_y"></a>

### `HORIZON_Y`

`constant` | [tools/bx3d_render_bob.py:34](../../tools/bx3d_render_bob.py#L34)

```python
HORIZON_Y = 95.0
```

---

<a id="eye"></a>

### `EYE`

`constant` | [tools/bx3d_render_bob.py:35](../../tools/bx3d_render_bob.py#L35)

```python
EYE = 2.8
```

---

<a id="cfg"></a>

### `CFG`

`constant` | [tools/bx3d_render_bob.py:36](../../tools/bx3d_render_bob.py#L36)

```python
CFG = BX3DPackConfig(cell=4, views_per_lib=6, kmeans_rounds=8, seed=5)
```

---

<a id="cfg_colors"></a>

### `CFG_COLORS`

`constant` | [tools/bx3d_render_bob.py:37](../../tools/bx3d_render_bob.py#L37)

```python
CFG_COLORS = 16
```

---

<a id="palette"></a>

### `PALETTE`

`constant` | [tools/bx3d_render_bob.py:39](../../tools/bx3d_render_bob.py#L39)

```python
PALETTE
```

---

<a id="summit"></a>

### `SUMMIT`

`constant` | [tools/bx3d_render_bob.py:46](../../tools/bx3d_render_bob.py#L46)

```python
SUMMIT = (0.0, -24.0)
```

---

<a id="pen"></a>

### `PEN`

`constant` | [tools/bx3d_render_bob.py:47](../../tools/bx3d_render_bob.py#L47)

```python
PEN = (24.0, 16.0)
```

---

<a id="pond"></a>

### `POND`

`constant` | [tools/bx3d_render_bob.py:48](../../tools/bx3d_render_bob.py#L48)

```python
POND = (-24.0, 16.0)
```

---

<a id="castle_z"></a>

### `CASTLE_Z`

`constant` | [tools/bx3d_render_bob.py:51](../../tools/bx3d_render_bob.py#L51)

```python
CASTLE_Z = 56.0
```

---

<a id="trail"></a>

### `TRAIL`

`constant` | [tools/bx3d_render_bob.py:52](../../tools/bx3d_render_bob.py#L52)

```python
TRAIL
```

---

<a id="sun_az"></a>

### `SUN_AZ`

`constant` | [tools/bx3d_render_bob.py:75](../../tools/bx3d_render_bob.py#L75)

```python
SUN_AZ = -0.55
```

---

<a id="sun_elev"></a>

### `SUN_ELEV`

`constant` | [tools/bx3d_render_bob.py:76](../../tools/bx3d_render_bob.py#L76)

```python
SUN_ELEV = 0.42
```

---

<a id="sun_dir"></a>

### `SUN_DIR`

`constant` | [tools/bx3d_render_bob.py:77](../../tools/bx3d_render_bob.py#L77)

```python
SUN_DIR
```

---

<a id="ref_sheet"></a>

### `REF_SHEET`

`constant` | [tools/bx3d_render_bob.py:747](../../tools/bx3d_render_bob.py#L747)

```python
REF_SHEET = Path(__file__).resolve().parent / 'assets' / 'mario64_sprites_mfgg.png'
```

---

<a id="ref_bg_tolerance"></a>

### `REF_BG_TOLERANCE`

`constant` | [tools/bx3d_render_bob.py:748](../../tools/bx3d_render_bob.py#L748)

```python
REF_BG_TOLERANCE = 55.0
```

---

<a id="mario_ref_boxes"></a>

### `MARIO_REF_BOXES`

`constant` | [tools/bx3d_render_bob.py:749](../../tools/bx3d_render_bob.py#L749)

```python
MARIO_REF_BOXES
```

---

<a id="mario_icon_box"></a>

### `MARIO_ICON_BOX`

`constant` | [tools/bx3d_render_bob.py:755](../../tools/bx3d_render_bob.py#L755)

```python
MARIO_ICON_BOX = (584, 156, 730, 302)
```

---

<a id="mario_sprite_w"></a>

### `MARIO_SPRITE_W`

`constant` | [tools/bx3d_render_bob.py:756](../../tools/bx3d_render_bob.py#L756)

```python
MARIO_SPRITE_W = 44
```

---

<a id="mario_sprite_h"></a>

### `MARIO_SPRITE_H`

`constant` | [tools/bx3d_render_bob.py:757](../../tools/bx3d_render_bob.py#L757)

```python
MARIO_SPRITE_H = 64
```

---

<a id="p"></a>

### `P`

`constant` | [tools/bx3d_render_bob.py:812](../../tools/bx3d_render_bob.py#L812)

```python
P
```

---

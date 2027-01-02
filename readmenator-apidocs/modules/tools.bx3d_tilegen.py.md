# `tools.bx3d_tilegen`

> Source: [tools/bx3d_tilegen.py:1](../../tools/bx3d_tilegen.py#L1) | language `py` | coverage 5.9% | [API index](../index.md)

bx3d_tilegen.py -- tile-map level generator for MiniOS BX3D games.

DoomEdit's in-OS authoring path, adapted to the pre-rendered tile engine:
a one-char-per-tile grid (legend below) becomes a self-contained 7x7..9x9
level pack of 4-heading first-person views plus a BXM1 metadata trailer that
progs/src/bxexplore.cvm reads. Presets, procedural random maps and a
fail-closed validator mirror the Doom map generator contract.

Grid legend:
  #  stone wall      B  brick wall     M  metal wall
  .  floor           ~  water/hazard (blocked)
  P  player start    E  exit pad       C  coin
Commands:
  check  <grid.txt>             validate a grid file
  render <grid.txt> <out.bx3d>  build one level pack
  preset <name|index> <out>     build a bundled preset
  random [--seed N] <out>       grow a connected random level
  info   <pack.bx3d>            print the BXM1 metadata summary
  presets                       list preset names

## Contents

- **Classes:** [`TileGenConfig`](#tilegenconfig), [`Grid`](#grid)
- **Functions:** [`validate_grid`](#validate_grid), [`load_grid_file`](#load_grid_file), [`build_metadata`](#build_metadata), [`render_cell_view`](#render_cell_view), [`render_views`](#render_views), [`make_sprites`](#make_sprites), [`build_pack`](#build_pack), [`parse_pack`](#parse_pack), [`random_grid`](#random_grid), [`main`](#main)
- **Constants:** [`CFG`](#cfg), [`PALETTE`](#palette), [`WALL_KINDS`](#wall_kinds), [`HAZARD`](#hazard), [`FLOOR`](#floor), [`PRESETS`](#presets)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class TileGenConfig
    TileGenConfig : int cell
    TileGenConfig : int wall_h
    TileGenConfig : int eye
    TileGenConfig : int focal
    TileGenConfig : int horizon
    TileGenConfig : int width
    TileGenConfig : int height
    TileGenConfig : int max_grid
    TileGenConfig : bytes meta_magic
    TileGenConfig : int views_per_lib
    TileGenConfig : int kmeans_rounds
    TileGenConfig : int seed
    TileGenConfig : int random_attempts
    TileGenConfig : pack_cfg()
    class Grid
    Grid : __init__()
    Grid : kind()
    Grid : blocked()
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_bx3d_tilegen_py__load_grid_file(["load_grid_file"])
    n_tools_bx3d_tilegen_py__validate_grid(["validate_grid"])
    n_tools_bx3d_tilegen_py__render_cell_view(["render_cell_view"])
    n_tools_bx3d_tilegen_py__Grid_kind(["Grid.kind"])
    n_tools_bx3d_tilegen_py__render_views(["render_views"])
    n_tools_bx3d_tilegen_py__build_pack(["build_pack"])
    n_tools_bx3d_tilegen_py__build_metadata(["build_metadata"])
    n_tools_bx3d_tilegen_py__make_sprites(["make_sprites"])
    n_tools_bx3d_tilegen_py__random_grid(["random_grid"])
    n_tools_bx3d_tilegen_py__Grid___init__(["Grid.__init__"])
    n_tools_bx3d_tilegen_py__main(["main"])
    n_tools_bx3d_tilegen_py__parse_pack(["parse_pack"])
    n_tools_bx3d_tilegen_py__TileGenConfig_pack_cfg(["TileGenConfig.pack_cfg"])
    n_tools_bx3d_pack_py__BX3DPackConfig["bx3d_pack.BX3DPackConfig"]
    n_headers_sched_h__bytes["sched.bytes"]
    n_tools_bx3d_pack_py__sprite_from_image["bx3d_pack.sprite_from_image"]
    n_tools_bx3d_pack_py__encode_views["bx3d_pack.encode_views"]
    n_tools_bx3d_pack_py__write_pack["bx3d_pack.write_pack"]
    n_tools_bx3d_tilegen_py__load_grid_file --> n_tools_bx3d_tilegen_py__validate_grid
    n_tools_bx3d_tilegen_py__render_cell_view --> n_tools_bx3d_tilegen_py__Grid_kind
    n_tools_bx3d_tilegen_py__render_views --> n_tools_bx3d_tilegen_py__render_cell_view
    n_tools_bx3d_tilegen_py__build_pack --> n_tools_bx3d_tilegen_py__build_metadata
    n_tools_bx3d_tilegen_py__build_pack --> n_tools_bx3d_tilegen_py__make_sprites
    n_tools_bx3d_tilegen_py__build_pack --> n_tools_bx3d_tilegen_py__render_views
    n_tools_bx3d_tilegen_py__random_grid --> n_tools_bx3d_tilegen_py__Grid___init__
    n_tools_bx3d_tilegen_py__random_grid --> n_tools_bx3d_tilegen_py__validate_grid
    n_tools_bx3d_tilegen_py__main --> n_tools_bx3d_tilegen_py__Grid___init__
    n_tools_bx3d_tilegen_py__main --> n_tools_bx3d_tilegen_py__build_pack
    n_tools_bx3d_tilegen_py__main --> n_tools_bx3d_tilegen_py__load_grid_file
    n_tools_bx3d_tilegen_py__main --> n_tools_bx3d_tilegen_py__parse_pack
    n_tools_bx3d_tilegen_py__main --> n_tools_bx3d_tilegen_py__random_grid
    n_tools_bx3d_tilegen_py__main --> n_tools_bx3d_tilegen_py__validate_grid
    n_tools_bx3d_tilegen_py__TileGenConfig_pack_cfg -.-> n_tools_bx3d_pack_py__BX3DPackConfig
    n_tools_bx3d_tilegen_py__build_metadata -.-> n_headers_sched_h__bytes
    n_tools_bx3d_tilegen_py__make_sprites -.-> n_tools_bx3d_pack_py__sprite_from_image
    n_tools_bx3d_tilegen_py__build_pack -.-> n_headers_sched_h__bytes
    n_tools_bx3d_tilegen_py__build_pack -.-> n_tools_bx3d_pack_py__encode_views
    n_tools_bx3d_tilegen_py__build_pack -.-> n_tools_bx3d_pack_py__write_pack
```

## Classes

<a id="tilegenconfig"></a>

### `TileGenConfig`

`class` `dataclass` | [tools/bx3d_tilegen.py:40](../../tools/bx3d_tilegen.py#L40)

Decorators: `@dataclass`

```python
class TileGenConfig
```

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`cell`](#tilegenconfig-cell) | `int` | `100` |  |
| [`wall_h`](#tilegenconfig-wall_h) | `int` | `100` |  |
| [`eye`](#tilegenconfig-eye) | `int` | `50` |  |
| [`focal`](#tilegenconfig-focal) | `int` | `240` |  |
| [`horizon`](#tilegenconfig-horizon) | `int` | `95` |  |
| [`width`](#tilegenconfig-width) | `int` | `320` |  |
| [`height`](#tilegenconfig-height) | `int` | `200` |  |
| [`max_grid`](#tilegenconfig-max_grid) | `int` | `9` |  |
| [`meta_magic`](#tilegenconfig-meta_magic) | `bytes` | `b'BXM1'` |  |
| [`views_per_lib`](#tilegenconfig-views_per_lib) | `int` | `28` |  |
| [`kmeans_rounds`](#tilegenconfig-kmeans_rounds) | `int` | `18` |  |
| [`seed`](#tilegenconfig-seed) | `int` | `11` |  |
| [`random_attempts`](#tilegenconfig-random_attempts) | `int` | `200` |  |

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`pack_cfg`](#tilegenconfig-pack_cfg) | property |  |

<a id="tilegenconfig-pack_cfg"></a>

#### `TileGenConfig.pack_cfg`

`property` | [tools/bx3d_tilegen.py:56](../../tools/bx3d_tilegen.py#L56)

Decorators: `@property`

```python
def pack_cfg(self) -> BX3DPackConfig
```

**Returns:** `BX3DPackConfig`

*Calls:* [`BX3DPackConfig`](tools.bx3d_pack.py.md#bx3dpackconfig)

---

<a id="grid"></a>

### `Grid`

`class` | [tools/bx3d_tilegen.py:114](../../tools/bx3d_tilegen.py#L114)

```python
class Grid
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`__init__`](#grid-__init__) | constructor |  |
| [`kind`](#grid-kind) | method |  |
| [`blocked`](#grid-blocked) | method |  |

<a id="grid-__init__"></a>

#### `Grid.__init__`

`constructor` | [tools/bx3d_tilegen.py:115](../../tools/bx3d_tilegen.py#L115)

```python
def __init__(self, rows: list[str], cfg: TileGenConfig = CFG)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rows` | `list[str]` |  |  |
| `cfg` | `TileGenConfig` | `CFG` |  |

**Raises**

- `ValueError`: (raised in the body, not documented)

*Called by:* [`main`](#main), [`random_grid`](#random_grid)

<a id="grid-kind"></a>

#### `Grid.kind`

`method` | [tools/bx3d_tilegen.py:125](../../tools/bx3d_tilegen.py#L125)

```python
def kind(self, x: int, z: int) -> int
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `z` | `int` |  |  |

**Returns:** `int`

*Called by:* [`render_cell_view`](#render_cell_view)

<a id="grid-blocked"></a>

#### `Grid.blocked`

`method` | [tools/bx3d_tilegen.py:135](../../tools/bx3d_tilegen.py#L135)

```python
def blocked(self, x: int, z: int) -> bool
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `z` | `int` |  |  |

**Returns:** `bool`

---

## Functions

<a id="validate_grid"></a>

### `validate_grid`

`function` | [tools/bx3d_tilegen.py:142](../../tools/bx3d_tilegen.py#L142)

```python
def validate_grid(rows: list[str], cfg: TileGenConfig = CFG) -> list[str]
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rows` | `list[str]` |  |  |
| `cfg` | `TileGenConfig` | `CFG` |  |

**Returns:** `list[str]`

*Called by:* [`load_grid_file`](#load_grid_file), [`main`](#main), [`random_grid`](#random_grid)

---

<a id="load_grid_file"></a>

### `load_grid_file`

`function` | [tools/bx3d_tilegen.py:207](../../tools/bx3d_tilegen.py#L207)

```python
def load_grid_file(path: str) -> tuple[list[str], list[str]]
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `str` |  |  |

**Returns:** `tuple[list[str], list[str]]`

*Calls:* [`validate_grid`](#validate_grid)

*Called by:* [`main`](#main)

---

<a id="build_metadata"></a>

### `build_metadata`

`function` | [tools/bx3d_tilegen.py:213](../../tools/bx3d_tilegen.py#L213)

```python
def build_metadata(grid: Grid) -> bytes
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `grid` | `Grid` |  |  |

**Returns:** `bytes`

*Calls:* [`bytes`](headers.sched.h.md#bytes)

*Called by:* [`build_pack`](#build_pack)

---

<a id="render_cell_view"></a>

### `render_cell_view`

`function` | [tools/bx3d_tilegen.py:246](../../tools/bx3d_tilegen.py#L246)

```python
def render_cell_view(grid: Grid, gx: int, gz: int, heading: int) -> np.ndarray
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `grid` | `Grid` |  |  |
| `gx` | `int` |  |  |
| `gz` | `int` |  |  |
| `heading` | `int` |  |  |

**Returns:** `np.ndarray`

*Calls:* [`Grid.kind`](#grid-kind)

*Called by:* [`render_views`](#render_views)

---

<a id="render_views"></a>

### `render_views`

`function` | [tools/bx3d_tilegen.py:384](../../tools/bx3d_tilegen.py#L384)

```python
def render_views(grid: Grid) -> np.ndarray
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `grid` | `Grid` |  |  |

**Returns:** `np.ndarray`

*Calls:* [`render_cell_view`](#render_cell_view)

*Called by:* [`build_pack`](#build_pack)

---

<a id="make_sprites"></a>

### `make_sprites`

`function` | [tools/bx3d_tilegen.py:393](../../tools/bx3d_tilegen.py#L393)

```python
def make_sprites(pal: np.ndarray)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pal` | `np.ndarray` |  |  |

*Calls:* [`sprite_from_image`](tools.bx3d_pack.py.md#sprite_from_image)

*Called by:* [`build_pack`](#build_pack)

---

<a id="build_pack"></a>

### `build_pack`

`function` | [tools/bx3d_tilegen.py:419](../../tools/bx3d_tilegen.py#L419)

```python
def build_pack(grid: Grid, out_path: str) -> None
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `grid` | `Grid` |  |  |
| `out_path` | `str` |  |  |

*Calls:* [`bytes`](headers.sched.h.md#bytes), [`encode_views`](tools.bx3d_pack.py.md#encode_views), [`write_pack`](tools.bx3d_pack.py.md#write_pack), [`build_metadata`](#build_metadata), [`make_sprites`](#make_sprites), [`render_views`](#render_views)

*Called by:* [`main`](#main)

---

<a id="parse_pack"></a>

### `parse_pack`

`function` | [tools/bx3d_tilegen.py:435](../../tools/bx3d_tilegen.py#L435)

```python
def parse_pack(path: str) -> dict
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `str` |  |  |

**Returns:** `dict`

**Raises**

- `ValueError`: (raised in the body, not documented)

*Called by:* [`main`](#main)

---

<a id="random_grid"></a>

### `random_grid`

`function` | [tools/bx3d_tilegen.py:450](../../tools/bx3d_tilegen.py#L450)

```python
def random_grid(seed: int, size: int = 7, cfg: TileGenConfig = CFG) -> Grid
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `seed` | `int` |  |  |
| `size` | `int` | `7` |  |
| `cfg` | `TileGenConfig` | `CFG` |  |

**Returns:** `Grid`

**Raises**

- `ValueError`: (raised in the body, not documented)

*Calls:* [`Grid.__init__`](#grid-__init__), [`validate_grid`](#validate_grid)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/bx3d_tilegen.py:504](../../tools/bx3d_tilegen.py#L504)

```python
def main() -> int
```

**Returns:** `int`

*Calls:* [`Grid.__init__`](#grid-__init__), [`build_pack`](#build_pack), [`load_grid_file`](#load_grid_file), [`parse_pack`](#parse_pack), [`random_grid`](#random_grid), [`validate_grid`](#validate_grid)

---

## Constants

<a id="cfg"></a>

### `CFG`

`constant` | [tools/bx3d_tilegen.py:62](../../tools/bx3d_tilegen.py#L62)

```python
CFG = TileGenConfig()
```

---

<a id="palette"></a>

### `PALETTE`

`constant` | [tools/bx3d_tilegen.py:64](../../tools/bx3d_tilegen.py#L64)

```python
PALETTE
```

---

<a id="wall_kinds"></a>

### `WALL_KINDS`

`constant` | [tools/bx3d_tilegen.py:71](../../tools/bx3d_tilegen.py#L71)

```python
WALL_KINDS = {'#': 1, 'B': 2, 'M': 3}
```

---

<a id="hazard"></a>

### `HAZARD`

`constant` | [tools/bx3d_tilegen.py:72](../../tools/bx3d_tilegen.py#L72)

```python
HAZARD = '~'
```

---

<a id="floor"></a>

### `FLOOR`

`constant` | [tools/bx3d_tilegen.py:73](../../tools/bx3d_tilegen.py#L73)

```python
FLOOR = '.'
```

---

<a id="presets"></a>

### `PRESETS`

`constant` | [tools/bx3d_tilegen.py:74](../../tools/bx3d_tilegen.py#L74)

```python
PRESETS
```

---

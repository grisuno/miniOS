# `tools.bx3d_render_ride`

> Source: [tools/bx3d_render_ride.py:1](../../tools/bx3d_render_ride.py#L1) | language `py` | coverage 18.2% | [API index](../index.md)

bx3d_render_ride.py -- render the Fake3D Ride scene pack for MiniOS.

Port of the pre-rendered ride from LukaszDziwosz/fake3d128: 196 camera
positions around a closed forest track, a heightfield with procedural hills,
marker posts, trees and three gates, then BX3D tile encoding to 320x200.
Writes progs/bx3d_ride.bx3d with the three car poses as sprites.

## Contents

- **Functions:** [`smooth`](#smooth), [`track`](#track), [`value_noise`](#value_noise), [`build_world`](#build_world), [`bilinear`](#bilinear), [`scenery`](#scenery), [`sky`](#sky), [`render`](#render), [`car_sprite`](#car_sprite), [`main`](#main)
- **Constants:** [`VIEWS`](#views), [`WORLD`](#world), [`GRID`](#grid), [`ROAD`](#road), [`KERB`](#kerb), [`EYE`](#eye), [`FOCAL`](#focal), [`PIXEL_ASPECT`](#pixel_aspect), [`HORIZON`](#horizon), [`CFG`](#cfg), [`GATES`](#gates)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_bx3d_render_ride_py__value_noise(["value_noise"])
    n_tools_bx3d_render_ride_py__smooth(["smooth"])
    n_tools_bx3d_render_ride_py__build_world(["build_world"])
    n_tools_bx3d_render_ride_py__track(["track"])
    n_tools_bx3d_render_ride_py__scenery(["scenery"])
    n_tools_bx3d_render_ride_py__bilinear(["bilinear"])
    n_tools_bx3d_render_ride_py__sky(["sky"])
    n_tools_bx3d_render_ride_py__render(["render"])
    n_tools_bx3d_render_ride_py__main(["main"])
    n_tools_bx3d_render_ride_py__car_sprite(["car_sprite"])
    n_tools_bx3d_pack_py__encode_views["bx3d_pack.encode_views"]
    n_tools_bx3d_pack_py__fit_palette["bx3d_pack.fit_palette"]
    n_tools_bx3d_pack_py__sprite_from_image["bx3d_pack.sprite_from_image"]
    n_tools_bx3d_pack_py__write_pack["bx3d_pack.write_pack"]
    n_tools_bx3d_render_ride_py__value_noise --> n_tools_bx3d_render_ride_py__smooth
    n_tools_bx3d_render_ride_py__build_world --> n_tools_bx3d_render_ride_py__smooth
    n_tools_bx3d_render_ride_py__build_world --> n_tools_bx3d_render_ride_py__track
    n_tools_bx3d_render_ride_py__build_world --> n_tools_bx3d_render_ride_py__value_noise
    n_tools_bx3d_render_ride_py__scenery --> n_tools_bx3d_render_ride_py__bilinear
    n_tools_bx3d_render_ride_py__scenery --> n_tools_bx3d_render_ride_py__track
    n_tools_bx3d_render_ride_py__sky --> n_tools_bx3d_render_ride_py__smooth
    n_tools_bx3d_render_ride_py__render --> n_tools_bx3d_render_ride_py__bilinear
    n_tools_bx3d_render_ride_py__render --> n_tools_bx3d_render_ride_py__sky
    n_tools_bx3d_render_ride_py__render --> n_tools_bx3d_render_ride_py__smooth
    n_tools_bx3d_render_ride_py__render --> n_tools_bx3d_render_ride_py__track
    n_tools_bx3d_render_ride_py__main --> n_tools_bx3d_render_ride_py__car_sprite
    n_tools_bx3d_render_ride_py__main -.-> n_tools_bx3d_pack_py__encode_views
    n_tools_bx3d_render_ride_py__main -.-> n_tools_bx3d_pack_py__fit_palette
    n_tools_bx3d_render_ride_py__main -.-> n_tools_bx3d_pack_py__sprite_from_image
    n_tools_bx3d_render_ride_py__main -.-> n_tools_bx3d_pack_py__write_pack
```

## Functions

<a id="smooth"></a>

### `smooth`

`function` | [tools/bx3d_render_ride.py:37](../../tools/bx3d_render_ride.py#L37)

```python
def smooth(a, b, x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `b` |  |  |  |
| `x` |  |  |  |

*Called by:* [`build_world`](#build_world), [`render`](#render), [`sky`](#sky), [`value_noise`](#value_noise)

---

<a id="track"></a>

### `track`

`function` | [tools/bx3d_render_ride.py:42](../../tools/bx3d_render_ride.py#L42)

```python
def track(n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |

*Called by:* [`build_world`](#build_world), [`render`](#render), [`scenery`](#scenery)

---

<a id="value_noise"></a>

### `value_noise`

`function` | [tools/bx3d_render_ride.py:51](../../tools/bx3d_render_ride.py#L51)

```python
def value_noise(x, z, scale, seed)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `z` |  |  |  |
| `scale` |  |  |  |
| `seed` |  |  |  |

*Calls:* [`smooth`](#smooth)

*Called by:* [`build_world`](#build_world)

---

<a id="build_world"></a>

### `build_world`

`function` | [tools/bx3d_render_ride.py:61](../../tools/bx3d_render_ride.py#L61)

```python
def build_world()
```

*Calls:* [`smooth`](#smooth), [`track`](#track), [`value_noise`](#value_noise)

---

<a id="bilinear"></a>

### `bilinear`

`function` | [tools/bx3d_render_ride.py:89](../../tools/bx3d_render_ride.py#L89)

```python
def bilinear(m, x, z)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` |  |  |  |
| `x` |  |  |  |
| `z` |  |  |  |

*Called by:* [`render`](#render), [`scenery`](#scenery)

---

<a id="scenery"></a>

### `scenery`

`function` | [tools/bx3d_render_ride.py:100](../../tools/bx3d_render_ride.py#L100)

```python
def scenery(w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` |  |  |  |

*Calls:* [`bilinear`](#bilinear), [`track`](#track)

---

<a id="sky"></a>

### `sky`

`function` | [tools/bx3d_render_ride.py:123](../../tools/bx3d_render_ride.py#L123)

```python
def sky(az, el)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `az` |  |  |  |
| `el` |  |  |  |

*Calls:* [`smooth`](#smooth)

*Called by:* [`render`](#render)

---

<a id="render"></a>

### `render`

`function` | [tools/bx3d_render_ride.py:134](../../tools/bx3d_render_ride.py#L134)

```python
def render(view, w, things)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view` |  |  |  |
| `w` |  |  |  |
| `things` |  |  |  |

*Calls:* [`bilinear`](#bilinear), [`sky`](#sky), [`smooth`](#smooth), [`track`](#track)

---

<a id="car_sprite"></a>

### `car_sprite`

`function` | [tools/bx3d_render_ride.py:287](../../tools/bx3d_render_ride.py#L287)

```python
def car_sprite(turn: int) -> Image.Image
```

RGBA 144x48 car (drawn on an 8px cell grid), dark-on-white C128 plate.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `turn` | `int` |  |  |

**Returns:** `Image.Image`

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/bx3d_render_ride.py:355](../../tools/bx3d_render_ride.py#L355)

```python
def main()
```

*Calls:* [`encode_views`](tools.bx3d_pack.py.md#encode_views), [`fit_palette`](tools.bx3d_pack.py.md#fit_palette), [`sprite_from_image`](tools.bx3d_pack.py.md#sprite_from_image), [`write_pack`](tools.bx3d_pack.py.md#write_pack), [`car_sprite`](#car_sprite)

---

## Constants

<a id="views"></a>

### `VIEWS`

`constant` | [tools/bx3d_render_ride.py:22](../../tools/bx3d_render_ride.py#L22)

```python
VIEWS = 196
```

---

<a id="world"></a>

### `WORLD`

`constant` | [tools/bx3d_render_ride.py:24](../../tools/bx3d_render_ride.py#L24)

```python
WORLD = 150.0
```

---

<a id="grid"></a>

### `GRID`

`constant` | [tools/bx3d_render_ride.py:25](../../tools/bx3d_render_ride.py#L25)

```python
GRID = 1024
```

---

<a id="road"></a>

### `ROAD`

`constant` | [tools/bx3d_render_ride.py:26](../../tools/bx3d_render_ride.py#L26)

```python
ROAD = 4.6
```

---

<a id="kerb"></a>

### `KERB`

`constant` | [tools/bx3d_render_ride.py:27](../../tools/bx3d_render_ride.py#L27)

```python
KERB = 5.5
```

---

<a id="eye"></a>

### `EYE`

`constant` | [tools/bx3d_render_ride.py:28](../../tools/bx3d_render_ride.py#L28)

```python
EYE = 2.7
```

---

<a id="focal"></a>

### `FOCAL`

`constant` | [tools/bx3d_render_ride.py:29](../../tools/bx3d_render_ride.py#L29)

```python
FOCAL = 0.62 * W
```

---

<a id="pixel_aspect"></a>

### `PIXEL_ASPECT`

`constant` | [tools/bx3d_render_ride.py:30](../../tools/bx3d_render_ride.py#L30)

```python
PIXEL_ASPECT = 0.766
```

---

<a id="horizon"></a>

### `HORIZON`

`constant` | [tools/bx3d_render_ride.py:31](../../tools/bx3d_render_ride.py#L31)

```python
HORIZON = 0.4
```

---

<a id="cfg"></a>

### `CFG`

`constant` | [tools/bx3d_render_ride.py:32](../../tools/bx3d_render_ride.py#L32)

```python
CFG = BX3DPackConfig(views_per_lib=28, kmeans_rounds=18)
```

---

<a id="gates"></a>

### `GATES`

`constant` | [tools/bx3d_render_ride.py:119](../../tools/bx3d_render_ride.py#L119)

```python
GATES
```

---

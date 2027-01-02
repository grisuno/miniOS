# `progs/src/bxexplore.c`

> Source: [progs/src/bxexplore.c:1](../../progs/src/bxexplore.c#L1) | language `c` | coverage 5.0% | [API index](../index.md)

bxexplore.c - generic BX3D tile-map level player (CVM module).

## Contents

- **Functions:** [`ex_hud`](#ex_hud), [`ex_world_x`](#ex_world_x), [`ex_world_z`](#ex_world_z), [`ex_project`](#ex_project), [`ex_draw_sprites`](#ex_draw_sprites), [`ex_blocked`](#ex_blocked), [`ex_step`](#ex_step), [`ex_parse_args`](#ex_parse_args), [`main`](#main)
- **Macros:** [`EX_FOCAL`](#ex_focal), [`EX_HORIZON`](#ex_horizon), [`EX_EYE`](#ex_eye), [`EX_CELL`](#ex_cell), [`EX_MAX`](#ex_max), [`EX_SLOTS`](#ex_slots), [`EX_SPR_COIN`](#ex_spr_coin), [`EX_SPR_STAR`](#ex_spr_star), [`EX_MOVE_CD`](#ex_move_cd), [`EX_FRAME_MS`](#ex_frame_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_bxexplore_c__ex_draw_sprites(["ex_draw_sprites"])
    n_progs_src_bxexplore_c__ex_project(["ex_project"])
    n_progs_src_bxexplore_c__ex_world_x(["ex_world_x"])
    n_progs_src_bxexplore_c__ex_world_z(["ex_world_z"])
    n_progs_src_bxexplore_c__ex_step(["ex_step"])
    n_progs_src_bxexplore_c__ex_blocked(["ex_blocked"])
    n_progs_src_bxexplore_c__main(["main"])
    n_progs_src_bxexplore_c__ex_hud(["ex_hud"])
    n_progs_src_bxexplore_c__ex_parse_args(["ex_parse_args"])
    n_progs_src_bx3d_h__bx_fill["bx3d.bx_fill"]
    n_progs_src_bx3d_h__bx_text["bx3d.bx_text"]
    n_progs_src_bx3d_h__bx_text_centered["bx3d.bx_text_centered"]
    n_progs_src_bx3d_h__bx_draw_sprite["bx3d.bx_draw_sprite"]
    n_progs_src_bx3d_h__bx_sprite_pixels["bx3d.bx_sprite_pixels"]
    n_progs_src_bx3d_h__bx_sfx["bx3d.bx_sfx"]
    n_progs_src_bx3d_h__bx_parse_int["bx3d.bx_parse_int"]
    n_progs_src_bx3d_h__bx_down["bx3d.bx_down"]
    n_progs_src_bx3d_h__bx_hit["bx3d.bx_hit"]
    n_progs_src_bx3d_h__bx_init["bx3d.bx_init"]
    n_progs_src_bx3d_h__bx_meta["bx3d.bx_meta"]
    n_progs_src_bx3d_h__bx_now["bx3d.bx_now"]
    n_progs_src_bx3d_h__bx_poll["bx3d.bx_poll"]
    n_progs_src_bx3d_h__bx_present["bx3d.bx_present"]
    n_progs_src_bx3d_h__bx_quit["bx3d.bx_quit"]
    n_progs_src_bx3d_h__bx_rd32["bx3d.bx_rd32"]
    n_progs_src_bxexplore_c__ex_draw_sprites --> n_progs_src_bxexplore_c__ex_project
    n_progs_src_bxexplore_c__ex_draw_sprites --> n_progs_src_bxexplore_c__ex_world_x
    n_progs_src_bxexplore_c__ex_draw_sprites --> n_progs_src_bxexplore_c__ex_world_z
    n_progs_src_bxexplore_c__ex_step --> n_progs_src_bxexplore_c__ex_blocked
    n_progs_src_bxexplore_c__main --> n_progs_src_bxexplore_c__ex_draw_sprites
    n_progs_src_bxexplore_c__main --> n_progs_src_bxexplore_c__ex_hud
    n_progs_src_bxexplore_c__main --> n_progs_src_bxexplore_c__ex_parse_args
    n_progs_src_bxexplore_c__main --> n_progs_src_bxexplore_c__ex_step
    n_progs_src_bxexplore_c__ex_hud -.-> n_progs_src_bx3d_h__bx_fill
    n_progs_src_bxexplore_c__ex_hud -.-> n_progs_src_bx3d_h__bx_text
    n_progs_src_bxexplore_c__ex_hud -.-> n_progs_src_bx3d_h__bx_text_centered
    n_progs_src_bxexplore_c__ex_draw_sprites -.-> n_progs_src_bx3d_h__bx_draw_sprite
    n_progs_src_bxexplore_c__ex_draw_sprites -.-> n_progs_src_bx3d_h__bx_sprite_pixels
    n_progs_src_bxexplore_c__ex_step -.-> n_progs_src_bx3d_h__bx_sfx
    n_progs_src_bxexplore_c__ex_parse_args -.-> n_progs_src_bx3d_h__bx_parse_int
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_down
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_hit
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_init
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_meta
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_now
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_poll
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_present
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_quit
    n_progs_src_bxexplore_c__main -.-> n_progs_src_bx3d_h__bx_rd32
```

## Functions

<a id="ex_hud"></a>

### `ex_hud`

`function` | [progs/src/bxexplore.c:37](../../progs/src/bxexplore.c#L37)

```c
void ex_hud(void)
```

*Calls:* [`bx_fill`](progs.src.bx3d.h.md#bx_fill), [`bx_text`](progs.src.bx3d.h.md#bx_text), [`bx_text_centered`](progs.src.bx3d.h.md#bx_text_centered)

*Called by:* [`main`](#main)

---

<a id="ex_world_x"></a>

### `ex_world_x`

`function` | [progs/src/bxexplore.c:66](../../progs/src/bxexplore.c#L66)

```c
int ex_world_x(int cell)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `int` |  |  |

**Returns:** `int`

*Called by:* [`ex_draw_sprites`](#ex_draw_sprites)

---

<a id="ex_world_z"></a>

### `ex_world_z`

`function` | [progs/src/bxexplore.c:71](../../progs/src/bxexplore.c#L71)

```c
int ex_world_z(int cell)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `int` |  |  |

**Returns:** `int`

*Called by:* [`ex_draw_sprites`](#ex_draw_sprites)

---

<a id="ex_project"></a>

### `ex_project`

`function` | [progs/src/bxexplore.c:76](../../progs/src/bxexplore.c#L76)

```c
void ex_project(int ex, int ez, int ey, int *sx, int *sy, int *sf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ex` | `int` |  |  |
| `ez` | `int` |  |  |
| `ey` | `int` |  |  |
| `sx` | `int *` |  |  |
| `sy` | `int *` |  |  |
| `sf` | `int *` |  |  |

*Called by:* [`ex_draw_sprites`](#ex_draw_sprites)

---

<a id="ex_draw_sprites"></a>

### `ex_draw_sprites`

`function` | [progs/src/bxexplore.c:97](../../progs/src/bxexplore.c#L97)

```c
void ex_draw_sprites(void)
```

*Calls:* [`bx_draw_sprite`](progs.src.bx3d.h.md#bx_draw_sprite), [`bx_sprite_pixels`](progs.src.bx3d.h.md#bx_sprite_pixels), [`ex_project`](#ex_project), [`ex_world_x`](#ex_world_x), [`ex_world_z`](#ex_world_z)

*Called by:* [`main`](#main)

---

<a id="ex_blocked"></a>

### `ex_blocked`

`function` | [progs/src/bxexplore.c:155](../../progs/src/bxexplore.c#L155)

```c
int ex_blocked(int cell)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `int` |  |  |

**Returns:** `int`

*Called by:* [`ex_step`](#ex_step)

---

<a id="ex_step"></a>

### `ex_step`

`function` | [progs/src/bxexplore.c:162](../../progs/src/bxexplore.c#L162)

```c
void ex_step(int dir)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `int` |  |  |

*Calls:* [`bx_sfx`](progs.src.bx3d.h.md#bx_sfx), [`ex_blocked`](#ex_blocked)

*Called by:* [`main`](#main)

---

<a id="ex_parse_args"></a>

### `ex_parse_args`

`function` | [progs/src/bxexplore.c:196](../../progs/src/bxexplore.c#L196)

```c
int ex_parse_args(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`bx_parse_int`](progs.src.bx3d.h.md#bx_parse_int)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/bxexplore.c:213](../../progs/src/bxexplore.c#L213)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`bx_down`](progs.src.bx3d.h.md#bx_down), [`bx_hit`](progs.src.bx3d.h.md#bx_hit), [`bx_init`](progs.src.bx3d.h.md#bx_init), [`bx_meta`](progs.src.bx3d.h.md#bx_meta), [`bx_now`](progs.src.bx3d.h.md#bx_now), [`bx_poll`](progs.src.bx3d.h.md#bx_poll), [`bx_present`](progs.src.bx3d.h.md#bx_present), [`bx_quit`](progs.src.bx3d.h.md#bx_quit), [`bx_rd32`](progs.src.bx3d.h.md#bx_rd32), [`bx_render_view`](progs.src.bx3d.h.md#bx_render_view), [`bx_sfx_poll`](progs.src.bx3d.h.md#bx_sfx_poll), [`bx_sfx_stop`](progs.src.bx3d.h.md#bx_sfx_stop) and 7 more

---

## Macros

<a id="ex_focal"></a>

### `EX_FOCAL`

`macro` | [progs/src/bxexplore.c:11](../../progs/src/bxexplore.c#L11)

```c
#define EX_FOCAL
```

---

<a id="ex_horizon"></a>

### `EX_HORIZON`

`macro` | [progs/src/bxexplore.c:12](../../progs/src/bxexplore.c#L12)

```c
#define EX_HORIZON
```

---

<a id="ex_eye"></a>

### `EX_EYE`

`macro` | [progs/src/bxexplore.c:13](../../progs/src/bxexplore.c#L13)

```c
#define EX_EYE
```

---

<a id="ex_cell"></a>

### `EX_CELL`

`macro` | [progs/src/bxexplore.c:14](../../progs/src/bxexplore.c#L14)

```c
#define EX_CELL
```

---

<a id="ex_max"></a>

### `EX_MAX`

`macro` | [progs/src/bxexplore.c:15](../../progs/src/bxexplore.c#L15)

```c
#define EX_MAX
```

---

<a id="ex_slots"></a>

### `EX_SLOTS`

`macro` | [progs/src/bxexplore.c:16](../../progs/src/bxexplore.c#L16)

```c
#define EX_SLOTS
```

---

<a id="ex_spr_coin"></a>

### `EX_SPR_COIN`

`macro` | [progs/src/bxexplore.c:17](../../progs/src/bxexplore.c#L17)

```c
#define EX_SPR_COIN
```

---

<a id="ex_spr_star"></a>

### `EX_SPR_STAR`

`macro` | [progs/src/bxexplore.c:18](../../progs/src/bxexplore.c#L18)

```c
#define EX_SPR_STAR
```

---

<a id="ex_move_cd"></a>

### `EX_MOVE_CD`

`macro` | [progs/src/bxexplore.c:19](../../progs/src/bxexplore.c#L19)

```c
#define EX_MOVE_CD
```

---

<a id="ex_frame_ms"></a>

### `EX_FRAME_MS`

`macro` | [progs/src/bxexplore.c:20](../../progs/src/bxexplore.c#L20)

```c
#define EX_FRAME_MS
```

---

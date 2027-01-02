# `progs/src/bob.c`

> Source: [progs/src/bob.c:1](../../progs/src/bob.c#L1) | language `c` | coverage 2.7% | [API index](../index.md)

bob.c - Mario 64: Bob-omb Battlefield port for MiniOS (CVM/BX3D).

## Contents

- **Functions:** [`bob_cell_x`](#bob_cell_x), [`bob_cell_z`](#bob_cell_z), [`bob_world_x`](#bob_world_x), [`bob_world_z`](#bob_world_z), [`bob_set_msg`](#bob_set_msg), [`bob_visible`](#bob_visible), [`bob_heading_ok`](#bob_heading_ok), [`bob_pickups`](#bob_pickups), [`bob_reset`](#bob_reset), [`bob_step_move`](#bob_step_move), [`bob_action`](#bob_action), [`bob_project`](#bob_project), [`bob_tier`](#bob_tier), [`bob_draw_entities`](#bob_draw_entities), [`bob_hud`](#bob_hud), [`bob_selftest`](#bob_selftest), [`main`](#main)
- **Macros:** [`BOB_SPR_MARIO`](#bob_spr_mario), [`BOB_MARIO_FRAMES`](#bob_mario_frames), [`BOB_COIN_BASE`](#bob_coin_base), [`BOB_COIN_FRAMES`](#bob_coin_frames), [`BOB_COIN_TIERS`](#bob_coin_tiers), [`BOB_CHOMP_BASE`](#bob_chomp_base), [`BOB_CHOMP_FRAMES`](#bob_chomp_frames), [`BOB_CHOMP_TIERS`](#bob_chomp_tiers), [`BOB_KING_BASE`](#bob_king_base), [`BOB_KING_TIERS`](#bob_king_tiers), [`BOB_STAR_BASE`](#bob_star_base), [`BOB_STAR_TIERS`](#bob_star_tiers), [`BOB_SPR_COUNT`](#bob_spr_count), [`BOB_MOVE_COOLDOWN`](#bob_move_cooldown), [`BOB_FOCAL_PX`](#bob_focal_px), [`BOB_HORIZON_Y`](#bob_horizon_y), [`BOB_NEAR_F`](#bob_near_f), [`BOB_MID_F`](#bob_mid_f), [`BOB_ACT_COOLDOWN`](#bob_act_cooldown)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_bob_c__bob_pickups(["bob_pickups"])
    n_progs_src_bob_c__bob_set_msg(["bob_set_msg"])
    n_progs_src_bob_c__bob_step_move(["bob_step_move"])
    n_progs_src_bob_c__bob_action(["bob_action"])
    n_progs_src_bob_c__bob_project(["bob_project"])
    n_progs_src_bob_c__bob_world_x(["bob_world_x"])
    n_progs_src_bob_c__bob_world_z(["bob_world_z"])
    n_progs_src_bob_c__bob_draw_entities(["bob_draw_entities"])
    n_progs_src_bob_c__bob_tier(["bob_tier"])
    n_progs_src_bob_c__bob_visible(["bob_visible"])
    n_progs_src_bob_c__bob_selftest(["bob_selftest"])
    n_progs_src_bob_c__bob_reset(["bob_reset"])
    n_progs_src_bob_c__main(["main"])
    n_progs_src_bob_c__bob_hud(["bob_hud"])
    n_progs_src_bx3d_h__bx_sfx["bx3d.bx_sfx"]
    n_progs_src_bx3d_h__bx_sfx_stop["bx3d.bx_sfx_stop"]
    n_progs_src_bx3d_h__bx_draw_sprite["bx3d.bx_draw_sprite"]
    n_progs_src_bob_c__bob_pickups --> n_progs_src_bob_c__bob_set_msg
    n_progs_src_bob_c__bob_step_move --> n_progs_src_bob_c__bob_pickups
    n_progs_src_bob_c__bob_action --> n_progs_src_bob_c__bob_pickups
    n_progs_src_bob_c__bob_action --> n_progs_src_bob_c__bob_set_msg
    n_progs_src_bob_c__bob_project --> n_progs_src_bob_c__bob_world_x
    n_progs_src_bob_c__bob_project --> n_progs_src_bob_c__bob_world_z
    n_progs_src_bob_c__bob_draw_entities --> n_progs_src_bob_c__bob_project
    n_progs_src_bob_c__bob_draw_entities --> n_progs_src_bob_c__bob_tier
    n_progs_src_bob_c__bob_draw_entities --> n_progs_src_bob_c__bob_visible
    n_progs_src_bob_c__bob_draw_entities --> n_progs_src_bob_c__bob_world_x
    n_progs_src_bob_c__bob_draw_entities --> n_progs_src_bob_c__bob_world_z
    n_progs_src_bob_c__bob_selftest --> n_progs_src_bob_c__bob_action
    n_progs_src_bob_c__bob_selftest --> n_progs_src_bob_c__bob_pickups
    n_progs_src_bob_c__bob_selftest --> n_progs_src_bob_c__bob_reset
    n_progs_src_bob_c__main --> n_progs_src_bob_c__bob_action
    n_progs_src_bob_c__main --> n_progs_src_bob_c__bob_draw_entities
    n_progs_src_bob_c__main --> n_progs_src_bob_c__bob_hud
    n_progs_src_bob_c__main --> n_progs_src_bob_c__bob_reset
    n_progs_src_bob_c__main --> n_progs_src_bob_c__bob_selftest
    n_progs_src_bob_c__main --> n_progs_src_bob_c__bob_step_move
    n_progs_src_bob_c__bob_pickups -.-> n_progs_src_bx3d_h__bx_sfx
    n_progs_src_bob_c__bob_reset -.-> n_progs_src_bx3d_h__bx_sfx_stop
    n_progs_src_bob_c__bob_action -.-> n_progs_src_bx3d_h__bx_sfx
    n_progs_src_bob_c__bob_draw_entities -.-> n_progs_src_bx3d_h__bx_draw_sprite
```

## Functions

<a id="bob_cell_x"></a>

### `bob_cell_x`

`function` | [progs/src/bob.c:54](../../progs/src/bob.c#L54)

```c
int bob_cell_x(int cell)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `int` |  |  |

**Returns:** `int`

---

<a id="bob_cell_z"></a>

### `bob_cell_z`

`function` | [progs/src/bob.c:58](../../progs/src/bob.c#L58)

```c
int bob_cell_z(int cell)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `int` |  |  |

**Returns:** `int`

---

<a id="bob_world_x"></a>

### `bob_world_x`

`function` | [progs/src/bob.c:62](../../progs/src/bob.c#L62)

```c
int bob_world_x(int cell)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `int` |  |  |

**Returns:** `int`

*Called by:* [`bob_draw_entities`](#bob_draw_entities), [`bob_project`](#bob_project)

---

<a id="bob_world_z"></a>

### `bob_world_z`

`function` | [progs/src/bob.c:66](../../progs/src/bob.c#L66)

```c
int bob_world_z(int cell)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `int` |  |  |

**Returns:** `int`

*Called by:* [`bob_draw_entities`](#bob_draw_entities), [`bob_project`](#bob_project)

---

<a id="bob_set_msg"></a>

### `bob_set_msg`

`function` | [progs/src/bob.c:70](../../progs/src/bob.c#L70)

```c
void bob_set_msg(int id, int t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |
| `t` | `int` |  |  |

*Called by:* [`bob_action`](#bob_action), [`bob_pickups`](#bob_pickups)

---

<a id="bob_visible"></a>

### `bob_visible`

`function` | [progs/src/bob.c:75](../../progs/src/bob.c#L75)

```c
int bob_visible(int from, int to)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `from` | `int` |  |  |
| `to` | `int` |  |  |

**Returns:** `int`

*Called by:* [`bob_draw_entities`](#bob_draw_entities)

---

<a id="bob_heading_ok"></a>

### `bob_heading_ok`

`function` | [progs/src/bob.c:80](../../progs/src/bob.c#L80)

```c
int bob_heading_ok(int h, int cell, int target)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `int` |  |  |
| `cell` | `int` |  |  |
| `target` | `int` |  |  |

**Returns:** `int`

---

<a id="bob_pickups"></a>

### `bob_pickups`

`function` | [progs/src/bob.c:91](../../progs/src/bob.c#L91)

```c
void bob_pickups(void)
```

*Calls:* [`bob_set_msg`](#bob_set_msg), [`bx_sfx`](progs.src.bx3d.h.md#bx_sfx)

*Called by:* [`bob_action`](#bob_action), [`bob_selftest`](#bob_selftest), [`bob_step_move`](#bob_step_move)

---

<a id="bob_reset"></a>

### `bob_reset`

`function` | [progs/src/bob.c:128](../../progs/src/bob.c#L128)

```c
void bob_reset(void)
```

*Calls:* [`bx_sfx_stop`](progs.src.bx3d.h.md#bx_sfx_stop)

*Called by:* [`bob_selftest`](#bob_selftest), [`main`](#main)

---

<a id="bob_step_move"></a>

### `bob_step_move`

`function` | [progs/src/bob.c:154](../../progs/src/bob.c#L154)

```c
void bob_step_move(int dir)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `int` |  |  |

*Calls:* [`bob_pickups`](#bob_pickups)

*Called by:* [`main`](#main)

---

<a id="bob_action"></a>

### `bob_action`

`function` | [progs/src/bob.c:176](../../progs/src/bob.c#L176)

```c
void bob_action(void)
```

*Calls:* [`bob_pickups`](#bob_pickups), [`bob_set_msg`](#bob_set_msg), [`bx_sfx`](progs.src.bx3d.h.md#bx_sfx)

*Called by:* [`bob_selftest`](#bob_selftest), [`main`](#main)

---

<a id="bob_project"></a>

### `bob_project`

`function` | [progs/src/bob.c:209](../../progs/src/bob.c#L209)

```c
void bob_project(int ex, int ez, int ey, int *sx, int *sy, int *sf)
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

*Calls:* [`bob_world_x`](#bob_world_x), [`bob_world_z`](#bob_world_z)

*Called by:* [`bob_draw_entities`](#bob_draw_entities)

---

<a id="bob_tier"></a>

### `bob_tier`

`function` | [progs/src/bob.c:231](../../progs/src/bob.c#L231)

```c
int bob_tier(int f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `int` |  |  |

**Returns:** `int`

*Called by:* [`bob_draw_entities`](#bob_draw_entities)

---

<a id="bob_draw_entities"></a>

### `bob_draw_entities`

`function` | [progs/src/bob.c:237](../../progs/src/bob.c#L237)

```c
void bob_draw_entities(void)
```

*Calls:* [`bob_project`](#bob_project), [`bob_tier`](#bob_tier), [`bob_visible`](#bob_visible), [`bob_world_x`](#bob_world_x), [`bob_world_z`](#bob_world_z), [`bx_draw_sprite`](progs.src.bx3d.h.md#bx_draw_sprite), [`bx_sprite_pixels`](progs.src.bx3d.h.md#bx_sprite_pixels)

*Called by:* [`main`](#main)

---

<a id="bob_hud"></a>

### `bob_hud`

`function` | [progs/src/bob.c:353](../../progs/src/bob.c#L353)

```c
void bob_hud(void)
```

*Calls:* [`bx_fill`](progs.src.bx3d.h.md#bx_fill), [`bx_text`](progs.src.bx3d.h.md#bx_text), [`bx_text_centered`](progs.src.bx3d.h.md#bx_text_centered)

*Called by:* [`main`](#main)

---

<a id="bob_selftest"></a>

### `bob_selftest`

`function` | [progs/src/bob.c:412](../../progs/src/bob.c#L412)

```c
int bob_selftest(void)
```

**Returns:** `int`

*Calls:* [`bob_action`](#bob_action), [`bob_pickups`](#bob_pickups), [`bob_reset`](#bob_reset), [`bx_now`](progs.src.bx3d.h.md#bx_now), [`bx_sfx`](progs.src.bx3d.h.md#bx_sfx), [`bx_sfx_active`](progs.src.bx3d.h.md#bx_sfx_active), [`bx_sfx_poll`](progs.src.bx3d.h.md#bx_sfx_poll), [`bx_sfx_stop`](progs.src.bx3d.h.md#bx_sfx_stop), [`bx_wait_until`](progs.src.bx3d.h.md#bx_wait_until)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/bob.c:449](../../progs/src/bob.c#L449)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`bob_action`](#bob_action), [`bob_draw_entities`](#bob_draw_entities), [`bob_hud`](#bob_hud), [`bob_reset`](#bob_reset), [`bob_selftest`](#bob_selftest), [`bob_step_move`](#bob_step_move), [`bx_down`](progs.src.bx3d.h.md#bx_down), [`bx_draw_sprite`](progs.src.bx3d.h.md#bx_draw_sprite), [`bx_hit`](progs.src.bx3d.h.md#bx_hit), [`bx_init`](progs.src.bx3d.h.md#bx_init), [`bx_now`](progs.src.bx3d.h.md#bx_now), [`bx_parse_int`](progs.src.bx3d.h.md#bx_parse_int) and 9 more

---

## Macros

<a id="bob_spr_mario"></a>

### `BOB_SPR_MARIO`

`macro` | [progs/src/bob.c:14](../../progs/src/bob.c#L14)

```c
#define BOB_SPR_MARIO
```

---

<a id="bob_mario_frames"></a>

### `BOB_MARIO_FRAMES`

`macro` | [progs/src/bob.c:15](../../progs/src/bob.c#L15)

```c
#define BOB_MARIO_FRAMES
```

---

<a id="bob_coin_base"></a>

### `BOB_COIN_BASE`

`macro` | [progs/src/bob.c:16](../../progs/src/bob.c#L16)

```c
#define BOB_COIN_BASE
```

---

<a id="bob_coin_frames"></a>

### `BOB_COIN_FRAMES`

`macro` | [progs/src/bob.c:17](../../progs/src/bob.c#L17)

```c
#define BOB_COIN_FRAMES
```

---

<a id="bob_coin_tiers"></a>

### `BOB_COIN_TIERS`

`macro` | [progs/src/bob.c:18](../../progs/src/bob.c#L18)

```c
#define BOB_COIN_TIERS
```

---

<a id="bob_chomp_base"></a>

### `BOB_CHOMP_BASE`

`macro` | [progs/src/bob.c:19](../../progs/src/bob.c#L19)

```c
#define BOB_CHOMP_BASE
```

---

<a id="bob_chomp_frames"></a>

### `BOB_CHOMP_FRAMES`

`macro` | [progs/src/bob.c:20](../../progs/src/bob.c#L20)

```c
#define BOB_CHOMP_FRAMES
```

---

<a id="bob_chomp_tiers"></a>

### `BOB_CHOMP_TIERS`

`macro` | [progs/src/bob.c:21](../../progs/src/bob.c#L21)

```c
#define BOB_CHOMP_TIERS
```

---

<a id="bob_king_base"></a>

### `BOB_KING_BASE`

`macro` | [progs/src/bob.c:22](../../progs/src/bob.c#L22)

```c
#define BOB_KING_BASE
```

---

<a id="bob_king_tiers"></a>

### `BOB_KING_TIERS`

`macro` | [progs/src/bob.c:23](../../progs/src/bob.c#L23)

```c
#define BOB_KING_TIERS
```

---

<a id="bob_star_base"></a>

### `BOB_STAR_BASE`

`macro` | [progs/src/bob.c:24](../../progs/src/bob.c#L24)

```c
#define BOB_STAR_BASE
```

---

<a id="bob_star_tiers"></a>

### `BOB_STAR_TIERS`

`macro` | [progs/src/bob.c:25](../../progs/src/bob.c#L25)

```c
#define BOB_STAR_TIERS
```

---

<a id="bob_spr_count"></a>

### `BOB_SPR_COUNT`

`macro` | [progs/src/bob.c:26](../../progs/src/bob.c#L26)

```c
#define BOB_SPR_COUNT
```

---

<a id="bob_move_cooldown"></a>

### `BOB_MOVE_COOLDOWN`

`macro` | [progs/src/bob.c:27](../../progs/src/bob.c#L27)

```c
#define BOB_MOVE_COOLDOWN
```

---

<a id="bob_focal_px"></a>

### `BOB_FOCAL_PX`

`macro` | [progs/src/bob.c:28](../../progs/src/bob.c#L28)

```c
#define BOB_FOCAL_PX
```

---

<a id="bob_horizon_y"></a>

### `BOB_HORIZON_Y`

`macro` | [progs/src/bob.c:29](../../progs/src/bob.c#L29)

```c
#define BOB_HORIZON_Y
```

---

<a id="bob_near_f"></a>

### `BOB_NEAR_F`

`macro` | [progs/src/bob.c:30](../../progs/src/bob.c#L30)

```c
#define BOB_NEAR_F
```

---

<a id="bob_mid_f"></a>

### `BOB_MID_F`

`macro` | [progs/src/bob.c:31](../../progs/src/bob.c#L31)

```c
#define BOB_MID_F
```

---

<a id="bob_act_cooldown"></a>

### `BOB_ACT_COOLDOWN`

`macro` | [progs/src/bob.c:32](../../progs/src/bob.c#L32)

```c
#define BOB_ACT_COOLDOWN
```

---

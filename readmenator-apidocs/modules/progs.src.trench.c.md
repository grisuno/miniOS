# `progs/src/trench.c`

> Source: [progs/src/trench.c:1](../../progs/src/trench.c#L1) | language `c` | coverage 1.7% | [API index](../index.md)

trench.c - Trench Run port for MiniOS (CVM module, BX3D tile views).

## Contents

- **Functions:** [`tr_rand`](#tr_rand), [`tr_sfx`](#tr_sfx), [`tr_sfx_poll`](#tr_sfx_poll), [`tr_level`](#tr_level), [`tr_new_game`](#tr_new_game), [`tr_pair_index`](#tr_pair_index), [`tr_current_view`](#tr_current_view), [`tr_spawn_pod`](#tr_spawn_pod), [`tr_spawn_orb`](#tr_spawn_orb), [`tr_damage`](#tr_damage), [`tr_pod_hit_check`](#tr_pod_hit_check), [`tr_advance_phase`](#tr_advance_phase), [`tr_fire_bolt`](#tr_fire_bolt), [`tr_draw_pods`](#tr_draw_pods), [`tr_draw_orbs`](#tr_draw_orbs), [`tr_draw_bolts`](#tr_draw_bolts), [`tr_draw_vent`](#tr_draw_vent), [`tr_hud`](#tr_hud), [`tr_held_fire`](#tr_held_fire), [`tr_controls`](#tr_controls), [`tr_selftest`](#tr_selftest), [`main`](#main)
- **Macros:** [`TR_PAIR_BASE`](#tr_pair_base), [`TR_BARRIER_BASE`](#tr_barrier_base), [`TR_INTRO_BASE`](#tr_intro_base), [`TR_INTRO_N`](#tr_intro_n), [`TR_PAIRS`](#tr_pairs), [`TR_PHASES`](#tr_phases), [`TR_BARRIERS`](#tr_barriers), [`TR_BARRIER_K`](#tr_barrier_k), [`TR_SECTION_LEN`](#tr_section_len), [`TR_SECTORS`](#tr_sectors), [`TR_TOTAL_SECTIONS`](#tr_total_sections), [`TR_SECTORS_END`](#tr_sectors_end), [`TR_SPR_SHIP`](#tr_spr_ship), [`TR_SPR_WALL_POD`](#tr_spr_wall_pod), [`TR_SPR_FLOOR_POD`](#tr_spr_floor_pod), [`TR_SPR_ORB`](#tr_spr_orb), [`TR_SPR_VENT`](#tr_spr_vent), [`TR_HUD_Y`](#tr_hud_y), [`TR_SAFE_LOW_Y`](#tr_safe_low_y), [`TR_SAFE_HIGH_Y`](#tr_safe_high_y), [`TR_SAFE_LEFT_X`](#tr_safe_left_x), [`TR_SAFE_RIGHT_X`](#tr_safe_right_x), [`TR_MAX_PODS`](#tr_max_pods), [`TR_MAX_ORBS`](#tr_max_orbs), [`TR_MAX_BOLTS`](#tr_max_bolts), [`TR_FIRE_COOL`](#tr_fire_cool), [`TR_PHASE_MS`](#tr_phase_ms), [`TR_FRAME_MS`](#tr_frame_ms), [`TR_POD_Z`](#tr_pod_z), [`TR_POD_STEP`](#tr_pod_step), [`TR_ORB_STEP`](#tr_orb_step), [`TR_BOLT_STEP`](#tr_bolt_step), [`TR_BOLT_FAR`](#tr_bolt_far), [`TR_VENT_Z`](#tr_vent_z), [`TR_HULL_MAX`](#tr_hull_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_trench_c__tr_level(["tr_level"])
    n_progs_src_trench_c__tr_rand(["tr_rand"])
    n_progs_src_trench_c__tr_new_game(["tr_new_game"])
    n_progs_src_trench_c__tr_current_view(["tr_current_view"])
    n_progs_src_trench_c__tr_pair_index(["tr_pair_index"])
    n_progs_src_trench_c__tr_spawn_pod(["tr_spawn_pod"])
    n_progs_src_trench_c__tr_damage(["tr_damage"])
    n_progs_src_trench_c__tr_sfx(["tr_sfx"])
    n_progs_src_trench_c__tr_pod_hit_check(["tr_pod_hit_check"])
    n_progs_src_trench_c__tr_advance_phase(["tr_advance_phase"])
    n_progs_src_trench_c__tr_spawn_orb(["tr_spawn_orb"])
    n_progs_src_trench_c__tr_fire_bolt(["tr_fire_bolt"])
    n_progs_src_trench_c__tr_controls(["tr_controls"])
    n_progs_src_trench_c__tr_held_fire(["tr_held_fire"])
    n_progs_src_trench_c__tr_selftest(["tr_selftest"])
    n_progs_src_trench_c__main(["main"])
    n_progs_src_trench_c__tr_draw_bolts(["tr_draw_bolts"])
    n_progs_src_trench_c__tr_draw_orbs(["tr_draw_orbs"])
    n_progs_src_trench_c__tr_draw_pods(["tr_draw_pods"])
    n_progs_src_trench_c__tr_level --> n_progs_src_trench_c__tr_rand
    n_progs_src_trench_c__tr_new_game --> n_progs_src_trench_c__tr_level
    n_progs_src_trench_c__tr_current_view --> n_progs_src_trench_c__tr_pair_index
    n_progs_src_trench_c__tr_spawn_pod --> n_progs_src_trench_c__tr_rand
    n_progs_src_trench_c__tr_damage --> n_progs_src_trench_c__tr_sfx
    n_progs_src_trench_c__tr_pod_hit_check --> n_progs_src_trench_c__tr_sfx
    n_progs_src_trench_c__tr_advance_phase --> n_progs_src_trench_c__tr_damage
    n_progs_src_trench_c__tr_advance_phase --> n_progs_src_trench_c__tr_pod_hit_check
    n_progs_src_trench_c__tr_advance_phase --> n_progs_src_trench_c__tr_rand
    n_progs_src_trench_c__tr_advance_phase --> n_progs_src_trench_c__tr_sfx
    n_progs_src_trench_c__tr_advance_phase --> n_progs_src_trench_c__tr_spawn_orb
    n_progs_src_trench_c__tr_advance_phase --> n_progs_src_trench_c__tr_spawn_pod
    n_progs_src_trench_c__tr_fire_bolt --> n_progs_src_trench_c__tr_sfx
    n_progs_src_trench_c__tr_controls --> n_progs_src_trench_c__tr_fire_bolt
    n_progs_src_trench_c__tr_controls --> n_progs_src_trench_c__tr_held_fire
    n_progs_src_trench_c__tr_selftest --> n_progs_src_trench_c__tr_damage
    n_progs_src_trench_c__tr_selftest --> n_progs_src_trench_c__tr_new_game
    n_progs_src_trench_c__tr_selftest --> n_progs_src_trench_c__tr_pod_hit_check
    n_progs_src_trench_c__main --> n_progs_src_trench_c__tr_advance_phase
    n_progs_src_trench_c__main --> n_progs_src_trench_c__tr_controls
    n_progs_src_trench_c__main --> n_progs_src_trench_c__tr_current_view
    n_progs_src_trench_c__main --> n_progs_src_trench_c__tr_draw_bolts
    n_progs_src_trench_c__main --> n_progs_src_trench_c__tr_draw_orbs
    n_progs_src_trench_c__main --> n_progs_src_trench_c__tr_draw_pods
```

## Functions

<a id="tr_rand"></a>

### `tr_rand`

`function` | [progs/src/trench.c:87](../../progs/src/trench.c#L87)

```c
int tr_rand(void)
```

**Returns:** `int`

*Called by:* [`tr_advance_phase`](#tr_advance_phase), [`tr_level`](#tr_level), [`tr_spawn_pod`](#tr_spawn_pod)

---

<a id="tr_sfx"></a>

### `tr_sfx`

`function` | [progs/src/trench.c:92](../../progs/src/trench.c#L92)

```c
void tr_sfx(int freq, int ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `freq` | `int` |  |  |
| `ms` | `int` |  |  |

*Calls:* [`bx_now`](progs.src.bx3d.h.md#bx_now), [`bx_pcspk_tone`](progs.src.bx3d.h.md#bx_pcspk_tone)

*Called by:* [`tr_advance_phase`](#tr_advance_phase), [`tr_damage`](#tr_damage), [`tr_fire_bolt`](#tr_fire_bolt), [`tr_pod_hit_check`](#tr_pod_hit_check)

---

<a id="tr_sfx_poll"></a>

### `tr_sfx_poll`

`function` | [progs/src/trench.c:102](../../progs/src/trench.c#L102)

```c
void tr_sfx_poll(void)
```

*Calls:* [`bx_now`](progs.src.bx3d.h.md#bx_now), [`bx_pcspk_tone`](progs.src.bx3d.h.md#bx_pcspk_tone)

*Called by:* [`main`](#main)

---

<a id="tr_level"></a>

### `tr_level`

`function` | [progs/src/trench.c:109](../../progs/src/trench.c#L109)

```c
void tr_level(void)
```

*Calls:* [`tr_rand`](#tr_rand)

*Called by:* [`tr_new_game`](#tr_new_game)

---

<a id="tr_new_game"></a>

### `tr_new_game`

`function` | [progs/src/trench.c:142](../../progs/src/trench.c#L142)

```c
void tr_new_game(void)
```

*Calls:* [`bx_pcspk_tone`](progs.src.bx3d.h.md#bx_pcspk_tone), [`tr_level`](#tr_level)

*Called by:* [`main`](#main), [`tr_selftest`](#tr_selftest)

---

<a id="tr_pair_index"></a>

### `tr_pair_index`

`function` | [progs/src/trench.c:170](../../progs/src/trench.c#L170)

```c
int tr_pair_index(int cur, int nxt)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cur` | `int` |  |  |
| `nxt` | `int` |  |  |

**Returns:** `int`

*Called by:* [`tr_current_view`](#tr_current_view)

---

<a id="tr_current_view"></a>

### `tr_current_view`

`function` | [progs/src/trench.c:184](../../progs/src/trench.c#L184)

```c
int tr_current_view(void)
```

**Returns:** `int`

*Calls:* [`tr_pair_index`](#tr_pair_index)

*Called by:* [`main`](#main)

---

<a id="tr_spawn_pod"></a>

### `tr_spawn_pod`

`function` | [progs/src/trench.c:209](../../progs/src/trench.c#L209)

```c
void tr_spawn_pod(void)
```

*Calls:* [`tr_rand`](#tr_rand)

*Called by:* [`tr_advance_phase`](#tr_advance_phase)

---

<a id="tr_spawn_orb"></a>

### `tr_spawn_orb`

`function` | [progs/src/trench.c:236](../../progs/src/trench.c#L236)

```c
void tr_spawn_orb(int pod)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pod` | `int` |  |  |

*Called by:* [`tr_advance_phase`](#tr_advance_phase)

---

<a id="tr_damage"></a>

### `tr_damage`

`function` | [progs/src/trench.c:249](../../progs/src/trench.c#L249)

```c
void tr_damage(int amount)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `amount` | `int` |  |  |

*Calls:* [`tr_sfx`](#tr_sfx)

*Called by:* [`tr_advance_phase`](#tr_advance_phase), [`tr_selftest`](#tr_selftest)

---

<a id="tr_pod_hit_check"></a>

### `tr_pod_hit_check`

`function` | [progs/src/trench.c:261](../../progs/src/trench.c#L261)

```c
void tr_pod_hit_check(void)
```

*Calls:* [`tr_sfx`](#tr_sfx)

*Called by:* [`tr_advance_phase`](#tr_advance_phase), [`tr_selftest`](#tr_selftest)

---

<a id="tr_advance_phase"></a>

### `tr_advance_phase`

`function` | [progs/src/trench.c:299](../../progs/src/trench.c#L299)

```c
void tr_advance_phase(void)
```

*Calls:* [`tr_damage`](#tr_damage), [`tr_pod_hit_check`](#tr_pod_hit_check), [`tr_rand`](#tr_rand), [`tr_sfx`](#tr_sfx), [`tr_spawn_orb`](#tr_spawn_orb), [`tr_spawn_pod`](#tr_spawn_pod)

*Called by:* [`main`](#main)

---

<a id="tr_fire_bolt"></a>

### `tr_fire_bolt`

`function` | [progs/src/trench.c:391](../../progs/src/trench.c#L391)

```c
void tr_fire_bolt(void)
```

*Calls:* [`tr_sfx`](#tr_sfx)

*Called by:* [`tr_controls`](#tr_controls)

---

<a id="tr_draw_pods"></a>

### `tr_draw_pods`

`function` | [progs/src/trench.c:408](../../progs/src/trench.c#L408)

```c
void tr_draw_pods(void)
```

*Calls:* [`bx_draw_sprite`](progs.src.bx3d.h.md#bx_draw_sprite), [`bx_fill`](progs.src.bx3d.h.md#bx_fill), [`bx_sprite_pixels`](progs.src.bx3d.h.md#bx_sprite_pixels)

*Called by:* [`main`](#main)

---

<a id="tr_draw_orbs"></a>

### `tr_draw_orbs`

`function` | [progs/src/trench.c:472](../../progs/src/trench.c#L472)

```c
void tr_draw_orbs(void)
```

*Calls:* [`bx_draw_sprite`](progs.src.bx3d.h.md#bx_draw_sprite), [`bx_sprite_pixels`](progs.src.bx3d.h.md#bx_sprite_pixels)

*Called by:* [`main`](#main)

---

<a id="tr_draw_bolts"></a>

### `tr_draw_bolts`

`function` | [progs/src/trench.c:494](../../progs/src/trench.c#L494)

```c
void tr_draw_bolts(void)
```

*Calls:* [`bx_fill`](progs.src.bx3d.h.md#bx_fill)

*Called by:* [`main`](#main)

---

<a id="tr_draw_vent"></a>

### `tr_draw_vent`

`function` | [progs/src/trench.c:514](../../progs/src/trench.c#L514)

```c
void tr_draw_vent(void)
```

*Calls:* [`bx_draw_sprite`](progs.src.bx3d.h.md#bx_draw_sprite), [`bx_sprite_pixels`](progs.src.bx3d.h.md#bx_sprite_pixels)

*Called by:* [`main`](#main)

---

<a id="tr_hud"></a>

### `tr_hud`

`function` | [progs/src/trench.c:530](../../progs/src/trench.c#L530)

```c
void tr_hud(void)
```

*Calls:* [`bx_clear`](progs.src.bx3d.h.md#bx_clear), [`bx_fill`](progs.src.bx3d.h.md#bx_fill), [`bx_text`](progs.src.bx3d.h.md#bx_text), [`bx_text_centered`](progs.src.bx3d.h.md#bx_text_centered)

*Called by:* [`main`](#main)

---

<a id="tr_held_fire"></a>

### `tr_held_fire`

`function` | [progs/src/trench.c:588](../../progs/src/trench.c#L588)

```c
int tr_held_fire(void)
```

**Returns:** `int`

*Calls:* [`bx_down`](progs.src.bx3d.h.md#bx_down)

*Called by:* [`main`](#main), [`tr_controls`](#tr_controls)

---

<a id="tr_controls"></a>

### `tr_controls`

`function` | [progs/src/trench.c:596](../../progs/src/trench.c#L596)

```c
void tr_controls(void)
```

*Calls:* [`bx_down`](progs.src.bx3d.h.md#bx_down), [`tr_fire_bolt`](#tr_fire_bolt), [`tr_held_fire`](#tr_held_fire)

*Called by:* [`main`](#main)

---

<a id="tr_selftest"></a>

### `tr_selftest`

`function` | [progs/src/trench.c:627](../../progs/src/trench.c#L627)

```c
int tr_selftest(void)
```

**Returns:** `int`

*Calls:* [`tr_damage`](#tr_damage), [`tr_new_game`](#tr_new_game), [`tr_pod_hit_check`](#tr_pod_hit_check)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/trench.c:663](../../progs/src/trench.c#L663)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`bx_draw_sprite`](progs.src.bx3d.h.md#bx_draw_sprite), [`bx_fill`](progs.src.bx3d.h.md#bx_fill), [`bx_flush_hits`](progs.src.bx3d.h.md#bx_flush_hits), [`bx_hit`](progs.src.bx3d.h.md#bx_hit), [`bx_init`](progs.src.bx3d.h.md#bx_init), [`bx_now`](progs.src.bx3d.h.md#bx_now), [`bx_parse_int`](progs.src.bx3d.h.md#bx_parse_int), [`bx_poll`](progs.src.bx3d.h.md#bx_poll), [`bx_present`](progs.src.bx3d.h.md#bx_present), [`bx_quit`](progs.src.bx3d.h.md#bx_quit), [`bx_render_view`](progs.src.bx3d.h.md#bx_render_view), [`bx_sprite_pixels`](progs.src.bx3d.h.md#bx_sprite_pixels) and 16 more

---

## Macros

<a id="tr_pair_base"></a>

### `TR_PAIR_BASE`

`macro` | [progs/src/trench.c:11](../../progs/src/trench.c#L11)

```c
#define TR_PAIR_BASE
```

---

<a id="tr_barrier_base"></a>

### `TR_BARRIER_BASE`

`macro` | [progs/src/trench.c:12](../../progs/src/trench.c#L12)

```c
#define TR_BARRIER_BASE
```

---

<a id="tr_intro_base"></a>

### `TR_INTRO_BASE`

`macro` | [progs/src/trench.c:13](../../progs/src/trench.c#L13)

```c
#define TR_INTRO_BASE
```

---

<a id="tr_intro_n"></a>

### `TR_INTRO_N`

`macro` | [progs/src/trench.c:14](../../progs/src/trench.c#L14)

```c
#define TR_INTRO_N
```

---

<a id="tr_pairs"></a>

### `TR_PAIRS`

`macro` | [progs/src/trench.c:15](../../progs/src/trench.c#L15)

```c
#define TR_PAIRS
```

---

<a id="tr_phases"></a>

### `TR_PHASES`

`macro` | [progs/src/trench.c:16](../../progs/src/trench.c#L16)

```c
#define TR_PHASES
```

---

<a id="tr_barriers"></a>

### `TR_BARRIERS`

`macro` | [progs/src/trench.c:17](../../progs/src/trench.c#L17)

```c
#define TR_BARRIERS
```

---

<a id="tr_barrier_k"></a>

### `TR_BARRIER_K`

`macro` | [progs/src/trench.c:18](../../progs/src/trench.c#L18)

```c
#define TR_BARRIER_K
```

---

<a id="tr_section_len"></a>

### `TR_SECTION_LEN`

`macro` | [progs/src/trench.c:19](../../progs/src/trench.c#L19)

```c
#define TR_SECTION_LEN
```

---

<a id="tr_sectors"></a>

### `TR_SECTORS`

`macro` | [progs/src/trench.c:20](../../progs/src/trench.c#L20)

```c
#define TR_SECTORS
```

---

<a id="tr_total_sections"></a>

### `TR_TOTAL_SECTIONS`

`macro` | [progs/src/trench.c:21](../../progs/src/trench.c#L21)

```c
#define TR_TOTAL_SECTIONS
```

---

<a id="tr_sectors_end"></a>

### `TR_SECTORS_END`

`macro` | [progs/src/trench.c:22](../../progs/src/trench.c#L22)

```c
#define TR_SECTORS_END
```

---

<a id="tr_spr_ship"></a>

### `TR_SPR_SHIP`

`macro` | [progs/src/trench.c:23](../../progs/src/trench.c#L23)

```c
#define TR_SPR_SHIP
```

---

<a id="tr_spr_wall_pod"></a>

### `TR_SPR_WALL_POD`

`macro` | [progs/src/trench.c:24](../../progs/src/trench.c#L24)

```c
#define TR_SPR_WALL_POD
```

---

<a id="tr_spr_floor_pod"></a>

### `TR_SPR_FLOOR_POD`

`macro` | [progs/src/trench.c:25](../../progs/src/trench.c#L25)

```c
#define TR_SPR_FLOOR_POD
```

---

<a id="tr_spr_orb"></a>

### `TR_SPR_ORB`

`macro` | [progs/src/trench.c:26](../../progs/src/trench.c#L26)

```c
#define TR_SPR_ORB
```

---

<a id="tr_spr_vent"></a>

### `TR_SPR_VENT`

`macro` | [progs/src/trench.c:27](../../progs/src/trench.c#L27)

```c
#define TR_SPR_VENT
```

---

<a id="tr_hud_y"></a>

### `TR_HUD_Y`

`macro` | [progs/src/trench.c:29](../../progs/src/trench.c#L29)

```c
#define TR_HUD_Y
```

---

<a id="tr_safe_low_y"></a>

### `TR_SAFE_LOW_Y`

`macro` | [progs/src/trench.c:30](../../progs/src/trench.c#L30)

```c
#define TR_SAFE_LOW_Y
```

---

<a id="tr_safe_high_y"></a>

### `TR_SAFE_HIGH_Y`

`macro` | [progs/src/trench.c:31](../../progs/src/trench.c#L31)

```c
#define TR_SAFE_HIGH_Y
```

---

<a id="tr_safe_left_x"></a>

### `TR_SAFE_LEFT_X`

`macro` | [progs/src/trench.c:32](../../progs/src/trench.c#L32)

```c
#define TR_SAFE_LEFT_X
```

---

<a id="tr_safe_right_x"></a>

### `TR_SAFE_RIGHT_X`

`macro` | [progs/src/trench.c:33](../../progs/src/trench.c#L33)

```c
#define TR_SAFE_RIGHT_X
```

---

<a id="tr_max_pods"></a>

### `TR_MAX_PODS`

`macro` | [progs/src/trench.c:34](../../progs/src/trench.c#L34)

```c
#define TR_MAX_PODS
```

---

<a id="tr_max_orbs"></a>

### `TR_MAX_ORBS`

`macro` | [progs/src/trench.c:35](../../progs/src/trench.c#L35)

```c
#define TR_MAX_ORBS
```

---

<a id="tr_max_bolts"></a>

### `TR_MAX_BOLTS`

`macro` | [progs/src/trench.c:36](../../progs/src/trench.c#L36)

```c
#define TR_MAX_BOLTS
```

---

<a id="tr_fire_cool"></a>

### `TR_FIRE_COOL`

`macro` | [progs/src/trench.c:37](../../progs/src/trench.c#L37)

```c
#define TR_FIRE_COOL
```

---

<a id="tr_phase_ms"></a>

### `TR_PHASE_MS`

`macro` | [progs/src/trench.c:38](../../progs/src/trench.c#L38)

```c
#define TR_PHASE_MS
```

---

<a id="tr_frame_ms"></a>

### `TR_FRAME_MS`

`macro` | [progs/src/trench.c:39](../../progs/src/trench.c#L39)

```c
#define TR_FRAME_MS
```

---

<a id="tr_pod_z"></a>

### `TR_POD_Z`

`macro` | [progs/src/trench.c:40](../../progs/src/trench.c#L40)

```c
#define TR_POD_Z
```

---

<a id="tr_pod_step"></a>

### `TR_POD_STEP`

`macro` | [progs/src/trench.c:41](../../progs/src/trench.c#L41)

```c
#define TR_POD_STEP
```

---

<a id="tr_orb_step"></a>

### `TR_ORB_STEP`

`macro` | [progs/src/trench.c:42](../../progs/src/trench.c#L42)

```c
#define TR_ORB_STEP
```

---

<a id="tr_bolt_step"></a>

### `TR_BOLT_STEP`

`macro` | [progs/src/trench.c:43](../../progs/src/trench.c#L43)

```c
#define TR_BOLT_STEP
```

---

<a id="tr_bolt_far"></a>

### `TR_BOLT_FAR`

`macro` | [progs/src/trench.c:44](../../progs/src/trench.c#L44)

```c
#define TR_BOLT_FAR
```

---

<a id="tr_vent_z"></a>

### `TR_VENT_Z`

`macro` | [progs/src/trench.c:45](../../progs/src/trench.c#L45)

```c
#define TR_VENT_Z
```

---

<a id="tr_hull_max"></a>

### `TR_HULL_MAX`

`macro` | [progs/src/trench.c:46](../../progs/src/trench.c#L46)

```c
#define TR_HULL_MAX
```

---

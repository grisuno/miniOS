# `progs/src/ride.c`

> Source: [progs/src/ride.c:1](../../progs/src/ride.c#L1) | language `c` | coverage 9.1% | [API index](../index.md)

ride.c - Fake3D Ride port for MiniOS (CVM module, BX3D tile views).

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`RIDE_COLS`](#ride_cols), [`RIDE_CAR_W`](#ride_car_w), [`RIDE_CAR_Y`](#ride_car_y), [`RIDE_CAR_MIN`](#ride_car_min), [`RIDE_CAR_MAX`](#ride_car_max), [`RIDE_SPEED_MAX`](#ride_speed_max), [`RIDE_SPEED_ACC`](#ride_speed_acc), [`RIDE_STEP_MS`](#ride_step_ms), [`RIDE_FRAME_MS`](#ride_frame_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_ride_c__main(["main"])
    n_progs_src_bx3d_h__bx_down["bx3d.bx_down"]
    n_progs_src_bx3d_h__bx_draw_sprite["bx3d.bx_draw_sprite"]
    n_progs_src_bx3d_h__bx_fill["bx3d.bx_fill"]
    n_progs_src_bx3d_h__bx_init["bx3d.bx_init"]
    n_progs_src_bx3d_h__bx_now["bx3d.bx_now"]
    n_progs_src_bx3d_h__bx_parse_int["bx3d.bx_parse_int"]
    n_progs_src_bx3d_h__bx_poll["bx3d.bx_poll"]
    n_progs_src_bx3d_h__bx_present["bx3d.bx_present"]
    n_progs_src_bx3d_h__bx_quit["bx3d.bx_quit"]
    n_progs_src_bx3d_h__bx_render_view["bx3d.bx_render_view"]
    n_progs_src_bx3d_h__bx_start["bx3d.bx_start"]
    n_progs_src_bx3d_h__bx_stop["bx3d.bx_stop"]
    n_progs_src_bx3d_h__bx_text["bx3d.bx_text"]
    n_progs_src_bx3d_h__bx_text_centered["bx3d.bx_text_centered"]
    n_progs_src_bx3d_h__bx_views["bx3d.bx_views"]
    n_progs_src_bx3d_h__bx_wait_until["bx3d.bx_wait_until"]
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_down
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_draw_sprite
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_fill
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_init
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_now
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_parse_int
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_poll
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_present
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_quit
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_render_view
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_start
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_stop
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_text
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_text_centered
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_views
    n_progs_src_ride_c__main -.-> n_progs_src_bx3d_h__bx_wait_until
```

## Functions

<a id="main"></a>

### `main`

`function` | [progs/src/ride.c:22](../../progs/src/ride.c#L22)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`bx_down`](progs.src.bx3d.h.md#bx_down), [`bx_draw_sprite`](progs.src.bx3d.h.md#bx_draw_sprite), [`bx_fill`](progs.src.bx3d.h.md#bx_fill), [`bx_init`](progs.src.bx3d.h.md#bx_init), [`bx_now`](progs.src.bx3d.h.md#bx_now), [`bx_parse_int`](progs.src.bx3d.h.md#bx_parse_int), [`bx_poll`](progs.src.bx3d.h.md#bx_poll), [`bx_present`](progs.src.bx3d.h.md#bx_present), [`bx_quit`](progs.src.bx3d.h.md#bx_quit), [`bx_render_view`](progs.src.bx3d.h.md#bx_render_view), [`bx_start`](progs.src.bx3d.h.md#bx_start), [`bx_stop`](progs.src.bx3d.h.md#bx_stop) and 4 more

---

## Macros

<a id="ride_cols"></a>

### `RIDE_COLS`

`macro` | [progs/src/ride.c:11](../../progs/src/ride.c#L11)

```c
#define RIDE_COLS
```

---

<a id="ride_car_w"></a>

### `RIDE_CAR_W`

`macro` | [progs/src/ride.c:12](../../progs/src/ride.c#L12)

```c
#define RIDE_CAR_W
```

---

<a id="ride_car_y"></a>

### `RIDE_CAR_Y`

`macro` | [progs/src/ride.c:14](../../progs/src/ride.c#L14)

```c
#define RIDE_CAR_Y
```

---

<a id="ride_car_min"></a>

### `RIDE_CAR_MIN`

`macro` | [progs/src/ride.c:15](../../progs/src/ride.c#L15)

```c
#define RIDE_CAR_MIN
```

---

<a id="ride_car_max"></a>

### `RIDE_CAR_MAX`

`macro` | [progs/src/ride.c:16](../../progs/src/ride.c#L16)

```c
#define RIDE_CAR_MAX
```

---

<a id="ride_speed_max"></a>

### `RIDE_SPEED_MAX`

`macro` | [progs/src/ride.c:17](../../progs/src/ride.c#L17)

```c
#define RIDE_SPEED_MAX
```

---

<a id="ride_speed_acc"></a>

### `RIDE_SPEED_ACC`

`macro` | [progs/src/ride.c:18](../../progs/src/ride.c#L18)

```c
#define RIDE_SPEED_ACC
```

---

<a id="ride_step_ms"></a>

### `RIDE_STEP_MS`

`macro` | [progs/src/ride.c:19](../../progs/src/ride.c#L19)

```c
#define RIDE_STEP_MS
```

---

<a id="ride_frame_ms"></a>

### `RIDE_FRAME_MS`

`macro` | [progs/src/ride.c:20](../../progs/src/ride.c#L20)

```c
#define RIDE_FRAME_MS
```

---

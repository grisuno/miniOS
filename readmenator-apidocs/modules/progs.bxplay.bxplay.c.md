# `progs/bxplay/bxplay.c`

> Source: [progs/bxplay/bxplay.c:1](../../progs/bxplay/bxplay.c#L1) | language `c` | coverage 3.1% | [API index](../index.md)

bxplay.c - live BX3D map player for the BXM1 text grids (ring 3, ELF).

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`BP_W`](#bp_w), [`BP_MAX`](#bp_max), [`BP_FOCAL`](#bp_focal), [`BP_HORIZON`](#bp_horizon), [`BP_EYE`](#bp_eye), [`BP_FOV`](#bp_fov), [`BP_SPEED`](#bp_speed), [`BP_TURN`](#bp_turn), [`BP_RADIUS`](#bp_radius), [`BP_COIN_R`](#bp_coin_r), [`BP_FRAME_MS`](#bp_frame_ms), [`BP_PAL_BYTES`](#bp_pal_bytes), [`BACKBUF`](#backbuf), [`BACKBUF`](#backbuf), [`C_BLACK`](#c_black), [`C_DARK`](#c_dark), [`C_STONE`](#c_stone), [`C_LIGHT`](#c_light), [`C_WHITE`](#c_white), [`C_DBROWN`](#c_dbrown), [`C_BROWN`](#c_brown), [`C_YELLOW`](#c_yellow), [`C_ORANGE`](#c_orange), [`C_RED`](#c_red), [`C_CYAN`](#c_cyan), [`C_BLUE`](#c_blue), [`C_SKY`](#c_sky), [`C_TEAL`](#c_teal), [`C_GREEN`](#c_green), [`C_DGREEN`](#c_dgreen)

## Functions

<a id="main"></a>

### `main`

`function` | [progs/bxplay/bxplay.c:577](../../progs/bxplay/bxplay.c#L577)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

---

## Macros

<a id="bp_w"></a>

### `BP_W`

`macro` | [progs/bxplay/bxplay.c:23](../../progs/bxplay/bxplay.c#L23)

```c
#define BP_W
```

---

<a id="bp_max"></a>

### `BP_MAX`

`macro` | [progs/bxplay/bxplay.c:25](../../progs/bxplay/bxplay.c#L25)

```c
#define BP_MAX
```

---

<a id="bp_focal"></a>

### `BP_FOCAL`

`macro` | [progs/bxplay/bxplay.c:26](../../progs/bxplay/bxplay.c#L26)

```c
#define BP_FOCAL
```

---

<a id="bp_horizon"></a>

### `BP_HORIZON`

`macro` | [progs/bxplay/bxplay.c:27](../../progs/bxplay/bxplay.c#L27)

```c
#define BP_HORIZON
```

---

<a id="bp_eye"></a>

### `BP_EYE`

`macro` | [progs/bxplay/bxplay.c:28](../../progs/bxplay/bxplay.c#L28)

```c
#define BP_EYE
```

---

<a id="bp_fov"></a>

### `BP_FOV`

`macro` | [progs/bxplay/bxplay.c:29](../../progs/bxplay/bxplay.c#L29)

```c
#define BP_FOV
```

---

<a id="bp_speed"></a>

### `BP_SPEED`

`macro` | [progs/bxplay/bxplay.c:30](../../progs/bxplay/bxplay.c#L30)

```c
#define BP_SPEED
```

---

<a id="bp_turn"></a>

### `BP_TURN`

`macro` | [progs/bxplay/bxplay.c:31](../../progs/bxplay/bxplay.c#L31)

```c
#define BP_TURN
```

---

<a id="bp_radius"></a>

### `BP_RADIUS`

`macro` | [progs/bxplay/bxplay.c:32](../../progs/bxplay/bxplay.c#L32)

```c
#define BP_RADIUS
```

---

<a id="bp_coin_r"></a>

### `BP_COIN_R`

`macro` | [progs/bxplay/bxplay.c:33](../../progs/bxplay/bxplay.c#L33)

```c
#define BP_COIN_R
```

---

<a id="bp_frame_ms"></a>

### `BP_FRAME_MS`

`macro` | [progs/bxplay/bxplay.c:34](../../progs/bxplay/bxplay.c#L34)

```c
#define BP_FRAME_MS
```

---

<a id="bp_pal_bytes"></a>

### `BP_PAL_BYTES`

`macro` | [progs/bxplay/bxplay.c:35](../../progs/bxplay/bxplay.c#L35)

```c
#define BP_PAL_BYTES
```

---

<a id="backbuf"></a>

### `BACKBUF`

`macro` | [progs/bxplay/bxplay.c:39](../../progs/bxplay/bxplay.c#L39)

```c
#define BACKBUF
```

---

<a id="backbuf"></a>

### `BACKBUF`

`macro` | [progs/bxplay/bxplay.c:41](../../progs/bxplay/bxplay.c#L41)

```c
#define BACKBUF
```

---

<a id="c_black"></a>

### `C_BLACK`

`macro` | [progs/bxplay/bxplay.c:51](../../progs/bxplay/bxplay.c#L51)

```c
#define C_BLACK
```

---

<a id="c_dark"></a>

### `C_DARK`

`macro` | [progs/bxplay/bxplay.c:52](../../progs/bxplay/bxplay.c#L52)

```c
#define C_DARK
```

---

<a id="c_stone"></a>

### `C_STONE`

`macro` | [progs/bxplay/bxplay.c:53](../../progs/bxplay/bxplay.c#L53)

```c
#define C_STONE
```

---

<a id="c_light"></a>

### `C_LIGHT`

`macro` | [progs/bxplay/bxplay.c:54](../../progs/bxplay/bxplay.c#L54)

```c
#define C_LIGHT
```

---

<a id="c_white"></a>

### `C_WHITE`

`macro` | [progs/bxplay/bxplay.c:55](../../progs/bxplay/bxplay.c#L55)

```c
#define C_WHITE
```

---

<a id="c_dbrown"></a>

### `C_DBROWN`

`macro` | [progs/bxplay/bxplay.c:56](../../progs/bxplay/bxplay.c#L56)

```c
#define C_DBROWN
```

---

<a id="c_brown"></a>

### `C_BROWN`

`macro` | [progs/bxplay/bxplay.c:57](../../progs/bxplay/bxplay.c#L57)

```c
#define C_BROWN
```

---

<a id="c_yellow"></a>

### `C_YELLOW`

`macro` | [progs/bxplay/bxplay.c:58](../../progs/bxplay/bxplay.c#L58)

```c
#define C_YELLOW
```

---

<a id="c_orange"></a>

### `C_ORANGE`

`macro` | [progs/bxplay/bxplay.c:59](../../progs/bxplay/bxplay.c#L59)

```c
#define C_ORANGE
```

---

<a id="c_red"></a>

### `C_RED`

`macro` | [progs/bxplay/bxplay.c:60](../../progs/bxplay/bxplay.c#L60)

```c
#define C_RED
```

---

<a id="c_cyan"></a>

### `C_CYAN`

`macro` | [progs/bxplay/bxplay.c:61](../../progs/bxplay/bxplay.c#L61)

```c
#define C_CYAN
```

---

<a id="c_blue"></a>

### `C_BLUE`

`macro` | [progs/bxplay/bxplay.c:62](../../progs/bxplay/bxplay.c#L62)

```c
#define C_BLUE
```

---

<a id="c_sky"></a>

### `C_SKY`

`macro` | [progs/bxplay/bxplay.c:63](../../progs/bxplay/bxplay.c#L63)

```c
#define C_SKY
```

---

<a id="c_teal"></a>

### `C_TEAL`

`macro` | [progs/bxplay/bxplay.c:64](../../progs/bxplay/bxplay.c#L64)

```c
#define C_TEAL
```

---

<a id="c_green"></a>

### `C_GREEN`

`macro` | [progs/bxplay/bxplay.c:65](../../progs/bxplay/bxplay.c#L65)

```c
#define C_GREEN
```

---

<a id="c_dgreen"></a>

### `C_DGREEN`

`macro` | [progs/bxplay/bxplay.c:66](../../progs/bxplay/bxplay.c#L66)

```c
#define C_DGREEN
```

---

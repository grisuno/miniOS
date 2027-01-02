# `progs/bx3dedit/bx3dedit.c`

> Source: [progs/bx3dedit/bx3dedit.c:1](../../progs/bx3dedit/bx3dedit.c#L1) | language `c` | coverage 4.0% | [API index](../index.md)

bx3dedit.c - BX3D tile-map editor for MiniOS.

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`BMAP_MAX`](#bmap_max), [`BMAP_DEF_W`](#bmap_def_w), [`BMAP_CELL_PX`](#bmap_cell_px), [`BMAP_CANVAS_W`](#bmap_canvas_w), [`BMAP_PREV_W`](#bmap_prev_w), [`BMAP_UI_MEMORY`](#bmap_ui_memory), [`BMAP_FNAME_MAX`](#bmap_fname_max), [`BMAP_STATUS_MAX`](#bmap_status_max), [`BMAP_SLOTS`](#bmap_slots), [`BMAP_PRESET_COUNT`](#bmap_preset_count), [`BMAP_HISTORY`](#bmap_history), [`BMAP_FRAME_MS`](#bmap_frame_ms), [`BMAP_TURN_STEP`](#bmap_turn_step), [`BMAP_MOVE_STEP`](#bmap_move_step), [`BMAP_FOV_PLANE`](#bmap_fov_plane), [`BMAP_SAVE_TXT`](#bmap_save_txt), [`BMAP_TOOL_PLAY`](#bmap_tool_play), [`BMAP_TITLE`](#bmap_title), [`BMAP_TOOL_PAINT`](#bmap_tool_paint), [`BMAP_TOOL_LINE`](#bmap_tool_line), [`BMAP_TOOL_RECT`](#bmap_tool_rect), [`BMAP_TOOL_FILL`](#bmap_tool_fill), [`BMAP_BRUSH_COUNT`](#bmap_brush_count)

## Functions

<a id="main"></a>

### `main`

`function` | [progs/bx3dedit/bx3dedit.c:1087](../../progs/bx3dedit/bx3dedit.c#L1087)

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

<a id="bmap_max"></a>

### `BMAP_MAX`

`macro` | [progs/bx3dedit/bx3dedit.c:30](../../progs/bx3dedit/bx3dedit.c#L30)

```c
#define BMAP_MAX
```

---

<a id="bmap_def_w"></a>

### `BMAP_DEF_W`

`macro` | [progs/bx3dedit/bx3dedit.c:31](../../progs/bx3dedit/bx3dedit.c#L31)

```c
#define BMAP_DEF_W
```

---

<a id="bmap_cell_px"></a>

### `BMAP_CELL_PX`

`macro` | [progs/bx3dedit/bx3dedit.c:33](../../progs/bx3dedit/bx3dedit.c#L33)

```c
#define BMAP_CELL_PX
```

---

<a id="bmap_canvas_w"></a>

### `BMAP_CANVAS_W`

`macro` | [progs/bx3dedit/bx3dedit.c:34](../../progs/bx3dedit/bx3dedit.c#L34)

```c
#define BMAP_CANVAS_W
```

---

<a id="bmap_prev_w"></a>

### `BMAP_PREV_W`

`macro` | [progs/bx3dedit/bx3dedit.c:36](../../progs/bx3dedit/bx3dedit.c#L36)

```c
#define BMAP_PREV_W
```

---

<a id="bmap_ui_memory"></a>

### `BMAP_UI_MEMORY`

`macro` | [progs/bx3dedit/bx3dedit.c:38](../../progs/bx3dedit/bx3dedit.c#L38)

```c
#define BMAP_UI_MEMORY
```

---

<a id="bmap_fname_max"></a>

### `BMAP_FNAME_MAX`

`macro` | [progs/bx3dedit/bx3dedit.c:39](../../progs/bx3dedit/bx3dedit.c#L39)

```c
#define BMAP_FNAME_MAX
```

---

<a id="bmap_status_max"></a>

### `BMAP_STATUS_MAX`

`macro` | [progs/bx3dedit/bx3dedit.c:40](../../progs/bx3dedit/bx3dedit.c#L40)

```c
#define BMAP_STATUS_MAX
```

---

<a id="bmap_slots"></a>

### `BMAP_SLOTS`

`macro` | [progs/bx3dedit/bx3dedit.c:41](../../progs/bx3dedit/bx3dedit.c#L41)

```c
#define BMAP_SLOTS
```

---

<a id="bmap_preset_count"></a>

### `BMAP_PRESET_COUNT`

`macro` | [progs/bx3dedit/bx3dedit.c:42](../../progs/bx3dedit/bx3dedit.c#L42)

```c
#define BMAP_PRESET_COUNT
```

---

<a id="bmap_history"></a>

### `BMAP_HISTORY`

`macro` | [progs/bx3dedit/bx3dedit.c:43](../../progs/bx3dedit/bx3dedit.c#L43)

```c
#define BMAP_HISTORY
```

---

<a id="bmap_frame_ms"></a>

### `BMAP_FRAME_MS`

`macro` | [progs/bx3dedit/bx3dedit.c:44](../../progs/bx3dedit/bx3dedit.c#L44)

```c
#define BMAP_FRAME_MS
```

---

<a id="bmap_turn_step"></a>

### `BMAP_TURN_STEP`

`macro` | [progs/bx3dedit/bx3dedit.c:45](../../progs/bx3dedit/bx3dedit.c#L45)

```c
#define BMAP_TURN_STEP
```

---

<a id="bmap_move_step"></a>

### `BMAP_MOVE_STEP`

`macro` | [progs/bx3dedit/bx3dedit.c:46](../../progs/bx3dedit/bx3dedit.c#L46)

```c
#define BMAP_MOVE_STEP
```

---

<a id="bmap_fov_plane"></a>

### `BMAP_FOV_PLANE`

`macro` | [progs/bx3dedit/bx3dedit.c:47](../../progs/bx3dedit/bx3dedit.c#L47)

```c
#define BMAP_FOV_PLANE
```

---

<a id="bmap_save_txt"></a>

### `BMAP_SAVE_TXT`

`macro` | [progs/bx3dedit/bx3dedit.c:48](../../progs/bx3dedit/bx3dedit.c#L48)

```c
#define BMAP_SAVE_TXT
```

---

<a id="bmap_tool_play"></a>

### `BMAP_TOOL_PLAY`

`macro` | [progs/bx3dedit/bx3dedit.c:49](../../progs/bx3dedit/bx3dedit.c#L49)

```c
#define BMAP_TOOL_PLAY
```

---

<a id="bmap_title"></a>

### `BMAP_TITLE`

`macro` | [progs/bx3dedit/bx3dedit.c:50](../../progs/bx3dedit/bx3dedit.c#L50)

```c
#define BMAP_TITLE
```

---

<a id="bmap_tool_paint"></a>

### `BMAP_TOOL_PAINT`

`macro` | [progs/bx3dedit/bx3dedit.c:51](../../progs/bx3dedit/bx3dedit.c#L51)

```c
#define BMAP_TOOL_PAINT
```

---

<a id="bmap_tool_line"></a>

### `BMAP_TOOL_LINE`

`macro` | [progs/bx3dedit/bx3dedit.c:52](../../progs/bx3dedit/bx3dedit.c#L52)

```c
#define BMAP_TOOL_LINE
```

---

<a id="bmap_tool_rect"></a>

### `BMAP_TOOL_RECT`

`macro` | [progs/bx3dedit/bx3dedit.c:53](../../progs/bx3dedit/bx3dedit.c#L53)

```c
#define BMAP_TOOL_RECT
```

---

<a id="bmap_tool_fill"></a>

### `BMAP_TOOL_FILL`

`macro` | [progs/bx3dedit/bx3dedit.c:54](../../progs/bx3dedit/bx3dedit.c#L54)

```c
#define BMAP_TOOL_FILL
```

---

<a id="bmap_brush_count"></a>

### `BMAP_BRUSH_COUNT`

`macro` | [progs/bx3dedit/bx3dedit.c:74](../../progs/bx3dedit/bx3dedit.c#L74)

```c
#define BMAP_BRUSH_COUNT
```

---

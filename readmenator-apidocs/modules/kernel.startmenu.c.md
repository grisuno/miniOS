# `kernel/startmenu.c`

> Source: [kernel/startmenu.c:1](../../kernel/startmenu.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

Docstring: startmenu.c -- draws and drives the start menu

## Contents

- **Functions:** [`startmenu_is_open`](#startmenu_is_open), [`startmenu_init`](#startmenu_init), [`startmenu_icon`](#startmenu_icon), [`startmenu_draw`](#startmenu_draw), [`startmenu_close`](#startmenu_close), [`startmenu_toggle`](#startmenu_toggle), [`startmenu_take`](#startmenu_take), [`startmenu_key`](#startmenu_key), [`startmenu_pointer`](#startmenu_pointer), [`startmenu_report`](#startmenu_report)
- **Macros:** [`SM_CATALOGUE`](#sm_catalogue), [`SM_LINE_LEN`](#sm_line_len), [`SM_ICON_PX`](#sm_icon_px), [`SM_ICON_SRC`](#sm_icon_src), [`SM_RGB_PANEL`](#sm_rgb_panel), [`SM_RGB_FIELD`](#sm_rgb_field), [`SM_RGB_EDGE`](#sm_rgb_edge), [`SM_RGB_SELECT`](#sm_rgb_select), [`SM_RGB_TEXT`](#sm_rgb_text), [`SM_RGB_DIM`](#sm_rgb_dim), [`SM_WHEEL_ROWS`](#sm_wheel_rows)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_startmenu_c__startmenu_toggle(["startmenu_toggle"])
    n_kernel_startmenu_c__startmenu_close(["startmenu_close"])
    n_kernel_startmenu_c__startmenu_key(["startmenu_key"])
    n_kernel_startmenu_c__startmenu_pointer(["startmenu_pointer"])
    n_kernel_startmenu_c__startmenu_init(["startmenu_init"])
    n_headers_startmenu_model_h__sm_parse["startmenu_model.sm_parse"]
    n_headers_vga_fb_h__vga_fb_icon["vga_fb.vga_fb_icon"]
    n_kernel_startmenu_c__startmenu_draw(["startmenu_draw"])
    n_headers_ui_font_h__ui_text_height["ui_font.ui_text_height"]
    n_headers_vga_fb_h__vga_fb_draw_desktop["vga_fb.vga_fb_draw_desktop"]
    n_headers_startmenu_model_h__sm_hit["startmenu_model.sm_hit"]
    n_kernel_startmenu_c__startmenu_toggle --> n_kernel_startmenu_c__startmenu_close
    n_kernel_startmenu_c__startmenu_key --> n_kernel_startmenu_c__startmenu_close
    n_kernel_startmenu_c__startmenu_pointer --> n_kernel_startmenu_c__startmenu_close
    n_kernel_startmenu_c__startmenu_init -.-> n_headers_startmenu_model_h__sm_parse
    n_kernel_startmenu_c__startmenu_init -.-> n_headers_vga_fb_h__vga_fb_icon
    n_kernel_startmenu_c__startmenu_draw -.-> n_headers_ui_font_h__ui_text_height
    n_kernel_startmenu_c__startmenu_close -.-> n_headers_vga_fb_h__vga_fb_draw_desktop
    n_kernel_startmenu_c__startmenu_toggle -.-> n_headers_vga_fb_h__vga_fb_draw_desktop
    n_kernel_startmenu_c__startmenu_pointer -.-> n_headers_startmenu_model_h__sm_hit
```

## Functions

<a id="startmenu_is_open"></a>

### `startmenu_is_open`

`function` | [kernel/startmenu.c:47](../../kernel/startmenu.c#L47)

```c
int startmenu_is_open(void)
```

Docstring: 1 while the menu is on screen; it then owns the keyboard.

**Returns:** `int`

> **Inherited:** Documentation from [`startmenu_is_open`](#startmenu_is_open) (headers/startmenu.h:25).

---

<a id="startmenu_init"></a>

### `startmenu_init`

`function` | [kernel/startmenu.c:51](../../kernel/startmenu.c#L51)

```c
void startmenu_init(void)
```

Docstring: Read the catalogue once.

A missing file or no memory leaves an empty list; the footer still works.

*Calls:* [`sm_parse`](headers.startmenu_model.h.md#sm_parse), [`vga_fb_icon`](headers.vga_fb.h.md#vga_fb_icon)

---

<a id="startmenu_icon"></a>

### `startmenu_icon`

`function` `const` | [kernel/startmenu.c:74](../../kernel/startmenu.c#L74)

```c
const unsigned char *startmenu_icon(const char *name)
```

Docstring: 32x32 RGBA icon of the entry called name, null when absent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `unsigned char *`

> **Inherited:** Documentation from [`startmenu_icon`](#startmenu_icon) (headers/startmenu.h:23).

---

<a id="startmenu_draw"></a>

### `startmenu_draw`

`function` | [kernel/startmenu.c:162](../../kernel/startmenu.c#L162)

```c
void startmenu_draw(void)
```

Docstring: Paint the menu into the current render target.

> **Inherited:** Documentation from [`startmenu_draw`](#startmenu_draw) (headers/startmenu.h:35).

*Calls:* [`ui_text_height`](headers.ui_font.h.md#ui_text_height)

---

<a id="startmenu_close"></a>

### `startmenu_close`

`function` | [kernel/startmenu.c:180](../../kernel/startmenu.c#L180)

```c
void startmenu_close(void)
```

Docstring: Close without launching.

> **Inherited:** Documentation from [`startmenu_close`](#startmenu_close) (headers/startmenu.h:29).

*Calls:* [`vga_fb_draw_desktop`](headers.vga_fb.h.md#vga_fb_draw_desktop)

*Called by:* [`startmenu_key`](#startmenu_key), [`startmenu_pointer`](#startmenu_pointer), [`startmenu_toggle`](#startmenu_toggle)

---

<a id="startmenu_toggle"></a>

### `startmenu_toggle`

`function` | [kernel/startmenu.c:186](../../kernel/startmenu.c#L186)

```c
void startmenu_toggle(void)
```

Docstring: Open a closed menu, close an open one.

> **Inherited:** Documentation from [`startmenu_toggle`](#startmenu_toggle) (headers/startmenu.h:27).

*Calls:* [`vga_fb_draw_desktop`](headers.vga_fb.h.md#vga_fb_draw_desktop), [`startmenu_close`](#startmenu_close)

---

<a id="startmenu_take"></a>

### `startmenu_take`

`function` | [kernel/startmenu.c:215](../../kernel/startmenu.c#L215)

```c
int startmenu_take(char *out, int cap)
```

Docstring: Hand over the chosen command once, for the launch that must run in the tick's context.

Returns 1 when out was filled.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`startmenu_take`](#startmenu_take) (headers/startmenu.h:38).

---

<a id="startmenu_key"></a>

### `startmenu_key`

`function` | [kernel/startmenu.c:228](../../kernel/startmenu.c#L228)

```c
void startmenu_key(int key)
```

Docstring: Feed one key (printable ASCII or SM_KEY_*).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` | `int` |  |  |

> **Inherited:** Documentation from [`startmenu_key`](#startmenu_key) (headers/startmenu.h:31).

*Calls:* [`startmenu_close`](#startmenu_close)

---

<a id="startmenu_pointer"></a>

### `startmenu_pointer`

`function` | [kernel/startmenu.c:256](../../kernel/startmenu.c#L256)

```c
void startmenu_pointer(int x, int y, int wheel, int click)
```

Docstring: Pointer and wheel step from the desktop tick.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `wheel` | `int` |  |  |
| `click` | `int` |  |  |

> **Inherited:** Documentation from [`startmenu_pointer`](#startmenu_pointer) (headers/startmenu.h:33).

*Calls:* [`sm_hit`](headers.startmenu_model.h.md#sm_hit), [`startmenu_close`](#startmenu_close)

---

<a id="startmenu_report"></a>

### `startmenu_report`

`function` | [kernel/startmenu.c:290](../../kernel/startmenu.c#L290)

```c
void startmenu_report(void)
```

Docstring: One console line with the menu's state (`wm menu`).

> **Inherited:** Documentation from [`startmenu_report`](#startmenu_report) (headers/startmenu.h:40).

---

## Macros

<a id="sm_catalogue"></a>

### `SM_CATALOGUE`

`macro` | [kernel/startmenu.c:16](../../kernel/startmenu.c#L16)

```c
#define SM_CATALOGUE
```

---

<a id="sm_line_len"></a>

### `SM_LINE_LEN`

`macro` | [kernel/startmenu.c:17](../../kernel/startmenu.c#L17)

```c
#define SM_LINE_LEN
```

---

<a id="sm_icon_px"></a>

### `SM_ICON_PX`

`macro` | [kernel/startmenu.c:18](../../kernel/startmenu.c#L18)

```c
#define SM_ICON_PX
```

---

<a id="sm_icon_src"></a>

### `SM_ICON_SRC`

`macro` | [kernel/startmenu.c:19](../../kernel/startmenu.c#L19)

```c
#define SM_ICON_SRC
```

---

<a id="sm_rgb_panel"></a>

### `SM_RGB_PANEL`

`macro` | [kernel/startmenu.c:20](../../kernel/startmenu.c#L20)

```c
#define SM_RGB_PANEL
```

---

<a id="sm_rgb_field"></a>

### `SM_RGB_FIELD`

`macro` | [kernel/startmenu.c:21](../../kernel/startmenu.c#L21)

```c
#define SM_RGB_FIELD
```

---

<a id="sm_rgb_edge"></a>

### `SM_RGB_EDGE`

`macro` | [kernel/startmenu.c:22](../../kernel/startmenu.c#L22)

```c
#define SM_RGB_EDGE
```

---

<a id="sm_rgb_select"></a>

### `SM_RGB_SELECT`

`macro` | [kernel/startmenu.c:23](../../kernel/startmenu.c#L23)

```c
#define SM_RGB_SELECT
```

---

<a id="sm_rgb_text"></a>

### `SM_RGB_TEXT`

`macro` | [kernel/startmenu.c:24](../../kernel/startmenu.c#L24)

```c
#define SM_RGB_TEXT
```

---

<a id="sm_rgb_dim"></a>

### `SM_RGB_DIM`

`macro` | [kernel/startmenu.c:25](../../kernel/startmenu.c#L25)

```c
#define SM_RGB_DIM
```

---

<a id="sm_wheel_rows"></a>

### `SM_WHEEL_ROWS`

`macro` | [kernel/startmenu.c:26](../../kernel/startmenu.c#L26)

```c
#define SM_WHEEL_ROWS
```

---

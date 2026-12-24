# `headers/startmenu.h`

> Source: [headers/startmenu.h:1](../../headers/startmenu.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: startmenu.h -- the desktop's start menu (docs/spec/desktop.md, "Start menu").

## Contents

- **Functions:** [`startmenu_init`](#startmenu_init), [`startmenu_icon`](#startmenu_icon), [`startmenu_is_open`](#startmenu_is_open), [`startmenu_toggle`](#startmenu_toggle), [`startmenu_close`](#startmenu_close), [`startmenu_key`](#startmenu_key), [`startmenu_pointer`](#startmenu_pointer), [`startmenu_draw`](#startmenu_draw), [`startmenu_take`](#startmenu_take), [`startmenu_report`](#startmenu_report)
- **Macros:** [`STARTMENU_CMD_MAX`](#startmenu_cmd_max)

## Functions

<a id="startmenu_init"></a>

### `startmenu_init`

`function` | [headers/startmenu.h:21](../../headers/startmenu.h#L21)

```c
void startmenu_init(void);
```

Docstring: Read the catalogue; once, outside interrupt context.

---

<a id="startmenu_icon"></a>

### `startmenu_icon`

`function` `const` | [headers/startmenu.h:23](../../headers/startmenu.h#L23)

```c
const unsigned char *startmenu_icon(const char *name);
```

Docstring: 32x32 RGBA icon of the entry called name, null when absent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `unsigned char *`

---

<a id="startmenu_is_open"></a>

### `startmenu_is_open`

`function` | [headers/startmenu.h:25](../../headers/startmenu.h#L25)

```c
int startmenu_is_open(void);
```

Docstring: 1 while the menu is on screen; it then owns the keyboard.

**Returns:** `int`

*Called by:* [`bare`](drivers.kbd.c.md#bare)

---

<a id="startmenu_toggle"></a>

### `startmenu_toggle`

`function` | [headers/startmenu.h:27](../../headers/startmenu.h#L27)

```c
void startmenu_toggle(void);
```

Docstring: Open a closed menu, close an open one.

---

<a id="startmenu_close"></a>

### `startmenu_close`

`function` | [headers/startmenu.h:29](../../headers/startmenu.h#L29)

```c
void startmenu_close(void);
```

Docstring: Close without launching.

---

<a id="startmenu_key"></a>

### `startmenu_key`

`function` | [headers/startmenu.h:31](../../headers/startmenu.h#L31)

```c
void startmenu_key(int key);
```

Docstring: Feed one key (printable ASCII or SM_KEY_*).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` | `int` |  |  |

---

<a id="startmenu_pointer"></a>

### `startmenu_pointer`

`function` | [headers/startmenu.h:33](../../headers/startmenu.h#L33)

```c
void startmenu_pointer(int x, int y, int wheel, int click);
```

Docstring: Pointer and wheel step from the desktop tick.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `wheel` | `int` |  |  |
| `click` | `int` |  |  |

---

<a id="startmenu_draw"></a>

### `startmenu_draw`

`function` | [headers/startmenu.h:35](../../headers/startmenu.h#L35)

```c
void startmenu_draw(void);
```

Docstring: Paint the menu into the current render target.

*Called by:* [`vga_fb_draw_desktop`](kernel.vga_fb.c.md#vga_fb_draw_desktop)

---

<a id="startmenu_take"></a>

### `startmenu_take`

`function` | [headers/startmenu.h:38](../../headers/startmenu.h#L38)

```c
int startmenu_take(char *out, int cap);
```

Docstring: Hand over the chosen command once, for the launch that must run in the tick's context.

Returns 1 when out was filled.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="startmenu_report"></a>

### `startmenu_report`

`function` | [headers/startmenu.h:40](../../headers/startmenu.h#L40)

```c
void startmenu_report(void);
```

Docstring: One console line with the menu's state (`wm menu`).

---

## Macros

<a id="startmenu_cmd_max"></a>

### `STARTMENU_CMD_MAX`

`macro` | [headers/startmenu.h:7](../../headers/startmenu.h#L7)

```c
#define STARTMENU_CMD_MAX
```

Docstring: Bytes startmenu_take needs, the longest command included.

---

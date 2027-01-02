# `progs/freedomui/platform_minios.c`

> Source: [progs/freedomui/platform_minios.c:1](../../progs/freedomui/platform_minios.c#L1) | language `c` | coverage 32.6% | [API index](../index.md)

## Contents

- **Structs:** [`pf_window`](#pf_window), [`pf_display`](#pf_display), [`minios_process_note`](#minios_process_note)
- **Functions:** [`pf_display_open`](#pf_display_open), [`pf_display_close`](#pf_display_close), [`pf_display_mods`](#pf_display_mods), [`pf_display_flush`](#pf_display_flush), [`pf_display_set_cursor`](#pf_display_set_cursor), [`pf_display_wait`](#pf_display_wait), [`pf_clipboard_available`](#pf_clipboard_available), [`pf_clipboard_set_text`](#pf_clipboard_set_text), [`pf_clipboard_set_png`](#pf_clipboard_set_png), [`pf_clipboard_get_text`](#pf_clipboard_get_text), [`pf_window_open`](#pf_window_open), [`pf_window_close`](#pf_window_close), [`pf_window_surface`](#pf_window_surface), [`pf_window_busy`](#pf_window_busy), [`pf_window_present`](#pf_window_present), [`pf_window_set_title`](#pf_window_set_title), [`pf_window_set_maximized`](#pf_window_set_maximized), [`pf_window_set_fullscreen`](#pf_window_set_fullscreen), [`pf_window_minimize`](#pf_window_minimize), [`pf_window_begin_move`](#pf_window_begin_move), [`pf_window_begin_resize`](#pf_window_begin_resize)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`FREEDOM_GUI_TICK_MS`](#freedom_gui_tick_ms), [`FREEDOM_GUI_KBD_DRAIN_MAX`](#freedom_gui_kbd_drain_max), [`FREEDOM_GUI_TITLE_MAX`](#freedom_gui_title_max), [`FREEDOM_GUI_CLIP_MAX`](#freedom_gui_clip_max), [`FREEDOM_GUI_MALLOC_ARENAS`](#freedom_gui_malloc_arenas), [`FREEDOM_GUI_MOUSE_WORDS`](#freedom_gui_mouse_words), [`FREEDOM_GUI_MOUSE_X`](#freedom_gui_mouse_x), [`FREEDOM_GUI_MOUSE_Y`](#freedom_gui_mouse_y), [`FREEDOM_GUI_MOUSE_BUTTONS`](#freedom_gui_mouse_buttons), [`FREEDOM_GUI_MOUSE_WHEEL`](#freedom_gui_mouse_wheel), [`FREEDOM_GUI_BUTTONS`](#freedom_gui_buttons), [`FREEDOM_GUI_KEY_F4`](#freedom_gui_key_f4), [`FREEDOM_GUI_FLOAT_MARGIN_X`](#freedom_gui_float_margin_x), [`FREEDOM_GUI_FLOAT_MARGIN_Y`](#freedom_gui_float_margin_y), [`FREEDOM_GUI_MIN_W`](#freedom_gui_min_w), [`FREEDOM_GUI_FIT_NUM`](#freedom_gui_fit_num), [`FREEDOM_GUI_FIT_DEN`](#freedom_gui_fit_den)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class pf_window
    <<struct>> pf_window
    class pf_display
    <<struct>> pf_display
    class minios_process_note
    <<struct>> minios_process_note
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_freedomui_platform_minios_c__pf_display_close(["pf_display_close"])
    n_progs_freedomui_platform_minios_c__pf_window_close(["pf_window_close"])
    n_progs_freedomui_platform_minios_c__pf_display_open(["pf_display_open"])
    n_arch_common_libc_stdlib_h__calloc["stdlib.calloc"]
    n_progs_freedomui_ps2_keymap_h__ps2_init["ps2_keymap.ps2_init"]
    n_progs_minios_call_h__minios_call1["minios_call.minios_call1"]
    n_progs_minios_call_h__minios_call4["minios_call.minios_call4"]
    n_arch_common_libc_stdlib_h__free["stdlib.free"]
    n_progs_freedomui_platform_minios_c__pf_clipboard_set_text(["pf_clipboard_set_text"])
    n_arch_common_libc_string_h__strlen["string.strlen"]
    n_progs_minios_call_h__minios_call2["minios_call.minios_call2"]
    n_progs_freedomui_platform_minios_c__pf_clipboard_get_text(["pf_clipboard_get_text"])
    n_arch_common_libc_stdlib_h__malloc["stdlib.malloc"]
    n_progs_freedomui_platform_minios_c__pf_window_open(["pf_window_open"])
    n_arch_common_libc_string_h__memset["string.memset"]
    n_progs_freedomui_platform_minios_c__pf_window_present(["pf_window_present"])
    n_arch_common_libc_string_h__memcpy["string.memcpy"]
    n_progs_topogpt3_topogpt3_c__fflush["topogpt3.fflush"]
    n_tools_update_sources_py__GitResult_ok["update_sources.GitResult.ok"]
    n_progs_freedomui_platform_minios_c__pf_display_close --> n_progs_freedomui_platform_minios_c__pf_window_close
    n_progs_freedomui_platform_minios_c__pf_display_open -.-> n_arch_common_libc_stdlib_h__calloc
    n_progs_freedomui_platform_minios_c__pf_display_open -.-> n_progs_freedomui_ps2_keymap_h__ps2_init
    n_progs_freedomui_platform_minios_c__pf_display_open -.-> n_progs_minios_call_h__minios_call1
    n_progs_freedomui_platform_minios_c__pf_display_open -.-> n_progs_minios_call_h__minios_call4
    n_progs_freedomui_platform_minios_c__pf_display_close -.-> n_arch_common_libc_stdlib_h__free
    n_progs_freedomui_platform_minios_c__pf_display_close -.-> n_progs_minios_call_h__minios_call1
    n_progs_freedomui_platform_minios_c__pf_clipboard_set_text -.-> n_arch_common_libc_string_h__strlen
    n_progs_freedomui_platform_minios_c__pf_clipboard_set_text -.-> n_progs_minios_call_h__minios_call2
    n_progs_freedomui_platform_minios_c__pf_clipboard_get_text -.-> n_arch_common_libc_stdlib_h__free
    n_progs_freedomui_platform_minios_c__pf_clipboard_get_text -.-> n_arch_common_libc_stdlib_h__malloc
    n_progs_freedomui_platform_minios_c__pf_clipboard_get_text -.-> n_progs_minios_call_h__minios_call2
    n_progs_freedomui_platform_minios_c__pf_window_open -.-> n_arch_common_libc_stdlib_h__calloc
    n_progs_freedomui_platform_minios_c__pf_window_close -.-> n_arch_common_libc_stdlib_h__free
    n_progs_freedomui_platform_minios_c__pf_window_close -.-> n_arch_common_libc_string_h__memset
    n_progs_freedomui_platform_minios_c__pf_window_present -.-> n_arch_common_libc_string_h__memcpy
    n_progs_freedomui_platform_minios_c__pf_window_present -.-> n_progs_topogpt3_topogpt3_c__fflush
    n_progs_freedomui_platform_minios_c__pf_window_present -.-> n_tools_update_sources_py__GitResult_ok
```

## Structs

<a id="pf_window"></a>

### `pf_window`

`struct` | [progs/freedomui/platform_minios.c:68](../../progs/freedomui/platform_minios.c#L68)

```c
struct pf_window
```

---

<a id="pf_display"></a>

### `pf_display`

`struct` | [progs/freedomui/platform_minios.c:80](../../progs/freedomui/platform_minios.c#L80)

```c
struct pf_display
```

---

<a id="minios_process_note"></a>

### `minios_process_note`

`struct` | [progs/freedomui/platform_minios.c:140](../../progs/freedomui/platform_minios.c#L140)

```c
struct minios_process_note
```

Run as a process, never in the shell's pid-0 exec frame: the browser's fetch threads, renderer fork and /proc/self/exe tab workers need real process semantics (minios_abi.h, process note).

---

## Functions

<a id="pf_display_open"></a>

### `pf_display_open`

`function` | [progs/freedomui/platform_minios.c:161](../../progs/freedomui/platform_minios.c#L161)

```c
pf_status pf_display_open(pf_display **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `pf_display **` |  |  |

**Returns:** `pf_status`

*Calls:* [`calloc`](arch.common.libc.stdlib.h.md#calloc), [`ps2_init`](progs.freedomui.ps2_keymap.h.md#ps2_init), [`minios_call1`](progs.minios_call.h.md#minios_call1), [`minios_call4`](progs.minios_call.h.md#minios_call4)

---

<a id="pf_display_close"></a>

### `pf_display_close`

`function` | [progs/freedomui/platform_minios.c:187](../../progs/freedomui/platform_minios.c#L187)

```c
void pf_display_close(pf_display *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |

*Calls:* [`free`](arch.common.libc.stdlib.h.md#free), [`pf_window_close`](#pf_window_close), [`minios_call1`](progs.minios_call.h.md#minios_call1)

---

<a id="pf_display_mods"></a>

### `pf_display_mods`

`function` | [progs/freedomui/platform_minios.c:196](../../progs/freedomui/platform_minios.c#L196)

```c
unsigned pf_display_mods(const pf_display *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |

**Returns:** `unsigned`

---

<a id="pf_display_flush"></a>

### `pf_display_flush`

`function` | [progs/freedomui/platform_minios.c:200](../../progs/freedomui/platform_minios.c#L200)

```c
void pf_display_flush(pf_display *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |

---

<a id="pf_display_set_cursor"></a>

### `pf_display_set_cursor`

`function` | [progs/freedomui/platform_minios.c:204](../../progs/freedomui/platform_minios.c#L204)

```c
void pf_display_set_cursor(pf_display *d, pf_cursor c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |
| `c` | `pf_cursor` |  |  |

---

<a id="pf_display_wait"></a>

### `pf_display_wait`

`function` | [progs/freedomui/platform_minios.c:343](../../progs/freedomui/platform_minios.c#L343)

```c
int pf_display_wait(pf_display *d, struct pollfd *extra, int n, int timeout_ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |
| `extra` | `struct pollfd *` |  |  |
| `n` | `int` |  |  |
| `timeout_ms` | `int` |  |  |

**Returns:** `int`

---

<a id="pf_clipboard_available"></a>

### `pf_clipboard_available`

`function` | [progs/freedomui/platform_minios.c:371](../../progs/freedomui/platform_minios.c#L371)

```c
int pf_clipboard_available(const pf_display *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |

**Returns:** `int`

---

<a id="pf_clipboard_set_text"></a>

### `pf_clipboard_set_text`

`function` | [progs/freedomui/platform_minios.c:375](../../progs/freedomui/platform_minios.c#L375)

```c
pf_status pf_clipboard_set_text(pf_display *d, const char *text)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |
| `text` | `char *` |  |  |

**Returns:** `pf_status`

*Calls:* [`strlen`](arch.common.libc.string.h.md#strlen), [`minios_call2`](progs.minios_call.h.md#minios_call2)

---

<a id="pf_clipboard_set_png"></a>

### `pf_clipboard_set_png`

`function` | [progs/freedomui/platform_minios.c:383](../../progs/freedomui/platform_minios.c#L383)

```c
pf_status pf_clipboard_set_png(pf_display *d, const char *png, size_t len)
```

The kernel clipboard carries text only.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |
| `png` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `pf_status`

---

<a id="pf_clipboard_get_text"></a>

### `pf_clipboard_get_text`

`function` | [progs/freedomui/platform_minios.c:388](../../progs/freedomui/platform_minios.c#L388)

```c
pf_status pf_clipboard_get_text(pf_display *d, char **out, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `pf_status`

*Calls:* [`free`](arch.common.libc.stdlib.h.md#free), [`malloc`](arch.common.libc.stdlib.h.md#malloc), [`minios_call2`](progs.minios_call.h.md#minios_call2)

---

<a id="pf_window_open"></a>

### `pf_window_open`

`function` | [progs/freedomui/platform_minios.c:404](../../progs/freedomui/platform_minios.c#L404)

```c
pf_status pf_window_open(pf_display *d, const pf_window_opts *o, const pf_window_handlers *h, void *ud, pf_window **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pf_display *` |  |  |
| `o` | `pf_window_opts *` |  |  |
| `h` | `pf_window_handlers *` |  |  |
| `ud` | `void *` |  |  |
| `out` | `pf_window **` |  |  |

**Returns:** `pf_status`

*Calls:* [`calloc`](arch.common.libc.stdlib.h.md#calloc)

---

<a id="pf_window_close"></a>

### `pf_window_close`

`function` | [progs/freedomui/platform_minios.c:426](../../progs/freedomui/platform_minios.c#L426)

```c
void pf_window_close(pf_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |

*Calls:* [`free`](arch.common.libc.stdlib.h.md#free), [`memset`](arch.common.libc.string.h.md#memset)

*Called by:* [`pf_display_close`](#pf_display_close)

---

<a id="pf_window_surface"></a>

### `pf_window_surface`

`function` | [progs/freedomui/platform_minios.c:443](../../progs/freedomui/platform_minios.c#L443)

```c
cairo_surface_t *pf_window_surface(pf_window *w, int width, int height)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |
| `width` | `int` |  |  |
| `height` | `int` |  |  |

**Returns:** `cairo_surface_t *`

---

<a id="pf_window_busy"></a>

### `pf_window_busy`

`function` | [progs/freedomui/platform_minios.c:458](../../progs/freedomui/platform_minios.c#L458)

```c
int pf_window_busy(const pf_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |

**Returns:** `int`

---

<a id="pf_window_present"></a>

### `pf_window_present`

`function` | [progs/freedomui/platform_minios.c:463](../../progs/freedomui/platform_minios.c#L463)

```c
void pf_window_present(pf_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |

*Calls:* [`memcpy`](arch.common.libc.string.h.md#memcpy), [`fflush`](progs.topogpt3.topogpt3.c.md#fflush), [`GitResult.ok`](tools.update_sources.py.md#gitresult-ok)

---

<a id="pf_window_set_title"></a>

### `pf_window_set_title`

`function` | [progs/freedomui/platform_minios.c:490](../../progs/freedomui/platform_minios.c#L490)

```c
void pf_window_set_title(pf_window *w, const char *title)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |
| `title` | `char *` |  |  |

---

<a id="pf_window_set_maximized"></a>

### `pf_window_set_maximized`

`function` | [progs/freedomui/platform_minios.c:506](../../progs/freedomui/platform_minios.c#L506)

```c
void pf_window_set_maximized(pf_window *w, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |
| `on` | `int` |  |  |

---

<a id="pf_window_set_fullscreen"></a>

### `pf_window_set_fullscreen`

`function` | [progs/freedomui/platform_minios.c:510](../../progs/freedomui/platform_minios.c#L510)

```c
void pf_window_set_fullscreen(pf_window *w, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |
| `on` | `int` |  |  |

---

<a id="pf_window_minimize"></a>

### `pf_window_minimize`

`function` | [progs/freedomui/platform_minios.c:514](../../progs/freedomui/platform_minios.c#L514)

```c
void pf_window_minimize(pf_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |

---

<a id="pf_window_begin_move"></a>

### `pf_window_begin_move`

`function` | [progs/freedomui/platform_minios.c:518](../../progs/freedomui/platform_minios.c#L518)

```c
void pf_window_begin_move(pf_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |

---

<a id="pf_window_begin_resize"></a>

### `pf_window_begin_resize`

`function` | [progs/freedomui/platform_minios.c:522](../../progs/freedomui/platform_minios.c#L522)

```c
void pf_window_begin_resize(pf_window *w, pf_edge edge)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `pf_window *` |  |  |
| `edge` | `pf_edge` |  |  |

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [progs/freedomui/platform_minios.c:14](../../progs/freedomui/platform_minios.c#L14)

```c
#define _GNU_SOURCE
```

platform_minios.c - MiniOS implementation of FreeDom's gui/platform.h.

Contract: FreeDom spec/platform.md plus docs/spec/network.md (freedom-gui).
The caller-sized XRGB surface (MINIOS_GFX_XRGB_ADDR) is the only one a
process owns, so the most recently opened window is the visible one and
receives input; the window manager draws the chrome and the pointer. The
floating window takes almost the whole display and the browser adopts the
content area the window manager reports, so a tile or fullscreen re-flows
the page at 1:1 instead of stretching it. FreeDom paints into a heap ARGB32
Cairo surface; present copies it out and hands it to GFX_PRESENT. Every
MiniOS call goes through the Linux syscall ABI with numbers from
minios_abi.h.

---

<a id="freedom_gui_tick_ms"></a>

### `FREEDOM_GUI_TICK_MS`

`macro` | [progs/freedomui/platform_minios.c:30](../../progs/freedomui/platform_minios.c#L30)

```c
#define FREEDOM_GUI_TICK_MS
```

Granularity of the input wait loop, in milliseconds.

---

<a id="freedom_gui_kbd_drain_max"></a>

### `FREEDOM_GUI_KBD_DRAIN_MAX`

`macro` | [progs/freedomui/platform_minios.c:32](../../progs/freedomui/platform_minios.c#L32)

```c
#define FREEDOM_GUI_KBD_DRAIN_MAX
```

Keyboard bytes drained per input pump, so a stuck controller cannot spin.

---

<a id="freedom_gui_title_max"></a>

### `FREEDOM_GUI_TITLE_MAX`

`macro` | [progs/freedomui/platform_minios.c:34](../../progs/freedomui/platform_minios.c#L34)

```c
#define FREEDOM_GUI_TITLE_MAX
```

GFX_SET_TITLE accepts at most this many bytes.

---

<a id="freedom_gui_clip_max"></a>

### `FREEDOM_GUI_CLIP_MAX`

`macro` | [progs/freedomui/platform_minios.c:36](../../progs/freedomui/platform_minios.c#L36)

```c
#define FREEDOM_GUI_CLIP_MAX
```

Kernel clipboard capacity (kernel/clip.c CLIP_MAX); longer text is refused.

---

<a id="freedom_gui_malloc_arenas"></a>

### `FREEDOM_GUI_MALLOC_ARENAS`

`macro` | [progs/freedomui/platform_minios.c:38](../../progs/freedomui/platform_minios.c#L38)

```c
#define FREEDOM_GUI_MALLOC_ARENAS
```

malloc arenas: one, the main arena (see minios_malloc_single_arena).

---

<a id="freedom_gui_mouse_words"></a>

### `FREEDOM_GUI_MOUSE_WORDS`

`macro` | [progs/freedomui/platform_minios.c:41](../../progs/freedomui/platform_minios.c#L41)

```c
#define FREEDOM_GUI_MOUSE_WORDS
```

SYS_MOUSE reply: x, y, buttons, wheel delta.

---

<a id="freedom_gui_mouse_x"></a>

### `FREEDOM_GUI_MOUSE_X`

`macro` | [progs/freedomui/platform_minios.c:42](../../progs/freedomui/platform_minios.c#L42)

```c
#define FREEDOM_GUI_MOUSE_X
```

---

<a id="freedom_gui_mouse_y"></a>

### `FREEDOM_GUI_MOUSE_Y`

`macro` | [progs/freedomui/platform_minios.c:43](../../progs/freedomui/platform_minios.c#L43)

```c
#define FREEDOM_GUI_MOUSE_Y
```

---

<a id="freedom_gui_mouse_buttons"></a>

### `FREEDOM_GUI_MOUSE_BUTTONS`

`macro` | [progs/freedomui/platform_minios.c:44](../../progs/freedomui/platform_minios.c#L44)

```c
#define FREEDOM_GUI_MOUSE_BUTTONS
```

---

<a id="freedom_gui_mouse_wheel"></a>

### `FREEDOM_GUI_MOUSE_WHEEL`

`macro` | [progs/freedomui/platform_minios.c:45](../../progs/freedomui/platform_minios.c#L45)

```c
#define FREEDOM_GUI_MOUSE_WHEEL
```

---

<a id="freedom_gui_buttons"></a>

### `FREEDOM_GUI_BUTTONS`

`macro` | [progs/freedomui/platform_minios.c:47](../../progs/freedomui/platform_minios.c#L47)

```c
#define FREEDOM_GUI_BUTTONS
```

SYS_MOUSE button bits in PF_BUTTON order.

---

<a id="freedom_gui_key_f4"></a>

### `FREEDOM_GUI_KEY_F4`

`macro` | [progs/freedomui/platform_minios.c:49](../../progs/freedomui/platform_minios.c#L49)

```c
#define FREEDOM_GUI_KEY_F4
```

X11 keysym of F4: Alt+F4 asks the visible window to close.

---

<a id="freedom_gui_float_margin_x"></a>

### `FREEDOM_GUI_FLOAT_MARGIN_X`

`macro` | [progs/freedomui/platform_minios.c:52](../../progs/freedomui/platform_minios.c#L52)

```c
#define FREEDOM_GUI_FLOAT_MARGIN_X
```

Display pixels the floating window leaves free on each axis, so the title bar, the taskbar and an edge of the desktop stay reachable.

---

<a id="freedom_gui_float_margin_y"></a>

### `FREEDOM_GUI_FLOAT_MARGIN_Y`

`macro` | [progs/freedomui/platform_minios.c:53](../../progs/freedomui/platform_minios.c#L53)

```c
#define FREEDOM_GUI_FLOAT_MARGIN_Y
```

---

<a id="freedom_gui_min_w"></a>

### `FREEDOM_GUI_MIN_W`

`macro` | [progs/freedomui/platform_minios.c:56](../../progs/freedomui/platform_minios.c#L56)

```c
#define FREEDOM_GUI_MIN_W
```

Smallest layout size the chrome is usable at; a tinier tile is presented at this size and scaled down by the window manager.

---

<a id="freedom_gui_fit_num"></a>

### `FREEDOM_GUI_FIT_NUM`

`macro` | [progs/freedomui/platform_minios.c:61](../../progs/freedomui/platform_minios.c#L61)

```c
#define FREEDOM_GUI_FIT_NUM
```

One step of shrinking a size the surface cannot hold: keep 31/32 of each axis, so the shape stays and the window manager scales it back up.

---

<a id="freedom_gui_fit_den"></a>

### `FREEDOM_GUI_FIT_DEN`

`macro` | [progs/freedomui/platform_minios.c:62](../../progs/freedomui/platform_minios.c#L62)

```c
#define FREEDOM_GUI_FIT_DEN
```

---

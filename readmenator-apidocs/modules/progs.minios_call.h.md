# `progs/minios_call.h`

> Source: [progs/minios_call.h:1](../../progs/minios_call.h#L1) | language `h` | coverage 44.4% | [API index](../index.md)

Docstring: Native MiniOS system calls (progs/minios_abi.h) from a ring-3

## Contents

- **Functions:** [`minios_call5`](#minios_call5), [`minios_call5`](#minios_call5), [`minios_call5`](#minios_call5)
- **Macros:** [`minios_call0`](#minios_call0), [`minios_call1`](#minios_call1), [`minios_call2`](#minios_call2), [`minios_call3`](#minios_call3), [`minios_call4`](#minios_call4)

## Functions

<a id="minios_call5"></a>

### `minios_call5`

`function` `inline` `static` | [progs/minios_call.h:15](../../progs/minios_call.h#L15)

```c
static inline long minios_call5(long nr, long a, long b, long c, long d, long e)
```

if defined(__x86_64__)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nr` | `long` |  |  |
| `a` | `long` |  |  |
| `b` | `long` |  |  |
| `c` | `long` |  |  |
| `d` | `long` |  |  |
| `e` | `long` |  |  |

**Returns:** `long`

---

<a id="minios_call5"></a>

### `minios_call5`

`function` `inline` `static` | [progs/minios_call.h:23](../../progs/minios_call.h#L23)

```c
static inline long minios_call5(long nr, long a, long b, long c, long d, long e)
```

elif defined(__aarch64__)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nr` | `long` |  |  |
| `a` | `long` |  |  |
| `b` | `long` |  |  |
| `c` | `long` |  |  |
| `d` | `long` |  |  |
| `e` | `long` |  |  |

**Returns:** `long`

---

<a id="minios_call5"></a>

### `minios_call5`

`function` `inline` `static` | [progs/minios_call.h:33](../../progs/minios_call.h#L33)

```c
static inline long minios_call5(long nr, long a, long b, long c, long d, long e)
```

elif defined(__riscv) && __riscv_xlen == 64

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nr` | `long` |  |  |
| `a` | `long` |  |  |
| `b` | `long` |  |  |
| `c` | `long` |  |  |
| `d` | `long` |  |  |
| `e` | `long` |  |  |

**Returns:** `long`

---

## Macros

<a id="minios_call0"></a>

### `minios_call0`

`macro` | [progs/minios_call.h:46](../../progs/minios_call.h#L46)

```c
#define minios_call0(nr)
```

*Called by:* [`nk_sys_getpid`](progs.nuklear.nuklear_minios.c.md#nk_sys_getpid)

---

<a id="minios_call1"></a>

### `minios_call1`

`macro` | [progs/minios_call.h:47](../../progs/minios_call.h#L47)

```c
#define minios_call1(nr, a)
```

*Called by:* [`pf_display_close`](progs.freedomui.platform_minios.c.md#pf_display_close), [`pf_display_open`](progs.freedomui.platform_minios.c.md#pf_display_open), [`nk_sys_gfx_set_title`](progs.nuklear.nuklear_minios.c.md#nk_sys_gfx_set_title), [`nk_sys_kbd`](progs.nuklear.nuklear_minios.c.md#nk_sys_kbd), [`nk_sys_kbd_raw`](progs.nuklear.nuklear_minios.c.md#nk_sys_kbd_raw), [`nk_sys_mouse`](progs.nuklear.nuklear_minios.c.md#nk_sys_mouse), [`nk_sys_mouse_badptr`](progs.nuklear.nuklear_minios.c.md#nk_sys_mouse_badptr), [`nk_sys_palette`](progs.nuklear.nuklear_minios.c.md#nk_sys_palette), [`nk_sys_time_ms`](progs.nuklear.nuklear_minios.c.md#nk_sys_time_ms), [`nk_sys_vga_mode`](progs.nuklear.nuklear_minios.c.md#nk_sys_vga_mode), [`MINIOS_LK_ENABLE`](progs.vedit.vedit.c.md#minios_lk_enable)

---

<a id="minios_call2"></a>

### `minios_call2`

`macro` | [progs/minios_call.h:48](../../progs/minios_call.h#L48)

```c
#define minios_call2(nr, a, b)
```

*Called by:* [`pledge`](progs.bsdsec.h.md#pledge), [`unveil`](progs.bsdsec.h.md#unveil), [`pf_clipboard_get_text`](progs.freedomui.platform_minios.c.md#pf_clipboard_get_text), [`pf_clipboard_set_text`](progs.freedomui.platform_minios.c.md#pf_clipboard_set_text), [`nk_sys_nk_frame`](progs.nuklear.nuklear_minios.c.md#nk_sys_nk_frame)

---

<a id="minios_call3"></a>

### `minios_call3`

`macro` | [progs/minios_call.h:49](../../progs/minios_call.h#L49)

```c
#define minios_call3(nr, a, b, c)
```

---

<a id="minios_call4"></a>

### `minios_call4`

`macro` | [progs/minios_call.h:50](../../progs/minios_call.h#L50)

```c
#define minios_call4(nr, a, b, c, d)
```

*Called by:* [`pf_display_open`](progs.freedomui.platform_minios.c.md#pf_display_open), [`nk_sys_fb_info`](progs.nuklear.nuklear_minios.c.md#nk_sys_fb_info)

---

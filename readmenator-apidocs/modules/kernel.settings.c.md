# `kernel/settings.c`

> Source: [kernel/settings.c:1](../../kernel/settings.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

Docstring: settings.c - live system settings (docs/spec/desktop.md).

## Contents

- **Functions:** [`settings_clock_chars`](#settings_clock_chars), [`settings_clock_text`](#settings_clock_text), [`settings_pointer_buttons`](#settings_pointer_buttons), [`settings_pointer_wheel`](#settings_pointer_wheel), [`settings_pointer_scale`](#settings_pointer_scale), [`settings_describe`](#settings_describe), [`settings_get`](#settings_get), [`settings_set`](#settings_set), [`settings_init`](#settings_init), [`settings_poll`](#settings_poll)
- **Macros:** [`SETTINGS_FILE_MAX`](#settings_file_max), [`SETTINGS_POLL_TICKS`](#settings_poll_ticks), [`POINTER_BASE`](#pointer_base), [`PERCENT`](#percent), [`BUTTON_LEFT`](#button_left), [`BUTTON_RIGHT`](#button_right), [`CLOCK_TIME_CHARS`](#clock_time_chars), [`CLOCK_SECONDS_CHARS`](#clock_seconds_chars), [`CLOCK_HALF_CHARS`](#clock_half_chars), [`CLOCK_DATE_CHARS`](#clock_date_chars)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_settings_c__settings_describe(["settings_describe"])
    n_kernel_settings_c__settings_get(["settings_get"])
    n_kernel_settings_c__settings_init(["settings_init"])
    n_kernel_settings_c__settings_set(["settings_set"])
    n_kernel_settings_c__settings_clock_text(["settings_clock_text"])
    n_headers_rtc_h__rtc_read_date["rtc.rtc_read_date"]
    n_headers_rtc_h__rtc_read_tod["rtc.rtc_read_tod"]
    n_headers_settings_model_h__set_shift_clock["settings_model.set_shift_clock"]
    n_headers_settings_model_h__set_shift_date["settings_model.set_shift_date"]
    n_headers_settings_model_h__set_format_value["settings_model.set_format_value"]
    n_headers_vga_fb_h__vga_fb_theme_name["vga_fb.vga_fb_theme_name"]
    n_headers_vga_fb_h__vga_fb_wallpaper_name["vga_fb.vga_fb_wallpaper_name"]
    n_headers_settings_model_h__set_find["settings_model.set_find"]
    n_headers_settings_model_h__set_name_ok["settings_model.set_name_ok"]
    n_headers_settings_model_h__set_parse_value["settings_model.set_parse_value"]
    n_headers_vga_fb_h__vga_fb_theme_set["vga_fb.vga_fb_theme_set"]
    n_headers_vga_fb_h__vga_fb_wallpaper_set["vga_fb.vga_fb_wallpaper_set"]
    n_headers_settings_model_h__set_parse_size["settings_model.set_parse_size"]
    n_headers_settings_model_h__set_split_line["settings_model.set_split_line"]
    n_headers_vga_fb_h__vga_fb_set_resolution["vga_fb.vga_fb_set_resolution"]
    n_kernel_settings_c__settings_poll(["settings_poll"])
    n_headers_minifs_h__minifs_is_mounted["minifs.minifs_is_mounted"]
    n_kernel_settings_c__settings_describe --> n_kernel_settings_c__settings_get
    n_kernel_settings_c__settings_init --> n_kernel_settings_c__settings_set
    n_kernel_settings_c__settings_clock_text -.-> n_headers_rtc_h__rtc_read_date
    n_kernel_settings_c__settings_clock_text -.-> n_headers_rtc_h__rtc_read_tod
    n_kernel_settings_c__settings_clock_text -.-> n_headers_settings_model_h__set_shift_clock
    n_kernel_settings_c__settings_clock_text -.-> n_headers_settings_model_h__set_shift_date
    n_kernel_settings_c__settings_get -.-> n_headers_settings_model_h__set_format_value
    n_kernel_settings_c__settings_get -.-> n_headers_vga_fb_h__vga_fb_theme_name
    n_kernel_settings_c__settings_get -.-> n_headers_vga_fb_h__vga_fb_wallpaper_name
    n_kernel_settings_c__settings_set -.-> n_headers_settings_model_h__set_find
    n_kernel_settings_c__settings_set -.-> n_headers_settings_model_h__set_name_ok
    n_kernel_settings_c__settings_set -.-> n_headers_settings_model_h__set_parse_value
    n_kernel_settings_c__settings_set -.-> n_headers_vga_fb_h__vga_fb_theme_set
    n_kernel_settings_c__settings_set -.-> n_headers_vga_fb_h__vga_fb_wallpaper_set
    n_kernel_settings_c__settings_init -.-> n_headers_settings_model_h__set_format_value
    n_kernel_settings_c__settings_init -.-> n_headers_settings_model_h__set_parse_size
    n_kernel_settings_c__settings_init -.-> n_headers_settings_model_h__set_split_line
    n_kernel_settings_c__settings_init -.-> n_headers_vga_fb_h__vga_fb_set_resolution
    n_kernel_settings_c__settings_poll -.-> n_headers_minifs_h__minifs_is_mounted
```

## Functions

<a id="settings_clock_chars"></a>

### `settings_clock_chars`

`function` | [kernel/settings.c:113](../../kernel/settings.c#L113)

```c
int settings_clock_chars(void)
```

**Returns:** `int`

---

<a id="settings_clock_text"></a>

### `settings_clock_text`

`function` | [kernel/settings.c:118](../../kernel/settings.c#L118)

```c
int settings_clock_text(char *out)
```

Docstring: The taskbar clock as chosen: its text (SETTINGS_CLOCK_MAX * bytes, 0 without a clock) and the most characters it takes. define SETTINGS_CLOCK_MAX 32

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`settings_clock_text`](#settings_clock_text) (headers/settings.h:30).

*Calls:* [`rtc_read_date`](headers.rtc.h.md#rtc_read_date), [`rtc_read_tod`](headers.rtc.h.md#rtc_read_tod), [`set_shift_clock`](headers.settings_model.h.md#set_shift_clock), [`set_shift_date`](headers.settings_model.h.md#set_shift_date)

---

<a id="settings_pointer_buttons"></a>

### `settings_pointer_buttons`

`function` | [kernel/settings.c:137](../../kernel/settings.c#L137)

```c
int settings_pointer_buttons(int buttons)
```

Docstring: Every mouse driver passes its buttons (bit 0 left, bit 1 right) and wheel steps through these.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buttons` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`settings_pointer_buttons`](#settings_pointer_buttons) (headers/settings.h:34).

---

<a id="settings_pointer_wheel"></a>

### `settings_pointer_wheel`

`function` | [kernel/settings.c:143](../../kernel/settings.c#L143)

```c
int settings_pointer_wheel(int ticks)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ticks` | `int` |  |  |

**Returns:** `int`

---

<a id="settings_pointer_scale"></a>

### `settings_pointer_scale`

`function` | [kernel/settings.c:147](../../kernel/settings.c#L147)

```c
int settings_pointer_scale(int axis, int delta)
```

Docstring: Pixels for a raw movement; axis 0 is x, 1 is y.

Fractions carry over, so slow movements are never lost at a low speed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `axis` | `int` |  |  |
| `delta` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`settings_pointer_scale`](#settings_pointer_scale) (headers/settings.h:38).

---

<a id="settings_describe"></a>

### `settings_describe`

`function` | [kernel/settings.c:154](../../kernel/settings.c#L154)

```c
int settings_describe(int id, char *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |
| `out` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`settings_get`](#settings_get)

*Called by:* [`sys_minios_setting`](kernel.syscalls_desktop.c.md#sys_minios_setting)

---

<a id="settings_get"></a>

### `settings_get`

`function` | [kernel/settings.c:164](../../kernel/settings.c#L164)

```c
int settings_get(int id, char *value)
```

Docstring: Current value of row id as text (SET_VALUE_MAX bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |
| `value` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`settings_get`](#settings_get) (headers/settings.h:21).

*Calls:* [`set_format_value`](headers.settings_model.h.md#set_format_value), [`vga_fb_theme_name`](headers.vga_fb.h.md#vga_fb_theme_name), [`vga_fb_wallpaper_name`](headers.vga_fb.h.md#vga_fb_wallpaper_name)

*Called by:* [`settings_describe`](#settings_describe)

---

<a id="settings_set"></a>

### `settings_set`

`function` | [kernel/settings.c:172](../../kernel/settings.c#L172)

```c
int settings_set(const char *key, const char *value)
```

Docstring: Validate and apply one value.

0, -2 for an unknown key, -22 for a value the setting refuses.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` | `char *` |  |  |
| `value` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`settings_set`](#settings_set) (headers/settings.h:19).

*Calls:* [`set_find`](headers.settings_model.h.md#set_find), [`set_name_ok`](headers.settings_model.h.md#set_name_ok), [`set_parse_value`](headers.settings_model.h.md#set_parse_value), [`vga_fb_theme_set`](headers.vga_fb.h.md#vga_fb_theme_set), [`vga_fb_wallpaper_set`](headers.vga_fb.h.md#vga_fb_wallpaper_set)

*Called by:* [`settings_init`](#settings_init)

---

<a id="settings_init"></a>

### `settings_init`

`function` | [kernel/settings.c:198](../../kernel/settings.c#L198)

```c
void settings_init(void)
```

Docstring: Load the saved file and apply every valid line.

Call once, after the filesystem is mounted and before the desktop is drawn.

> **Inherited:** Documentation from [`settings_init`](#settings_init) (headers/settings.h:16).

*Calls:* [`set_format_value`](headers.settings_model.h.md#set_format_value), [`set_parse_size`](headers.settings_model.h.md#set_parse_size), [`set_split_line`](headers.settings_model.h.md#set_split_line), [`vga_fb_set_resolution`](headers.vga_fb.h.md#vga_fb_set_resolution), [`settings_set`](#settings_set)

---

<a id="settings_poll"></a>

### `settings_poll`

`function` | [kernel/settings.c:228](../../kernel/settings.c#L228)

```c
void settings_poll(int now)
```

Docstring: Save when something changed since the last save.

Process context only: it writes to disk. now forces the check that is otherwise made once per second.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `now` | `int` |  |  |

> **Inherited:** Documentation from [`settings_poll`](#settings_poll) (headers/settings.h:25).

*Calls:* [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted)

---

## Macros

<a id="settings_file_max"></a>

### `SETTINGS_FILE_MAX`

`macro` | [kernel/settings.c:15](../../kernel/settings.c#L15)

```c
#define SETTINGS_FILE_MAX
```

Docstring: Configuration: file bound, save cadence and pointer base.

---

<a id="settings_poll_ticks"></a>

### `SETTINGS_POLL_TICKS`

`macro` | [kernel/settings.c:16](../../kernel/settings.c#L16)

```c
#define SETTINGS_POLL_TICKS
```

---

<a id="pointer_base"></a>

### `POINTER_BASE`

`macro` | [kernel/settings.c:17](../../kernel/settings.c#L17)

```c
#define POINTER_BASE
```

---

<a id="percent"></a>

### `PERCENT`

`macro` | [kernel/settings.c:18](../../kernel/settings.c#L18)

```c
#define PERCENT
```

---

<a id="button_left"></a>

### `BUTTON_LEFT`

`macro` | [kernel/settings.c:19](../../kernel/settings.c#L19)

```c
#define BUTTON_LEFT
```

---

<a id="button_right"></a>

### `BUTTON_RIGHT`

`macro` | [kernel/settings.c:20](../../kernel/settings.c#L20)

```c
#define BUTTON_RIGHT
```

---

<a id="clock_time_chars"></a>

### `CLOCK_TIME_CHARS`

`macro` | [kernel/settings.c:21](../../kernel/settings.c#L21)

```c
#define CLOCK_TIME_CHARS
```

---

<a id="clock_seconds_chars"></a>

### `CLOCK_SECONDS_CHARS`

`macro` | [kernel/settings.c:22](../../kernel/settings.c#L22)

```c
#define CLOCK_SECONDS_CHARS
```

---

<a id="clock_half_chars"></a>

### `CLOCK_HALF_CHARS`

`macro` | [kernel/settings.c:23](../../kernel/settings.c#L23)

```c
#define CLOCK_HALF_CHARS
```

---

<a id="clock_date_chars"></a>

### `CLOCK_DATE_CHARS`

`macro` | [kernel/settings.c:24](../../kernel/settings.c#L24)

```c
#define CLOCK_DATE_CHARS
```

---

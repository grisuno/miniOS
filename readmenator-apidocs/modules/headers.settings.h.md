# `headers/settings.h`

> Source: [headers/settings.h:1](../../headers/settings.h#L1) | language `h` | coverage 73.3% | [API index](../index.md)

Docstring: settings.h - system settings, live and persistent.

## Contents

- **Functions:** [`settings_init`](#settings_init), [`settings_set`](#settings_set), [`settings_get`](#settings_get), [`settings_poll`](#settings_poll), [`settings_clock_text`](#settings_clock_text), [`settings_clock_chars`](#settings_clock_chars), [`settings_pointer_buttons`](#settings_pointer_buttons), [`settings_pointer_wheel`](#settings_pointer_wheel), [`settings_pointer_scale`](#settings_pointer_scale), [`spec`](#spec)
- **Macros:** [`SETTINGS_PATH`](#settings_path), [`SETTINGS_PATH_TMP`](#settings_path_tmp), [`SETTINGS_CLOCK_MAX`](#settings_clock_max), [`SETTINGS_ROW_MAX`](#settings_row_max)

## Functions

<a id="settings_init"></a>

### `settings_init`

`function` | [headers/settings.h:16](../../headers/settings.h#L16)

```c
void settings_init(void);
```

Docstring: Load the saved file and apply every valid line.

Call once, after the filesystem is mounted and before the desktop is drawn.

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main), [`__attribute__`](kernel.c.md#__attribute__)

---

<a id="settings_set"></a>

### `settings_set`

`function` | [headers/settings.h:19](../../headers/settings.h#L19)

```c
int settings_set(const char *key, const char *value);
```

Docstring: Validate and apply one value.

0, -2 for an unknown key, -22 for a value the setting refuses.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` | `char *` |  |  |
| `value` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`sys_minios_setting`](kernel.syscalls_desktop.c.md#sys_minios_setting)

---

<a id="settings_get"></a>

### `settings_get`

`function` | [headers/settings.h:21](../../headers/settings.h#L21)

```c
int settings_get(int id, char *value);
```

Docstring: Current value of row id as text (SET_VALUE_MAX bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |
| `value` | `char *` |  |  |

**Returns:** `int`

---

<a id="settings_poll"></a>

### `settings_poll`

`function` | [headers/settings.h:25](../../headers/settings.h#L25)

```c
void settings_poll(int now);
```

Docstring: Save when something changed since the last save.

Process context only: it writes to disk. now forces the check that is otherwise made once per second.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `now` | `int` |  |  |

*Called by:* [`sys_minios_setting`](kernel.syscalls_desktop.c.md#sys_minios_setting)

---

<a id="settings_clock_text"></a>

### `settings_clock_text`

`function` | [headers/settings.h:30](../../headers/settings.h#L30)

```c
int settings_clock_text(char *out);
```

Docstring: The taskbar clock as chosen: its text (SETTINGS_CLOCK_MAX * bytes, 0 without a clock) and the most characters it takes. define SETTINGS_CLOCK_MAX 32

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |

**Returns:** `int`

---

<a id="settings_clock_chars"></a>

### `settings_clock_chars`

`function` | [headers/settings.h:31](../../headers/settings.h#L31)

```c
int settings_clock_chars(void);
```

**Returns:** `int`

*Called by:* [`TB_GFX_TITLE_PX`](kernel.vga_fb.c.md#tb_gfx_title_px)

---

<a id="settings_pointer_buttons"></a>

### `settings_pointer_buttons`

`function` | [headers/settings.h:34](../../headers/settings.h#L34)

```c
int settings_pointer_buttons(int buttons);
```

Docstring: Every mouse driver passes its buttons (bit 0 left, bit 1 right) and wheel steps through these.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buttons` | `int` |  |  |

**Returns:** `int`

*Called by:* [`isr_dispatch`](kernel.sched.c.md#isr_dispatch)

---

<a id="settings_pointer_wheel"></a>

### `settings_pointer_wheel`

`function` | [headers/settings.h:35](../../headers/settings.h#L35)

```c
int settings_pointer_wheel(int ticks);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ticks` | `int` |  |  |

**Returns:** `int`

*Called by:* [`isr_dispatch`](kernel.sched.c.md#isr_dispatch)

---

<a id="settings_pointer_scale"></a>

### `settings_pointer_scale`

`function` | [headers/settings.h:38](../../headers/settings.h#L38)

```c
int settings_pointer_scale(int axis, int delta);
```

Docstring: Pixels for a raw movement; axis 0 is x, 1 is y.

Fractions carry over, so slow movements are never lost at a low speed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `axis` | `int` |  |  |
| `delta` | `int` |  |  |

**Returns:** `int`

*Called by:* [`isr_dispatch`](kernel.sched.c.md#isr_dispatch)

---

<a id="spec"></a>

### `spec`

`function` | [headers/settings.h:40](../../headers/settings.h#L40)

```c
* spec ("-" when empty), min, max, step, value. out holds SETTINGS_ROW_MAX * bytes. Returns the length, -2 past the last row. */ #define SETTINGS_ROW_MAX 192 int settings_describe(int id, char *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `empty` | `"-" when` |  |  |

**Returns:** `*`

---

## Macros

<a id="settings_path"></a>

### `SETTINGS_PATH`

`macro` | [headers/settings.h:11](../../headers/settings.h#L11)

```c
#define SETTINGS_PATH
```

Docstring: Saved file on MiniFS and its replacement while written.

---

<a id="settings_path_tmp"></a>

### `SETTINGS_PATH_TMP`

`macro` | [headers/settings.h:12](../../headers/settings.h#L12)

```c
#define SETTINGS_PATH_TMP
```

---

<a id="settings_clock_max"></a>

### `SETTINGS_CLOCK_MAX`

`macro` | [headers/settings.h:29](../../headers/settings.h#L29)

```c
#define SETTINGS_CLOCK_MAX
```

Docstring: The taskbar clock as chosen: its text (SETTINGS_CLOCK_MAX bytes, 0 without a clock) and the most characters it takes.

---

<a id="settings_row_max"></a>

### `SETTINGS_ROW_MAX`

`macro` | [headers/settings.h:42](../../headers/settings.h#L42)

```c
#define SETTINGS_ROW_MAX
```

Docstring: One row as tab-separated text: section, key, label, kind, spec ("-" when empty), min, max, step, value. out holds SETTINGS_ROW_MAX bytes.

Returns the length, -2 past the last row.

---

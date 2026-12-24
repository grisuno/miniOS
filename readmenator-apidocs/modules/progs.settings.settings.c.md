# `progs/settings/settings.c`

> Source: [progs/settings/settings.c:1](../../progs/settings/settings.c#L1) | language `c` | coverage 8.3% | [API index](../index.md)

Docstring: MiniOS Settings (Nuklear ring-3 app, MiniFS: bin/settings).

## Contents

- **Structs:** [`row_t`](#row_t)
- **Functions:** [`main`](#main)
- **Macros:** [`APP_TITLE`](#app_title), [`APP_UI_MEMORY`](#app_ui_memory), [`APP_FRAME_US`](#app_frame_us), [`ROWS_MAX`](#rows_max), [`ROW_TEXT_MAX`](#row_text_max), [`FIELDS`](#fields), [`SECTIONS_MAX`](#sections_max), [`CHOICES_MAX`](#choices_max), [`CHOICE_LEN`](#choice_len), [`DIR_LIST_CAP`](#dir_list_cap), [`SIDEBAR_RATIO`](#sidebar_ratio), [`STATUS_MAX`](#status_max), [`ABOUT_NAME`](#about_name), [`THEME_KEY`](#theme_key), [`THEME_ACTIVE`](#theme_active), [`KIND_BOOL`](#kind_bool), [`KIND_ENUM`](#kind_enum), [`KIND_INT`](#kind_int), [`KIND_NAME`](#kind_name), [`KIB`](#kib), [`BLOCKS_PER_MIB`](#blocks_per_mib)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_settings_settings_c__main(["main"])
    n_progs_nuklear_nuklear_minios_c__nk_set_window_origin["nuklear_minios.nk_set_window_origin"]
    n_progs_nuklear_nuklear_minios_h__nk_build_palette["nuklear_minios.nk_build_palette"]
    n_progs_nuklear_nuklear_minios_h__nk_poll_input["nuklear_minios.nk_poll_input"]
    n_progs_nuklear_nuklear_minios_h__nk_quit_requested["nuklear_minios.nk_quit_requested"]
    n_progs_nuklear_nuklear_minios_h__nk_rasterize["nuklear_minios.nk_rasterize"]
    n_progs_nuklear_nuklear_minios_h__nk_sys_gfx_set_title["nuklear_minios.nk_sys_gfx_set_title"]
    n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw["nuklear_minios.nk_sys_kbd_raw"]
    n_progs_nuklear_nuklear_minios_h__nk_sys_nk_frame["nuklear_minios.nk_sys_nk_frame"]
    n_progs_nuklear_nuklear_minios_h__nk_sys_palette["nuklear_minios.nk_sys_palette"]
    n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode["nuklear_minios.nk_sys_vga_mode"]
    n_progs_nuklear_nuklear_minios_h__nk_ui_font["nuklear_minios.nk_ui_font"]
    n_tools_check_one_boot_py__selftest["check_one_boot.selftest"]
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_c__nk_set_window_origin
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_build_palette
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_poll_input
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_quit_requested
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_rasterize
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_sys_gfx_set_title
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_sys_nk_frame
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_sys_palette
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode
    n_progs_settings_settings_c__main -.-> n_progs_nuklear_nuklear_minios_h__nk_ui_font
    n_progs_settings_settings_c__main -.-> n_tools_check_one_boot_py__selftest
```

## Structs

<a id="row_t"></a>

### `row_t`

`struct` | [progs/settings/settings.c:47](../../progs/settings/settings.c#L47)

```c
typedef struct
```

---

## Functions

<a id="main"></a>

### `main`

`function` | [progs/settings/settings.c:274](../../progs/settings/settings.c#L274)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`nk_set_window_origin`](progs.nuklear.nuklear_minios.c.md#nk_set_window_origin), [`nk_build_palette`](progs.nuklear.nuklear_minios.h.md#nk_build_palette), [`nk_poll_input`](progs.nuklear.nuklear_minios.h.md#nk_poll_input), [`nk_quit_requested`](progs.nuklear.nuklear_minios.h.md#nk_quit_requested), [`nk_rasterize`](progs.nuklear.nuklear_minios.h.md#nk_rasterize), [`nk_sys_gfx_set_title`](progs.nuklear.nuklear_minios.h.md#nk_sys_gfx_set_title), [`nk_sys_kbd_raw`](progs.nuklear.nuklear_minios.h.md#nk_sys_kbd_raw), [`nk_sys_nk_frame`](progs.nuklear.nuklear_minios.h.md#nk_sys_nk_frame), [`nk_sys_palette`](progs.nuklear.nuklear_minios.h.md#nk_sys_palette), [`nk_sys_vga_mode`](progs.nuklear.nuklear_minios.h.md#nk_sys_vga_mode), [`nk_ui_font`](progs.nuklear.nuklear_minios.h.md#nk_ui_font), [`selftest`](tools.check_one_boot.py.md#selftest)

---

## Macros

<a id="app_title"></a>

### `APP_TITLE`

`macro` | [progs/settings/settings.c:23](../../progs/settings/settings.c#L23)

```c
#define APP_TITLE
```

Central configuration.

---

<a id="app_ui_memory"></a>

### `APP_UI_MEMORY`

`macro` | [progs/settings/settings.c:24](../../progs/settings/settings.c#L24)

```c
#define APP_UI_MEMORY
```

---

<a id="app_frame_us"></a>

### `APP_FRAME_US`

`macro` | [progs/settings/settings.c:25](../../progs/settings/settings.c#L25)

```c
#define APP_FRAME_US
```

---

<a id="rows_max"></a>

### `ROWS_MAX`

`macro` | [progs/settings/settings.c:26](../../progs/settings/settings.c#L26)

```c
#define ROWS_MAX
```

---

<a id="row_text_max"></a>

### `ROW_TEXT_MAX`

`macro` | [progs/settings/settings.c:27](../../progs/settings/settings.c#L27)

```c
#define ROW_TEXT_MAX
```

---

<a id="fields"></a>

### `FIELDS`

`macro` | [progs/settings/settings.c:28](../../progs/settings/settings.c#L28)

```c
#define FIELDS
```

---

<a id="sections_max"></a>

### `SECTIONS_MAX`

`macro` | [progs/settings/settings.c:29](../../progs/settings/settings.c#L29)

```c
#define SECTIONS_MAX
```

---

<a id="choices_max"></a>

### `CHOICES_MAX`

`macro` | [progs/settings/settings.c:30](../../progs/settings/settings.c#L30)

```c
#define CHOICES_MAX
```

---

<a id="choice_len"></a>

### `CHOICE_LEN`

`macro` | [progs/settings/settings.c:31](../../progs/settings/settings.c#L31)

```c
#define CHOICE_LEN
```

---

<a id="dir_list_cap"></a>

### `DIR_LIST_CAP`

`macro` | [progs/settings/settings.c:32](../../progs/settings/settings.c#L32)

```c
#define DIR_LIST_CAP
```

---

<a id="sidebar_ratio"></a>

### `SIDEBAR_RATIO`

`macro` | [progs/settings/settings.c:33](../../progs/settings/settings.c#L33)

```c
#define SIDEBAR_RATIO
```

---

<a id="status_max"></a>

### `STATUS_MAX`

`macro` | [progs/settings/settings.c:36](../../progs/settings/settings.c#L36)

```c
#define STATUS_MAX
```

---

<a id="about_name"></a>

### `ABOUT_NAME`

`macro` | [progs/settings/settings.c:37](../../progs/settings/settings.c#L37)

```c
#define ABOUT_NAME
```

---

<a id="theme_key"></a>

### `THEME_KEY`

`macro` | [progs/settings/settings.c:38](../../progs/settings/settings.c#L38)

```c
#define THEME_KEY
```

---

<a id="theme_active"></a>

### `THEME_ACTIVE`

`macro` | [progs/settings/settings.c:39](../../progs/settings/settings.c#L39)

```c
#define THEME_ACTIVE
```

---

<a id="kind_bool"></a>

### `KIND_BOOL`

`macro` | [progs/settings/settings.c:40](../../progs/settings/settings.c#L40)

```c
#define KIND_BOOL
```

---

<a id="kind_enum"></a>

### `KIND_ENUM`

`macro` | [progs/settings/settings.c:41](../../progs/settings/settings.c#L41)

```c
#define KIND_ENUM
```

---

<a id="kind_int"></a>

### `KIND_INT`

`macro` | [progs/settings/settings.c:42](../../progs/settings/settings.c#L42)

```c
#define KIND_INT
```

---

<a id="kind_name"></a>

### `KIND_NAME`

`macro` | [progs/settings/settings.c:43](../../progs/settings/settings.c#L43)

```c
#define KIND_NAME
```

---

<a id="kib"></a>

### `KIB`

`macro` | [progs/settings/settings.c:44](../../progs/settings/settings.c#L44)

```c
#define KIB
```

---

<a id="blocks_per_mib"></a>

### `BLOCKS_PER_MIB`

`macro` | [progs/settings/settings.c:45](../../progs/settings/settings.c#L45)

```c
#define BLOCKS_PER_MIB
```

---

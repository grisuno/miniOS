# `headers/vga_fb.h`

> Source: [headers/vga_fb.h:1](../../headers/vga_fb.h#L1) | language `h` | coverage 28.8% | [API index](../index.md)

## Contents

- **Structs:** [`mouse_state_t`](#mouse_state_t)
- **Functions:** [`fb_user_bytes`](#fb_user_bytes), [`vga_fb_set_resolution`](#vga_fb_set_resolution), [`vga_fb_clamp_mode`](#vga_fb_clamp_mode), [`fb_bytes_per_pixel`](#fb_bytes_per_pixel), [`vga_fb_read_rgb`](#vga_fb_read_rgb), [`vga_fb_set_gfx_palette`](#vga_fb_set_gfx_palette), [`vga_fb_boot_config`](#vga_fb_boot_config), [`SYS_DOOM_FRAME`](#sys_doom_frame), [`SYS_NK_FRAME`](#sys_nk_frame), [`vga_fb_xrgb_want`](#vga_fb_xrgb_want), [`vga_fb_blit_xrgb_window`](#vga_fb_blit_xrgb_window), [`vga_fb_gfx_area`](#vga_fb_gfx_area), [`vga_fb_blit_nk_window`](#vga_fb_blit_nk_window), [`vga_fb_blit_nk_rgb_window`](#vga_fb_blit_nk_rgb_window), [`below`](#below), [`vga_fb_init`](#vga_fb_init), [`vga_fb_term_ring_init`](#vga_fb_term_ring_init), [`vga_fb_term_feed`](#vga_fb_term_feed), [`vga_fb_history_page`](#vga_fb_history_page), [`vga_fb_clear`](#vga_fb_clear), [`vga_fb_pixel`](#vga_fb_pixel), [`vga_fb_rect`](#vga_fb_rect), [`vga_fb_pixel_rgb`](#vga_fb_pixel_rgb), [`vga_fb_rect_rgb`](#vga_fb_rect_rgb), [`vga_fb_char`](#vga_fb_char), [`vga_fb_str`](#vga_fb_str), [`vga_fb_putc_term`](#vga_fb_putc_term), [`painted`](#painted), [`vga_fb_term_flush`](#vga_fb_term_flush), [`vga_fb_puts_term`](#vga_fb_puts_term), [`term_clear`](#term_clear), [`vga_fb_text_cursor`](#vga_fb_text_cursor), [`vga_fb_hide_text_cursor`](#vga_fb_hide_text_cursor), [`fb_read_packed`](#fb_read_packed), [`fb_write_packed`](#fb_write_packed), [`vga_fb_draw_desktop`](#vga_fb_draw_desktop), [`vga_fb_toggle_fullscreen`](#vga_fb_toggle_fullscreen), [`vga_fb_move_terminal`](#vga_fb_move_terminal), [`vga_fb_snap_window`](#vga_fb_snap_window), [`vga_fb_resize`](#vga_fb_resize), [`vga_fb_reset_default`](#vga_fb_reset_default), [`vga_fb_toggle_minimize`](#vga_fb_toggle_minimize), [`vga_fb_is_minimized`](#vga_fb_is_minimized), [`vga_fb_is_fullscreen`](#vga_fb_is_fullscreen), [`vga_fb_gfx_set_fullscreen`](#vga_fb_gfx_set_fullscreen), [`vga_fb_gfx_set_hidden`](#vga_fb_gfx_set_hidden), [`vga_fb_gfx_view_name`](#vga_fb_gfx_view_name), [`vga_fb_gfx_origin`](#vga_fb_gfx_origin), [`vga_fb_gfx_map_mouse`](#vga_fb_gfx_map_mouse), [`fb_write_row_packed`](#fb_write_row_packed), [`fb_read_row_packed`](#fb_read_row_packed), [`vga_fb_close_active`](#vga_fb_close_active), [`vga_fb_focus_next`](#vga_fb_focus_next), [`vga_fb_focus_id`](#vga_fb_focus_id), [`vga_fb_focus_get`](#vga_fb_focus_get), [`vga_fb_focus_event`](#vga_fb_focus_event), [`vga_fb_focus_report`](#vga_fb_focus_report), [`vga_fb_theme_name`](#vga_fb_theme_name), [`vga_fb_ps2_owner`](#vga_fb_ps2_owner), [`vga_fb_nterms_get`](#vga_fb_nterms_get), [`vga_fb_term_split`](#vga_fb_term_split), [`vga_fb_term_close_focused`](#vga_fb_term_close_focused), [`vga_fb_tile_all`](#vga_fb_tile_all), [`vga_fb_layout_set`](#vga_fb_layout_set), [`vga_fb_layout_cycle`](#vga_fb_layout_cycle), [`vga_fb_layout_get`](#vga_fb_layout_get), [`vga_fb_layout_name`](#vga_fb_layout_name), [`vga_fb_list_windows`](#vga_fb_list_windows), [`wm_close_pending`](#wm_close_pending), [`wm_clear_close`](#wm_clear_close), [`wm_gfx_mode_active`](#wm_gfx_mode_active), [`vga_fb_mouse_tick`](#vga_fb_mouse_tick), [`vga_fb_wait_tick`](#vga_fb_wait_tick), [`vga_fb_poll_tick`](#vga_fb_poll_tick), [`vga_fb_mouse_init`](#vga_fb_mouse_init), [`dock_bounce_counts`](#dock_bounce_counts), [`dock_click_count`](#dock_click_count), [`dock_pending_active`](#dock_pending_active), [`dock_mag_counts`](#dock_mag_counts), [`chrome_blur_counts`](#chrome_blur_counts), [`pixels`](#pixels), [`vga_fx_enabled`](#vga_fx_enabled), [`vga_fx_snap_rect`](#vga_fx_snap_rect), [`vga_fx_restore_rect`](#vga_fx_restore_rect), [`vga_fx_free`](#vga_fx_free), [`vga_fx_melt_rect`](#vga_fx_melt_rect), [`vga_fx_melt_from_black`](#vga_fx_melt_from_black), [`vga_fx_burn_rect`](#vga_fx_burn_rect), [`vga_fx_genie_rect`](#vga_fx_genie_rect), [`vga_fb_set_gfx_mode`](#vga_fb_set_gfx_mode), [`vga_fb_glyph`](#vga_fb_glyph), [`vga_fb_icon`](#vga_fb_icon), [`vga_fb_overlay_paint`](#vga_fb_overlay_paint), [`vga_fb_dock_shown`](#vga_fb_dock_shown), [`vga_fb_dock_show`](#vga_fb_dock_show), [`vga_fb_card_shown`](#vga_fb_card_shown), [`vga_fb_card_show`](#vga_fb_card_show), [`vga_fb_term_color_get`](#vga_fb_term_color_get), [`vga_fb_term_color`](#vga_fb_term_color), [`vga_fb_term_default`](#vga_fb_term_default), [`vga_fb_term_font_get`](#vga_fb_term_font_get), [`vga_fb_term_font`](#vga_fb_term_font), [`vga_fb_wallpaper_name`](#vga_fb_wallpaper_name), [`vga_fb_wallpaper_set`](#vga_fb_wallpaper_set), [`vga_fb_theme_set`](#vga_fb_theme_set)
- **Macros:** [`FB_ADDR`](#fb_addr), [`FB_USER_MAX_BYTES`](#fb_user_max_bytes), [`FB_LEGACY_END`](#fb_legacy_end), [`FB_LEGACY_BYTES`](#fb_legacy_bytes), [`DOOM_W`](#doom_w), [`DOOM_BACKBUF_ADDR`](#doom_backbuf_addr), [`GFX_TITLE_DEFAULT`](#gfx_title_default), [`NK_W`](#nk_w), [`NK_BACKBUF_ADDR`](#nk_backbuf_addr), [`NK_RGB_ADDR`](#nk_rgb_addr), [`NK_RGB_BYTES`](#nk_rgb_bytes), [`GFX_XRGB_ADDR`](#gfx_xrgb_addr), [`GFX_XRGB_MAX_BYTES`](#gfx_xrgb_max_bytes), [`COL_BLACK`](#col_black), [`COL_BG`](#col_bg), [`COL_TASKBAR`](#col_taskbar), [`COL_TASKBAR_TXT`](#col_taskbar_txt), [`COL_TITLEBAR`](#col_titlebar), [`COL_TITLE_TXT`](#col_title_txt), [`COL_TERMINAL`](#col_terminal), [`COL_TERM_TXT`](#col_term_txt), [`COL_TERM_CUR`](#col_term_cur), [`COL_BORDER`](#col_border), [`COL_WHITE`](#col_white), [`COL_SHADOW`](#col_shadow), [`COL_HIGHLIGHT`](#col_highlight), [`COL_SCROLLBAR`](#col_scrollbar), [`COL_SCROLL_THUMB`](#col_scroll_thumb), [`WALLPAPER_DIR`](#wallpaper_dir), [`WALLPAPER_NAME`](#wallpaper_name), [`THEME_DIR`](#theme_dir), [`WALL_PAL_BASE`](#wall_pal_base), [`WALL_PAL_SIZE`](#wall_pal_size), [`FONT_W`](#font_w), [`TITLE_PAD`](#title_pad), [`TERM_MAX_COLS`](#term_max_cols), [`TERM_MAX_ROWS`](#term_max_rows), [`TASKBAR_LOGO`](#taskbar_logo), [`TASKBAR_START_PAD`](#taskbar_start_pad), [`TASKBAR_START_TEXT`](#taskbar_start_text), [`TASKBAR_PAD`](#taskbar_pad), [`TASKBAR_CLOCK_CH`](#taskbar_clock_ch), [`TASKBAR_VOL_CH`](#taskbar_vol_ch), [`TASKBAR_VOL_STEP`](#taskbar_vol_step), [`TASKBAR_ICON_W`](#taskbar_icon_w), [`TASKBAR_BTN_W`](#taskbar_btn_w), [`TASKBAR_KBD_CH`](#taskbar_kbd_ch), [`TASKBAR_KBD_W`](#taskbar_kbd_w), [`TASKBAR_THEME_CH`](#taskbar_theme_ch), [`TASKBAR_THEME_W`](#taskbar_theme_w), [`TILING_LEFT`](#tiling_left), [`TILING_RIGHT`](#tiling_right), [`TILING_TOP`](#tiling_top), [`TILING_BOTTOM`](#tiling_bottom), [`TILING_TOP_LEFT`](#tiling_top_left), [`TILING_TOP_RIGHT`](#tiling_top_right), [`TILING_BOTTOM_LEFT`](#tiling_bottom_left), [`TILING_BOTTOM_RIGHT`](#tiling_bottom_right), [`SCROLLBAR_W`](#scrollbar_w), [`SCROLLBAR_PAD`](#scrollbar_pad), [`WM_BTN_W`](#wm_btn_w), [`WM_BTN_PAD`](#wm_btn_pad), [`WM_BTN_DOT`](#wm_btn_dot), [`WM_BTN_GLYPH`](#wm_btn_glyph), [`WM_BTN_MIN`](#wm_btn_min), [`WM_BTN_MAX`](#wm_btn_max), [`WM_BTN_CLOSE`](#wm_btn_close), [`SB_MAX_LINES`](#sb_max_lines), [`SB_LINE_MAX`](#sb_line_max), [`WM_FOCUS_GFX`](#wm_focus_gfx)
- **Variables:** [`fb_va`](#fb_va), [`fb_width`](#fb_width), [`fb_height`](#fb_height), [`fb_pitch`](#fb_pitch), [`fb_bpp`](#fb_bpp), [`fb_phys_base`](#fb_phys_base), [`gfx_win_title`](#gfx_win_title), [`gfx_frames_composited`](#gfx_frames_composited), [`gfx_xrgb_bytes`](#gfx_xrgb_bytes), [`nk_win_y`](#nk_win_y), [`term_rows`](#term_rows), [`mouse_state`](#mouse_state), [`fx_melts_completed`](#fx_melts_completed), [`fx_burns_completed`](#fx_burns_completed), [`fx_genies_completed`](#fx_genies_completed), [`vga_fb_active`](#vga_fb_active)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_vga_fb_h__vga_fb_overlay_paint(["vga_fb_overlay_paint"])
    n_progs_doomgeneric_r_main_h__void["r_main.void"]
    n_headers_vga_fb_h__vga_fb_overlay_paint -.-> n_progs_doomgeneric_r_main_h__void
```

## Structs

<a id="mouse_state_t"></a>

### `mouse_state_t`

`struct` | [headers/vga_fb.h:214](../../headers/vga_fb.h#L214)

```c
typedef struct
```

---- Mouse state (updated by IRQ12 handler in sched.c) ----

---

## Functions

<a id="fb_user_bytes"></a>

### `fb_user_bytes`

`function` | [headers/vga_fb.h:31](../../headers/vga_fb.h#L31)

```c
unsigned long fb_user_bytes(void);
```

The 320x200 VGA window sits in the first megabyte, and only its 64 KB may * be shown to ring 3: what follows it is ordinary memory. define FB_LEGACY_END     0x100000UL define FB_LEGACY_BYTES   0x10000UL

**Returns:** `unsigned long`

*Called by:* [`mm_setup_protections`](kernel.mm.paging.c.md#mm_setup_protections), [`pt_clone_user`](kernel.mm.paging.c.md#pt_clone_user), [`pt_free_user`](kernel.mm.paging.c.md#pt_free_user)

---

<a id="vga_fb_set_resolution"></a>

### `vga_fb_set_resolution`

`function` | [headers/vga_fb.h:34](../../headers/vga_fb.h#L34)

```c
int vga_fb_set_resolution(int w, int h);
```

Docstring: Change the mode before the desktop starts.

0, or -1 keeping the firmware's mode when the display cannot be programmed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `int`

*Called by:* [`settings_init`](kernel.settings.c.md#settings_init)

---

<a id="vga_fb_clamp_mode"></a>

### `vga_fb_clamp_mode`

`function` | [headers/vga_fb.h:37](../../headers/vga_fb.h#L37)

```c
void vga_fb_clamp_mode(void);
```

Docstring: Cut the mode to what the kernel view and the terminal grid can hold.

*Called by:* [`mm_setup_protections`](kernel.mm.paging.c.md#mm_setup_protections)

---

<a id="fb_bytes_per_pixel"></a>

### `fb_bytes_per_pixel`

`function` | [headers/vga_fb.h:45](../../headers/vga_fb.h#L45)

```c
int fb_bytes_per_pixel(void);
```

Bytes per framebuffer pixel derived from fb_bpp (1 for 8-bit, 3 for 24, 4 for 32).

**Returns:** `int`

---

<a id="vga_fb_read_rgb"></a>

### `vga_fb_read_rgb`

`function` | [headers/vga_fb.h:49](../../headers/vga_fb.h#L49)

```c
unsigned long vga_fb_read_rgb(int x, int y);
```

Read one desktop pixel as packed 0x00RRGGBB (palette-resolved in 8-bit mode, native in true color).

Backstop for `gfx pixel`/`gfx shot`, which must report colors instead of DAC indices once the DAC is gone.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |

**Returns:** `unsigned long`

---

<a id="vga_fb_set_gfx_palette"></a>

### `vga_fb_set_gfx_palette`

`function` | [headers/vga_fb.h:53](../../headers/vga_fb.h#L53)

```c
void vga_fb_set_gfx_palette(const unsigned char *pal);
```

Store the graphics program's 768-byte palette (SYS_PALETTE).

In 8-bit mode it is also programmed into the DAC; in true color it is only kept so the DOOM/Nuklear blits can expand their indexed back-buffers to RGB.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pal` | `unsigned char *` |  |  |

*Called by:* [`sys_minios_palette`](kernel.syscalls_desktop.c.md#sys_minios_palette)

---

<a id="vga_fb_boot_config"></a>

### `vga_fb_boot_config`

`function` | [headers/vga_fb.h:55](../../headers/vga_fb.h#L55)

```c
void vga_fb_boot_config(void);
```

*Called by:* [`__attribute__`](kernel.c.md#__attribute__)

---

<a id="sys_doom_frame"></a>

### `SYS_DOOM_FRAME`

`function` | [headers/vga_fb.h:59](../../headers/vga_fb.h#L59)

```c
* and calls SYS_DOOM_FRAME (211) to have the kernel composite it onto the * desktop at its native resolution, so the shell window stays visible. */ #define DOOM_W MINIOS_DOOM_W #define DOOM_H MINIOS_D
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `211` |  |  |  |

**Returns:** `* and calls`

---

<a id="sys_nk_frame"></a>

### `SYS_NK_FRAME`

`function` | [headers/vga_fb.h:78](../../headers/vga_fb.h#L78)

```c
* SYS_NK_FRAME (220);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `220` |  |  |  |

**Returns:** `*`

---

<a id="vga_fb_xrgb_want"></a>

### `vga_fb_xrgb_want`

`function` | [headers/vga_fb.h:98](../../headers/vga_fb.h#L98)

```c
unsigned long vga_fb_xrgb_want(void);
```

Docstring: Capacity the surface needs for the live framebuffer mode: width x height x 4 rounded up to a page, capped at the ABI window.

**Returns:** `unsigned long`

---

<a id="vga_fb_blit_xrgb_window"></a>

### `vga_fb_blit_xrgb_window`

`function` | [headers/vga_fb.h:101](../../headers/vga_fb.h#L101)

```c
int vga_fb_blit_xrgb_window(long w, long h);
```

Docstring: Present a w x h XRGB frame.

Returns 1 when composited, 0 when the size is degenerate or larger than the backed surface.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `long` |  |  |
| `h` | `long` |  |  |

**Returns:** `int`

*Called by:* [`DOOM_FRAME`](kernel.syscalls_desktop.c.md#doom_frame)

---

<a id="vga_fb_gfx_area"></a>

### `vga_fb_gfx_area`

`function` | [headers/vga_fb.h:104](../../headers/vga_fb.h#L104)

```c
void vga_fb_gfx_area(int *w, int *h);
```

Docstring: Content area the WM gives the graphics window: the tiled cell or the whole display, 0 x 0 while floating (the app chooses).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int *` |  |  |
| `h` | `int *` |  |  |

*Called by:* [`DOOM_FRAME`](kernel.syscalls_desktop.c.md#doom_frame)

---

<a id="vga_fb_blit_nk_window"></a>

### `vga_fb_blit_nk_window`

`function` | [headers/vga_fb.h:117](../../headers/vga_fb.h#L117)

```c
void vga_fb_blit_nk_window(void);
```

*Called by:* [`DOOM_FRAME`](kernel.syscalls_desktop.c.md#doom_frame), [`sys_minios_nk_frame`](kernel.syscalls_desktop.c.md#sys_minios_nk_frame)

---

<a id="vga_fb_blit_nk_rgb_window"></a>

### `vga_fb_blit_nk_rgb_window`

`function` | [headers/vga_fb.h:118](../../headers/vga_fb.h#L118)

```c
void vga_fb_blit_nk_rgb_window(void);
```

*Called by:* [`DOOM_FRAME`](kernel.syscalls_desktop.c.md#doom_frame)

---

<a id="below"></a>

### `below`

`function` | [headers/vga_fb.h:141](../../headers/vga_fb.h#L141)

```c
* file below (800x600 RGB PNG on the ramdisk, produced by * tools/gen_desktop_pngs.py) is decoded once per boot via stbi_load_file, * stretched to the framebuffer and mapped to a fixed 6x6x6 websafe c
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ramdisk` | `800x600 RGB PNG on the` |  |  |
| `py` | `produced by * tools/gen_desktop_pngs.` |  |  |

**Returns:** `* file`

---

<a id="vga_fb_init"></a>

### `vga_fb_init`

`function` | [headers/vga_fb.h:232](../../headers/vga_fb.h#L232)

```c
void vga_fb_init(void);
```

---- Public API ----

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main), [`__attribute__`](kernel.c.md#__attribute__)

---

<a id="vga_fb_term_ring_init"></a>

### `vga_fb_term_ring_init`

`function` | [headers/vga_fb.h:237](../../headers/vga_fb.h#L237)

```c
void vga_fb_term_ring_init(void);
```

Feed one completed console line into the terminal history (the text-mode console has no other history) and page that history by one screen (dir -1 up, +1 down).

The page keys drive the paging when the framebuffer terminal is up.

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main), [`__attribute__`](kernel.c.md#__attribute__)

---

<a id="vga_fb_term_feed"></a>

### `vga_fb_term_feed`

`function` | [headers/vga_fb.h:238](../../headers/vga_fb.h#L238)

```c
void vga_fb_term_feed(const char *line, int len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `len` | `int` |  |  |

---

<a id="vga_fb_history_page"></a>

### `vga_fb_history_page`

`function` | [headers/vga_fb.h:239](../../headers/vga_fb.h#L239)

```c
void vga_fb_history_page(int dir);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `int` |  |  |

*Called by:* [`console_history_page`](kernel.console_in.c.md#console_history_page)

---

<a id="vga_fb_clear"></a>

### `vga_fb_clear`

`function` | [headers/vga_fb.h:240](../../headers/vga_fb.h#L240)

```c
void vga_fb_clear(void);
```

---

<a id="vga_fb_pixel"></a>

### `vga_fb_pixel`

`function` | [headers/vga_fb.h:241](../../headers/vga_fb.h#L241)

```c
void vga_fb_pixel(int x, int y, uint8_t color);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `color` | `uint8_t` |  |  |

---

<a id="vga_fb_rect"></a>

### `vga_fb_rect`

`function` | [headers/vga_fb.h:242](../../headers/vga_fb.h#L242)

```c
void vga_fb_rect(int x, int y, int w, int h, uint8_t color);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `color` | `uint8_t` |  |  |

---

<a id="vga_fb_pixel_rgb"></a>

### `vga_fb_pixel_rgb`

`function` | [headers/vga_fb.h:244](../../headers/vga_fb.h#L244)

```c
void vga_fb_pixel_rgb(int x, int y, uint8_t r, uint8_t g, uint8_t b);
```

Direct RGB primitives: full depth in 32/24-bit, quantized in 8-bit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `r` | `uint8_t` |  |  |
| `g` | `uint8_t` |  |  |
| `b` | `uint8_t` |  |  |

---

<a id="vga_fb_rect_rgb"></a>

### `vga_fb_rect_rgb`

`function` | [headers/vga_fb.h:245](../../headers/vga_fb.h#L245)

```c
void vga_fb_rect_rgb(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `r` | `uint8_t` |  |  |
| `g` | `uint8_t` |  |  |
| `b` | `uint8_t` |  |  |

---

<a id="vga_fb_char"></a>

### `vga_fb_char`

`function` | [headers/vga_fb.h:246](../../headers/vga_fb.h#L246)

```c
void vga_fb_char(int col, int row, char c, uint8_t fg, uint8_t bg);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `col` | `int` |  |  |
| `row` | `int` |  |  |
| `c` | `char` |  |  |
| `fg` | `uint8_t` |  |  |
| `bg` | `uint8_t` |  |  |

---

<a id="vga_fb_str"></a>

### `vga_fb_str`

`function` | [headers/vga_fb.h:247](../../headers/vga_fb.h#L247)

```c
void vga_fb_str(int col, int row, const char *s, uint8_t fg, uint8_t bg);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `col` | `int` |  |  |
| `row` | `int` |  |  |
| `s` | `char *` |  |  |
| `fg` | `uint8_t` |  |  |
| `bg` | `uint8_t` |  |  |

---

<a id="vga_fb_putc_term"></a>

### `vga_fb_putc_term`

`function` | [headers/vga_fb.h:248](../../headers/vga_fb.h#L248)

```c
void vga_fb_putc_term(char c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

*Called by:* [`vga_putc`](kernel.console.c.md#vga_putc), [`line`](kernel.vga_fb.c.md#line), [`vga_fb_puts_term`](kernel.vga_fb.c.md#vga_fb_puts_term)

---

<a id="painted"></a>

### `painted`

`function` | [headers/vga_fb.h:250](../../headers/vga_fb.h#L250)

```c
* waiting to be painted (now 0: and it is time to). flush: paint it. Outside * vga_fb.c use console_flush, which takes the console lock. */ int vga_fb_term_stale(int now);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `to` | `now 0: and it is time` |  |  |

**Returns:** `* waiting to be`

---

<a id="vga_fb_term_flush"></a>

### `vga_fb_term_flush`

`function` | [headers/vga_fb.h:253](../../headers/vga_fb.h#L253)

```c
void vga_fb_term_flush(void);
```

*Called by:* [`console_flush`](kernel.console.c.md#console_flush), [`panic_screen`](kernel.panic.c.md#panic_screen)

---

<a id="vga_fb_puts_term"></a>

### `vga_fb_puts_term`

`function` | [headers/vga_fb.h:254](../../headers/vga_fb.h#L254)

```c
void vga_fb_puts_term(const char *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

---

<a id="term_clear"></a>

### `term_clear`

`function` | [headers/vga_fb.h:255](../../headers/vga_fb.h#L255)

```c
void term_clear(void);
```

*Called by:* [`shell_exec_builtin`](kernel.shell.c.md#shell_exec_builtin), [`view`](kernel.syscalls_desktop.c.md#view), [`buffer`](kernel.vga_fb.c.md#buffer)

---

<a id="vga_fb_text_cursor"></a>

### `vga_fb_text_cursor`

`function` | [headers/vga_fb.h:256](../../headers/vga_fb.h#L256)

```c
void vga_fb_text_cursor(int col);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `col` | `int` |  |  |

*Called by:* [`shell_focus_restore`](kernel.shell.c.md#shell_focus_restore)

---

<a id="vga_fb_hide_text_cursor"></a>

### `vga_fb_hide_text_cursor`

`function` | [headers/vga_fb.h:257](../../headers/vga_fb.h#L257)

```c
void vga_fb_hide_text_cursor(void);
```

---

<a id="fb_read_packed"></a>

### `fb_read_packed`

`function` | [headers/vga_fb.h:260](../../headers/vga_fb.h#L260)

```c
unsigned long fb_read_packed(int x, int y);
```

Packed-pixel primitives (0x00RRGGBB): the cursor layer draws through these so it never touches raw framebuffer memory itself.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |

**Returns:** `unsigned long`

---

<a id="fb_write_packed"></a>

### `fb_write_packed`

`function` | [headers/vga_fb.h:261](../../headers/vga_fb.h#L261)

```c
void fb_write_packed(int x, int y, unsigned long rgb);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `rgb` | `unsigned long` |  |  |

*Called by:* [`once`](kernel.vga_fx.c.md#once)

---

<a id="vga_fb_draw_desktop"></a>

### `vga_fb_draw_desktop`

`function` | [headers/vga_fb.h:262](../../headers/vga_fb.h#L262)

```c
void vga_fb_draw_desktop(void);
```

*Called by:* [`ETREL_CHILD_STACK_SZ`](kernel.exec.c.md#etrel_child_stack_sz), [`k_run_rel`](kernel.exec.c.md#k_run_rel), [`startmenu_close`](kernel.startmenu.c.md#startmenu_close), [`startmenu_toggle`](kernel.startmenu.c.md#startmenu_toggle)

---

<a id="vga_fb_toggle_fullscreen"></a>

### `vga_fb_toggle_fullscreen`

`function` | [headers/vga_fb.h:263](../../headers/vga_fb.h#L263)

```c
void vga_fb_toggle_fullscreen(void);
```

*Called by:* [`key`](drivers.kbd.c.md#key)

---

<a id="vga_fb_move_terminal"></a>

### `vga_fb_move_terminal`

`function` | [headers/vga_fb.h:264](../../headers/vga_fb.h#L264)

```c
void vga_fb_move_terminal(int dx, int dy);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dx` | `int` |  |  |
| `dy` | `int` |  |  |

*Called by:* [`key`](drivers.kbd.c.md#key)

---

<a id="vga_fb_snap_window"></a>

### `vga_fb_snap_window`

`function` | [headers/vga_fb.h:265](../../headers/vga_fb.h#L265)

```c
void vga_fb_snap_window(int zone);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `zone` | `int` |  |  |

---

<a id="vga_fb_resize"></a>

### `vga_fb_resize`

`function` | [headers/vga_fb.h:266](../../headers/vga_fb.h#L266)

```c
void vga_fb_resize(int dcols, int drows);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dcols` | `int` |  |  |
| `drows` | `int` |  |  |

---

<a id="vga_fb_reset_default"></a>

### `vga_fb_reset_default`

`function` | [headers/vga_fb.h:267](../../headers/vga_fb.h#L267)

```c
void vga_fb_reset_default(void);
```

---

<a id="vga_fb_toggle_minimize"></a>

### `vga_fb_toggle_minimize`

`function` | [headers/vga_fb.h:268](../../headers/vga_fb.h#L268)

```c
void vga_fb_toggle_minimize(void);
```

---

<a id="vga_fb_is_minimized"></a>

### `vga_fb_is_minimized`

`function` | [headers/vga_fb.h:269](../../headers/vga_fb.h#L269)

```c
int vga_fb_is_minimized(void);
```

**Returns:** `int`

---

<a id="vga_fb_is_fullscreen"></a>

### `vga_fb_is_fullscreen`

`function` | [headers/vga_fb.h:270](../../headers/vga_fb.h#L270)

```c
int vga_fb_is_fullscreen(void);
```

**Returns:** `int`

---

<a id="vga_fb_gfx_set_fullscreen"></a>

### `vga_fb_gfx_set_fullscreen`

`function` | [headers/vga_fb.h:278](../../headers/vga_fb.h#L278)

```c
int vga_fb_gfx_set_fullscreen(int on);
```

Graphics window view (headers/wm_gfxview.h owns the math).

Fullscreen scales the app to the whole display with the aspect kept and takes the keyboard; hidden minimizes it to its taskbar button while it keeps running. Both glide between frames and return -1 without a program. The origin is the content top-left an app subtracts from SYS_MOUSE coordinates, and map_mouse converts a desktop pointer into the app's back-buffer space when its view is scaled (1:1 views pass through).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

**Returns:** `int`

*Called by:* [`sys_minios_gfx_zoom`](kernel.syscalls_desktop.c.md#sys_minios_gfx_zoom), [`from`](kernel.vga_fb.c.md#from), [`taskbar`](kernel.vga_fb.c.md#taskbar), [`vga_fb_toggle_fullscreen`](kernel.vga_fb.c.md#vga_fb_toggle_fullscreen)

---

<a id="vga_fb_gfx_set_hidden"></a>

### `vga_fb_gfx_set_hidden`

`function` | [headers/vga_fb.h:279](../../headers/vga_fb.h#L279)

```c
int vga_fb_gfx_set_hidden(int hide);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hide` | `int` |  |  |

**Returns:** `int`

---

<a id="vga_fb_gfx_view_name"></a>

### `vga_fb_gfx_view_name`

`function` `const` | [headers/vga_fb.h:280](../../headers/vga_fb.h#L280)

```c
const char *vga_fb_gfx_view_name(void);
```

**Returns:** `char *`

---

<a id="vga_fb_gfx_origin"></a>

### `vga_fb_gfx_origin`

`function` | [headers/vga_fb.h:281](../../headers/vga_fb.h#L281)

```c
void vga_fb_gfx_origin(int *x, int *y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int *` |  |  |
| `y` | `int *` |  |  |

*Called by:* [`DOOM_FRAME`](kernel.syscalls_desktop.c.md#doom_frame), [`sys_minios_nk_frame`](kernel.syscalls_desktop.c.md#sys_minios_nk_frame)

---

<a id="vga_fb_gfx_map_mouse"></a>

### `vga_fb_gfx_map_mouse`

`function` | [headers/vga_fb.h:282](../../headers/vga_fb.h#L282)

```c
void vga_fb_gfx_map_mouse(int *x, int *y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int *` |  |  |
| `y` | `int *` |  |  |

*Called by:* [`sys_minios_mouse`](kernel.syscalls_desktop.c.md#sys_minios_mouse)

---

<a id="fb_write_row_packed"></a>

### `fb_write_row_packed`

`function` | [headers/vga_fb.h:284](../../headers/vga_fb.h#L284)

```c
void fb_write_row_packed(int x, int y, const unsigned int *src, int n);
```

Row fast paths of the packed-pixel primitives (clipped once per row).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `src` | `unsigned int *` |  |  |
| `n` | `int` |  |  |

*Called by:* [`vga_fx_restore_rect`](kernel.vga_fx.c.md#vga_fx_restore_rect)

---

<a id="fb_read_row_packed"></a>

### `fb_read_row_packed`

`function` | [headers/vga_fb.h:285](../../headers/vga_fb.h#L285)

```c
void fb_read_row_packed(int x, int y, unsigned int *dst, int n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `dst` | `unsigned int *` |  |  |
| `n` | `int` |  |  |

*Called by:* [`vga_fx_snap_rect`](kernel.vga_fx.c.md#vga_fx_snap_rect)

---

<a id="vga_fb_close_active"></a>

### `vga_fb_close_active`

`function` | [headers/vga_fb.h:286](../../headers/vga_fb.h#L286)

```c
int vga_fb_close_active(void);
```

**Returns:** `int`

---

<a id="vga_fb_focus_next"></a>

### `vga_fb_focus_next`

`function` | [headers/vga_fb.h:290](../../headers/vga_fb.h#L290)

```c
void vga_fb_focus_next(void);
```

Multi-window manager: Alt-Tab focus cycle, Super-Tab tiling, second * terminal.

Focus ids 0/1 = terminals, 2 = graphics window. define WM_FOCUS_GFX 2

---

<a id="vga_fb_focus_id"></a>

### `vga_fb_focus_id`

`function` | [headers/vga_fb.h:291](../../headers/vga_fb.h#L291)

```c
int vga_fb_focus_id(int id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |

**Returns:** `int`

---

<a id="vga_fb_focus_get"></a>

### `vga_fb_focus_get`

`function` | [headers/vga_fb.h:292](../../headers/vga_fb.h#L292)

```c
int vga_fb_focus_get(void);
```

**Returns:** `int`

---

<a id="vga_fb_focus_event"></a>

### `vga_fb_focus_event`

`function` `const` | [headers/vga_fb.h:295](../../headers/vga_fb.h#L295)

```c
const wm_notify_event_t *vga_fb_focus_event(void);
```

Focus event bus (wm_notify.h): last move for serial-observable state, plus programmatic reporting for focus moves owned by other units.

**Returns:** `wm_notify_event_t *`

---

<a id="vga_fb_focus_report"></a>

### `vga_fb_focus_report`

`function` | [headers/vga_fb.h:296](../../headers/vga_fb.h#L296)

```c
void vga_fb_focus_report(int before, int source);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `before` | `int` |  |  |
| `source` | `int` |  |  |

---

<a id="vga_fb_theme_name"></a>

### `vga_fb_theme_name`

`function` | [headers/vga_fb.h:297](../../headers/vga_fb.h#L297)

```c
int vga_fb_theme_name(char *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`settings_get`](kernel.settings.c.md#settings_get)

---

<a id="vga_fb_ps2_owner"></a>

### `vga_fb_ps2_owner`

`function` | [headers/vga_fb.h:303](../../headers/vga_fb.h#L303)

```c
int vga_fb_ps2_owner(int pid);
```

PS/2 ownership for pid: 1 when pid may consume the keyboard port.

One keyboard feeds every window, so the focused window owns it: a background gfx job reads only while the gfx window is focused, the shell only while a terminal is. A legacy foreground program owns everything (its shell is blocked, so there is nobody to steal from). Serial stays shell-only.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`kbd_read`](drivers.kbd.c.md#kbd_read), [`sys_minios_getc_raw`](kernel.syscalls_desktop.c.md#sys_minios_getc_raw), [`sys_minios_kbd`](kernel.syscalls_desktop.c.md#sys_minios_kbd), [`sys_minios_mouse`](kernel.syscalls_desktop.c.md#sys_minios_mouse)

---

<a id="vga_fb_nterms_get"></a>

### `vga_fb_nterms_get`

`function` | [headers/vga_fb.h:304](../../headers/vga_fb.h#L304)

```c
int vga_fb_nterms_get(void);
```

**Returns:** `int`

---

<a id="vga_fb_term_split"></a>

### `vga_fb_term_split`

`function` | [headers/vga_fb.h:305](../../headers/vga_fb.h#L305)

```c
int vga_fb_term_split(void);
```

**Returns:** `int`

*Called by:* [`content`](kernel.vga_fb.c.md#content)

---

<a id="vga_fb_term_close_focused"></a>

### `vga_fb_term_close_focused`

`function` | [headers/vga_fb.h:306](../../headers/vga_fb.h#L306)

```c
int vga_fb_term_close_focused(void);
```

**Returns:** `int`

---

<a id="vga_fb_tile_all"></a>

### `vga_fb_tile_all`

`function` | [headers/vga_fb.h:307](../../headers/vga_fb.h#L307)

```c
void vga_fb_tile_all(void);
```

*Called by:* [`alone`](kernel.vga_fb.c.md#alone), [`content`](kernel.vga_fb.c.md#content), [`vga_fb_layout_cycle`](kernel.vga_fb.c.md#vga_fb_layout_cycle)

---

<a id="vga_fb_layout_set"></a>

### `vga_fb_layout_set`

`function` | [headers/vga_fb.h:308](../../headers/vga_fb.h#L308)

```c
int vga_fb_layout_set(int mode);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mode` | `int` |  |  |

**Returns:** `int`

---

<a id="vga_fb_layout_cycle"></a>

### `vga_fb_layout_cycle`

`function` | [headers/vga_fb.h:309](../../headers/vga_fb.h#L309)

```c
void vga_fb_layout_cycle(void);
```

---

<a id="vga_fb_layout_get"></a>

### `vga_fb_layout_get`

`function` | [headers/vga_fb.h:310](../../headers/vga_fb.h#L310)

```c
int vga_fb_layout_get(void);
```

**Returns:** `int`

---

<a id="vga_fb_layout_name"></a>

### `vga_fb_layout_name`

`function` `const` | [headers/vga_fb.h:311](../../headers/vga_fb.h#L311)

```c
const char *vga_fb_layout_name(void);
```

**Returns:** `char *`

---

<a id="vga_fb_list_windows"></a>

### `vga_fb_list_windows`

`function` | [headers/vga_fb.h:312](../../headers/vga_fb.h#L312)

```c
void vga_fb_list_windows(void);
```

---

<a id="wm_close_pending"></a>

### `wm_close_pending`

`function` | [headers/vga_fb.h:313](../../headers/vga_fb.h#L313)

```c
int wm_close_pending(void);
```

**Returns:** `int`

*Called by:* [`arm64_task_wait`](arch.arm64.task.c.md#arm64_task_wait)

---

<a id="wm_clear_close"></a>

### `wm_clear_close`

`function` | [headers/vga_fb.h:314](../../headers/vga_fb.h#L314)

```c
void wm_clear_close(void);
```

*Called by:* [`arm64_task_wait`](arch.arm64.task.c.md#arm64_task_wait)

---

<a id="wm_gfx_mode_active"></a>

### `wm_gfx_mode_active`

`function` | [headers/vga_fb.h:315](../../headers/vga_fb.h#L315)

```c
int wm_gfx_mode_active(void);
```

**Returns:** `int`

---

<a id="vga_fb_mouse_tick"></a>

### `vga_fb_mouse_tick`

`function` | [headers/vga_fb.h:316](../../headers/vga_fb.h#L316)

```c
void vga_fb_mouse_tick(void);
```

---

<a id="vga_fb_wait_tick"></a>

### `vga_fb_wait_tick`

`function` | [headers/vga_fb.h:320](../../headers/vga_fb.h#L320)

```c
void vga_fb_wait_tick(void);
```

Desktop tick for a kernel wait loop (foreground process wait, mrun): runs vga_fb_mouse_tick at DESKTOP_TICK_INTERVAL unless the exec frame's timer ISR already owns it.

*Called by:* [`arm64_task_wait`](arch.arm64.task.c.md#arm64_task_wait)

---

<a id="vga_fb_poll_tick"></a>

### `vga_fb_poll_tick`

`function` | [headers/vga_fb.h:323](../../headers/vga_fb.h#L323)

```c
void vga_fb_poll_tick(void);
```

The same whoever owns the desktop, for a port whose timer interrupt does not run it.

*Called by:* [`arm64_desktop_turn`](arch.arm64.task.c.md#arm64_desktop_turn)

---

<a id="vga_fb_mouse_init"></a>

### `vga_fb_mouse_init`

`function` | [headers/vga_fb.h:324](../../headers/vga_fb.h#L324)

```c
void vga_fb_mouse_init(void);
```

---

<a id="dock_bounce_counts"></a>

### `dock_bounce_counts`

`function` | [headers/vga_fb.h:327](../../headers/vga_fb.h#L327)

```c
void dock_bounce_counts(unsigned long *kicks, unsigned long *paints);
```

Dock click bounce (Mac style): arm count and strip repaints while live, for the serial-observable proof (`wm state` reports both).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kicks` | `unsigned long *` |  |  |
| `paints` | `unsigned long *` |  |  |

---

<a id="dock_click_count"></a>

### `dock_click_count`

`function` | [headers/vga_fb.h:328](../../headers/vga_fb.h#L328)

```c
void dock_click_count(unsigned long *edges);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `edges` | `unsigned long *` |  |  |

---

<a id="dock_pending_active"></a>

### `dock_pending_active`

`function` | [headers/vga_fb.h:329](../../headers/vga_fb.h#L329)

```c
int dock_pending_active(void);
```

**Returns:** `int`

---

<a id="dock_mag_counts"></a>

### `dock_mag_counts`

`function` | [headers/vga_fb.h:332](../../headers/vga_fb.h#L332)

```c
void dock_mag_counts(int *level, unsigned long *paints);
```

Fluid dock magnification (headers/wm_dock.h): live bell level (0..WM_DOCK_LEVEL_ONE) and the strip repaints that drew a swollen icon.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `level` | `int *` |  |  |
| `paints` | `unsigned long *` |  |  |

---

<a id="chrome_blur_counts"></a>

### `chrome_blur_counts`

`function` | [headers/vga_fb.h:335](../../headers/vga_fb.h#L335)

```c
void chrome_blur_counts(int *active, unsigned long *panels);
```

Frosted glass (headers/wm_blur.h): whether translucent panels blur their backdrop right now and how many have since boot.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `active` | `int *` |  |  |
| `panels` | `unsigned long *` |  |  |

---

<a id="pixels"></a>

### `pixels`

`function` | [headers/vga_fb.h:339](../../headers/vga_fb.h#L339)

```c
* are heap buffers of packed pixels (fb_read_packed order), 0 on OOM or a * degenerate rect. A disabled effect or a failed snapshot leaves the new * frame in place, so every entry fails closed to a pl
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `order` | `fb_read_packed` |  |  |

**Returns:** `* are heap buffers of packed`

*Called by:* [`ICON_PAL_SIZE`](headers.desktop_shortcuts.h.md#icon_pal_size)

---

<a id="vga_fx_enabled"></a>

### `vga_fx_enabled`

`function` | [headers/vga_fb.h:343](../../headers/vga_fb.h#L343)

```c
int vga_fx_enabled(void);
```

**Returns:** `int`

*Called by:* [`chrome_blur_counts`](kernel.vga_fb.c.md#chrome_blur_counts), [`first`](kernel.vga_fb.c.md#first), [`vga_fb_draw_desktop`](kernel.vga_fb.c.md#vga_fb_draw_desktop)

---

<a id="vga_fx_snap_rect"></a>

### `vga_fx_snap_rect`

`function` | [headers/vga_fb.h:344](../../headers/vga_fb.h#L344)

```c
unsigned int *vga_fx_snap_rect(int x, int y, int w, int h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `unsigned int *`

*Called by:* [`first`](kernel.vga_fb.c.md#first), [`vga_fb_draw_desktop`](kernel.vga_fb.c.md#vga_fb_draw_desktop)

---

<a id="vga_fx_restore_rect"></a>

### `vga_fx_restore_rect`

`function` | [headers/vga_fb.h:345](../../headers/vga_fb.h#L345)

```c
void vga_fx_restore_rect(int x, int y, int w, int h, const unsigned int *buf);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `buf` | `unsigned int *` |  |  |

*Called by:* [`vga_fb_draw_desktop`](kernel.vga_fb.c.md#vga_fb_draw_desktop)

---

<a id="vga_fx_free"></a>

### `vga_fx_free`

`function` | [headers/vga_fb.h:346](../../headers/vga_fb.h#L346)

```c
void vga_fx_free(unsigned int *buf);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `unsigned int *` |  |  |

*Called by:* [`vga_fb_draw_desktop`](kernel.vga_fb.c.md#vga_fb_draw_desktop)

---

<a id="vga_fx_melt_rect"></a>

### `vga_fx_melt_rect`

`function` | [headers/vga_fb.h:347](../../headers/vga_fb.h#L347)

```c
void vga_fx_melt_rect(int x, int y, int w, int h, const unsigned int *oldb, const unsigned int *newb);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `oldb` | `unsigned int *` |  |  |
| `newb` | `unsigned int *` |  |  |

*Called by:* [`vga_fb_draw_desktop`](kernel.vga_fb.c.md#vga_fb_draw_desktop)

---

<a id="vga_fx_melt_from_black"></a>

### `vga_fx_melt_from_black`

`function` | [headers/vga_fb.h:349](../../headers/vga_fb.h#L349)

```c
void vga_fx_melt_from_black(int x, int y, int w, int h, const unsigned int *newb);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `newb` | `unsigned int *` |  |  |

---

<a id="vga_fx_burn_rect"></a>

### `vga_fx_burn_rect`

`function` | [headers/vga_fb.h:350](../../headers/vga_fb.h#L350)

```c
void vga_fx_burn_rect(int x, int y, int w, int h, const unsigned int *oldb, const unsigned int *newb, int stride);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `oldb` | `unsigned int *` |  |  |
| `newb` | `unsigned int *` |  |  |
| `stride` | `int` |  |  |

*Called by:* [`vga_fb_draw_desktop`](kernel.vga_fb.c.md#vga_fb_draw_desktop)

---

<a id="vga_fx_genie_rect"></a>

### `vga_fx_genie_rect`

`function` | [headers/vga_fb.h:352](../../headers/vga_fb.h#L352)

```c
void vga_fx_genie_rect(int wx, int wy, int ww, int wh, int tx, int ty, const unsigned int *bgb, const unsigned int *winb, int reverse);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wx` | `int` |  |  |
| `wy` | `int` |  |  |
| `ww` | `int` |  |  |
| `wh` | `int` |  |  |
| `tx` | `int` |  |  |
| `ty` | `int` |  |  |
| `bgb` | `unsigned int *` |  |  |
| `winb` | `unsigned int *` |  |  |
| `reverse` | `int` |  |  |

---

<a id="vga_fb_set_gfx_mode"></a>

### `vga_fb_set_gfx_mode`

`function` | [headers/vga_fb.h:366](../../headers/vga_fb.h#L366)

```c
void vga_fb_set_gfx_mode(int on);
```

Graphics-mode pointer.

SYS_VGA_MODE toggles vga_fb_set_gfx_mode; while a ring-3 graphics program owns the display the kernel idle loop (and with it vga_fb_mouse_tick) never runs, so the frame-composite functions restore the previous frame's pointer before the blit and redraw it after, keeping the desktop pointer visible over the whole display without leaving trails.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

*Called by:* [`arm64_graphics_release`](arch.arm64.task.c.md#arm64_graphics_release), [`ETREL_CHILD_STACK_SZ`](kernel.exec.c.md#etrel_child_stack_sz), [`k_run_rel`](kernel.exec.c.md#k_run_rel), [`sys_minios_vga_mode`](kernel.syscalls_desktop.c.md#sys_minios_vga_mode)

---

<a id="vga_fb_glyph"></a>

### `vga_fb_glyph`

`function` `const` | [headers/vga_fb.h:371](../../headers/vga_fb.h#L371)

```c
const unsigned char *vga_fb_glyph(unsigned long cp);
```

Docstring: 8-row bitmap glyph of a code point (never null).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cp` | `unsigned long` |  |  |

**Returns:** `unsigned char *`

---

<a id="vga_fb_icon"></a>

### `vga_fb_icon`

`function` `const` | [headers/vga_fb.h:374](../../headers/vga_fb.h#L374)

```c
const unsigned char *vga_fb_icon(const char *path);
```

Docstring: Decode an image into a heap 32x32 RGBA icon, null when it is missing or undecodable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |

**Returns:** `unsigned char *`

*Called by:* [`startmenu_init`](kernel.startmenu.c.md#startmenu_init)

---

<a id="vga_fb_overlay_paint"></a>

### `vga_fb_overlay_paint`

`function` | [headers/vga_fb.h:377](../../headers/vga_fb.h#L377)

```c
void vga_fb_overlay_paint(int x, int y, int w, int h, void (*paint)(void));
```

Docstring: Repaint one rect off screen through paint() and present it in one copy, keeping the pointer's saved background honest.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `void` | `void (*paint)( )` |  |  |

*Calls:* [`void`](progs.doomgeneric.r_main.h.md#void)

---

<a id="vga_fb_dock_shown"></a>

### `vga_fb_dock_shown`

`function` | [headers/vga_fb.h:382](../../headers/vga_fb.h#L382)

```c
int vga_fb_dock_shown(void);
```

Docstring: Settings hooks: dock visibility, wallpaper file under WALLPAPER_DIR and theme under THEME_DIR.

The setters return 0, or -1 leaving the previous choice when the file is missing or undecodable.

**Returns:** `int`

---

<a id="vga_fb_dock_show"></a>

### `vga_fb_dock_show`

`function` | [headers/vga_fb.h:383](../../headers/vga_fb.h#L383)

```c
void vga_fb_dock_show(int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="vga_fb_card_shown"></a>

### `vga_fb_card_shown`

`function` | [headers/vga_fb.h:386](../../headers/vga_fb.h#L386)

```c
int vga_fb_card_shown(void);
```

Docstring: The profile card, the terminal text colour (by its place in the terminal_color setting), whether it uses the small font, and the size terminals open with.

**Returns:** `int`

---

<a id="vga_fb_card_show"></a>

### `vga_fb_card_show`

`function` | [headers/vga_fb.h:387](../../headers/vga_fb.h#L387)

```c
void vga_fb_card_show(int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="vga_fb_term_color_get"></a>

### `vga_fb_term_color_get`

`function` | [headers/vga_fb.h:388](../../headers/vga_fb.h#L388)

```c
int vga_fb_term_color_get(void);
```

**Returns:** `int`

---

<a id="vga_fb_term_color"></a>

### `vga_fb_term_color`

`function` | [headers/vga_fb.h:389](../../headers/vga_fb.h#L389)

```c
void vga_fb_term_color(int choice);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `choice` | `int` |  |  |

---

<a id="vga_fb_term_default"></a>

### `vga_fb_term_default`

`function` | [headers/vga_fb.h:390](../../headers/vga_fb.h#L390)

```c
void vga_fb_term_default(int cols, int rows);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cols` | `int` |  |  |
| `rows` | `int` |  |  |

---

<a id="vga_fb_term_font_get"></a>

### `vga_fb_term_font_get`

`function` | [headers/vga_fb.h:391](../../headers/vga_fb.h#L391)

```c
int vga_fb_term_font_get(void);
```

**Returns:** `int`

---

<a id="vga_fb_term_font"></a>

### `vga_fb_term_font`

`function` | [headers/vga_fb.h:392](../../headers/vga_fb.h#L392)

```c
void vga_fb_term_font(int small);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `small` | `int` |  |  |

---

<a id="vga_fb_wallpaper_name"></a>

### `vga_fb_wallpaper_name`

`function` `const` | [headers/vga_fb.h:393](../../headers/vga_fb.h#L393)

```c
const char *vga_fb_wallpaper_name(void);
```

**Returns:** `char *`

*Called by:* [`settings_get`](kernel.settings.c.md#settings_get)

---

<a id="vga_fb_wallpaper_set"></a>

### `vga_fb_wallpaper_set`

`function` | [headers/vga_fb.h:394](../../headers/vga_fb.h#L394)

```c
int vga_fb_wallpaper_set(const char *name);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`settings_set`](kernel.settings.c.md#settings_set)

---

<a id="vga_fb_theme_set"></a>

### `vga_fb_theme_set`

`function` | [headers/vga_fb.h:395](../../headers/vga_fb.h#L395)

```c
int vga_fb_theme_set(const char *name);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`settings_set`](kernel.settings.c.md#settings_set)

---

## Macros

<a id="fb_addr"></a>

### `FB_ADDR`

`macro` | [headers/vga_fb.h:23](../../headers/vga_fb.h#L23)

```c
#define FB_ADDR
```

---

<a id="fb_user_max_bytes"></a>

### `FB_USER_MAX_BYTES`

`macro` | [headers/vga_fb.h:26](../../headers/vga_fb.h#L26)

```c
#define FB_USER_MAX_BYTES
```

Ring 3 sees at most this much of the framebuffer, from its first row, at MINIOS_FB_ADDR; the kernel's own view (fb_va) covers all of it.

---

<a id="fb_legacy_end"></a>

### `FB_LEGACY_END`

`macro` | [headers/vga_fb.h:29](../../headers/vga_fb.h#L29)

```c
#define FB_LEGACY_END
```

The 320x200 VGA window sits in the first megabyte, and only its 64 KB may be shown to ring 3: what follows it is ordinary memory.

---

<a id="fb_legacy_bytes"></a>

### `FB_LEGACY_BYTES`

`macro` | [headers/vga_fb.h:30](../../headers/vga_fb.h#L30)

```c
#define FB_LEGACY_BYTES
```

---

<a id="doom_w"></a>

### `DOOM_W`

`macro` | [headers/vga_fb.h:61](../../headers/vga_fb.h#L61)

```c
#define DOOM_W
```

Graphics-window compositing.

A ring-3 program (DOOM) renders into a kernel-backed back-buffer mapped into the user window at DOOM_BACKBUF_ADDR and calls SYS_DOOM_FRAME (211) to have the kernel composite it onto the desktop at its native resolution, so the shell window stays visible.

---

<a id="doom_backbuf_addr"></a>

### `DOOM_BACKBUF_ADDR`

`macro` | [headers/vga_fb.h:63](../../headers/vga_fb.h#L63)

```c
#define DOOM_BACKBUF_ADDR
```

---

<a id="gfx_title_default"></a>

### `GFX_TITLE_DEFAULT`

`macro` | [headers/vga_fb.h:67](../../headers/vga_fb.h#L67)

```c
#define GFX_TITLE_DEFAULT
```

Docstring: Default graphics window title before SYS_GFX_SET_TITLE.

---

<a id="nk_w"></a>

### `NK_W`

`macro` | [headers/vga_fb.h:82](../../headers/vga_fb.h#L82)

```c
#define NK_W
```

Nuklear UI back-buffer.

A ring-3 program (the node editor) renders a UI into a kernel-heap back-buffer mapped into the user window and calls SYS_NK_FRAME (220); the kernel composites it as a titled window on the desktop exactly like the DOOM window, so the shell stays visible. It sits in the reserved tail with the framebuffer, above DOOM_BACKBUF_ADDR (the brk cap), so neither a growing heap nor the mmap zone can ever reach it.

---

<a id="nk_backbuf_addr"></a>

### `NK_BACKBUF_ADDR`

`macro` | [headers/vga_fb.h:84](../../headers/vga_fb.h#L84)

```c
#define NK_BACKBUF_ADDR
```

---

<a id="nk_rgb_addr"></a>

### `NK_RGB_ADDR`

`macro` | [headers/vga_fb.h:88](../../headers/vga_fb.h#L88)

```c
#define NK_RGB_ADDR
```

RGB companion buffer (3 bytes per pixel, R,G,B order, NK_W x NK_H).

Mapped by mm_setup_protections like the indexed buffers; presented with GFX_PRESENT + MINIOS_GFX_BUF_NK_RGB through vga_fb_blit_nk_rgb_window.

---

<a id="nk_rgb_bytes"></a>

### `NK_RGB_BYTES`

`macro` | [headers/vga_fb.h:89](../../headers/vga_fb.h#L89)

```c
#define NK_RGB_BYTES
```

---

<a id="gfx_xrgb_addr"></a>

### `GFX_XRGB_ADDR`

`macro` | [headers/vga_fb.h:93](../../headers/vga_fb.h#L93)

```c
#define GFX_XRGB_ADDR
```

Caller-sized XRGB8888 surface (GFX_PRESENT id 3).

The kernel backs one screenful, never more than the ABI window; gfx_xrgb_bytes is that size in bytes, 0 until mm_setup_protections mapped it.

---

<a id="gfx_xrgb_max_bytes"></a>

### `GFX_XRGB_MAX_BYTES`

`macro` | [headers/vga_fb.h:94](../../headers/vga_fb.h#L94)

```c
#define GFX_XRGB_MAX_BYTES
```

---

<a id="col_black"></a>

### `COL_BLACK`

`macro` | [headers/vga_fb.h:124](../../headers/vga_fb.h#L124)

```c
#define COL_BLACK
```

Palette indices

---

<a id="col_bg"></a>

### `COL_BG`

`macro` | [headers/vga_fb.h:125](../../headers/vga_fb.h#L125)

```c
#define COL_BG
```

---

<a id="col_taskbar"></a>

### `COL_TASKBAR`

`macro` | [headers/vga_fb.h:126](../../headers/vga_fb.h#L126)

```c
#define COL_TASKBAR
```

---

<a id="col_taskbar_txt"></a>

### `COL_TASKBAR_TXT`

`macro` | [headers/vga_fb.h:127](../../headers/vga_fb.h#L127)

```c
#define COL_TASKBAR_TXT
```

---

<a id="col_titlebar"></a>

### `COL_TITLEBAR`

`macro` | [headers/vga_fb.h:128](../../headers/vga_fb.h#L128)

```c
#define COL_TITLEBAR
```

---

<a id="col_title_txt"></a>

### `COL_TITLE_TXT`

`macro` | [headers/vga_fb.h:129](../../headers/vga_fb.h#L129)

```c
#define COL_TITLE_TXT
```

---

<a id="col_terminal"></a>

### `COL_TERMINAL`

`macro` | [headers/vga_fb.h:130](../../headers/vga_fb.h#L130)

```c
#define COL_TERMINAL
```

---

<a id="col_term_txt"></a>

### `COL_TERM_TXT`

`macro` | [headers/vga_fb.h:131](../../headers/vga_fb.h#L131)

```c
#define COL_TERM_TXT
```

---

<a id="col_term_cur"></a>

### `COL_TERM_CUR`

`macro` | [headers/vga_fb.h:132](../../headers/vga_fb.h#L132)

```c
#define COL_TERM_CUR
```

---

<a id="col_border"></a>

### `COL_BORDER`

`macro` | [headers/vga_fb.h:133](../../headers/vga_fb.h#L133)

```c
#define COL_BORDER
```

---

<a id="col_white"></a>

### `COL_WHITE`

`macro` | [headers/vga_fb.h:134](../../headers/vga_fb.h#L134)

```c
#define COL_WHITE
```

---

<a id="col_shadow"></a>

### `COL_SHADOW`

`macro` | [headers/vga_fb.h:135](../../headers/vga_fb.h#L135)

```c
#define COL_SHADOW
```

---

<a id="col_highlight"></a>

### `COL_HIGHLIGHT`

`macro` | [headers/vga_fb.h:136](../../headers/vga_fb.h#L136)

```c
#define COL_HIGHLIGHT
```

---

<a id="col_scrollbar"></a>

### `COL_SCROLLBAR`

`macro` | [headers/vga_fb.h:137](../../headers/vga_fb.h#L137)

```c
#define COL_SCROLLBAR
```

---

<a id="col_scroll_thumb"></a>

### `COL_SCROLL_THUMB`

`macro` | [headers/vga_fb.h:138](../../headers/vga_fb.h#L138)

```c
#define COL_SCROLL_THUMB
```

---

<a id="wallpaper_dir"></a>

### `WALLPAPER_DIR`

`macro` | [headers/vga_fb.h:145](../../headers/vga_fb.h#L145)

```c
#define WALLPAPER_DIR
```

Wallpaper: a photographic background on the 8-bit desktop.

The image file below (800x600 RGB PNG on the ramdisk, produced by tools/gen_desktop_pngs.py) is decoded once per boot via stbi_load_file, stretched to the framebuffer and mapped to a fixed 6x6x6 websafe cube at DAC 16-231, clear of the desktop (0-14) and icon (240-255) ranges.

---

<a id="wallpaper_name"></a>

### `WALLPAPER_NAME`

`macro` | [headers/vga_fb.h:146](../../headers/vga_fb.h#L146)

```c
#define WALLPAPER_NAME
```

---

<a id="theme_dir"></a>

### `THEME_DIR`

`macro` | [headers/vga_fb.h:147](../../headers/vga_fb.h#L147)

```c
#define THEME_DIR
```

---

<a id="wall_pal_base"></a>

### `WALL_PAL_BASE`

`macro` | [headers/vga_fb.h:148](../../headers/vga_fb.h#L148)

```c
#define WALL_PAL_BASE
```

---

<a id="wall_pal_size"></a>

### `WALL_PAL_SIZE`

`macro` | [headers/vga_fb.h:149](../../headers/vga_fb.h#L149)

```c
#define WALL_PAL_SIZE
```

---

<a id="font_w"></a>

### `FONT_W`

`macro` | [headers/vga_fb.h:151](../../headers/vga_fb.h#L151)

```c
#define FONT_W
```

---

<a id="title_pad"></a>

### `TITLE_PAD`

`macro` | [headers/vga_fb.h:155](../../headers/vga_fb.h#L155)

```c
#define TITLE_PAD
```

---

<a id="term_max_cols"></a>

### `TERM_MAX_COLS`

`macro` | [headers/vga_fb.h:160](../../headers/vga_fb.h#L160)

```c
#define TERM_MAX_COLS
```

Upper bound on the terminal's size, used to size the live-screen buffer and the scrollback ring.

The framebuffer dimensions are clamped to these before any buffer is indexed, so a very large display never overruns them.

---

<a id="term_max_rows"></a>

### `TERM_MAX_ROWS`

`macro` | [headers/vga_fb.h:161](../../headers/vga_fb.h#L161)

```c
#define TERM_MAX_ROWS
```

---

<a id="taskbar_logo"></a>

### `TASKBAR_LOGO`

`macro` | [headers/vga_fb.h:167](../../headers/vga_fb.h#L167)

```c
#define TASKBAR_LOGO
```

---

<a id="taskbar_start_pad"></a>

### `TASKBAR_START_PAD`

`macro` | [headers/vga_fb.h:168](../../headers/vga_fb.h#L168)

```c
#define TASKBAR_START_PAD
```

---

<a id="taskbar_start_text"></a>

### `TASKBAR_START_TEXT`

`macro` | [headers/vga_fb.h:169](../../headers/vga_fb.h#L169)

```c
#define TASKBAR_START_TEXT
```

---

<a id="taskbar_pad"></a>

### `TASKBAR_PAD`

`macro` | [headers/vga_fb.h:170](../../headers/vga_fb.h#L170)

```c
#define TASKBAR_PAD
```

---

<a id="taskbar_clock_ch"></a>

### `TASKBAR_CLOCK_CH`

`macro` | [headers/vga_fb.h:171](../../headers/vga_fb.h#L171)

```c
#define TASKBAR_CLOCK_CH
```

---

<a id="taskbar_vol_ch"></a>

### `TASKBAR_VOL_CH`

`macro` | [headers/vga_fb.h:172](../../headers/vga_fb.h#L172)

```c
#define TASKBAR_VOL_CH
```

"HH:MM:SS PM"

---

<a id="taskbar_vol_step"></a>

### `TASKBAR_VOL_STEP`

`macro` | [headers/vga_fb.h:173](../../headers/vga_fb.h#L173)

```c
#define TASKBAR_VOL_STEP
```

"NNN%"

---

<a id="taskbar_icon_w"></a>

### `TASKBAR_ICON_W`

`macro` | [headers/vga_fb.h:174](../../headers/vga_fb.h#L174)

```c
#define TASKBAR_ICON_W
```

---

<a id="taskbar_btn_w"></a>

### `TASKBAR_BTN_W`

`macro` | [headers/vga_fb.h:175](../../headers/vga_fb.h#L175)

```c
#define TASKBAR_BTN_W
```

---

<a id="taskbar_kbd_ch"></a>

### `TASKBAR_KBD_CH`

`macro` | [headers/vga_fb.h:177](../../headers/vga_fb.h#L177)

```c
#define TASKBAR_KBD_CH
```

Keyboard-layout widget: two-letter "EN"/"ES" label, click toggles.

---

<a id="taskbar_kbd_w"></a>

### `TASKBAR_KBD_W`

`macro` | [headers/vga_fb.h:178](../../headers/vga_fb.h#L178)

```c
#define TASKBAR_KBD_W
```

"EN" / "ES"

---

<a id="taskbar_theme_ch"></a>

### `TASKBAR_THEME_CH`

`macro` | [headers/vga_fb.h:180](../../headers/vga_fb.h#L180)

```c
#define TASKBAR_THEME_CH
```

Theme widget: active theme name (clamped to 6 chars), click cycles.

---

<a id="taskbar_theme_w"></a>

### `TASKBAR_THEME_W`

`macro` | [headers/vga_fb.h:181](../../headers/vga_fb.h#L181)

```c
#define TASKBAR_THEME_W
```

---

<a id="tiling_left"></a>

### `TILING_LEFT`

`macro` | [headers/vga_fb.h:184](../../headers/vga_fb.h#L184)

```c
#define TILING_LEFT
```

Tiling snap zones (Alt is the WM modifier).

---

<a id="tiling_right"></a>

### `TILING_RIGHT`

`macro` | [headers/vga_fb.h:185](../../headers/vga_fb.h#L185)

```c
#define TILING_RIGHT
```

---

<a id="tiling_top"></a>

### `TILING_TOP`

`macro` | [headers/vga_fb.h:186](../../headers/vga_fb.h#L186)

```c
#define TILING_TOP
```

---

<a id="tiling_bottom"></a>

### `TILING_BOTTOM`

`macro` | [headers/vga_fb.h:187](../../headers/vga_fb.h#L187)

```c
#define TILING_BOTTOM
```

---

<a id="tiling_top_left"></a>

### `TILING_TOP_LEFT`

`macro` | [headers/vga_fb.h:188](../../headers/vga_fb.h#L188)

```c
#define TILING_TOP_LEFT
```

---

<a id="tiling_top_right"></a>

### `TILING_TOP_RIGHT`

`macro` | [headers/vga_fb.h:189](../../headers/vga_fb.h#L189)

```c
#define TILING_TOP_RIGHT
```

---

<a id="tiling_bottom_left"></a>

### `TILING_BOTTOM_LEFT`

`macro` | [headers/vga_fb.h:190](../../headers/vga_fb.h#L190)

```c
#define TILING_BOTTOM_LEFT
```

---

<a id="tiling_bottom_right"></a>

### `TILING_BOTTOM_RIGHT`

`macro` | [headers/vga_fb.h:191](../../headers/vga_fb.h#L191)

```c
#define TILING_BOTTOM_RIGHT
```

---

<a id="scrollbar_w"></a>

### `SCROLLBAR_W`

`macro` | [headers/vga_fb.h:194](../../headers/vga_fb.h#L194)

```c
#define SCROLLBAR_W
```

Scrollbar geometry

---

<a id="scrollbar_pad"></a>

### `SCROLLBAR_PAD`

`macro` | [headers/vga_fb.h:195](../../headers/vga_fb.h#L195)

```c
#define SCROLLBAR_PAD
```

---

<a id="wm_btn_w"></a>

### `WM_BTN_W`

`macro` | [headers/vga_fb.h:200](../../headers/vga_fb.h#L200)

```c
#define WM_BTN_W
```

Title-bar window controls (minimize, maximize, close).

Drawn as a strip of three FONT_W-wide glyph buttons at the right end of any titled window (terminal, DOOM, Nuklear); the mouse tick hit-tests them before drag.

---

<a id="wm_btn_pad"></a>

### `WM_BTN_PAD`

`macro` | [headers/vga_fb.h:202](../../headers/vga_fb.h#L202)

```c
#define WM_BTN_PAD
```

---

<a id="wm_btn_dot"></a>

### `WM_BTN_DOT`

`macro` | [headers/vga_fb.h:204](../../headers/vga_fb.h#L204)

```c
#define WM_BTN_DOT
```

Diameter of the coloured dots and side of the 8-bit glyphs.

---

<a id="wm_btn_glyph"></a>

### `WM_BTN_GLYPH`

`macro` | [headers/vga_fb.h:205](../../headers/vga_fb.h#L205)

```c
#define WM_BTN_GLYPH
```

---

<a id="wm_btn_min"></a>

### `WM_BTN_MIN`

`macro` | [headers/vga_fb.h:206](../../headers/vga_fb.h#L206)

```c
#define WM_BTN_MIN
```

---

<a id="wm_btn_max"></a>

### `WM_BTN_MAX`

`macro` | [headers/vga_fb.h:207](../../headers/vga_fb.h#L207)

```c
#define WM_BTN_MAX
```

---

<a id="wm_btn_close"></a>

### `WM_BTN_CLOSE`

`macro` | [headers/vga_fb.h:208](../../headers/vga_fb.h#L208)

```c
#define WM_BTN_CLOSE
```

---

<a id="sb_max_lines"></a>

### `SB_MAX_LINES`

`macro` | [headers/vga_fb.h:228](../../headers/vga_fb.h#L228)

```c
#define SB_MAX_LINES
```

A scrollback line can be up to the widest terminal (TERM_MAX_COLS), and a long logical line that wrapped across several screen rows is stored whole, so the ring must not truncate it or a re-rendered line would be cut short.

---

<a id="sb_line_max"></a>

### `SB_LINE_MAX`

`macro` | [headers/vga_fb.h:229](../../headers/vga_fb.h#L229)

```c
#define SB_LINE_MAX
```

---

<a id="wm_focus_gfx"></a>

### `WM_FOCUS_GFX`

`macro` | [headers/vga_fb.h:289](../../headers/vga_fb.h#L289)

```c
#define WM_FOCUS_GFX
```

Multi-window manager: Alt-Tab focus cycle, Super-Tab tiling, second terminal.

Focus ids 0/1 = terminals, 2 = graphics window.

---

## Variables

<a id="fb_va"></a>

### `fb_va`

`variable` `extern` | [headers/vga_fb.h:22](../../headers/vga_fb.h#L22)

```c
extern volatile uint8_t *fb_va;
```

Framebuffer geometry.

The boot loader probes VESA BIOS Extensions for a high-resolution linear framebuffer (32-bit true color first, then the 8-bit-palette modes) and records width, height, pitch, physical base and bits per pixel in the fixed VBE_INFO_ADDR struct; vga_fb_boot_config loads them into the globals below before the kernel maps the framebuffer. Without VBE the values are the Mode 13h defaults (320x200x8, phys 0xA0000). In a true-color mode the kernel's palette-index drawing is expanded to RGB on write, so desktop, icons and wallpaper are no longer quantized to the 256-entry VGA DAC; in 8-bit mode the DAC path is used unchanged. FB_ADDR is the fixed virtual address in the user window that both the kernel desktop and graphics programs write through. It sits in the reserved tail above DOOM_BACKBUF_ADDR (which is also the brk cap), so a program's heap can never grow over the framebuffer. All three pinned addresses derive from progs/minios_abi.h (single source of truth for the kernel-ABI layout).

---

<a id="fb_width"></a>

### `fb_width`

`variable` `extern` | [headers/vga_fb.h:38](../../headers/vga_fb.h#L38)

```c
extern int fb_width;
```

---

<a id="fb_height"></a>

### `fb_height`

`variable` `extern` | [headers/vga_fb.h:39](../../headers/vga_fb.h#L39)

```c
extern int fb_height;
```

---

<a id="fb_pitch"></a>

### `fb_pitch`

`variable` `extern` | [headers/vga_fb.h:40](../../headers/vga_fb.h#L40)

```c
extern int fb_pitch;
```

---

<a id="fb_bpp"></a>

### `fb_bpp`

`variable` `extern` | [headers/vga_fb.h:41](../../headers/vga_fb.h#L41)

```c
extern int fb_bpp;
```

---

<a id="fb_phys_base"></a>

### `fb_phys_base`

`variable` `extern` | [headers/vga_fb.h:42](../../headers/vga_fb.h#L42)

```c
extern unsigned long fb_phys_base;
```

---

<a id="gfx_win_title"></a>

### `gfx_win_title`

`variable` `const` `extern` | [headers/vga_fb.h:65](../../headers/vga_fb.h#L65)

```c
extern const char *gfx_win_title;
```

---

<a id="gfx_frames_composited"></a>

### `gfx_frames_composited`

`variable` `extern` | [headers/vga_fb.h:74](../../headers/vga_fb.h#L74)

```c
extern unsigned long gfx_frames_composited;
```

Number of frames a ring-3 graphics program (DOOM, Quake 2, Nuklear) has composited through SYS_DOOM_FRAME / SYS_NK_FRAME since boot.

The shell's `gfx frames` builtin reports it over the serial console, so the BDD suite can prove a game actually rendered frames -- not merely launched -- by running a demo and checking the counter climbed.

---

<a id="gfx_xrgb_bytes"></a>

### `gfx_xrgb_bytes`

`variable` `extern` | [headers/vga_fb.h:95](../../headers/vga_fb.h#L95)

```c
extern unsigned long gfx_xrgb_bytes;
```

Caller-sized XRGB8888 surface (GFX_PRESENT id 3).

The kernel backs one screenful, never more than the ABI window; gfx_xrgb_bytes is that size in * bytes, 0 until mm_setup_protections mapped it. define GFX_XRGB_ADDR      MINIOS_GFX_XRGB_ADDR define GFX_XRGB_MAX_BYTES MINIOS_GFX_XRGB_MAX_BYTES

---

<a id="nk_win_y"></a>

### `nk_win_y`

`variable` `extern` | [headers/vga_fb.h:121](../../headers/vga_fb.h#L121)

```c
extern int nk_win_x, nk_win_y;
```

Window origin of the last Nuklear composite, so SYS_NK_FRAME can report where the UI landed for mouse-coordinate translation.

---

<a id="term_rows"></a>

### `term_rows`

`variable` `extern` | [headers/vga_fb.h:211](../../headers/vga_fb.h#L211)

```c
extern int term_x, term_y, term_cols, term_rows;
```

Terminal geometry (set by vga_fb layout engine)

---

<a id="mouse_state"></a>

### `mouse_state`

`variable` `extern` | [headers/vga_fb.h:222](../../headers/vga_fb.h#L222)

```c
extern mouse_state_t mouse_state;
```

---

<a id="fx_melts_completed"></a>

### `fx_melts_completed`

`variable` `extern` | [headers/vga_fb.h:357](../../headers/vga_fb.h#L357)

```c
extern unsigned long fx_melts_completed;
```

Melt transitions completed since boot (boot melt counts, so a fresh shell already reports 1 with the effect on).

Serial-observable proof the melts ran, in the same spirit as `gfx frames`.

---

<a id="fx_burns_completed"></a>

### `fx_burns_completed`

`variable` `extern` | [headers/vga_fb.h:358](../../headers/vga_fb.h#L358)

```c
extern unsigned long fx_burns_completed;
```

---

<a id="fx_genies_completed"></a>

### `fx_genies_completed`

`variable` `extern` | [headers/vga_fb.h:359](../../headers/vga_fb.h#L359)

```c
extern unsigned long fx_genies_completed;
```

---

<a id="vga_fb_active"></a>

### `vga_fb_active`

`variable` `extern` | [headers/vga_fb.h:368](../../headers/vga_fb.h#L368)

```c
extern int vga_fb_active;
```

---

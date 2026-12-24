# `kernel/vga_fb.c`

> Source: [kernel/vga_fb.c:1](../../kernel/vga_fb.c#L1) | language `c` | coverage 52.7% | [API index](../index.md)

## Contents

- **Structs:** [`chrome_tint_t`](#chrome_tint_t), [`termwin_t`](#termwin_t), [`chrome_win_t`](#chrome_win_t)
- **Functions:** [`fb_user_bytes`](#fb_user_bytes), [`vga_fb_set_resolution`](#vga_fb_set_resolution), [`vga_fb_clamp_mode`](#vga_fb_clamp_mode), [`vga_fb_boot_config`](#vga_fb_boot_config), [`fb_bytes_per_pixel`](#fb_bytes_per_pixel), [`compositions`](#compositions), [`vga_fb_term_ring_init`](#vga_fb_term_ring_init), [`vga_fb_term_feed`](#vga_fb_term_feed), [`first`](#first), [`flag`](#flag), [`letterbox`](#letterbox), [`vga_fb_xrgb_want`](#vga_fb_xrgb_want), [`vga_fb_set_gfx_program`](#vga_fb_set_gfx_program), [`vga_fb_set_gfx_mode`](#vga_fb_set_gfx_mode), [`vga_fb_gfx_origin`](#vga_fb_gfx_origin), [`coordinates`](#coordinates), [`vga_fb_gfx_map_mouse`](#vga_fb_gfx_map_mouse), [`vga_fb_focus_event`](#vga_fb_focus_event), [`vga_fb_focus_report`](#vga_fb_focus_report), [`vga_fb_focus_get`](#vga_fb_focus_get), [`vga_fb_nterms_get`](#vga_fb_nterms_get), [`vga_fb_focus_next`](#vga_fb_focus_next), [`app`](#app), [`vga_fb_focus_id`](#vga_fb_focus_id), [`content`](#content), [`vga_fb_layout_set`](#vga_fb_layout_set), [`vga_fb_layout_cycle`](#vga_fb_layout_cycle), [`vga_fb_layout_get`](#vga_fb_layout_get), [`vga_fb_layout_name`](#vga_fb_layout_name), [`alone`](#alone), [`vga_fb_list_windows`](#vga_fb_list_windows), [`vga_fb_act_empty`](#vga_fb_act_empty), [`vga_fb_note_prompt`](#vga_fb_note_prompt), [`vga_fb_clear_prompt`](#vga_fb_clear_prompt), [`vga_fb_prompted`](#vga_fb_prompted), [`vga_fb_prompt_live`](#vga_fb_prompt_live), [`vga_fb_park_line`](#vga_fb_park_line), [`vga_fb_unpark_line`](#vga_fb_unpark_line), [`vga_fb_set_gfx_palette`](#vga_fb_set_gfx_palette), [`fb_write_packed`](#fb_write_packed), [`fb_read_packed`](#fb_read_packed), [`vga_fb_read_rgb`](#vga_fb_read_rgb), [`fb_write_row_packed`](#fb_write_row_packed), [`fb_read_row_packed`](#fb_read_row_packed), [`vga_fb_glyph`](#vga_fb_glyph), [`vga_fb_pixel`](#vga_fb_pixel), [`vga_fb_clear`](#vga_fb_clear), [`vga_fb_rect`](#vga_fb_rect), [`vga_fb_pixel_rgb`](#vga_fb_pixel_rgb), [`vga_fb_rect_rgb`](#vga_fb_rect_rgb), [`vga_fb_char`](#vga_fb_char), [`vga_fb_str`](#vga_fb_str), [`chrome_blur_counts`](#chrome_blur_counts), [`wm_close_pending`](#wm_close_pending), [`wm_clear_close`](#wm_clear_close), [`wm_gfx_mode_active`](#wm_gfx_mode_active), [`vga_fb_ps2_owner`](#vga_fb_ps2_owner), [`taskbar`](#taskbar), [`directly`](#directly), [`vga_fb_blit_gfx_window`](#vga_fb_blit_gfx_window), [`vga_fb_blit_nk_window`](#vga_fb_blit_nk_window), [`vga_fb_blit_nk_rgb_window`](#vga_fb_blit_nk_rgb_window), [`vga_fb_blit_xrgb_window`](#vga_fb_blit_xrgb_window), [`vga_fb_gfx_area`](#vga_fb_gfx_area), [`vga_fb_theme_name`](#vga_fb_theme_name), [`vga_fb_theme_set`](#vga_fb_theme_set), [`vga_fb_term_stale`](#vga_fb_term_stale), [`vga_fb_term_flush`](#vga_fb_term_flush), [`buffer`](#buffer), [`line`](#line), [`escapes`](#escapes), [`vga_fb_puts_term`](#vga_fb_puts_term), [`vga_fb_text_cursor`](#vga_fb_text_cursor), [`vga_fb_hide_text_cursor`](#vga_fb_hide_text_cursor), [`vga_fb_draw_desktop`](#vga_fb_draw_desktop), [`from`](#from), [`vga_fb_gfx_set_hidden`](#vga_fb_gfx_set_hidden), [`vga_fb_gfx_view_name`](#vga_fb_gfx_view_name), [`vga_fb_toggle_fullscreen`](#vga_fb_toggle_fullscreen), [`vga_fb_toggle_minimize`](#vga_fb_toggle_minimize), [`vga_fb_is_minimized`](#vga_fb_is_minimized), [`vga_fb_is_fullscreen`](#vga_fb_is_fullscreen), [`vga_fb_close_active`](#vga_fb_close_active), [`vga_fb_move_terminal`](#vga_fb_move_terminal), [`vga_fb_snap_window`](#vga_fb_snap_window), [`vga_fb_resize`](#vga_fb_resize), [`vga_fb_reset_default`](#vga_fb_reset_default), [`vga_fb_wallpaper_name`](#vga_fb_wallpaper_name), [`vga_fb_wallpaper_set`](#vga_fb_wallpaper_set), [`vga_fb_icon`](#vga_fb_icon), [`vga_fb_dock_shown`](#vga_fb_dock_shown), [`vga_fb_dock_show`](#vga_fb_dock_show), [`vga_fb_card_shown`](#vga_fb_card_shown), [`vga_fb_card_show`](#vga_fb_card_show), [`vga_fb_term_color_get`](#vga_fb_term_color_get), [`vga_fb_term_color`](#vga_fb_term_color), [`vga_fb_term_font_get`](#vga_fb_term_font_get), [`vga_fb_term_font`](#vga_fb_term_font), [`vga_fb_term_default`](#vga_fb_term_default), [`desktop_shortcuts_load`](#desktop_shortcuts_load), [`dock_bounce_counts`](#dock_bounce_counts), [`dock_click_count`](#dock_click_count), [`dock_pending_active`](#dock_pending_active), [`dock_mag_counts`](#dock_mag_counts), [`desktop_shortcuts_draw`](#desktop_shortcuts_draw), [`vga_fb_overlay_paint`](#vga_fb_overlay_paint), [`command`](#command), [`desktop_shortcuts_hit_test`](#desktop_shortcuts_hit_test), [`pointer`](#pointer), [`vga_fb_wait_tick`](#vga_fb_wait_tick), [`vga_fb_poll_tick`](#vga_fb_poll_tick), [`vga_fb_mouse_tick`](#vga_fb_mouse_tick), [`path`](#path), [`state`](#state), [`vga_fb_mouse_init`](#vga_fb_mouse_init), [`vga_fb_history_page`](#vga_fb_history_page), [`vga_fb_init`](#vga_fb_init)
- **Macros:** [`FBT`](#fbt), [`LG_LINE`](#lg_line), [`TERM_SCROLL_TICKS`](#term_scroll_ticks), [`GFX_SRC_IDX`](#gfx_src_idx), [`GFX_SRC_RGB`](#gfx_src_rgb), [`GFX_SRC_XRGB`](#gfx_src_xrgb), [`GFX_CURSOR_IDLE_TICKS`](#gfx_cursor_idle_ticks), [`GFX_CURSOR_FOLLOW_TICKS`](#gfx_cursor_follow_ticks), [`GFX_PROG_LEN`](#gfx_prog_len), [`WIN_DEF_COLS`](#win_def_cols), [`WIN_DEF_ROWS`](#win_def_rows), [`WIN_DEF_X`](#win_def_x), [`WIN_DEF_Y_PX`](#win_def_y_px), [`WM_MAX_TERMS`](#wm_max_terms), [`WM_ELINE_SZ`](#wm_eline_sz), [`FB_OFFSET`](#fb_offset), [`WALL_LEVELS`](#wall_levels), [`DESK_PAL_SIZE`](#desk_pal_size), [`TEXT_BG_NONE`](#text_bg_none), [`DOCK_GLOW_PAD`](#dock_glow_pad), [`PROFILE_PAD`](#profile_pad), [`PROFILE_RING`](#profile_ring), [`PROFILE_MARGIN`](#profile_margin), [`PROFILE_TEXT_COLS`](#profile_text_cols), [`GFX_HEAL_TICKS`](#gfx_heal_ticks), [`TB_GFX_TITLE_PX`](#tb_gfx_title_px), [`JELLY_BLOCK`](#jelly_block), [`JELLY_SUBSTEPS`](#jelly_substeps), [`JELLY_ROW_MAX`](#jelly_row_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class chrome_tint_t
    <<struct>> chrome_tint_t
    class termwin_t
    <<struct>> termwin_t
    class chrome_win_t
    <<struct>> chrome_win_t
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_vga_fb_c__vga_fb_set_resolution(["vga_fb_set_resolution"])
    n_kernel_vga_fb_c__vga_fb_clamp_mode(["vga_fb_clamp_mode"])
    n_kernel_vga_fb_c__vga_fb_focus_next(["vga_fb_focus_next"])
    n_kernel_vga_fb_c__vga_fb_draw_desktop(["vga_fb_draw_desktop"])
    n_kernel_vga_fb_c__vga_fb_focus_id(["vga_fb_focus_id"])
    n_kernel_vga_fb_c__content(["content"])
    n_kernel_vga_fb_c__alone(["alone"])
    n_kernel_vga_fb_c__vga_fb_list_windows(["vga_fb_list_windows"])
    n_kernel_vga_fb_c__desktop_shortcuts_load(["desktop_shortcuts_load"])
    n_kernel_vga_fb_c__vga_fb_read_rgb(["vga_fb_read_rgb"])
    n_kernel_vga_fb_c__fb_read_packed(["fb_read_packed"])
    n_kernel_vga_fb_c__vga_fb_pixel(["vga_fb_pixel"])
    n_kernel_vga_fb_c__fb_write_packed(["fb_write_packed"])
    n_kernel_vga_fb_c__vga_fb_pixel_rgb(["vga_fb_pixel_rgb"])
    n_kernel_vga_fb_c__vga_fb_rect_rgb(["vga_fb_rect_rgb"])
    n_kernel_vga_fb_c__taskbar(["taskbar"])
    n_kernel_vga_fb_c__vga_fb_gfx_set_hidden(["vga_fb_gfx_set_hidden"])
    n_kernel_vga_fb_c__desktop_shortcuts_draw(["desktop_shortcuts_draw"])
    n_kernel_vga_fb_c__vga_fb_clear(["vga_fb_clear"])
    n_kernel_vga_fb_c__vga_fb_toggle_minimize(["vga_fb_toggle_minimize"])
    n_kernel_vga_fb_c__vga_fb_move_terminal(["vga_fb_move_terminal"])
    n_kernel_vga_fb_c__vga_fb_wallpaper_set(["vga_fb_wallpaper_set"])
    n_kernel_vga_fb_c__vga_fb_dock_show(["vga_fb_dock_show"])
    n_kernel_vga_fb_c__vga_fb_card_show(["vga_fb_card_show"])
    n_kernel_vga_fb_c__vga_fb_term_color(["vga_fb_term_color"])
    n_kernel_vga_fb_c__command(["command"])
    n_headers_drivers_bochs_vbe_h__bochs_vbe_set["bochs_vbe.bochs_vbe_set"]
    n_kernel_vga_fb_c__vga_fb_set_resolution --> n_kernel_vga_fb_c__vga_fb_clamp_mode
    n_kernel_vga_fb_c__vga_fb_focus_next --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__vga_fb_focus_id --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__content --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__alone --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__vga_fb_list_windows --> n_kernel_vga_fb_c__desktop_shortcuts_load
    n_kernel_vga_fb_c__vga_fb_read_rgb --> n_kernel_vga_fb_c__fb_read_packed
    n_kernel_vga_fb_c__vga_fb_pixel --> n_kernel_vga_fb_c__fb_write_packed
    n_kernel_vga_fb_c__vga_fb_pixel_rgb --> n_kernel_vga_fb_c__fb_write_packed
    n_kernel_vga_fb_c__vga_fb_pixel_rgb --> n_kernel_vga_fb_c__vga_fb_pixel
    n_kernel_vga_fb_c__vga_fb_rect_rgb --> n_kernel_vga_fb_c__vga_fb_pixel_rgb
    n_kernel_vga_fb_c__taskbar --> n_kernel_vga_fb_c__vga_fb_gfx_set_hidden
    n_kernel_vga_fb_c__vga_fb_draw_desktop --> n_kernel_vga_fb_c__desktop_shortcuts_draw
    n_kernel_vga_fb_c__vga_fb_draw_desktop --> n_kernel_vga_fb_c__desktop_shortcuts_load
    n_kernel_vga_fb_c__vga_fb_draw_desktop --> n_kernel_vga_fb_c__vga_fb_clear
    n_kernel_vga_fb_c__vga_fb_gfx_set_hidden --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__vga_fb_toggle_minimize --> n_kernel_vga_fb_c__vga_fb_gfx_set_hidden
    n_kernel_vga_fb_c__vga_fb_move_terminal --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__vga_fb_wallpaper_set --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__vga_fb_dock_show --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__vga_fb_card_show --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__vga_fb_term_color --> n_kernel_vga_fb_c__vga_fb_draw_desktop
    n_kernel_vga_fb_c__command --> n_kernel_vga_fb_c__desktop_shortcuts_load
    n_kernel_vga_fb_c__vga_fb_set_resolution -.-> n_headers_drivers_bochs_vbe_h__bochs_vbe_set
```

## Structs

<a id="chrome_tint_t"></a>

### `chrome_tint_t`

`struct` | [kernel/vga_fb.c:460](../../kernel/vga_fb.c#L460)

```c
typedef struct
```

Docstring: Translucent terminal backdrop: the desktop behind a window's content rect already blended with the terminal background, so painting a background pixel is one lookup.

Allocated once at screen size per window slot and never freed, like the composition shadow.

---

<a id="termwin_t"></a>

### `termwin_t`

`struct` | [kernel/vga_fb.c:1116](../../kernel/vga_fb.c#L1116)

```c
typedef struct
```

---

<a id="chrome_win_t"></a>

### `chrome_win_t`

`struct` | [kernel/vga_fb.c:2428](../../kernel/vga_fb.c#L2428)

```c
typedef struct
```

Docstring: Per-window rounded-corner state: the window rect, which corners are cut (a corner on the screen edge stays square) and the background pixels under each, saved before the window paints so the arc can reveal them.

Bounded by WM_CHROME_RADIUS_MAX.

---

## Functions

<a id="fb_user_bytes"></a>

### `fb_user_bytes`

`function` | [kernel/vga_fb.c:110](../../kernel/vga_fb.c#L110)

```c
unsigned long fb_user_bytes(void)
```

The 320x200 VGA window sits in the first megabyte, and only its 64 KB may * be shown to ring 3: what follows it is ordinary memory. define FB_LEGACY_END     0x100000UL define FB_LEGACY_BYTES   0x10000UL

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`fb_user_bytes`](#fb_user_bytes) (headers/vga_fb.h:31).

---

<a id="vga_fb_set_resolution"></a>

### `vga_fb_set_resolution`

`function` | [kernel/vga_fb.c:114](../../kernel/vga_fb.c#L114)

```c
int vga_fb_set_resolution(int w, int h)
```

Docstring: Change the mode before the desktop starts.

0, or -1 keeping the firmware's mode when the display cannot be programmed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`vga_fb_set_resolution`](#vga_fb_set_resolution) (headers/vga_fb.h:34).

*Calls:* [`bochs_vbe_set`](headers.drivers.bochs_vbe.h.md#bochs_vbe_set), [`vga_fb_clamp_mode`](#vga_fb_clamp_mode)

---

<a id="vga_fb_clamp_mode"></a>

### `vga_fb_clamp_mode`

`function` | [kernel/vga_fb.c:126](../../kernel/vga_fb.c#L126)

```c
void vga_fb_clamp_mode(void)
```

Docstring: Cut the mode to what the kernel view and the terminal grid can hold.

> **Inherited:** Documentation from [`vga_fb_clamp_mode`](#vga_fb_clamp_mode) (headers/vga_fb.h:37).

*Called by:* [`vga_fb_set_resolution`](#vga_fb_set_resolution)

---

<a id="vga_fb_boot_config"></a>

### `vga_fb_boot_config`

`function` | [kernel/vga_fb.c:134](../../kernel/vga_fb.c#L134)

```c
void vga_fb_boot_config(void)
```

---

<a id="fb_bytes_per_pixel"></a>

### `fb_bytes_per_pixel`

`function` | [kernel/vga_fb.c:163](../../kernel/vga_fb.c#L163)

```c
int fb_bytes_per_pixel(void)
```

Bytes per framebuffer pixel derived from fb_bpp (1 for 8-bit, 3 for 24, 4 for 32).

**Returns:** `int`

> **Inherited:** Documentation from [`fb_bytes_per_pixel`](#fb_bytes_per_pixel) (headers/vga_fb.h:45).

---

<a id="compositions"></a>

### `compositions`

`function` | [kernel/vga_fb.c:179](../../kernel/vga_fb.c#L179)

```c
* compositions (an ISR tick composing inside a syscall composition) draw * into the same shadow and leave the present to the outermost owner. * The shadow is allocated once on first use and never free
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `composition` | `an ISR tick composing inside a syscall` |  |  |

**Returns:** `*`

---

<a id="vga_fb_term_ring_init"></a>

### `vga_fb_term_ring_init`

`function` | [kernel/vga_fb.c:389](../../kernel/vga_fb.c#L389)

```c
void vga_fb_term_ring_init(void)
```

Docstring: Create the terminal history ring.

Called once the heap is up, before the boot banner is printed, so the text-mode console has somewhere to put the boot log.

---

<a id="vga_fb_term_feed"></a>

### `vga_fb_term_feed`

`function` | [kernel/vga_fb.c:397](../../kernel/vga_fb.c#L397)

```c
void vga_fb_term_feed(const char *line, int len)
```

Docstring: Feed one completed console line into the terminal history.

The text-mode console (the boot log, before the desktop comes up) has no other history, and the desktop terminal owns the ring afterwards, so the ring is the one place both halves land.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `len` | `int` |  |  |

---

<a id="first"></a>

### `first`

`function` | [kernel/vga_fb.c:545](../../kernel/vga_fb.c#L545)

```c
* screen ever showing it whole first (the old flash-then-melt). */ static unsigned int *fx_start_...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `melt` | `the old flash-then-` |  |  |

**Returns:** `* screen ever showing it whole`

*Calls:* [`cursor_erase`](headers.kernel.vga_cursor.h.md#cursor_erase), [`vga_fx_enabled`](headers.vga_fb.h.md#vga_fx_enabled), [`vga_fx_snap_rect`](headers.vga_fb.h.md#vga_fx_snap_rect)

---

<a id="flag"></a>

### `flag`

`function` | [kernel/vga_fb.c:640](../../kernel/vga_fb.c#L640)

```c
* is the minimized flag (the program keeps running, nothing composites);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `running` | `the program keeps` |  |  |
| `composites` | `nothing` |  |  |

**Returns:** `* is the minimized`

---

<a id="letterbox"></a>

### `letterbox`

`function` | [kernel/vga_fb.c:644](../../kernel/vga_fb.c#L644)

```c
* present to repaint chrome plus letterbox (after a desktop redraw or a * view change);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `change` | `after a desktop redraw or a * view` |  |  |

**Returns:** `* present to repaint chrome plus`

---

<a id="vga_fb_xrgb_want"></a>

### `vga_fb_xrgb_want`

`function` | [kernel/vga_fb.c:708](../../kernel/vga_fb.c#L708)

```c
unsigned long vga_fb_xrgb_want(void)
```

Docstring: Capacity the surface needs for the live framebuffer mode: width x height x 4 rounded up to a page, capped at the ABI window.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`vga_fb_xrgb_want`](#vga_fb_xrgb_want) (headers/vga_fb.h:98).

---

<a id="vga_fb_set_gfx_program"></a>

### `vga_fb_set_gfx_program`

`function` | [kernel/vga_fb.c:740](../../kernel/vga_fb.c#L740)

```c
void vga_fb_set_gfx_program(const char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

---

<a id="vga_fb_set_gfx_mode"></a>

### `vga_fb_set_gfx_mode`

`function` | [kernel/vga_fb.c:802](../../kernel/vga_fb.c#L802)

```c
void vga_fb_set_gfx_mode(int on)
```

Graphics-mode pointer.

SYS_VGA_MODE toggles vga_fb_set_gfx_mode; while a ring-3 graphics program owns the display the kernel idle loop (and with it vga_fb_mouse_tick) never runs, so the frame-composite functions restore the previous frame's pointer before the blit and redraw it after, keeping the desktop pointer visible over the whole display without leaving trails.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

> **Inherited:** Documentation from [`vga_fb_set_gfx_mode`](#vga_fb_set_gfx_mode) (headers/vga_fb.h:366).

*Calls:* [`cursor_erase`](headers.kernel.vga_cursor.h.md#cursor_erase), [`cursor_invalidate`](headers.kernel.vga_cursor.h.md#cursor_invalidate)

---

<a id="vga_fb_gfx_origin"></a>

### `vga_fb_gfx_origin`

`function` | [kernel/vga_fb.c:902](../../kernel/vga_fb.c#L902)

```c
void vga_fb_gfx_origin(int *x, int *y)
```

Docstring: Content origin of the graphics window (the point an app subtracts from SYS_MOUSE coordinates), for the present syscalls.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int *` |  |  |
| `y` | `int *` |  |  |

---

<a id="coordinates"></a>

### `coordinates`

`function` | [kernel/vga_fb.c:916](../../kernel/vga_fb.c#L916)

```c
* windows keep the exact historical coordinates (including outside the * window);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `window` | `including outside the *` |  |  |

**Returns:** `* windows keep the exact historical`

---

<a id="vga_fb_gfx_map_mouse"></a>

### `vga_fb_gfx_map_mouse`

`function` | [kernel/vga_fb.c:919](../../kernel/vga_fb.c#L919)

```c
void vga_fb_gfx_map_mouse(int *x, int *y)
```

Docstring: Map a desktop pointer into the graphics app's back-buffer space when its view is scaled.

A 1:1 view is left untouched so native windows keep the exact historical coordinates (including outside the window); a scaled view maps through the inverse transform so the app's `mouse - origin` lands on the pixel under the arrow.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int *` |  |  |
| `y` | `int *` |  |  |

*Calls:* [`wm_gfxview_map_point`](headers.wm_gfxview.h.md#wm_gfxview_map_point)

---

<a id="vga_fb_focus_event"></a>

### `vga_fb_focus_event`

`function` `const` | [kernel/vga_fb.c:1158](../../kernel/vga_fb.c#L1158)

```c
const wm_notify_event_t *vga_fb_focus_event(void)
```

Docstring: Last focus event for serial-observable state.

**Returns:** `wm_notify_event_t *`

*Calls:* [`wm_notify_last`](headers.wm_notify.h.md#wm_notify_last)

---

<a id="vga_fb_focus_report"></a>

### `vga_fb_focus_report`

`function` | [kernel/vga_fb.c:1164](../../kernel/vga_fb.c#L1164)

```c
void vga_fb_focus_report(int before, int source)
```

Docstring: Record a programmatic focus move from another unit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `before` | `int` |  |  |
| `source` | `int` |  |  |

---

<a id="vga_fb_focus_get"></a>

### `vga_fb_focus_get`

`function` | [kernel/vga_fb.c:1276](../../kernel/vga_fb.c#L1276)

```c
int vga_fb_focus_get(void)
```

**Returns:** `int`

---

<a id="vga_fb_nterms_get"></a>

### `vga_fb_nterms_get`

`function` | [kernel/vga_fb.c:1277](../../kernel/vga_fb.c#L1277)

```c
int vga_fb_nterms_get(void)
```

**Returns:** `int`

---

<a id="vga_fb_focus_next"></a>

### `vga_fb_focus_next`

`function` | [kernel/vga_fb.c:1293](../../kernel/vga_fb.c#L1293)

```c
void vga_fb_focus_next(void)
```

Docstring: Cycle focus across terminals plus graphics when active.

*Calls:* [`kbd_raw_flush`](headers.drivers.kbd.h.md#kbd_raw_flush), [`wm_focus_next`](headers.wm_focus.h.md#wm_focus_next), [`wm_focus_selectable`](headers.wm_focus.h.md#wm_focus_selectable), [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="app"></a>

### `app`

`function` | [kernel/vga_fb.c:1334](../../kernel/vga_fb.c#L1334)

```c
* a gfx child spawned from another gfx app (file -> vedit) keeps the * terminal focused, so its keys and wheel keep landing on the shell * while the app looks hung. The enable arm mirrors the focus-gf
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vedit` | `file ->` |  |  |

**Returns:** `* a gfx child spawned from another gfx`

*Calls:* [`kbd_raw_flush`](headers.drivers.kbd.h.md#kbd_raw_flush)

---

<a id="vga_fb_focus_id"></a>

### `vga_fb_focus_id`

`function` | [kernel/vga_fb.c:1358](../../kernel/vga_fb.c#L1358)

```c
int vga_fb_focus_id(int id)
```

Docstring: Focus window id directly, fail closed on invalid id.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |

**Returns:** `int`

*Calls:* [`kbd_raw_flush`](headers.drivers.kbd.h.md#kbd_raw_flush), [`wm_focus_set`](headers.wm_focus.h.md#wm_focus_set), [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="content"></a>

### `content`

`function` | [kernel/vga_fb.c:1408](../../kernel/vga_fb.c#L1408)

```c
* windows would share content (same prompt/output on both) and a park * would alias src == dst. ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `both` | `same prompt/output on` |  |  |

**Returns:** `* windows would share`

*Calls:* [`vga_fb_term_split`](headers.vga_fb.h.md#vga_fb_term_split), [`vga_fb_tile_all`](headers.vga_fb.h.md#vga_fb_tile_all), [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_layout_set"></a>

### `vga_fb_layout_set`

`function` | [kernel/vga_fb.c:1498](../../kernel/vga_fb.c#L1498)

```c
int vga_fb_layout_set(int mode)
```

Docstring: Set active layout mode, fail closed on bad mode.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mode` | `int` |  |  |

**Returns:** `int`

*Calls:* [`wm_layout_mode_valid`](headers.wm_layout.h.md#wm_layout_mode_valid)

---

<a id="vga_fb_layout_cycle"></a>

### `vga_fb_layout_cycle`

`function` | [kernel/vga_fb.c:1509](../../kernel/vga_fb.c#L1509)

```c
void vga_fb_layout_cycle(void)
```

Docstring: Cycle layout mode tile bsp cascade fibonacci.

*Calls:* [`vga_fb_tile_all`](headers.vga_fb.h.md#vga_fb_tile_all)

---

<a id="vga_fb_layout_get"></a>

### `vga_fb_layout_get`

`function` | [kernel/vga_fb.c:1525](../../kernel/vga_fb.c#L1525)

```c
int vga_fb_layout_get(void)
```

Docstring: Active layout mode id.

**Returns:** `int`

---

<a id="vga_fb_layout_name"></a>

### `vga_fb_layout_name`

`function` `const` | [kernel/vga_fb.c:1531](../../kernel/vga_fb.c#L1531)

```c
const char *vga_fb_layout_name(void)
```

Docstring: Active layout mode name, never null.

**Returns:** `char *`

*Calls:* [`wm_layout_mode_name`](headers.wm_layout.h.md#wm_layout_mode_name)

---

<a id="alone"></a>

### `alone`

`function` | [kernel/vga_fb.c:1543](../../kernel/vga_fb.c#L1543)

```c
* window alone (an unfocused graphics window minimizes to the taskbar, * exactly like the hidden terminals). The graphics move glides. */ void vga_fb_tile_all(void)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `taskbar` | `an unfocused graphics window minimizes to the` |  |  |
| `terminals` | `* exactly like the hidden` |  |  |

**Returns:** `* window`

*Calls:* [`vga_fb_tile_all`](headers.vga_fb.h.md#vga_fb_tile_all), [`wm_layout_compute`](headers.wm_layout.h.md#wm_layout_compute), [`wm_layout_same`](headers.wm_layout.h.md#wm_layout_same), [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_list_windows"></a>

### `vga_fb_list_windows`

`function` | [kernel/vga_fb.c:1673](../../kernel/vga_fb.c#L1673)

```c
void vga_fb_list_windows(void)
```

*Calls:* [`wm_gfxview_mode_name`](headers.wm_gfxview.h.md#wm_gfxview_mode_name), [`desktop_shortcuts_load`](#desktop_shortcuts_load)

---

<a id="vga_fb_act_empty"></a>

### `vga_fb_act_empty`

`function` | [kernel/vga_fb.c:1731](../../kernel/vga_fb.c#L1731)

```c
int vga_fb_act_empty(void)
```

1 when the focused window's active line is empty (fresh prompt spot).

**Returns:** `int`

---

<a id="vga_fb_note_prompt"></a>

### `vga_fb_note_prompt`

`function` | [kernel/vga_fb.c:1735](../../kernel/vga_fb.c#L1735)

```c
void vga_fb_note_prompt(void)
```

The shell loop calls note after printing a prompt (it is live in the focused window) and clear once the line is submitted for execution.

---

<a id="vga_fb_clear_prompt"></a>

### `vga_fb_clear_prompt`

`function` | [kernel/vga_fb.c:1740](../../kernel/vga_fb.c#L1740)

```c
void vga_fb_clear_prompt(void)
```

---

<a id="vga_fb_prompted"></a>

### `vga_fb_prompted`

`function` | [kernel/vga_fb.c:1745](../../kernel/vga_fb.c#L1745)

```c
int vga_fb_prompted(void)
```

**Returns:** `int`

---

<a id="vga_fb_prompt_live"></a>

### `vga_fb_prompt_live`

`function` | [kernel/vga_fb.c:1754](../../kernel/vga_fb.c#L1754)

```c
int vga_fb_prompt_live(void)
```

1 when the active line is empty or holds exactly a fresh prompt, so printing another one would stack duplicate `miniOS> ` lines on every refocus.

Compares the whole line, not a prefix.

**Returns:** `int`

---

<a id="vga_fb_park_line"></a>

### `vga_fb_park_line`

`function` | [kernel/vga_fb.c:1761](../../kernel/vga_fb.c#L1761)

```c
void vga_fb_park_line(const char *b, int p)
```

Park the shell's half-typed line into the focused window slot.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `char *` |  |  |
| `p` | `int` |  |  |

---

<a id="vga_fb_unpark_line"></a>

### `vga_fb_unpark_line`

`function` | [kernel/vga_fb.c:1776](../../kernel/vga_fb.c#L1776)

```c
int vga_fb_unpark_line(char *b, int *p)
```

Restore the focused window's parked line.

Returns 1 when one existed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `char *` |  |  |
| `p` | `int *` |  |  |

**Returns:** `int`

---

<a id="vga_fb_set_gfx_palette"></a>

### `vga_fb_set_gfx_palette`

`function` | [kernel/vga_fb.c:1897](../../kernel/vga_fb.c#L1897)

```c
void vga_fb_set_gfx_palette(const unsigned char *pal)
```

Store the graphics program's 768-byte palette (SYS_PALETTE).

In 8-bit mode it is also programmed into the DAC; in true color it is only kept so the DOOM/Nuklear blits can expand their indexed back-buffers to RGB.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pal` | `unsigned char *` |  |  |

> **Inherited:** Documentation from [`vga_fb_set_gfx_palette`](#vga_fb_set_gfx_palette) (headers/vga_fb.h:53).

---

<a id="fb_write_packed"></a>

### `fb_write_packed`

`function` | [kernel/vga_fb.c:1927](../../kernel/vga_fb.c#L1927)

```c
void fb_write_packed(int x, int y, unsigned long rgb)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `rgb` | `unsigned long` |  |  |

*Called by:* [`vga_fb_pixel`](#vga_fb_pixel), [`vga_fb_pixel_rgb`](#vga_fb_pixel_rgb)

---

<a id="fb_read_packed"></a>

### `fb_read_packed`

`function` | [kernel/vga_fb.c:1947](../../kernel/vga_fb.c#L1947)

```c
unsigned long fb_read_packed(int x, int y)
```

Packed-pixel primitives (0x00RRGGBB): the cursor layer draws through these so it never touches raw framebuffer memory itself.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`fb_read_packed`](#fb_read_packed) (headers/vga_fb.h:260).

*Called by:* [`vga_fb_read_rgb`](#vga_fb_read_rgb)

---

<a id="vga_fb_read_rgb"></a>

### `vga_fb_read_rgb`

`function` | [kernel/vga_fb.c:1971](../../kernel/vga_fb.c#L1971)

```c
unsigned long vga_fb_read_rgb(int x, int y)
```

Read one desktop pixel as packed 0x00RRGGBB (palette-resolved in 8-bit mode, native in true color).

Backstop for `gfx pixel`/`gfx shot`, which must report colors instead of DAC indices once the DAC is gone.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`vga_fb_read_rgb`](#vga_fb_read_rgb) (headers/vga_fb.h:49).

*Calls:* [`fb_read_packed`](#fb_read_packed)

---

<a id="fb_write_row_packed"></a>

### `fb_write_row_packed`

`function` | [kernel/vga_fb.c:1976](../../kernel/vga_fb.c#L1976)

```c
void fb_write_row_packed(int x, int y, const unsigned int *src, int n)
```

Docstring: Write n packed pixels (0x00RRGGBB, or raw indices in 8-bit mode) to row y from column x, clipped once.

The row fast path the melt and the snapshot restore use instead of one call per pixel.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `src` | `unsigned int *` |  |  |
| `n` | `int` |  |  |

---

<a id="fb_read_row_packed"></a>

### `fb_read_row_packed`

`function` | [kernel/vga_fb.c:2006](../../kernel/vga_fb.c#L2006)

```c
void fb_read_row_packed(int x, int y, unsigned int *dst, int n)
```

Docstring: Read n packed pixels of row y from column x into dst, clipped once; pixels outside the screen read as 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `dst` | `unsigned int *` |  |  |
| `n` | `int` |  |  |

---

<a id="vga_fb_glyph"></a>

### `vga_fb_glyph`

`function` `const` | [kernel/vga_fb.c:2111](../../kernel/vga_fb.c#L2111)

```c
const unsigned char *vga_fb_glyph(unsigned long cp)
```

Docstring: 8-row bitmap glyph of a code point (never null).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cp` | `unsigned long` |  |  |

**Returns:** `unsigned char *`

> **Inherited:** Documentation from [`vga_fb_glyph`](#vga_fb_glyph) (headers/vga_fb.h:371).

---

<a id="vga_fb_pixel"></a>

### `vga_fb_pixel`

`function` | [kernel/vga_fb.c:2114](../../kernel/vga_fb.c#L2114)

```c
void vga_fb_pixel(int x, int y, uint8_t color)
```

---- Drawing primitives ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `color` | `uint8_t` |  |  |

*Calls:* [`fb_write_packed`](#fb_write_packed)

*Called by:* [`vga_fb_pixel_rgb`](#vga_fb_pixel_rgb)

---

<a id="vga_fb_clear"></a>

### `vga_fb_clear`

`function` | [kernel/vga_fb.c:2124](../../kernel/vga_fb.c#L2124)

```c
void vga_fb_clear(void)
```

Docstring: Clear the render target to black in bulk.

*Called by:* [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_rect"></a>

### `vga_fb_rect`

`function` | [kernel/vga_fb.c:2134](../../kernel/vga_fb.c#L2134)

```c
void vga_fb_rect(int x, int y, int w, int h, uint8_t color)
```

Docstring: Solid rectangle: the color resolves once, every row is one clipped run fill instead of a per-pixel palette lookup and call.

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

`function` | [kernel/vga_fb.c:2149](../../kernel/vga_fb.c#L2149)

```c
void vga_fb_pixel_rgb(int x, int y, uint8_t r, uint8_t g, uint8_t b)
```

Direct RGB pixel: full color depth in true-color modes, best-effort quantization in 8-bit mode.

This is the primitive future UI (gradients, hover glows, selection blends) builds on instead of the 15-entry UI palette. Packed order 0x00RRGGBB, same as fb_write_packed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `r` | `uint8_t` |  |  |
| `g` | `uint8_t` |  |  |
| `b` | `uint8_t` |  |  |

*Calls:* [`fb_write_packed`](#fb_write_packed), [`vga_fb_pixel`](#vga_fb_pixel)

*Called by:* [`vga_fb_rect_rgb`](#vga_fb_rect_rgb)

---

<a id="vga_fb_rect_rgb"></a>

### `vga_fb_rect_rgb`

`function` | [kernel/vga_fb.c:2158](../../kernel/vga_fb.c#L2158)

```c
void vga_fb_rect_rgb(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b)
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

*Calls:* [`vga_fb_pixel_rgb`](#vga_fb_pixel_rgb)

---

<a id="vga_fb_char"></a>

### `vga_fb_char`

`function` | [kernel/vga_fb.c:2202](../../kernel/vga_fb.c#L2202)

```c
void vga_fb_char(int col, int row, char c, uint8_t fg, uint8_t bg)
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

`function` | [kernel/vga_fb.c:2208](../../kernel/vga_fb.c#L2208)

```c
void vga_fb_str(int col, int row, const char *s, uint8_t fg, uint8_t bg)
```

Docstring: Draw a UTF-8 string a code point per cell, stopping at the right edge.

Invalid bytes render as their Latin-1 glyph (utf8.h).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `col` | `int` |  |  |
| `row` | `int` |  |  |
| `s` | `char *` |  |  |
| `fg` | `uint8_t` |  |  |
| `bg` | `uint8_t` |  |  |

*Calls:* [`utf8_next`](progs.utf8.h.md#utf8_next)

---

<a id="chrome_blur_counts"></a>

### `chrome_blur_counts`

`function` | [kernel/vga_fb.c:2291](../../kernel/vga_fb.c#L2291)

```c
void chrome_blur_counts(int *active, unsigned long *panels)
```

Docstring: Serial-observable frost proof for `wm state`: whether panels are frosted right now and how many have been since boot.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `active` | `int *` |  |  |
| `panels` | `unsigned long *` |  |  |

*Calls:* [`vga_fx_enabled`](headers.vga_fb.h.md#vga_fx_enabled)

---

<a id="wm_close_pending"></a>

### `wm_close_pending`

`function` | [kernel/vga_fb.c:2769](../../kernel/vga_fb.c#L2769)

```c
int wm_close_pending(void)
```

Close request bridge: the syscall dispatcher polls this so a graphics program's next syscall exits it on the child's own stack.

**Returns:** `int`

---

<a id="wm_clear_close"></a>

### `wm_clear_close`

`function` | [kernel/vga_fb.c:2770](../../kernel/vga_fb.c#L2770)

```c
void wm_clear_close(void)
```

---

<a id="wm_gfx_mode_active"></a>

### `wm_gfx_mode_active`

`function` | [kernel/vga_fb.c:2771](../../kernel/vga_fb.c#L2771)

```c
int wm_gfx_mode_active(void)
```

**Returns:** `int`

---

<a id="vga_fb_ps2_owner"></a>

### `vga_fb_ps2_owner`

`function` | [kernel/vga_fb.c:2774](../../kernel/vga_fb.c#L2774)

```c
int vga_fb_ps2_owner(int pid)
```

Docstring: PS/2 owner check with pid range validation, focus routed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="taskbar"></a>

### `taskbar`

`function` | [kernel/vga_fb.c:2800](../../kernel/vga_fb.c#L2800)

```c
* minimize hides the app to the taskbar (it never closes it), maximize * toggles true fullscreen...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `it never closes` |  |  |

**Returns:** `* minimize hides the app to the`

*Calls:* [`vga_fb_gfx_set_fullscreen`](headers.vga_fb.h.md#vga_fb_gfx_set_fullscreen), [`vga_fb_gfx_set_hidden`](#vga_fb_gfx_set_hidden)

---

<a id="directly"></a>

### `directly`

`function` | [kernel/vga_fb.c:2848](../../kernel/vga_fb.c#L2848)

```c
* RGB sources pack directly (quantized to the wallpaper cube in 8-bit). */ static void gfx_scale_...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bit` | `quantized to the wallpaper cube in 8-` |  |  |

**Returns:** `* RGB sources pack`

---

<a id="vga_fb_blit_gfx_window"></a>

### `vga_fb_blit_gfx_window`

`function` | [kernel/vga_fb.c:3223](../../kernel/vga_fb.c#L3223)

```c
void vga_fb_blit_gfx_window(void)
```

*Called by:* [`DOOM_FRAME`](kernel.syscalls_desktop.c.md#doom_frame), [`sys_minios_doom_frame`](kernel.syscalls_desktop.c.md#sys_minios_doom_frame)

---

<a id="vga_fb_blit_nk_window"></a>

### `vga_fb_blit_nk_window`

`function` | [kernel/vga_fb.c:3232](../../kernel/vga_fb.c#L3232)

```c
void vga_fb_blit_nk_window(void)
```

---

<a id="vga_fb_blit_nk_rgb_window"></a>

### `vga_fb_blit_nk_rgb_window`

`function` | [kernel/vga_fb.c:3238](../../kernel/vga_fb.c#L3238)

```c
void vga_fb_blit_nk_rgb_window(void)
```

Composite the Nuklear RGB back-buffer (NK_RGB_ADDR, NK_W x NK_H x 3 bytes) through the same present path as the indexed buffers.

---

<a id="vga_fb_blit_xrgb_window"></a>

### `vga_fb_blit_xrgb_window`

`function` | [kernel/vga_fb.c:3242](../../kernel/vga_fb.c#L3242)

```c
int vga_fb_blit_xrgb_window(long w, long h)
```

Docstring: Present a w x h XRGB frame.

Returns 1 when composited, 0 when the size is degenerate or larger than the backed surface.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `long` |  |  |
| `h` | `long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`vga_fb_blit_xrgb_window`](#vga_fb_blit_xrgb_window) (headers/vga_fb.h:101).

---

<a id="vga_fb_gfx_area"></a>

### `vga_fb_gfx_area`

`function` | [kernel/vga_fb.c:3249](../../kernel/vga_fb.c#L3249)

```c
void vga_fb_gfx_area(int *w, int *h)
```

Docstring: Content area the WM gives the graphics window: the tiled cell or the whole display, 0 x 0 while floating (the app chooses).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int *` |  |  |
| `h` | `int *` |  |  |

> **Inherited:** Documentation from [`vga_fb_gfx_area`](#vga_fb_gfx_area) (headers/vga_fb.h:104).

---

<a id="vga_fb_theme_name"></a>

### `vga_fb_theme_name`

`function` | [kernel/vga_fb.c:3476](../../kernel/vga_fb.c#L3476)

```c
int vga_fb_theme_name(char *dst, int cap)
```

Docstring: Active Nuklear theme name for the taskbar widget.

Reads etc/themes/current (ramdisk); a missing file, a bad name or an
overlong read falls back to "dark", never a stale or partial name.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="vga_fb_theme_set"></a>

### `vga_fb_theme_set`

`function` | [kernel/vga_fb.c:3494](../../kernel/vga_fb.c#L3494)

```c
int vga_fb_theme_set(const char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

---

<a id="vga_fb_term_stale"></a>

### `vga_fb_term_stale`

`function` | [kernel/vga_fb.c:3782](../../kernel/vga_fb.c#L3782)

```c
int vga_fb_term_stale(int now)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `now` | `int` |  |  |

**Returns:** `int`

*Called by:* [`console_flush`](kernel.console.c.md#console_flush)

---

<a id="vga_fb_term_flush"></a>

### `vga_fb_term_flush`

`function` | [kernel/vga_fb.c:3786](../../kernel/vga_fb.c#L3786)

```c
void vga_fb_term_flush(void)
```

---

<a id="buffer"></a>

### `buffer`

`function` | [kernel/vga_fb.c:3795](../../kernel/vga_fb.c#L3795)

```c
* owns the buffer (indices reset, render reads an empty ring). */ void term_clear(void)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reset` | `indices` |  |  |
| `ring` | `render reads an empty` |  |  |

**Returns:** `* owns the`

*Calls:* [`term_clear`](headers.vga_fb.h.md#term_clear)

*Called by:* [`SB16_STREAM_BUF`](headers.sb16.h.md#sb16_stream_buf)

---

<a id="line"></a>

### `line`

`function` | [kernel/vga_fb.c:3864](../../kernel/vga_fb.c#L3864)

```c
* display stale bytes left over from a longer previous line (e.g. the prompt * would show the tail of the previous command's last output line stuck after * it). */ void vga_fb_putc_term(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `e.g. the prompt * would show the tail of the previous command's last output line stuck after *` |  |  |

**Returns:** `* display stale bytes left over from a longer previous`

*Calls:* [`vga_fb_putc_term`](headers.vga_fb.h.md#vga_fb_putc_term)

---

<a id="escapes"></a>

### `escapes`

`function` | [kernel/vga_fb.c:3873](../../kernel/vga_fb.c#L3873)

```c
* swallowing them here keeps the escapes (which the serial side needs) * from printing as li...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `needs` | `which the serial side` |  |  |

**Returns:** `* swallowing them here keeps the`

---

<a id="vga_fb_puts_term"></a>

### `vga_fb_puts_term`

`function` | [kernel/vga_fb.c:3930](../../kernel/vga_fb.c#L3930)

```c
void vga_fb_puts_term(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

*Calls:* [`vga_fb_putc_term`](headers.vga_fb.h.md#vga_fb_putc_term)

---

<a id="vga_fb_text_cursor"></a>

### `vga_fb_text_cursor`

`function` | [kernel/vga_fb.c:3936](../../kernel/vga_fb.c#L3936)

```c
void vga_fb_text_cursor(int col)
```

Show the text cursor at character column `col` of the active line, or hide it with a negative column.

The cursor is a block rendered by render_row.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `col` | `int` |  |  |

---

<a id="vga_fb_hide_text_cursor"></a>

### `vga_fb_hide_text_cursor`

`function` | [kernel/vga_fb.c:3944](../../kernel/vga_fb.c#L3944)

```c
void vga_fb_hide_text_cursor(void)
```

Hide the text cursor (used when a live edit starts or the window redraws).

---

<a id="vga_fb_draw_desktop"></a>

### `vga_fb_draw_desktop`

`function` | [kernel/vga_fb.c:4220](../../kernel/vga_fb.c#L4220)

```c
void vga_fb_draw_desktop(void)
```

Docstring: Repaint the desktop through the shared render plan.

The whole frame composes off-screen (see the render-target section) and is presented once, pointer included, so a redraw never flashes a cleared or half-painted screen. A pending graphics-close melt keeps the closing rect showing the old pixels in the presented frame and then melts the fresh desktop over it on the visible framebuffer.

*Calls:* [`cursor_erase`](headers.kernel.vga_cursor.h.md#cursor_erase), [`cursor_invalidate`](headers.kernel.vga_cursor.h.md#cursor_invalidate), [`startmenu_draw`](headers.startmenu.h.md#startmenu_draw), [`vga_fx_burn_rect`](headers.vga_fb.h.md#vga_fx_burn_rect), [`vga_fx_enabled`](headers.vga_fb.h.md#vga_fx_enabled), [`vga_fx_free`](headers.vga_fb.h.md#vga_fx_free), [`vga_fx_melt_rect`](headers.vga_fb.h.md#vga_fx_melt_rect), [`vga_fx_restore_rect`](headers.vga_fb.h.md#vga_fx_restore_rect), [`vga_fx_snap_rect`](headers.vga_fb.h.md#vga_fx_snap_rect), [`vga_fx_clamp_rect`](headers.vga_fx.h.md#vga_fx_clamp_rect), [`wm_build_render_plan`](headers.wm_render.h.md#wm_build_render_plan), [`desktop_shortcuts_draw`](#desktop_shortcuts_draw) and 2 more

*Called by:* [`alone`](#alone), [`content`](#content), [`vga_fb_card_show`](#vga_fb_card_show), [`vga_fb_dock_show`](#vga_fb_dock_show), [`vga_fb_focus_id`](#vga_fb_focus_id), [`vga_fb_focus_next`](#vga_fb_focus_next), [`vga_fb_gfx_set_hidden`](#vga_fb_gfx_set_hidden), [`vga_fb_move_terminal`](#vga_fb_move_terminal), [`vga_fb_term_color`](#vga_fb_term_color), [`vga_fb_wallpaper_set`](#vga_fb_wallpaper_set)

---

<a id="from"></a>

### `from`

`function` | [kernel/vga_fb.c:4451](../../kernel/vga_fb.c#L4451)

```c
* leaving returns to the view it came from (floating or tiled). Returns * 0 on success, -1 witho...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tiled` | `floating or` |  |  |

**Returns:** `* leaving returns to the view it came`

*Calls:* [`vga_fb_gfx_set_fullscreen`](headers.vga_fb.h.md#vga_fb_gfx_set_fullscreen)

---

<a id="vga_fb_gfx_set_hidden"></a>

### `vga_fb_gfx_set_hidden`

`function` | [kernel/vga_fb.c:4485](../../kernel/vga_fb.c#L4485)

```c
int vga_fb_gfx_set_hidden(int hide)
```

Docstring: Minimize (hide) or restore the graphics window.

The app keeps running; a hidden window paints nothing, drops the keyboard to the terminal and glides into its taskbar button; a restore glides back out and takes the keyboard. Returns 0, or -1 without a program.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hide` | `int` |  |  |

**Returns:** `int`

*Calls:* [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

*Called by:* [`taskbar`](#taskbar), [`vga_fb_toggle_minimize`](#vga_fb_toggle_minimize)

---

<a id="vga_fb_gfx_view_name"></a>

### `vga_fb_gfx_view_name`

`function` `const` | [kernel/vga_fb.c:4535](../../kernel/vga_fb.c#L4535)

```c
const char *vga_fb_gfx_view_name(void)
```

Docstring: Graphics view state for `wm state`/`wm list`.

**Returns:** `char *`

*Calls:* [`wm_gfxview_mode_name`](headers.wm_gfxview.h.md#wm_gfxview_mode_name)

---

<a id="vga_fb_toggle_fullscreen"></a>

### `vga_fb_toggle_fullscreen`

`function` | [kernel/vga_fb.c:4559](../../kernel/vga_fb.c#L4559)

```c
void vga_fb_toggle_fullscreen(void)
```

Docstring: Toggle fullscreen on the focused window: the graphics window scales to the whole display, a terminal fills the grid.

*Calls:* [`vga_fb_gfx_set_fullscreen`](headers.vga_fb.h.md#vga_fb_gfx_set_fullscreen)

---

<a id="vga_fb_toggle_minimize"></a>

### `vga_fb_toggle_minimize`

`function` | [kernel/vga_fb.c:4592](../../kernel/vga_fb.c#L4592)

```c
void vga_fb_toggle_minimize(void)
```

Docstring: Minimize/restore the focused window (graphics or terminal).

*Calls:* [`vga_fb_gfx_set_hidden`](#vga_fb_gfx_set_hidden)

---

<a id="vga_fb_is_minimized"></a>

### `vga_fb_is_minimized`

`function` | [kernel/vga_fb.c:4600](../../kernel/vga_fb.c#L4600)

```c
int vga_fb_is_minimized(void)
```

**Returns:** `int`

---

<a id="vga_fb_is_fullscreen"></a>

### `vga_fb_is_fullscreen`

`function` | [kernel/vga_fb.c:4601](../../kernel/vga_fb.c#L4601)

```c
int vga_fb_is_fullscreen(void)
```

**Returns:** `int`

---

<a id="vga_fb_close_active"></a>

### `vga_fb_close_active`

`function` | [kernel/vga_fb.c:4655](../../kernel/vga_fb.c#L4655)

```c
int vga_fb_close_active(void)
```

Close the focused window.

For the graphics window (focused) this arms the close request that the syscall dispatcher honours on the child's next syscall; for a terminal it restores the default position (the shell cannot be closed). Returns 1 when a close was armed, 0 otherwise.

**Returns:** `int`

---

<a id="vga_fb_move_terminal"></a>

### `vga_fb_move_terminal`

`function` | [kernel/vga_fb.c:4669](../../kernel/vga_fb.c#L4669)

```c
void vga_fb_move_terminal(int dx, int dy)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dx` | `int` |  |  |
| `dy` | `int` |  |  |

*Calls:* [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_snap_window"></a>

### `vga_fb_snap_window`

`function` | [kernel/vga_fb.c:4729](../../kernel/vga_fb.c#L4729)

```c
void vga_fb_snap_window(int zone)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `zone` | `int` |  |  |

---

<a id="vga_fb_resize"></a>

### `vga_fb_resize`

`function` | [kernel/vga_fb.c:4757](../../kernel/vga_fb.c#L4757)

```c
void vga_fb_resize(int dcols, int drows)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dcols` | `int` |  |  |
| `drows` | `int` |  |  |

---

<a id="vga_fb_reset_default"></a>

### `vga_fb_reset_default`

`function` | [kernel/vga_fb.c:4777](../../kernel/vga_fb.c#L4777)

```c
void vga_fb_reset_default(void)
```

Docstring: Restore defaults on the focused window plus graphics offset.

---

<a id="vga_fb_wallpaper_name"></a>

### `vga_fb_wallpaper_name`

`function` `const` | [kernel/vga_fb.c:4836](../../kernel/vga_fb.c#L4836)

```c
const char *vga_fb_wallpaper_name(void)
```

**Returns:** `char *`

---

<a id="vga_fb_wallpaper_set"></a>

### `vga_fb_wallpaper_set`

`function` | [kernel/vga_fb.c:4897](../../kernel/vga_fb.c#L4897)

```c
int vga_fb_wallpaper_set(const char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_icon"></a>

### `vga_fb_icon`

`function` `const` | [kernel/vga_fb.c:5043](../../kernel/vga_fb.c#L5043)

```c
const unsigned char *vga_fb_icon(const char *path)
```

Expand an embedded index icon (desktop_icons.h, transparent 0) to RGBA through the icon palette, so fallback art follows the same draw path as decoded PNGs.

Returns a heap buffer or 0 when exhausted.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |

**Returns:** `unsigned char *`

---

<a id="vga_fb_dock_shown"></a>

### `vga_fb_dock_shown`

`function` | [kernel/vga_fb.c:5078](../../kernel/vga_fb.c#L5078)

```c
int vga_fb_dock_shown(void)
```

Docstring: Settings hooks: dock visibility, wallpaper file under WALLPAPER_DIR and theme under THEME_DIR.

The setters return 0, or -1 leaving the previous choice when the file is missing or undecodable.

**Returns:** `int`

> **Inherited:** Documentation from [`vga_fb_dock_shown`](#vga_fb_dock_shown) (headers/vga_fb.h:382).

---

<a id="vga_fb_dock_show"></a>

### `vga_fb_dock_show`

`function` | [kernel/vga_fb.c:5079](../../kernel/vga_fb.c#L5079)

```c
void vga_fb_dock_show(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

*Calls:* [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_card_shown"></a>

### `vga_fb_card_shown`

`function` | [kernel/vga_fb.c:5084](../../kernel/vga_fb.c#L5084)

```c
int vga_fb_card_shown(void)
```

Docstring: The profile card, the terminal text colour (by its place in the terminal_color setting), whether it uses the small font, and the size terminals open with.

**Returns:** `int`

> **Inherited:** Documentation from [`vga_fb_card_shown`](#vga_fb_card_shown) (headers/vga_fb.h:386).

---

<a id="vga_fb_card_show"></a>

### `vga_fb_card_show`

`function` | [kernel/vga_fb.c:5085](../../kernel/vga_fb.c#L5085)

```c
void vga_fb_card_show(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

*Calls:* [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_term_color_get"></a>

### `vga_fb_term_color_get`

`function` | [kernel/vga_fb.c:5099](../../kernel/vga_fb.c#L5099)

```c
int vga_fb_term_color_get(void)
```

**Returns:** `int`

---

<a id="vga_fb_term_color"></a>

### `vga_fb_term_color`

`function` | [kernel/vga_fb.c:5100](../../kernel/vga_fb.c#L5100)

```c
void vga_fb_term_color(int choice)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `choice` | `int` |  |  |

*Calls:* [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_term_font_get"></a>

### `vga_fb_term_font_get`

`function` | [kernel/vga_fb.c:5110](../../kernel/vga_fb.c#L5110)

```c
int vga_fb_term_font_get(void)
```

**Returns:** `int`

---

<a id="vga_fb_term_font"></a>

### `vga_fb_term_font`

`function` | [kernel/vga_fb.c:5111](../../kernel/vga_fb.c#L5111)

```c
void vga_fb_term_font(int small)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `small` | `int` |  |  |

---

<a id="vga_fb_term_default"></a>

### `vga_fb_term_default`

`function` | [kernel/vga_fb.c:5119](../../kernel/vga_fb.c#L5119)

```c
void vga_fb_term_default(int cols, int rows)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cols` | `int` |  |  |
| `rows` | `int` |  |  |

---

<a id="desktop_shortcuts_load"></a>

### `desktop_shortcuts_load`

`function` | [kernel/vga_fb.c:5162](../../kernel/vga_fb.c#L5162)

```c
void desktop_shortcuts_load(void)
```

Load shortcuts from etc/shortcuts, decode icons, compute layout.

Called once from vga_fb_draw_desktop on first draw.

> **Inherited:** Documentation from [`desktop_shortcuts_load`](#desktop_shortcuts_load) (headers/desktop_shortcuts.h:83).

*Called by:* [`command`](#command), [`vga_fb_draw_desktop`](#vga_fb_draw_desktop), [`vga_fb_list_windows`](#vga_fb_list_windows)

---

<a id="dock_bounce_counts"></a>

### `dock_bounce_counts`

`function` | [kernel/vga_fb.c:5284](../../kernel/vga_fb.c#L5284)

```c
void dock_bounce_counts(unsigned long *kicks, unsigned long *paints)
```

Dock click bounce (Mac style): arm count and strip repaints while live, for the serial-observable proof (`wm state` reports both).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kicks` | `unsigned long *` |  |  |
| `paints` | `unsigned long *` |  |  |

> **Inherited:** Documentation from [`dock_bounce_counts`](#dock_bounce_counts) (headers/vga_fb.h:327).

---

<a id="dock_click_count"></a>

### `dock_click_count`

`function` | [kernel/vga_fb.c:5294](../../kernel/vga_fb.c#L5294)

```c
void dock_click_count(unsigned long *edges)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `edges` | `unsigned long *` |  |  |

---

<a id="dock_pending_active"></a>

### `dock_pending_active`

`function` | [kernel/vga_fb.c:5358](../../kernel/vga_fb.c#L5358)

```c
int dock_pending_active(void)
```

**Returns:** `int`

---

<a id="dock_mag_counts"></a>

### `dock_mag_counts`

`function` | [kernel/vga_fb.c:5419](../../kernel/vga_fb.c#L5419)

```c
void dock_mag_counts(int *level, unsigned long *paints)
```

Docstring: Serial-observable magnification proof for `wm state`: the live level and the strip repaints that drew a swollen icon.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `level` | `int *` |  |  |
| `paints` | `unsigned long *` |  |  |

---

<a id="desktop_shortcuts_draw"></a>

### `desktop_shortcuts_draw`

`function` | [kernel/vga_fb.c:5486](../../kernel/vga_fb.c#L5486)

```c
void desktop_shortcuts_draw(void)
```

Draw all shortcut icons and labels onto the framebuffer.

> **Inherited:** Documentation from [`desktop_shortcuts_draw`](#desktop_shortcuts_draw) (headers/desktop_shortcuts.h:86).

*Called by:* [`vga_fb_draw_desktop`](#vga_fb_draw_desktop)

---

<a id="vga_fb_overlay_paint"></a>

### `vga_fb_overlay_paint`

`function` | [kernel/vga_fb.c:5563](../../kernel/vga_fb.c#L5563)

```c
void vga_fb_overlay_paint(int x, int y, int w, int h, void (*paint)(void))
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

> **Inherited:** Documentation from [`vga_fb_overlay_paint`](#vga_fb_overlay_paint) (headers/vga_fb.h:377).

*Calls:* [`cursor_erase`](headers.kernel.vga_cursor.h.md#cursor_erase), [`spin_restore_irq`](headers.spinlock.h.md#spin_restore_irq), [`spin_save_irq`](headers.spinlock.h.md#spin_save_irq), [`void`](progs.doomgeneric.r_main.h.md#void)

---

<a id="command"></a>

### `command`

`function` | [kernel/vga_fb.c:5609](../../kernel/vga_fb.c#L5609)

```c
* its launch command (config-driven, covers apps that never set a window * title);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `driven` | `config-` |  |  |
| `title` | `covers apps that never set a window *` |  |  |

**Returns:** `* its launch`

*Calls:* [`desktop_shortcuts_load`](#desktop_shortcuts_load)

---

<a id="desktop_shortcuts_hit_test"></a>

### `desktop_shortcuts_hit_test`

`function` `const` | [kernel/vga_fb.c:5635](../../kernel/vga_fb.c#L5635)

```c
const char *desktop_shortcuts_hit_test(int mx, int my)
```

Handle a left-click at (mx, my).

Returns the command string if the click hit an icon, or NULL otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mx` | `int` |  |  |
| `my` | `int` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`desktop_shortcuts_hit_test`](#desktop_shortcuts_hit_test) (headers/desktop_shortcuts.h:90).

---

<a id="pointer"></a>

### `pointer`

`function` | [kernel/vga_fb.c:5698](../../kernel/vga_fb.c#L5698)

```c
* tiled window floats it at native size under the pointer (the grab point * keeps its relative position along the title);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `title` | `the grab point * keeps its relative position along the` |  |  |

**Returns:** `* tiled window floats it at size under the`

---

<a id="vga_fb_wait_tick"></a>

### `vga_fb_wait_tick`

`function` | [kernel/vga_fb.c:5810](../../kernel/vga_fb.c#L5810)

```c
void vga_fb_wait_tick(void)
```

Docstring: Drive the desktop from a kernel wait loop.

While the shell waits for a foreground process nothing else runs vga_fb_mouse_tick: the timer ISR drives it only for the pid-0 exec frame (user_program_active) and the shell's input loop is not running, so the pointer, taskbar and window controls froze for the whole run. The loop calls this between yields; it ticks at the ISR's cadence and stands down whenever the ISR owns the desktop, so the two never run the tick concurrently.

---

<a id="vga_fb_poll_tick"></a>

### `vga_fb_poll_tick`

`function` | [kernel/vga_fb.c:5814](../../kernel/vga_fb.c#L5814)

```c
void vga_fb_poll_tick(void)
```

The same whoever owns the desktop, for a port whose timer interrupt does not run it.

> **Inherited:** Documentation from [`vga_fb_poll_tick`](#vga_fb_poll_tick) (headers/vga_fb.h:323).

---

<a id="vga_fb_mouse_tick"></a>

### `vga_fb_mouse_tick`

`function` | [kernel/vga_fb.c:5824](../../kernel/vga_fb.c#L5824)

```c
void vga_fb_mouse_tick(void)
```

Docstring: Per-tick mouse dispatch over unified geometry and events.

---

<a id="path"></a>

### `path`

`function` | [kernel/vga_fb.c:5846](../../kernel/vga_fb.c#L5846)

```c
* present path (blit_gfx_buf) is the sole cursor painter. The tick * used to share the sprite state with it and raced every present * (~60fps vs 25Hz): stale restores painted trails and flicker, worst
```

**Returns:** `* present`

---

<a id="state"></a>

### `state`

`function` | [kernel/vga_fb.c:5978](../../kernel/vga_fb.c#L5978)

```c
* ignores the button state (the arming press is consumed) and settles * once on expiry, so t...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `consumed` | `the arming press is` |  |  |

**Returns:** `* ignores the button`

---

<a id="vga_fb_mouse_init"></a>

### `vga_fb_mouse_init`

`function` | [kernel/vga_fb.c:6059](../../kernel/vga_fb.c#L6059)

```c
void vga_fb_mouse_init(void)
```

---

<a id="vga_fb_history_page"></a>

### `vga_fb_history_page`

`function` | [kernel/vga_fb.c:6118](../../kernel/vga_fb.c#L6118)

```c
void vga_fb_history_page(int dir)
```

Docstring: Page the terminal history by one screen (dir -1 up, +1 down).

The framebuffer terminal keeps its own logical ring, so the page keys move that viewport; the legacy VGA scrollback ring only serves the text-mode console, where the framebuffer terminal does not exist.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `int` |  |  |

---

<a id="vga_fb_init"></a>

### `vga_fb_init`

`function` | [kernel/vga_fb.c:6130](../../kernel/vga_fb.c#L6130)

```c
void vga_fb_init(void)
```

---- Public API ----

> **Inherited:** Documentation from [`vga_fb_init`](#vga_fb_init) (headers/vga_fb.h:232).

---

## Macros

<a id="fbt"></a>

### `FBT`

`macro` | [kernel/vga_fb.c:191](../../kernel/vga_fb.c#L191)

```c
#define FBT
```

---

<a id="lg_line"></a>

### `LG_LINE`

`macro` | [kernel/vga_fb.c:336](../../kernel/vga_fb.c#L336)

```c
#define LG_LINE(a)
```

---

<a id="term_scroll_ticks"></a>

### `TERM_SCROLL_TICKS`

`macro` | [kernel/vga_fb.c:476](../../kernel/vga_fb.c#L476)

```c
#define TERM_SCROLL_TICKS
```

Scrolling output repaints the terminal at most once per this many ticks (docs/spec/performance.md, "Scrolling console output").

In between the text is only recorded and term_stale is set; vga_fb_term_flush repaints.

---

<a id="gfx_src_idx"></a>

### `GFX_SRC_IDX`

`macro` | [kernel/vga_fb.c:630](../../kernel/vga_fb.c#L630)

```c
#define GFX_SRC_IDX
```

Persistent graphics layer: a private copy of the last presented SOURCE frame (the back-buffer bytes, before scaling), not of the screen pixels.

A desktop redraw (Alt+Tab, tile, drag, taskbar tick) wipes the whole framebuffer, which used to bury any program that only composites on input — vedit/Nuklear sit blocked in read with no next frame coming, so the window vanished until the next keypress. draw_desktop re-composes this copy on top after the terminals, at the CURRENT view: because the copy is the unscaled source, the same frame re-renders correctly when the window is re-tiled, maximized or animated between two rects, which a screen-pixel copy could never do. One fixed buffer sized for the largest source (the RGB Nuklear buffer), allocated once on the first present and never freed: no alloc/free race between the syscall present path and the ISR-driven desktop tick, and no UAF. The copy is taken right after the present reads the back-buffer, so a program rendering its next frame can never tear what the desktop re-shows. Validity resets on mode-on so a new program never flashes the previous one.

---

<a id="gfx_src_rgb"></a>

### `GFX_SRC_RGB`

`macro` | [kernel/vga_fb.c:631](../../kernel/vga_fb.c#L631)

```c
#define GFX_SRC_RGB
```

---

<a id="gfx_src_xrgb"></a>

### `GFX_SRC_XRGB`

`macro` | [kernel/vga_fb.c:632](../../kernel/vga_fb.c#L632)

```c
#define GFX_SRC_XRGB
```

---

<a id="gfx_cursor_idle_ticks"></a>

### `GFX_CURSOR_IDLE_TICKS`

`macro` | [kernel/vga_fb.c:659](../../kernel/vga_fb.c#L659)

```c
#define GFX_CURSOR_IDLE_TICKS
```

Docstring: Hide the pointer over a fullscreen app after this many idle timer ticks (100 Hz), so a game plays without a stray arrow.

---

<a id="gfx_cursor_follow_ticks"></a>

### `GFX_CURSOR_FOLLOW_TICKS`

`macro` | [kernel/vga_fb.c:665](../../kernel/vga_fb.c#L665)

```c
#define GFX_CURSOR_FOLLOW_TICKS
```

Docstring: Timer ticks (100 Hz) without a present after which the desktop tick moves the pointer itself in graphics mode.

An app that presents only on damage (the FreeDom browser idles on a static page) would otherwise freeze the arrow wherever its last frame left it.

---

<a id="gfx_prog_len"></a>

### `GFX_PROG_LEN`

`macro` | [kernel/vga_fb.c:737](../../kernel/vga_fb.c#L737)

```c
#define GFX_PROG_LEN
```

Compositor identity for the taskbar button: basename of the program that composited last.

The shell records its fg launch name; the syscall layer attributes every background frame to procs[current_pid].name, so the button always shows whoever is actually on screen (last frame wins, same as the pixels). Matched against the shortcut COMMANDS from etc/shortcuts — never against a hardcoded app list. Cleared with the graphics mode.

---

<a id="win_def_cols"></a>

### `WIN_DEF_COLS`

`macro` | [kernel/vga_fb.c:1070](../../kernel/vga_fb.c#L1070)

```c
#define WIN_DEF_COLS
```

Default non-fullscreen terminal window geometry.

The shell runs in a movable window: a title bar on top, a scrollbar on its right edge and text below. The defaults are clamped to the framebuffer so the window always fits (a small screen degrades to a near-fullscreen window).

---

<a id="win_def_rows"></a>

### `WIN_DEF_ROWS`

`macro` | [kernel/vga_fb.c:1071](../../kernel/vga_fb.c#L1071)

```c
#define WIN_DEF_ROWS
```

---

<a id="win_def_x"></a>

### `WIN_DEF_X`

`macro` | [kernel/vga_fb.c:1072](../../kernel/vga_fb.c#L1072)

```c
#define WIN_DEF_X
```

---

<a id="win_def_y_px"></a>

### `WIN_DEF_Y_PX`

`macro` | [kernel/vga_fb.c:1073](../../kernel/vga_fb.c#L1073)

```c
#define WIN_DEF_Y_PX
```

---

<a id="wm_max_terms"></a>

### `WM_MAX_TERMS`

`macro` | [kernel/vga_fb.c:1104](../../kernel/vga_fb.c#L1104)

```c
#define WM_MAX_TERMS
```

---- Multi-window manager (Alt-Tab focus + Super-Tab tiling) ----

Up to WM_MAX_TERMS terminal windows share one shell engine: the globals
above always mirror the FOCUSED window, so every terminal function below
keeps working untouched. tw_park/tw_unpark copy the whole window state
(geometry + logical ring + active line + cursor) between the globals and
the per-window slot. The second window's ring lives on the kernel heap
(64 KB: a static would blow the USER_LOAD_BASE .bss budget); window 0
keeps the historical static ring. Focus ids: 0/1 = terminals,
WM_FOCUS_GFX = a composited graphics window. The shell parks its input
line per window through shell_focus_park/restore (kernel.h), so each
terminal keeps its own half-typed command across Alt-Tab. History and
cwd stay shared; running a program blocks both windows (one exec
engine), documented in CLAUDE.md. While split, window 0 also snapshots
to the heap: its slot borrows the static ring, which IS the live one,
so sharing it would merge both windows' content and alias park's copy.
Close drops the snapshot and re-homes window 0 on the static ring.

---

<a id="wm_eline_sz"></a>

### `WM_ELINE_SZ`

`macro` | [kernel/vga_fb.c:1106](../../kernel/vga_fb.c#L1106)

```c
#define WM_ELINE_SZ
```

---

<a id="fb_offset"></a>

### `FB_OFFSET`

`macro` | [kernel/vga_fb.c:1834](../../kernel/vga_fb.c#L1834)

```c
#define FB_OFFSET(x,y)
```

---

<a id="wall_levels"></a>

### `WALL_LEVELS`

`macro` | [kernel/vga_fb.c:2065](../../kernel/vga_fb.c#L2065)

```c
#define WALL_LEVELS
```

Docstring: Levels per channel of the wallpaper colour cube, and colours the desktop palette defines.

---

<a id="desk_pal_size"></a>

### `DESK_PAL_SIZE`

`macro` | [kernel/vga_fb.c:2066](../../kernel/vga_fb.c#L2066)

```c
#define DESK_PAL_SIZE
```

---

<a id="text_bg_none"></a>

### `TEXT_BG_NONE`

`macro` | [kernel/vga_fb.c:2223](../../kernel/vga_fb.c#L2223)

```c
#define TEXT_BG_NONE
```

Docstring: Background index meaning "leave the pixel alone": glyph pixels only, so text can sit on a gradient or translucent surface.

---

<a id="dock_glow_pad"></a>

### `DOCK_GLOW_PAD`

`macro` | [kernel/vga_fb.c:2365](../../kernel/vga_fb.c#L2365)

```c
#define DOCK_GLOW_PAD
```

Docstring: Profile card geometry: padding, avatar ring width, margin from the screen corner and the name column width in characters.

---

<a id="profile_pad"></a>

### `PROFILE_PAD`

`macro` | [kernel/vga_fb.c:2366](../../kernel/vga_fb.c#L2366)

```c
#define PROFILE_PAD
```

---

<a id="profile_ring"></a>

### `PROFILE_RING`

`macro` | [kernel/vga_fb.c:2367](../../kernel/vga_fb.c#L2367)

```c
#define PROFILE_RING
```

---

<a id="profile_margin"></a>

### `PROFILE_MARGIN`

`macro` | [kernel/vga_fb.c:2368](../../kernel/vga_fb.c#L2368)

```c
#define PROFILE_MARGIN
```

---

<a id="profile_text_cols"></a>

### `PROFILE_TEXT_COLS`

`macro` | [kernel/vga_fb.c:2369](../../kernel/vga_fb.c#L2369)

```c
#define PROFILE_TEXT_COLS
```

---

<a id="gfx_heal_ticks"></a>

### `GFX_HEAL_TICKS`

`macro` | [kernel/vga_fb.c:3073](../../kernel/vga_fb.c#L3073)

```c
#define GFX_HEAL_TICKS
```

Docstring: Ticks between presents that repaint everything whether or not it changed: whatever drew over the window without saying so is healed.

---

<a id="tb_gfx_title_px"></a>

### `TB_GFX_TITLE_PX`

`macro` | [kernel/vga_fb.c:3319](../../kernel/vga_fb.c#L3319)

```c
#define TB_GFX_TITLE_PX
```

Widest title shown on the running-app taskbar button, in pixels.

*Calls:* [`settings_clock_chars`](headers.settings.h.md#settings_clock_chars), [`ui_text_width`](headers.ui_font.h.md#ui_text_width)

---

<a id="jelly_block"></a>

### `JELLY_BLOCK`

`macro` | [kernel/vga_fb.c:3979](../../kernel/vga_fb.c#L3979)

```c
#define JELLY_BLOCK
```

---- Wobbly windows (wm_jelly.h) ----

Dragging a window kicks a spring mesh against the motion; the finished
frame is then presented through that mesh, so the far corners lag the
grab point and swing home after the drop. The effect owns no heap: the
desktop tick runs from the timer interrupt, and the kernel heap has no
lock, so an allocation here could land in the middle of another one.
Instead the composition leaves the window untouched in the shadow,
records the rect (jelly_arm), and the present (fb_present_shadow) copies
everything outside the wobble band as usual and then writes the band
straight to the framebuffer, row by row, sampling the window pixels from
the shadow through the mesh. Pixels of the old window rect that no
displaced pixel covers show the wallpaper (windows paint over the dock
and wallpaper, so that is what they hid). One static row buffer is the
only storage. Outside the settle the mesh is at rest and nothing is
armed, so the end state is byte-identical with the effect on or off;
8-bit modes and `fx off` keep the flat drag.

---

<a id="jelly_substeps"></a>

### `JELLY_SUBSTEPS`

`macro` | [kernel/vga_fb.c:3980](../../kernel/vga_fb.c#L3980)

```c
#define JELLY_SUBSTEPS
```

---

<a id="jelly_row_max"></a>

### `JELLY_ROW_MAX`

`macro` | [kernel/vga_fb.c:3981](../../kernel/vga_fb.c#L3981)

```c
#define JELLY_ROW_MAX
```

---

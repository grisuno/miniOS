# API (page 6 of 22)
Previous: [API_p5.md](API_p5.md)

## headers/vga_fb.h
Depends on: `headers/wm_notify.h`, `progs/minios_abi.h`
Imported by: `drivers/kbd.c`, `drivers/usbhid.c`, `kernel.c`, `kernel/console.c`, `kernel/console_in.c`, `kernel/exec.c`, `kernel/loader.c`, `kernel/minifetch.c`, `kernel/mm/cow.c`, `kernel/mm/paging.c`, `kernel/panic.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `kernel/vga_cursor.c`, `kernel/vga_fb.c`, `kernel/vga_fx.c`, `progs/src/freedom_wl.c`
- `fb_bytes_per_pixel` (function) `headers/vga_fb.h:30` `int fb_bytes_per_pixel(void);` -- Bytes per framebuffer pixel derived from fb_bpp (1 for 8-bit, 3 for 24, * 4 for 32).
- `vga_fb_read_rgb` (function) `headers/vga_fb.h:34` `unsigned long vga_fb_read_rgb(int x, int y);` -- Read one desktop pixel as packed 0x00RRGGBB (palette-resolved in 8-bit mode, native in true color).
- `vga_fb_set_gfx_palette` (function) `headers/vga_fb.h:38` `void vga_fb_set_gfx_palette(const unsigned char *pal);` -- Store the graphics program's 768-byte palette (SYS_PALETTE).
- `vga_fb_boot_config` (function) `headers/vga_fb.h:40` `void vga_fb_boot_config(void);`
- `SYS_DOOM_FRAME` (function) `headers/vga_fb.h:44` `* and calls SYS_DOOM_FRAME (211) to have the kernel composite it onto the * desktop at its native resolution, so the...`
- `SYS_NK_FRAME` (function) `headers/vga_fb.h:63` `* SYS_NK_FRAME (220);`
- `vga_fb_blit_nk_window` (function) `headers/vga_fb.h:75` `void vga_fb_blit_nk_window(void);` -- RGB companion buffer (3 bytes per pixel, R,G,B order, NK_W x NK_H).
- `vga_fb_blit_nk_rgb_window` (function) `headers/vga_fb.h:76` `void vga_fb_blit_nk_rgb_window(void);`
- `below` (function) `headers/vga_fb.h:99` `* file below (800x600 RGB PNG on the ramdisk, produced by * tools/gen_desktop_pngs.py) is decoded once per boot via...`
- `vga_fb_init` (function) `headers/vga_fb.h:177` `void vga_fb_init(void);` -- A scrollback line can be up to the widest terminal (TERM_MAX_COLS), and a long logical line that wrapped across...
- `vga_fb_term_ring_init` (function) `headers/vga_fb.h:182` `void vga_fb_term_ring_init(void);` -- Feed one completed console line into the terminal history (the text-mode console has no other history) and page that...
- `vga_fb_term_feed` (function) `headers/vga_fb.h:183` `void vga_fb_term_feed(const char *line, int len);`
- `vga_fb_history_page` (function) `headers/vga_fb.h:184` `void vga_fb_history_page(int dir);`
- `vga_fb_clear` (function) `headers/vga_fb.h:185` `void vga_fb_clear(void);`
- `vga_fb_pixel` (function) `headers/vga_fb.h:186` `void vga_fb_pixel(int x, int y, uint8_t color);`
- `vga_fb_rect` (function) `headers/vga_fb.h:187` `void vga_fb_rect(int x, int y, int w, int h, uint8_t color);`
- `vga_fb_pixel_rgb` (function) `headers/vga_fb.h:189` `void vga_fb_pixel_rgb(int x, int y, uint8_t r, uint8_t g, uint8_t b);` -- Feed one completed console line into the terminal history (the text-mode console has no other history) and page that...
- `vga_fb_rect_rgb` (function) `headers/vga_fb.h:190` `void vga_fb_rect_rgb(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);`
- `vga_fb_char` (function) `headers/vga_fb.h:191` `void vga_fb_char(int col, int row, char c, uint8_t fg, uint8_t bg);`
- `vga_fb_str` (function) `headers/vga_fb.h:192` `void vga_fb_str(int col, int row, const char *s, uint8_t fg, uint8_t bg);`
- `vga_fb_putc_term` (function) `headers/vga_fb.h:193` `void vga_fb_putc_term(char c);`
- `vga_fb_puts_term` (function) `headers/vga_fb.h:194` `void vga_fb_puts_term(const char *s);`
- `term_clear` (function) `headers/vga_fb.h:195` `void term_clear(void);`
- `vga_fb_text_cursor` (function) `headers/vga_fb.h:196` `void vga_fb_text_cursor(int col);`
- `vga_fb_hide_text_cursor` (function) `headers/vga_fb.h:197` `void vga_fb_hide_text_cursor(void);`
- `fb_read_packed` (function) `headers/vga_fb.h:200` `unsigned long fb_read_packed(int x, int y);` -- Packed-pixel primitives (0x00RRGGBB): the cursor layer draws through * these so it never touches raw framebuffer...
- `fb_write_packed` (function) `headers/vga_fb.h:201` `void fb_write_packed(int x, int y, unsigned long rgb);`
- `vga_fb_draw_desktop` (function) `headers/vga_fb.h:202` `void vga_fb_draw_desktop(void);`
- `vga_fb_toggle_fullscreen` (function) `headers/vga_fb.h:203` `void vga_fb_toggle_fullscreen(void);`
- `vga_fb_move_terminal` (function) `headers/vga_fb.h:204` `void vga_fb_move_terminal(int dx, int dy);`
- `vga_fb_snap_window` (function) `headers/vga_fb.h:205` `void vga_fb_snap_window(int zone);`
- `vga_fb_resize` (function) `headers/vga_fb.h:206` `void vga_fb_resize(int dcols, int drows);`
- `vga_fb_reset_default` (function) `headers/vga_fb.h:207` `void vga_fb_reset_default(void);`
- `vga_fb_toggle_minimize` (function) `headers/vga_fb.h:208` `void vga_fb_toggle_minimize(void);`
- `vga_fb_is_minimized` (function) `headers/vga_fb.h:209` `int vga_fb_is_minimized(void);`
- `vga_fb_is_fullscreen` (function) `headers/vga_fb.h:210` `int vga_fb_is_fullscreen(void);`
- `vga_fb_gfx_set_fullscreen` (function) `headers/vga_fb.h:218` `int vga_fb_gfx_set_fullscreen(int on);` -- Graphics window view (headers/wm_gfxview.h owns the math).
- `vga_fb_gfx_set_hidden` (function) `headers/vga_fb.h:219` `int vga_fb_gfx_set_hidden(int hide);`
- `vga_fb_gfx_view_name` (function) `headers/vga_fb.h:220` `const char *vga_fb_gfx_view_name(void);`
- `vga_fb_gfx_origin` (function) `headers/vga_fb.h:221` `void vga_fb_gfx_origin(int *x, int *y);`
- `vga_fb_gfx_map_mouse` (function) `headers/vga_fb.h:222` `void vga_fb_gfx_map_mouse(int *x, int *y);`
- `fb_write_row_packed` (function) `headers/vga_fb.h:224` `void fb_write_row_packed(int x, int y, const unsigned int *src, int n);` -- Graphics window view (headers/wm_gfxview.h owns the math).
- `fb_read_row_packed` (function) `headers/vga_fb.h:225` `void fb_read_row_packed(int x, int y, unsigned int *dst, int n);`
- `vga_fb_close_active` (function) `headers/vga_fb.h:226` `int vga_fb_close_active(void);`
- `vga_fb_focus_next` (function) `headers/vga_fb.h:230` `void vga_fb_focus_next(void);` -- Multi-window manager: Alt-Tab focus cycle, Super-Tab tiling, second * terminal.
- `vga_fb_focus_id` (function) `headers/vga_fb.h:231` `int vga_fb_focus_id(int id);`
- `vga_fb_focus_get` (function) `headers/vga_fb.h:232` `int vga_fb_focus_get(void);`
- `vga_fb_focus_event` (function) `headers/vga_fb.h:235` `const wm_notify_event_t *vga_fb_focus_event(void);` -- Focus event bus (wm_notify.h): last move for serial-observable state, * plus programmatic reporting for focus moves...
- `vga_fb_focus_report` (function) `headers/vga_fb.h:236` `void vga_fb_focus_report(int before, int source);`
- `vga_fb_theme_name` (function) `headers/vga_fb.h:237` `int vga_fb_theme_name(char *dst, int cap);`
- `vga_fb_ps2_owner` (function) `headers/vga_fb.h:243` `int vga_fb_ps2_owner(int pid);` -- PS/2 ownership for pid: 1 when pid may consume the keyboard port.
- `vga_fb_nterms_get` (function) `headers/vga_fb.h:244` `int vga_fb_nterms_get(void);`
- `vga_fb_term_split` (function) `headers/vga_fb.h:245` `int vga_fb_term_split(void);`
- `vga_fb_term_close_focused` (function) `headers/vga_fb.h:246` `int vga_fb_term_close_focused(void);`
- `vga_fb_tile_all` (function) `headers/vga_fb.h:247` `void vga_fb_tile_all(void);`
- `vga_fb_layout_set` (function) `headers/vga_fb.h:248` `int vga_fb_layout_set(int mode);`
- `vga_fb_layout_cycle` (function) `headers/vga_fb.h:249` `void vga_fb_layout_cycle(void);`
- `vga_fb_layout_get` (function) `headers/vga_fb.h:250` `int vga_fb_layout_get(void);`
- `vga_fb_layout_name` (function) `headers/vga_fb.h:251` `const char *vga_fb_layout_name(void);`
- `vga_fb_list_windows` (function) `headers/vga_fb.h:252` `void vga_fb_list_windows(void);`
- `wm_close_pending` (function) `headers/vga_fb.h:253` `int wm_close_pending(void);`
- `wm_clear_close` (function) `headers/vga_fb.h:254` `void wm_clear_close(void);`
- `wm_gfx_mode_active` (function) `headers/vga_fb.h:255` `int wm_gfx_mode_active(void);`
- `vga_fb_mouse_tick` (function) `headers/vga_fb.h:256` `void vga_fb_mouse_tick(void);`
- `vga_fb_wait_tick` (function) `headers/vga_fb.h:260` `void vga_fb_wait_tick(void);` -- Desktop tick for a kernel wait loop (foreground process wait, mrun): runs vga_fb_mouse_tick at DESKTOP_TICK_INTERVAL...
- `vga_fb_mouse_init` (function) `headers/vga_fb.h:261` `void vga_fb_mouse_init(void);`
- `dock_bounce_counts` (function) `headers/vga_fb.h:264` `void dock_bounce_counts(unsigned long *kicks, unsigned long *paints);` -- Dock click bounce (Mac style): arm count and strip repaints while live, * for the serial-observable proof (`wm...
- `dock_click_count` (function) `headers/vga_fb.h:265` `void dock_click_count(unsigned long *edges);`
- `dock_pending_active` (function) `headers/vga_fb.h:266` `int dock_pending_active(void);`
- `dock_mag_counts` (function) `headers/vga_fb.h:269` `void dock_mag_counts(int *level, unsigned long *paints);` -- Fluid dock magnification (headers/wm_dock.h): live bell level * (0..WM_DOCK_LEVEL_ONE) and the strip repaints that...
- `chrome_blur_counts` (function) `headers/vga_fb.h:272` `void chrome_blur_counts(int *active, unsigned long *panels);` -- Frosted glass (headers/wm_blur.h): whether translucent panels blur their * backdrop right now and how many have...
- `pixels` (function) `headers/vga_fb.h:276` `* are heap buffers of packed pixels (fb_read_packed order), 0 on OOM or a * degenerate rect. A disabled effect or a...`
- `vga_fx_enabled` (function) `headers/vga_fb.h:280` `int vga_fx_enabled(void);`
- `vga_fx_snap_rect` (function) `headers/vga_fb.h:281` `unsigned int *vga_fx_snap_rect(int x, int y, int w, int h);`
- `vga_fx_restore_rect` (function) `headers/vga_fb.h:282` `void vga_fx_restore_rect(int x, int y, int w, int h, const unsigned int *buf);`
- `vga_fx_free` (function) `headers/vga_fb.h:283` `void vga_fx_free(unsigned int *buf);`
- `vga_fx_melt_rect` (function) `headers/vga_fb.h:284` `void vga_fx_melt_rect(int x, int y, int w, int h, const unsigned int *oldb, const unsigned int *newb);`
- `vga_fx_melt_from_black` (function) `headers/vga_fb.h:286` `void vga_fx_melt_from_black(int x, int y, int w, int h, const unsigned int *newb);`
- `vga_fx_burn_rect` (function) `headers/vga_fb.h:287` `void vga_fx_burn_rect(int x, int y, int w, int h, const unsigned int *oldb, const unsigned int *newb, int stride);`
- `vga_fx_genie_rect` (function) `headers/vga_fb.h:289` `void vga_fx_genie_rect(int wx, int wy, int ww, int wh, int tx, int ty, const unsigned int *bgb, const unsigned int...`
- `vga_fb_set_gfx_mode` (function) `headers/vga_fb.h:303` `void vga_fb_set_gfx_mode(int on);` -- Graphics-mode pointer.

## headers/vga_fx.h
Imported by: `kernel/vga_fb.c`, `kernel/vga_fx.c`, `tests/test_fx.c`
- `vga_fx_rand` (function) `headers/vga_fx.h:30` `static inline unsigned long vga_fx_rand(unsigned long *s)` -- typedef struct { int step_px; int frame_ms; int max_delay; unsigned long seed; } vga_fx_config_t; /** Docstring...
- `vga_fx_init_cols` (function) `headers/vga_fx.h:47` `static inline int vga_fx_init_cols(const vga_fx_config_t *cfg, int *cols, int w)` -- Docstring: Seed consecutive column fronts with staggered delays.
- `vga_fx_advance` (function) `headers/vga_fx.h:71` `static inline int vga_fx_advance(const vga_fx_config_t *cfg, int *cols, int w, int h)` -- Docstring: Advance every column front one melt frame. * Returns 1 when every front reached the rect bottom, 0 otherwise.
- `vga_fx_front` (function) `headers/vga_fx.h:97` `static inline int vga_fx_front(int col_y, int h)` -- done = 0; } else if (cols[i] < h) { int dy = (cols[i] < 16) ? cols[i] + 1 : step; cols[i] += dy; if (cols[i] > h) {...
- `vga_fx_clamp_rect` (function) `headers/vga_fx.h:109` `static inline int vga_fx_clamp_rect(int *x, int *y, int *w, int *h, int fb_w, int fb_h)` -- /** Docstring: Rows [0, front) of one column already show the new frame. static inline int vga_fx_front(int col_y...
- `vga_fx_smooth` (function) `headers/vga_fx.h:177` `static inline int vga_fx_smooth(int q)` -- Docstring: Integer smoothstep of q in [0, PROG_ONE]: slow start, slow * end, the ease every genie row follows.
- `vga_fx_hash2` (function) `headers/vga_fx.h:191` `static inline unsigned long vga_fx_hash2(int x, int y, unsigned long seed)` -- static inline int vga_fx_smooth(int q) { long v; if (q <= 0) { return 0; } if (q >= VGA_FX_PROG_ONE) { return...
- `vga_fx_noise` (function) `headers/vga_fx.h:204` `static inline int vga_fx_noise(int x, int y, int cell, unsigned long seed)` -- Docstring: Bilinear value noise in [0, 255] over cells of `cell` pixels * (x and y non-negative).
- `vga_fx_burn_span` (function) `headers/vga_fx.h:230` `static inline int vga_fx_burn_span(const vga_fx_motion_t *cfg)` -- Docstring: Total progress the burn runs over: the climb, the noise * spread and the flame thickness.
- `vga_fx_burn_threshold` (function) `headers/vga_fx.h:241` `static inline int vga_fx_burn_threshold(const vga_fx_motion_t *cfg, int lx, int ly, int w, int h)` -- Docstring: Ignition time of window pixel (lx, ly) of a w x h window: the bottom ignites first and the front climbs...
- `vga_fx_burn_pixel` (function) `headers/vga_fx.h:260` `static inline int vga_fx_burn_pixel(const vga_fx_motion_t *cfg, int thr, int prog, int *heat)` -- Docstring: What one pixel shows at progress `prog` given its ignition time: *heat is the flame overlay strength (0...
- `vga_fx_fire_color` (function) `headers/vga_fx.h:289` `static inline unsigned int vga_fx_fire_color(int heat)` -- Docstring: Flame colour (0x00RRGGBB) of a heat: dark red embers up * through red, orange and yellow to a white-hot core.
- `vga_fx_mix` (function) `headers/vga_fx.h:319` `static inline unsigned int vga_fx_mix(unsigned int a, unsigned int b, int alpha)` -- } t = ((heat - seg * VGA_FX_HEAT_STEP) * 256) / VGA_FX_HEAT_STEP; if (t > 256) { t = 256; } for (i = 0; i < 3; i++)...
- `vga_fx_burn_compose` (function) `headers/vga_fx.h:340` `static inline unsigned int vga_fx_burn_compose(unsigned int base, int heat)` -- Docstring: Final pixel of a burn: the base frame pixel under the flame overlay, whose opacity grows with the square...
- `longer` (function) `headers/vga_fx.h:353` `* longer (the lag), every row follows the same smoothstep toward the
 * target and narrows to gen...`

## headers/vma.h
Imported by: `headers/kernel.h`, `headers/sched.h`, `headers/spawn.h`, `kernel/spawn.c`, `tests/test_fault.c`, `tests/test_vma.c`, `tests/test_vma_bench.c`, `vma.c`
- `vma_tree_init` (function) `headers/vma.h:64` `void vma_tree_init(void);`
- `vma_tree_insert` (function) `headers/vma.h:65` `vma_node_t *vma_tree_insert(vma_node_t **root, unsigned long base, unsigned long len);`
- `vma_tree_find` (function) `headers/vma.h:66` `vma_node_t *vma_tree_find(vma_node_t *root, unsigned long base);`
- `vma_tree_find_containing` (function) `headers/vma.h:67` `vma_node_t *vma_tree_find_containing(vma_node_t *root, unsigned long va);`
- `vma_tree_delete` (function) `headers/vma.h:68` `int vma_tree_delete(vma_node_t **root, unsigned long base);`
- `vma_ctx_init` (function) `headers/vma.h:69` `void vma_ctx_init(vma_ctx_t *c, vma_node_t *pool);`
- `vma_ctx_bind` (function) `headers/vma.h:70` `void vma_ctx_bind(vma_ctx_t *c);`
- `vma_ctx_save` (function) `headers/vma.h:71` `void vma_ctx_save(vma_ctx_t *c);`
- `vma_view_save` (function) `headers/vma.h:86` `void vma_view_save(vma_view_t *v);`
- `vma_view_load` (function) `headers/vma.h:87` `void vma_view_load(const vma_view_t *v);`
- `vma_ctx_alloc` (function) `headers/vma.h:90` `vma_ctx_t *vma_ctx_alloc(void);` -- Heap-backed contexts live in sched.c (vma.c stays host-testable): * alloc returns a fresh context with a private...
- `vma_ctx_free` (function) `headers/vma.h:91` `void vma_ctx_free(vma_ctx_t *c);`

## headers/wm_blur.h
Imported by: `kernel/vga_fb.c`, `tests/test_blur.c`
- `wm_blur_config_valid` (function) `headers/wm_blur.h:50` `static inline int wm_blur_config_valid(const wm_blur_config_t *cfg)` -- Docstring: Default frost: two passes of a 9-pixel box (radius 4), a triangle kernel 17 pixels wide that hides text...
- `wm_blur_line_len` (function) `headers/wm_blur.h:58` `static inline unsigned long wm_blur_line_len(int w, int h)` -- Docstring: Scratch entries wm_blur_rect needs for a w by h rect: one * full line in either direction.
- `wm_blur_recip` (function) `headers/wm_blur.h:68` `static inline unsigned long wm_blur_recip(int win)` -- Docstring: Reciprocal of a window of win pixels, rounded up, in * WM_BLUR_RECIP_SHIFT fixed point.
- `wm_blur_edge` (function) `headers/wm_blur.h:84` `static inline int wm_blur_edge(int i, int n)` -- Docstring: Rounded average of a channel sum over win pixels through * the reciprocal: equals (sum + win / 2) / win...
- `wm_blur_line` (function) `headers/wm_blur.h:93` `static inline void wm_blur_line(unsigned int *px, long stride, int n, int radius,
               ...` -- Docstring: Box-blur one line of n pixels spaced stride entries apart, in place. line is a scratch of at least n...

## headers/wm_chrome.h
Imported by: `kernel/vga_fb.c`, `tests/test_chrome.c`
- `wm_chrome_isqrt` (function) `headers/wm_chrome.h:41` `static inline unsigned long wm_chrome_isqrt(unsigned long v)` -- Docstring: Default chrome: 8 px soft shadow offset 2/4 px at 110/255, 4 px corners (an 8 px title strip cannot carry...
- `wm_chrome_clamp` (function) `headers/wm_chrome.h:61` `static inline int wm_chrome_clamp(int v)` -- } while (bit != 0) { if (v >= r + bit) { v -= r + bit; r = (r >> 1) + bit; } else { r >>= 1; } bit >>= 2; } return...
- `wm_chrome_blend_channel` (function) `headers/wm_chrome.h:67` `static inline int wm_chrome_blend_channel(int dst, int src, int alpha)` -- r >>= 1; } bit >>= 2; } return r; } /** Docstring: Clamp a channel to 0..255. static inline int wm_chrome_clamp(int...
- `wm_chrome_blend` (function) `headers/wm_chrome.h:76` `static inline unsigned long wm_chrome_blend(unsigned long dst, unsigned long src, int alpha)` -- { return v < 0 ?
- `wm_chrome_shift` (function) `headers/wm_chrome.h:85` `static inline unsigned long wm_chrome_shift(unsigned long px, int delta)` -- src = wm_chrome_clamp(src); return (src * a + dst * (255 - a) + 127) / 255; } /** Docstring: Blend a packed src...
- `wm_chrome_gradient` (function) `headers/wm_chrome.h:95` `static inline unsigned long wm_chrome_gradient(unsigned long base, int row, int span,
           ...` -- Docstring: Vertical gradient row: lighter by lift at row 0, darker by * sink at the last row of span rows, linear in...
- `by` (function) `headers/wm_chrome.h:107` `* The shadow is the window rect shifted by (dx,dy);`
- `wm_chrome_shadow_alpha` (function) `headers/wm_chrome.h:110` `static inline int wm_chrome_shadow_alpha(const wm_chrome_config_t *cfg, int px, int py,
         ...` -- Docstring: Shadow alpha for pixel (px,py) of a window at (rx,ry,rw,rh).
- `wm_chrome_corner_coverage` (function) `headers/wm_chrome.h:141` `static inline int wm_chrome_corner_coverage(int radius, int x, int y)` -- Docstring: Coverage 0..255 of pixel (x,y) inside a rounded corner of the given radius.
- `wm_chrome_disc_coverage` (function) `headers/wm_chrome.h:162` `static inline int wm_chrome_disc_coverage(int radius, int x, int y)` -- Docstring: Coverage 0..255 of pixel (x,y) of a disc of the given radius inscribed in a 2*radius square, anti-aliased...

## headers/wm_dock.h
Imported by: `kernel/vga_fb.c`, `tests/test_dock.c`
- `wm_dock_abs` (function) `headers/wm_dock.h:46` `static inline long wm_dock_abs(long v)` -- Docstring: Centralized magnification configuration, no magic numbers: resting size, size under the pointer, and the...
- `wm_dock_level_clamp` (function) `headers/wm_dock.h:52` `static inline int wm_dock_level_clamp(long level)` -- icon is back to its resting size. typedef struct { int base; int peak; int reach; } wm_dock_config_t; /** Docstring...
- `wm_dock_level` (function) `headers/wm_dock.h:61` `static inline int wm_dock_level(int from, int rising, unsigned long elapsed,
                    ...` -- Docstring: Magnification level after elapsed ticks of a ramp that started at from: rising toward WM_DOCK_LEVEL_ONE...
- `wm_dock_mag_size` (function) `headers/wm_dock.h:78` `static inline int wm_dock_mag_size(const wm_dock_config_t *cfg, long dist, int level)` -- Docstring: Size of an icon whose centre lies dist pixels from the pointer, at the given level.
- `wm_dock_src_coord` (function) `headers/wm_dock.h:104` `static inline long wm_dock_src_coord(int o, int d, int s)` -- Docstring: Source coordinate, in 8.8 fixed point, that destination pixel o of a d-pixel span maps to in an s-texel span.
- `wm_dock_sample` (function) `headers/wm_dock.h:120` `static inline unsigned long wm_dock_sample(const unsigned char *rgba, int sw, int sh,
           ...` -- Docstring: Bilinear sample of destination pixel (ox,oy) of an sw by sh RGBA source scaled to dw by dh.

## headers/wm_events.h
Depends on: `headers/drivers/modifiers.h`
Imported by: `drivers/kbd.c`, `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_is_click_edge` (function) `headers/wm_events.h:52` `static inline int wm_is_click_edge(const wm_event_config_t *cfg, int prev_buttons, int curr_buttons)` -- int button; int wheel; } wm_event_t; /** Docstring: Centralized event translator configuration. typedef struct { int...
- `wm_is_release_edge` (function) `headers/wm_events.h:59` `static inline int wm_is_release_edge(const wm_event_config_t *cfg, int prev_buttons, int curr_but...` -- int wheel_step; } wm_event_config_t; /** Docstring: Default event configuration matching the PS/2 mouse path....
- `wm_translate_event` (function) `headers/wm_events.h:66` `static inline wm_event_t wm_translate_event(const wm_event_config_t *cfg, const wm_mouse_t *prev,...` -- static inline int wm_is_click_edge(const wm_event_config_t *cfg, int prev_buttons, int curr_buttons) { int mask =...
- `wm_event_suppresses_drag` (function) `headers/wm_events.h:104` `static inline int wm_event_suppresses_drag(const wm_event_t *evt)` -- return evt; } if (curr->wheel != 0) { evt.type = WM_EVT_SCROLL; return evt; } if (curr->x != prev->x || curr->y !=...
- `wm_combo_lookup` (function) `headers/wm_events.h:201` `static inline int wm_combo_lookup(int alt, int altgr, int sup, int e0, int sc, int path, int *zon...` -- {1, 0, 1, WM_SC_HOME, WM_PATH_COOKED, WM_COMBO_SNAP, WM_SNAP_TOP_LEFT}, {1, 0, 1, WM_SC_END, WM_PATH_COOKED...
- `wm_combo_lookup_mods` (function) `headers/wm_events.h:238` `static inline int wm_combo_lookup_mods(const modifier_state_t *st, int e0, int sc, int path, int ...` -- continue; } if (!(WM_COMBOS[i].paths & path)) { continue; } if (zone_out != 0) { zone_out = WM_COMBOS[i].zone; }...

## headers/wm_focus.h
Depends on: `headers/wm_window.h`
Imported by: `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_focus_selectable` (function) `headers/wm_focus.h:23` `static inline int wm_focus_selectable(const wm_focus_state_t *st, int id)` -- #ifndef WM_FOCUS_H #define WM_FOCUS_H #include "wm_window.h" /** Docstring: Focus state snapshot consumed by every...
- `wm_focus_next` (function) `headers/wm_focus.h:38` `static inline int wm_focus_next(const wm_focus_state_t *st)` -- { if (st == 0) { return 0; } if (id == WM_WINDOW_GFX_ID) { return st->gfx_active ?
- `wm_focus_set` (function) `headers/wm_focus.h:55` `static inline int wm_focus_set(const wm_focus_state_t *st, int id)` -- int i; if (st == 0) { return 0; } for (i = 0; i < 4; i++) { flat[i] = 0; } for (i = 0; i < st->nterms && i < 4; i++)...

## headers/wm_geom.h
Imported by: `headers/wm_window.h`, `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_rect_valid` (function) `headers/wm_geom.h:33` `static inline int wm_rect_valid(const wm_rect_t *r)` -- } wm_geom_config_t; /** Docstring: Default geometry matching the kernel 8x8 font layout. #define...
- `wm_rect_contains` (function) `headers/wm_geom.h:39` `static inline int wm_rect_contains(const wm_rect_t *r, int px, int py)` -- typedef struct { int x; int y; int w; int h; } wm_rect_t; /** Docstring: True when the rectangle can contain any...
- `wm_title_bar_rect` (function) `headers/wm_geom.h:48` `static inline wm_rect_t wm_title_bar_rect(const wm_geom_config_t *cfg, int px, int py, int w)` -- { return r != 0 && r->w > 0 && r->h > 0; } /** Docstring: True when point px,py lies inside rectangle r. static...
- `wm_content_rect` (function) `headers/wm_geom.h:59` `static inline wm_rect_t wm_content_rect(const wm_geom_config_t *cfg, int px, int py, int w, int h)` -- } /** Docstring: Title bar strip for a window at px,py with total width w. static inline wm_rect_t...
- `wm_scrollbar_rect` (function) `headers/wm_geom.h:71` `static inline wm_rect_t wm_scrollbar_rect(const wm_geom_config_t *cfg, int px, int py, int conten...` -- /** Docstring: Text content area below the title bar. static inline wm_rect_t wm_content_rect(const wm_geom_config_t...
- `wm_hit_title_bar` (function) `headers/wm_geom.h:84` `static inline int wm_hit_title_bar(const wm_geom_config_t *cfg, int wx, int wy, int w, int px, in...` -- /** Docstring: Scrollbar strip at the right edge of the content area. static inline wm_rect_t...
- `wm_clamp_point` (function) `headers/wm_geom.h:91` `static inline void wm_clamp_point(int *px, int *py, int fb_w, int fb_h)` -- r.y = py + th; r.w = sw; r.h = content_h > 0 ? content_h : 0; return r; } /** Docstring: True when point px,py hits...

## headers/wm_gfxview.h
Imported by: `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_gfxview_mode_name` (function) `headers/wm_gfxview.h:64` `static inline const char *wm_gfxview_mode_name(int mode)` -- Docstring: One computed view: frame (chrome plus content area), * title strip height (0 in fullscreen) and the...
- `wm_gfxview_dims_ok` (function) `headers/wm_gfxview.h:79` `static inline int wm_gfxview_dims_ok(int w, int h)` -- { switch (mode) { case WM_GFXVIEW_FLOAT: return "floating"; case WM_GFXVIEW_TILED: return "tiled"; case...
- `Downscale` (function) `headers/wm_gfxview.h:88` `* Downscale (fit below 1x) always takes the exact fit. Returns 1 on
 * success, 0 on degenerate i...`
- `wm_gfxview_clamp` (function) `headers/wm_gfxview.h:134` `static inline void wm_gfxview_clamp(wm_gfxview_rect_t *r, int fb_w, int fb_h)` -- Docstring: Clamp a rect inside the framebuffer by moving, then by * shrinking when it is larger than the screen.
- `wm_gfxview_place_content` (function) `headers/wm_gfxview.h:160` `static inline int wm_gfxview_place_content(const wm_gfxview_config_t *cfg, int sw, int sh,
      ...` -- r->x = fb_w - r->w; } if (r->y + r->h > fb_h) { r->y = fb_h - r->h; } if (r->x < 0) { r->x = 0; } if (r->y < 0) {...
- `wm_gfxview_map_point` (function) `headers/wm_gfxview.h:255` `static inline int wm_gfxview_map_point(const wm_gfxview_t *v, int sw, int sh,
                   ...` -- Docstring: Map a framebuffer point into back-buffer space.
- `wm_gfxview_ease` (function) `headers/wm_gfxview.h:291` `static inline long wm_gfxview_ease(int t, int n, long den)` -- Docstring: Ease-out cubic progress in [0, den] for step t of n.
- `wm_gfxview_lerp_rect` (function) `headers/wm_gfxview.h:313` `static inline int wm_gfxview_lerp_rect(const wm_gfxview_rect_t *a, const wm_gfxview_rect_t *b,
  ...` -- return 0; } inv = (long)(n - t); r = den - (den * inv * inv * inv) / ((long)n * (long)n * (long)n); if (r < 0) { r =...
- `wm_gfxview_rect_same` (function) `headers/wm_gfxview.h:336` `static inline int wm_gfxview_rect_same(const wm_gfxview_rect_t *a, const wm_gfxview_rect_t *b)` -- out->x = a->x + (int)(((long)(b->x - a->x) * p) / den); out->y = a->y + (int)(((long)(b->y - a->y) * p) / den)...

## headers/wm_jelly.h
Imported by: `kernel/vga_fb.c`, `tests/test_jelly.c`
- `wm_jelly_clamp` (function) `headers/wm_jelly.h:59` `static inline int wm_jelly_clamp(int v, int lim)` -- Docstring: Default feel: period near 18 frames, damping ratio near 0.25, a move also launches the nodes at 43% of...
- `wm_jelly_abs` (function) `headers/wm_jelly.h:71` `static inline int wm_jelly_abs(int v)` -- /** Docstring: Clamp v to plus or minus lim. static inline int wm_jelly_clamp(int v, int lim) { if (v > lim) {...
- `wm_jelly_reset` (function) `headers/wm_jelly.h:77` `static inline void wm_jelly_reset(wm_jelly_t *j)` -- } if (v < -lim) { return -lim; } return v; } /** Docstring: Absolute value. static inline int wm_jelly_abs(int v) {...
- `wm_jelly_neighbours` (function) `headers/wm_jelly.h:130` `static inline int wm_jelly_neighbours(const int *d, int r, int c)` -- for (c = 0; c < WM_JELLY_GRID; c++) { int i = r * WM_JELLY_GRID + c; int px = (c * (w - 1)) / (WM_JELLY_GRID - 1)...
- `wm_jelly_step` (function) `headers/wm_jelly.h:155` `static inline void wm_jelly_step(const wm_jelly_config_t *cfg, wm_jelly_t *j)` -- Docstring: Advance the mesh one frame: spring toward home, coupling * toward the neighbour average, velocity...
- `wm_jelly_at_rest` (function) `headers/wm_jelly.h:186` `static inline int wm_jelly_at_rest(const wm_jelly_config_t *cfg, const wm_jelly_t *j)` -- Docstring: 1 when every node is within the rest thresholds in both * displacement and velocity; null input reads as...
- `wm_jelly_sample` (function) `headers/wm_jelly.h:203` `static inline void wm_jelly_sample(const wm_jelly_t *j, int x, int y, int w, int h,
             ...` -- Docstring: Displacement in whole pixels at window point (x, y) of a * w x h window, bilinear over the grid.

## headers/wm_layout.h
Imported by: `kernel/shell.c`, `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_layout_mode_name` (function) `headers/wm_layout.h:57` `static inline const char *wm_layout_mode_name(int mode)` -- /** Docstring: Default layout matching the legacy two terminal split. #define WM_LAYOUT_CONFIG_DEFAULT { 0, 4, 2...
- `wm_layout_mode_valid` (function) `headers/wm_layout.h:76` `static inline int wm_layout_mode_valid(int mode)` -- case WM_LAYOUT_BSP: return "bsp"; case WM_LAYOUT_CASCADE: return "cascade"; case WM_LAYOUT_FIBONACCI: return...
- `wm_layout_clamp_cell` (function) `headers/wm_layout.h:82` `static inline int wm_layout_clamp_cell(wm_layout_cell_t *cell, int max_cols, int max_rows)` -- case WM_LAYOUT_FULLSCREEN: return "fullscreen"; default: return 0; } } /** Docstring: True when mode is a selectable...
- `wm_layout_fullscreen_cell` (function) `headers/wm_layout.h:118` `static inline int wm_layout_fullscreen_cell(int max_cols, int max_rows, wm_layout_cell_t *out)` -- } if (cell->rows < 1) { cell->rows = 1; } if (cell->x + cell->cols > max_cols) { cell->cols = max_cols - cell->x; }...
- `wm_layout_compute_tile` (function) `headers/wm_layout.h:135` `static inline int wm_layout_compute_tile(const wm_layout_window_t *wins, int nwin, int max_cols, ...` -- return 0; } if (max_cols <= 0 || max_rows <= 0) { return 0; } out->x = 0; out->y = 0; out->cols = max_cols...
- `wm_layout_compute_bsp` (function) `headers/wm_layout.h:182` `static inline int wm_layout_compute_bsp(const wm_layout_window_t *wins, int nwin, int max_cols, i...` -- } base = max_rows / nwin; rem = max_rows - base * nwin; for (i = 0; i < nwin; i++) { out[i].x = 0; out[i].y = i *...
- `wm_layout_compute_cascade` (function) `headers/wm_layout.h:250` `static inline int wm_layout_compute_cascade(const wm_layout_config_t *cfg, const wm_layout_window...` -- } out[i].x = rx; out[i].y = ry; out[i].cols = rw; out[i].rows = half; out[i].fullscreen = 0; ry = ry + half; rh = rh...
- `wm_layout_compute_fibonacci` (function) `headers/wm_layout.h:285` `static inline int wm_layout_compute_fibonacci(const wm_layout_config_t *cfg, const wm_layout_wind...` -- out[i].cols = max_cols - ox; out[i].rows = max_rows - oy; out[i].fullscreen = 0; if (out[i].cols < 1) { out[i].cols...
- `wm_layout_compute` (function) `headers/wm_layout.h:361` `static inline int wm_layout_compute(const wm_layout_config_t *cfg, const wm_layout_window_t *wins...` -- } out[i].x = rx; out[i].y = ry; out[i].cols = rw; out[i].rows = cut; out[i].fullscreen = 0; ry = ry + cut; rh = rh...
- `wm_layout_same` (function) `headers/wm_layout.h:443` `static inline int wm_layout_same(const wm_layout_cell_t *a, const wm_layout_cell_t *b, int n)` -- } if (n != nc) { return 0; } for (i = 0; i < nc; i++) { if (!wm_layout_clamp_cell(&cells[i], max_cols, max_rows)) {...

## headers/wm_notify.h
Imported by: `headers/vga_fb.h`, `kernel/shell.c`, `kernel/vga_fb.c`, `tests/test_notify.c`
- `wm_notify_reset` (function) `headers/wm_notify.h:51` `static inline void wm_notify_reset(wm_notify_bus_t *bus)` -- /** Docstring: Focus listener, runs synchronously inside emit. typedef void (*wm_notify_handler_t)(const...
- `wm_notify_subscribe` (function) `headers/wm_notify.h:66` `static inline int wm_notify_subscribe(wm_notify_bus_t *bus,
                                     ...` -- { int i; if (bus == 0) return; for (i = 0; i < WM_NOTIFY_MAX_HANDLERS; i++) bus->handlers[i] = 0; bus->count = 0...
- `wm_notify_emit` (function) `headers/wm_notify.h:76` `static inline void wm_notify_emit(wm_notify_bus_t *bus,
                                  const w...` -- bus->has_event = 0; } /** Docstring: Register one listener, -1 when full or null. static inline int...
- `wm_notify_last` (function) `headers/wm_notify.h:90` `static inline const wm_notify_event_t *wm_notify_last(
    const wm_notify_bus_t *bus)` -- static inline void wm_notify_emit(wm_notify_bus_t *bus, const wm_notify_event_t *event) { int i; if (bus == 0 ||...
- `wm_notify_src_name` (function) `headers/wm_notify.h:98` `static inline const char *wm_notify_src_name(int source)` -- } bus->last = *event; bus->has_event = 1; } /** Docstring: Last emitted event, 0 when none was ever emitted. static...

## headers/wm_render.h
Depends on: `headers/wm_window.h`
Imported by: `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_build_render_plan` (function) `headers/wm_render.h:39` `static inline int wm_build_render_plan(const wm_render_config_t *cfg, const int *present, int nte...` -- typedef struct { wm_layer_t layer; int id; } wm_render_item_t; /** Docstring: Centralized render pipeline...

## headers/wm_tiling.h
Imported by: `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_tile_layout` (function) `headers/wm_tiling.h:22` `static inline int wm_tile_layout(const int *present, int nterms, int gfx_active, int max_cols, in...` -- #ifndef WM_TILING_H #define WM_TILING_H /** Docstring: Terminal cell in character units. typedef struct { int x; int...

## headers/wm_window.h
Depends on: `headers/wm_geom.h`
Imported by: `headers/wm_focus.h`, `headers/wm_render.h`, `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_window_active` (function) `headers/wm_window.h:41` `static inline int wm_window_active(const wm_window_t *w)` -- /** Docstring: Unified window descriptor in framebuffer pixels. typedef struct { wm_window_kind_t kind; int id; int...
- `wm_window_rect` (function) `headers/wm_window.h:47` `static inline wm_rect_t wm_window_rect(const wm_window_t *w)` -- int y; int w; int h; int present; int minimized; } wm_window_t; /** Docstring: True when the window can receive...
- `wm_window_contains` (function) `headers/wm_window.h:58` `static inline int wm_window_contains(const wm_window_t *w, int px, int py)` -- } /** Docstring: Rectangle covering the whole window including decorations. static inline wm_rect_t...
- `wm_window_title_hits` (function) `headers/wm_window.h:68` `static inline int wm_window_title_hits(const wm_geom_config_t *cfg, const wm_window_t *w, int px,...` -- return r; } /** Docstring: True when point px,py hits the window body or decorations. static inline int...
- `wm_focus_next_id` (function) `headers/wm_window.h:77` `static inline int wm_focus_next_id(const int *present, int nterms, int gfx_active, int focus)` -- } return wm_rect_contains(&r, px, py); } /** Docstring: True when point px,py hits the window title bar. static...
- `wm_paint_order` (function) `headers/wm_window.h:114` `static inline int wm_paint_order(const int *present, int nterms, int focus, int *order, int cap)` -- return focus; } for (k = 0; k < n; k++) { if (ids[k] == focus) { at = k; } } if (at < 0) { return ids[0]; } return...

## headers/zip.h
Imported by: `kernel/shell.c`, `kernel/syscalls.c`
- `miniz` (function) `headers/zip.h:6` `* * The shell builtins over miniz (see zip.c) are declared here so kernel.c's * shell dispatcher can route the...`
- `shell_cmd_zip` (function) `headers/zip.h:15` `void shell_cmd_zip(int argc, char **argv);`

## kernel.c
Depends on: `headers/abi.h`, `headers/acpi_hw.h`, `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/cpu_setup.h`, `headers/arch/x86/msr.h`, `headers/block.h`, `headers/drivers/ahci.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/xhci.h`, `headers/ide.h`, `headers/minifs.h`, `headers/net.h`, `headers/pcache.h`, `headers/sb16.h`, `headers/sched.h`, `headers/smp.h`, `headers/syscall_asm.h`, `headers/tty.h`, `headers/vga_fb.h`
- `table` (function) `kernel.c:107` `* Symbol table (for resolving program references) * ================================================================...`
- `syscall_init` (function) `kernel.c:120` `void syscall_init(void)`
- `ksyscall` (function) `kernel.c:133` `extern long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);`
- `kstack` (function) `kernel.c:149` `* Reading gs:8 instead resolves every thread to the wrong kstack (0 on * the BSP, 1 on APs): harmless while a single...`
- `ms` (function) `kernel.c:188` `* 0 ms (TSC ticks since power-on divided down, still monotonic);`
- `bootlog_mark` (function) `kernel.c:195` `void bootlog_mark(const char *name)`
- `bootlog_report` (function) `kernel.c:202` `void bootlog_report(void)`
- `tty_console_putc` (function) `kernel.c:211` `static void tty_console_putc(int c)` -- if (bootlog_n < 0 || bootlog_n >= BOOTLOG_MAX) return; bootlog_name[bootlog_n] = name; bootlog_ms[bootlog_n] = ms...
- `tty_console_sig_pgrp` (function) `kernel.c:215` `static void tty_console_sig_pgrp(int pgid, int sig)` -- ISIG hook: a signal character on the console tty goes to the * foreground process group, not to the reader's queue.
- `size` (function) `kernel.c:279` `* image size (see kernel.ld);`
- `tables` (function) `kernel.c:301` `* tables (already built above) for its uncached register window and the
     * heap for its rings...`

## kernel/abi.c
Depends on: `headers/abi.h`
- `abi_parse_num` (function) `kernel/abi.c:20` `static int abi_parse_num(const char **pp, const char *end, unsigned long *out)` -- order, junk, overflow, missing newline) fails closed as BAD_FORMAT.
- `abi_verify` (function) `kernel/abi.c:38` `int abi_verify(const char *text, long version, unsigned long checksum)` -- return 0; while (p < end && *p >= '0' && *p <= '9') { unsigned digit = (unsigned)(*p - '0'); if (v >...
- `abi_check_manifest` (function) `kernel/abi.c:74` `int abi_check_manifest(void)` -- p += 2; if (!abi_parse_num(&p, end, &c)) return ABI_BAD_FORMAT; if (p + 1 != end || *p != '\n') return...

## kernel/acpi.c
Depends on: `headers/acpi.h`
- `rd16` (function) `kernel/acpi.c:69` `static uint16_t rd16(const uint8_t *p)` -- #define AML_NAME_OP             0x08u #define AML_ROOT_PREFIX         0x5Cu #define AML_PACKAGE_OP          0x12u...
- `rd32` (function) `kernel/acpi.c:73` `static uint32_t rd32(const uint8_t *p)`
- `rd64` (function) `kernel/acpi.c:78` `static uint64_t rd64(const uint8_t *p)`
- `bytes_eq` (function) `kernel/acpi.c:83` `static int bytes_eq(const uint8_t *a, const char *b, uint32_t n)` -- static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | ((uint16_t)p[1] << 8)); } static uint32_t...
- `acpi_checksum` (function) `kernel/acpi.c:90` `uint8_t acpi_checksum(const void *p, uint32_t len)`
- `acpi_rsdp_valid` (function) `kernel/acpi.c:98` `int acpi_rsdp_valid(const void *p, uint32_t avail)`
- `acpi_rsdp_scan` (function) `kernel/acpi.c:111` `long acpi_rsdp_scan(const void *buf, uint32_t len)`
- `aml_slp_elem` (function) `kernel/acpi.c:124` `static int aml_slp_elem(const uint8_t *aml, uint32_t len, uint32_t *pos,
                        ...` -- Docstring: Decode one AML integer element at aml[*pos] (bounded by `len`) into a SLP_TYP value.
- `acpi_s5_from_aml` (function) `kernel/acpi.c:150` `int acpi_s5_from_aml(const uint8_t *aml, uint32_t len,
                     uint8_t *typa, uint8_...`
- `acpi_pm1_sleep_value` (function) `kernel/acpi.c:183` `uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ)`
- `table_view` (function) `kernel/acpi.c:193` `static const uint8_t *table_view(uint64_t phys, acpi_view_fn view, void *ctx,
                   ...` -- Docstring: View and validate a whole SDT at `phys`: header readable, length within [ACPI_HEADER_LEN...
- `add_cpu` (function) `kernel/acpi.c:212` `static void add_cpu(acpi_info_t *out, uint32_t apic_id, uint32_t uid,
                    uint32_...` -- Docstring: Record an enabled processor once, by APIC id.
- `parse_madt` (function) `kernel/acpi.c:229` `static void parse_madt(const uint8_t *t, uint32_t len, acpi_info_t *out)` -- Docstring: Walk the MADT entries.
- `fadt_port` (function) `kernel/acpi.c:278` `static uint32_t fadt_port(const uint8_t *t, uint32_t len, uint32_t off32,
                       ...` -- Docstring: Port address of a FADT PM block: the 32-bit field, or the * extended GAS when the 32-bit one is zero and...
- `parse_fadt` (function) `kernel/acpi.c:290` `static void parse_fadt(const uint8_t *t, uint32_t len, acpi_info_t *out)` -- Docstring: Port address of a FADT PM block: the 32-bit field, or the * extended GAS when the 32-bit one is zero and...
- `note_table` (function) `kernel/acpi.c:320` `static void note_table(acpi_info_t *out, const uint8_t *sig)` -- if (len >= ACPI_FADT_RESET_VAL_OFF + 1u && (out->fadt_flags & ACPI_FADT_RESET_REG_SUP)) { out->reset_supported = 1...
- `acpi_parse` (function) `kernel/acpi.c:329` `int acpi_parse(uint64_t rsdp_phys, acpi_view_fn view, void *ctx,
               acpi_info_t *out)`

## kernel/acpi_hw.c
Depends on: `headers/acpi.h`, `headers/acpi_hw.h`, `headers/arch/x86/boot/bootdefs.h`
- `map` (function) `kernel/acpi_hw.c:16` `* identity map (PDPT slot 0);`
- `acpi_kernel_view` (function) `kernel/acpi_hw.c:51` `static const void *acpi_kernel_view(uint64_t phys, uint32_t len, void *ctx)` -- Docstring: acpi_view_fn for the kernel: identity map below the limit, a * cached uncached device window above it, 0...
- `acpi_scan_low` (function) `kernel/acpi_hw.c:79` `static unsigned long acpi_scan_low(unsigned long start, unsigned long end)` -- Docstring: Scan [start, end) of low memory for an RSDP; returns its * physical address or 0.
- `acpi_locate_rsdp` (function) `kernel/acpi_hw.c:89` `static unsigned long acpi_locate_rsdp(void)` -- Docstring: The RSDP candidate in search order: UEFI handoff, the first KB of the EBDA, the BIOS ROM window.
- `acpi_init` (function) `kernel/acpi_hw.c:116` `int acpi_init(void)`
- `acpi_platform` (function) `kernel/acpi_hw.c:129` `const acpi_info_t *acpi_platform(void)`
- `acpi_wait_ms` (function) `kernel/acpi_hw.c:134` `static void acpi_wait_ms(unsigned long ms)` -- kprintf("acpi: no RSDP found, legacy platform defaults\n"); return 0; } kprintf("acpi: rev %u oem %s via %s, %u...
- `acpi_enter_acpi_mode` (function) `kernel/acpi_hw.c:142` `static int acpi_enter_acpi_mode(const acpi_info_t *a)` -- Docstring: Switch the chipset from legacy to ACPI mode through the SMI command port when SCI_EN is clear.
- `acpi_pm1_sleep` (function) `kernel/acpi_hw.c:158` `static void acpi_pm1_sleep(unsigned port, unsigned typ)` -- Docstring: Write SLP_TYP then SLP_TYP|SLP_EN to one PM1 control block, * preserving the other bits.
- `acpi_poweroff` (function) `kernel/acpi_hw.c:164` `int acpi_poweroff(void)`
- `acpi_reset` (function) `kernel/acpi_hw.c:178` `int acpi_reset(void)`
- `platform_poweroff` (function) `kernel/acpi_hw.c:195` `void platform_poweroff(void)`
- `platform_reboot` (function) `kernel/acpi_hw.c:203` `void platform_reboot(void)`
- `acpi_report` (function) `kernel/acpi_hw.c:223` `void acpi_report(void)` -- outb(PCI_RESET_PORT, PCI_RESET_HARD); acpi_wait_ms(ACPI_RESET_WAIT_MS); for (i = 0; i < KBC_DRAIN_SPINS &&...

## kernel/batch.c
Depends on: `headers/batch.h`
- `batch_exec` (function) `kernel/batch.c:19` `long batch_exec(const batch_op_t *ops, long *results, int count,
                int *completed, ...` -- Docstring: Run ops in order, storing one result per index.

## kernel/clip.c
- `clip_set` (function) `kernel/clip.c:25` `int clip_set(const char *data, unsigned long len)` -- Docstring: Replace the clipboard with len bytes from data.
- `clip_clear` (function) `kernel/clip.c:48` `void clip_clear(void)` -- Docstring: Copy the clipboard into out (cap bytes).
- `clip_len_get` (function) `kernel/clip.c:55` `int clip_len_get(void)` -- Docstring: Current length, or -1 when empty.

## kernel/console.c
Depends on: `headers/sched.h`, `headers/vga_fb.h`
- `vga_get_x` (function) `kernel/console.c:18` `int vga_get_x(void)`
- `vga_get_y` (function) `kernel/console.c:19` `int vga_get_y(void)`
- `vga_set_xy` (function) `kernel/console.c:20` `void vga_set_xy(int x, int y)`
- `vga_get_color` (function) `kernel/console.c:21` `char vga_get_color(void)`
- `vga_offset` (function) `kernel/console.c:23` `static inline unsigned vga_offset(int x, int y)`
- `vga_clear` (function) `kernel/console.c:25` `void vga_clear(void)`
- `vga_set_cursor` (function) `kernel/console.c:36` `void vga_set_cursor(int x, int y)`
- `vga_scroll` (function) `kernel/console.c:56` `void vga_scroll(void)`
- `vga_newline` (function) `kernel/console.c:75` `void vga_newline(void)`
- `vga_cursor_enable` (function) `kernel/console.c:81` `void vga_cursor_enable(int on)`
- `vga_raw_space` (function) `kernel/console.c:88` `static void vga_raw_space(void)`
- `redir_grow` (function) `kernel/console.c:110` `static int redir_grow(void)`
- `redirect_active` (function) `kernel/console.c:120` `int redirect_active(void)`
- `redirect_putc` (function) `kernel/console.c:122` `static int redirect_putc(char c)`
- `redirect_suspend` (function) `kernel/console.c:129` `int redirect_suspend(void)`
- `redirect_resume` (function) `kernel/console.c:135` `void redirect_resume(int was)`
- `redirect_begin` (function) `kernel/console.c:139` `int redirect_begin(void)`
- `redirect_commit` (function) `kernel/console.c:147` `int redirect_commit(const char *path, int append_mode)`
- `redirect_pending` (function) `kernel/console.c:185` `unsigned long redirect_pending(void)` -- Docstring: Bytes waiting in the capture, 0 when idle or overflowed.
- `redirect_take_into` (function) `kernel/console.c:196` `unsigned long redirect_take_into(char *dst, unsigned long cap,
        unsigned long *len_out)` -- Docstring: Drain the capture into the caller's arena memory instead of a fresh heap block.
- `redirect_discard` (function) `kernel/console.c:216` `void redirect_discard(void)` -- Docstring: Drop the capture without any allocation.
- `vga_line_feed` (function) `kernel/console.c:231` `static void vga_line_feed(void)` -- Text-mode console line buffer.
- `vga_putc` (function) `kernel/console.c:237` `void vga_putc(char c)`
- `vga_puts` (function) `kernel/console.c:283` `void vga_puts(const char *s)`
- `register_libc_symbols` (function) `kernel/console.c:287` `void register_libc_symbols(void)`

## kernel/console_in.c
Depends on: `headers/drivers/kbd.h`, `headers/drivers/usbhid.h`, `headers/drivers/xhci.h`, `headers/kernel/console_in.h`, `headers/pipe.h`, `headers/tty.h`, `headers/vga_fb.h`
- `console_stdin_push` (function) `kernel/console_in.c:33` `int console_stdin_push(const char *data, unsigned long len)` -- Pipeline stdin override (see console_in.h): heap buffer served ahead of every live source while set.
- `console_stdin_clear` (function) `kernel/console_in.c:47` `void console_stdin_clear(void)` -- int console_stdin_push(const char *data, unsigned long len) { unsigned long i; if (!data || len == 0u || len >...
- `console_stdin_active` (function) `kernel/console_in.c:57` `int console_stdin_active(void)` -- Docstring: True while a pipeline stdin buffer is installed (drained * or not).
- `pb_empty` (function) `kernel/console_in.c:61` `static int pb_empty(void)`
- `pb_count` (function) `kernel/console_in.c:62` `static int pb_count(void)`
- `pb_push_back` (function) `kernel/console_in.c:63` `static void pb_push_back(unsigned char c)`
- `pb_push_front` (function) `kernel/console_in.c:68` `static void pb_push_front(unsigned char c)`
- `pb_pop` (function) `kernel/console_in.c:73` `static int pb_pop(void)`
- `pb_peek` (function) `kernel/console_in.c:79` `static int pb_peek(void)`
- `console_ungetc` (function) `kernel/console_in.c:86` `void console_ungetc(unsigned char c)` -- Docstring: Push one byte back into the console FIFO; the next * console_getc/console_peek serves it first.
- `console_poll_usb` (function) `kernel/console_in.c:94` `static void console_poll_usb(void)` -- Docstring: Service the polled USB input path: drain the controller's event ring, then take one report from each...
- `console_ps2_live` (function) `kernel/console_in.c:107` `static int console_ps2_live(void)` -- Docstring: True when the PS/2 data port should be read.
- `raw_blocking_getc` (function) `kernel/console_in.c:119` `static int raw_blocking_getc(void)` -- Docstring: Next raw byte (kbd queue, then serial, then USB, then PS/2) without touching the pushback FIFO; blocks...
- `raw_try_getc` (function) `kernel/console_in.c:140` `static int raw_try_getc(void)` -- } console_poll_usb(); if (!kbd_q_empty()) return kbd_q_pop(); if (console_ps2_live()) { int c = kbd_read(); if (c >=...
- `ESC` (function) `kernel/console_in.c:158` `* The bound keeps a bare ESC (never completed into a sequence) from
 * hanging the reader. */
#de...`
- `consume_page_after_esc` (function) `kernel/console_in.c:179` `static int consume_page_after_esc(void)` -- Docstring: Called after an ESC byte has been read.
- `console_history_page` (function) `kernel/console_in.c:205` `void console_history_page(int dir)` -- Docstring: Page the console history by one screen (dir -1 up, +1 down).
- `console_getc` (function) `kernel/console_in.c:218` `int console_getc(void)` -- Docstring: Blocking read from either the PS/2 keyboard or COM1 serial line.
- `console_tty_read` (function) `kernel/console_in.c:249` `long console_tty_read(char *buf, unsigned cnt)` -- Docstring: fd-0 console read through the terminal line discipline.
- `console_peek` (function) `kernel/console_in.c:283` `int console_peek(void)` -- Docstring: Next buffered byte without consuming it, or -1 when nothing is available right now.
- `console_raw_try` (function) `kernel/console_in.c:296` `int console_raw_try(void)` -- Docstring: Raw console multiplexer for the GETC_RAW syscall.
- `console_raw_get` (function) `kernel/console_in.c:300` `int console_raw_get(void)`
- `console_job_try` (function) `kernel/console_in.c:307` `int console_job_try(void)` -- Docstring: GETC_RAW source for ring-3 background jobs.
- `console_job_get` (function) `kernel/console_in.c:317` `int console_job_get(void)` -- Docstring: GETC_RAW source for ring-3 background jobs.
- `scrollback_render` (function) `kernel/console_in.c:333` `static void scrollback_render(int voff, int total, const unsigned char *saved)`
- `sb_next` (function) `kernel/console_in.c:361` `static int sb_next(void)` -- Docstring: Reads the next scrollback key event: PageUp/PageDown navigate; any other key (or a non-page escape...
- `scrollback_view` (function) `kernel/console_in.c:371` `static void scrollback_view(int initial_dir)`

## kernel/cred.c
Depends on: `headers/cred.h`
- `cred_root` (function) `kernel/cred.c:11` `void cred_root(cred_t *c)`
- `cred_is_root` (function) `kernel/cred.c:23` `int cred_is_root(const cred_t *c)`
- `cred_setgroups` (function) `kernel/cred.c:27` `int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list)`
- `cred_in_group` (function) `kernel/cred.c:39` `int cred_in_group(const cred_t *c, uint32_t gid)`
- `cred_setuid` (function) `kernel/cred.c:47` `int cred_setuid(cred_t *c, uint32_t uid)`
- `cred_setgid` (function) `kernel/cred.c:63` `int cred_setgid(cred_t *c, uint32_t gid)`
- `cred_setreuid` (function) `kernel/cred.c:79` `int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid)`
- `cred_setregid` (function) `kernel/cred.c:92` `int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid)`
- `cred_setresuid` (function) `kernel/cred.c:105` `int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid)`
- `cred_setresgid` (function) `kernel/cred.c:121` `int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid)`
- `cred_setfsuid` (function) `kernel/cred.c:137` `uint32_t cred_setfsuid(cred_t *c, uint32_t uid)`
- `cred_setfsgid` (function) `kernel/cred.c:144` `uint32_t cred_setfsgid(cred_t *c, uint32_t gid)`
- `cred_apply` (function) `kernel/cred.c:151` `int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d,
               uint32...`
- `cred_exec` (function) `kernel/cred.c:175` `void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid,
               int setuid_bit, in...` -- Docstring: Exec-time id transition (users.md): a set-user-ID or set-group-ID image raises the effective and saved id...

## kernel/cvm_host.c
- `n_strcmp` (function) `kernel/cvm_host.c:22` `static int64_t n_strcmp(void *vm, int ac, uint64_t *av)`
- `n_strncmp` (function) `kernel/cvm_host.c:28` `static int64_t n_strncmp(void *vm, int ac, uint64_t *av)`
- `n_strcpy` (function) `kernel/cvm_host.c:35` `static int64_t n_strcpy(void *vm, int ac, uint64_t *av)`
- `n_strncpy` (function) `kernel/cvm_host.c:41` `static int64_t n_strncpy(void *vm, int ac, uint64_t *av)`
- `n_memcpy` (function) `kernel/cvm_host.c:48` `static int64_t n_memcpy(void *vm, int ac, uint64_t *av)`
- `n_memset` (function) `kernel/cvm_host.c:55` `static int64_t n_memset(void *vm, int ac, uint64_t *av)`
- `n_memmove` (function) `kernel/cvm_host.c:61` `static int64_t n_memmove(void *vm, int ac, uint64_t *av)`
- `n_memcmp` (function) `kernel/cvm_host.c:68` `static int64_t n_memcmp(void *vm, int ac, uint64_t *av)`
- `n_strchr` (function) `kernel/cvm_host.c:75` `static int64_t n_strchr(void *vm, int ac, uint64_t *av)`
- `n_strstr` (function) `kernel/cvm_host.c:81` `static int64_t n_strstr(void *vm, int ac, uint64_t *av)`
- `n_malloc` (function) `kernel/cvm_host.c:88` `static int64_t n_malloc(void *vm, int ac, uint64_t *av)`
- `n_free` (function) `kernel/cvm_host.c:93` `static int64_t n_free(void *vm, int ac, uint64_t *av)`
- `n_calloc` (function) `kernel/cvm_host.c:98` `static int64_t n_calloc(void *vm, int ac, uint64_t *av)`
- `n_realloc` (function) `kernel/cvm_host.c:106` `static int64_t n_realloc(void *vm, int ac, uint64_t *av)`
- `n_exit` (function) `kernel/cvm_host.c:114` `static int64_t n_exit(void *vm, int ac, uint64_t *av)`
- `n_fopen` (function) `kernel/cvm_host.c:121` `static int64_t n_fopen(void *vm, int ac, uint64_t *av)`
- `n_fclose` (function) `kernel/cvm_host.c:128` `static int64_t n_fclose(void *vm, int ac, uint64_t *av)`
- `n_fread` (function) `kernel/cvm_host.c:134` `static int64_t n_fread(void *vm, int ac, uint64_t *av)`
- `n_fwrite` (function) `kernel/cvm_host.c:141` `static int64_t n_fwrite(void *vm, int ac, uint64_t *av)`
- `n_fseek` (function) `kernel/cvm_host.c:148` `static int64_t n_fseek(void *vm, int ac, uint64_t *av)`
- `n_ftell` (function) `kernel/cvm_host.c:154` `static int64_t n_ftell(void *vm, int ac, uint64_t *av)`
- `n_rewind` (function) `kernel/cvm_host.c:160` `static int64_t n_rewind(void *vm, int ac, uint64_t *av)`
- `n_fputs` (function) `kernel/cvm_host.c:167` `static int64_t n_fputs(void *vm, int ac, uint64_t *av)`
- `n_fputc` (function) `kernel/cvm_host.c:173` `static int64_t n_fputc(void *vm, int ac, uint64_t *av)`
- `n_fgetc` (function) `kernel/cvm_host.c:179` `static int64_t n_fgetc(void *vm, int ac, uint64_t *av)`
- `n_ungetc` (function) `kernel/cvm_host.c:185` `static int64_t n_ungetc(void *vm, int ac, uint64_t *av)`
- `n_fflush` (function) `kernel/cvm_host.c:191` `static int64_t n_fflush(void *vm, int ac, uint64_t *av)`
- `n_putchar` (function) `kernel/cvm_host.c:197` `static int64_t n_putchar(void *vm, int ac, uint64_t *av)`
- `n_write` (function) `kernel/cvm_host.c:204` `static int64_t n_write(void *vm, int ac, uint64_t *av)`
- `n_read` (function) `kernel/cvm_host.c:213` `static int64_t n_read(void *vm, int ac, uint64_t *av)`
- `n_puts` (function) `kernel/cvm_host.c:228` `static int64_t n_puts(void *vm, int ac, uint64_t *av)`
- `n_atol` (function) `kernel/cvm_host.c:236` `static int64_t n_atol(void *vm, int ac, uint64_t *av)`
- `n_strtol` (function) `kernel/cvm_host.c:249` `static int64_t n_strtol(void *vm, int ac, uint64_t *av)`
- `n_stderr_addr` (function) `kernel/cvm_host.c:262` `static int64_t n_stderr_addr(void *vm, int ac, uint64_t *av)`
- `n_stdout_addr` (function) `kernel/cvm_host.c:267` `static int64_t n_stdout_addr(void *vm, int ac, uint64_t *av)`
- `n_stdin_addr` (function) `kernel/cvm_host.c:272` `static int64_t n_stdin_addr(void *vm, int ac, uint64_t *av)`
- `kout_char` (function) `kernel/cvm_host.c:288` `static void kout_char(void *ctx, char c)`
- `kout_uint` (function) `kernel/cvm_host.c:300` `static void kout_uint(void *ctx, unsigned long long v, int base, int upper)`
- `kformat` (function) `kernel/cvm_host.c:313` `static void kformat(void *ctx, const char *fmt, uint64_t *argv, int argc)`
- `n_fprintf` (function) `kernel/cvm_host.c:390` `static int64_t n_fprintf(void *vm, int ac, uint64_t *av)` -- Docstring: fprintf native.
- `n_printf` (function) `kernel/cvm_host.c:403` `static int64_t n_printf(void *vm, int ac, uint64_t *av)` -- vector. static int64_t n_fprintf(void *vm, int ac, uint64_t *av) { (void)vm; if (ac < 2) return -1; kout_sink k; k.f...
- `n_sprintf` (function) `kernel/cvm_host.c:418` `static int64_t n_sprintf(void *vm, int ac, uint64_t *av)` -- Docstring: sprintf native.
- `register_host_natives` (function) `kernel/cvm_host.c:452` `static void register_host_natives(CvmState *vm)`
- `cvm_main` (function) `kernel/cvm_host.c:497` `int cvm_main(int argc, char **argv)`

## kernel/ed25519.c
Depends on: `headers/sign.h`
- `ed_rotr` (function) `kernel/ed25519.c:84` `static ed_u64 ed_rotr(ed_u64 x, unsigned n)`
- `ed_sha_block` (function) `kernel/ed25519.c:89` `static void ed_sha_block(ed_sha *c, const unsigned char *p)` -- /** Docstring: Compressed base point: 0x58 then thirty-one 0x66. static const unsigned char ed_braw[32] = { 0x58...
- `ed_sha512_init` (function) `kernel/ed25519.c:147` `void ed_sha512_init(ed_sha *c)` -- b = a; a = t1 + t2; } c->h[0] += a; c->h[1] += b; c->h[2] += cc; c->h[3] += d; c->h[4] += e; c->h[5] += f; c->h[6]...
- `ed_sha512_update` (function) `kernel/ed25519.c:162` `void ed_sha512_update(ed_sha *c, const unsigned char *data, unsigned long len)` -- c->h[0] = 0x6a09e667f3bcc908ULL; c->h[1] = 0xbb67ae8584caa73bULL; c->h[2] = 0x3c6ef372fe94f82bULL; c->h[3] =...
- `ed_sha512_final` (function) `kernel/ed25519.c:188` `void ed_sha512_final(ed_sha *c, unsigned char out[64])` -- if ((unsigned long)take > left) take = (unsigned)left; for (k = 0; k < take; k++) c->buf[c->used + k] = data[i + k]...
- `ed_fe_copy` (function) `kernel/ed25519.c:214` `static void ed_fe_copy(ed_fe *r, const ed_fe *a)` -- for (k = 0; k < 8u; k++) c->buf[112u + k] = (unsigned char)(c->hi >> (56u - 8u * k)); for (k = 0; k < 8u; k++)...
- `ed_fe_zero` (function) `kernel/ed25519.c:222` `static void ed_fe_zero(ed_fe *r)` -- for (s = 0; s < 8u; s++) out[b + s] = (unsigned char)(c->h[i] >> (56u - 8u * s)); } } /** Docstring: Copy one field...
- `ed_fe_one` (function) `kernel/ed25519.c:230` `static void ed_fe_one(ed_fe *r)` -- r->v[1] = a->v[1]; r->v[2] = a->v[2]; r->v[3] = a->v[3]; } /** Docstring: Zero one field element. static void...
- `ed_fe_cmov` (function) `kernel/ed25519.c:238` `static void ed_fe_cmov(ed_fe *r, const ed_fe *b, unsigned flag)` -- r->v[1] = 0; r->v[2] = 0; r->v[3] = 0; } /** Docstring: One as a field element. static void ed_fe_one(ed_fe *r) {...
- `ed_fe_ge` (function) `kernel/ed25519.c:247` `static unsigned ed_fe_ge(const ed_fe *a, const ed_fe *b)` -- r->v[2] = 0; r->v[3] = 0; } /** Docstring: Constant-time select between two field elements. static void...
- `ed_fe_rawsub` (function) `kernel/ed25519.c:258` `static void ed_fe_rawsub(ed_fe *r, const ed_fe *a, const ed_fe *b)` -- } /** Docstring: 1 when a is at least b as 256-bit integers, else 0. static unsigned ed_fe_ge(const ed_fe *a, const...
- `ed_fe_add` (function) `kernel/ed25519.c:280` `static void ed_fe_add(ed_fe *r, const ed_fe *a, const ed_fe *b)` -- ed_u64 d2 = a->v[2] - bw1; ed_u64 c3 = (d2 > a->v[2]) ?
- `ed_fe_sub` (function) `kernel/ed25519.c:302` `static void ed_fe_sub(ed_fe *r, const ed_fe *a, const ed_fe *b)` -- c = (__uint128_t)a->v[2] + b->v[2] + (ed_u64)(c >> 64); t.v[2] = (ed_u64)c; c = (__uint128_t)a->v[3] + b->v[3] +...
- `ed_fe_fold` (function) `kernel/ed25519.c:344` `static void ed_fe_fold(ed_fe *r, ed_u64 w[8])` -- q.v[2] = ed_qq[2]; q.v[3] = ed_qq[3]; c = (__uint128_t)t.v[0] + q.v[0]; t.v[0] = (ed_u64)c; c = (__uint128_t)t.v[1]...
- `ed_fe_mul` (function) `kernel/ed25519.c:387` `static void ed_fe_mul(ed_fe *r, const ed_fe *a, const ed_fe *b)` -- back.v[0] = w[4] * 38u; back.v[1] = 0; back.v[2] = 0; back.v[3] = 0; ed_fe_add(&t, &t, &back); if (ed_fe_ge(&t, &q))...
- `ed_fe_sq` (function) `kernel/ed25519.c:416` `static void ed_fe_sq(ed_fe *r, const ed_fe *a)` -- } carry = acc; k = i + 4u; while (carry && k < 8u) { __uint128_t s = (__uint128_t)t[k] + (ed_u64)carry; t[k] =...
- `ed_fe_pow` (function) `kernel/ed25519.c:421` `static void ed_fe_pow(ed_fe *r, const ed_fe *a, const unsigned char *bits, unsigned nbits)` -- t[k] = (ed_u64)s; carry = s >> 64; k++; } } ed_fe_fold(r, t); } /** Docstring: r holds a squared mod q. static void...
- `ed_fe_inv` (function) `kernel/ed25519.c:438` `static void ed_fe_inv(ed_fe *r, const ed_fe *a)` -- Docstring: r holds one over a mod q via Fermat, exponent q minus 2.  * q minus 2 keeps bits 0, 1, 3 and 5..254 set...
- `ed_fe_frombytes` (function) `kernel/ed25519.c:449` `static void ed_fe_frombytes(ed_fe *r, const unsigned char b[32])` -- Docstring: r holds one over a mod q via Fermat, exponent q minus 2.  * q minus 2 keeps bits 0, 1, 3 and 5..254 set...
- `ed_fe_tobytes` (function) `kernel/ed25519.c:461` `static void ed_fe_tobytes(unsigned char b[32], const ed_fe *a)` -- /** Docstring: Load 32 little-endian bytes into a field element. static void ed_fe_frombytes(ed_fe *r, const...
- `ed_fe_eq` (function) `kernel/ed25519.c:470` `static unsigned ed_fe_eq(const ed_fe *a, const ed_fe *b)` -- r->v[i] = w; } } /** Docstring: Store a field element as 32 little-endian bytes. static void ed_fe_tobytes(unsigned...
- `ed_bytes_lt_q` (function) `kernel/ed25519.c:477` `static unsigned ed_bytes_lt_q(const unsigned char b[32])` -- unsigned k; for (i = 0; i < 4u; i++) for (k = 0; k < 8u; k++) b[i * 8u + k] = (unsigned char)(a->v[i] >> (8u * k))...
- `ed_scalar_lt_l` (function) `kernel/ed25519.c:495` `static unsigned ed_scalar_lt_l(const unsigned char b[32])` -- i--; if (i == 31u) qb = 0x7f; else if (i == 0u) qb = 0xed; else qb = 0xff; if (b[i] != qb) return (b[i] < qb) ?
- `ed_rem_sub` (function) `kernel/ed25519.c:517` `static void ed_rem_sub(ed_u64 r[5], const ed_u64 a[5], const ed_u64 b[5])` -- lb = (unsigned char)(ed_ll[1] >> (8u * (i - 8u))); else if (i < 24u) lb = 0; else if (i < 31u) lb = 0; else lb =...
- `ed_rem_ge` (function) `kernel/ed25519.c:545` `static unsigned ed_rem_ge(const ed_u64 a[5], const ed_u64 b[5])` -- ed_u64 c5 = (d3 > a[3]) ?
- `ed_mod_l` (function) `kernel/ed25519.c:557` `static void ed_mod_l(ed_fe *r, const unsigned char h[64])` -- /** Docstring: 1 when the 320-bit a holds at least b, else 0. static unsigned ed_rem_ge(const ed_u64 a[5], const...
- `ed_ge_copy` (function) `kernel/ed25519.c:596` `static void ed_ge_copy(ed_ge *r, const ed_ge *a)` -- if (ed_rem_ge(rem, lv)) { ed_rem_sub(tmp, rem, lv); for (nk = 0; nk < 5u; nk++) rem[nk] = tmp[nk]; } } } r->v[0] =...
- `ed_ge_cmov` (function) `kernel/ed25519.c:604` `static void ed_ge_cmov(ed_ge *r, const ed_ge *b, unsigned flag)` -- r->v[1] = rem[1]; r->v[2] = rem[2]; r->v[3] = rem[3]; } /** Docstring: Copy one extended point. static void...
- `ed_ge_add` (function) `kernel/ed25519.c:612` `static void ed_ge_add(ed_ge *r, const ed_ge *p, const ed_ge *q, const ed_fe *d2)` -- ed_fe_copy(&r->y, &a->y); ed_fe_copy(&r->z, &a->z); ed_fe_copy(&r->t, &a->t); } /** Docstring: Constant-time point...
- `ed_ge_double` (function) `kernel/ed25519.c:644` `static void ed_ge_double(ed_ge *r, const ed_ge *p)` -- ed_fe_mul(&c, &t0, d2); ed_fe_add(&t0, &p->z, &p->z); ed_fe_mul(&d, &t0, &q->z); ed_fe_sub(&e, &b, &a)...
- `ed_ge_scalarmult` (function) `kernel/ed25519.c:686` `static void ed_ge_scalarmult(ed_ge *r, const ed_ge *p, const unsigned char s[32],
               ...` -- ed_fe nb; ed_fe_zero(&na); ed_fe_zero(&nb); ed_fe_sub(&na, &na, &a); ed_fe_sub(&nb, &nb, &b); ed_fe_add(&h, &na...
- `ed_curve_d` (function) `kernel/ed25519.c:706` `static void ed_curve_d(ed_fe *d)` -- ed_fe_one(&q.y); ed_fe_one(&q.z); ed_fe_zero(&q.t); for (i = 254; i >= 0; i--) { unsigned bit = (unsigned)((s[i >>...
- `ed25519_verify` (function) `kernel/ed25519.c:810` `int ed25519_verify(const unsigned char sig[64], const unsigned char *msg,
                   unsi...` -- Docstring: Verify an Ed25519 signature, 1 valid else 0 fail-closed.


Next: [API_p7.md](API_p7.md)

# Symbols (page 15 of 33)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `WIN_DEF_ROWS` | macro | `kernel/vga_fb.c:1071` | `#define WIN_DEF_ROWS` |
| `WIN_DEF_X` | macro | `kernel/vga_fb.c:1072` | `#define WIN_DEF_X` |
| `WIN_DEF_Y_PX` | macro | `kernel/vga_fb.c:1073` | `#define WIN_DEF_Y_PX` |
| `WM_ELINE_SZ` | macro | `kernel/vga_fb.c:1106` | `#define WM_ELINE_SZ` |
| `WM_MAX_TERMS` | macro | `kernel/vga_fb.c:1104` | `#define WM_MAX_TERMS` |
| `act_nrows` | function | `kernel/vga_fb.c:411` | `static int act_nrows(void)` |
| `alone` | function | `kernel/vga_fb.c:1543` | `* window alone (an unfocused graphics window minimizes to the taskbar,  * exactly like the hidden...` |
| `app` | function | `kernel/vga_fb.c:1334` | `* a gfx child spawned from another gfx app (file -> vedit) keeps the * terminal focused, so its keys and wheel keep...` |
| `blur_reserve` | function | `kernel/vga_fb.c:2299` | `static void blur_reserve(void)` |
| `blur_usable` | function | `kernel/vga_fb.c:2317` | `static int blur_usable(int w, int h)` |
| `buffer` | function | `kernel/vga_fb.c:3795` | `* owns the buffer (indices reset, render reads an empty ring). */ void term_clear(void)` |
| `chrome_blur_counts` | function | `kernel/vga_fb.c:2291` | `void chrome_blur_counts(int *active, unsigned long *panels)` |
| `chrome_color` | function | `kernel/vga_fb.c:2372` | `static unsigned long chrome_color(unsigned idx)` |
| `chrome_corner_origin` | function | `kernel/vga_fb.c:2451` | `static void chrome_corner_origin(const chrome_win_t *c, int k, int *ox, int *oy)` |
| `chrome_disc` | function | `kernel/vga_fb.c:2665` | `static void chrome_disc(int cx2, int cy2, int r2, unsigned long color, int alpha)` |
| `chrome_frost_begin` | function | `kernel/vga_fb.c:2339` | `static const unsigned int *chrome_frost_begin(int x, int y, int w, int h)` |
| `chrome_frost_buffer` | function | `kernel/vga_fb.c:2326` | `static void chrome_frost_buffer(unsigned int *px, int w, int h)` |
| `chrome_frost_end` | function | `kernel/vga_fb.c:2357` | `static void chrome_frost_end(const unsigned int *frost)` |
| `chrome_glass` | function | `kernel/vga_fb.c:2627` | `static void chrome_glass(int x, int y, int w, int h)` |
| `chrome_glow` | function | `kernel/vga_fb.c:2703` | `static void chrome_glow(int x, int y, int w, int h)` |
| `chrome_panel_coverage` | function | `kernel/vga_fb.c:2613` | `static int chrome_panel_coverage(int xx, int yy, int x, int y, int w, int h)` |
| `chrome_profile_card` | function | `kernel/vga_fb.c:2724` | `static void chrome_profile_card(void)` |
| `chrome_term_fill` | function | `kernel/vga_fb.c:2597` | `static int chrome_term_fill(void)` |
| `chrome_tint_capture` | function | `kernel/vga_fb.c:2550` | `static void chrome_tint_capture(int idx, int x, int y, int w, int h)` |
| `chrome_tint_live` | function | `kernel/vga_fb.c:2583` | `static const chrome_tint_t *chrome_tint_live(void)` |
| `chrome_tint_t` | struct | `kernel/vga_fb.c:460` | `` |
| `chrome_title_strip` | function | `kernel/vga_fb.c:2412` | `static int chrome_title_strip(int x, int y, int w, int focused)` |
| `chrome_traffic_lights` | function | `kernel/vga_fb.c:2687` | `static int chrome_traffic_lights(int bx, int by)` |
| `chrome_win_capture` | function | `kernel/vga_fb.c:2470` | `static void chrome_win_capture(int idx, int x, int y, int w, int h)` |
| `chrome_win_cut` | function | `kernel/vga_fb.c:2500` | `static void chrome_win_cut(const chrome_win_t *c, int k)` |
| `chrome_win_live` | function | `kernel/vga_fb.c:2521` | `static chrome_win_t *chrome_win_live(void)` |
| `chrome_win_rect` | function | `kernel/vga_fb.c:2439` | `static int chrome_win_rect(int id, int *x, int *y, int *w, int *h)` |
| `chrome_win_recut_bottom` | function | `kernel/vga_fb.c:2536` | `static void chrome_win_recut_bottom(int corner)` |
| `chrome_win_t` | struct | `kernel/vga_fb.c:2428` | `` |
| `chrome_wins_reset` | function | `kernel/vga_fb.c:2459` | `static void chrome_wins_reset(void)` |
| `ci_eq` | function | `kernel/vga_fb.c:776` | `static int ci_eq(const char *a, const char *b)` |
| `command` | function | `kernel/vga_fb.c:5609` | `* its launch command (config-driven, covers apps that never set a window * title);` |
| `compositions` | function | `kernel/vga_fb.c:179` | `* compositions (an ISR tick composing inside a syscall composition) draw * into the same shadow and leave the...` |
| `content` | function | `kernel/vga_fb.c:1408` | `* windows would share content (same prompt/output on both) and a park  * would alias src == dst. ...` |
| `coordinates` | function | `kernel/vga_fb.c:916` | `* windows keep the exact historical coordinates (including outside the * window);` |
| `desktop_shortcuts_draw` | function | `kernel/vga_fb.c:5486` | `void desktop_shortcuts_draw(void)` |
| `desktop_shortcuts_hit_test` | function | `kernel/vga_fb.c:5635` | `const char *desktop_shortcuts_hit_test(int mx, int my)` |
| `desktop_shortcuts_load` | function | `kernel/vga_fb.c:5162` | `void desktop_shortcuts_load(void)` |
| `directly` | function | `kernel/vga_fb.c:2848` | `* RGB sources pack directly (quantized to the wallpaper cube in 8-bit). */ static void gfx_scale_...` |
| `disp_clamp` | function | `kernel/vga_fb.c:422` | `static void disp_clamp(void)` |
| `dock_bounce_counts` | function | `kernel/vga_fb.c:5284` | `void dock_bounce_counts(unsigned long *kicks, unsigned long *paints)` |
| `dock_bounce_elapsed` | function | `kernel/vga_fb.c:5300` | `static unsigned long dock_bounce_elapsed(void)` |
| `dock_bounce_live` | function | `kernel/vga_fb.c:5308` | `static int dock_bounce_live(void)` |
| `dock_click_count` | function | `kernel/vga_fb.c:5294` | `void dock_click_count(unsigned long *edges)` |
| `dock_hover_index` | function | `kernel/vga_fb.c:5257` | `static int dock_hover_index(int mx, int my)` |
| `dock_icon_size` | function | `kernel/vga_fb.c:5397` | `static int dock_icon_size(int i, int level)` |
| `dock_label_px` | function | `kernel/vga_fb.c:5073` | `static int dock_label_px(const struct desktop_shortcut *sc)` |
| `dock_mag_counts` | function | `kernel/vga_fb.c:5419` | `void dock_mag_counts(int *level, unsigned long *paints)` |
| `dock_mag_dirty` | function | `kernel/vga_fb.c:5408` | `static int dock_mag_dirty(void)` |
| `dock_mag_level` | function | `kernel/vga_fb.c:5376` | `static int dock_mag_level(void)` |
| `dock_mag_track` | function | `kernel/vga_fb.c:5385` | `static void dock_mag_track(int hover, int mx)` |
| `dock_paint_backing` | function | `kernel/vga_fb.c:5479` | `static void dock_paint_backing(int x0, int y0, int dock_w, int dock_h, int with_shadow)` |
| `dock_paint_hover` | function | `kernel/vga_fb.c:5582` | `static void dock_paint_hover(int hover)` |
| `dock_paint_icon` | function | `kernel/vga_fb.c:5427` | `static void dock_paint_icon(int i, int hover, int size)` |
| `dock_paint_icons` | function | `kernel/vga_fb.c:5459` | `static void dock_paint_icons(int hover)` |
| `dock_pending_active` | function | `kernel/vga_fb.c:5358` | `int dock_pending_active(void)` |
| `draw_scrollbar` | function | `kernel/vga_fb.c:3615` | `static void draw_scrollbar(void)` |
| `draw_speaker_icon` | function | `kernel/vga_fb.c:3362` | `static void draw_speaker_icon(int x, int y, uint8_t color)` |
| `draw_title_win` | function | `kernel/vga_fb.c:3292` | `static void draw_title_win(int idx, int focused)` |
| `escapes` | function | `kernel/vga_fb.c:3873` | `* swallowing them here keeps the escapes (which the serial side needs)      * from printing as li...` |
| `fb_bytes_per_pixel` | function | `kernel/vga_fb.c:163` | `int fb_bytes_per_pixel(void)` |
| `fb_compose_begin` | function | `kernel/vga_fb.c:257` | `static int fb_compose_begin(void)` |
| `fb_compose_end` | function | `kernel/vga_fb.c:270` | `static void fb_compose_end(int owner)` |
| `fb_copy_bytes` | function | `kernel/vga_fb.c:197` | `static void fb_copy_bytes(volatile void *dst, const volatile void *src, unsigned long n)` |
| `fb_fill_run` | function | `kernel/vga_fb.c:2028` | `static void fb_fill_run(int x, int y, int n, unsigned long px)` |
| `fb_fill_u32` | function | `kernel/vga_fb.c:204` | `static void fb_fill_u32(volatile void *dst, unsigned int v, unsigned long n)` |
| `fb_frame_bytes` | function | `kernel/vga_fb.c:213` | `static unsigned long fb_frame_bytes(void)` |
| `fb_glyph` | function | `kernel/vga_fb.c:2088` | `static const uint8_t *fb_glyph(unsigned char c)` |
| `fb_glyph_cp` | function | `kernel/vga_fb.c:2102` | `static const uint8_t *fb_glyph_cp(unsigned long cp)` |
| `fb_pack_idx` | function | `kernel/vga_fb.c:1911` | `static unsigned long fb_pack_idx(unsigned idx)` |
| `fb_present_shadow` | function | `kernel/vga_fb.c:243` | `static void fb_present_shadow(void)` |
| `fb_read_packed` | function | `kernel/vga_fb.c:1947` | `unsigned long fb_read_packed(int x, int y)` |
| `fb_read_row_packed` | function | `kernel/vga_fb.c:2006` | `void fb_read_row_packed(int x, int y, unsigned int *dst, int n)` |
| `fb_shadow_ready` | function | `kernel/vga_fb.c:219` | `static int fb_shadow_ready(void)` |
| `fb_user_bytes` | function | `kernel/vga_fb.c:110` | `unsigned long fb_user_bytes(void)` |
| `fb_write_packed` | function | `kernel/vga_fb.c:1927` | `void fb_write_packed(int x, int y, unsigned long rgb)` |
| `fb_write_row_packed` | function | `kernel/vga_fb.c:1976` | `void fb_write_row_packed(int x, int y, const unsigned int *src, int n)` |
| `first` | function | `kernel/vga_fb.c:545` | `* screen ever showing it whole first (the old flash-then-melt). */ static unsigned int *fx_start_...` |
| `flag` | function | `kernel/vga_fb.c:640` | `* is the minimized flag (the program keeps running, nothing composites);` |
| `from` | function | `kernel/vga_fb.c:4451` | `* leaving returns to the view it came from (floating or tiled). Returns  * 0 on success, -1 witho...` |
| `fx_plan_burn` | function | `kernel/vga_fb.c:527` | `static void fx_plan_burn(int x, int y, int w, int h)` |
| `fx_plan_genie` | function | `kernel/vga_fb.c:533` | `static void fx_plan_genie(int x, int y, int w, int h, int tx, int ty, int reverse)` |
| `gfx_animate` | function | `kernel/vga_fb.c:4353` | `static void gfx_animate(const wm_gfxview_rect_t *from, const wm_gfxview_rect_t *to,              ...` |
| `gfx_changed_rows` | function | `kernel/vga_fb.c:3077` | `static void gfx_changed_rows(const volatile uint8_t *bb, int kind, int sw, int sh, int *r0, int *r1)` |
| `gfx_compose` | function | `kernel/vga_fb.c:3048` | `static void gfx_compose(const volatile uint8_t *src, int kind, int sw, int sh,                   ...` |
| `gfx_covers_screen` | function | `kernel/vga_fb.c:688` | `static int gfx_covers_screen(void)` |
| `gfx_cursor_follow_idle` | function | `kernel/vga_fb.c:3210` | `static void gfx_cursor_follow_idle(void)` |
| `gfx_drop_focus` | function | `kernel/vga_fb.c:4440` | `static void gfx_drop_focus(int source)` |
| `gfx_float_frame` | function | `kernel/vga_fb.c:886` | `static int gfx_float_frame(wm_gfxview_rect_t *out)` |
| `gfx_keep_bytes` | function | `kernel/vga_fb.c:702` | `static unsigned long gfx_keep_bytes(void)` |
| `gfx_keep_save` | function | `kernel/vga_fb.c:714` | `static void gfx_keep_save(const volatile uint8_t *src, int kind, int sw, int sh)` |
| `gfx_letterbox` | function | `kernel/vga_fb.c:3015` | `static void gfx_letterbox(const wm_gfxview_t *v)` |
| `gfx_present` | function | `kernel/vga_fb.c:3194` | `static void gfx_present(const volatile uint8_t *bb, int kind, int sw, int sh)` |
| `gfx_present_damage` | function | `kernel/vga_fb.c:3100` | `static int gfx_present_damage(const volatile uint8_t *bb, int kind, int sw, int sh, const wm_gfxv...` |
| `gfx_prog_icon` | function | `kernel/vga_fb.c:789` | `static const uint8_t *gfx_prog_icon(void)` |
| `gfx_scale_blit` | function | `kernel/vga_fb.c:3007` | `static void gfx_scale_blit(const volatile uint8_t *src, int kind, int sw, int sh,                ...` |
| `gfx_scale_row_xrgb` | function | `kernel/vga_fb.c:2906` | `static void gfx_scale_row_xrgb(volatile uint8_t *row, const volatile unsigned *srow,             ...` |
| `gfx_snap` | function | `kernel/vga_fb.c:4606` | `static void gfx_snap(int zone)` |
| `gfx_src_bpp` | function | `kernel/vga_fb.c:694` | `static unsigned long gfx_src_bpp(int kind)` |
| `gfx_task_icon` | function | `kernel/vga_fb.c:5614` | `static const uint8_t *gfx_task_icon(void)` |
| `gfx_taskbar_rect` | function | `kernel/vga_fb.c:4403` | `static void gfx_taskbar_rect(wm_gfxview_rect_t *r)` |
| `gfx_title` | function | `kernel/vga_fb.c:3034` | `static void gfx_title(const wm_gfxview_t *v)` |
| `gfx_transition` | function | `kernel/vga_fb.c:1114` | `static void gfx_transition(const wm_gfxview_rect_t *from, int from_titled);` |
| `gfx_view_cfg` | function | `kernel/vga_fb.c:679` | `static wm_gfxview_config_t gfx_view_cfg(void)` |
| `gfx_view_for` | function | `kernel/vga_fb.c:860` | `static int gfx_view_for(int sw, int sh, wm_gfxview_t *v)` |
| `gfx_view_in_rect` | function | `kernel/vga_fb.c:4334` | `static void gfx_view_in_rect(const wm_gfxview_rect_t *r, int titled, wm_gfxview_t *v)` |
| `gfx_view_publish` | function | `kernel/vga_fb.c:872` | `static void gfx_view_publish(const wm_gfxview_t *v)` |
| `icon_decode` | function | `kernel/vga_fb.c:5009` | `static const uint8_t *icon_decode(const char *path)` |
| `icon_embedded` | function | `kernel/vga_fb.c:4989` | `static const uint8_t *icon_embedded(const char *name)` |
| `icon_embedded_rgba` | function | `kernel/vga_fb.c:5045` | `static const uint8_t *icon_embedded_rgba(const uint8_t *idx)` |
| `icon_nearest` | function | `kernel/vga_fb.c:4973` | `static int icon_nearest(int r, int g, int b)` |
| `jelly_advance` | function | `kernel/vga_fb.c:4184` | `static void jelly_advance(void)` |
| `jelly_arm` | function | `kernel/vga_fb.c:4058` | `static void jelly_arm(void)` |
| `jelly_begin` | function | `kernel/vga_fb.c:4006` | `static void jelly_begin(int kind, int gx, int gy)` |
| `jelly_cancel` | function | `kernel/vga_fb.c:3997` | `static void jelly_cancel(void)` |
| `jelly_kick` | function | `kernel/vga_fb.c:4041` | `static void jelly_kick(int mx, int my)` |
| `jelly_live` | function | `kernel/vga_fb.c:4050` | `static int jelly_live(void)` |
| `jelly_present` | function | `kernel/vga_fb.c:4149` | `static void jelly_present(void)` |
| `jelly_put_row` | function | `kernel/vga_fb.c:4094` | `static void jelly_put_row(int x, int y, const unsigned int *src, int n)` |
| `jelly_rect` | function | `kernel/vga_fb.c:4018` | `static int jelly_rect(int *x, int *y, int *w, int *h)` |
| `jelly_shadow_px` | function | `kernel/vga_fb.c:4084` | `static unsigned int jelly_shadow_px(int x, int y)` |
| `jelly_tick` | function | `kernel/vga_fb.c:4197` | `static void jelly_tick(int held)` |
| `jelly_try_present` | function | `kernel/vga_fb.c:4173` | `static int jelly_try_present(void)` |
| `jelly_warp_band` | function | `kernel/vga_fb.c:4116` | `static void jelly_warp_band(void)` |
| `letterbox` | function | `kernel/vga_fb.c:644` | `* present to repaint chrome plus letterbox (after a desktop redraw or a * view change);` |
| `lg_alloc` | function | `kernel/vga_fb.c:373` | `static void lg_alloc(void)` |
| `lg_get` | function | `kernel/vga_fb.c:345` | `static const char *lg_get(int i)` |
| `lg_push` | function | `kernel/vga_fb.c:352` | `static void lg_push(const char *line, int len)` |
| `line` | function | `kernel/vga_fb.c:3864` | `* display stale bytes left over from a longer previous line (e.g. the prompt  * would show the ta...` |
| `line_at` | function | `kernel/vga_fb.c:440` | `static const char *line_at(int abs, int *off)` |
| `line_nrows` | function | `kernel/vga_fb.c:404` | `static int line_nrows(int len)` |
| `mouse_apply_wheel` | function | `kernel/vga_fb.c:5677` | `static void mouse_apply_wheel(int wheel, int step)` |
| `mouse_drag_gfx` | function | `kernel/vga_fb.c:5701` | `static void mouse_drag_gfx(const wm_geom_config_t *gcfg, int mx, int my)` |
| `mouse_drag_term` | function | `kernel/vga_fb.c:5758` | `static void mouse_drag_term(const wm_geom_config_t *gcfg, int win_w, int mx, int my, int gfx_cursor)` |
| `mouse_focus_topmost` | function | `kernel/vga_fb.c:5650` | `static int mouse_focus_topmost(int mx, int my)` |
| `mouse_scrollbar` | function | `kernel/vga_fb.c:5781` | `static void mouse_scrollbar(const wm_geom_config_t *gcfg, int mx, int my)` |
| `path` | function | `kernel/vga_fb.c:5846` | `* present path (blit_gfx_buf) is the sole cursor painter. The tick * used to share the sprite state with it and...` |
| `pipe_field` | function | `kernel/vga_fb.c:4955` | `static const char *pipe_field(const char *line, int idx, char *buf, int buflen)` |
| `pointer` | function | `kernel/vga_fb.c:5698` | `* tiled window floats it at native size under the pointer (the grab point * keeps its relative position along the...` |
| `render_blank_row` | function | `kernel/vga_fb.c:3651` | `static void render_blank_row(int vrow)` |
| `render_row` | function | `kernel/vga_fb.c:3661` | `static void render_row(int vrow, int abs)` |
| `shcmd_base` | function | `kernel/vga_fb.c:759` | `static void shcmd_base(const char *cmd, char *out, unsigned long cap)` |
| `shortcut_cell_left` | function | `kernel/vga_fb.c:5155` | `static int shortcut_cell_left(int i)` |
| `shortcut_draw_scaled` | function | `kernel/vga_fb.c:5218` | `static void shortcut_draw_scaled(const struct desktop_shortcut *sc,                              ...` |
| `shortcuts_layout` | function | `kernel/vga_fb.c:5137` | `static void shortcuts_layout(void)` |
| `state` | function | `kernel/vga_fb.c:5978` | `* ignores the button state (the arming press is consumed) and settles      * once on expiry, so t...` |
| `strip_compose_begin` | function | `kernel/vga_fb.c:5534` | `static int strip_compose_begin(void)` |
| `strip_compose_end` | function | `kernel/vga_fb.c:5545` | `static void strip_compose_end(int owner, int x, int y, int w, int h)` |
| `taskbar` | function | `kernel/vga_fb.c:2800` | `* minimize hides the app to the taskbar (it never closes it), maximize  * toggles true fullscreen...` |
| `taskbar_app_icon` | function | `kernel/vga_fb.c:3393` | `static void taskbar_app_icon(int x, int y, const uint8_t *px)` |
| `taskbar_handle_click` | function | `kernel/vga_fb.c:3548` | `static void taskbar_handle_click(int mx, int my)` |
| `taskbar_layout` | function | `kernel/vga_fb.c:3321` | `static void taskbar_layout(void)` |
| `taskbar_logo` | function | `kernel/vga_fb.c:3385` | `static void taskbar_logo(int x, int y)` |
| `taskbar_plate` | function | `kernel/vga_fb.c:3378` | `static void taskbar_plate(int x, int w, int active)` |
| `taskbar_render` | function | `kernel/vga_fb.c:3434` | `static void taskbar_render(void)` |
| `taskbar_render_buttons` | function | `kernel/vga_fb.c:3411` | `static void taskbar_render_buttons(int y)` |
| `taskbar_text` | function | `kernel/vga_fb.c:3372` | `static void taskbar_text(int x, int max_w, const char *t, uint8_t col)` |
| `taskbar_theme_cycle` | function | `kernel/vga_fb.c:3516` | `static void taskbar_theme_cycle(void)` |
| `taskbar_tick` | function | `kernel/vga_fb.c:3460` | `static void taskbar_tick(void)` |
| `term_close_default` | function | `kernel/vga_fb.c:4639` | `static void term_close_default(void)` |
| `term_finish_layout` | function | `kernel/vga_fb.c:4723` | `static void term_finish_layout(void)` |
| `term_max_cols` | function | `kernel/vga_fb.c:4714` | `static int term_max_cols(void)` |
| `term_max_rows` | function | `kernel/vga_fb.c:4718` | `static int term_max_rows(void)` |
| `term_paint_begin` | function | `kernel/vga_fb.c:3726` | `static int term_paint_begin(void)` |
| `term_paint_end` | function | `kernel/vga_fb.c:3735` | `static void term_paint_end(int state, int x, int y, int w, int h)` |
| `term_recalc` | function | `kernel/vga_fb.c:3266` | `static void term_recalc(void)` |
| `term_render` | function | `kernel/vga_fb.c:3758` | `static void term_render(void)` |
| `term_render_active` | function | `kernel/vga_fb.c:3812` | `static void term_render_active(void)` |
| `term_render_paced` | function | `kernel/vga_fb.c:3777` | `static void term_render_paced(void)` |
| `term_toggle_fullscreen` | function | `kernel/vga_fb.c:4547` | `static void term_toggle_fullscreen(void)` |
| `term_toggle_minimize` | function | `kernel/vga_fb.c:4570` | `static void term_toggle_minimize(void)` |
| `term_under_gfx` | function | `kernel/vga_fb.c:3705` | `static int term_under_gfx(void)` |
| `termwin_t` | struct | `kernel/vga_fb.c:1116` | `` |
| `title_text` | function | `kernel/vga_fb.c:2235` | `static void title_text(int x, int y, int w, const char *title)` |
| `total_rows` | function | `kernel/vga_fb.c:414` | `static int total_rows(void)` |
| `tw_hit` | function | `kernel/vga_fb.c:1791` | `static int tw_hit(int i, int mx, int my)` |
| `tw_park` | function | `kernel/vga_fb.c:1173` | `static void tw_park(int i)` |
| `tw_select` | function | `kernel/vga_fb.c:1264` | `static void tw_select(int i)` |
| `tw_unpark` | function | `kernel/vga_fb.c:1204` | `static void tw_unpark(int i)` |
| `vga_fb_act_empty` | function | `kernel/vga_fb.c:1731` | `int vga_fb_act_empty(void)` |
| `vga_fb_blit_gfx_window` | function | `kernel/vga_fb.c:3223` | `void vga_fb_blit_gfx_window(void)` |
| `vga_fb_blit_nk_rgb_window` | function | `kernel/vga_fb.c:3238` | `void vga_fb_blit_nk_rgb_window(void)` |
| `vga_fb_blit_nk_window` | function | `kernel/vga_fb.c:3232` | `void vga_fb_blit_nk_window(void)` |
| `vga_fb_blit_xrgb_window` | function | `kernel/vga_fb.c:3242` | `int vga_fb_blit_xrgb_window(long w, long h)` |
| `vga_fb_boot_config` | function | `kernel/vga_fb.c:134` | `void vga_fb_boot_config(void)` |
| `vga_fb_boot_history_to_active` | function | `kernel/vga_fb.c:1393` | `static void vga_fb_boot_history_to_active(void)` |
| `vga_fb_card_show` | function | `kernel/vga_fb.c:5085` | `void vga_fb_card_show(int on)` |
| `vga_fb_card_shown` | function | `kernel/vga_fb.c:5084` | `int vga_fb_card_shown(void)` |
| `vga_fb_char` | function | `kernel/vga_fb.c:2202` | `void vga_fb_char(int col, int row, char c, uint8_t fg, uint8_t bg)` |
| `vga_fb_clamp_mode` | function | `kernel/vga_fb.c:126` | `void vga_fb_clamp_mode(void)` |
| `vga_fb_clear` | function | `kernel/vga_fb.c:2124` | `void vga_fb_clear(void)` |
| `vga_fb_clear_prompt` | function | `kernel/vga_fb.c:1740` | `void vga_fb_clear_prompt(void)` |
| `vga_fb_close_active` | function | `kernel/vga_fb.c:4655` | `int vga_fb_close_active(void)` |
| `vga_fb_cp` | function | `kernel/vga_fb.c:2168` | `static void vga_fb_cp(int col, int row, unsigned long cp, uint8_t fg, uint8_t bg)` |
| `vga_fb_dock_show` | function | `kernel/vga_fb.c:5079` | `void vga_fb_dock_show(int on)` |
| `vga_fb_dock_shown` | function | `kernel/vga_fb.c:5078` | `int vga_fb_dock_shown(void)` |
| `vga_fb_draw_desktop` | function | `kernel/vga_fb.c:4220` | `void vga_fb_draw_desktop(void)` |
| `vga_fb_focus_event` | function | `kernel/vga_fb.c:1158` | `const wm_notify_event_t *vga_fb_focus_event(void)` |
| `vga_fb_focus_get` | function | `kernel/vga_fb.c:1276` | `int vga_fb_focus_get(void)` |
| `vga_fb_focus_id` | function | `kernel/vga_fb.c:1358` | `int vga_fb_focus_id(int id)` |
| `vga_fb_focus_next` | function | `kernel/vga_fb.c:1293` | `void vga_fb_focus_next(void)` |
| `vga_fb_focus_report` | function | `kernel/vga_fb.c:1164` | `void vga_fb_focus_report(int before, int source)` |
| `vga_fb_gfx_area` | function | `kernel/vga_fb.c:3249` | `void vga_fb_gfx_area(int *w, int *h)` |
| `vga_fb_gfx_cursor_draw` | function | `kernel/vga_fb.c:944` | `static void vga_fb_gfx_cursor_draw(void)` |
| `vga_fb_gfx_cursor_erase` | function | `kernel/vga_fb.c:934` | `static void vga_fb_gfx_cursor_erase(void)` |
| `vga_fb_gfx_map_mouse` | function | `kernel/vga_fb.c:919` | `void vga_fb_gfx_map_mouse(int *x, int *y)` |
| `vga_fb_gfx_origin` | function | `kernel/vga_fb.c:902` | `void vga_fb_gfx_origin(int *x, int *y)` |
| `vga_fb_gfx_set_hidden` | function | `kernel/vga_fb.c:4485` | `int vga_fb_gfx_set_hidden(int hide)` |
| `vga_fb_gfx_view_name` | function | `kernel/vga_fb.c:4535` | `const char *vga_fb_gfx_view_name(void)` |
| `vga_fb_glyph` | function | `kernel/vga_fb.c:2111` | `const unsigned char *vga_fb_glyph(unsigned long cp)` |
| `vga_fb_hide_text_cursor` | function | `kernel/vga_fb.c:3944` | `void vga_fb_hide_text_cursor(void)` |
| `vga_fb_history_page` | function | `kernel/vga_fb.c:6118` | `void vga_fb_history_page(int dir)` |
| `vga_fb_icon` | function | `kernel/vga_fb.c:5043` | `const unsigned char *vga_fb_icon(const char *path)` |
| `vga_fb_init` | function | `kernel/vga_fb.c:6130` | `void vga_fb_init(void)` |
| `vga_fb_is_fullscreen` | function | `kernel/vga_fb.c:4601` | `int vga_fb_is_fullscreen(void)` |
| `vga_fb_is_minimized` | function | `kernel/vga_fb.c:4600` | `int vga_fb_is_minimized(void)` |
| `vga_fb_layout_cycle` | function | `kernel/vga_fb.c:1509` | `void vga_fb_layout_cycle(void)` |
| `vga_fb_layout_get` | function | `kernel/vga_fb.c:1525` | `int vga_fb_layout_get(void)` |
| `vga_fb_layout_name` | function | `kernel/vga_fb.c:1531` | `const char *vga_fb_layout_name(void)` |
| `vga_fb_layout_set` | function | `kernel/vga_fb.c:1498` | `int vga_fb_layout_set(int mode)` |
| `vga_fb_list_windows` | function | `kernel/vga_fb.c:1673` | `void vga_fb_list_windows(void)` |
| `vga_fb_mouse_init` | function | `kernel/vga_fb.c:6059` | `void vga_fb_mouse_init(void)` |
| `vga_fb_mouse_tick` | function | `kernel/vga_fb.c:5824` | `void vga_fb_mouse_tick(void)` |
| `vga_fb_move_terminal` | function | `kernel/vga_fb.c:4669` | `void vga_fb_move_terminal(int dx, int dy)` |
| `vga_fb_note_prompt` | function | `kernel/vga_fb.c:1735` | `void vga_fb_note_prompt(void)` |
| `vga_fb_nterms_get` | function | `kernel/vga_fb.c:1277` | `int vga_fb_nterms_get(void)` |
| `vga_fb_overlay_paint` | function | `kernel/vga_fb.c:5563` | `void vga_fb_overlay_paint(int x, int y, int w, int h, void (*paint)(void))` |
| `vga_fb_park_line` | function | `kernel/vga_fb.c:1761` | `void vga_fb_park_line(const char *b, int p)` |
| `vga_fb_pixel` | function | `kernel/vga_fb.c:2114` | `void vga_fb_pixel(int x, int y, uint8_t color)` |
| `vga_fb_pixel_rgb` | function | `kernel/vga_fb.c:2149` | `void vga_fb_pixel_rgb(int x, int y, uint8_t r, uint8_t g, uint8_t b)` |
| `vga_fb_poll_tick` | function | `kernel/vga_fb.c:5814` | `void vga_fb_poll_tick(void)` |
| `vga_fb_prompt_live` | function | `kernel/vga_fb.c:1754` | `int vga_fb_prompt_live(void)` |
| `vga_fb_prompted` | function | `kernel/vga_fb.c:1745` | `int vga_fb_prompted(void)` |
| `vga_fb_ps2_owner` | function | `kernel/vga_fb.c:2774` | `int vga_fb_ps2_owner(int pid)` |
| `vga_fb_puts_term` | function | `kernel/vga_fb.c:3930` | `void vga_fb_puts_term(const char *s)` |
| `vga_fb_read_rgb` | function | `kernel/vga_fb.c:1971` | `unsigned long vga_fb_read_rgb(int x, int y)` |
| `vga_fb_rect` | function | `kernel/vga_fb.c:2134` | `void vga_fb_rect(int x, int y, int w, int h, uint8_t color)` |
| `vga_fb_rect_rgb` | function | `kernel/vga_fb.c:2158` | `void vga_fb_rect_rgb(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b)` |
| `vga_fb_reset_default` | function | `kernel/vga_fb.c:4777` | `void vga_fb_reset_default(void)` |
| `vga_fb_resize` | function | `kernel/vga_fb.c:4757` | `void vga_fb_resize(int dcols, int drows)` |
| `vga_fb_set_gfx_mode` | function | `kernel/vga_fb.c:802` | `void vga_fb_set_gfx_mode(int on)` |
| `vga_fb_set_gfx_palette` | function | `kernel/vga_fb.c:1897` | `void vga_fb_set_gfx_palette(const unsigned char *pal)` |
| `vga_fb_set_gfx_program` | function | `kernel/vga_fb.c:740` | `void vga_fb_set_gfx_program(const char *name)` |
| `vga_fb_set_palette` | function | `kernel/vga_fb.c:2068` | `static void vga_fb_set_palette(void)` |
| `vga_fb_set_resolution` | function | `kernel/vga_fb.c:114` | `int vga_fb_set_resolution(int w, int h)` |
| `vga_fb_snap_window` | function | `kernel/vga_fb.c:4729` | `void vga_fb_snap_window(int zone)` |
| `vga_fb_str` | function | `kernel/vga_fb.c:2208` | `void vga_fb_str(int col, int row, const char *s, uint8_t fg, uint8_t bg)` |
| `vga_fb_term_color` | function | `kernel/vga_fb.c:5100` | `void vga_fb_term_color(int choice)` |
| `vga_fb_term_color_get` | function | `kernel/vga_fb.c:5099` | `int vga_fb_term_color_get(void)` |
| `vga_fb_term_default` | function | `kernel/vga_fb.c:5119` | `void vga_fb_term_default(int cols, int rows)` |
| `vga_fb_term_feed` | function | `kernel/vga_fb.c:397` | `void vga_fb_term_feed(const char *line, int len)` |
| `vga_fb_term_flush` | function | `kernel/vga_fb.c:3786` | `void vga_fb_term_flush(void)` |
| `vga_fb_term_font` | function | `kernel/vga_fb.c:5111` | `void vga_fb_term_font(int small)` |
| `vga_fb_term_font_get` | function | `kernel/vga_fb.c:5110` | `int vga_fb_term_font_get(void)` |
| `vga_fb_term_ring_init` | function | `kernel/vga_fb.c:389` | `void vga_fb_term_ring_init(void)` |
| `vga_fb_term_stale` | function | `kernel/vga_fb.c:3782` | `int vga_fb_term_stale(int now)` |
| `vga_fb_text_cursor` | function | `kernel/vga_fb.c:3936` | `void vga_fb_text_cursor(int col)` |
| `vga_fb_theme_name` | function | `kernel/vga_fb.c:3476` | `int vga_fb_theme_name(char *dst, int cap)` |
| `vga_fb_theme_set` | function | `kernel/vga_fb.c:3494` | `int vga_fb_theme_set(const char *name)` |
| `vga_fb_toggle_fullscreen` | function | `kernel/vga_fb.c:4559` | `void vga_fb_toggle_fullscreen(void)` |
| `vga_fb_toggle_minimize` | function | `kernel/vga_fb.c:4592` | `void vga_fb_toggle_minimize(void)` |
| `vga_fb_unpark_line` | function | `kernel/vga_fb.c:1776` | `int vga_fb_unpark_line(char *b, int *p)` |
| `vga_fb_wait_tick` | function | `kernel/vga_fb.c:5810` | `void vga_fb_wait_tick(void)` |
| `vga_fb_wallpaper_name` | function | `kernel/vga_fb.c:4836` | `const char *vga_fb_wallpaper_name(void)` |
| `vga_fb_wallpaper_set` | function | `kernel/vga_fb.c:4897` | `int vga_fb_wallpaper_set(const char *name)` |
| `vga_fb_xrgb_want` | function | `kernel/vga_fb.c:708` | `unsigned long vga_fb_xrgb_want(void)` |
| `wall_level` | function | `kernel/vga_fb.c:2054` | `static int wall_level(int v)` |
| `wallpaper_draw` | function | `kernel/vga_fb.c:4917` | `static void wallpaper_draw(void)` |
| `wallpaper_ensure` | function | `kernel/vga_fb.c:4838` | `static void wallpaper_ensure(void)` |
| `wallpaper_packed` | function | `kernel/vga_fb.c:4933` | `static int wallpaper_packed(int x, int y, unsigned int *out)` |
| `wallpaper_rect` | function | `kernel/vga_fb.c:5507` | `static void wallpaper_rect(int x0, int y0, int w, int h)` |
| `wallpaper_usable` | function | `kernel/vga_fb.c:4892` | `static int wallpaper_usable(void)` |
| `wm_buttons_hit` | function | `kernel/vga_fb.c:2754` | `static int wm_buttons_hit(int mx, int my, int win_x, int win_y, int win_w)` |
| `wm_clear_close` | function | `kernel/vga_fb.c:2770` | `void wm_clear_close(void)` |
| `wm_close_pending` | function | `kernel/vga_fb.c:2769` | `int wm_close_pending(void)` |
| `wm_drag_reset` | function | `kernel/vga_fb.c:87` | `static void wm_drag_reset(void)` |
| `wm_draw_buttons` | function | `kernel/vga_fb.c:2242` | `static void wm_draw_buttons(int px, int py, int win_w, uint8_t fg, uint8_t bg)` |
| `wm_emit_focus_moved` | function | `kernel/vga_fb.c:1146` | `static void wm_emit_focus_moved(int before, int source)` |
| `wm_event_cfg` | function | `kernel/vga_fb.c:78` | `static wm_event_config_t wm_event_cfg(void)` |
| `wm_focus_cursor_sync` | function | `kernel/vga_fb.c:1139` | `static void wm_focus_cursor_sync(const wm_notify_event_t *e)` |
| `wm_geom_cfg` | function | `kernel/vga_fb.c:67` | `static wm_geom_config_t wm_geom_cfg(void)` |
| `wm_gfx_focus_sync` | function | `kernel/vga_fb.c:1339` | `static void wm_gfx_focus_sync(int on)` |
| `wm_gfx_mode_active` | function | `kernel/vga_fb.c:2771` | `int wm_gfx_mode_active(void)` |
| `wm_init_once` | function | `kernel/vga_fb.c:1239` | `static void wm_init_once(void)` |
| `wm_snapshot_state` | function | `kernel/vga_fb.c:1280` | `static void wm_snapshot_state(wm_focus_state_t *st)` |
| `fx_wait_until` | function | `kernel/vga_fx.c:40` | `static void fx_wait_until(unsigned long deadline)` |
| `once` | function | `kernel/vga_fx.c:95` | `* once (prev[] tracks the revealed frontier per column), then the final  * restore guarantees the...` |
| `vga_fx_enabled` | function | `kernel/vga_fx.c:32` | `int vga_fx_enabled(void)` |
| `vga_fx_free` | function | `kernel/vga_fx.c:82` | `void vga_fx_free(unsigned int *buf)` |
| `vga_fx_melt_from_black` | function | `kernel/vga_fx.c:164` | `void vga_fx_melt_from_black(int x, int y, int w, int h, const unsigned int *newb)` |
| `vga_fx_melt_rect` | function | `kernel/vga_fx.c:155` | `void vga_fx_melt_rect(int x, int y, int w, int h,     const unsigned int *oldb, const unsigned in...` |
| `vga_fx_restore_rect` | function | `kernel/vga_fx.c:68` | `void vga_fx_restore_rect(int x, int y, int w, int h, const unsigned int *buf)` |
| `vga_fx_set_enabled` | function | `kernel/vga_fx.c:27` | `void vga_fx_set_enabled(int on)` |
| `vga_fx_snap_rect` | function | `kernel/vga_fx.c:46` | `unsigned int *vga_fx_snap_rect(int x, int y, int w, int h)` |
| `Client` | class | `mcp/mcp_dbg_driver.py:15` | `class Client` |
| `__init__` | method | `mcp/mcp_dbg_driver.py:16` | `def __init__(self)` |
| `close` | method | `mcp/mcp_dbg_driver.py:54` | `def close(self)` |
| `main` | function | `mcp/mcp_dbg_driver.py:64` | `def main()` |
| `request` | method | `mcp/mcp_dbg_driver.py:28` | `def request(self, method, params)` |
| `tool` | method | `mcp/mcp_dbg_driver.py:46` | `def tool(self, name, params)` |
| `Client` | class | `mcp/mcp_dogfood.py:19` | `class Client` |
| `__init__` | method | `mcp/mcp_dogfood.py:20` | `def __init__(self, addons_dir)` |
| `close` | method | `mcp/mcp_dogfood.py:68` | `def close(self)` |
| `main` | function | `mcp/mcp_dogfood.py:78` | `def main()` |
| `request` | method | `mcp/mcp_dogfood.py:40` | `def request(self, method, params)` |
| `tool` | method | `mcp/mcp_dogfood.py:58` | `def tool(self, name, params)` |
| `AddonError` | class | `mcp/minios_addons.py:56` | `class AddonError(Exception)` |
| `AddonState` | class | `mcp/minios_addons.py:377` | `class AddonState` |
| `__init__` | method | `mcp/minios_addons.py:380` | `def __init__(self, path)` |
| `_clean` | function | `mcp/minios_addons.py:62` | `def _clean(s)` |
| `_unquote` | function | `mcp/minios_addons.py:66` | `def _unquote(v)` |
| `exit_code_of` | function | `mcp/minios_addons.py:372` | `def exit_code_of(text)` |
| `fail` | function | `mcp/minios_addons.py:85` | `def fail(lineno, why)` |
| `install_addon` | function | `mcp/minios_addons.py:401` | `def install_addon(session, addon, cfg)` |
| `load` | method | `mcp/minios_addons.py:383` | `def load(self)` |
| `load_addons_dir` | function | `mcp/minios_addons.py:323` | `def load_addons_dir(addons_dir)` |
| `parse_addon_yaml` | function | `mcp/minios_addons.py:73` | `def parse_addon_yaml(text)` |
| `save` | method | `mcp/minios_addons.py:393` | `def save(self, addons)` |
| `split_for_editor` | function | `mcp/minios_addons.py:347` | `def split_for_editor(text)` |
| `validate_addon` | function | `mcp/minios_addons.py:205` | `def validate_addon(addon, source)` |
| `validate_addon_path` | function | `mcp/minios_addons.py:295` | `def validate_addon_path(path)` |
| `validate_shell_line` | function | `mcp/minios_addons.py:309` | `def validate_shell_line(line)` |
| `LogBuffer` | class | `mcp/minios_mcp.py:146` | `class LogBuffer` |
| `MCPServer` | class | `mcp/minios_mcp.py:731` | `class MCPServer` |
| `MiniOSSession` | class | `mcp/minios_mcp.py:216` | `class MiniOSSession` |
| `RPCError` | class | `mcp/minios_mcp.py:137` | `class RPCError(Exception)` |
| `ToolError` | class | `mcp/minios_mcp.py:131` | `class ToolError(Exception)` |
| `__init__` | method | `mcp/minios_mcp.py:140` | `def __init__(self, code, message)` |
| `__init__` | method | `mcp/minios_mcp.py:149` | `def __init__(self, cap)` |
| `__init__` | method | `mcp/minios_mcp.py:219` | `def __init__(self, cfg)` |
| `__init__` | method | `mcp/minios_mcp.py:734` | `def __init__(self, cfg)` |
| `_addon_install` | method | `mcp/minios_mcp.py:863` | `def _addon_install(self, args)` |
| `_addons_list` | method | `mcp/minios_mcp.py:842` | `def _addons_list(self)` |
| `_call` | method | `mcp/minios_mcp.py:779` | `def _call(self, params)` |
| `_cleanup_parts` | method | `mcp/minios_mcp.py:493` | `def _cleanup_parts(self, parts)` |
| `_close_pty` | method | `mcp/minios_mcp.py:329` | `def _close_pty(self)` |
| `_dispatch` | method | `mcp/minios_mcp.py:796` | `def _dispatch(self, name, args)` |
| `_drop_pidfile` | method | `mcp/minios_mcp.py:278` | `def _drop_pidfile(self)` |
| `_find_locked` | method | `mcp/minios_mcp.py:206` | `def _find_locked(self, marker, start)` |
| `_handle` | method | `mcp/minios_mcp.py:746` | `def _handle(self, line)` |
| `_initialize` | method | `mcp/minios_mcp.py:772` | `def _initialize(self, params)` |
| `_read_loop` | method | `mcp/minios_mcp.py:319` | `def _read_loop(self)` |
| `_reap_stale` | method | `mcp/minios_mcp.py:242` | `def _reap_stale(self)` |
| `_reply` | method | `mcp/minios_mcp.py:884` | `def _reply(self, msg)` |
| `_write_editor_line` | method | `mcp/minios_mcp.py:348` | `def _write_editor_line(self, line)` |
| `_write_line` | method | `mcp/minios_mcp.py:339` | `def _write_line(self, line)` |
| `append` | method | `mcp/minios_mcp.py:155` | `def append(self, data)` |
| `boot` | method | `mcp/minios_mcp.py:284` | `def boot(self, timeout_ms)` |
| `booted` | method | `mcp/minios_mcp.py:230` | `def booted(self)` |
| `bytes_from` | method | `mcp/minios_mcp.py:163` | `def bytes_from(self, pos)` |
| `cat` | method | `mcp/minios_mcp.py:447` | `def cat(self, path)` |
| `cat_body` | method | `mcp/minios_mcp.py:464` | `def cat_body(self, path, missing_ok)` |
| `clamp_timeout` | function | `mcp/minios_mcp.py:89` | `def clamp_timeout(ms)` |
| `close` | method | `mcp/minios_mcp.py:576` | `def close(self)` |
| `env_config` | function | `mcp/minios_mcp.py:71` | `def env_config()` |
| `expect` | method | `mcp/minios_mcp.py:367` | `def expect(self, marker, timeout_ms)` |
| `find` | method | `mcp/minios_mcp.py:175` | `def find(self, marker, start)` |
| `main` | function | `mcp/minios_mcp.py:888` | `def main()` |
| `poweroff` | method | `mcp/minios_mcp.py:537` | `def poweroff(self, timeout_ms)` |
| `run` | method | `mcp/minios_mcp.py:738` | `def run(self)` |
| `run_python` | method | `mcp/minios_mcp.py:453` | `def run_python(self, script, args, timeout_ms)` |
| `run_test` | method | `mcp/minios_mcp.py:391` | `def run_test(self, commands, expect, refute, timeout_ms)` |
| `send` | method | `mcp/minios_mcp.py:356` | `def send(self, line, timeout_ms)` |
| `snapshot` | method | `mcp/minios_mcp.py:381` | `def snapshot(self, max_bytes)` |
| `status` | method | `mcp/minios_mcp.py:233` | `def status(self)` |
| `subprocess_launch` | function | `mcp/minios_mcp.py:580` | `def subprocess_launch(cfg, slave_fd)` |
| `terminate` | method | `mcp/minios_mcp.py:557` | `def terminate(self)` |
| `text_from` | method | `mcp/minios_mcp.py:168` | `def text_from(self, pos, end)` |
| `validate_content` | function | `mcp/minios_mcp.py:118` | `def validate_content(text)` |
| `validate_path` | function | `mcp/minios_mcp.py:102` | `def validate_path(name)` |
| `wait_for` | method | `mcp/minios_mcp.py:179` | `def wait_for(self, marker, start, timeout_ms)` |
| `wait_for_any` | method | `mcp/minios_mcp.py:192` | `def wait_for_any(self, markers, start, timeout_ms)` |
| `write` | method | `mcp/minios_mcp.py:500` | `def write(self, path, content)` |
| `run_one` | function | `mcp/mutate_mcp.sh:116` | `` |
| `FakeOS` | class | `mcp/test_minios_mcp.py:642` | `class FakeOS` |
| `MCPServer` | class | `mcp/test_minios_mcp.py:58` | `class MCPServer` |
| `TestAddonBDD` | class | `mcp/test_minios_mcp.py:844` | `class TestAddonBDD(_ConsoleBDDBase)` |
| `TestAddonHelpers` | class | `mcp/test_minios_mcp.py:602` | `class TestAddonHelpers(TestCase)` |
| `TestAddonInstall` | class | `mcp/test_minios_mcp.py:708` | `class TestAddonInstall(TestCase)` |
| `TestAddonYaml` | class | `mcp/test_minios_mcp.py:480` | `class TestAddonYaml(TestCase)` |
| `TestLogBuffer` | class | `mcp/test_minios_mcp.py:254` | `class TestLogBuffer(TestCase)` |
| `TestMiniOSBDD` | class | `mcp/test_minios_mcp.py:342` | `class TestMiniOSBDD(_ConsoleBDDBase)` |
| `TestProtocol` | class | `mcp/test_minios_mcp.py:141` | `class TestProtocol(TestCase)` |
| `TestValidation` | class | `mcp/test_minios_mcp.py:205` | `class TestValidation(TestCase)` |
| `_ConsoleBDDBase` | class | `mcp/test_minios_mcp.py:306` | `class _ConsoleBDDBase(TestCase)` |
| `__init__` | method | `mcp/test_minios_mcp.py:61` | `def __init__(self, env_extra)` |
| `__init__` | method | `mcp/test_minios_mcp.py:645` | `def __init__(self, exit_codes)` |
| `_cleanup_parts` | method | `mcp/test_minios_mcp.py:702` | `def _cleanup_parts(self, parts)` |
| `_read_response` | method | `mcp/test_minios_mcp.py:96` | `def _read_response(self)` |
| `_roundtrip` | method | `mcp/test_minios_mcp.py:102` | `def _roundtrip(self, msg)` |
| `_toolerror` | class | `mcp/test_minios_mcp.py:697` | `class _toolerror(Exception)` |
| `boot` | method | `mcp/test_minios_mcp.py:655` | `def boot(self, timeout_ms)` |
| `booted` | method | `mcp/test_minios_mcp.py:652` | `def booted(self)` |
| `broken_cat` | function | `mcp/test_minios_mcp.py:786` | `def broken_cat(path, missing_ok)` |
| `cat_body` | method | `mcp/test_minios_mcp.py:690` | `def cat_body(self, path, missing_ok)` |
| `close` | method | `mcp/test_minios_mcp.py:120` | `def close(self)` |
| `guard_server` | method | `mcp/test_minios_mcp.py:315` | `def guard_server(cls)` |
| `guarded` | function | `mcp/test_minios_mcp.py:318` | `def guarded(name, params)` |
| `have_qemu` | function | `mcp/test_minios_mcp.py:52` | `def have_qemu()` |
| `initialize` | method | `mcp/test_minios_mcp.py:80` | `def initialize(self)` |
| `load_module` | function | `mcp/test_minios_mcp.py:29` | `def load_module()` |
| `make_addon` | method | `mcp/test_minios_mcp.py:747` | `def make_addon(self)` |
| `raw` | method | `mcp/test_minios_mcp.py:91` | `def raw(self, line)` |
| `request` | method | `mcp/test_minios_mcp.py:84` | `def request(self, method, params)` |
| `send` | method | `mcp/test_minios_mcp.py:666` | `def send(self, line, timeout_ms)` |
| `setUp` | method | `mcp/test_minios_mcp.py:336` | `def setUp(self)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:143` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:207` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:256` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:344` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:482` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:604` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:710` | `def setUpClass(cls)` |
| `setUpClass` | method | `mcp/test_minios_mcp.py:848` | `def setUpClass(cls)` |
| `tearDownClass` | method | `mcp/test_minios_mcp.py:149` | `def tearDownClass(cls)` |
| `tearDownClass` | method | `mcp/test_minios_mcp.py:351` | `def tearDownClass(cls)` |
| `tearDownClass` | method | `mcp/test_minios_mcp.py:742` | `def tearDownClass(cls)` |
| `tearDownClass` | method | `mcp/test_minios_mcp.py:886` | `def tearDownClass(cls)` |
| `test_addons_list` | method | `mcp/test_minios_mcp.py:894` | `def test_addons_list(self)` |
| `test_bad_indent_rejected` | method | `mcp/test_minios_mcp.py:510` | `def test_bad_indent_rejected(self)` |
| `test_bad_kind_rejected` | method | `mcp/test_minios_mcp.py:564` | `def test_bad_kind_rejected(self)` |
| `test_bounds` | method | `mcp/test_minios_mcp.py:261` | `def test_bounds(self)` |
| `test_cat_body_drops_console_framing` | method | `mcp/test_minios_mcp.py:292` | `def test_cat_body_drops_console_framing(self)` |
| `test_content_accepts_ascii` | method | `mcp/test_minios_mcp.py:223` | `def test_content_accepts_ascii(self)` |
| `test_content_rejects_non_printable` | method | `mcp/test_minios_mcp.py:226` | `def test_content_rejects_non_printable(self)` |
| `test_cursor_prevents_stale_match` | method | `mcp/test_minios_mcp.py:275` | `def test_cursor_prevents_stale_match(self)` |
| `test_editor_prompt_forms_cover_kernel_markers` | method | `mcp/test_minios_mcp.py:298` | `def test_editor_prompt_forms_cover_kernel_markers(self)` |
| `test_exit_code_of` | method | `mcp/test_minios_mcp.py:629` | `def test_exit_code_of(self)` |
| `test_find_and_total` | method | `mcp/test_minios_mcp.py:268` | `def test_find_and_total(self)` |
| `test_host_kind_accepts_empty_files` | method | `mcp/test_minios_mcp.py:541` | `def test_host_kind_accepts_empty_files(self)` |
| `test_host_kind_requires_artifact` | method | `mcp/test_minios_mcp.py:572` | `def test_host_kind_requires_artifact(self)` |
| `test_initialize` | method | `mcp/test_minios_mcp.py:152` | `def test_initialize(self)` |
| `test_install_build_failure_aborts` | method | `mcp/test_minios_mcp.py:835` | `def test_install_build_failure_aborts(self)` |
| `test_install_fixture` | method | `mcp/test_minios_mcp.py:900` | `def test_install_fixture(self)` |
| `test_install_mismatch_aborts_and_cleans` | method | `mcp/test_minios_mcp.py:782` | `def test_install_mismatch_aborts_and_cleans(self)` |
| `test_install_multi_chunk_reassembly` | method | `mcp/test_minios_mcp.py:796` | `def test_install_multi_chunk_reassembly(self)` |
| `test_install_refuses_host_before_touching_session` | method | `mcp/test_minios_mcp.py:586` | `def test_install_refuses_host_before_touching_session(self)` |
| `test_install_success` | method | `mcp/test_minios_mcp.py:769` | `def test_install_success(self)` |
| `test_install_unknown_addon_fails` | method | `mcp/test_minios_mcp.py:909` | `def test_install_unknown_addon_fails(self)` |
| `test_install_verify_failure_aborts` | method | `mcp/test_minios_mcp.py:828` | `def test_install_verify_failure_aborts(self)` |
| `test_malformed_json` | method | `mcp/test_minios_mcp.py:174` | `def test_malformed_json(self)` |
| `test_parse_valid` | method | `mcp/test_minios_mcp.py:492` | `def test_parse_valid(self)` |
| `test_path_accepts_plain_names` | method | `mcp/test_minios_mcp.py:212` | `def test_path_accepts_plain_names(self)` |
| `test_path_rejects_long` | method | `mcp/test_minios_mcp.py:220` | `def test_path_rejects_long(self)` |
| `test_path_rejects_unsafe` | method | `mcp/test_minios_mcp.py:216` | `def test_path_rejects_unsafe(self)` |
| `test_ping` | method | `mcp/test_minios_mcp.py:166` | `def test_ping(self)` |
| `test_reference_kind_carries_nothing` | method | `mcp/test_minios_mcp.py:556` | `def test_reference_kind_carries_nothing(self)` |
| `test_send_empty_line_rejected` | method | `mcp/test_minios_mcp.py:189` | `def test_send_empty_line_rejected(self)` |
| `test_send_not_booted` | method | `mcp/test_minios_mcp.py:183` | `def test_send_not_booted(self)` |
| `test_split_for_editor_chunks` | method | `mcp/test_minios_mcp.py:614` | `def test_split_for_editor_chunks(self)` |
| `test_split_rejects_long_line` | method | `mcp/test_minios_mcp.py:621` | `def test_split_rejects_long_line(self)` |
| `test_split_rejects_non_ascii` | method | `mcp/test_minios_mcp.py:625` | `def test_split_rejects_non_ascii(self)` |
| `test_state_roundtrip` | method | `mcp/test_minios_mcp.py:634` | `def test_state_roundtrip(self)` |
| `test_t01_boot` | method | `mcp/test_minios_mcp.py:355` | `def test_t01_boot(self)` |
| `test_t02_expect` | method | `mcp/test_minios_mcp.py:365` | `def test_t02_expect(self)` |
| `test_t03_write_and_cat` | method | `mcp/test_minios_mcp.py:372` | `def test_t03_write_and_cat(self)` |
| `test_t04_toolchain_elf` | method | `mcp/test_minios_mcp.py:382` | `def test_t04_toolchain_elf(self)` |
| `test_t05_toolchain_cvm` | method | `mcp/test_minios_mcp.py:394` | `def test_t05_toolchain_cvm(self)` |
| `test_t06_selfhosted_compiler` | method | `mcp/test_minios_mcp.py:404` | `def test_t06_selfhosted_compiler(self)` |
| `test_t07_bin_command_path` | method | `mcp/test_minios_mcp.py:411` | `def test_t07_bin_command_path(self)` |
| `test_t08_python_script` | method | `mcp/test_minios_mcp.py:419` | `def test_t08_python_script(self)` |
| `test_t09_py_eval` | method | `mcp/test_minios_mcp.py:426` | `def test_t09_py_eval(self)` |
| `test_t10_minios_test` | method | `mcp/test_minios_mcp.py:431` | `def test_t10_minios_test(self)` |
| `test_t11_poweroff_and_reboot` | method | `mcp/test_minios_mcp.py:452` | `def test_t11_poweroff_and_reboot(self)` |
| `test_test_not_booted` | method | `mcp/test_minios_mcp.py:195` | `def test_test_not_booted(self)` |
| `test_timeout_clamped` | method | `mcp/test_minios_mcp.py:230` | `def test_timeout_clamped(self)` |
| `test_tools_list` | method | `mcp/test_minios_mcp.py:158` | `def test_tools_list(self)` |
| `test_unknown_key_rejected` | method | `mcp/test_minios_mcp.py:506` | `def test_unknown_key_rejected(self)` |
| `test_unknown_method` | method | `mcp/test_minios_mcp.py:170` | `def test_unknown_method(self)` |
| `test_unknown_tool` | method | `mcp/test_minios_mcp.py:178` | `def test_unknown_tool(self)` |
| `test_validate_accepts_valid` | method | `mcp/test_minios_mcp.py:502` | `def test_validate_accepts_valid(self)` |
| `test_validate_rejects_bad_dst` | method | `mcp/test_minios_mcp.py:514` | `def test_validate_rejects_bad_dst(self)` |
| `test_validate_rejects_control_chars` | method | `mcp/test_minios_mcp.py:531` | `def test_validate_rejects_control_chars(self)` |
| `test_validate_rejects_empty_files` | method | `mcp/test_minios_mcp.py:536` | `def test_validate_rejects_empty_files(self)` |
| `test_validate_rejects_long_build_line` | method | `mcp/test_minios_mcp.py:523` | `def test_validate_rejects_long_build_line(self)` |
| `test_validate_rejects_missing_name` | method | `mcp/test_minios_mcp.py:519` | `def test_validate_rejects_missing_name(self)` |
| `test_wait_for_any_earliest` | method | `mcp/test_minios_mcp.py:284` | `def test_wait_for_any_earliest(self)` |
| `test_write_rejects_line_too_long` | method | `mcp/test_minios_mcp.py:234` | `def test_write_rejects_line_too_long(self)` |
| `test_write_rejects_too_many_lines` | method | `mcp/test_minios_mcp.py:243` | `def test_write_rejects_too_many_lines(self)` |
| `tool` | method | `mcp/test_minios_mcp.py:110` | `def tool(self, name, params)` |
| `write` | method | `mcp/test_minios_mcp.py:659` | `def write(self, path, content)` |
| `LNX_AF_INET` | macro | `net/net.c:1108` | `#define LNX_AF_INET` |
| `LNX_AF_UNIX` | macro | `net/net.c:1107` | `#define LNX_AF_UNIX` |
| `LNX_EAFNOSUPPORT` | macro | `net/net.c:1162` | `#define LNX_EAFNOSUPPORT` |
| `LNX_EAGAIN` | macro | `net/net.c:1153` | `#define LNX_EAGAIN` |
| `LNX_EALREADY` | macro | `net/net.c:1167` | `#define LNX_EALREADY` |
| `LNX_EBADF` | macro | `net/net.c:1151` | `#define LNX_EBADF` |
| `LNX_ECONNREFUSED` | macro | `net/net.c:1166` | `#define LNX_ECONNREFUSED` |

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)

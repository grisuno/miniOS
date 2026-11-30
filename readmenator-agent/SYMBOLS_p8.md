# Symbols (page 8 of 28)
Previous: [SYMBOLS_p7.md](SYMBOLS_p7.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `vga_fb_init` | function | `headers/vga_fb.h:177` | `void vga_fb_init(void);` |
| `vga_fb_is_fullscreen` | function | `headers/vga_fb.h:210` | `int vga_fb_is_fullscreen(void);` |
| `vga_fb_is_minimized` | function | `headers/vga_fb.h:209` | `int vga_fb_is_minimized(void);` |
| `vga_fb_layout_cycle` | function | `headers/vga_fb.h:249` | `void vga_fb_layout_cycle(void);` |
| `vga_fb_layout_get` | function | `headers/vga_fb.h:250` | `int vga_fb_layout_get(void);` |
| `vga_fb_layout_name` | function | `headers/vga_fb.h:251` | `const char *vga_fb_layout_name(void);` |
| `vga_fb_layout_set` | function | `headers/vga_fb.h:248` | `int vga_fb_layout_set(int mode);` |
| `vga_fb_list_windows` | function | `headers/vga_fb.h:252` | `void vga_fb_list_windows(void);` |
| `vga_fb_mouse_init` | function | `headers/vga_fb.h:261` | `void vga_fb_mouse_init(void);` |
| `vga_fb_mouse_tick` | function | `headers/vga_fb.h:256` | `void vga_fb_mouse_tick(void);` |
| `vga_fb_move_terminal` | function | `headers/vga_fb.h:204` | `void vga_fb_move_terminal(int dx, int dy);` |
| `vga_fb_nterms_get` | function | `headers/vga_fb.h:244` | `int vga_fb_nterms_get(void);` |
| `vga_fb_pixel` | function | `headers/vga_fb.h:186` | `void vga_fb_pixel(int x, int y, uint8_t color);` |
| `vga_fb_pixel_rgb` | function | `headers/vga_fb.h:189` | `void vga_fb_pixel_rgb(int x, int y, uint8_t r, uint8_t g, uint8_t b);` |
| `vga_fb_ps2_owner` | function | `headers/vga_fb.h:243` | `int vga_fb_ps2_owner(int pid);` |
| `vga_fb_putc_term` | function | `headers/vga_fb.h:193` | `void vga_fb_putc_term(char c);` |
| `vga_fb_puts_term` | function | `headers/vga_fb.h:194` | `void vga_fb_puts_term(const char *s);` |
| `vga_fb_read_rgb` | function | `headers/vga_fb.h:34` | `unsigned long vga_fb_read_rgb(int x, int y);` |
| `vga_fb_rect` | function | `headers/vga_fb.h:187` | `void vga_fb_rect(int x, int y, int w, int h, uint8_t color);` |
| `vga_fb_rect_rgb` | function | `headers/vga_fb.h:190` | `void vga_fb_rect_rgb(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);` |
| `vga_fb_reset_default` | function | `headers/vga_fb.h:207` | `void vga_fb_reset_default(void);` |
| `vga_fb_resize` | function | `headers/vga_fb.h:206` | `void vga_fb_resize(int dcols, int drows);` |
| `vga_fb_set_gfx_mode` | function | `headers/vga_fb.h:303` | `void vga_fb_set_gfx_mode(int on);` |
| `vga_fb_set_gfx_palette` | function | `headers/vga_fb.h:38` | `void vga_fb_set_gfx_palette(const unsigned char *pal);` |
| `vga_fb_snap_window` | function | `headers/vga_fb.h:205` | `void vga_fb_snap_window(int zone);` |
| `vga_fb_str` | function | `headers/vga_fb.h:192` | `void vga_fb_str(int col, int row, const char *s, uint8_t fg, uint8_t bg);` |
| `vga_fb_term_close_focused` | function | `headers/vga_fb.h:246` | `int vga_fb_term_close_focused(void);` |
| `vga_fb_term_feed` | function | `headers/vga_fb.h:183` | `void vga_fb_term_feed(const char *line, int len);` |
| `vga_fb_term_ring_init` | function | `headers/vga_fb.h:182` | `void vga_fb_term_ring_init(void);` |
| `vga_fb_term_split` | function | `headers/vga_fb.h:245` | `int vga_fb_term_split(void);` |
| `vga_fb_text_cursor` | function | `headers/vga_fb.h:196` | `void vga_fb_text_cursor(int col);` |
| `vga_fb_theme_name` | function | `headers/vga_fb.h:237` | `int vga_fb_theme_name(char *dst, int cap);` |
| `vga_fb_tile_all` | function | `headers/vga_fb.h:247` | `void vga_fb_tile_all(void);` |
| `vga_fb_toggle_fullscreen` | function | `headers/vga_fb.h:203` | `void vga_fb_toggle_fullscreen(void);` |
| `vga_fb_toggle_minimize` | function | `headers/vga_fb.h:208` | `void vga_fb_toggle_minimize(void);` |
| `vga_fb_wait_tick` | function | `headers/vga_fb.h:260` | `void vga_fb_wait_tick(void);` |
| `vga_fx_burn_rect` | function | `headers/vga_fb.h:287` | `void vga_fx_burn_rect(int x, int y, int w, int h, const unsigned int *oldb, const unsigned int *newb, int stride);` |
| `vga_fx_enabled` | function | `headers/vga_fb.h:280` | `int vga_fx_enabled(void);` |
| `vga_fx_free` | function | `headers/vga_fb.h:283` | `void vga_fx_free(unsigned int *buf);` |
| `vga_fx_genie_rect` | function | `headers/vga_fb.h:289` | `void vga_fx_genie_rect(int wx, int wy, int ww, int wh, int tx, int ty, const unsigned int *bgb, const unsigned int...` |
| `vga_fx_melt_from_black` | function | `headers/vga_fb.h:286` | `void vga_fx_melt_from_black(int x, int y, int w, int h, const unsigned int *newb);` |
| `vga_fx_melt_rect` | function | `headers/vga_fb.h:284` | `void vga_fx_melt_rect(int x, int y, int w, int h, const unsigned int *oldb, const unsigned int *newb);` |
| `vga_fx_restore_rect` | function | `headers/vga_fb.h:282` | `void vga_fx_restore_rect(int x, int y, int w, int h, const unsigned int *buf);` |
| `vga_fx_snap_rect` | function | `headers/vga_fb.h:281` | `unsigned int *vga_fx_snap_rect(int x, int y, int w, int h);` |
| `wm_clear_close` | function | `headers/vga_fb.h:254` | `void wm_clear_close(void);` |
| `wm_close_pending` | function | `headers/vga_fb.h:253` | `int wm_close_pending(void);` |
| `wm_gfx_mode_active` | function | `headers/vga_fb.h:255` | `int wm_gfx_mode_active(void);` |
| `VGA_FX_COLS_MAX` | macro | `headers/vga_fx.h:27` | `#define VGA_FX_COLS_MAX` |
| `VGA_FX_CONFIG_DEFAULT` | macro | `headers/vga_fx.h:24` | `#define VGA_FX_CONFIG_DEFAULT` |
| `VGA_FX_FRAME_MS` | macro | `headers/vga_fx.h:140` | `#define VGA_FX_FRAME_MS` |
| `VGA_FX_H` | macro | `headers/vga_fx.h:13` | `#define VGA_FX_H` |
| `VGA_FX_HEAT_MAX` | macro | `headers/vga_fx.h:146` | `#define VGA_FX_HEAT_MAX` |
| `VGA_FX_HEAT_STEP` | macro | `headers/vga_fx.h:143` | `#define VGA_FX_HEAT_STEP` |
| `VGA_FX_MOTION_DEFAULT` | macro | `headers/vga_fx.h:173` | `#define VGA_FX_MOTION_DEFAULT` |
| `VGA_FX_PROG_ONE` | macro | `headers/vga_fx.h:136` | `#define VGA_FX_PROG_ONE` |
| `longer` | function | `headers/vga_fx.h:353` | `* longer (the lag), every row follows the same smoothstep toward the  * target and narrows to gen...` |
| `vga_fx_advance` | function | `headers/vga_fx.h:71` | `static inline int vga_fx_advance(const vga_fx_config_t *cfg, int *cols, int w, int h)` |
| `vga_fx_burn_compose` | function | `headers/vga_fx.h:340` | `static inline unsigned int vga_fx_burn_compose(unsigned int base, int heat)` |
| `vga_fx_burn_pixel` | function | `headers/vga_fx.h:260` | `static inline int vga_fx_burn_pixel(const vga_fx_motion_t *cfg, int thr, int prog, int *heat)` |
| `vga_fx_burn_span` | function | `headers/vga_fx.h:230` | `static inline int vga_fx_burn_span(const vga_fx_motion_t *cfg)` |
| `vga_fx_burn_threshold` | function | `headers/vga_fx.h:241` | `static inline int vga_fx_burn_threshold(const vga_fx_motion_t *cfg, int lx, int ly, int w, int h)` |
| `vga_fx_clamp_rect` | function | `headers/vga_fx.h:109` | `static inline int vga_fx_clamp_rect(int *x, int *y, int *w, int *h, int fb_w, int fb_h)` |
| `vga_fx_config_t` | struct | `headers/vga_fx.h:16` | `` |
| `vga_fx_fire_color` | function | `headers/vga_fx.h:289` | `static inline unsigned int vga_fx_fire_color(int heat)` |
| `vga_fx_front` | function | `headers/vga_fx.h:97` | `static inline int vga_fx_front(int col_y, int h)` |
| `vga_fx_hash2` | function | `headers/vga_fx.h:191` | `static inline unsigned long vga_fx_hash2(int x, int y, unsigned long seed)` |
| `vga_fx_init_cols` | function | `headers/vga_fx.h:47` | `static inline int vga_fx_init_cols(const vga_fx_config_t *cfg, int *cols, int w)` |
| `vga_fx_mix` | function | `headers/vga_fx.h:319` | `static inline unsigned int vga_fx_mix(unsigned int a, unsigned int b, int alpha)` |
| `vga_fx_motion_t` | struct | `headers/vga_fx.h:155` | `` |
| `vga_fx_noise` | function | `headers/vga_fx.h:204` | `static inline int vga_fx_noise(int x, int y, int cell, unsigned long seed)` |
| `vga_fx_rand` | function | `headers/vga_fx.h:30` | `static inline unsigned long vga_fx_rand(unsigned long *s)` |
| `vga_fx_smooth` | function | `headers/vga_fx.h:177` | `static inline int vga_fx_smooth(int q)` |
| `VMA_H` | macro | `headers/vma.h:2` | `#define VMA_H` |
| `VMA_MAX` | macro | `headers/vma.h:31` | `#define VMA_MAX` |
| `VMA_NIL` | variable | `headers/vma.h:55` | `extern vma_node_t *VMA_NIL;` |
| `base` | type_alias | `headers/vma.h:20` | `typedef struct vma_node { unsigned long base;` |
| `vma_ctx_alloc` | function | `headers/vma.h:90` | `vma_ctx_t *vma_ctx_alloc(void);` |
| `vma_ctx_bind` | function | `headers/vma.h:70` | `void vma_ctx_bind(vma_ctx_t *c);` |
| `vma_ctx_free` | function | `headers/vma.h:91` | `void vma_ctx_free(vma_ctx_t *c);` |
| `vma_ctx_init` | function | `headers/vma.h:69` | `void vma_ctx_init(vma_ctx_t *c, vma_node_t *pool);` |
| `vma_ctx_save` | function | `headers/vma.h:71` | `void vma_ctx_save(vma_ctx_t *c);` |
| `vma_ctx_t` | struct | `headers/vma.h:44` | `` |
| `vma_free_root` | variable | `headers/vma.h:57` | `extern vma_node_t *vma_free_root;` |
| `vma_legacy` | variable | `headers/vma.h:62` | `extern vma_ctx_t vma_legacy;` |
| `vma_live_root` | variable | `headers/vma.h:56` | `extern vma_node_t *vma_live_root;` |
| `vma_node` | struct | `headers/vma.h:21` | `` |
| `vma_pool` | variable | `headers/vma.h:58` | `extern vma_node_t vma_pool[VMA_MAX];` |
| `vma_pool_n` | variable | `headers/vma.h:59` | `extern int vma_pool_n;` |
| `vma_pool_ptr` | variable | `headers/vma.h:61` | `extern vma_node_t *vma_pool_ptr;` |
| `vma_spare` | variable | `headers/vma.h:60` | `extern vma_node_t *vma_spare;` |
| `vma_tree_delete` | function | `headers/vma.h:68` | `int vma_tree_delete(vma_node_t **root, unsigned long base);` |
| `vma_tree_find` | function | `headers/vma.h:66` | `vma_node_t *vma_tree_find(vma_node_t *root, unsigned long base);` |
| `vma_tree_find_containing` | function | `headers/vma.h:67` | `vma_node_t *vma_tree_find_containing(vma_node_t *root, unsigned long va);` |
| `vma_tree_init` | function | `headers/vma.h:64` | `void vma_tree_init(void);` |
| `vma_tree_insert` | function | `headers/vma.h:65` | `vma_node_t *vma_tree_insert(vma_node_t **root, unsigned long base, unsigned long len);` |
| `vma_view_load` | function | `headers/vma.h:87` | `void vma_view_load(const vma_view_t *v);` |
| `vma_view_save` | function | `headers/vma.h:86` | `void vma_view_save(vma_view_t *v);` |
| `vma_view_t` | struct | `headers/vma.h:76` | `` |
| `WM_BLUR_CHANNEL_MASK` | macro | `headers/wm_blur.h:36` | `#define WM_BLUR_CHANNEL_MASK` |
| `WM_BLUR_CONFIG_DEFAULT` | macro | `headers/wm_blur.h:47` | `#define WM_BLUR_CONFIG_DEFAULT` |
| `WM_BLUR_H` | macro | `headers/wm_blur.h:21` | `#define WM_BLUR_H` |
| `WM_BLUR_PASSES_MAX` | macro | `headers/wm_blur.h:28` | `#define WM_BLUR_PASSES_MAX` |
| `WM_BLUR_RADIUS_MAX` | macro | `headers/wm_blur.h:25` | `#define WM_BLUR_RADIUS_MAX` |
| `WM_BLUR_RECIP_SHIFT` | macro | `headers/wm_blur.h:33` | `#define WM_BLUR_RECIP_SHIFT` |
| `wm_blur_config_t` | struct | `headers/wm_blur.h:39` | `` |
| `wm_blur_config_valid` | function | `headers/wm_blur.h:50` | `static inline int wm_blur_config_valid(const wm_blur_config_t *cfg)` |
| `wm_blur_edge` | function | `headers/wm_blur.h:84` | `static inline int wm_blur_edge(int i, int n)` |
| `wm_blur_line` | function | `headers/wm_blur.h:93` | `static inline void wm_blur_line(unsigned int *px, long stride, int n, int radius,                ...` |
| `wm_blur_line_len` | function | `headers/wm_blur.h:58` | `static inline unsigned long wm_blur_line_len(int w, int h)` |
| `wm_blur_recip` | function | `headers/wm_blur.h:68` | `static inline unsigned long wm_blur_recip(int win)` |
| `WM_CHROME_ALPHA_OPAQUE` | macro | `headers/wm_chrome.h:15` | `#define WM_CHROME_ALPHA_OPAQUE` |
| `WM_CHROME_CONFIG_DEFAULT` | macro | `headers/wm_chrome.h:35` | `#define WM_CHROME_CONFIG_DEFAULT` |
| `WM_CHROME_H` | macro | `headers/wm_chrome.h:12` | `#define WM_CHROME_H` |
| `WM_CHROME_RADIUS_MAX` | macro | `headers/wm_chrome.h:38` | `#define WM_CHROME_RADIUS_MAX` |
| `by` | function | `headers/wm_chrome.h:107` | `* The shadow is the window rect shifted by (dx,dy);` |
| `wm_chrome_blend` | function | `headers/wm_chrome.h:76` | `static inline unsigned long wm_chrome_blend(unsigned long dst, unsigned long src, int alpha)` |
| `wm_chrome_blend_channel` | function | `headers/wm_chrome.h:67` | `static inline int wm_chrome_blend_channel(int dst, int src, int alpha)` |
| `wm_chrome_clamp` | function | `headers/wm_chrome.h:61` | `static inline int wm_chrome_clamp(int v)` |
| `wm_chrome_config_t` | struct | `headers/wm_chrome.h:18` | `` |
| `wm_chrome_corner_coverage` | function | `headers/wm_chrome.h:141` | `static inline int wm_chrome_corner_coverage(int radius, int x, int y)` |
| `wm_chrome_disc_coverage` | function | `headers/wm_chrome.h:162` | `static inline int wm_chrome_disc_coverage(int radius, int x, int y)` |
| `wm_chrome_gradient` | function | `headers/wm_chrome.h:95` | `static inline unsigned long wm_chrome_gradient(unsigned long base, int row, int span,            ...` |
| `wm_chrome_isqrt` | function | `headers/wm_chrome.h:41` | `static inline unsigned long wm_chrome_isqrt(unsigned long v)` |
| `wm_chrome_shadow_alpha` | function | `headers/wm_chrome.h:110` | `static inline int wm_chrome_shadow_alpha(const wm_chrome_config_t *cfg, int px, int py,          ...` |
| `wm_chrome_shift` | function | `headers/wm_chrome.h:85` | `static inline unsigned long wm_chrome_shift(unsigned long px, int delta)` |
| `WM_DOCK_ALPHA_OPAQUE` | macro | `headers/wm_dock.h:34` | `#define WM_DOCK_ALPHA_OPAQUE` |
| `WM_DOCK_FRAC_ONE` | macro | `headers/wm_dock.h:31` | `#define WM_DOCK_FRAC_ONE` |
| `WM_DOCK_H` | macro | `headers/wm_dock.h:18` | `#define WM_DOCK_H` |
| `WM_DOCK_LEVEL_ONE` | macro | `headers/wm_dock.h:21` | `#define WM_DOCK_LEVEL_ONE` |
| `WM_DOCK_REACH_MAX` | macro | `headers/wm_dock.h:25` | `#define WM_DOCK_REACH_MAX` |
| `WM_DOCK_SIZE_MAX` | macro | `headers/wm_dock.h:28` | `#define WM_DOCK_SIZE_MAX` |
| `wm_dock_abs` | function | `headers/wm_dock.h:46` | `static inline long wm_dock_abs(long v)` |
| `wm_dock_config_t` | struct | `headers/wm_dock.h:39` | `` |
| `wm_dock_level` | function | `headers/wm_dock.h:61` | `static inline int wm_dock_level(int from, int rising, unsigned long elapsed,                     ...` |
| `wm_dock_level_clamp` | function | `headers/wm_dock.h:52` | `static inline int wm_dock_level_clamp(long level)` |
| `wm_dock_mag_size` | function | `headers/wm_dock.h:78` | `static inline int wm_dock_mag_size(const wm_dock_config_t *cfg, long dist, int level)` |
| `wm_dock_sample` | function | `headers/wm_dock.h:120` | `static inline unsigned long wm_dock_sample(const unsigned char *rgba, int sw, int sh,            ...` |
| `wm_dock_src_coord` | function | `headers/wm_dock.h:104` | `static inline long wm_dock_src_coord(int o, int d, int s)` |
| `WM_COMBOS_N` | macro | `headers/wm_events.h:198` | `#define WM_COMBOS_N` |
| `WM_EVENTS_H` | macro | `headers/wm_events.h:11` | `#define WM_EVENTS_H` |
| `WM_EVENT_CONFIG_DEFAULT` | macro | `headers/wm_events.h:49` | `#define WM_EVENT_CONFIG_DEFAULT` |
| `WM_PATH_COOKED` | macro | `headers/wm_events.h:138` | `#define WM_PATH_COOKED` |
| `WM_PATH_RAW` | macro | `headers/wm_events.h:139` | `#define WM_PATH_RAW` |
| `WM_SC_DOWN` | macro | `headers/wm_events.h:121` | `#define WM_SC_DOWN` |
| `WM_SC_END` | macro | `headers/wm_events.h:125` | `#define WM_SC_END` |
| `WM_SC_ENTER` | macro | `headers/wm_events.h:111` | `#define WM_SC_ENTER` |
| `WM_SC_EQUAL` | macro | `headers/wm_events.h:113` | `#define WM_SC_EQUAL` |
| `WM_SC_HOME` | macro | `headers/wm_events.h:124` | `#define WM_SC_HOME` |
| `WM_SC_LBRACKET` | macro | `headers/wm_events.h:116` | `#define WM_SC_LBRACKET` |
| `WM_SC_LEFT` | macro | `headers/wm_events.h:122` | `#define WM_SC_LEFT` |
| `WM_SC_M` | macro | `headers/wm_events.h:118` | `#define WM_SC_M` |
| `WM_SC_MINUS` | macro | `headers/wm_events.h:112` | `#define WM_SC_MINUS` |
| `WM_SC_Q` | macro | `headers/wm_events.h:115` | `#define WM_SC_Q` |
| `WM_SC_RBRACKET` | macro | `headers/wm_events.h:117` | `#define WM_SC_RBRACKET` |
| `WM_SC_RIGHT` | macro | `headers/wm_events.h:123` | `#define WM_SC_RIGHT` |
| `WM_SC_TAB` | macro | `headers/wm_events.h:110` | `#define WM_SC_TAB` |
| `WM_SC_UP` | macro | `headers/wm_events.h:120` | `#define WM_SC_UP` |
| `WM_SC_X` | macro | `headers/wm_events.h:119` | `#define WM_SC_X` |
| `WM_SC_ZERO` | macro | `headers/wm_events.h:114` | `#define WM_SC_ZERO` |
| `WM_SNAP_BOTTOM` | macro | `headers/wm_events.h:131` | `#define WM_SNAP_BOTTOM` |
| `WM_SNAP_BOTTOM_LEFT` | macro | `headers/wm_events.h:134` | `#define WM_SNAP_BOTTOM_LEFT` |
| `WM_SNAP_BOTTOM_RIGHT` | macro | `headers/wm_events.h:135` | `#define WM_SNAP_BOTTOM_RIGHT` |
| `WM_SNAP_LEFT` | macro | `headers/wm_events.h:128` | `#define WM_SNAP_LEFT` |
| `WM_SNAP_RIGHT` | macro | `headers/wm_events.h:129` | `#define WM_SNAP_RIGHT` |
| `WM_SNAP_TOP` | macro | `headers/wm_events.h:130` | `#define WM_SNAP_TOP` |
| `WM_SNAP_TOP_LEFT` | macro | `headers/wm_events.h:132` | `#define WM_SNAP_TOP_LEFT` |
| `WM_SNAP_TOP_RIGHT` | macro | `headers/wm_events.h:133` | `#define WM_SNAP_TOP_RIGHT` |
| `wm_combo_lookup` | function | `headers/wm_events.h:201` | `static inline int wm_combo_lookup(int alt, int altgr, int sup, int e0, int sc, int path, int *zon...` |
| `wm_combo_lookup_mods` | function | `headers/wm_events.h:238` | `static inline int wm_combo_lookup_mods(const modifier_state_t *st, int e0, int sc, int path, int ...` |
| `wm_combo_t` | struct | `headers/wm_events.h:158` | `` |
| `wm_event_config_t` | struct | `headers/wm_events.h:43` | `` |
| `wm_event_suppresses_drag` | function | `headers/wm_events.h:104` | `static inline int wm_event_suppresses_drag(const wm_event_t *evt)` |
| `wm_event_t` | struct | `headers/wm_events.h:34` | `` |
| `wm_is_click_edge` | function | `headers/wm_events.h:52` | `static inline int wm_is_click_edge(const wm_event_config_t *cfg, int prev_buttons, int curr_buttons)` |
| `wm_is_release_edge` | function | `headers/wm_events.h:59` | `static inline int wm_is_release_edge(const wm_event_config_t *cfg, int prev_buttons, int curr_but...` |
| `wm_mouse_t` | struct | `headers/wm_events.h:25` | `` |
| `wm_translate_event` | function | `headers/wm_events.h:66` | `static inline wm_event_t wm_translate_event(const wm_event_config_t *cfg, const wm_mouse_t *prev,...` |
| `WM_FOCUS_H` | macro | `headers/wm_focus.h:10` | `#define WM_FOCUS_H` |
| `wm_focus_next` | function | `headers/wm_focus.h:38` | `static inline int wm_focus_next(const wm_focus_state_t *st)` |
| `wm_focus_selectable` | function | `headers/wm_focus.h:23` | `static inline int wm_focus_selectable(const wm_focus_state_t *st, int id)` |
| `wm_focus_set` | function | `headers/wm_focus.h:55` | `static inline int wm_focus_set(const wm_focus_state_t *st, int id)` |
| `wm_focus_state_t` | struct | `headers/wm_focus.h:15` | `` |
| `WM_GEOM_CONFIG_DEFAULT` | macro | `headers/wm_geom.h:22` | `#define WM_GEOM_CONFIG_DEFAULT` |
| `WM_GEOM_H` | macro | `headers/wm_geom.h:11` | `#define WM_GEOM_H` |
| `wm_clamp_point` | function | `headers/wm_geom.h:91` | `static inline void wm_clamp_point(int *px, int *py, int fb_w, int fb_h)` |
| `wm_content_rect` | function | `headers/wm_geom.h:59` | `static inline wm_rect_t wm_content_rect(const wm_geom_config_t *cfg, int px, int py, int w, int h)` |
| `wm_geom_config_t` | struct | `headers/wm_geom.h:14` | `` |
| `wm_hit_title_bar` | function | `headers/wm_geom.h:84` | `static inline int wm_hit_title_bar(const wm_geom_config_t *cfg, int wx, int wy, int w, int px, in...` |
| `wm_rect_contains` | function | `headers/wm_geom.h:39` | `static inline int wm_rect_contains(const wm_rect_t *r, int px, int py)` |
| `wm_rect_t` | struct | `headers/wm_geom.h:25` | `` |
| `wm_rect_valid` | function | `headers/wm_geom.h:33` | `static inline int wm_rect_valid(const wm_rect_t *r)` |
| `wm_scrollbar_rect` | function | `headers/wm_geom.h:71` | `static inline wm_rect_t wm_scrollbar_rect(const wm_geom_config_t *cfg, int px, int py, int conten...` |
| `wm_title_bar_rect` | function | `headers/wm_geom.h:48` | `static inline wm_rect_t wm_title_bar_rect(const wm_geom_config_t *cfg, int px, int py, int w)` |
| `Downscale` | function | `headers/wm_gfxview.h:88` | `* Downscale (fit below 1x) always takes the exact fit. Returns 1 on  * success, 0 on degenerate i...` |
| `WM_GFXVIEW_CONFIG_DEFAULT` | macro | `headers/wm_gfxview.h:41` | `#define WM_GFXVIEW_CONFIG_DEFAULT` |
| `WM_GFXVIEW_DIM_MAX` | macro | `headers/wm_gfxview.h:44` | `#define WM_GFXVIEW_DIM_MAX` |
| `WM_GFXVIEW_H` | macro | `headers/wm_gfxview.h:21` | `#define WM_GFXVIEW_H` |
| `wm_gfxview_clamp` | function | `headers/wm_gfxview.h:134` | `static inline void wm_gfxview_clamp(wm_gfxview_rect_t *r, int fb_w, int fb_h)` |
| `wm_gfxview_config_t` | struct | `headers/wm_gfxview.h:31` | `` |
| `wm_gfxview_dims_ok` | function | `headers/wm_gfxview.h:79` | `static inline int wm_gfxview_dims_ok(int w, int h)` |
| `wm_gfxview_ease` | function | `headers/wm_gfxview.h:291` | `static inline long wm_gfxview_ease(int t, int n, long den)` |
| `wm_gfxview_lerp_rect` | function | `headers/wm_gfxview.h:313` | `static inline int wm_gfxview_lerp_rect(const wm_gfxview_rect_t *a, const wm_gfxview_rect_t *b,   ...` |
| `wm_gfxview_map_point` | function | `headers/wm_gfxview.h:255` | `static inline int wm_gfxview_map_point(const wm_gfxview_t *v, int sw, int sh,                    ...` |
| `wm_gfxview_mode_name` | function | `headers/wm_gfxview.h:64` | `static inline const char *wm_gfxview_mode_name(int mode)` |
| `wm_gfxview_place_content` | function | `headers/wm_gfxview.h:160` | `static inline int wm_gfxview_place_content(const wm_gfxview_config_t *cfg, int sw, int sh,       ...` |
| `wm_gfxview_rect_same` | function | `headers/wm_gfxview.h:336` | `static inline int wm_gfxview_rect_same(const wm_gfxview_rect_t *a, const wm_gfxview_rect_t *b)` |
| `wm_gfxview_rect_t` | struct | `headers/wm_gfxview.h:47` | `` |
| `wm_gfxview_t` | struct | `headers/wm_gfxview.h:56` | `` |
| `WM_JELLY_CONFIG_DEFAULT` | macro | `headers/wm_jelly.h:48` | `#define WM_JELLY_CONFIG_DEFAULT` |
| `WM_JELLY_FP` | macro | `headers/wm_jelly.h:22` | `#define WM_JELLY_FP` |
| `WM_JELLY_GRID` | macro | `headers/wm_jelly.h:19` | `#define WM_JELLY_GRID` |
| `WM_JELLY_H` | macro | `headers/wm_jelly.h:16` | `#define WM_JELLY_H` |
| `WM_JELLY_WEIGHT_ONE` | macro | `headers/wm_jelly.h:25` | `#define WM_JELLY_WEIGHT_ONE` |
| `wm_jelly_abs` | function | `headers/wm_jelly.h:71` | `static inline int wm_jelly_abs(int v)` |
| `wm_jelly_at_rest` | function | `headers/wm_jelly.h:186` | `static inline int wm_jelly_at_rest(const wm_jelly_config_t *cfg, const wm_jelly_t *j)` |
| `wm_jelly_clamp` | function | `headers/wm_jelly.h:59` | `static inline int wm_jelly_clamp(int v, int lim)` |
| `wm_jelly_config_t` | struct | `headers/wm_jelly.h:33` | `` |
| `wm_jelly_neighbours` | function | `headers/wm_jelly.h:130` | `static inline int wm_jelly_neighbours(const int *d, int r, int c)` |
| `wm_jelly_reset` | function | `headers/wm_jelly.h:77` | `static inline void wm_jelly_reset(wm_jelly_t *j)` |
| `wm_jelly_sample` | function | `headers/wm_jelly.h:203` | `static inline void wm_jelly_sample(const wm_jelly_t *j, int x, int y, int w, int h,              ...` |
| `wm_jelly_step` | function | `headers/wm_jelly.h:155` | `static inline void wm_jelly_step(const wm_jelly_config_t *cfg, wm_jelly_t *j)` |
| `wm_jelly_t` | struct | `headers/wm_jelly.h:51` | `` |
| `WM_LAYOUT_CONFIG_DEFAULT` | macro | `headers/wm_layout.h:45` | `#define WM_LAYOUT_CONFIG_DEFAULT` |
| `WM_LAYOUT_H` | macro | `headers/wm_layout.h:12` | `#define WM_LAYOUT_H` |
| `WM_LAYOUT_MODE_COUNT` | macro | `headers/wm_layout.h:24` | `#define WM_LAYOUT_MODE_COUNT` |
| `wm_layout_cell_t` | struct | `headers/wm_layout.h:48` | `` |
| `wm_layout_clamp_cell` | function | `headers/wm_layout.h:82` | `static inline int wm_layout_clamp_cell(wm_layout_cell_t *cell, int max_cols, int max_rows)` |
| `wm_layout_compute` | function | `headers/wm_layout.h:361` | `static inline int wm_layout_compute(const wm_layout_config_t *cfg, const wm_layout_window_t *wins...` |
| `wm_layout_compute_bsp` | function | `headers/wm_layout.h:182` | `static inline int wm_layout_compute_bsp(const wm_layout_window_t *wins, int nwin, int max_cols, i...` |
| `wm_layout_compute_cascade` | function | `headers/wm_layout.h:250` | `static inline int wm_layout_compute_cascade(const wm_layout_config_t *cfg, const wm_layout_window...` |
| `wm_layout_compute_fibonacci` | function | `headers/wm_layout.h:285` | `static inline int wm_layout_compute_fibonacci(const wm_layout_config_t *cfg, const wm_layout_wind...` |
| `wm_layout_compute_tile` | function | `headers/wm_layout.h:135` | `static inline int wm_layout_compute_tile(const wm_layout_window_t *wins, int nwin, int max_cols, ...` |
| `wm_layout_config_t` | struct | `headers/wm_layout.h:36` | `` |
| `wm_layout_fullscreen_cell` | function | `headers/wm_layout.h:118` | `static inline int wm_layout_fullscreen_cell(int max_cols, int max_rows, wm_layout_cell_t *out)` |
| `wm_layout_mode_name` | function | `headers/wm_layout.h:57` | `static inline const char *wm_layout_mode_name(int mode)` |
| `wm_layout_mode_valid` | function | `headers/wm_layout.h:76` | `static inline int wm_layout_mode_valid(int mode)` |
| `wm_layout_same` | function | `headers/wm_layout.h:443` | `static inline int wm_layout_same(const wm_layout_cell_t *a, const wm_layout_cell_t *b, int n)` |
| `wm_layout_window_t` | struct | `headers/wm_layout.h:27` | `` |
| `WM_NOTIFY_H` | macro | `headers/wm_notify.h:2` | `#define WM_NOTIFY_H` |
| `WM_NOTIFY_MAX_HANDLERS` | macro | `headers/wm_notify.h:41` | `#define WM_NOTIFY_MAX_HANDLERS` |
| `wm_notify_bus_t` | struct | `headers/wm_notify.h:43` | `` |
| `wm_notify_emit` | function | `headers/wm_notify.h:76` | `static inline void wm_notify_emit(wm_notify_bus_t *bus,                                   const w...` |
| `wm_notify_event_t` | struct | `headers/wm_notify.h:30` | `` |
| `wm_notify_last` | function | `headers/wm_notify.h:90` | `static inline const wm_notify_event_t *wm_notify_last(     const wm_notify_bus_t *bus)` |
| `wm_notify_reset` | function | `headers/wm_notify.h:51` | `static inline void wm_notify_reset(wm_notify_bus_t *bus)` |
| `wm_notify_src_name` | function | `headers/wm_notify.h:98` | `static inline const char *wm_notify_src_name(int source)` |
| `wm_notify_subscribe` | function | `headers/wm_notify.h:66` | `static inline int wm_notify_subscribe(wm_notify_bus_t *bus,                                      ...` |
| `WM_RENDER_CONFIG_DEFAULT` | macro | `headers/wm_render.h:36` | `#define WM_RENDER_CONFIG_DEFAULT` |
| `WM_RENDER_H` | macro | `headers/wm_render.h:11` | `#define WM_RENDER_H` |
| `wm_build_render_plan` | function | `headers/wm_render.h:39` | `static inline int wm_build_render_plan(const wm_render_config_t *cfg, const int *present, int nte...` |
| `wm_render_config_t` | struct | `headers/wm_render.h:31` | `` |
| `wm_render_item_t` | struct | `headers/wm_render.h:25` | `` |
| `WM_TILING_H` | macro | `headers/wm_tiling.h:10` | `#define WM_TILING_H` |
| `wm_tile_cell_t` | struct | `headers/wm_tiling.h:13` | `` |
| `wm_tile_layout` | function | `headers/wm_tiling.h:22` | `static inline int wm_tile_layout(const int *present, int nterms, int gfx_active, int max_cols, in...` |
| `WM_WINDOW_GFX_ID` | macro | `headers/wm_window.h:23` | `#define WM_WINDOW_GFX_ID` |
| `WM_WINDOW_H` | macro | `headers/wm_window.h:11` | `#define WM_WINDOW_H` |
| `WM_WINDOW_MAX_TERMS` | macro | `headers/wm_window.h:26` | `#define WM_WINDOW_MAX_TERMS` |
| `wm_focus_next_id` | function | `headers/wm_window.h:77` | `static inline int wm_focus_next_id(const int *present, int nterms, int gfx_active, int focus)` |
| `wm_paint_order` | function | `headers/wm_window.h:114` | `static inline int wm_paint_order(const int *present, int nterms, int focus, int *order, int cap)` |
| `wm_window_active` | function | `headers/wm_window.h:41` | `static inline int wm_window_active(const wm_window_t *w)` |
| `wm_window_contains` | function | `headers/wm_window.h:58` | `static inline int wm_window_contains(const wm_window_t *w, int px, int py)` |
| `wm_window_rect` | function | `headers/wm_window.h:47` | `static inline wm_rect_t wm_window_rect(const wm_window_t *w)` |
| `wm_window_t` | struct | `headers/wm_window.h:29` | `` |
| `wm_window_title_hits` | function | `headers/wm_window.h:68` | `static inline int wm_window_title_hits(const wm_geom_config_t *cfg, const wm_window_t *w, int px,...` |
| `ZIP_H` | macro | `headers/zip.h:2` | `#define ZIP_H` |
| `miniz` | function | `headers/zip.h:6` | `* * The shell builtins over miniz (see zip.c) are declared here so kernel.c's * shell dispatcher can route the...` |
| `shell_cmd_zip` | function | `headers/zip.h:15` | `void shell_cmd_zip(int argc, char **argv);` |
| `BOOTLOG_MAX` | macro | `kernel.c:190` | `#define BOOTLOG_MAX` |
| `KSYM_MAX` | macro | `kernel.c:109` | `#define KSYM_MAX` |
| `__attribute__` | function | `kernel.c:209` | `__attribute__((section(".init.text"))) void kmain(void)` |
| `bootlog_mark` | function | `kernel.c:194` | `void bootlog_mark(const char *name)` |
| `bootlog_report` | function | `kernel.c:201` | `void bootlog_report(void)` |
| `kstack` | function | `kernel.c:148` | `* Reading gs:8 instead resolves every thread to the wrong kstack (0 on * the BSP, 1 on APs): harmless while a single...` |
| `ksyscall` | function | `kernel.c:132` | `extern long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);` |
| `ms` | function | `kernel.c:187` | `* 0 ms (TSC ticks since power-on divided down, still monotonic);` |
| `ramdisk_end` | variable | `kernel.c:182` | `extern char ramdisk_end[];` |
| `ramdisk_start` | variable | `kernel.c:181` | `extern char ramdisk_start[];` |
| `size` | function | `kernel.c:261` | `* image size (see kernel.ld);` |
| `syscall_init` | function | `kernel.c:119` | `void syscall_init(void)` |
| `syscall_kstack` | variable | `kernel.c:117` | `extern unsigned long syscall_kstack;` |
| `table` | function | `kernel.c:106` | `* Symbol table (for resolving program references) * ================================================================...` |
| `tables` | function | `kernel.c:283` | `* tables (already built above) for its uncached register window and the      * heap for its rings...` |
| `abi_check_manifest` | function | `kernel/abi.c:74` | `int abi_check_manifest(void)` |
| `abi_parse_num` | function | `kernel/abi.c:20` | `static int abi_parse_num(const char **pp, const char *end, unsigned long *out)` |
| `abi_verify` | function | `kernel/abi.c:38` | `int abi_verify(const char *text, long version, unsigned long checksum)` |
| `ACPI_FADT_BOOT_ARCH_OFF` | macro | `kernel/acpi.c:46` | `#define ACPI_FADT_BOOT_ARCH_OFF` |
| `ACPI_FADT_DSDT_OFF` | macro | `kernel/acpi.c:39` | `#define ACPI_FADT_DSDT_OFF` |
| `ACPI_FADT_ENABLE_OFF` | macro | `kernel/acpi.c:41` | `#define ACPI_FADT_ENABLE_OFF` |
| `ACPI_FADT_FLAGS_OFF` | macro | `kernel/acpi.c:47` | `#define ACPI_FADT_FLAGS_OFF` |
| `ACPI_FADT_PM1A_CNT_OFF` | macro | `kernel/acpi.c:43` | `#define ACPI_FADT_PM1A_CNT_OFF` |
| `ACPI_FADT_PM1A_EVT_OFF` | macro | `kernel/acpi.c:42` | `#define ACPI_FADT_PM1A_EVT_OFF` |
| `ACPI_FADT_PM1B_CNT_OFF` | macro | `kernel/acpi.c:44` | `#define ACPI_FADT_PM1B_CNT_OFF` |
| `ACPI_FADT_PM1_EVT_LEN_OFF` | macro | `kernel/acpi.c:45` | `#define ACPI_FADT_PM1_EVT_LEN_OFF` |
| `ACPI_FADT_RESET_REG_OFF` | macro | `kernel/acpi.c:48` | `#define ACPI_FADT_RESET_REG_OFF` |
| `ACPI_FADT_RESET_VAL_OFF` | macro | `kernel/acpi.c:49` | `#define ACPI_FADT_RESET_VAL_OFF` |
| `ACPI_FADT_SMI_CMD_OFF` | macro | `kernel/acpi.c:40` | `#define ACPI_FADT_SMI_CMD_OFF` |
| `ACPI_FADT_X_DSDT_OFF` | macro | `kernel/acpi.c:50` | `#define ACPI_FADT_X_DSDT_OFF` |
| `ACPI_FADT_X_PM1A_CNT_OFF` | macro | `kernel/acpi.c:51` | `#define ACPI_FADT_X_PM1A_CNT_OFF` |
| `ACPI_FADT_X_PM1B_CNT_OFF` | macro | `kernel/acpi.c:52` | `#define ACPI_FADT_X_PM1B_CNT_OFF` |
| `ACPI_GAS_ADDR_OFF` | macro | `kernel/acpi.c:54` | `#define ACPI_GAS_ADDR_OFF` |
| `ACPI_GAS_LEN` | macro | `kernel/acpi.c:53` | `#define ACPI_GAS_LEN` |
| `ACPI_HDR_LEN_OFF` | macro | `kernel/acpi.c:20` | `#define ACPI_HDR_LEN_OFF` |
| `ACPI_MADT_ENTRIES_OFF` | macro | `kernel/acpi.c:26` | `#define ACPI_MADT_ENTRIES_OFF` |
| `ACPI_MADT_ENTRY_HDR` | macro | `kernel/acpi.c:27` | `#define ACPI_MADT_ENTRY_HDR` |
| `ACPI_MADT_FLAGS_OFF` | macro | `kernel/acpi.c:25` | `#define ACPI_MADT_FLAGS_OFF` |
| `ACPI_MADT_IOAPIC` | macro | `kernel/acpi.c:29` | `#define ACPI_MADT_IOAPIC` |
| `ACPI_MADT_IOAPIC_LEN` | macro | `kernel/acpi.c:34` | `#define ACPI_MADT_IOAPIC_LEN` |
| `ACPI_MADT_ISO` | macro | `kernel/acpi.c:30` | `#define ACPI_MADT_ISO` |
| `ACPI_MADT_ISO_LEN` | macro | `kernel/acpi.c:35` | `#define ACPI_MADT_ISO_LEN` |
| `ACPI_MADT_LAPIC` | macro | `kernel/acpi.c:28` | `#define ACPI_MADT_LAPIC` |
| `ACPI_MADT_LAPIC_LEN` | macro | `kernel/acpi.c:33` | `#define ACPI_MADT_LAPIC_LEN` |
| `ACPI_MADT_LAPIC_OFF` | macro | `kernel/acpi.c:24` | `#define ACPI_MADT_LAPIC_OFF` |
| `ACPI_MADT_LAPIC_OVR` | macro | `kernel/acpi.c:31` | `#define ACPI_MADT_LAPIC_OVR` |
| `ACPI_MADT_LAPIC_OVR_LEN` | macro | `kernel/acpi.c:36` | `#define ACPI_MADT_LAPIC_OVR_LEN` |
| `ACPI_MADT_X2APIC` | macro | `kernel/acpi.c:32` | `#define ACPI_MADT_X2APIC` |
| `ACPI_MADT_X2APIC_LEN` | macro | `kernel/acpi.c:37` | `#define ACPI_MADT_X2APIC_LEN` |
| `ACPI_RSDP_LEN_OFF` | macro | `kernel/acpi.c:16` | `#define ACPI_RSDP_LEN_OFF` |
| `ACPI_RSDP_OEM_OFF` | macro | `kernel/acpi.c:14` | `#define ACPI_RSDP_OEM_OFF` |
| `ACPI_RSDP_REV2` | macro | `kernel/acpi.c:18` | `#define ACPI_RSDP_REV2` |
| `ACPI_RSDP_REV_OFF` | macro | `kernel/acpi.c:13` | `#define ACPI_RSDP_REV_OFF` |
| `ACPI_RSDP_RSDT_OFF` | macro | `kernel/acpi.c:15` | `#define ACPI_RSDP_RSDT_OFF` |
| `ACPI_RSDP_SIG` | macro | `kernel/acpi.c:11` | `#define ACPI_RSDP_SIG` |
| `ACPI_RSDP_SIG_LEN` | macro | `kernel/acpi.c:12` | `#define ACPI_RSDP_SIG_LEN` |
| `ACPI_RSDP_XSDT_OFF` | macro | `kernel/acpi.c:17` | `#define ACPI_RSDP_XSDT_OFF` |
| `ACPI_RSDT_ENTRY_LEN` | macro | `kernel/acpi.c:21` | `#define ACPI_RSDT_ENTRY_LEN` |
| `ACPI_XSDT_ENTRY_LEN` | macro | `kernel/acpi.c:22` | `#define ACPI_XSDT_ENTRY_LEN` |
| `AML_BYTE_PREFIX` | macro | `kernel/acpi.c:61` | `#define AML_BYTE_PREFIX` |
| `AML_DWORD_PREFIX` | macro | `kernel/acpi.c:63` | `#define AML_DWORD_PREFIX` |
| `AML_NAME_OP` | macro | `kernel/acpi.c:56` | `#define AML_NAME_OP` |
| `AML_ONE_OP` | macro | `kernel/acpi.c:60` | `#define AML_ONE_OP` |
| `AML_PACKAGE_OP` | macro | `kernel/acpi.c:58` | `#define AML_PACKAGE_OP` |
| `AML_PKGLEN_BYTES_MASK` | macro | `kernel/acpi.c:65` | `#define AML_PKGLEN_BYTES_MASK` |
| `AML_PKGLEN_BYTES_SHIFT` | macro | `kernel/acpi.c:64` | `#define AML_PKGLEN_BYTES_SHIFT` |
| `AML_ROOT_PREFIX` | macro | `kernel/acpi.c:57` | `#define AML_ROOT_PREFIX` |
| `AML_S5_NAME` | macro | `kernel/acpi.c:66` | `#define AML_S5_NAME` |
| `AML_WORD_PREFIX` | macro | `kernel/acpi.c:62` | `#define AML_WORD_PREFIX` |
| `AML_ZERO_OP` | macro | `kernel/acpi.c:59` | `#define AML_ZERO_OP` |
| `acpi_checksum` | function | `kernel/acpi.c:90` | `uint8_t acpi_checksum(const void *p, uint32_t len)` |
| `acpi_parse` | function | `kernel/acpi.c:329` | `int acpi_parse(uint64_t rsdp_phys, acpi_view_fn view, void *ctx,                acpi_info_t *out)` |
| `acpi_pm1_sleep_value` | function | `kernel/acpi.c:183` | `uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ)` |
| `acpi_rsdp_scan` | function | `kernel/acpi.c:111` | `long acpi_rsdp_scan(const void *buf, uint32_t len)` |
| `acpi_rsdp_valid` | function | `kernel/acpi.c:98` | `int acpi_rsdp_valid(const void *p, uint32_t avail)` |
| `acpi_s5_from_aml` | function | `kernel/acpi.c:150` | `int acpi_s5_from_aml(const uint8_t *aml, uint32_t len,                      uint8_t *typa, uint8_...` |
| `add_cpu` | function | `kernel/acpi.c:212` | `static void add_cpu(acpi_info_t *out, uint32_t apic_id, uint32_t uid,                     uint32_...` |
| `aml_slp_elem` | function | `kernel/acpi.c:124` | `static int aml_slp_elem(const uint8_t *aml, uint32_t len, uint32_t *pos,                         ...` |
| `bytes_eq` | function | `kernel/acpi.c:83` | `static int bytes_eq(const uint8_t *a, const char *b, uint32_t n)` |
| `fadt_port` | function | `kernel/acpi.c:278` | `static uint32_t fadt_port(const uint8_t *t, uint32_t len, uint32_t off32,                        ...` |
| `note_table` | function | `kernel/acpi.c:320` | `static void note_table(acpi_info_t *out, const uint8_t *sig)` |
| `parse_fadt` | function | `kernel/acpi.c:290` | `static void parse_fadt(const uint8_t *t, uint32_t len, acpi_info_t *out)` |
| `parse_madt` | function | `kernel/acpi.c:229` | `static void parse_madt(const uint8_t *t, uint32_t len, acpi_info_t *out)` |
| `rd16` | function | `kernel/acpi.c:69` | `static uint16_t rd16(const uint8_t *p)` |
| `rd32` | function | `kernel/acpi.c:73` | `static uint32_t rd32(const uint8_t *p)` |
| `rd64` | function | `kernel/acpi.c:78` | `static uint64_t rd64(const uint8_t *p)` |
| `table_view` | function | `kernel/acpi.c:193` | `static const uint8_t *table_view(uint64_t phys, acpi_view_fn view, void *ctx,                    ...` |
| `ACPI_ENABLE_WAIT_MS` | macro | `kernel/acpi_hw.c:21` | `#define ACPI_ENABLE_WAIT_MS` |
| `ACPI_IDENTITY_LIMIT` | macro | `kernel/acpi_hw.c:17` | `#define ACPI_IDENTITY_LIMIT` |
| `ACPI_MAX_WINDOWS` | macro | `kernel/acpi_hw.c:20` | `#define ACPI_MAX_WINDOWS` |
| `ACPI_PAGE_MASK` | macro | `kernel/acpi_hw.c:18` | `#define ACPI_PAGE_MASK` |
| `ACPI_PORT_MAX` | macro | `kernel/acpi_hw.c:24` | `#define ACPI_PORT_MAX` |
| `ACPI_RESET_WAIT_MS` | macro | `kernel/acpi_hw.c:23` | `#define ACPI_RESET_WAIT_MS` |
| `ACPI_SLEEP_WAIT_MS` | macro | `kernel/acpi_hw.c:22` | `#define ACPI_SLEEP_WAIT_MS` |
| `ACPI_WINDOW_BYTES` | macro | `kernel/acpi_hw.c:19` | `#define ACPI_WINDOW_BYTES` |
| `KBC_CMD_PULSE_RESET` | macro | `kernel/acpi_hw.c:31` | `#define KBC_CMD_PULSE_RESET` |
| `KBC_DRAIN_SPINS` | macro | `kernel/acpi_hw.c:32` | `#define KBC_DRAIN_SPINS` |
| `KBC_STATUS_IBF` | macro | `kernel/acpi_hw.c:30` | `#define KBC_STATUS_IBF` |
| `KBC_STATUS_PORT` | macro | `kernel/acpi_hw.c:29` | `#define KBC_STATUS_PORT` |
| `PCI_RESET_HARD` | macro | `kernel/acpi_hw.c:28` | `#define PCI_RESET_HARD` |
| `PCI_RESET_PORT` | macro | `kernel/acpi_hw.c:26` | `#define PCI_RESET_PORT` |
| `PCI_RESET_SOFT` | macro | `kernel/acpi_hw.c:27` | `#define PCI_RESET_SOFT` |
| `QEMU_PM1A_CNT_PORT` | macro | `kernel/acpi_hw.c:33` | `#define QEMU_PM1A_CNT_PORT` |
| `QEMU_SLP_EN_S5` | macro | `kernel/acpi_hw.c:34` | `#define QEMU_SLP_EN_S5` |
| `__attribute__` | function | `kernel/acpi_hw.c:216` | `struct __attribute__((packed))` |
| `acpi_enter_acpi_mode` | function | `kernel/acpi_hw.c:142` | `static int acpi_enter_acpi_mode(const acpi_info_t *a)` |
| `acpi_init` | function | `kernel/acpi_hw.c:116` | `int acpi_init(void)` |
| `acpi_kernel_view` | function | `kernel/acpi_hw.c:51` | `static const void *acpi_kernel_view(uint64_t phys, uint32_t len, void *ctx)` |
| `acpi_locate_rsdp` | function | `kernel/acpi_hw.c:89` | `static unsigned long acpi_locate_rsdp(void)` |
| `acpi_platform` | function | `kernel/acpi_hw.c:129` | `const acpi_info_t *acpi_platform(void)` |
| `acpi_pm1_sleep` | function | `kernel/acpi_hw.c:158` | `static void acpi_pm1_sleep(unsigned port, unsigned typ)` |
| `acpi_poweroff` | function | `kernel/acpi_hw.c:164` | `int acpi_poweroff(void)` |
| `acpi_report` | function | `kernel/acpi_hw.c:223` | `void acpi_report(void)` |
| `acpi_reset` | function | `kernel/acpi_hw.c:178` | `int acpi_reset(void)` |
| `acpi_scan_low` | function | `kernel/acpi_hw.c:79` | `static unsigned long acpi_scan_low(unsigned long start, unsigned long end)` |
| `acpi_wait_ms` | function | `kernel/acpi_hw.c:134` | `static void acpi_wait_ms(unsigned long ms)` |
| `acpi_window_t` | struct | `kernel/acpi_hw.c:39` | `` |
| `map` | function | `kernel/acpi_hw.c:16` | `* identity map (PDPT slot 0);` |
| `platform_poweroff` | function | `kernel/acpi_hw.c:195` | `void platform_poweroff(void)` |
| `platform_reboot` | function | `kernel/acpi_hw.c:203` | `void platform_reboot(void)` |
| `batch_exec` | function | `kernel/batch.c:19` | `long batch_exec(const batch_op_t *ops, long *results, int count,                 int *completed, ...` |
| `CLIP_MAX` | macro | `kernel/clip.c:17` | `#define CLIP_MAX` |
| `clip_clear` | function | `kernel/clip.c:48` | `void clip_clear(void)` |
| `clip_len_get` | function | `kernel/clip.c:55` | `int clip_len_get(void)` |
| `clip_set` | function | `kernel/clip.c:25` | `int clip_set(const char *data, unsigned long len)` |
| `REDIR_INITIAL_CAP` | macro | `kernel/console.c:96` | `#define REDIR_INITIAL_CAP` |
| `REDIR_MAX_BYTES` | macro | `kernel/console.c:97` | `#define REDIR_MAX_BYTES` |
| `VGA_LINE_MAX` | macro | `kernel/console.c:226` | `#define VGA_LINE_MAX` |
| `XXH_STATIC_LINKING_ONLY` | macro | `kernel/console.c:4` | `#define XXH_STATIC_LINKING_ONLY` |
| `redir_grow` | function | `kernel/console.c:110` | `static int redir_grow(void)` |
| `redirect_active` | function | `kernel/console.c:120` | `int redirect_active(void)` |
| `redirect_begin` | function | `kernel/console.c:139` | `int redirect_begin(void)` |
| `redirect_commit` | function | `kernel/console.c:147` | `int redirect_commit(const char *path, int append_mode)` |
| `redirect_discard` | function | `kernel/console.c:216` | `void redirect_discard(void)` |
| `redirect_pending` | function | `kernel/console.c:185` | `unsigned long redirect_pending(void)` |
| `redirect_putc` | function | `kernel/console.c:122` | `static int redirect_putc(char c)` |
| `redirect_resume` | function | `kernel/console.c:135` | `void redirect_resume(int was)` |
| `redirect_suspend` | function | `kernel/console.c:129` | `int redirect_suspend(void)` |
| `redirect_take_into` | function | `kernel/console.c:196` | `unsigned long redirect_take_into(char *dst, unsigned long cap,         unsigned long *len_out)` |
| `register_libc_symbols` | function | `kernel/console.c:287` | `void register_libc_symbols(void)` |
| `vga_clear` | function | `kernel/console.c:25` | `void vga_clear(void)` |
| `vga_cursor_enable` | function | `kernel/console.c:81` | `void vga_cursor_enable(int on)` |
| `vga_get_color` | function | `kernel/console.c:21` | `char vga_get_color(void)` |
| `vga_get_x` | function | `kernel/console.c:18` | `int vga_get_x(void)` |
| `vga_get_y` | function | `kernel/console.c:19` | `int vga_get_y(void)` |
| `vga_line_feed` | function | `kernel/console.c:231` | `static void vga_line_feed(void)` |
| `vga_newline` | function | `kernel/console.c:75` | `void vga_newline(void)` |
| `vga_offset` | function | `kernel/console.c:23` | `static inline unsigned vga_offset(int x, int y)` |
| `vga_putc` | function | `kernel/console.c:237` | `void vga_putc(char c)` |
| `vga_puts` | function | `kernel/console.c:283` | `void vga_puts(const char *s)` |
| `vga_raw_space` | function | `kernel/console.c:88` | `static void vga_raw_space(void)` |
| `vga_scroll` | function | `kernel/console.c:56` | `void vga_scroll(void)` |
| `vga_set_cursor` | function | `kernel/console.c:36` | `void vga_set_cursor(int x, int y)` |
| `vga_set_xy` | function | `kernel/console.c:20` | `void vga_set_xy(int x, int y)` |
| `ESC` | function | `kernel/console_in.c:157` | `* The bound keeps a bare ESC (never completed into a sequence) from  * hanging the reader. */ #de...` |
| `MAX_SEQ_POLL` | macro | `kernel/console_in.c:159` | `#define MAX_SEQ_POLL` |
| `PB_LEN` | macro | `kernel/console_in.c:18` | `#define PB_LEN` |
| `SB_EXIT` | macro | `kernel/console_in.c:320` | `#define SB_EXIT` |
| `SB_LEN` | macro | `kernel/console_in.c:295` | `#define SB_LEN` |
| `SB_PGDN` | macro | `kernel/console_in.c:319` | `#define SB_PGDN` |
| `SB_PGUP` | macro | `kernel/console_in.c:318` | `#define SB_PGUP` |
| `console_getc` | function | `kernel/console_in.c:217` | `int console_getc(void)` |
| `console_history_page` | function | `kernel/console_in.c:204` | `void console_history_page(int dir)` |
| `console_job_get` | function | `kernel/console_in.c:281` | `int console_job_get(void)` |
| `console_job_try` | function | `kernel/console_in.c:271` | `int console_job_try(void)` |
| `console_peek` | function | `kernel/console_in.c:247` | `int console_peek(void)` |
| `console_poll_usb` | function | `kernel/console_in.c:93` | `static void console_poll_usb(void)` |
| `console_ps2_live` | function | `kernel/console_in.c:106` | `static int console_ps2_live(void)` |
| `console_raw_get` | function | `kernel/console_in.c:264` | `int console_raw_get(void)` |
| `console_raw_try` | function | `kernel/console_in.c:260` | `int console_raw_try(void)` |
| `console_stdin_active` | function | `kernel/console_in.c:56` | `int console_stdin_active(void)` |
| `console_stdin_clear` | function | `kernel/console_in.c:46` | `void console_stdin_clear(void)` |
| `console_stdin_push` | function | `kernel/console_in.c:32` | `int console_stdin_push(const char *data, unsigned long len)` |
| `console_ungetc` | function | `kernel/console_in.c:85` | `void console_ungetc(unsigned char c)` |
| `consume_page_after_esc` | function | `kernel/console_in.c:178` | `static int consume_page_after_esc(void)` |
| `pb_count` | function | `kernel/console_in.c:61` | `static int pb_count(void)` |
| `pb_empty` | function | `kernel/console_in.c:60` | `static int pb_empty(void)` |
| `pb_peek` | function | `kernel/console_in.c:78` | `static int pb_peek(void)` |
| `pb_pop` | function | `kernel/console_in.c:72` | `static int pb_pop(void)` |
| `pb_push_back` | function | `kernel/console_in.c:62` | `static void pb_push_back(unsigned char c)` |
| `pb_push_front` | function | `kernel/console_in.c:67` | `static void pb_push_front(unsigned char c)` |
| `raw_blocking_getc` | function | `kernel/console_in.c:118` | `static int raw_blocking_getc(void)` |
| `raw_try_getc` | function | `kernel/console_in.c:139` | `static int raw_try_getc(void)` |
| `sb_next` | function | `kernel/console_in.c:325` | `static int sb_next(void)` |
| `scrollback_render` | function | `kernel/console_in.c:297` | `static void scrollback_render(int voff, int total, const unsigned char *saved)` |
| `scrollback_view` | function | `kernel/console_in.c:335` | `static void scrollback_view(int initial_dir)` |
| `cvm_main` | function | `kernel/cvm_host.c:497` | `int cvm_main(int argc, char **argv)` |
| `kformat` | function | `kernel/cvm_host.c:313` | `static void kformat(void *ctx, const char *fmt, uint64_t *argv, int argc)` |
| `kout_char` | function | `kernel/cvm_host.c:288` | `static void kout_char(void *ctx, char c)` |
| `kout_sink` | struct | `kernel/cvm_host.c:281` | `` |
| `kout_uint` | function | `kernel/cvm_host.c:300` | `static void kout_uint(void *ctx, unsigned long long v, int base, int upper)` |
| `n_atol` | function | `kernel/cvm_host.c:236` | `static int64_t n_atol(void *vm, int ac, uint64_t *av)` |
| `n_calloc` | function | `kernel/cvm_host.c:98` | `static int64_t n_calloc(void *vm, int ac, uint64_t *av)` |
| `n_exit` | function | `kernel/cvm_host.c:114` | `static int64_t n_exit(void *vm, int ac, uint64_t *av)` |
| `n_fclose` | function | `kernel/cvm_host.c:128` | `static int64_t n_fclose(void *vm, int ac, uint64_t *av)` |
| `n_fflush` | function | `kernel/cvm_host.c:191` | `static int64_t n_fflush(void *vm, int ac, uint64_t *av)` |
| `n_fgetc` | function | `kernel/cvm_host.c:179` | `static int64_t n_fgetc(void *vm, int ac, uint64_t *av)` |
| `n_fopen` | function | `kernel/cvm_host.c:121` | `static int64_t n_fopen(void *vm, int ac, uint64_t *av)` |
| `n_fprintf` | function | `kernel/cvm_host.c:390` | `static int64_t n_fprintf(void *vm, int ac, uint64_t *av)` |
| `n_fputc` | function | `kernel/cvm_host.c:173` | `static int64_t n_fputc(void *vm, int ac, uint64_t *av)` |
| `n_fputs` | function | `kernel/cvm_host.c:167` | `static int64_t n_fputs(void *vm, int ac, uint64_t *av)` |
| `n_fread` | function | `kernel/cvm_host.c:134` | `static int64_t n_fread(void *vm, int ac, uint64_t *av)` |
| `n_free` | function | `kernel/cvm_host.c:93` | `static int64_t n_free(void *vm, int ac, uint64_t *av)` |
| `n_fseek` | function | `kernel/cvm_host.c:148` | `static int64_t n_fseek(void *vm, int ac, uint64_t *av)` |
| `n_ftell` | function | `kernel/cvm_host.c:154` | `static int64_t n_ftell(void *vm, int ac, uint64_t *av)` |
| `n_fwrite` | function | `kernel/cvm_host.c:141` | `static int64_t n_fwrite(void *vm, int ac, uint64_t *av)` |
| `n_malloc` | function | `kernel/cvm_host.c:88` | `static int64_t n_malloc(void *vm, int ac, uint64_t *av)` |
| `n_memcmp` | function | `kernel/cvm_host.c:68` | `static int64_t n_memcmp(void *vm, int ac, uint64_t *av)` |
| `n_memcpy` | function | `kernel/cvm_host.c:48` | `static int64_t n_memcpy(void *vm, int ac, uint64_t *av)` |
| `n_memmove` | function | `kernel/cvm_host.c:61` | `static int64_t n_memmove(void *vm, int ac, uint64_t *av)` |
| `n_memset` | function | `kernel/cvm_host.c:55` | `static int64_t n_memset(void *vm, int ac, uint64_t *av)` |
| `n_printf` | function | `kernel/cvm_host.c:403` | `static int64_t n_printf(void *vm, int ac, uint64_t *av)` |
| `n_putchar` | function | `kernel/cvm_host.c:197` | `static int64_t n_putchar(void *vm, int ac, uint64_t *av)` |
| `n_puts` | function | `kernel/cvm_host.c:228` | `static int64_t n_puts(void *vm, int ac, uint64_t *av)` |
| `n_read` | function | `kernel/cvm_host.c:213` | `static int64_t n_read(void *vm, int ac, uint64_t *av)` |
| `n_realloc` | function | `kernel/cvm_host.c:106` | `static int64_t n_realloc(void *vm, int ac, uint64_t *av)` |
| `n_rewind` | function | `kernel/cvm_host.c:160` | `static int64_t n_rewind(void *vm, int ac, uint64_t *av)` |
| `n_sprintf` | function | `kernel/cvm_host.c:418` | `static int64_t n_sprintf(void *vm, int ac, uint64_t *av)` |
| `n_stderr_addr` | function | `kernel/cvm_host.c:262` | `static int64_t n_stderr_addr(void *vm, int ac, uint64_t *av)` |
| `n_stdin_addr` | function | `kernel/cvm_host.c:272` | `static int64_t n_stdin_addr(void *vm, int ac, uint64_t *av)` |
| `n_stdout_addr` | function | `kernel/cvm_host.c:267` | `static int64_t n_stdout_addr(void *vm, int ac, uint64_t *av)` |
| `n_strchr` | function | `kernel/cvm_host.c:75` | `static int64_t n_strchr(void *vm, int ac, uint64_t *av)` |
| `n_strcmp` | function | `kernel/cvm_host.c:22` | `static int64_t n_strcmp(void *vm, int ac, uint64_t *av)` |
| `n_strcpy` | function | `kernel/cvm_host.c:35` | `static int64_t n_strcpy(void *vm, int ac, uint64_t *av)` |
| `n_strncmp` | function | `kernel/cvm_host.c:28` | `static int64_t n_strncmp(void *vm, int ac, uint64_t *av)` |

Next: [SYMBOLS_p9.md](SYMBOLS_p9.md)

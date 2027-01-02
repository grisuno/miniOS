# Symbols (page 33 of 36)
Previous: [SYMBOLS_p32.md](SYMBOLS_p32.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `vedit_lang_name` | function | `progs/vedit/vedit.c:464` | `static const char *vedit_lang_name(int lang)` |
| `vedit_lang_of` | function | `progs/vedit/vedit.c:443` | `static int vedit_lang_of(const char *fname)` |
| `vedit_link_fmt` | function | `progs/vedit/vedit.c:2296` | `static int vedit_link_fmt(const char *s)` |
| `vedit_list_buffers` | function | `progs/vedit/vedit.c:2954` | `static void vedit_list_buffers(void)` |
| `vedit_load` | function | `progs/vedit/vedit.c:2040` | `static int vedit_load(void)` |
| `vedit_magic_atom` | function | `progs/vedit/vedit.c:1051` | `static int vedit_magic_atom(const char *pat, int c, int *atom_len)` |
| `vedit_magic_class` | function | `progs/vedit/vedit.c:1029` | `static int vedit_magic_class(int c, const char *cls)` |
| `vedit_magic_here` | function | `progs/vedit/vedit.c:1074` | `static int vedit_magic_here(const char *text, const char *pat, int *mlen)` |
| `vedit_magic_match` | function | `progs/vedit/vedit.c:1135` | `static int vedit_magic_match(const char *text, const char *pat, int *mlen)` |
| `vedit_match_at` | function | `progs/vedit/vedit.c:1611` | `static int vedit_match_at(int row, int col, const char *needle, int magic,                       ...` |
| `vedit_msg` | macro | `progs/vedit/vedit.c:289` | `#define vedit_msg` |
| `vedit_next_buffer` | function | `progs/vedit/vedit.c:1192` | `static int vedit_next_buffer(void)` |
| `vedit_next_error` | function | `progs/vedit/vedit.c:3633` | `static void vedit_next_error(void)` |
| `vedit_next_pane` | function | `progs/vedit/vedit.c:2830` | `static void vedit_next_pane(void)` |
| `vedit_open_in_buffer` | function | `progs/vedit/vedit.c:2111` | `static int vedit_open_in_buffer(const char *fname, int ro)` |
| `vedit_pane_load` | function | `progs/vedit/vedit.c:2790` | `static void vedit_pane_load(int p)` |
| `vedit_pane_save` | function | `progs/vedit/vedit.c:2774` | `static void vedit_pane_save(int p)` |
| `vedit_parse_key` | function | `progs/vedit/vedit.c:2878` | `static int vedit_parse_key(const char *s)` |
| `vedit_parse_keyword` | function | `progs/vedit/vedit.c:426` | `static int vedit_parse_keyword(const char *t, int len, int i,                                cons...` |
| `vedit_parse_number` | function | `progs/vedit/vedit.c:411` | `static int vedit_parse_number(const char *t, int len, int i, int allow_quote)` |
| `vedit_pool` | macro | `progs/vedit/vedit.c:278` | `#define vedit_pool` |
| `vedit_print_log` | function | `progs/vedit/vedit.c:2309` | `static void vedit_print_log(const char *path)` |
| `vedit_prompt_find` | function | `progs/vedit/vedit.c:3784` | `static void vedit_prompt_find(void)` |
| `vedit_prompt_isearch` | function | `progs/vedit/vedit.c:3788` | `static void vedit_prompt_isearch(int dir)` |
| `vedit_prompt_key` | function | `progs/vedit/vedit.c:4237` | `static void vedit_prompt_key(int key)` |
| `vedit_prompt_open` | function | `progs/vedit/vedit.c:3773` | `static void vedit_prompt_open(const char *label, int mode)` |
| `vedit_prompt_saveas` | function | `progs/vedit/vedit.c:3849` | `static void vedit_prompt_saveas(void)` |
| `vedit_qrep_answer` | function | `progs/vedit/vedit.c:3810` | `static void vedit_qrep_answer(int key)` |
| `vedit_qrep_next` | function | `progs/vedit/vedit.c:3798` | `static void vedit_qrep_next(int r, int c)` |
| `vedit_read_key_poll` | function | `progs/vedit/vedit.c:3681` | `static int vedit_read_key_poll(void)` |
| `vedit_region` | function | `progs/vedit/vedit.c:1233` | `static int vedit_region(int *y0, int *x0, int *y1, int *x1)` |
| `vedit_region_to_clip` | function | `progs/vedit/vedit.c:3372` | `static int vedit_region_to_clip(void)` |
| `vedit_replace_all` | function | `progs/vedit/vedit.c:1750` | `static int vedit_replace_all(const char *old_s, const char *new_s,                              i...` |
| `vedit_replace_at` | function | `progs/vedit/vedit.c:1730` | `static int vedit_replace_at(int row, int col, const char *old_s,                             cons...` |
| `vedit_row_ptr` | function | `progs/vedit/vedit.c:754` | `static char *vedit_row_ptr(int idx)` |
| `vedit_run_kind` | function | `progs/vedit/vedit.c:2379` | `static int vedit_run_kind(const char *fname)` |
| `vedit_run_rc` | function | `progs/vedit/vedit.c:3203` | `static void vedit_run_rc(const char *path)` |
| `vedit_save` | function | `progs/vedit/vedit.c:1977` | `static int vedit_save(void)` |
| `vedit_scan_line` | function | `progs/vedit/vedit.c:474` | `static int vedit_scan_line(const char *t, int len, int st)` |
| `vedit_search_fwd` | function | `progs/vedit/vedit.c:1648` | `static int vedit_search_fwd(int row, int col, const char *needle, int magic,                     ...` |
| `vedit_search_rev` | function | `progs/vedit/vedit.c:1680` | `static int vedit_search_rev(int row, int col, const char *needle, int magic)` |
| `vedit_sel_clear` | function | `progs/vedit/vedit.c:3281` | `static void vedit_sel_clear(void)` |
| `vedit_sel_copy` | function | `progs/vedit/vedit.c:3299` | `static int vedit_sel_copy(void)` |
| `vedit_sel_norm` | function | `progs/vedit/vedit.c:3286` | `static void vedit_sel_norm(void)` |
| `vedit_selftest` | function | `progs/vedit/vedit.c:4752` | `static int vedit_selftest(void)` |
| `vedit_selftest_build` | function | `progs/vedit/vedit.c:2521` | `static int vedit_selftest_build(void)` |
| `vedit_selftest_leak` | function | `progs/vedit/vedit.c:2714` | `static int vedit_selftest_leak(void)` |
| `vedit_set_mark` | function | `progs/vedit/vedit.c:1225` | `static void vedit_set_mark(void)` |
| `vedit_set_msg` | function | `progs/vedit/vedit.c:346` | `static void vedit_set_msg(const char *s)` |
| `vedit_set_title` | function | `progs/vedit/vedit.c:47` | `static long vedit_set_title(const char *t)` |
| `vedit_sh_split` | function | `progs/vedit/vedit.c:3417` | `static int vedit_sh_split(const char *line, char *buf, const char **argv)` |
| `vedit_shell_command` | function | `progs/vedit/vedit.c:3437` | `static void vedit_shell_command(const char *line)` |
| `vedit_sign_elf` | function | `progs/vedit/vedit.c:2355` | `static void vedit_sign_elf(const char *out)` |
| `vedit_spawn` | function | `progs/vedit/vedit.c:54` | `static long vedit_spawn(const char *path, const char *redir, int argc,                         co...` |
| `vedit_spawn_visible` | function | `progs/vedit/vedit.c:2326` | `static long vedit_spawn_visible(const char *tool, const char *redir, int argc,                   ...` |
| `vedit_split` | function | `progs/vedit/vedit.c:901` | `static void vedit_split(void)` |
| `vedit_split_set` | function | `progs/vedit/vedit.c:2811` | `static void vedit_split_set(int on)` |
| `vedit_state_at` | function | `progs/vedit/vedit.c:745` | `static int vedit_state_at(int row)` |
| `vedit_str_case` | function | `progs/vedit/vedit.c:990` | `static void vedit_str_case(char *s, int mode)` |
| `vedit_str_transpose` | function | `progs/vedit/vedit.c:1017` | `static void vedit_str_transpose(char *s, int len, int pos)` |
| `vedit_sync_title` | function | `progs/vedit/vedit.c:4651` | `static void vedit_sync_title(void)` |
| `vedit_tab` | function | `progs/vedit/vedit.c:954` | `static void vedit_tab(void)` |
| `vedit_time_ms` | function | `progs/vedit/vedit.c:79` | `static unsigned long vedit_time_ms(void)` |
| `vedit_top` | macro | `progs/vedit/vedit.c:283` | `#define vedit_top` |
| `vedit_transpose` | function | `progs/vedit/vedit.c:1479` | `static int vedit_transpose(void)` |
| `vedit_trunc` | macro | `progs/vedit/vedit.c:286` | `#define vedit_trunc` |
| `vedit_used` | macro | `progs/vedit/vedit.c:279` | `#define vedit_used` |
| `vedit_vga` | function | `progs/vedit/vedit.c:62` | `static long vedit_vga(int on)` |
| `vedit_word_move` | function | `progs/vedit/vedit.c:1405` | `static int vedit_word_move(int dir)` |
| `vedit_write_region` | function | `progs/vedit/vedit.c:3466` | `static int vedit_write_region(const char *path, int *y0o, int *x0o, int *y1o,                    ...` |
| `vedit_yank` | function | `progs/vedit/vedit.c:1372` | `static int vedit_yank(void)` |
| `WL_CLIENT_H` | macro | `progs/wl/wl_client.h:14` | `#define WL_CLIENT_H` |
| `WL_CLIENT_MSGS` | macro | `progs/wl/wl_client.h:18` | `#define WL_CLIENT_MSGS` |
| `wl_client_attach` | function | `progs/wl/wl_client.h:75` | `static inline int wl_client_attach(const char *box, unsigned int seq0,         const unsigned cha...` |
| `wl_client_emit_file` | function | `progs/wl/wl_client.h:21` | `static inline int wl_client_emit_file(const char *box, unsigned int seq,         const unsigned c...` |
| `wl_client_raw_file` | function | `progs/wl/wl_client.h:48` | `static inline int wl_client_raw_file(const char *box,         const unsigned char *px, int w, int h)` |
| `WL_MBOX_BOX_MAX` | macro | `progs/wl/wl_mbox.h:23` | `#define WL_MBOX_BOX_MAX` |
| `WL_MBOX_DIR` | macro | `progs/wl/wl_mbox.h:19` | `#define WL_MBOX_DIR` |
| `WL_MBOX_EV_SUFFIX` | macro | `progs/wl/wl_mbox.h:22` | `#define WL_MBOX_EV_SUFFIX` |
| `WL_MBOX_FRAME_HEAD` | macro | `progs/wl/wl_mbox.h:26` | `#define WL_MBOX_FRAME_HEAD` |
| `WL_MBOX_H` | macro | `progs/wl/wl_mbox.h:15` | `#define WL_MBOX_H` |
| `WL_MBOX_MAGIC` | macro | `progs/wl/wl_mbox.h:25` | `#define WL_MBOX_MAGIC` |
| `WL_MBOX_NAME_MAX` | macro | `progs/wl/wl_mbox.h:24` | `#define WL_MBOX_NAME_MAX` |
| `WL_MBOX_POLL_MAX` | macro | `progs/wl/wl_mbox.h:27` | `#define WL_MBOX_POLL_MAX` |
| `WL_MBOX_RAW_SUFFIX` | macro | `progs/wl/wl_mbox.h:21` | `#define WL_MBOX_RAW_SUFFIX` |
| `WL_MBOX_SEQ_HEX` | macro | `progs/wl/wl_mbox.h:28` | `#define WL_MBOX_SEQ_HEX` |
| `WL_MBOX_SUFFIX` | macro | `progs/wl/wl_mbox.h:20` | `#define WL_MBOX_SUFFIX` |
| `wl_client_box` | function | `progs/wl/wl_mbox.h:257` | `static inline int wl_client_box(const char *prog, long pid, char *dst,         int cap)` |
| `wl_mbox_assign` | function | `progs/wl/wl_mbox.h:358` | `static inline int wl_mbox_assign(wl_mbox_box_t *boxes, const char *box)` |
| `wl_mbox_box_ok` | function | `progs/wl/wl_mbox.h:51` | `static inline int wl_mbox_box_ok(const char *box)` |
| `wl_mbox_box_t` | struct | `progs/wl/wl_mbox.h:30` | `` |
| `wl_mbox_ev_name` | function | `progs/wl/wl_mbox.h:225` | `static inline int wl_mbox_ev_name(char *dst, int cap, const char *box)` |
| `wl_mbox_frame_decode` | function | `progs/wl/wl_mbox.h:332` | `static inline int wl_mbox_frame_decode(const unsigned char *src, int len,         unsigned int *s...` |
| `wl_mbox_frame_encode` | function | `progs/wl/wl_mbox.h:310` | `static inline int wl_mbox_frame_encode(unsigned char *dst, int cap,         unsigned int seq, con...` |
| `wl_mbox_fresh` | function | `progs/wl/wl_mbox.h:394` | `static inline int wl_mbox_fresh(const wl_mbox_box_t *boxes, int slot,         unsigned int seq)` |
| `wl_mbox_hex` | function | `progs/wl/wl_mbox.h:74` | `static inline int wl_mbox_hex(unsigned int v, char *dst)` |
| `wl_mbox_init` | function | `progs/wl/wl_mbox.h:36` | `static inline void wl_mbox_init(wl_mbox_box_t *boxes)` |
| `wl_mbox_name` | function | `progs/wl/wl_mbox.h:103` | `static inline int wl_mbox_name(char *dst, int cap, const char *box,         unsigned int seq)` |
| `wl_mbox_parse` | function | `progs/wl/wl_mbox.h:147` | `static inline int wl_mbox_parse(const char *path, char *box, int boxcap,         unsigned int *seq)` |
| `wl_mbox_raw_name` | function | `progs/wl/wl_mbox.h:194` | `static inline int wl_mbox_raw_name(char *dst, int cap, const char *box)` |
| `wl_mbox_route` | function | `progs/wl/wl_mbox.h:409` | `static inline int wl_mbox_route(wl_comp_t *c, wl_mbox_box_t *boxes,         const char *box, unsi...` |
| `wl_mbox_unhex` | function | `progs/wl/wl_mbox.h:87` | `static inline int wl_mbox_unhex(char ch, unsigned int *v)` |
| `WLCOMP_BG` | macro | `progs/wl/wl_mini.h:509` | `#define WLCOMP_BG` |
| `WLCOMP_BORDER` | macro | `progs/wl/wl_mini.h:510` | `#define WLCOMP_BORDER` |
| `WL_ATTACH_SZ` | macro | `progs/wl/wl_mini.h:28` | `#define WL_ATTACH_SZ` |
| `WL_CFG_DEFAULT` | macro | `progs/wl/wl_mini.h:69` | `#define WL_CFG_DEFAULT` |
| `WL_CLIP_MAX` | macro | `progs/wl/wl_mini.h:954` | `#define WL_CLIP_MAX` |
| `WL_CLOSE_INK` | macro | `progs/wl/wl_mini.h:243` | `#define WL_CLOSE_INK` |
| `WL_CLOSE_W` | macro | `progs/wl/wl_mini.h:239` | `#define WL_CLOSE_W` |
| `WL_COMMIT_SZ` | macro | `progs/wl/wl_mini.h:29` | `#define WL_COMMIT_SZ` |
| `WL_ERR_BOUND` | macro | `progs/wl/wl_mini.h:32` | `#define WL_ERR_BOUND` |
| `WL_ERR_ID` | macro | `progs/wl/wl_mini.h:35` | `#define WL_ERR_ID` |
| `WL_ERR_MORE` | macro | `progs/wl/wl_mini.h:37` | `#define WL_ERR_MORE` |
| `WL_ERR_OK` | macro | `progs/wl/wl_mini.h:31` | `#define WL_ERR_OK` |
| `WL_ERR_SIZE` | macro | `progs/wl/wl_mini.h:34` | `#define WL_ERR_SIZE` |
| `WL_ERR_STR` | macro | `progs/wl/wl_mini.h:36` | `#define WL_ERR_STR` |
| `WL_ERR_TRUNC` | macro | `progs/wl/wl_mini.h:33` | `#define WL_ERR_TRUNC` |
| `WL_EV_MAGIC` | macro | `progs/wl/wl_mini.h:1013` | `#define WL_EV_MAGIC` |
| `WL_EV_SC_MAX` | macro | `progs/wl/wl_mini.h:1014` | `#define WL_EV_SC_MAX` |
| `WL_EV_SZ` | macro | `progs/wl/wl_mini.h:1015` | `#define WL_EV_SZ` |
| `WL_HDR_SZ` | macro | `progs/wl/wl_mini.h:27` | `#define WL_HDR_SZ` |
| `WL_HIT_BODY` | macro | `progs/wl/wl_mini.h:246` | `#define WL_HIT_BODY` |
| `WL_HIT_CLOSE` | macro | `progs/wl/wl_mini.h:248` | `#define WL_HIT_CLOSE` |
| `WL_HIT_NONE` | macro | `progs/wl/wl_mini.h:245` | `#define WL_HIT_NONE` |
| `WL_HIT_RESIZE` | macro | `progs/wl/wl_mini.h:249` | `#define WL_HIT_RESIZE` |
| `WL_HIT_TITLE` | macro | `progs/wl/wl_mini.h:247` | `#define WL_HIT_TITLE` |
| `WL_ID_BUFFER_BASE` | macro | `progs/wl/wl_mini.h:46` | `#define WL_ID_BUFFER_BASE` |
| `WL_ID_CLIPBOARD` | macro | `progs/wl/wl_mini.h:951` | `#define WL_ID_CLIPBOARD` |
| `WL_ID_COMPOSITOR` | macro | `progs/wl/wl_mini.h:41` | `#define WL_ID_COMPOSITOR` |
| `WL_ID_DISPLAY` | macro | `progs/wl/wl_mini.h:39` | `#define WL_ID_DISPLAY` |
| `WL_ID_POOL_BASE` | macro | `progs/wl/wl_mini.h:45` | `#define WL_ID_POOL_BASE` |
| `WL_ID_REGISTRY` | macro | `progs/wl/wl_mini.h:40` | `#define WL_ID_REGISTRY` |
| `WL_ID_SHM` | macro | `progs/wl/wl_mini.h:42` | `#define WL_ID_SHM` |
| `WL_ID_SURFACE_BASE` | macro | `progs/wl/wl_mini.h:44` | `#define WL_ID_SURFACE_BASE` |
| `WL_ID_XDG_BASE` | macro | `progs/wl/wl_mini.h:43` | `#define WL_ID_XDG_BASE` |
| `WL_IFACE_COUNT` | macro | `progs/wl/wl_mini.h:1234` | `#define WL_IFACE_COUNT` |
| `WL_MAX_MSG` | macro | `progs/wl/wl_mini.h:20` | `#define WL_MAX_MSG` |
| `WL_MAX_POOLS` | macro | `progs/wl/wl_mini.h:23` | `#define WL_MAX_POOLS` |
| `WL_MAX_STR` | macro | `progs/wl/wl_mini.h:21` | `#define WL_MAX_STR` |
| `WL_MAX_SURFACES` | macro | `progs/wl/wl_mini.h:22` | `#define WL_MAX_SURFACES` |
| `WL_MINI_H` | macro | `progs/wl/wl_mini.h:18` | `#define WL_MINI_H` |
| `WL_OP_CLIPBOARD_GET` | macro | `progs/wl/wl_mini.h:953` | `#define WL_OP_CLIPBOARD_GET` |
| `WL_OP_CLIPBOARD_SET` | macro | `progs/wl/wl_mini.h:952` | `#define WL_OP_CLIPBOARD_SET` |
| `WL_OP_COMPOSITOR_CREATE_SURFACE` | macro | `progs/wl/wl_mini.h:50` | `#define WL_OP_COMPOSITOR_CREATE_SURFACE` |
| `WL_OP_DISPLAY_GET_REGISTRY` | macro | `progs/wl/wl_mini.h:48` | `#define WL_OP_DISPLAY_GET_REGISTRY` |
| `WL_OP_POOL_CREATE_BUFFER` | macro | `progs/wl/wl_mini.h:52` | `#define WL_OP_POOL_CREATE_BUFFER` |
| `WL_OP_REGISTRY_BIND` | macro | `progs/wl/wl_mini.h:49` | `#define WL_OP_REGISTRY_BIND` |
| `WL_OP_SHM_CREATE_POOL` | macro | `progs/wl/wl_mini.h:51` | `#define WL_OP_SHM_CREATE_POOL` |
| `WL_OP_SURFACE_ATTACH` | macro | `progs/wl/wl_mini.h:53` | `#define WL_OP_SURFACE_ATTACH` |
| `WL_OP_SURFACE_COMMIT` | macro | `progs/wl/wl_mini.h:54` | `#define WL_OP_SURFACE_COMMIT` |
| `WL_OP_XDG_GET_TOPLEVEL` | macro | `progs/wl/wl_mini.h:55` | `#define WL_OP_XDG_GET_TOPLEVEL` |
| `WL_POOL_MAX` | macro | `progs/wl/wl_mini.h:26` | `#define WL_POOL_MAX` |
| `WL_RESIZE_EDGE` | macro | `progs/wl/wl_mini.h:240` | `#define WL_RESIZE_EDGE` |
| `WL_STREAM_CAP` | macro | `progs/wl/wl_mini.h:1171` | `#define WL_STREAM_CAP` |
| `WL_SURF_MAX_H` | macro | `progs/wl/wl_mini.h:25` | `#define WL_SURF_MAX_H` |
| `WL_SURF_MAX_W` | macro | `progs/wl/wl_mini.h:24` | `#define WL_SURF_MAX_W` |
| `WL_TITLE_ACTIVE` | macro | `progs/wl/wl_mini.h:241` | `#define WL_TITLE_ACTIVE` |
| `WL_TITLE_H` | macro | `progs/wl/wl_mini.h:238` | `#define WL_TITLE_H` |
| `WL_TITLE_INACTIVE` | macro | `progs/wl/wl_mini.h:242` | `#define WL_TITLE_INACTIVE` |
| `body` | function | `progs/wl/wl_mini.h:698` | `* resampled into the body (inside the 1 px border, below the title),  * the exact rect wl_ev_map ...` |
| `coords` | function | `progs/wl/wl_mini.h:1008` | `* coords (mapped by wl_ev_map, -1 when outside), wheel is a * monotonic total the client diffs, scancodes are raw...` |
| `rounded` | function | `progs/wl/wl_mini.h:823` | `* result is rounded (v + 128) >> 8 per stage. Same fail-closed bounds  * as the nearest path: nul...` |
| `wl_attach_decode` | function | `progs/wl/wl_mini.h:891` | `static inline int wl_attach_decode(const unsigned char *src, int len,         unsigned int *pool,...` |
| `wl_attach_encode` | function | `progs/wl/wl_mini.h:872` | `static inline int wl_attach_encode(unsigned char *dst, int cap,         unsigned int pool, int w,...` |
| `wl_cfg_t` | struct | `progs/wl/wl_mini.h:63` | `` |
| `wl_client_init` | function | `progs/wl/wl_mini.h:1141` | `static inline void wl_client_init(wl_client_t *cl)` |
| `wl_client_pool` | function | `progs/wl/wl_mini.h:1158` | `static inline int wl_client_pool(wl_client_t *cl, unsigned int *id)` |
| `wl_client_surface` | function | `progs/wl/wl_mini.h:1149` | `static inline int wl_client_surface(wl_client_t *cl, unsigned int *id)` |
| `wl_client_t` | struct | `progs/wl/wl_mini.h:1135` | `` |
| `wl_clip_decode` | function | `progs/wl/wl_mini.h:979` | `static inline int wl_clip_decode(const unsigned char *src, int len,         unsigned char *dst, i...` |
| `wl_clip_encode` | function | `progs/wl/wl_mini.h:956` | `static inline int wl_clip_encode(unsigned char *dst, int cap,         const unsigned char *text, ...` |
| `wl_commit_decode` | function | `progs/wl/wl_mini.h:932` | `static inline int wl_commit_decode(const unsigned char *src, int len,         unsigned int *id)` |
| `wl_commit_encode` | function | `progs/wl/wl_mini.h:919` | `static inline int wl_commit_encode(unsigned char *dst, int cap,         unsigned int id)` |
| `wl_comp_add` | function | `progs/wl/wl_mini.h:309` | `static inline int wl_comp_add(wl_comp_t *c, unsigned int id, int w, int h)` |
| `wl_comp_attach_buf` | function | `progs/wl/wl_mini.h:1267` | `static inline int wl_comp_attach_buf(wl_comp_t *c, unsigned int id,         unsigned int pool, in...` |
| `wl_comp_focus` | function | `progs/wl/wl_mini.h:372` | `static inline int wl_comp_focus(wl_comp_t *c, unsigned int id)` |
| `wl_comp_hit` | function | `progs/wl/wl_mini.h:397` | `static inline int wl_comp_hit(const wl_comp_t *c, int x, int y)` |
| `wl_comp_init` | function | `progs/wl/wl_mini.h:271` | `static inline void wl_comp_init(wl_comp_t *c)` |
| `wl_comp_layout_tile` | function | `progs/wl/wl_mini.h:577` | `static inline int wl_comp_layout_tile(wl_comp_t *c, int fb_w, int fb_h)` |
| `wl_comp_refresh_active` | function | `progs/wl/wl_mini.h:289` | `static inline void wl_comp_refresh_active(wl_comp_t *c)` |
| `wl_comp_remove` | function | `progs/wl/wl_mini.h:345` | `static inline int wl_comp_remove(wl_comp_t *c, unsigned int id)` |
| `wl_comp_set_color` | function | `progs/wl/wl_mini.h:487` | `static inline int wl_comp_set_color(wl_comp_t *c, unsigned int id, int color)` |
| `wl_comp_set_minimized` | function | `progs/wl/wl_mini.h:460` | `static inline int wl_comp_set_minimized(wl_comp_t *c, unsigned int id,         int minimized)` |
| `wl_comp_set_rect` | function | `progs/wl/wl_mini.h:550` | `static inline int wl_comp_set_rect(wl_comp_t *c, unsigned int id,         int x, int y, int w, in...` |
| `wl_comp_t` | struct | `progs/wl/wl_mini.h:264` | `` |
| `wl_comp_top_visible` | function | `progs/wl/wl_mini.h:441` | `static inline int wl_comp_top_visible(const wl_comp_t *c)` |
| `wl_dispatch` | function | `progs/wl/wl_mini.h:1294` | `static inline int wl_dispatch(wl_comp_t *c, wl_client_t *cl,         unsigned int id, unsigned in...` |
| `wl_ev_decode` | function | `progs/wl/wl_mini.h:1057` | `static inline int wl_ev_decode(const unsigned char *src, int len,         wl_ev_t *ev)` |
| `wl_ev_encode` | function | `progs/wl/wl_mini.h:1027` | `static inline int wl_ev_encode(unsigned char *dst, int cap,         const wl_ev_t *ev)` |
| `wl_ev_map` | function | `progs/wl/wl_mini.h:1100` | `static inline int wl_ev_map(int fx, int fy, int sx, int sy, int sw,         int sh, int rw, int r...` |
| `wl_ev_t` | struct | `progs/wl/wl_mini.h:1017` | `` |
| `wl_hdr_decode` | function | `progs/wl/wl_mini.h:99` | `static inline int wl_hdr_decode(const unsigned char *src, int len,         wl_hdr_t *out)` |
| `wl_hdr_encode` | function | `progs/wl/wl_mini.h:71` | `static inline int wl_hdr_encode(unsigned char *dst, int cap,         unsigned int id, unsigned in...` |
| `wl_hdr_t` | struct | `progs/wl/wl_mini.h:57` | `` |
| `wl_iface_find` | function | `progs/wl/wl_mini.h:1236` | `static inline int wl_iface_find(const char *name)` |
| `wl_iface_t` | struct | `progs/wl/wl_mini.h:1228` | `` |
| `wl_pool_fit` | function | `progs/wl/wl_mini.h:223` | `static inline int wl_pool_fit(int w, int h)` |
| `wl_pool_id_valid` | function | `progs/wl/wl_mini.h:219` | `static inline int wl_pool_id_valid(unsigned int id)` |
| `wl_scale_nearest` | function | `progs/wl/wl_mini.h:793` | `static inline int wl_scale_nearest(unsigned char *dst, int dw, int dh,         const unsigned cha...` |
| `wl_str_decode` | function | `progs/wl/wl_mini.h:188` | `static inline int wl_str_decode(const unsigned char *src, int len, int off,         char *dst, in...` |
| `wl_str_encode` | function | `progs/wl/wl_mini.h:163` | `static inline int wl_str_encode(unsigned char *dst, int cap, int off,         const char *s)` |
| `wl_stream_consume` | function | `progs/wl/wl_mini.h:1215` | `static inline int wl_stream_consume(wl_stream_t *s, int n)` |
| `wl_stream_feed` | function | `progs/wl/wl_mini.h:1184` | `static inline int wl_stream_feed(wl_stream_t *s, const unsigned char *src,         int n)` |
| `wl_stream_init` | function | `progs/wl/wl_mini.h:1178` | `static inline void wl_stream_init(wl_stream_t *s)` |
| `wl_stream_next` | function | `progs/wl/wl_mini.h:1199` | `static inline int wl_stream_next(wl_stream_t *s, int *size)` |
| `wl_stream_t` | struct | `progs/wl/wl_mini.h:1173` | `` |
| `wl_strlen_bounded` | function | `progs/wl/wl_mini.h:150` | `static inline int wl_strlen_bounded(const char *s)` |
| `wl_surface_hit_zone` | function | `progs/wl/wl_mini.h:415` | `static inline int wl_surface_hit_zone(const wl_surface_t *s, int x, int y)` |
| `wl_surface_id_valid` | function | `progs/wl/wl_mini.h:214` | `static inline int wl_surface_id_valid(unsigned int id)` |
| `wl_surface_t` | struct | `progs/wl/wl_mini.h:251` | `` |
| `wl_u32_decode` | function | `progs/wl/wl_mini.h:139` | `static inline int wl_u32_decode(const unsigned char *src, int len, int off,         unsigned int *v)` |
| `wl_u32_encode` | function | `progs/wl/wl_mini.h:128` | `static inline int wl_u32_encode(unsigned char *dst, int cap, int off,         unsigned int v)` |
| `wlcomp_blit` | function | `progs/wl/wl_mini.h:637` | `static inline int wlcomp_blit(const wl_comp_t *c, unsigned char *fb,         int fb_w, int fb_h, ...` |
| `wlcomp_render` | function | `progs/wl/wl_mini.h:512` | `static inline int wlcomp_render(const wl_comp_t *c, unsigned char *fb,         int fb_w, int fb_h)` |
| `MINIOS_WL_PIXBUF_H` | macro | `progs/wl/wl_pixbuf.h:17` | `#define MINIOS_WL_PIXBUF_H` |
| `WPIX_BUDGET_MAX` | macro | `progs/wl/wl_pixbuf.h:44` | `#define WPIX_BUDGET_MAX` |
| `WPIX_MAX_H` | macro | `progs/wl/wl_pixbuf.h:36` | `#define WPIX_MAX_H` |
| `WPIX_MAX_SLOTS` | macro | `progs/wl/wl_pixbuf.h:28` | `#define WPIX_MAX_SLOTS` |
| `WPIX_MAX_W` | macro | `progs/wl/wl_pixbuf.h:32` | `#define WPIX_MAX_W` |
| `WPIX_SLOT_MAX` | macro | `progs/wl/wl_pixbuf.h:40` | `#define WPIX_SLOT_MAX` |
| `wpix_commit` | function | `progs/wl/wl_pixbuf.h:175` | `static int wpix_commit(struct wpix_store *s, int idx, const unsigned char *src, int w, int h)` |
| `wpix_drop` | function | `progs/wl/wl_pixbuf.h:127` | `static void wpix_drop(struct wpix_store *s, int idx)` |
| `wpix_dst` | function | `progs/wl/wl_pixbuf.h:121` | `static unsigned char *wpix_dst(struct wpix_store *s)` |
| `wpix_ensure` | function | `progs/wl/wl_pixbuf.h:153` | `static int wpix_ensure(struct wpix_store *s, int idx, int w, int h)` |
| `wpix_free` | function | `progs/wl/wl_pixbuf.h:78` | `static void wpix_free(struct wpix_store *s)` |
| `wpix_init` | function | `progs/wl/wl_pixbuf.h:63` | `static int wpix_init(struct wpix_store *s)` |
| `wpix_ptr` | function | `progs/wl/wl_pixbuf.h:107` | `static unsigned char *wpix_ptr(struct wpix_store *s, int idx)` |
| `wpix_raw` | function | `progs/wl/wl_pixbuf.h:115` | `static unsigned char *wpix_raw(struct wpix_store *s)` |
| `wpix_slot` | struct | `progs/wl/wl_pixbuf.h:48` | `` |
| `wpix_store` | struct | `progs/wl/wl_pixbuf.h:55` | `` |
| `wpix_tmp` | function | `progs/wl/wl_pixbuf.h:136` | `static int wpix_tmp(struct wpix_store *s, size_t need)` |
| `wpix_used` | function | `progs/wl/wl_pixbuf.h:95` | `static size_t wpix_used(const struct wpix_store *s)` |
| `WLCOMP_CFG_DEFAULT` | macro | `progs/wl/wlcomp.c:53` | `#define WLCOMP_CFG_DEFAULT` |
| `WLCOMP_H` | macro | `progs/wl/wlcomp.c:40` | `#define WLCOMP_H` |
| `WLCOMP_W` | macro | `progs/wl/wlcomp.c:39` | `#define WLCOMP_W` |
| `forever` | function | `progs/wl/wlcomp.c:844` | `* one of the WL_MAX_SURFACES slots forever (eight bad names used to lock  * every real client out...` |
| `main` | function | `progs/wl/wlcomp.c:1467` | `int main(int argc, char **argv)` |
| `wlclient_find` | function | `progs/wl/wlcomp.c:1005` | `static const wlclient_pat_t *wlclient_find(const char *name)` |
| `wlclient_pat_t` | struct | `progs/wl/wlcomp.c:995` | `` |
| `wlcomp_cfg_t` | struct | `progs/wl/wlcomp.c:43` | `` |
| `wlcomp_clean` | function | `progs/wl/wlcomp.c:1137` | `static int wlcomp_clean(void)` |
| `wlcomp_client` | function | `progs/wl/wlcomp.c:1034` | `static int wlcomp_client(const char *box, const char *pat)` |
| `wlcomp_demo` | function | `progs/wl/wlcomp.c:189` | `static int wlcomp_demo(wl_comp_t *c)` |
| `wlcomp_demo_blit` | function | `progs/wl/wlcomp.c:214` | `static int wlcomp_demo_blit(wl_comp_t *c, unsigned char *fb)` |
| `wlcomp_emit` | function | `progs/wl/wlcomp.c:260` | `static int wlcomp_emit(unsigned char *s, int cap, int o, unsigned int id,         unsigned int op...` |
| `wlcomp_once` | function | `progs/wl/wlcomp.c:1165` | `static int wlcomp_once(void)` |
| `wlcomp_palette` | function | `progs/wl/wlcomp.c:139` | `static int wlcomp_palette(void)` |
| `wlcomp_path` | function | `progs/wl/wlcomp.c:1103` | `static int wlcomp_path(char *dst, int cap, const char *name)` |
| `wlcomp_pattern` | function | `progs/wl/wlcomp.c:150` | `static void wlcomp_pattern(unsigned char *dst, int w, int h,         unsigned char a, unsigned ch...` |
| `wlcomp_selftest` | function | `progs/wl/wlcomp.c:345` | `static int wlcomp_selftest(void)` |
| `wlcomp_server` | function | `progs/wl/wlcomp.c:1197` | `static int wlcomp_server(void)` |
| `wlcomp_session` | function | `progs/wl/wlcomp.c:272` | `static int wlcomp_session(wl_comp_t *c, wl_client_t *cl)` |
| `wlcomp_sys_dir_list` | function | `progs/wl/wlcomp.c:129` | `static long wlcomp_sys_dir_list(const char *path, char *buf, long cap)` |
| `wlcomp_sys_kbd` | function | `progs/wl/wlcomp.c:97` | `static long wlcomp_sys_kbd(void)` |
| `wlcomp_sys_kbd_raw` | function | `progs/wl/wlcomp.c:105` | `static long wlcomp_sys_kbd_raw(long on)` |
| `wlcomp_sys_mouse` | function | `progs/wl/wlcomp.c:89` | `static long wlcomp_sys_mouse(int *m)` |
| `wlcomp_sys_palette` | function | `progs/wl/wlcomp.c:81` | `static long wlcomp_sys_palette(unsigned char *pal)` |
| `wlcomp_sys_present` | function | `progs/wl/wlcomp.c:65` | `static long wlcomp_sys_present(long buf)` |
| `wlcomp_sys_present_origin` | function | `progs/wl/wlcomp.c:73` | `static long wlcomp_sys_present_origin(long buf, int *origin)` |
| `wlcomp_sys_title` | function | `progs/wl/wlcomp.c:57` | `static long wlcomp_sys_title(const char *t)` |
| `wlcomp_sys_vga_mode` | function | `progs/wl/wlcomp.c:113` | `static long wlcomp_sys_vga_mode(long on)` |
| `wlcomp_sys_yield` | function | `progs/wl/wlcomp.c:121` | `static long wlcomp_sys_yield(void)` |
| `wlserv_box_known` | function | `progs/wl/wlcomp.c:830` | `static int wlserv_box_known(const wlserv_t *s, const char *box)` |
| `wlserv_clean_ev` | function | `progs/wl/wlcomp.c:765` | `static void wlserv_clean_ev(void)` |
| `wlserv_close` | function | `progs/wl/wlcomp.c:798` | `static int wlserv_close(wlserv_t *s, unsigned int id)` |
| `wlserv_drain` | function | `progs/wl/wlcomp.c:933` | `static int wlserv_drain(wlserv_t *s)` |
| `wlserv_ev_clear` | function | `progs/wl/wlcomp.c:706` | `static void wlserv_ev_clear(wlserv_t *s, int b)` |
| `wlserv_fit` | function | `progs/wl/wlcomp.c:547` | `static void wlserv_fit(wlserv_t *s)` |
| `wlserv_focus_box` | function | `progs/wl/wlcomp.c:664` | `static int wlserv_focus_box(const wlserv_t *s)` |
| `wlserv_gc_strays` | function | `progs/wl/wlcomp.c:609` | `static void wlserv_gc_strays(void)` |
| `wlserv_init` | function | `progs/wl/wlcomp.c:418` | `static void wlserv_init(wlserv_t *s)` |
| `wlserv_key` | function | `progs/wl/wlcomp.c:686` | `static void wlserv_key(wlserv_t *s, unsigned char byte)` |
| `wlserv_load_raw` | function | `progs/wl/wlcomp.c:502` | `static int wlserv_load_raw(wlserv_t *s, int b, int idx)` |
| `wlserv_present` | function | `progs/wl/wlcomp.c:467` | `static int wlserv_present(wlserv_t *s)` |
| `wlserv_push_ev` | function | `progs/wl/wlcomp.c:717` | `static void wlserv_push_ev(wlserv_t *s, int fx, int fy, int buttons)` |
| `wlserv_recolor` | function | `progs/wl/wlcomp.c:450` | `static void wlserv_recolor(wl_comp_t *c)` |
| `wlserv_relayout_present` | function | `progs/wl/wlcomp.c:1123` | `static int wlserv_relayout_present(wlserv_t *s)` |
| `wlserv_slot` | function | `progs/wl/wlcomp.c:437` | `static int wlserv_slot(const wl_comp_t *c, unsigned int id)` |
| `wlserv_t` | struct | `progs/wl/wlcomp.c:406` | `` |
| `channel` | function | `qga.c:10` | `* * Polled channel (no interrupt controller): qga_init sets up COM2 and * qga_poll, called from raw_blocking_getc...` |
| `qga_b64_encode` | function | `qga.c:231` | `static void qga_b64_encode(const unsigned char *in, int n)` |
| `qga_cmd_exec` | function | `qga.c:306` | `static void qga_cmd_exec(const struct qga_pair *pairs, int n)` |
| `qga_cmd_file_close` | function | `qga.c:384` | `static void qga_cmd_file_close(const struct qga_pair *pairs, int n)` |
| `qga_cmd_file_open` | function | `qga.c:334` | `static void qga_cmd_file_open(const struct qga_pair *pairs, int n)` |
| `qga_cmd_file_read` | function | `qga.c:360` | `static void qga_cmd_file_read(const struct qga_pair *pairs, int n)` |
| `qga_cmd_get_time` | function | `qga.c:281` | `static void qga_cmd_get_time(void)` |
| `qga_cmd_shutdown` | function | `qga.c:316` | `static void qga_cmd_shutdown(const struct qga_pair *pairs, int n)` |
| `qga_dispatch` | function | `qga.c:401` | `static void qga_dispatch(struct qga_pair *pairs, int n)` |
| `qga_err` | function | `qga.c:210` | `static void qga_err(const char *klass, const char *desc)` |
| `qga_file_size` | function | `qga.c:329` | `static int qga_file_size(const KFILE *f)` |
| `qga_get_int` | function | `qga.c:166` | `static int qga_get_int(const struct qga_pair *pairs, int n, const char *key, long *out)` |
| `qga_get_str` | function | `qga.c:158` | `static const char *qga_get_str(const struct qga_pair *pairs, int n, const char *key)` |
| `qga_init` | function | `qga.c:35` | `void qga_init(void)` |
| `qga_pair` | struct | `qga.c:49` | `` |
| `qga_parse_flat` | function | `qga.c:147` | `static int qga_parse_flat(const char *s, struct qga_pair *out, int max)` |
| `qga_parse_object` | function | `qga.c:65` | `static int qga_parse_object(const char **pp, struct qga_pair *out, int max,                      ...` |
| `qga_poll` | function | `qga.c:446` | `void qga_poll(void)` |
| `qga_putc` | function | `qga.c:30` | `static void qga_putc(char c)` |
| `qga_puts_resp` | function | `qga.c:218` | `static void qga_puts_resp(void)` |
| `qga_resp_put_long` | function | `qga.c:201` | `static void qga_resp_put_long(long v)` |
| `qga_resp_putc_enc` | function | `qga.c:194` | `static void qga_resp_putc_enc(char c)` |
| `qga_resp_puts` | function | `qga.c:186` | `static void qga_resp_puts(const char *s)` |
| `qga_resp_reset` | function | `qga.c:184` | `static void qga_resp_reset(void)` |
| `qga_rx_ready` | function | `qga.c:28` | `static int qga_rx_ready(void)` |
| `qga_tx_ready` | function | `qga.c:27` | `static int qga_tx_ready(void)` |
| `qga_ws` | function | `qga.c:56` | `static int qga_ws(char c)` |
| `BSP` | function | `smp.c:286` | `* were programmed only on the BSP (syscall_init runs in kmain), so * an AP's first sysretq loaded SS from a zeroed...` |
| `INIT` | function | `smp.c:475` | `* INIT (edge-triggered): resets APs to wait-for-SIPI state. * QEMU 11 drops level-triggered INIT (delivery status...` |
| `LAPIC_BASE` | macro | `smp.c:30` | `#define LAPIC_BASE` |
| `LAPIC_EOI_OFF` | macro | `smp.c:40` | `#define LAPIC_EOI_OFF` |
| `LAPIC_ICR_ALL_EXC` | macro | `smp.c:49` | `#define LAPIC_ICR_ALL_EXC` |
| `LAPIC_ICR_BUSY` | macro | `smp.c:46` | `#define LAPIC_ICR_BUSY` |
| `LAPIC_ICR_DEST_SHIFT` | macro | `smp.c:55` | `#define LAPIC_ICR_DEST_SHIFT` |
| `LAPIC_ICR_HI` | macro | `smp.c:33` | `#define LAPIC_ICR_HI` |
| `LAPIC_ICR_IDLE_SPINS` | macro | `smp.c:54` | `#define LAPIC_ICR_IDLE_SPINS` |
| `LAPIC_ICR_INIT` | macro | `smp.c:47` | `#define LAPIC_ICR_INIT` |
| `LAPIC_ICR_LEVEL` | macro | `smp.c:50` | `#define LAPIC_ICR_LEVEL` |
| `LAPIC_ICR_LO` | macro | `smp.c:34` | `#define LAPIC_ICR_LO` |
| `LAPIC_ICR_NMI` | macro | `smp.c:52` | `#define LAPIC_ICR_NMI` |
| `LAPIC_ICR_SIPI` | macro | `smp.c:48` | `#define LAPIC_ICR_SIPI` |
| `LAPIC_ICR_TRIGGER` | macro | `smp.c:51` | `#define LAPIC_ICR_TRIGGER` |
| `LAPIC_ID_OFF` | macro | `smp.c:31` | `#define LAPIC_ID_OFF` |
| `LAPIC_LVT_EXTINT` | macro | `smp.c:39` | `#define LAPIC_LVT_EXTINT` |
| `LAPIC_LVT_LINT0` | macro | `smp.c:36` | `#define LAPIC_LVT_LINT0` |
| `LAPIC_LVT_LINT1` | macro | `smp.c:37` | `#define LAPIC_LVT_LINT1` |
| `LAPIC_LVT_MASKED` | macro | `smp.c:38` | `#define LAPIC_LVT_MASKED` |
| `LAPIC_LVT_TIMER` | macro | `smp.c:35` | `#define LAPIC_LVT_TIMER` |
| `LAPIC_PDPT_SLOT` | macro | `smp.c:82` | `#define LAPIC_PDPT_SLOT` |
| `LAPIC_PD_ADDR` | macro | `smp.c:81` | `#define LAPIC_PD_ADDR` |
| `LAPIC_PD_IDX` | macro | `smp.c:83` | `#define LAPIC_PD_IDX` |
| `LAPIC_SVR_ENABLE` | macro | `smp.c:45` | `#define LAPIC_SVR_ENABLE` |
| `LAPIC_SVR_OFF` | macro | `smp.c:32` | `#define LAPIC_SVR_OFF` |
| `LAPIC_TIMER_CUR` | macro | `smp.c:43` | `#define LAPIC_TIMER_CUR` |
| `LAPIC_TIMER_DIV` | macro | `smp.c:41` | `#define LAPIC_TIMER_DIV` |
| `LAPIC_TIMER_DIVIDE_16` | macro | `smp.c:72` | `#define LAPIC_TIMER_DIVIDE_16` |
| `LAPIC_TIMER_INIT` | macro | `smp.c:42` | `#define LAPIC_TIMER_INIT` |
| `LAPIC_TIMER_PERIODIC` | macro | `smp.c:73` | `#define LAPIC_TIMER_PERIODIC` |
| `LAPIC_XAPIC_MAX_ID` | macro | `smp.c:56` | `#define LAPIC_XAPIC_MAX_ID` |
| `PIT_HZ` | macro | `smp.c:69` | `#define PIT_HZ` |
| `SIPI_VECTOR` | macro | `smp.c:66` | `#define SIPI_VECTOR` |
| `SMP_AP_WAIT_MS` | macro | `smp.c:64` | `#define SMP_AP_WAIT_MS` |
| `SMP_INIT_DELAY_MS` | macro | `smp.c:62` | `#define SMP_INIT_DELAY_MS` |
| `SMP_SIPI_DELAY_MS` | macro | `smp.c:63` | `#define SMP_SIPI_DELAY_MS` |
| `ap_delay` | function | `smp.c:160` | `static void ap_delay(void)` |
| `ap_lapic_timer_init` | function | `smp.c:229` | `static void ap_lapic_timer_init(void)` |
| `ap_lapic_timer_start` | function | `smp.c:223` | `static void ap_lapic_timer_start(void)` |
| `lapic_calibrate` | function | `smp.c:189` | `static void lapic_calibrate(void)` |
| `lapic_icr_wait` | function | `smp.c:373` | `static void lapic_icr_wait(void)` |
| `lapic_read` | function | `smp.c:107` | `static unsigned lapic_read(unsigned off)` |
| `lapic_send_to` | function | `smp.c:382` | `static void lapic_send_to(unsigned apic_id, unsigned icr_lo)` |
| `lapic_write` | function | `smp.c:110` | `static void lapic_write(unsigned off, unsigned val)` |
| `map_lapic` | function | `smp.c:147` | `static int map_lapic(void)` |
| `routine` | function | `smp.c:314` | `* routine (FreeDom's fetch threads, under -smp 2). */ cpu_enable_caches();` |
| `smp_init` | function | `smp.c:442` | `void smp_init(void)` |
| `smp_nmi_broadcast` | function | `smp.c:132` | `void smp_nmi_broadcast(void)` |
| `smp_start_ap` | function | `smp.c:397` | `static int smp_start_ap(unsigned apic_id)` |
| `smp_start_from_madt` | function | `smp.c:420` | `static void smp_start_from_madt(const acpi_info_t *a)` |
| `smp_wait_ms` | function | `smp.c:390` | `static void smp_wait_ms(unsigned long ms)` |
| `syscall_entry` | function | `smp.c:105` | `extern void syscall_entry(void);` |
| `bad` | function | `tests/host_aes.sh:24` | `` |
| `ok` | function | `tests/host_aes.sh:23` | `` |
| `rd` | function | `tests/host_aes.sh:25` | `` |
| `bad` | function | `tests/host_codecs.sh:23` | `` |
| `gen_input` | function | `tests/host_codecs.sh:27` | `` |
| `ok` | function | `tests/host_codecs.sh:22` | `` |
| `reject` | function | `tests/host_codecs.sh:40` | `` |
| `roundtrip` | function | `tests/host_codecs.sh:31` | `` |
| `PCI_MMIO_SIZE` | macro | `tests/stubs/kernel.h:22` | `#define PCI_MMIO_SIZE` |
| `TEST_STUB_KERNEL_H` | macro | `tests/stubs/kernel.h:14` | `#define TEST_STUB_KERNEL_H` |
| `__attribute__` | function | `tests/stubs/kernel.h:30` | `static __attribute__((unused)) void kfree(void *p)` |
| `__attribute__` | function | `tests/stubs/kernel.h:34` | `static __attribute__((unused)) void *kmalloc_aligned(unsigned long size, unsigned long align)` |
| `__attribute__` | function | `tests/stubs/kernel.h:51` | `static __attribute__((unused)) int kprintf(const char *fmt, ...)` |
| `__attribute__` | function | `tests/stubs/kernel.h:60` | `static __attribute__((unused)) int kmm_make_uncached(unsigned long phys, unsigned long len)` |
| `__attribute__` | function | `tests/stubs/kernel.h:66` | `static __attribute__((unused)) unsigned long kmm_map_device(unsigned long phys,                  ...` |
| `__attribute__` | function | `tests/stubs/kernel.h:74` | `static __attribute__((unused)) unsigned long ktime_ms(void)` |
| `__attribute__` | function | `tests/stubs/kernel.h:80` | `static __attribute__((unused)) irqflags_t spin_save_irq(void)` |
| `__attribute__` | function | `tests/stubs/kernel.h:84` | `static __attribute__((unused)) void spin_restore_irq(irqflags_t flags)` |
| `irqflags_t` | type_alias | `tests/stubs/kernel.h:77` | `typedef unsigned long irqflags_t;` |
| `kmemcpy` | macro | `tests/stubs/kernel.h:49` | `#define kmemcpy` |
| `kmemset` | macro | `tests/stubs/kernel.h:48` | `#define kmemset` |
| `observe` | function | `tests/stubs/kernel.h:8` | `* the tests must observe (fed scancodes, queued bytes, registered devices)  * is recorded in vari...` |
| `stub_ms_now` | variable | `tests/stubs/kernel.h:72` | `extern unsigned long stub_ms_now;` |
| `settings_pointer_buttons` | function | `tests/stubs/settings_stub.c:9` | `int settings_pointer_buttons(int buttons)` |
| `settings_pointer_scale` | function | `tests/stubs/settings_stub.c:13` | `int settings_pointer_scale(int axis, int delta)` |
| `settings_pointer_wheel` | function | `tests/stubs/settings_stub.c:11` | `int settings_pointer_wheel(int ticks)` |
| `expect` | function | `tests/test_abi.c:16` | `static void expect(const char *name, const char *manifest, int want)` |
| `main` | function | `tests/test_abi.c:25` | `int main(void)` |
| `CHECK` | macro | `tests/test_acpi.c:28` | `#define CHECK(c, m)` |
| `DSDT_AT` | macro | `tests/test_acpi.c:18` | `#define DSDT_AT` |
| `FADT_AT` | macro | `tests/test_acpi.c:17` | `#define FADT_AT` |
| `FADT_LEN` | macro | `tests/test_acpi.c:19` | `#define FADT_LEN` |
| `IOAPIC_ADDR` | macro | `tests/test_acpi.c:22` | `#define IOAPIC_ADDR` |
| `LAPIC_DEFAULT` | macro | `tests/test_acpi.c:21` | `#define LAPIC_DEFAULT` |
| `MADT_AT` | macro | `tests/test_acpi.c:16` | `#define MADT_AT` |
| `MEM_SIZE` | macro | `tests/test_acpi.c:12` | `#define MEM_SIZE` |
| `PM1A_CNT_PORT` | macro | `tests/test_acpi.c:20` | `#define PM1A_CNT_PORT` |
| `RSDP_AT` | macro | `tests/test_acpi.c:13` | `#define RSDP_AT` |
| `RSDT_AT` | macro | `tests/test_acpi.c:14` | `#define RSDT_AT` |
| `XSDT_AT` | macro | `tests/test_acpi.c:15` | `#define XSDT_AT` |
| `build_all` | function | `tests/test_acpi.c:135` | `static void build_all(int rev)` |
| `build_dsdt` | function | `tests/test_acpi.c:108` | `static void build_dsdt(const unsigned char *aml, unsigned n)` |
| `build_fadt` | function | `tests/test_acpi.c:90` | `static void build_fadt(void)` |
| `build_madt` | function | `tests/test_acpi.c:70` | `static void build_madt(void)` |
| `build_roots` | function | `tests/test_acpi.c:115` | `static void build_roots(int rev)` |
| `fix_sum` | function | `tests/test_acpi.c:46` | `static void fix_sum(unsigned at, unsigned len, unsigned sum_off)` |
| `main` | function | `tests/test_acpi.c:330` | `int main(void)` |
| `put_sig` | function | `tests/test_acpi.c:37` | `static void put_sig(unsigned char *dst, const char *src, unsigned n)` |
| `sdt` | function | `tests/test_acpi.c:51` | `static void sdt(unsigned at, const char *sig, unsigned len)` |
| `seal` | function | `tests/test_acpi.c:58` | `static void seal(unsigned at)` |
| `test_aml` | function | `tests/test_acpi.c:278` | `static void test_aml(void)` |
| `test_fadt_variants` | function | `tests/test_acpi.c:250` | `static void test_fadt_variants(void)` |
| `test_full_parse` | function | `tests/test_acpi.c:144` | `static void test_full_parse(void)` |
| `test_madt_bounds` | function | `tests/test_acpi.c:210` | `static void test_madt_bounds(void)` |
| `test_pm1_value` | function | `tests/test_acpi.c:301` | `static void test_pm1_value(void)` |
| `test_rsdp_scan` | function | `tests/test_acpi.c:308` | `static void test_rsdp_scan(void)` |
| `test_rsdt_fallbacks` | function | `tests/test_acpi.c:169` | `static void test_rsdt_fallbacks(void)` |
| `test_table_rejects` | function | `tests/test_acpi.c:189` | `static void test_table_rejects(void)` |
| `view` | function | `tests/test_acpi.c:30` | `static const void *view(uint64_t phys, uint32_t len, void *ctx)` |
| `w16` | function | `tests/test_acpi.c:42` | `static void w16(unsigned at, unsigned v)` |
| `w32` | function | `tests/test_acpi.c:43` | `static void w32(unsigned at, unsigned long v)` |
| `w64` | function | `tests/test_acpi.c:44` | `static void w64(unsigned at, unsigned long long v)` |
| `CHECK` | macro | `tests/test_arena.c:14` | `#define CHECK(cond, msg)` |
| `main` | function | `tests/test_arena.c:23` | `int main(void)` |
| `CHECK` | macro | `tests/test_batch.c:17` | `#define CHECK(cond, msg)` |
| `main` | function | `tests/test_batch.c:31` | `int main(void)` |
| `stub_dispatch` | function | `tests/test_batch.c:24` | `static long stub_dispatch(uint32_t opcode)` |
| `CHECK` | macro | `tests/test_blur.c:19` | `#define CHECK(cond, msg)` |
| `GRID_H` | macro | `tests/test_blur.c:27` | `#define GRID_H` |
| `GRID_W` | macro | `tests/test_blur.c:26` | `#define GRID_W` |
| `main` | function | `tests/test_blur.c:29` | `int main(void)` |
| `CHECK` | macro | `tests/test_chrome.c:16` | `#define CHECK(cond, msg)` |
| `main` | function | `tests/test_chrome.c:23` | `int main(void)` |
| `CHECK` | macro | `tests/test_cred.c:17` | `#define CHECK(cond, msg)` |
| `main` | function | `tests/test_cred.c:179` | `int main(void)` |
| `make` | function | `tests/test_cred.c:24` | `static void make(cred_t *c, uint32_t r, uint32_t e, uint32_t s)` |
| `test_exec_setid` | function | `tests/test_cred.c:137` | `static void test_exec_setid(void)` |
| `test_groups` | function | `tests/test_cred.c:161` | `static void test_groups(void)` |
| `test_root_default` | function | `tests/test_cred.c:36` | `static void test_root_default(void)` |
| `test_setfsuid` | function | `tests/test_cred.c:124` | `static void test_setfsuid(void)` |
| `test_setgid` | function | `tests/test_cred.c:67` | `static void test_setgid(void)` |
| `test_setresgid` | function | `tests/test_cred.c:99` | `static void test_setresgid(void)` |
| `test_setresuid` | function | `tests/test_cred.c:81` | `static void test_setresuid(void)` |
| `test_setreuid_saved` | function | `tests/test_cred.c:111` | `static void test_setreuid_saved(void)` |
| `test_setuid_root` | function | `tests/test_cred.c:44` | `static void test_setuid_root(void)` |
| `test_setuid_unprivileged` | function | `tests/test_cred.c:54` | `static void test_setuid_unprivileged(void)` |
| `CHECK` | macro | `tests/test_dhcp.c:13` | `#define CHECK(c, m)` |
| `CHECK` | function | `tests/test_dhcp.c:52` | `CHECK(!dhcp_parse(p, n, XID, (unsigned char[])` |
| `FUZZ_ROUNDS` | macro | `tests/test_dhcp.c:9` | `#define FUZZ_ROUNDS` |
| `REPLY_MAX` | macro | `tests/test_dhcp.c:10` | `#define REPLY_MAX` |
| `XID` | macro | `tests/test_dhcp.c:8` | `#define XID` |
| `dhcp_build` | function | `tests/test_dhcp.c:45` | `dhcp_build(ask, DHCP_REQUEST, XID, mac, (unsigned char[])` |
| `main` | function | `tests/test_dhcp.c:39` | `int main(void)` |
| `memcpy` | function | `tests/test_dhcp.c:23` | `memcpy(p + 16, (unsigned char[])` |
| `parse` | function | `tests/test_dhcp.c:30` | `static int parse(const unsigned char *p, unsigned n, dhcp_reply_t *r)` |
| `reply` | function | `tests/test_dhcp.c:18` | `static unsigned reply(unsigned char *p, const unsigned char *options, unsigned n)` |
| `CHECK` | macro | `tests/test_dock.c:17` | `#define CHECK(cond, msg)` |
| `main` | function | `tests/test_dock.c:24` | `int main(void)` |
| `ExtendedLegendTests` | class | `tests/test_doom_pwad.py:255` | `class ExtendedLegendTests(TestCase)` |
| `GridValidationTests` | class | `tests/test_doom_pwad.py:29` | `class GridValidationTests(TestCase)` |
| `MultiSectorMutationTests` | class | `tests/test_doom_pwad.py:388` | `class MultiSectorMutationTests(TestCase)` |
| `MultiSectorTests` | class | `tests/test_doom_pwad.py:317` | `class MultiSectorTests(TestCase)` |
| `PwadLayoutTests` | class | `tests/test_doom_pwad.py:82` | `class PwadLayoutTests(TestCase)` |
| `PwadMutationTests` | class | `tests/test_doom_pwad.py:181` | `class PwadMutationTests(TestCase)` |
| `door_line` | method | `tests/test_doom_pwad.py:406` | `def door_line(self)` |
| `lump_blob` | function | `tests/test_doom_pwad.py:310` | `def lump_blob(blob, idx)` |
| `mutate_line` | method | `tests/test_doom_pwad.py:395` | `def mutate_line(self, idx, field, value)` |
| `setUp` | method | `tests/test_doom_pwad.py:184` | `def setUp(self)` |
| `setUp` | method | `tests/test_doom_pwad.py:391` | `def setUp(self)` |
| `test_bad_magic_dies` | method | `tests/test_doom_pwad.py:188` | `def test_bad_magic_dies(self)` |
| `test_dark_and_nukage_sector_props` | method | `tests/test_doom_pwad.py:355` | `def test_dark_and_nukage_sector_props(self)` |
| `test_door_lines_are_tagged_openers` | method | `tests/test_doom_pwad.py:327` | `def test_door_lines_are_tagged_openers(self)` |
| `test_door_room_builds_two_sectors` | method | `tests/test_doom_pwad.py:320` | `def test_door_room_builds_two_sectors(self)` |
| `test_door_tag_zero_dies` | method | `tests/test_doom_pwad.py:418` | `def test_door_tag_zero_dies(self)` |
| `test_every_legend_char_builds` | method | `tests/test_doom_pwad.py:273` | `def test_every_legend_char_builds(self)` |
| `test_every_thing_id_matches_engine` | method | `tests/test_doom_pwad.py:278` | `def test_every_thing_id_matches_engine(self)` |
| `test_exit_needs_wall` | method | `tests/test_doom_pwad.py:66` | `def test_exit_needs_wall(self)` |
| `test_exit_on_every_side` | method | `tests/test_doom_pwad.py:141` | `def test_exit_on_every_side(self)` |
| `test_exit_switch_pin` | method | `tests/test_doom_pwad.py:129` | `def test_exit_switch_pin(self)` |
| `test_exit_tagged_dies` | method | `tests/test_doom_pwad.py:433` | `def test_exit_tagged_dies(self)` |
| `test_header_pin` | method | `tests/test_doom_pwad.py:96` | `def test_header_pin(self)` |
| `test_illegal_char_refused` | method | `tests/test_doom_pwad.py:51` | `def test_illegal_char_refused(self)` |
| `test_lump_order_pin` | method | `tests/test_doom_pwad.py:103` | `def test_lump_order_pin(self)` |
| `test_missing_exit_dies` | method | `tests/test_doom_pwad.py:230` | `def test_missing_exit_dies(self)` |
| `test_missing_exit_refused` | method | `tests/test_doom_pwad.py:46` | `def test_missing_exit_refused(self)` |
| `test_missing_player_refused` | method | `tests/test_doom_pwad.py:41` | `def test_missing_player_refused(self)` |
| `test_new_legend_chars_build` | method | `tests/test_doom_pwad.py:382` | `def test_new_legend_chars_build(self)` |
| `test_onesided_with_back_dies` | method | `tests/test_doom_pwad.py:428` | `def test_onesided_with_back_dies(self)` |
| `test_open_boundary_dies` | method | `tests/test_doom_pwad.py:168` | `def test_open_boundary_dies(self)` |
| `test_partial_record_dies` | method | `tests/test_doom_pwad.py:212` | `def test_partial_record_dies(self)` |
| `test_pillar_room_stays_closed` | method | `tests/test_doom_pwad.py:154` | `def test_pillar_room_stays_closed(self)` |
| `test_ragged_rows_refused` | method | `tests/test_doom_pwad.py:36` | `def test_ragged_rows_refused(self)` |
| `test_reject_scales_with_sector_count` | method | `tests/test_doom_pwad.py:374` | `def test_reject_scales_with_sector_count(self)` |
| `test_roundtrip_check` | method | `tests/test_doom_pwad.py:85` | `def test_roundtrip_check(self)` |

Next: [SYMBOLS_p34.md](SYMBOLS_p34.md)

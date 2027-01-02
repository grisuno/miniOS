# API (page 14 of 27)
Previous: [API_p13.md](API_p13.md)

## progs/asm/json.s
- `js_key` (function) `progs/asm/json.s:3`
- `js_str` (function) `progs/asm/json.s:7`
- `js_type` (function) `progs/asm/json.s:11`
- `js_num` (function) `progs/asm/json.s:15`
- `js_first` (function) `progs/asm/json.s:19`
- `js_count` (function) `progs/asm/json.s:23`
- `js_next` (function) `progs/asm/json.s:27`
- `js_n` (function) `progs/asm/json.s:31`
- `js_pool` (function) `progs/asm/json.s:35`
- `js_plen` (function) `progs/asm/json.s:39`
- `js_src` (function) `progs/asm/json.s:43`
- `js_pos` (function) `progs/asm/json.s:47`
- `js_len` (function) `progs/asm/json.s:51`
- `js_err` (function) `progs/asm/json.s:55`
- `js_read_all` (function) `progs/asm/json.s:59`
- `js_new` (function) `progs/asm/json.s:274`
- `js_skip_ws` (function) `progs/asm/json.s:306`
- `js_peek` (function) `progs/asm/json.s:397`
- `js_parse_string` (function) `progs/asm/json.s:437`
- `js_parse_number` (function) `progs/asm/json.s:851`
- `js_key_match` (function) `progs/asm/json.s:947`
- `js_parse_object` (function) `progs/asm/json.s:983`
- `js_parse_array` (function) `progs/asm/json.s:1335`
- `js_parse_value` (function) `progs/asm/json.s:1594`
- `js_indent` (function) `progs/asm/json.s:2481`
- `js_print_str` (function) `progs/asm/json.s:2524`
- `js_print_value` (function) `progs/asm/json.s:2747`
- `js_find_member` (function) `progs/asm/json.s:3313`
- `js_array_at` (function) `progs/asm/json.s:3391`
- `js_query` (function) `progs/asm/json.s:3460`
- `main` (function) `progs/asm/json.s:3772`

## progs/asm/ldhello.s
- `main` (function) `progs/asm/ldhello.s:3`

## progs/asm/lz4.s
- `lz4_has` (function) `progs/asm/lz4.s:3`
- `lz4_read_all` (function) `progs/asm/lz4.s:156`
- `lz4_write_all` (function) `progs/asm/lz4.s:371`
- `lz4_compress_file` (function) `progs/asm/lz4.s:478`
- `lz4_decompress_file` (function) `progs/asm/lz4.s:791`
- `main` (function) `progs/asm/lz4.s:1228`

## progs/asm/lzss.s
- `lz_win` (function) `progs/asm/lzss.s:3`
- `lz_src` (function) `progs/asm/lzss.s:7`
- `lz_srclen` (function) `progs/asm/lzss.s:11`
- `lz_srcpos` (function) `progs/asm/lzss.s:15`
- `lz_dst` (function) `progs/asm/lzss.s:19`
- `lz_dstcap` (function) `progs/asm/lzss.s:23`
- `lz_dstlen` (function) `progs/asm/lzss.s:27`
- `lz_err` (function) `progs/asm/lzss.s:31`
- `lz_buf` (function) `progs/asm/lzss.s:35`
- `lz_mask` (function) `progs/asm/lzss.s:39`
- `lz_in_getc` (function) `progs/asm/lzss.s:43`
- `lz_out_put` (function) `progs/asm/lzss.s:79`
- `lz_putbit1` (function) `progs/asm/lzss.s:116`
- `lz_putbit0` (function) `progs/asm/lzss.s:174`
- `lz_flush_bits` (function) `progs/asm/lzss.s:223`
- `lz_out_literal` (function) `progs/asm/lzss.s:251`
- `lz_out_pair` (function) `progs/asm/lzss.s:321`
- `lz_next_mb` (function) `progs/asm/lzss.s:447`
- `lz_encode` (function) `progs/asm/lzss.s:451`
- `lz_getbit` (function) `progs/asm/lzss.s:1051`
- `lz_decode` (function) `progs/asm/lzss.s:1171`
- `lz_hdr_put` (function) `progs/asm/lzss.s:1514`
- `lz_hdr_get` (function) `progs/asm/lzss.s:1629`
- `lz_has` (function) `progs/asm/lzss.s:1782`
- `lz_read_all` (function) `progs/asm/lzss.s:1935`
- `lz_write_all` (function) `progs/asm/lzss.s:2150`
- `lz_compress` (function) `progs/asm/lzss.s:2257`
- `lz_decompress` (function) `progs/asm/lzss.s:2628`
- `main` (function) `progs/asm/lzss.s:3178`

## progs/asm/mtop.s
- `h_cpu` (function) `progs/asm/mtop.s:3`
- `h_mem` (function) `progs/asm/mtop.s:7`
- `h_fill` (function) `progs/asm/mtop.s:11`
- `last_dns` (function) `progs/asm/mtop.s:15`
- `last_dns_ms` (function) `progs/asm/mtop.s:19`
- `last_sock` (function) `progs/asm/mtop.s:23`
- `prev_total` (function) `progs/asm/mtop.s:27`
- `prev_idle` (function) `progs/asm/mtop.s:31`
- `have_prev` (function) `progs/asm/mtop.s:35`
- `disk_f` (function) `progs/asm/mtop.s:39`
- `disk_path` (function) `progs/asm/mtop.s:43`
- `sc3` (function) `progs/asm/mtop.s:47`
- `mtop_time` (function) `progs/asm/mtop.s:78`
- `mtop_rtc` (function) `progs/asm/mtop.s:106`
- `mtop_key` (function) `progs/asm/mtop.s:137`
- `mtop_minfo` (function) `progs/asm/mtop.s:165`
- `emit` (function) `progs/asm/mtop.s:206`
- `mtop_quit_key` (function) `progs/asm/mtop.s:241`
- `mtop_clear_ansi` (function) `progs/asm/mtop.s:317`
- `mtop_clear` (function) `progs/asm/mtop.s:401`
- `mtop_atoi` (function) `progs/asm/mtop.s:443`
- `mtop_putu` (function) `progs/asm/mtop.s:569`
- `mtop_put2` (function) `progs/asm/mtop.s:725`
- `mtop_put_kb` (function) `progs/asm/mtop.s:765`
- `mtop_bar` (function) `progs/asm/mtop.s:887`
- `mtop_hist_max` (function) `progs/asm/mtop.s:1038`
- `mtop_hist_push` (function) `progs/asm/mtop.s:1106`
- `mtop_spark` (function) `progs/asm/mtop.s:1201`
- `mtop_mem` (function) `progs/asm/mtop.s:1452`
- `mtop_cpu` (function) `progs/asm/mtop.s:1556`
- `mtop_disk_open` (function) `progs/asm/mtop.s:1842`
- `mtop_disk_read` (function) `progs/asm/mtop.s:1966`
- `mtop_net_probe` (function) `progs/asm/mtop.s:2128`
- `mtop_frame` (function) `progs/asm/mtop.s:2275`
- `main` (function) `progs/asm/mtop.s:3831`

## progs/asm/sign.s
- `sign_k0` (function) `progs/asm/sign.s:3`
- `sign_k1` (function) `progs/asm/sign.s:7`
- `sign_k2` (function) `progs/asm/sign.s:11`
- `sign_k3` (function) `progs/asm/sign.s:15`
- `sign_k4` (function) `progs/asm/sign.s:19`
- `sign_k5` (function) `progs/asm/sign.s:23`
- `sign_k6` (function) `progs/asm/sign.s:27`
- `sign_k7` (function) `progs/asm/sign.s:31`
- `sign_seed_hex` (function) `progs/asm/sign.s:35`
- `sign_bx_hex` (function) `progs/asm/sign.s:39`
- `sign_by_hex` (function) `progs/asm/sign.s:43`
- `sign_ax_hex` (function) `progs/asm/sign.s:47`
- `sign_ay_hex` (function) `progs/asm/sign.s:51`
- `sign_pub_hex` (function) `progs/asm/sign.s:55`
- `sign_note_name` (function) `progs/asm/sign.s:59`
- `sign_section_name` (function) `progs/asm/sign.s:63`
- `sign_k` (function) `progs/asm/sign.s:67`
- `sign_h` (function) `progs/asm/sign.s:71`
- `sign_w` (function) `progs/asm/sign.s:75`
- `sign_buf` (function) `progs/asm/sign.s:79`
- `sign_used` (function) `progs/asm/sign.s:83`
- `sign_nlo` (function) `progs/asm/sign.s:87`
- `sign_nhi` (function) `progs/asm/sign.s:91`
- `sign_q4` (function) `progs/asm/sign.s:95`
- `sign_l8` (function) `progs/asm/sign.s:99`
- `sign_gb` (function) `progs/asm/sign.s:103`
- `sign_ga` (function) `progs/asm/sign.s:107`
- `sign_hexval` (function) `progs/asm/sign.s:111`
- `sign_unhex` (function) `progs/asm/sign.s:232`
- `sign_byte` (function) `progs/asm/sign.s:325`
- `sign_copy` (function) `progs/asm/sign.s:363`
- `sign_strlen` (function) `progs/asm/sign.s:405`
- `sign_le16` (function) `progs/asm/sign.s:444`
- `sign_le32` (function) `progs/asm/sign.s:494`
- `sign_put32` (function) `progs/asm/sign.s:596`
- `sign_hexout` (function) `progs/asm/sign.s:688`
- `sign_offok` (function) `progs/asm/sign.s:866`
- `sign_rotr` (function) `progs/asm/sign.s:927`
- `sign_carry2` (function) `progs/asm/sign.s:1099`
- `sign_borrow2` (function) `progs/asm/sign.s:1158`
- `sign_add3` (function) `progs/asm/sign.s:1218`
- `sign_be32` (function) `progs/asm/sign.s:1292`
- `sign_block` (function) `progs/asm/sign.s:1394`
- `sign_sha_init` (function) `progs/asm/sign.s:3105`
- `sign_sha_update` (function) `progs/asm/sign.s:3287`
- `sign_sha_final` (function) `progs/asm/sign.s:3477`
- `sign_feed32` (function) `progs/asm/sign.s:3871`
- `sign_key_init` (function) `progs/asm/sign.s:3962`
- `fe_copy` (function) `progs/asm/sign.s:4387`
- `fe_zero` (function) `progs/asm/sign.s:4435`
- `fe_one` (function) `progs/asm/sign.s:4476`
- `fe_cmov` (function) `progs/asm/sign.s:4505`
- `fe_ge` (function) `progs/asm/sign.s:4589`
- `fe_rawsub` (function) `progs/asm/sign.s:4713`
- `fe_add` (function) `progs/asm/sign.s:4837`
- `fe_sub` (function) `progs/asm/sign.s:5031`
- `fe_rowadd` (function) `progs/asm/sign.s:5297`
- `fe_foldadd` (function) `progs/asm/sign.s:5426`
- `fe_mul` (function) `progs/asm/sign.s:5481`
- `fe_sq` (function) `progs/asm/sign.s:6109`
- `fe_inv` (function) `progs/asm/sign.s:6135`
- `fe_frombytes` (function) `progs/asm/sign.s:6284`
- `fe_tobytes` (function) `progs/asm/sign.s:6432`
- `fe_curved` (function) `progs/asm/sign.s:6586`
- `ge_copy` (function) `progs/asm/sign.s:6712`
- `fe_off` (function) `progs/asm/sign.s:6760`
- `ge_cmov` (function) `progs/asm/sign.s:6780`
- `ge_add` (function) `progs/asm/sign.s:6864`
- `ge_double` (function) `progs/asm/sign.s:7325`
- `ge_scalarmult` (function) `progs/asm/sign.s:7701`
- `sc_mod_l` (function) `progs/asm/sign.s:7916`
- `sc_mul_add` (function) `progs/asm/sign.s:8461`
- `sign_rev32` (function) `progs/asm/sign.s:9013`
- `sign_points_init` (function) `progs/asm/sign.s:9084`
- `sign_digest` (function) `progs/asm/sign.s:9485`
- `sign_read` (function) `progs/asm/sign.s:10733`
- `sign_write` (function) `progs/asm/sign.s:10972`
- `sign_note_span` (function) `progs/asm/sign.s:11061`
- `sign_digest_of` (function) `progs/asm/sign.s:11374`
- `sign_patch_notes` (function) `progs/asm/sign.s:11834`
- `sign_append` (function) `progs/asm/sign.s:12154`
- `sign_file` (function) `progs/asm/sign.s:13433`
- `sign_selftest` (function) `progs/asm/sign.s:14501`
- `main` (function) `progs/asm/sign.s:14647`

## progs/asm/sort.s
- `sort_num` (function) `progs/asm/sort.s:3`
- `sort_cmp` (function) `progs/asm/sort.s:138`
- `sort_load` (function) `progs/asm/sort.s:218`
- `main` (function) `progs/asm/sort.s:433`

## progs/asm/tail.s
- `tail_parse` (function) `progs/asm/tail.s:3`
- `tail_file` (function) `progs/asm/tail.s:142`
- `main` (function) `progs/asm/tail.s:808`

## progs/asm/tee.s
- `main` (function) `progs/asm/tee.s:3`

## progs/asm/uniq.s
- `uniq_emit` (function) `progs/asm/uniq.s:3`
- `main` (function) `progs/asm/uniq.s:66`

## progs/asm/w1.s
- `main` (function) `progs/asm/w1.s:3`

## progs/asm/wc.s
- `wc_is_space` (function) `progs/asm/wc.s:3`
- `wc_flag` (function) `progs/asm/wc.s:68`
- `wc_print` (function) `progs/asm/wc.s:154`
- `main` (function) `progs/asm/wc.s:242`

## progs/bsdsec.h
Depends on: `arch/common/libc/errno.h`, `progs/minios_abi.h`, `progs/minios_call.h`
Imported by: `progs/freedomui/freedomui_minios.c`, `progs/paint/paint.c`, `progs/src/bsdsec.c`, `progs/src/freedom.c`, `progs/tls_u/tls_u_main.c`
- `pledge` (function) `progs/bsdsec.h:22` `static inline int pledge(const char *promises, const char *execpromises)`
- `unveil` (function) `progs/bsdsec.h:26` `static inline int unveil(const char *path, const char *permissions)`

## progs/bx3dedit/bx3dedit.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/minios_abi.h`, `progs/minios_call.h`, `progs/nuklear/nuklear_minios.h`, `progs/nuklear/nuklear_theme.h`
- `bmap_apply_cell` (function) `progs/bx3dedit/bx3dedit.c:131` `static void bmap_apply_cell(int r, int c, int brush)` -- static int bmap_undo_h[BMAP_HISTORY]; static int bmap_undo_top = 0; static char...
- `bmap_push_history` (function) `progs/bx3dedit/bx3dedit.c:148` `static void bmap_push_history(void)`
- `bmap_undo` (function) `progs/bx3dedit/bx3dedit.c:165` `static int bmap_undo(void)`
- `bmap_redo` (function) `progs/bx3dedit/bx3dedit.c:183` `static int bmap_redo(void)`
- `bmap_flood_fill` (function) `progs/bx3dedit/bx3dedit.c:202` `static void bmap_flood_fill(int sr, int sc, int new_cell)` -- bmap_undo_h[bmap_undo_top] = bmap_h; memcpy(bmap_undo_g[bmap_undo_top], bmap_grid, sizeof(bmap_grid))...
- `bmap_draw_line` (function) `progs/bx3dedit/bx3dedit.c:239` `static void bmap_draw_line(int r0, int c0, int r1, int c1, int cell)`
- `bmap_draw_rect` (function) `progs/bx3dedit/bx3dedit.c:264` `static void bmap_draw_rect(int r0, int c0, int r1, int c1, int cell)`
- `bmap_walkable` (function) `progs/bx3dedit/bx3dedit.c:287` `static int bmap_walkable(int cell)`
- `bmap_reach_map` (function) `progs/bx3dedit/bx3dedit.c:293` `static void bmap_reach_map(int seen[BMAP_MAX][BMAP_MAX])` -- bmap_grid[r][cl] != BMAP_START && bmap_grid[r][cl] != BMAP_EXIT) bmap_grid[r][cl] = (char)cell; if (r >= 0 && r <...
- `bmap_validate` (function) `progs/bx3dedit/bx3dedit.c:331` `static int bmap_validate(char *msg, int max)`
- `bmap_recenter` (function) `progs/bx3dedit/bx3dedit.c:382` `static void bmap_recenter(void)`
- `bmap_load_preset` (function) `progs/bx3dedit/bx3dedit.c:393` `static int bmap_load_preset(int idx)`
- `bmap_new` (function) `progs/bx3dedit/bx3dedit.c:414` `static void bmap_new(void)`
- `bmap_demo` (function) `progs/bx3dedit/bx3dedit.c:423` `static void bmap_demo(void)`
- `bmap_save_txt` (function) `progs/bx3dedit/bx3dedit.c:441` `static int bmap_save_txt(const char *path)`
- `bmap_load_txt` (function) `progs/bx3dedit/bx3dedit.c:461` `static int bmap_load_txt(const char *path)`
- `bmap_validate_status` (function) `progs/bx3dedit/bx3dedit.c:501` `static void bmap_validate_status(void)`
- `bmap_save_slot` (function) `progs/bx3dedit/bx3dedit.c:505` `static int bmap_save_slot(void)`
- `bmap_load_slot` (function) `progs/bx3dedit/bx3dedit.c:524` `static int bmap_load_slot(void)`
- `bmap_next` (function) `progs/bx3dedit/bx3dedit.c:537` `static unsigned bmap_next(void)`
- `bmap_random` (function) `progs/bx3dedit/bx3dedit.c:542` `static void bmap_random(unsigned seed)`
- `bmap_cell_color` (function) `progs/bx3dedit/bx3dedit.c:586` `static struct nk_color bmap_cell_color(unsigned char ch)` -- placed++; } } } if (bmap_validate(bmap_status, sizeof(bmap_status)) == 0) { bmap_recenter(); bmap_angle = 0.0f...
- `bmap_brush_combo` (function) `progs/bx3dedit/bx3dedit.c:599` `static void bmap_brush_combo(struct nk_context *ctx)`
- `bmap_canvas` (function) `progs/bx3dedit/bx3dedit.c:608` `static void bmap_canvas(struct nk_context *ctx)`
- `bmap_preview` (function) `progs/bx3dedit/bx3dedit.c:707` `static void bmap_preview(struct nk_command_buffer *canvas, struct nk_rect area)` -- else bmap_draw_rect(bmap_anchor_r, bmap_anchor_c, r, c, bmap_brush); bmap_anchor_active = 0; } } else {...
- `bmap_preview_row` (function) `progs/bx3dedit/bx3dedit.c:783` `static void bmap_preview_row(struct nk_context *ctx)`
- `bmap_run_map` (function) `progs/bx3dedit/bx3dedit.c:815` `static void bmap_run_map(void)` -- Save the grid and spawn the live raycaster player so the current map * can be tested with the same flow as...
- `bmap_build` (function) `progs/bx3dedit/bx3dedit.c:840` `static void bmap_build(struct nk_context *ctx)`
- `bmap_scancode` (function) `progs/bx3dedit/bx3dedit.c:942` `static void bmap_scancode(int code, int make, int e0, void *ud)`
- `bmap_gui_run` (function) `progs/bx3dedit/bx3dedit.c:956` `static void bmap_gui_run(void)`
- `bmap_selftest` (function) `progs/bx3dedit/bx3dedit.c:1013` `static int bmap_selftest(void)`
- `main` (function) `progs/bx3dedit/bx3dedit.c:1087` `int main(int argc, char **argv)`

## progs/bxplay/bxplay.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/minios_abi.h`, `progs/minios_call.h`, `progs/src/bxfont.h`
- `bp_time` (function) `progs/bxplay/bxplay.c:84` `static long bp_time(void)` -- ifndef BXPLAY_HOST_TEST
- `bp_kbd` (function) `progs/bxplay/bxplay.c:85` `static long bp_kbd(void)`
- `bp_vga` (function) `progs/bxplay/bxplay.c:86` `static long bp_vga(long on)`
- `bp_kbd_raw` (function) `progs/bxplay/bxplay.c:87` `static long bp_kbd_raw(long on)`
- `bp_zoom` (function) `progs/bxplay/bxplay.c:88` `static long bp_zoom(long v)`
- `bp_title` (function) `progs/bxplay/bxplay.c:89` `static long bp_title(const char *t)`
- `bp_palette` (function) `progs/bxplay/bxplay.c:90` `static long bp_palette(const unsigned char *p)`
- `bp_present` (function) `progs/bxplay/bxplay.c:91` `static long bp_present(void)`
- `bp_pcspk_init` (function) `progs/bxplay/bxplay.c:94` `static long bp_pcspk_init(void)`
- `bp_pcspk_tone` (function) `progs/bxplay/bxplay.c:95` `static long bp_pcspk_tone(long f)`
- `bp_spin` (function) `progs/bxplay/bxplay.c:96` `static void bp_spin(void)`
- `bp_time` (function) `progs/bxplay/bxplay.c:98` `static long bp_time(void)` -- else
- `bp_kbd` (function) `progs/bxplay/bxplay.c:99` `static long bp_kbd(void)`
- `bp_vga` (function) `progs/bxplay/bxplay.c:100` `static long bp_vga(long on)`
- `bp_kbd_raw` (function) `progs/bxplay/bxplay.c:101` `static long bp_kbd_raw(long on)`
- `bp_zoom` (function) `progs/bxplay/bxplay.c:102` `static long bp_zoom(long v)`
- `bp_title` (function) `progs/bxplay/bxplay.c:103` `static long bp_title(const char *t)`
- `bp_palette` (function) `progs/bxplay/bxplay.c:104` `static long bp_palette(const unsigned char *p)`
- `bp_present` (function) `progs/bxplay/bxplay.c:105` `static long bp_present(void)`
- `bp_pcspk_init` (function) `progs/bxplay/bxplay.c:106` `static long bp_pcspk_init(void)`
- `bp_pcspk_tone` (function) `progs/bxplay/bxplay.c:107` `static long bp_pcspk_tone(long f)`
- `bp_spin` (function) `progs/bxplay/bxplay.c:108` `static void bp_spin(void)`
- `bp_wall` (function) `progs/bxplay/bxplay.c:111` `static int bp_wall(char c)`
- `bp_blocked` (function) `progs/bxplay/bxplay.c:112` `static int bp_blocked(char c)`
- `bp_load` (function) `progs/bxplay/bxplay.c:116` `static int bp_load(const char *path)`
- `bp_cell_solid` (function) `progs/bxplay/bxplay.c:188` `static int bp_cell_solid(int gx, int gz)`
- `bp_free_pos` (function) `progs/bxplay/bxplay.c:193` `static int bp_free_pos(float x, float y)`
- `bp_tone_stop` (function) `progs/bxplay/bxplay.c:202` `static void bp_tone_stop(void)`
- `bp_reset` (function) `progs/bxplay/bxplay.c:207` `static void bp_reset(void)`
- `bp_tone` (function) `progs/bxplay/bxplay.c:229` `static void bp_tone(long freq, long ms)`
- `bp_tone_poll` (function) `progs/bxplay/bxplay.c:239` `static void bp_tone_poll(void)`
- `bp_set_palette` (function) `progs/bxplay/bxplay.c:246` `static void bp_set_palette(void)`
- `bp_text` (function) `progs/bxplay/bxplay.c:258` `static void bp_text(int x, int y, const char *s, int col)`
- `bp_fill` (function) `progs/bxplay/bxplay.c:278` `static void bp_fill(int x0, int y0, int w, int h, int col)`
- `bp_cell_char_at` (function) `progs/bxplay/bxplay.c:289` `static int bp_cell_char_at(float wx, float wy)`
- `bp_draw_scene` (function) `progs/bxplay/bxplay.c:295` `static void bp_draw_scene(void)`
- `bp_hud` (function) `progs/bxplay/bxplay.c:469` `static void bp_hud(void)`
- `bp_input` (function) `progs/bxplay/bxplay.c:488` `static void bp_input(void)`
- `bp_down` (function) `progs/bxplay/bxplay.c:511` `static int bp_down(int code)`
- `bp_hit` (function) `progs/bxplay/bxplay.c:512` `static int bp_hit(int code)`
- `bp_step_frame` (function) `progs/bxplay/bxplay.c:518` `static int bp_step_frame(void)`
- `bp_check_only` (function) `progs/bxplay/bxplay.c:568` `static int bp_check_only(const char *path)`
- `main` (function) `progs/bxplay/bxplay.c:577` `int main(int argc, char **argv)`

## progs/doomedit/doomedit.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/minios_abi.h`, `progs/nuklear/nuklear_minios.h`, `progs/nuklear/nuklear_theme.h`
- `dmap_thing_type` (function) `progs/doomedit/doomedit.c:165` `static int dmap_thing_type(int cell)` -- Thing type ids from the engine mobjinfo table, each with its sprite * verified present in the shareware IWAD.
- `dmap_push_history` (function) `progs/doomedit/doomedit.c:272` `static void dmap_push_history(void)`
- `dmap_undo` (function) `progs/doomedit/doomedit.c:289` `static int dmap_undo(void)`
- `dmap_redo` (function) `progs/doomedit/doomedit.c:307` `static int dmap_redo(void)`
- `dmap_apply_cell` (function) `progs/doomedit/doomedit.c:326` `static void dmap_apply_cell(int r, int c, int brush)` -- dmap_undo_h[dmap_undo_top] = dmap_h; memcpy(dmap_undo_g[dmap_undo_top], dmap_grid, sizeof(dmap_grid))...
- `dmap_flood_fill` (function) `progs/doomedit/doomedit.c:344` `static void dmap_flood_fill(int sr, int sc, int new_cell)` -- if (brush == DMAP_PLAYER || brush == DMAP_EXIT) { for (rr = 0; rr < dmap_h; rr++) for (cc = 0; cc < dmap_w; cc++) if...
- `dmap_draw_line` (function) `progs/doomedit/doomedit.c:383` `static void dmap_draw_line(int r0, int c0, int r1, int c1, int cell)` -- if (nr < 0 || nc < 0 || nr >= dmap_h || nc >= dmap_w) continue; if (dmap_grid[nr][nc] != old_cell) continue...
- `dmap_draw_rect` (function) `progs/doomedit/doomedit.c:411` `static void dmap_draw_rect(int r0, int c0, int r1, int c1, int cell)` -- e2 = err; if (e2 > -dr) { err -= dc; r0 += sr; } if (e2 < dc) { err += dr; c0 += sc; } } dmap_level_sel = 0; } /**...
- `dmap_reach_map` (function) `progs/doomedit/doomedit.c:440` `static void dmap_reach_map(int seen[DMAP_MAX_H][DMAP_MAX_W])` -- for (r = rt; r <= rb; r++) { if (r >= 0 && r < dmap_h && cl >= 0 && cl < dmap_w) { if (dmap_grid[r][cl] !=...
- `dmap_path_len` (function) `progs/doomedit/doomedit.c:480` `static int dmap_path_len(void)` -- int nr = cr + dirs[k][0], nc = cc + dirs[k][1]; if (nr < 0 || nc < 0 || nr >= dmap_h || nc >= dmap_w) continue; if...
- `dmap_stats` (function) `progs/doomedit/doomedit.c:522` `static void dmap_stats(char *out, int max)` -- if (nr < 0 || nc < 0 || nr >= dmap_h || nc >= dmap_w) continue; if (dist[nr][nc] >= 0 ||...
- `dmap_spawn` (function) `progs/doomedit/doomedit.c:550` `static long dmap_spawn(const char *path, int argc, const char **argv)` -- } path = dmap_path_len(); if (dmap_validate(msg, sizeof(msg)) == 0) snprintf(out, (size_t)max, "%dx%d %d sect path...
- `dmap_vga` (function) `progs/doomedit/doomedit.c:561` `static long dmap_vga(int on)` -- static int dmap_validate(char *msg, int max); /** Run a program through SYS_SPAWN, preserving the editor. static...
- `dmap_is_wall` (function) `progs/doomedit/doomedit.c:570` `static int dmap_is_wall(int row, int col)` -- : "rcx", "r11", "memory"); return ret; } /** Release or reclaim the display around a spawned child. static long...
- `dmap_walkable` (function) `progs/doomedit/doomedit.c:577` `static int dmap_walkable(int cell)` -- __asm__ volatile("syscall" : "=a"(ret) : "a"(MINIOS_SYS_VGA_MODE), "D"((long)on) : "rcx", "r11", "memory"); return...
- `dmap_cell_class` (function) `progs/doomedit/doomedit.c:583` `static int dmap_cell_class(int cell)` -- /** True for solid cells; out of bounds counts as wall to stay closed. static int dmap_is_wall(int row, int col) {...
- `dmap_cell_color` (function) `progs/doomedit/doomedit.c:594` `static struct nk_color dmap_cell_color(int cell)` -- } /** Sector class of a walkable cell: doors stand alone, styles never merge. static int dmap_cell_class(int cell) {...
- `dmap_new` (function) `progs/doomedit/doomedit.c:639` `static void dmap_new(void)` -- case DMAP_RSUIT: case DMAP_CMAP: case DMAP_LAMP: return nk_rgb(200, 90, 200); case DMAP_KEYB: case DMAP_KEYR: case...
- `dmap_recenter` (function) `progs/doomedit/doomedit.c:804` `static void dmap_recenter(void)`
- `dmap_load_preset` (function) `progs/doomedit/doomedit.c:816` `static int dmap_load_preset(int idx)` -- /** Move the preview camera onto the player start tile. static void dmap_recenter(void) { int r, c; for (r = 0; r <...
- `dmap_rand` (function) `progs/doomedit/doomedit.c:849` `static unsigned dmap_rand(void)` -- int ch = dmap_levels[idx][row][k]; if (!dmap_walkable(ch) && ch != DMAP_WALL) return -1; dmap_grid[row][k] =...
- `dmap_free_cell` (function) `progs/doomedit/doomedit.c:857` `static int dmap_free_cell(int *r, int *c)` -- dmap_level_sel = idx + 1; snprintf(dmap_status, sizeof(dmap_status), "level: %s", dmap_level_names[idx]); return 0...
- `dmap_random_map` (function) `progs/doomedit/doomedit.c:871` `static void dmap_random_map(unsigned seed)` -- Procedural map of connected rooms: several non-overlapping rect rooms carved out of solid rock, joined in sequence...
- `dmap_load` (function) `progs/doomedit/doomedit.c:1077` `static int dmap_load(const char *path)` -- } if (dmap_validate(msg, sizeof(msg)) == 0) { dmap_recenter(); snprintf(dmap_status, sizeof(dmap_status), "random...
- `dmap_save_txt` (function) `progs/doomedit/doomedit.c:1129` `static int dmap_save_txt(const char *path)` -- if (row < 3 || w < 3 || w > DMAP_MAX_W) return -1; dmap_push_history(); dmap_anchor_active = 0; dmap_w = w; dmap_h =...
- `areas` (function) `progs/doomedit/doomedit.c:1150` `* floor areas (doors stand alone, dark and nukage never merge);`
- `dmap_label_regions` (function) `progs/doomedit/doomedit.c:1163` `static int dmap_label_regions(void)` -- Sector table backing the multi-sector exporter.
- `dmap_validate` (function) `progs/doomedit/doomedit.c:1244` `static int dmap_validate(char *msg, int max)` -- dmap_sec_floor[nsec] = DMAP_FLOOR_H; dmap_sec_ceil[nsec] = DMAP_CEIL_H; dmap_sec_flat[nsec] = DMAP_FLOOR_FLAT...
- `dmap_w8` (function) `progs/doomedit/doomedit.c:1317` `static void dmap_w8(unsigned v)`
- `dmap_w16` (function) `progs/doomedit/doomedit.c:1318` `static void dmap_w16(int v)`
- `dmap_w32` (function) `progs/doomedit/doomedit.c:1322` `static void dmap_w32(int v)`
- `dmap_wtex` (function) `progs/doomedit/doomedit.c:1326` `static void dmap_wtex(const char *name)`
- `dmap_seg_angle` (function) `progs/doomedit/doomedit.c:1333` `static int dmap_seg_angle(int dx, int dy)` -- dmap_wp++ = (unsigned char)(v & 0xFF); dmap_wp++ = (unsigned char)((v >> 8) & 0xFF); } static void dmap_w32(int v) {...
- `dmap_build_wad` (function) `progs/doomedit/doomedit.c:1343` `static int dmap_build_wad(int *size_out)` -- Compile the grid into a vanilla multi-sector E1M1 PWAD image.
- `dmap_export_wad` (function) `progs/doomedit/doomedit.c:1660` `static int dmap_export_wad(const char *path)` -- dmap_wp = dmap_wad; dmap_w8('P'); dmap_w8('W'); dmap_w8('A'); dmap_w8('D'); dmap_w32(11); dmap_w32(table_off)...
- `dmap_check_wad` (function) `progs/doomedit/doomedit.c:1675` `static int dmap_check_wad(const char *path)` -- int size = 0; FILE *fp; size_t wrote; if (dmap_build_wad(&size) != 0) return -1; fp = fopen(path, "wb"); if (!fp)...
- `dmap_preview` (function) `progs/doomedit/doomedit.c:1693` `static void dmap_preview(struct nk_command_buffer *canvas, struct nk_rect area)` -- if (!fp) return -1; if (fread(head, 1, 12, fp) != 12) { fclose(fp); return -1; } fclose(fp); magic_ok = head[0] ==...
- `dmap_brush_combo` (function) `progs/doomedit/doomedit.c:1760` `static void dmap_brush_combo(struct nk_context *ctx)` -- dist = 0.05f; line_h = (int)(area.h / dist); if (line_h > (int)area.h) line_h = (int)area.h; y0 = (int)(area.y +...
- `dmap_canvas` (function) `progs/doomedit/doomedit.c:1773` `static void dmap_canvas(struct nk_context *ctx)` -- Paintable tile canvas with per-category colors.
- `dmap_preview_row` (function) `progs/doomedit/doomedit.c:1863` `static void dmap_preview_row(struct nk_context *ctx)` -- dmap_draw_rect(dmap_anchor_r, dmap_anchor_c, r, c, dmap_brush); dmap_anchor_active = 0; dmap_level_sel = 0; } } else...
- `dmap_run_map` (function) `progs/doomedit/doomedit.c:1898` `static void dmap_run_map(void)` -- } if (nk_button_label(ctx, "Reset")) { int r, c; for (r = 0; r < dmap_h; r++) for (c = 0; c < dmap_w; c++) if...
- `dmap_scancode` (function) `progs/doomedit/doomedit.c:2037` `static void dmap_scancode(int code, int make, int e0, void *ud)`
- `dmap_gui_run` (function) `progs/doomedit/doomedit.c:2056` `static void dmap_gui_run(void)` -- dmap_ctrl_held = make; return; } if (!make || !dmap_ctrl_held) return; if (code == 0x13) dmap_run_requested = 1...
- `dmap_demo_room` (function) `progs/doomedit/doomedit.c:2110` `static void dmap_demo_room(void)` -- nk_set_window_origin(origin[0], origin[1]); nk_clear(&ctx); { unsigned t0 = (unsigned)nk_sys_time_ms(); while...
- `dmap_selftest` (function) `progs/doomedit/doomedit.c:2122` `static int dmap_selftest(void)` -- /** Headless demo room shared by --demo and the selftest build check. static void dmap_demo_room(void) { dmap_w = 9...
- `main` (function) `progs/doomedit/doomedit.c:2246` `int main(int argc, char **argv)`

## progs/doomgeneric/am_map.c
Depends on: `arch/common/libc/stdio.h`, `progs/doomgeneric/am_map.h`, `progs/doomgeneric/deh_main.h`, `progs/doomgeneric/doomdef.h`, `progs/doomgeneric/doomkeys.h`, `progs/doomgeneric/doomstat.h`, `progs/doomgeneric/dstrings.h`, `progs/doomgeneric/i_system.h`, `progs/doomgeneric/m_cheat.h`, `progs/doomgeneric/m_controls.h`, `progs/doomgeneric/m_misc.h`, `progs/doomgeneric/p_local.h`, `progs/doomgeneric/r_state.h`, `progs/doomgeneric/st_stuff.h`, `progs/doomgeneric/v_video.h`, `progs/doomgeneric/w_wad.h`, `progs/doomgeneric/z_zone.h`
- `AM_getIslope` (function) `progs/doomgeneric/am_map.c:275` `void
AM_getIslope
( mline_t*	ml,
  islope_t*	is )`
- `AM_activateNewScale` (function) `progs/doomgeneric/am_map.c:293` `void AM_activateNewScale(void)`
- `AM_saveScaleAndLoc` (function) `progs/doomgeneric/am_map.c:308` `void AM_saveScaleAndLoc(void)`
- `AM_restoreScaleAndLoc` (function) `progs/doomgeneric/am_map.c:319` `void AM_restoreScaleAndLoc(void)`
- `AM_addMark` (function) `progs/doomgeneric/am_map.c:343` `void AM_addMark(void)` -- adds a marker at the current location
- `AM_findMinMaxBoundaries` (function) `progs/doomgeneric/am_map.c:355` `void AM_findMinMaxBoundaries(void)` -- Determines bounding box of all vertices, sets global variables controlling zoom range.
- `AM_changeWindowLoc` (function) `progs/doomgeneric/am_map.c:395` `void AM_changeWindowLoc(void)`
- `AM_initVariables` (function) `progs/doomgeneric/am_map.c:424` `void AM_initVariables(void)`
- `AM_loadPics` (function) `progs/doomgeneric/am_map.c:480` `void AM_loadPics(void)`
- `AM_unloadPics` (function) `progs/doomgeneric/am_map.c:493` `void AM_unloadPics(void)`
- `AM_clearMarks` (function) `progs/doomgeneric/am_map.c:505` `void AM_clearMarks(void)`
- `AM_LevelInit` (function) `progs/doomgeneric/am_map.c:518` `void AM_LevelInit(void)` -- should be called at the start of every level right now, i figure it out myself
- `AM_Stop` (function) `progs/doomgeneric/am_map.c:541` `void AM_Stop (void)`
- `AM_Start` (function) `progs/doomgeneric/am_map.c:554` `void AM_Start (void)`
- `AM_minOutWindowScale` (function) `progs/doomgeneric/am_map.c:573` `void AM_minOutWindowScale(void)` -- set the window scale to the maximum size
- `AM_maxOutWindowScale` (function) `progs/doomgeneric/am_map.c:583` `void AM_maxOutWindowScale(void)` -- set the window scale to the minimum size
- `AM_Responder` (function) `progs/doomgeneric/am_map.c:595` `boolean
AM_Responder
( event_t*	ev )`
- `AM_changeWindowScale` (function) `progs/doomgeneric/am_map.c:742` `void AM_changeWindowScale(void)` -- Zooming
- `AM_doFollowPlayer` (function) `progs/doomgeneric/am_map.c:761` `void AM_doFollowPlayer(void)`
- `AM_updateLightLev` (function) `progs/doomgeneric/am_map.c:785` `void AM_updateLightLev(void)`
- `AM_Ticker` (function) `progs/doomgeneric/am_map.c:806` `void AM_Ticker (void)` -- Updates on Game Tick
- `AM_clearFB` (function) `progs/doomgeneric/am_map.c:834` `void AM_clearFB(int color)` -- Clear automap frame buffer.
- `AM_clipMline` (function) `progs/doomgeneric/am_map.c:848` `boolean
AM_clipMline
( mline_t*	ml,
  fline_t*	fl )`
- `AM_drawFline` (function) `progs/doomgeneric/am_map.c:984` `void
AM_drawFline
( fline_t*	fl,
  int		color )`
- `AM_drawMline` (function) `progs/doomgeneric/am_map.c:1062` `void
AM_drawMline
( mline_t*	ml,
  int		color )`
- `AM_drawGrid` (function) `progs/doomgeneric/am_map.c:1077` `void AM_drawGrid(int color)` -- Draws flat (floor/ceiling tile) aligned grid lines.
- `AM_drawWalls` (function) `progs/doomgeneric/am_map.c:1123` `void AM_drawWalls(void)` -- Determines visible lines, draws them.
- `AM_rotate` (function) `progs/doomgeneric/am_map.c:1179` `void
AM_rotate
( fixed_t*	x,
  fixed_t*	y,
  angle_t	a )`
- `AM_drawLineCharacter` (function) `progs/doomgeneric/am_map.c:1198` `void
AM_drawLineCharacter
( mline_t*	lineguy,
  int		lineguylines,
  fixed_t	scale,
  angle_t	ang...`
- `AM_drawPlayers` (function) `progs/doomgeneric/am_map.c:1246` `void AM_drawPlayers(void)`
- `AM_drawThings` (function) `progs/doomgeneric/am_map.c:1291` `void
AM_drawThings
( int	colors,
  int 	colorrange)`
- `AM_drawMarks` (function) `progs/doomgeneric/am_map.c:1311` `void AM_drawMarks(void)`
- `AM_drawCrosshair` (function) `progs/doomgeneric/am_map.c:1332` `void AM_drawCrosshair(int color)`
- `AM_Drawer` (function) `progs/doomgeneric/am_map.c:1338` `void AM_Drawer (void)`

## progs/doomgeneric/am_map.h
Depends on: `progs/doomgeneric/d_event.h`, `progs/doomgeneric/m_cheat.h`
Imported by: `progs/doomgeneric/am_map.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/p_inter.c`, `progs/doomgeneric/st_stuff.c`
- `AM_Ticker` (function) `progs/doomgeneric/am_map.h:35` `void AM_Ticker (void);` -- Called by main loop.
- `AM_Drawer` (function) `progs/doomgeneric/am_map.h:39` `void AM_Drawer (void);` -- Called by main loop, called instead of view drawer if automap active.
- `AM_Stop` (function) `progs/doomgeneric/am_map.h:43` `void AM_Stop (void);` -- Called to force the automap to quit if the level is completed while it is up.

## progs/doomgeneric/d_event.c
Depends on: `arch/common/libc/stdlib.h`, `progs/doomgeneric/d_event.h`
- `D_PostEvent` (function) `progs/doomgeneric/d_event.c:35` `void D_PostEvent (event_t* ev)` -- D_PostEvent Called by the I/O functions when input is detected
- `D_PopEvent` (function) `progs/doomgeneric/d_event.c:43` `event_t *D_PopEvent(void)`

## progs/doomgeneric/d_event.h
Depends on: `progs/doomgeneric/doomtype.h`
Imported by: `progs/doomgeneric/am_map.h`, `progs/doomgeneric/d_event.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/f_finale.h`, `progs/doomgeneric/g_game.h`, `progs/doomgeneric/hu_stuff.h`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_system.h`, `progs/doomgeneric/i_video.c`, `progs/doomgeneric/m_menu.h`, `progs/doomgeneric/p_pspr.c`, `progs/doomgeneric/p_user.c`, `progs/doomgeneric/st_stuff.h`
- `D_PostEvent` (function) `progs/doomgeneric/d_event.h:129` `void D_PostEvent (event_t *ev);` -- Called by IO functions when input is detected.
- `D_PopEvent` (function) `progs/doomgeneric/d_event.h:133` `event_t *D_PopEvent(void);`

## progs/doomgeneric/d_iwad.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/doomgeneric/config.h`, `progs/doomgeneric/d_iwad.h`, `progs/doomgeneric/deh_str.h`, `progs/doomgeneric/doomkeys.h`, `progs/doomgeneric/i_system.h`, `progs/doomgeneric/m_argv.h`, `progs/doomgeneric/m_config.h`, `progs/doomgeneric/m_misc.h`, `progs/doomgeneric/w_wad.h`, `progs/doomgeneric/z_zone.h`
- `AddIWADDir` (function) `progs/doomgeneric/d_iwad.c:64` `static void AddIWADDir(char *dir)`
- `GetRegistryString` (function) `progs/doomgeneric/d_iwad.c:192` `static char *GetRegistryString(registry_value_t *reg_val)`
- `CheckUninstallStrings` (function) `progs/doomgeneric/d_iwad.c:236` `static void CheckUninstallStrings(void)`
- `CheckCollectorsEdition` (function) `progs/doomgeneric/d_iwad.c:270` `static void CheckCollectorsEdition(void)`
- `CheckSteamEdition` (function) `progs/doomgeneric/d_iwad.c:297` `static void CheckSteamEdition(void)`
- `CheckSteamGUSPatches` (function) `progs/doomgeneric/d_iwad.c:324` `static void CheckSteamGUSPatches(void)`
- `CheckDOSDefaults` (function) `progs/doomgeneric/d_iwad.c:364` `static void CheckDOSDefaults(void)`
- `DirIsFile` (function) `progs/doomgeneric/d_iwad.c:391` `static boolean DirIsFile(char *path, char *filename)`
- `CheckDirectoryHasIWAD` (function) `progs/doomgeneric/d_iwad.c:408` `static char *CheckDirectoryHasIWAD(char *dir, char *iwadname)`
- `SearchDirectoryForIWAD` (function) `progs/doomgeneric/d_iwad.c:449` `static char *SearchDirectoryForIWAD(char *dir, int mask, GameMission_t *mission)`
- `IdentifyIWADByName` (function) `progs/doomgeneric/d_iwad.c:477` `static GameMission_t IdentifyIWADByName(char *name, int mask)`
- `AddDoomWadPath` (function) `progs/doomgeneric/d_iwad.c:518` `static void AddDoomWadPath(void)`
- `BuildIWADDirList` (function) `progs/doomgeneric/d_iwad.c:569` `static void BuildIWADDirList(void)`
- `D_FindWADByName` (function) `progs/doomgeneric/d_iwad.c:630` `char *D_FindWADByName(char *name)`
- `D_TryFindWADByName` (function) `progs/doomgeneric/d_iwad.c:681` `char *D_TryFindWADByName(char *filename)`
- `D_FindIWAD` (function) `progs/doomgeneric/d_iwad.c:704` `char *D_FindIWAD(int mask, GameMission_t *mission)`
- `D_FindAllIWADs` (function) `progs/doomgeneric/d_iwad.c:757` `const iwad_t **D_FindAllIWADs(int mask)`
- `D_SaveGameIWADName` (function) `progs/doomgeneric/d_iwad.c:796` `char *D_SaveGameIWADName(GameMission_t gamemission)`
- `D_SuggestIWADName` (function) `progs/doomgeneric/d_iwad.c:820` `char *D_SuggestIWADName(GameMission_t mission, GameMode_t mode)`
- `D_SuggestGameName` (function) `progs/doomgeneric/d_iwad.c:835` `char *D_SuggestGameName(GameMission_t mission, GameMode_t mode)`

## progs/doomgeneric/d_iwad.h
Depends on: `progs/doomgeneric/d_mode.h`
Imported by: `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/w_main.c`, `progs/doomgeneric/w_wad.c`
- `D_FindWADByName` (function) `progs/doomgeneric/d_iwad.h:42` `char *D_FindWADByName(char *filename);`
- `D_TryFindWADByName` (function) `progs/doomgeneric/d_iwad.h:43` `char *D_TryFindWADByName(char *filename);`
- `D_FindIWAD` (function) `progs/doomgeneric/d_iwad.h:44` `char *D_FindIWAD(int mask, GameMission_t *mission);`
- `D_FindAllIWADs` (function) `progs/doomgeneric/d_iwad.h:45` `const iwad_t **D_FindAllIWADs(int mask);`
- `D_SaveGameIWADName` (function) `progs/doomgeneric/d_iwad.h:46` `char *D_SaveGameIWADName(GameMission_t gamemission);`
- `D_SuggestIWADName` (function) `progs/doomgeneric/d_iwad.h:47` `char *D_SuggestIWADName(GameMission_t mission, GameMode_t mode);`
- `D_SuggestGameName` (function) `progs/doomgeneric/d_iwad.h:48` `char *D_SuggestGameName(GameMission_t mission, GameMode_t mode);`
- `D_CheckCorrectIWAD` (function) `progs/doomgeneric/d_iwad.h:49` `void D_CheckCorrectIWAD(GameMission_t mission);`


Next: [API_p15.md](API_p15.md)

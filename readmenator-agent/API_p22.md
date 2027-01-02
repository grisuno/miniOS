# API (page 22 of 27)
Previous: [API_p21.md](API_p21.md)

## progs/pokemon/platform_minios.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `headers/audio.h`, `progs/minios_abi.h`, `progs/minios_png.h`
- `sys_time_ms` (function) `progs/pokemon/platform_minios.c:70` `static long sys_time_ms(void)`
- `sys_kbd` (function) `progs/pokemon/platform_minios.c:76` `static long sys_kbd(void)`
- `sys_nk_frame` (function) `progs/pokemon/platform_minios.c:82` `static long sys_nk_frame(int *origin)`
- `sys_mouse` (function) `progs/pokemon/platform_minios.c:88` `static long sys_mouse(int *xybw)`
- `sys_vga_mode` (function) `progs/pokemon/platform_minios.c:94` `static long sys_vga_mode(int on)`
- `sys_kbd_raw` (function) `progs/pokemon/platform_minios.c:100` `static long sys_kbd_raw(int on)`
- `sys_palette` (function) `progs/pokemon/platform_minios.c:106` `static long sys_palette(const unsigned char *pal)`
- `sys_gfx_title` (function) `progs/pokemon/platform_minios.c:112` `static long sys_gfx_title(const char *t)`
- `sys_tone` (function) `progs/pokemon/platform_minios.c:118` `static long sys_tone(unsigned f)`
- `sys_pcm2_open` (function) `progs/pokemon/platform_minios.c:124` `static long sys_pcm2_open(long flags)`
- `sys_pcm2_write` (function) `progs/pokemon/platform_minios.c:130` `static long sys_pcm2_write(const void *buf, long len)`
- `sys_pcm2_close` (function) `progs/pokemon/platform_minios.c:136` `static void sys_pcm2_close(void)`
- `gain` (function) `progs/pokemon/platform_minios.c:143` `* timing gain (overshoot is microseconds against millisecond waits).
 * Difference-based, so it s...`
- `gb_platform_set_debug` (function) `progs/pokemon/platform_minios.c:191` `void gb_platform_set_debug(bool enabled)`
- `audio` (function) `progs/pokemon/platform_minios.c:219` `* PC speaker audio (DOOM-style: sparse syscalls from poll points) * * Per rendered frame, live voice frequencies...`
- `minios_audio_sample` (function) `progs/pokemon/platform_minios.c:263` `static void minios_audio_sample(GBContext *ctx, int16_t left, int16_t right)`
- `gb_voice_in_range` (function) `progs/pokemon/platform_minios.c:307` `static bool gb_voice_in_range(unsigned f)`
- `sample_apu_voices` (function) `progs/pokemon/platform_minios.c:311` `static void sample_apu_voices(gb_voice_t *v)`
- `minios_audio_play` (function) `progs/pokemon/platform_minios.c:331` `static void minios_audio_play(const gb_voice_t *v, bool pcm_audible,
                            ...`
- `rebuild_joypad` (function) `progs/pokemon/platform_minios.c:403` `static void rebuild_joypad(void)`
- `poll_keyboard` (function) `progs/pokemon/platform_minios.c:417` `static void poll_keyboard(void)`
- `push_332_palette` (function) `progs/pokemon/platform_minios.c:456` `static void push_332_palette(void)` -- 3-3-2 RGB palette ramp, pushed ONCE at init (not per frame). * Pixel index = (R & 0xE0) | ((G & 0xE0) >> 3) | ((B &...
- `menu` (function) `progs/pokemon/platform_minios.c:572` `* FILE menu (no Nuklear on purpose) * * A 16 px menu bar lives in the top margin the 2x GB image never touches * (it...`
- `ui_fringe_dirty` (function) `progs/pokemon/platform_minios.c:621` `static bool ui_fringe_dirty(uint32_t now)`
- `ui_fringe_sync` (function) `progs/pokemon/platform_minios.c:627` `static void ui_fringe_sync(uint32_t now)`
- `menu_fill` (function) `progs/pokemon/platform_minios.c:633` `static void menu_fill(int x0, int y0, int w, int h, uint8_t idx)`
- `menu_text` (function) `progs/pokemon/platform_minios.c:646` `static void menu_text(int x, int y, const char *s, uint8_t fg)`
- `menu_osd` (function) `progs/pokemon/platform_minios.c:665` `static void menu_osd(const char *s)`
- `menu_draw` (function) `progs/pokemon/platform_minios.c:671` `static void menu_draw(void)`
- `menu_item_at` (function) `progs/pokemon/platform_minios.c:701` `static int menu_item_at(int lx, int ly)`
- `menu_do_save` (function) `progs/pokemon/platform_minios.c:708` `static void menu_do_save(void)`
- `menu_do_load` (function) `progs/pokemon/platform_minios.c:724` `static void menu_do_load(void)`
- `menu_activate` (function) `progs/pokemon/platform_minios.c:743` `static void menu_activate(int it)`
- `poll_menu` (function) `progs/pokemon/platform_minios.c:777` `static void poll_menu(void)` -- Esc toggles, Up/Down move, Enter activates; the mouse is a bonus. * PS/2 Set 1: Esc = 0x01, Up = 0x48, Down = 0x50...
- `pokemon_art_load_one` (function) `progs/pokemon/platform_minios.c:845` `static int pokemon_art_load_one(const char *path, unsigned char **rgb,
                          ...`
- `pokemon_art_load` (function) `progs/pokemon/platform_minios.c:870` `static void pokemon_art_load(void)`
- `pokemon_art_draw_one` (function) `progs/pokemon/platform_minios.c:888` `static void pokemon_art_draw_one(const unsigned char *rgb, int sw, int sh,
                      ...`
- `pokemon_art_draw` (function) `progs/pokemon/platform_minios.c:926` `static void pokemon_art_draw(void)`
- `px_to_idx` (function) `progs/pokemon/platform_minios.c:957` `static uint8_t px_to_idx(uint32_t pixel)`
- `upload_frame` (function) `progs/pokemon/platform_minios.c:976` `static void upload_frame(const uint32_t *framebuffer)`
- `gb_platform_init` (function) `progs/pokemon/platform_minios.c:1057` `bool gb_platform_init(int scale)`
- `minios_persist_path` (function) `progs/pokemon/platform_minios.c:1089` `static void minios_persist_path(char *out, size_t n, const GBContext *ctx,
                      ...`
- `minios_legacy_path` (function) `progs/pokemon/platform_minios.c:1098` `static void minios_legacy_path(char *out, size_t n, const GBContext *ctx,
                       ...` -- Legacy ramdisk path (pre-MiniFS fix wrote bin/<id>.* onto volatile ramdisk).
- `minios_load_helper` (function) `progs/pokemon/platform_minios.c:1104` `static bool minios_load_helper(const char *path, void *data, size_t size,
                       ...`
- `minios_save_helper` (function) `progs/pokemon/platform_minios.c:1122` `static bool minios_save_helper(const char *path, const void *data, size_t size)`
- `minios_load_battery_ram` (function) `progs/pokemon/platform_minios.c:1133` `static bool minios_load_battery_ram(GBContext *ctx, const char *rom_name,
                       ...`
- `minios_save_battery_ram` (function) `progs/pokemon/platform_minios.c:1148` `static bool minios_save_battery_ram(GBContext *ctx, const char *rom_name,
                       ...`
- `minios_load_rtc_data` (function) `progs/pokemon/platform_minios.c:1158` `static bool minios_load_rtc_data(GBContext *ctx, const char *rom_name,
                          ...`
- `minios_save_rtc_data` (function) `progs/pokemon/platform_minios.c:1171` `static bool minios_save_rtc_data(GBContext *ctx, const char *rom_name,
                          ...`
- `minios_fast_forward` (function) `progs/pokemon/platform_minios.c:1209` `static inline bool minios_fast_forward(void)`
- `minios_state_path` (function) `progs/pokemon/platform_minios.c:1213` `static void minios_state_path(char *out, size_t n, const GBContext *ctx)`
- `minios_legacy_state_path` (function) `progs/pokemon/platform_minios.c:1218` `static void minios_legacy_state_path(char *out, size_t n, const GBContext *ctx)`
- `minios_autosave` (function) `progs/pokemon/platform_minios.c:1223` `static void minios_autosave(uint32_t now)`
- `poll_hotkeys` (function) `progs/pokemon/platform_minios.c:1237` `static void poll_hotkeys(void)` -- PS/2 Set 1: F5 = 0x3F, F8 = 0x42, Ctrl = 0x1D, S = 0x1F, L = 0x26, SPACE = 0x39, Shift = 0x2A/0x36.
- `gb_platform_register_context` (function) `progs/pokemon/platform_minios.c:1289` `void gb_platform_register_context(GBContext *ctx)`
- `gb_platform_shutdown` (function) `progs/pokemon/platform_minios.c:1311` `void gb_platform_shutdown(void)`
- `gb_platform_poll_events` (function) `progs/pokemon/platform_minios.c:1322` `bool gb_platform_poll_events(GBContext *ctx)`
- `gb_platform_render_frame` (function) `progs/pokemon/platform_minios.c:1331` `void gb_platform_render_frame(const uint32_t *framebuffer)`
- `frames` (function) `progs/pokemon/platform_minios.c:1367` `* frames (menu bar not on screen yet) and any frame after the
         * LCD-off path zeroed the ...`
- `gb_platform_present_framebuffer` (function) `progs/pokemon/platform_minios.c:1400` `void gb_platform_present_framebuffer(const uint32_t *framebuffer)`
- `gb_platform_render_lcd_off_frame` (function) `progs/pokemon/platform_minios.c:1412` `void gb_platform_render_lcd_off_frame(void)`
- `gb_platform_vsync` (function) `progs/pokemon/platform_minios.c:1434` `void gb_platform_vsync(uint32_t frame_cycles)`
- `gb_platform_set_benchmark_mode` (function) `progs/pokemon/platform_minios.c:1451` `void gb_platform_set_benchmark_mode(bool enabled)`
- `gb_platform_set_input_script` (function) `progs/pokemon/platform_minios.c:1455` `bool gb_platform_set_input_script(const char *script)`
- `gb_platform_set_input_record_file` (function) `progs/pokemon/platform_minios.c:1461` `void gb_platform_set_input_record_file(const char *path)`
- `gb_platform_set_persistence_dir` (function) `progs/pokemon/platform_minios.c:1466` `bool gb_platform_set_persistence_dir(const char *path)`
- `gb_platform_set_dump_frames` (function) `progs/pokemon/platform_minios.c:1475` `void gb_platform_set_dump_frames(const char *frames)`
- `gb_platform_set_dump_present_frames` (function) `progs/pokemon/platform_minios.c:1497` `void gb_platform_set_dump_present_frames(const char *frames)`
- `gb_platform_set_screenshot_prefix` (function) `progs/pokemon/platform_minios.c:1518` `void gb_platform_set_screenshot_prefix(const char *prefix)`
- `gb_platform_get_timing_info` (function) `progs/pokemon/platform_minios.c:1524` `void gb_platform_get_timing_info(GBPlatformTimingInfo *out)`
- `gb_platform_get_joypad` (function) `progs/pokemon/platform_minios.c:1531` `uint8_t gb_platform_get_joypad(void)`
- `gb_platform_set_title` (function) `progs/pokemon/platform_minios.c:1535` `void gb_platform_set_title(const char *title)`
- `gb_platform_get_smooth_lcd_transitions` (function) `progs/pokemon/platform_minios.c:1541` `bool gb_platform_get_smooth_lcd_transitions(void)`
- `gb_platform_set_smooth_lcd_transitions` (function) `progs/pokemon/platform_minios.c:1545` `void gb_platform_set_smooth_lcd_transitions(bool enabled)`
- `gb_platform_set_launcher_return_enabled` (function) `progs/pokemon/platform_minios.c:1549` `void gb_platform_set_launcher_return_enabled(bool enabled)`
- `gb_platform_get_exit_action` (function) `progs/pokemon/platform_minios.c:1553` `GBPlatformExitAction gb_platform_get_exit_action(void)`
- `gb_platform_submit_port_frame` (function) `progs/pokemon/platform_minios.c:1557` `void gb_platform_submit_port_frame(void *user, const GBPortFrame *frame)`
- `gb_platform_test_audio_concurrency` (function) `progs/pokemon/platform_minios.c:1563` `bool gb_platform_test_audio_concurrency(uint32_t frames,
                                        ...` -- void gb_platform_set_launcher_return_enabled(bool enabled) { (void)enabled; } GBPlatformExitAction...
- `gb_platform_test_inject_persistence_fault` (function) `progs/pokemon/platform_minios.c:1572` `void gb_platform_test_inject_persistence_fault(
    GBPersistenceTestTarget target,
    GBPersist...`

## progs/port/portproc.c
Depends on: `arch/common/libc/errno.h`, `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `arch/common/libc/time.h`, `headers/spawn.h`, `kernel/signal.c`
- `check` (function) `progs/port/portproc.c:48` `static void check(int ok, const char *what)`
- `wait_for` (function) `progs/port/portproc.c:54` `static int wait_for(pid_t pid)`
- `forks` (function) `progs/port/portproc.c:59` `static void forks(void)`
- `big_pipe` (function) `progs/port/portproc.c:103` `static void big_pipe(void)`
- `execs` (function) `progs/port/portproc.c:129` `static void execs(const char *self)`
- `count` (function) `progs/port/portproc.c:173` `static void *count(void *arg)`
- `late_write` (function) `progs/port/portproc.c:188` `static void *late_write(void *arg)`
- `leave_program` (function) `progs/port/portproc.c:194` `static void *leave_program(void *arg)`
- `work_memory` (function) `progs/port/portproc.c:200` `static void *work_memory(void *arg)`
- `threads` (function) `progs/port/portproc.c:212` `static void threads(void)`
- `confine` (function) `progs/port/portproc.c:273` `static int confine(void)` -- Docstring: Install a filter that ends getuid, refuses getgid and lets the * rest pass.
- `limits` (function) `progs/port/portproc.c:290` `static void limits(void)`
- `forever` (function) `progs/port/portproc.c:316` `static void *forever(void *arg)`
- `main` (function) `progs/port/portproc.c:322` `int main(int argc, char **argv)`

## progs/port/porttest.c
Depends on: `progs/minios_abi.h`
- `call6` (function) `progs/port/porttest.c:53` `static long call6(long n, long a, long b, long c, long d, long e, long f)` -- if defined(__aarch64__)
- `call6` (function) `progs/port/porttest.c:67` `static long call6(long n, long a, long b, long c, long d, long e, long f)` -- elif defined(__riscv)
- `length` (function) `progs/port/porttest.c:87` `static long length(const char *s)`
- `print` (function) `progs/port/porttest.c:93` `static void print(const char *s)`
- `check` (function) `progs/port/porttest.c:97` `static void check(int ok, const char *what)`
- `same` (function) `progs/port/porttest.c:104` `static int same(const char *a, const char *b)`
- `files` (function) `progs/port/porttest.c:109` `static void files(void)`
- `memory` (function) `progs/port/porttest.c:134` `static void memory(void)`
- `registers` (function) `progs/port/porttest.c:154` `static void registers(void)` -- Docstring: Vector registers and callee state across system calls and * timer interrupts.
- `keep` (function) `progs/port/porttest.c:167` `static int keep(long n)` -- Docstring: Memory, registers and descriptors belong to this program alone * while others run between the rounds.
- `child` (function) `progs/port/porttest.c:183` `static int child(char *self)` -- long own = call3(SYS_getpid, 0, 0, 0), round, i, bad = 0, nap[2] = { 0, 2000000 }; double x = (double)n, y = x; for...
- `run` (function) `progs/port/porttest.c:201` `static long run(long argc, char **argv)`

## progs/quake2generic/q2generic_minios.c
Depends on: `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/doomgeneric/r_local.h`, `progs/minios_abi.h`
- `MINIOS_DOOM_BACKBUF_ADDR` (function) `progs/quake2generic/q2generic_minios.c:4` `* MINIOS_DOOM_BACKBUF_ADDR (minios_abi.h);`
- `MINIOS_GFX_BUF_GAME` (function) `progs/quake2generic/q2generic_minios.c:5` `* MINIOS_SYS_GFX_PRESENT with MINIOS_GFX_BUF_GAME (211 stays as a kernel
 * compat alias) and the...`
- `sys_kbd` (function) `progs/quake2generic/q2generic_minios.c:30` `static long sys_kbd(void)`
- `sys_palette` (function) `progs/quake2generic/q2generic_minios.c:36` `static long sys_palette(const unsigned char *pal)`
- `sys_kbd_raw` (function) `progs/quake2generic/q2generic_minios.c:42` `static long sys_kbd_raw(int on)`
- `sys_vga_mode` (function) `progs/quake2generic/q2generic_minios.c:48` `static long sys_vga_mode(int on)`
- `sys_doom_frame` (function) `progs/quake2generic/q2generic_minios.c:54` `static long sys_doom_frame(void)`
- `sys_mouse` (function) `progs/quake2generic/q2generic_minios.c:60` `static long sys_mouse(int *buf)`
- `sys_set_title` (function) `progs/quake2generic/q2generic_minios.c:66` `static long sys_set_title(const char *t)`
- `sys_gfx_zoom` (function) `progs/quake2generic/q2generic_minios.c:72` `static long sys_gfx_zoom(long mode)`
- `q2g_parse_windowed` (function) `progs/quake2generic/q2generic_minios.c:86` `static void q2g_parse_windowed(int argc, char **argv)`
- `Sys_Quit` (function) `progs/quake2generic/q2generic_minios.c:99` `extern void Sys_Quit(void);` -- Sys_Quit lives in the engine's system driver (other/q_system.c); not pulled * in through quake2.h, so declare it...
- `Cbuf_AddText` (function) `progs/quake2generic/q2generic_minios.c:102` `extern void Cbuf_AddText(char *text);` -- Sys_Quit lives in the engine's system driver (other/q_system.c); not pulled * in through quake2.h, so declare it...
- `q2snd_probe` (function) `progs/quake2generic/q2generic_minios.c:106` `extern int q2snd_probe(void);` -- Sound backend probe (snddma_minios.c): headless proof the DMA layer * reaches the pcm2 path, run with...
- `q2g_parse_autoframes` (function) `progs/quake2generic/q2generic_minios.c:121` `static void q2g_parse_autoframes(int argc, char **argv)`
- `QG_GetMouseDiff` (function) `progs/quake2generic/q2generic_minios.c:154` `void QG_GetMouseDiff(int *dx, int *dy)`
- `QG_CaptureMouse` (function) `progs/quake2generic/q2generic_minios.c:168` `void QG_CaptureMouse(void)`
- `QG_ReleaseMouse` (function) `progs/quake2generic/q2generic_minios.c:172` `void QG_ReleaseMouse(void)`
- `QG_Mkdir` (function) `progs/quake2generic/q2generic_minios.c:175` `void QG_Mkdir(const char *path)`
- `scancode_to_q2key` (function) `progs/quake2generic/q2generic_minios.c:179` `static unsigned char scancode_to_q2key(unsigned char raw)`
- `extended_to_q2key` (function) `progs/quake2generic/q2generic_minios.c:262` `static unsigned char extended_to_q2key(unsigned char sc)`
- `kbd_poll` (function) `progs/quake2generic/q2generic_minios.c:280` `static void kbd_poll(void)`
- `SWimp_SetPalette` (function) `progs/quake2generic/q2generic_minios.c:310` `void SWimp_SetPalette(const unsigned char *palette)`
- `SWimp_SetMode` (function) `progs/quake2generic/q2generic_minios.c:320` `rserr_t SWimp_SetMode(int *pwidth, int *pheight, int mode, qboolean fullscreen)`
- `SWimp_Init` (function) `progs/quake2generic/q2generic_minios.c:337` `int SWimp_Init(void *hInstance, void *wndProc)`
- `SWimp_Shutdown` (function) `progs/quake2generic/q2generic_minios.c:346` `void SWimp_Shutdown(void)`
- `SWimp_BeginFrame` (function) `progs/quake2generic/q2generic_minios.c:349` `void SWimp_BeginFrame(float camera_separation)`
- `SWimp_EndFrame` (function) `progs/quake2generic/q2generic_minios.c:352` `void SWimp_EndFrame(void)`
- `SWimp_AppActivate` (function) `progs/quake2generic/q2generic_minios.c:381` `void SWimp_AppActivate(qboolean active)`
- `QG_Milliseconds` (function) `progs/quake2generic/q2generic_minios.c:385` `int QG_Milliseconds(void)`
- `main` (function) `progs/quake2generic/q2generic_minios.c:389` `int main(int argc, char **argv)`

## progs/quake2generic/snddma_minios.c
Depends on: `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/minios_abi.h`
- `sys_pcm2_open` (function) `progs/quake2generic/snddma_minios.c:67` `static long sys_pcm2_open(long flags)`
- `sys_pcm2_write` (function) `progs/quake2generic/snddma_minios.c:75` `static long sys_pcm2_write(const void *buf, long len)`
- `sys_pcm2_close` (function) `progs/quake2generic/snddma_minios.c:83` `static void sys_pcm2_close(void)`
- `sys_time_ms` (function) `progs/quake2generic/snddma_minios.c:89` `static long sys_time_ms(void)`
- `q2_dma_push` (function) `progs/quake2generic/snddma_minios.c:104` `static int q2_dma_push(int end)` -- Push the freshly painted range [q2_dma_written, end) in ring order with NONBLOCK writes that take what the kernel...
- `SNDDMA_Init` (function) `progs/quake2generic/snddma_minios.c:138` `qboolean SNDDMA_Init(void)`
- `SNDDMA_GetDMAPos` (function) `progs/quake2generic/snddma_minios.c:182` `int SNDDMA_GetDMAPos(void)`
- `SNDDMA_Shutdown` (function) `progs/quake2generic/snddma_minios.c:190` `void SNDDMA_Shutdown(void)`
- `SNDDMA_BeginPainting` (function) `progs/quake2generic/snddma_minios.c:202` `void SNDDMA_BeginPainting(void)`
- `SNDDMA_Submit` (function) `progs/quake2generic/snddma_minios.c:205` `void SNDDMA_Submit(void)`
- `q2snd_probe` (function) `progs/quake2generic/snddma_minios.c:222` `int q2snd_probe(void)` -- Headless plumbing probe (BDD hook): open pcm2, stream one pattern, close, report.

## progs/settings/settings.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `progs/minios_abi.h`, `progs/minios_call.h`, `progs/nuklear/nuklear_minios.h`, `progs/nuklear/nuklear_theme.h`
- `add_choice` (function) `progs/settings/settings.c:65` `static void add_choice(row_t *r, const char *s, size_t n)` -- char choice[CHOICES_MAX][CHOICE_LEN]; int choices; } row_t; enum { F_SECTION, F_KEY, F_LABEL, F_KIND, F_SPEC, F_MIN...
- `load_names` (function) `progs/settings/settings.c:73` `static void load_names(row_t *r)` -- Docstring: Files of a name row's directory, without the marker that * holds the active theme.
- `load_row` (function) `progs/settings/settings.c:88` `static int load_row(int id, row_t *r)` -- static char names[DIR_LIST_CAP]; char path[ROW_TEXT_MAX + 1]; long n, i; const char *p = names; snprintf(path...
- `load_all` (function) `progs/settings/settings.c:124` `static void load_all(void)`
- `apply` (function) `progs/settings/settings.c:139` `static long apply(int id, const char *value)` -- Docstring: Apply a value and re-read the row, so the window always shows * what the system really has.
- `use_theme` (function) `progs/settings/settings.c:154` `static void use_theme(struct nk_context *ctx)` -- Docstring: Load the active theme.
- `draw_row` (function) `progs/settings/settings.c:160` `static void draw_row(struct nk_context *ctx, int id)` -- Docstring: Load the active theme.
- `about_line` (function) `progs/settings/settings.c:188` `static void about_line(struct nk_context *ctx, const char *name, const char *value)`
- `draw_about` (function) `progs/settings/settings.c:195` `static void draw_about(struct nk_context *ctx)` -- if (pick >= 0 && pick != r->value) { int theme = strcmp(r->field[F_KEY], THEME_KEY) == 0; if (apply(id...
- `draw_window` (function) `progs/settings/settings.c:225` `static void draw_window(struct nk_context *ctx)`
- `selftest` (function) `progs/settings/settings.c:256` `static int selftest(void)` -- Docstring: Every row writes back its own value, a bad key, a bad value * and a bad pointer are refused.
- `main` (function) `progs/settings/settings.c:274` `int main(int argc, char **argv)`

## progs/src/aes.c
- `GF` (function) `progs/src/aes.c:8` `* generated procedurally from the GF(2^8) multiplicative inverse plus the * FIPS-197 affine transform, so the file...`
- `putchar` (function) `progs/src/aes.c:25` `int putchar();`
- `strcmp` (function) `progs/src/aes.c:26` `int strcmp();`
- `strlen` (function) `progs/src/aes.c:27` `int strlen();`
- `fopen` (function) `progs/src/aes.c:28` `void *fopen();`
- `fclose` (function) `progs/src/aes.c:29` `int fclose();`
- `fread` (function) `progs/src/aes.c:30` `int fread();`
- `fwrite` (function) `progs/src/aes.c:31` `int fwrite();`
- `fseek` (function) `progs/src/aes.c:32` `int fseek();`
- `ftell` (function) `progs/src/aes.c:33` `int ftell();`
- `rewind` (function) `progs/src/aes.c:34` `void rewind();`
- `malloc` (function) `progs/src/aes.c:35` `void *malloc();`
- `free` (function) `progs/src/aes.c:36` `void free();`
- `aes_read_all` (function) `progs/src/aes.c:69` `static char *aes_read_all(const char *name, int *len)`
- `aes_write_all` (function) `progs/src/aes.c:86` `static int aes_write_all(const char *name, char *data, int len)`
- `aes_has` (function) `progs/src/aes.c:96` `static int aes_has(const char *s, const char *needle)`
- `hex_val` (function) `progs/src/aes.c:110` `static int hex_val(int c)`
- `aes_parse_hex` (function) `progs/src/aes.c:117` `static int aes_parse_hex(const char *s, int want, int *out)`
- `aes_gf_mul` (function) `progs/src/aes.c:130` `static int aes_gf_mul(int a, int b)` -- static int aes_parse_hex(const char *s, int want, int *out) { int i, hi, lo; if ((int)strlen(s) != want) return 0...
- `aes_xtime` (function) `progs/src/aes.c:142` `static int aes_xtime(int x)`
- `aes_rotl8` (function) `progs/src/aes.c:148` `static int aes_rotl8(int x, int n)`
- `aes_init_tables` (function) `progs/src/aes.c:155` `static void aes_init_tables(void)` -- Build the S-box from first principles: multiplicative inverse in GF(2^8) composed with the FIPS-197 affine transform.
- `aes_key_expand` (function) `progs/src/aes.c:174` `static void aes_key_expand(const int *key)` -- Expand the 32-byte key into AES_RK_LEN round-key bytes (FIPS-197 for Nk=8, Nr=14: RotWord plus SubWord every Nk...
- `aes_add_round_key` (function) `progs/src/aes.c:209` `static void aes_add_round_key(int round)`
- `aes_sub_bytes` (function) `progs/src/aes.c:215` `static void aes_sub_bytes(void)`
- `aes_shift_rows` (function) `progs/src/aes.c:220` `static void aes_shift_rows(void)`
- `aes_mix_columns` (function) `progs/src/aes.c:228` `static void aes_mix_columns(void)`
- `aes_cipher` (function) `progs/src/aes.c:248` `static void aes_cipher(void)`
- `aes_iv_increment` (function) `progs/src/aes.c:263` `static void aes_iv_increment(void)` -- int r; aes_add_round_key(0); for (r = 1; r < AES_ROUNDS; r++) { aes_sub_bytes(); aes_shift_rows()...
- `aes_ctr_crypt` (function) `progs/src/aes.c:273` `static void aes_ctr_crypt(char *data, int len)` -- aes_add_round_key(AES_ROUNDS); } /* Big-endian increment of the whole counter block (SP 800-38A CTR). static void...
- `aes_hdr_put` (function) `progs/src/aes.c:288` `static void aes_hdr_put(char *h, int size)`
- `aes_hdr_get` (function) `progs/src/aes.c:299` `static int aes_hdr_get(char *h)`
- `aes_tool_name` (function) `progs/src/aes.c:307` `static const char *aes_tool_name(int decode)`
- `aes_run` (function) `progs/src/aes.c:312` `static int aes_run(int decode, const char *keyhex, const char *noncehex,
                   const...`
- `main` (function) `progs/src/aes.c:384` `int main(int argc, char **argv)`

## progs/src/apsse.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`
- `apsse_grind` (function) `progs/src/apsse.c:49` `static uint64_t apsse_grind(int id)` -- SSE2 integer lanes, a double accumulator and an SSE2 memchr per round; the folded value depends on every lane, so a...
- `apsse_worker` (function) `progs/src/apsse.c:75` `static void *apsse_worker(void *arg)`
- `main` (function) `progs/src/apsse.c:81` `int main(void)`

## progs/src/aslr.c
- `as_sc` (function) `progs/src/aslr.c:10` `static long as_sc(long n, long a1, long a2, long a3)` -- aslr -- userspace ASLR probe (self-exec chain).  gen0 (no args) prints its stack pointer, brk and first-mmap...
- `as_mmap` (function) `progs/src/aslr.c:18` `static long as_mmap(void)`
- `as_write` (function) `progs/src/aslr.c:31` `static void as_write(const char *s, unsigned long len)`
- `as_exit` (function) `progs/src/aslr.c:35` `static void as_exit(long code)`
- `as_execve` (function) `progs/src/aslr.c:40` `static void as_execve(const char *path, const char **argv)`
- `as_putu` (function) `progs/src/aslr.c:47` `static void as_putu(unsigned long v)`
- `as_atou` (function) `progs/src/aslr.c:59` `static unsigned long as_atou(const char *s)`
- `as_rsp` (function) `progs/src/aslr.c:68` `static unsigned long as_rsp(void)`
- `as_fail` (function) `progs/src/aslr.c:74` `static void as_fail(int step)`
- `lmain` (function) `progs/src/aslr.c:82` `int lmain(long argc, char **argv)`

## progs/src/audio.c
Depends on: `progs/minios_abi.h`
- `syscall1` (function) `progs/src/audio.c:3` `static long syscall1(long n, long a1)`
- `syscall2` (function) `progs/src/audio.c:9` `static long syscall2(long n, long a1, long a2)`
- `syscall3` (function) `progs/src/audio.c:15` `static long syscall3(long n, long a1, long a2, long a3)`
- `syscall0` (function) `progs/src/audio.c:21` `static long syscall0(long n)`
- `audio_init` (function) `progs/src/audio.c:27` `int audio_init(void)`
- `audio_tone` (function) `progs/src/audio.c:31` `void audio_tone(unsigned freq)`
- `audio_pcm_open` (function) `progs/src/audio.c:35` `int audio_pcm_open(unsigned rate, unsigned channels, unsigned format)`
- `audio_pcm_submit` (function) `progs/src/audio.c:40` `int audio_pcm_submit(const void *buf, unsigned len)`
- `audio_pcm_pump` (function) `progs/src/audio.c:44` `void audio_pcm_pump(void)`
- `audio_pcm_close` (function) `progs/src/audio.c:48` `void audio_pcm_close(void)`
- `audio_set_volume` (function) `progs/src/audio.c:52` `void audio_set_volume(unsigned volume)`
- `audio_get_volume` (function) `progs/src/audio.c:56` `unsigned audio_get_volume(void)`
- `audio_sb16_present` (function) `progs/src/audio.c:60` `int audio_sb16_present(void)`
- `audio_stream_open` (function) `progs/src/audio.c:64` `int audio_stream_open(void)`
- `audio_stream_close` (function) `progs/src/audio.c:68` `void audio_stream_close(int id)`
- `audio_stream_submit` (function) `progs/src/audio.c:72` `int audio_stream_submit(int id, const void *buf, unsigned len)`
- `audio_stream_volume` (function) `progs/src/audio.c:76` `void audio_stream_volume(int id, unsigned char vol)`

## progs/src/bob.c
Depends on: `progs/src/bobmap.h`, `progs/src/bx3d.h`
- `bob_cell_x` (function) `progs/src/bob.c:54` `int bob_cell_x(int cell)`
- `bob_cell_z` (function) `progs/src/bob.c:58` `int bob_cell_z(int cell)`
- `bob_world_x` (function) `progs/src/bob.c:62` `int bob_world_x(int cell)`
- `bob_world_z` (function) `progs/src/bob.c:66` `int bob_world_z(int cell)`
- `bob_set_msg` (function) `progs/src/bob.c:70` `void bob_set_msg(int id, int t)`
- `bob_visible` (function) `progs/src/bob.c:75` `int bob_visible(int from, int to)`
- `bob_heading_ok` (function) `progs/src/bob.c:80` `int bob_heading_ok(int h, int cell, int target)`
- `bob_pickups` (function) `progs/src/bob.c:91` `void bob_pickups(void)`
- `bob_reset` (function) `progs/src/bob.c:128` `void bob_reset(void)`
- `bob_step_move` (function) `progs/src/bob.c:154` `void bob_step_move(int dir)`
- `bob_action` (function) `progs/src/bob.c:176` `void bob_action(void)`
- `bob_project` (function) `progs/src/bob.c:209` `void bob_project(int ex, int ez, int ey, int *sx, int *sy, int *sf)`
- `bob_tier` (function) `progs/src/bob.c:231` `int bob_tier(int f)`
- `bob_draw_entities` (function) `progs/src/bob.c:237` `void bob_draw_entities(void)`
- `bob_hud` (function) `progs/src/bob.c:353` `void bob_hud(void)`
- `bob_selftest` (function) `progs/src/bob.c:412` `int bob_selftest(void)`
- `main` (function) `progs/src/bob.c:449` `int main(int argc, char **argv)`

## progs/src/bsdsec.c
Depends on: `arch/common/libc/errno.h`, `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`, `kernel/signal.c`, `progs/bsdsec.h`
- `opens` (function) `progs/src/bsdsec.c:40` `static int opens(const char *path, int flags)`
- `only_stdio_runs` (function) `progs/src/bsdsec.c:47` `static int only_stdio_runs(void)`
- `open_without_rpath` (function) `progs/src/bsdsec.c:57` `static int open_without_rpath(void)`
- `read_with_rpath` (function) `progs/src/bsdsec.c:61` `static int read_with_rpath(void)`
- `write_without_wpath` (function) `progs/src/bsdsec.c:65` `static int write_without_wpath(void)`
- `create_without_cpath` (function) `progs/src/bsdsec.c:69` `static int create_without_cpath(void)`
- `socket_without_inet` (function) `progs/src/bsdsec.c:73` `static int socket_without_inet(void)`
- `socket_with_inet` (function) `progs/src/bsdsec.c:77` `static int socket_with_inet(void)`
- `fork_without_proc` (function) `progs/src/bsdsec.c:81` `static int fork_without_proc(void)`
- `code_without_prot_exec` (function) `progs/src/bsdsec.c:85` `static int code_without_prot_exec(void)`
- `unknown_call` (function) `progs/src/bsdsec.c:91` `static int unknown_call(void)`
- `error_promise` (function) `progs/src/bsdsec.c:95` `static int error_promise(void)`
- `never_widens` (function) `progs/src/bsdsec.c:100` `static int never_widens(void)`
- `bad_word` (function) `progs/src/bsdsec.c:107` `static int bad_word(void)`
- `thread_opens` (function) `progs/src/bsdsec.c:112` `static void *thread_opens(void *unused)`
- `threads_share` (function) `progs/src/bsdsec.c:118` `static int threads_share(void)`
- `run_self` (function) `progs/src/bsdsec.c:126` `static int run_self(const char *mode)`
- `exec_restricted` (function) `progs/src/bsdsec.c:133` `static int exec_restricted(void)`
- `exec_free` (function) `progs/src/bsdsec.c:137` `static int exec_free(void)`
- `fork_inherits` (function) `progs/src/bsdsec.c:141` `static int fork_inherits(void)`
- `unveil_hides` (function) `progs/src/bsdsec.c:151` `static int unveil_hides(void)`
- `unveil_limits` (function) `progs/src/bsdsec.c:162` `static int unveil_limits(void)`
- `unveil_longest` (function) `progs/src/bsdsec.c:171` `static int unveil_longest(void)`
- `unveil_shrinks` (function) `progs/src/bsdsec.c:177` `static int unveil_shrinks(void)`
- `unveil_exec` (function) `progs/src/bsdsec.c:184` `static int unveil_exec(void)`
- `unveil_stays_closed` (function) `progs/src/bsdsec.c:191` `static int unveil_stays_closed(void)` -- What a program closed stays closed for the one it becomes, even when its * exec promises allow the call.
- `pledge_closes_unveil` (function) `progs/src/bsdsec.c:196` `static int pledge_closes_unveil(void)`
- `check` (function) `progs/src/bsdsec.c:234` `static void check(unsigned i)`
- `write_file` (function) `progs/src/bsdsec.c:252` `static int write_file(const char *path)`
- `main` (function) `progs/src/bsdsec.c:258` `int main(int argc, char **argv)`

## progs/src/burn.c
- `bn_sc` (function) `progs/src/burn.c:6` `static long bn_sc(long n, long a1, long a2, long a3)` -- burn -- SMP mixed-workload probe: brk plus mmap plus CPU burn with a deterministic checksum.
- `bn_mmap` (function) `progs/src/burn.c:14` `static long bn_mmap(unsigned long len)`
- `bn_write` (function) `progs/src/burn.c:27` `static void bn_write(const char *s, unsigned long len)`
- `bn_exit` (function) `progs/src/burn.c:31` `static void bn_exit(long code)`
- `bn_report` (function) `progs/src/burn.c:38` `static void bn_report(unsigned long v)` -- Docstring: Prints "burn: done N" in one write, so that parallel copies * cannot mix their lines.
- `bn_fail` (function) `progs/src/burn.c:54` `static void bn_fail(void)`
- `lmain` (function) `progs/src/burn.c:59` `int lmain(void)`

## progs/src/bx3d.h
Depends on: `progs/src/bxfont.h`
Imported by: `progs/src/bob.c`, `progs/src/bx3d_probe.c`, `progs/src/bxexplore.c`, `progs/src/ride.c`, `progs/src/trench.c`
- `attribute` (function) `progs/src/bx3d.h:5` `* shared glyph code plus one attribute (ink colour, inverted bit, glyph * page). A view is a 40x25 cell map, so...`
- `bx_kbd_raw` (function) `progs/src/bx3d.h:67` `long bx_kbd_raw(long on);`
- `bx_time` (function) `progs/src/bx3d.h:68` `long bx_time(void);`
- `bx_wait` (function) `progs/src/bx3d.h:69` `long bx_wait(long deadline_ms);`
- `bx_vga_mode` (function) `progs/src/bx3d.h:70` `long bx_vga_mode(long on);`
- `bx_gfx_present` (function) `progs/src/bx3d.h:71` `long bx_gfx_present(void);`
- `bx_gfx_zoom` (function) `progs/src/bx3d.h:72` `long bx_gfx_zoom(long v);`
- `bx_gfx_palette` (function) `progs/src/bx3d.h:73` `long bx_gfx_palette(unsigned char *pal);`
- `bx_gfx_blit` (function) `progs/src/bx3d.h:74` `long bx_gfx_blit(unsigned char *fb);`
- `bx_gfx_title` (function) `progs/src/bx3d.h:75` `long bx_gfx_title(char *t);`
- `bx_pcspk_init` (function) `progs/src/bx3d.h:76` `long bx_pcspk_init(void);`
- `bx_pcspk_tone` (function) `progs/src/bx3d.h:77` `long bx_pcspk_tone(long f);`
- `bx_pcspk_vol` (function) `progs/src/bx3d.h:78` `long bx_pcspk_vol(long v);`
- `fopen` (function) `progs/src/bx3d.h:80` `void *fopen();`
- `fclose` (function) `progs/src/bx3d.h:81` `int fclose();`
- `fread` (function) `progs/src/bx3d.h:82` `int fread();`
- `fseek` (function) `progs/src/bx3d.h:83` `int fseek();`
- `ftell` (function) `progs/src/bx3d.h:84` `long ftell();`
- `rewind` (function) `progs/src/bx3d.h:85` `void rewind();`
- `malloc` (function) `progs/src/bx3d.h:86` `void *malloc();`
- `free` (function) `progs/src/bx3d.h:87` `void free();`
- `memcpy` (function) `progs/src/bx3d.h:88` `void *memcpy();`
- `memset` (function) `progs/src/bx3d.h:89` `void *memset();`
- `memcmp` (function) `progs/src/bx3d.h:90` `int memcmp();`
- `bx_rd32` (function) `progs/src/bx3d.h:122` `unsigned int bx_rd32(unsigned char *p)`
- `bx_rd16` (function) `progs/src/bx3d.h:127` `int bx_rd16(unsigned char *p)`
- `bx_init` (function) `progs/src/bx3d.h:131` `int bx_init(char *path)`
- `bx_views` (function) `progs/src/bx3d.h:210` `int bx_views(void)`
- `bx_libs` (function) `progs/src/bx3d.h:211` `int bx_libs(void)`
- `bx_views_per_lib` (function) `progs/src/bx3d.h:212` `int bx_views_per_lib(void)`
- `bx_sprites` (function) `progs/src/bx3d.h:213` `int bx_sprites(void)`
- `bx_framebuffer` (function) `progs/src/bx3d.h:214` `unsigned char *bx_framebuffer(void)`
- `bx_palette` (function) `progs/src/bx3d.h:215` `unsigned char *bx_palette(void)`
- `bx_meta` (function) `progs/src/bx3d.h:216` `unsigned char *bx_meta(void)`
- `bx_start` (function) `progs/src/bx3d.h:221` `void bx_start(char *title)`
- `bx_stop` (function) `progs/src/bx3d.h:238` `void bx_stop(void)`
- `bx_sfx_stop` (function) `progs/src/bx3d.h:244` `void bx_sfx_stop(void)`
- `bx_sfx` (function) `progs/src/bx3d.h:249` `void bx_sfx(long freq, long ms)`
- `bx_sfx_poll` (function) `progs/src/bx3d.h:258` `void bx_sfx_poll(void)`
- `bx_sfx_active` (function) `progs/src/bx3d.h:263` `int bx_sfx_active(void)`
- `bx_quit` (function) `progs/src/bx3d.h:265` `int bx_quit(void)`
- `bx_present` (function) `progs/src/bx3d.h:270` `void bx_present(void)`
- `bx_now` (function) `progs/src/bx3d.h:275` `long bx_now(void)`
- `bx_wait_until` (function) `progs/src/bx3d.h:276` `long bx_wait_until(long deadline_ms)`
- `bx_drain_keys` (function) `progs/src/bx3d.h:278` `void bx_drain_keys(void)`
- `bx_poll` (function) `progs/src/bx3d.h:287` `void bx_poll(void)`
- `bx_down` (function) `progs/src/bx3d.h:324` `int bx_down(long code)`
- `bx_hit` (function) `progs/src/bx3d.h:329` `int bx_hit(long code)`
- `bx_flush_hits` (function) `progs/src/bx3d.h:335` `void bx_flush_hits(void)`
- `bx_clear` (function) `progs/src/bx3d.h:340` `void bx_clear(int col)`
- `bx_fill` (function) `progs/src/bx3d.h:344` `void bx_fill(int x0, int y0, int w, int h, int col)`
- `bx_render_view` (function) `progs/src/bx3d.h:357` `void bx_render_view(int view)`
- `bx_sprite_pixels` (function) `progs/src/bx3d.h:427` `unsigned char *bx_sprite_pixels(int id, int *pw, int *ph)`
- `bx_draw_sprite` (function) `progs/src/bx3d.h:451` `void bx_draw_sprite(int id, int dx, int dy)`
- `bx_text` (function) `progs/src/bx3d.h:469` `void bx_text(int x, int y, char *s, int col)`
- `bx_text_centered` (function) `progs/src/bx3d.h:493` `void bx_text_centered(int y, char *s, int col)`
- `bx_parse_int` (function) `progs/src/bx3d.h:500` `int bx_parse_int(char *s)`

## progs/src/bx3d_probe.c
Depends on: `progs/src/bx3d.h`
- `main` (function) `progs/src/bx3d_probe.c:3` `int main(int argc, char **argv)`

## progs/src/bxexplore.c
Depends on: `progs/src/bx3d.h`
- `ex_hud` (function) `progs/src/bxexplore.c:37` `void ex_hud(void)`
- `ex_world_x` (function) `progs/src/bxexplore.c:66` `int ex_world_x(int cell)`
- `ex_world_z` (function) `progs/src/bxexplore.c:71` `int ex_world_z(int cell)`
- `ex_project` (function) `progs/src/bxexplore.c:76` `void ex_project(int ex, int ez, int ey, int *sx, int *sy, int *sf)`
- `ex_draw_sprites` (function) `progs/src/bxexplore.c:97` `void ex_draw_sprites(void)`
- `ex_blocked` (function) `progs/src/bxexplore.c:155` `int ex_blocked(int cell)`
- `ex_step` (function) `progs/src/bxexplore.c:162` `void ex_step(int dir)`
- `ex_parse_args` (function) `progs/src/bxexplore.c:196` `int ex_parse_args(int argc, char **argv)`
- `main` (function) `progs/src/bxexplore.c:213` `int main(int argc, char **argv)`

## progs/src/cp.c
- `printf` (function) `progs/src/cp.c:1` `int printf();`
- `fopen` (function) `progs/src/cp.c:2` `void *fopen();`
- `fclose` (function) `progs/src/cp.c:3` `int fclose();`
- `fread` (function) `progs/src/cp.c:4` `int fread();`
- `fwrite` (function) `progs/src/cp.c:5` `int fwrite();`
- `main` (function) `progs/src/cp.c:10` `int main(int argc, char **argv)`

## progs/src/cpl.c
- `read_cpl` (function) `progs/src/cpl.c:6` `static long read_cpl(void)` -- Ring-3 privilege probe.
- `exit_now` (function) `progs/src/cpl.c:12` `static void exit_now(long code)`

## progs/src/cvmfmt.c
Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/string.h`
- `main` (function) `progs/src/cvmfmt.c:19` `int main(void)`

## progs/src/execho.c
- `program` (function) `progs/src/execho.c:5` `* * Proves the UNIX process composition the kernel lacked: a child * produced by fork replaces its image with execve...`
- `path` (function) `progs/src/execho.c:7` `* execs a ghost path (must fail -2, exits 42). The parent checks
 * both wait4 results with Linux...`
- `ex_write` (function) `progs/src/execho.c:20` `static void ex_write(const char *s, unsigned long len)`
- `ex_exit` (function) `progs/src/execho.c:24` `static void ex_exit(long code)`
- `ex_fail` (function) `progs/src/execho.c:29` `static void ex_fail(int step)`
- `lmain` (function) `progs/src/execho.c:37` `int lmain(void)`

## progs/src/execthr.c
- `et_sc` (function) `progs/src/execthr.c:11` `static long et_sc(long n, long a1, long a2, long a3)` -- execthr -- execve kills sibling threads (Linux semantics).
- `et_exit` (function) `progs/src/execthr.c:19` `static void et_exit(long code)`
- `et_thread` (function) `progs/src/execthr.c:27` `static void et_thread(void)`
- `lmain` (function) `progs/src/execthr.c:33` `int lmain(void)`

## progs/src/fib.c
- `fib` (function) `progs/src/fib.c:1` `int fib(int n)`
- `main` (function) `progs/src/fib.c:6` `int main(void)`

## progs/src/forktest.c
- `fx_syscall6` (function) `progs/src/forktest.c:17` `static long fx_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
- `fx_strlen` (function) `progs/src/forktest.c:41` `static unsigned long fx_strlen(const char *s)`
- `fx_write` (function) `progs/src/forktest.c:47` `static void fx_write(const char *s)`
- `fx_exit` (function) `progs/src/forktest.c:51` `static void fx_exit(long code)`
- `this` (function) `progs/src/forktest.c:115` `* this (and the child's closes must survive below). */ fx_syscall6(SYS_close, pfd[1], 0, 0, 0, 0, 0);`

## progs/src/fptest.c
Depends on: `arch/common/libc/stdio.h`, `progs/minios_abi.h`, `progs/src/mthreads.h`
- `gettid` (function) `progs/src/fptest.c:21` `* * The same run smokes gettid (Phase 0.4: the two workers must observe * distinct tids, never the constant 1) and...`
- `read_mxcsr` (function) `progs/src/fptest.c:42` `static unsigned int read_mxcsr(void)`
- `raw_gettid` (function) `progs/src/fptest.c:48` `static long raw_gettid(void)`
- `raw_getrandom` (function) `progs/src/fptest.c:52` `static long raw_getrandom(void *buf, unsigned long n)`
- `stack_align_canary` (function) `progs/src/fptest.c:78` `static void stack_align_canary(void)` -- Stack-alignment canary: an aligned SSE store to a stack slot faults with #GP unless the thread entry stack satisfies...
- `worker` (function) `progs/src/fptest.c:84` `static void *worker(void *p)`
- `main` (function) `progs/src/fptest.c:148` `int main(void)`


Next: [API_p23.md](API_p23.md)

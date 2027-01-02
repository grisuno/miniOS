# Symbols (page 29 of 36)
Previous: [SYMBOLS_p28.md](SYMBOLS_p28.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `minios_legacy_state_path` | function | `progs/pokemon/platform_minios.c:1218` | `static void minios_legacy_state_path(char *out, size_t n, const GBContext *ctx)` |
| `minios_load_battery_ram` | function | `progs/pokemon/platform_minios.c:1133` | `static bool minios_load_battery_ram(GBContext *ctx, const char *rom_name,                        ...` |
| `minios_load_helper` | function | `progs/pokemon/platform_minios.c:1104` | `static bool minios_load_helper(const char *path, void *data, size_t size,                        ...` |
| `minios_load_rtc_data` | function | `progs/pokemon/platform_minios.c:1158` | `static bool minios_load_rtc_data(GBContext *ctx, const char *rom_name,                           ...` |
| `minios_persist_path` | function | `progs/pokemon/platform_minios.c:1089` | `static void minios_persist_path(char *out, size_t n, const GBContext *ctx,                       ...` |
| `minios_save_battery_ram` | function | `progs/pokemon/platform_minios.c:1148` | `static bool minios_save_battery_ram(GBContext *ctx, const char *rom_name,                        ...` |
| `minios_save_helper` | function | `progs/pokemon/platform_minios.c:1122` | `static bool minios_save_helper(const char *path, const void *data, size_t size)` |
| `minios_save_rtc_data` | function | `progs/pokemon/platform_minios.c:1171` | `static bool minios_save_rtc_data(GBContext *ctx, const char *rom_name,                           ...` |
| `minios_state_path` | function | `progs/pokemon/platform_minios.c:1213` | `static void minios_state_path(char *out, size_t n, const GBContext *ctx)` |
| `pokemon_art_draw` | function | `progs/pokemon/platform_minios.c:926` | `static void pokemon_art_draw(void)` |
| `pokemon_art_draw_one` | function | `progs/pokemon/platform_minios.c:888` | `static void pokemon_art_draw_one(const unsigned char *rgb, int sw, int sh,                       ...` |
| `pokemon_art_load` | function | `progs/pokemon/platform_minios.c:870` | `static void pokemon_art_load(void)` |
| `pokemon_art_load_one` | function | `progs/pokemon/platform_minios.c:845` | `static int pokemon_art_load_one(const char *path, unsigned char **rgb,                           ...` |
| `poll_hotkeys` | function | `progs/pokemon/platform_minios.c:1237` | `static void poll_hotkeys(void)` |
| `poll_keyboard` | function | `progs/pokemon/platform_minios.c:417` | `static void poll_keyboard(void)` |
| `poll_menu` | function | `progs/pokemon/platform_minios.c:777` | `static void poll_menu(void)` |
| `push_332_palette` | function | `progs/pokemon/platform_minios.c:456` | `static void push_332_palette(void)` |
| `px_to_idx` | function | `progs/pokemon/platform_minios.c:957` | `static uint8_t px_to_idx(uint32_t pixel)` |
| `rebuild_joypad` | function | `progs/pokemon/platform_minios.c:403` | `static void rebuild_joypad(void)` |
| `sample_apu_voices` | function | `progs/pokemon/platform_minios.c:311` | `static void sample_apu_voices(gb_voice_t *v)` |
| `sys_gfx_title` | function | `progs/pokemon/platform_minios.c:112` | `static long sys_gfx_title(const char *t)` |
| `sys_kbd` | function | `progs/pokemon/platform_minios.c:76` | `static long sys_kbd(void)` |
| `sys_kbd_raw` | function | `progs/pokemon/platform_minios.c:100` | `static long sys_kbd_raw(int on)` |
| `sys_mouse` | function | `progs/pokemon/platform_minios.c:88` | `static long sys_mouse(int *xybw)` |
| `sys_nk_frame` | function | `progs/pokemon/platform_minios.c:82` | `static long sys_nk_frame(int *origin)` |
| `sys_palette` | function | `progs/pokemon/platform_minios.c:106` | `static long sys_palette(const unsigned char *pal)` |
| `sys_pcm2_close` | function | `progs/pokemon/platform_minios.c:136` | `static void sys_pcm2_close(void)` |
| `sys_pcm2_open` | function | `progs/pokemon/platform_minios.c:124` | `static long sys_pcm2_open(long flags)` |
| `sys_pcm2_write` | function | `progs/pokemon/platform_minios.c:130` | `static long sys_pcm2_write(const void *buf, long len)` |
| `sys_time_ms` | function | `progs/pokemon/platform_minios.c:70` | `static long sys_time_ms(void)` |
| `sys_tone` | function | `progs/pokemon/platform_minios.c:118` | `static long sys_tone(unsigned f)` |
| `sys_vga_mode` | function | `progs/pokemon/platform_minios.c:94` | `static long sys_vga_mode(int on)` |
| `ui_fringe_dirty` | function | `progs/pokemon/platform_minios.c:621` | `static bool ui_fringe_dirty(uint32_t now)` |
| `ui_fringe_sync` | function | `progs/pokemon/platform_minios.c:627` | `static void ui_fringe_sync(uint32_t now)` |
| `upload_frame` | function | `progs/pokemon/platform_minios.c:976` | `static void upload_frame(const uint32_t *framebuffer)` |
| `BIG_BYTES` | macro | `progs/port/portproc.c:39` | `#define BIG_BYTES` |
| `EXIT_CHILD` | macro | `progs/port/portproc.c:41` | `#define EXIT_CHILD` |
| `FORK_ROUNDS` | macro | `progs/port/portproc.c:40` | `#define FORK_ROUNDS` |
| `OWN_AUDIT_ARCH` | macro | `progs/port/portproc.c:32` | `#define OWN_AUDIT_ARCH` |
| `OWN_AUDIT_ARCH` | macro | `progs/port/portproc.c:34` | `#define OWN_AUDIT_ARCH` |
| `ROUNDS` | macro | `progs/port/portproc.c:38` | `#define ROUNDS` |
| `SHORT_MS` | macro | `progs/port/portproc.c:42` | `#define SHORT_MS` |
| `THREADS` | macro | `progs/port/portproc.c:37` | `#define THREADS` |
| `_GNU_SOURCE` | macro | `progs/port/portproc.c:8` | `#define _GNU_SOURCE` |
| `big_pipe` | function | `progs/port/portproc.c:103` | `static void big_pipe(void)` |
| `check` | function | `progs/port/portproc.c:48` | `static void check(int ok, const char *what)` |
| `confine` | function | `progs/port/portproc.c:273` | `static int confine(void)` |
| `count` | function | `progs/port/portproc.c:173` | `static void *count(void *arg)` |
| `environ` | variable | `progs/port/portproc.c:44` | `extern char **environ;` |
| `execs` | function | `progs/port/portproc.c:129` | `static void execs(const char *self)` |
| `forever` | function | `progs/port/portproc.c:316` | `static void *forever(void *arg)` |
| `forks` | function | `progs/port/portproc.c:59` | `static void forks(void)` |
| `late_write` | function | `progs/port/portproc.c:188` | `static void *late_write(void *arg)` |
| `leave_program` | function | `progs/port/portproc.c:194` | `static void *leave_program(void *arg)` |
| `limits` | function | `progs/port/portproc.c:290` | `static void limits(void)` |
| `main` | function | `progs/port/portproc.c:322` | `int main(int argc, char **argv)` |
| `threads` | function | `progs/port/portproc.c:212` | `static void threads(void)` |
| `wait_for` | function | `progs/port/portproc.c:54` | `static int wait_for(pid_t pid)` |
| `work_memory` | function | `progs/port/portproc.c:200` | `static void *work_memory(void *arg)` |
| `AT_FDCWD` | macro | `progs/port/porttest.c:38` | `#define AT_FDCWD` |
| `BIG` | macro | `progs/port/porttest.c:48` | `#define BIG` |
| `CALL_SPAWN` | macro | `progs/port/porttest.c:37` | `#define CALL_SPAWN` |
| `CHILD_OUTPUT` | macro | `progs/port/porttest.c:36` | `#define CHILD_OUTPUT` |
| `EACCES` | macro | `progs/port/porttest.c:40` | `#define EACCES` |
| `EFAULT` | macro | `progs/port/porttest.c:39` | `#define EFAULT` |
| `ENOSYS` | macro | `progs/port/porttest.c:41` | `#define ENOSYS` |
| `ILLEGAL_INSTRUCTION` | macro | `progs/port/porttest.c:64` | `#define ILLEGAL_INSTRUCTION` |
| `ILLEGAL_INSTRUCTION` | macro | `progs/port/porttest.c:78` | `#define ILLEGAL_INSTRUCTION` |
| `KEEP_ROUNDS` | macro | `progs/port/porttest.c:34` | `#define KEEP_ROUNDS` |
| `KEEP_WORDS` | macro | `progs/port/porttest.c:35` | `#define KEEP_WORDS` |
| `KERNEL_ADDRESS` | macro | `progs/port/porttest.c:43` | `#define KERNEL_ADDRESS` |
| `KERNEL_ADDRESS` | macro | `progs/port/porttest.c:45` | `#define KERNEL_ADDRESS` |
| `PAGE` | macro | `progs/port/porttest.c:47` | `#define PAGE` |
| `SYS_brk` | macro | `progs/port/porttest.c:26` | `#define SYS_brk` |
| `SYS_clock_gettime` | macro | `progs/port/porttest.c:24` | `#define SYS_clock_gettime` |
| `SYS_close` | macro | `progs/port/porttest.c:19` | `#define SYS_close` |
| `SYS_exit` | macro | `progs/port/porttest.c:23` | `#define SYS_exit` |
| `SYS_getcwd` | macro | `progs/port/porttest.c:15` | `#define SYS_getcwd` |
| `SYS_getpid` | macro | `progs/port/porttest.c:32` | `#define SYS_getpid` |
| `SYS_getrandom` | macro | `progs/port/porttest.c:30` | `#define SYS_getrandom` |
| `SYS_lseek` | macro | `progs/port/porttest.c:20` | `#define SYS_lseek` |
| `SYS_mkdirat` | macro | `progs/port/porttest.c:16` | `#define SYS_mkdirat` |
| `SYS_mmap` | macro | `progs/port/porttest.c:28` | `#define SYS_mmap` |
| `SYS_mprotect` | macro | `progs/port/porttest.c:29` | `#define SYS_mprotect` |
| `SYS_munmap` | macro | `progs/port/porttest.c:27` | `#define SYS_munmap` |
| `SYS_nanosleep` | macro | `progs/port/porttest.c:31` | `#define SYS_nanosleep` |
| `SYS_nosuch` | macro | `progs/port/porttest.c:33` | `#define SYS_nosuch` |
| `SYS_openat` | macro | `progs/port/porttest.c:18` | `#define SYS_openat` |
| `SYS_read` | macro | `progs/port/porttest.c:21` | `#define SYS_read` |
| `SYS_uname` | macro | `progs/port/porttest.c:25` | `#define SYS_uname` |
| `SYS_unlinkat` | macro | `progs/port/porttest.c:17` | `#define SYS_unlinkat` |
| `SYS_write` | macro | `progs/port/porttest.c:22` | `#define SYS_write` |
| `TEST_FILE` | macro | `progs/port/porttest.c:49` | `#define TEST_FILE` |
| `TEST_FILE_DIGITS` | macro | `progs/port/porttest.c:50` | `#define TEST_FILE_DIGITS` |
| `__attribute__` | function | `progs/port/porttest.c:239` | `__attribute__((used)) static void start(long *sp)` |
| `call3` | macro | `progs/port/porttest.c:81` | `#define call3(n, a, b, c)` |
| `call6` | function | `progs/port/porttest.c:53` | `static long call6(long n, long a, long b, long c, long d, long e, long f)` |
| `call6` | function | `progs/port/porttest.c:67` | `static long call6(long n, long a, long b, long c, long d, long e, long f)` |
| `check` | function | `progs/port/porttest.c:97` | `static void check(int ok, const char *what)` |
| `child` | function | `progs/port/porttest.c:183` | `static int child(char *self)` |
| `files` | function | `progs/port/porttest.c:109` | `static void files(void)` |
| `keep` | function | `progs/port/porttest.c:167` | `static int keep(long n)` |
| `length` | function | `progs/port/porttest.c:87` | `static long length(const char *s)` |
| `memory` | function | `progs/port/porttest.c:134` | `static void memory(void)` |
| `print` | function | `progs/port/porttest.c:93` | `static void print(const char *s)` |
| `registers` | function | `progs/port/porttest.c:154` | `static void registers(void)` |
| `run` | function | `progs/port/porttest.c:201` | `static long run(long argc, char **argv)` |
| `same` | function | `progs/port/porttest.c:104` | `static int same(const char *a, const char *b)` |
| `Cbuf_AddText` | function | `progs/quake2generic/q2generic_minios.c:102` | `extern void Cbuf_AddText(char *text);` |
| `MINIOS_DOOM_BACKBUF_ADDR` | function | `progs/quake2generic/q2generic_minios.c:4` | `* MINIOS_DOOM_BACKBUF_ADDR (minios_abi.h);` |
| `MINIOS_GFX_BUF_GAME` | function | `progs/quake2generic/q2generic_minios.c:5` | `* MINIOS_SYS_GFX_PRESENT with MINIOS_GFX_BUF_GAME (211 stays as a kernel  * compat alias) and the...` |
| `Q2G_BACKBUF` | macro | `progs/quake2generic/q2generic_minios.c:78` | `#define Q2G_BACKBUF` |
| `Q2G_FB_H` | macro | `progs/quake2generic/q2generic_minios.c:22` | `#define Q2G_FB_H` |
| `Q2G_FB_W` | macro | `progs/quake2generic/q2generic_minios.c:21` | `#define Q2G_FB_W` |
| `QG_CaptureMouse` | function | `progs/quake2generic/q2generic_minios.c:168` | `void QG_CaptureMouse(void)` |
| `QG_GetMouseDiff` | function | `progs/quake2generic/q2generic_minios.c:154` | `void QG_GetMouseDiff(int *dx, int *dy)` |
| `QG_Milliseconds` | function | `progs/quake2generic/q2generic_minios.c:385` | `int QG_Milliseconds(void)` |
| `QG_Mkdir` | function | `progs/quake2generic/q2generic_minios.c:175` | `void QG_Mkdir(const char *path)` |
| `QG_ReleaseMouse` | function | `progs/quake2generic/q2generic_minios.c:172` | `void QG_ReleaseMouse(void)` |
| `SWimp_AppActivate` | function | `progs/quake2generic/q2generic_minios.c:381` | `void SWimp_AppActivate(qboolean active)` |
| `SWimp_BeginFrame` | function | `progs/quake2generic/q2generic_minios.c:349` | `void SWimp_BeginFrame(float camera_separation)` |
| `SWimp_EndFrame` | function | `progs/quake2generic/q2generic_minios.c:352` | `void SWimp_EndFrame(void)` |
| `SWimp_Init` | function | `progs/quake2generic/q2generic_minios.c:337` | `int SWimp_Init(void *hInstance, void *wndProc)` |
| `SWimp_SetMode` | function | `progs/quake2generic/q2generic_minios.c:320` | `rserr_t SWimp_SetMode(int *pwidth, int *pheight, int mode, qboolean fullscreen)` |
| `SWimp_SetPalette` | function | `progs/quake2generic/q2generic_minios.c:310` | `void SWimp_SetPalette(const unsigned char *palette)` |
| `SWimp_Shutdown` | function | `progs/quake2generic/q2generic_minios.c:346` | `void SWimp_Shutdown(void)` |
| `Sys_Quit` | function | `progs/quake2generic/q2generic_minios.c:99` | `extern void Sys_Quit(void);` |
| `extended_to_q2key` | function | `progs/quake2generic/q2generic_minios.c:262` | `static unsigned char extended_to_q2key(unsigned char sc)` |
| `kbd_poll` | function | `progs/quake2generic/q2generic_minios.c:280` | `static void kbd_poll(void)` |
| `main` | function | `progs/quake2generic/q2generic_minios.c:389` | `int main(int argc, char **argv)` |
| `q2g_parse_autoframes` | function | `progs/quake2generic/q2generic_minios.c:121` | `static void q2g_parse_autoframes(int argc, char **argv)` |
| `q2g_parse_windowed` | function | `progs/quake2generic/q2generic_minios.c:86` | `static void q2g_parse_windowed(int argc, char **argv)` |
| `q2snd_probe` | function | `progs/quake2generic/q2generic_minios.c:106` | `extern int q2snd_probe(void);` |
| `scancode_to_q2key` | function | `progs/quake2generic/q2generic_minios.c:179` | `static unsigned char scancode_to_q2key(unsigned char raw)` |
| `sys_doom_frame` | function | `progs/quake2generic/q2generic_minios.c:54` | `static long sys_doom_frame(void)` |
| `sys_gfx_zoom` | function | `progs/quake2generic/q2generic_minios.c:72` | `static long sys_gfx_zoom(long mode)` |
| `sys_kbd` | function | `progs/quake2generic/q2generic_minios.c:30` | `static long sys_kbd(void)` |
| `sys_kbd_raw` | function | `progs/quake2generic/q2generic_minios.c:42` | `static long sys_kbd_raw(int on)` |
| `sys_mouse` | function | `progs/quake2generic/q2generic_minios.c:60` | `static long sys_mouse(int *buf)` |
| `sys_palette` | function | `progs/quake2generic/q2generic_minios.c:36` | `static long sys_palette(const unsigned char *pal)` |
| `sys_set_title` | function | `progs/quake2generic/q2generic_minios.c:66` | `static long sys_set_title(const char *t)` |
| `sys_vga_mode` | function | `progs/quake2generic/q2generic_minios.c:48` | `static long sys_vga_mode(int on)` |
| `Q2SND_AHEAD` | macro | `progs/quake2generic/snddma_minios.c:54` | `#define Q2SND_AHEAD` |
| `Q2SND_BUF_BYTES` | macro | `progs/quake2generic/snddma_minios.c:56` | `#define Q2SND_BUF_BYTES` |
| `Q2SND_RATE` | macro | `progs/quake2generic/snddma_minios.c:48` | `#define Q2SND_RATE` |
| `Q2SND_SAMPLES` | macro | `progs/quake2generic/snddma_minios.c:49` | `#define Q2SND_SAMPLES` |
| `Q2SND_SILENCE` | macro | `progs/quake2generic/snddma_minios.c:50` | `#define Q2SND_SILENCE` |
| `SNDDMA_BeginPainting` | function | `progs/quake2generic/snddma_minios.c:202` | `void SNDDMA_BeginPainting(void)` |
| `SNDDMA_GetDMAPos` | function | `progs/quake2generic/snddma_minios.c:182` | `int SNDDMA_GetDMAPos(void)` |
| `SNDDMA_Init` | function | `progs/quake2generic/snddma_minios.c:138` | `qboolean SNDDMA_Init(void)` |
| `SNDDMA_Shutdown` | function | `progs/quake2generic/snddma_minios.c:190` | `void SNDDMA_Shutdown(void)` |
| `SNDDMA_Submit` | function | `progs/quake2generic/snddma_minios.c:205` | `void SNDDMA_Submit(void)` |
| `q2_dma_push` | function | `progs/quake2generic/snddma_minios.c:104` | `static int q2_dma_push(int end)` |
| `q2snd_probe` | function | `progs/quake2generic/snddma_minios.c:222` | `int q2snd_probe(void)` |
| `sys_pcm2_close` | function | `progs/quake2generic/snddma_minios.c:83` | `static void sys_pcm2_close(void)` |
| `sys_pcm2_open` | function | `progs/quake2generic/snddma_minios.c:67` | `static long sys_pcm2_open(long flags)` |
| `sys_pcm2_write` | function | `progs/quake2generic/snddma_minios.c:75` | `static long sys_pcm2_write(const void *buf, long len)` |
| `sys_time_ms` | function | `progs/quake2generic/snddma_minios.c:89` | `static long sys_time_ms(void)` |
| `ABOUT_NAME` | macro | `progs/settings/settings.c:37` | `#define ABOUT_NAME` |
| `APP_FRAME_US` | macro | `progs/settings/settings.c:25` | `#define APP_FRAME_US` |
| `APP_TITLE` | macro | `progs/settings/settings.c:23` | `#define APP_TITLE` |
| `APP_UI_MEMORY` | macro | `progs/settings/settings.c:24` | `#define APP_UI_MEMORY` |
| `BLOCKS_PER_MIB` | macro | `progs/settings/settings.c:45` | `#define BLOCKS_PER_MIB` |
| `CHOICES_MAX` | macro | `progs/settings/settings.c:30` | `#define CHOICES_MAX` |
| `CHOICE_LEN` | macro | `progs/settings/settings.c:31` | `#define CHOICE_LEN` |
| `COMBO_H` | macro | `progs/settings/settings.c:35` | `#define COMBO_H` |
| `DIR_LIST_CAP` | macro | `progs/settings/settings.c:32` | `#define DIR_LIST_CAP` |
| `FIELDS` | macro | `progs/settings/settings.c:28` | `#define FIELDS` |
| `KIB` | macro | `progs/settings/settings.c:44` | `#define KIB` |
| `KIND_BOOL` | macro | `progs/settings/settings.c:40` | `#define KIND_BOOL` |
| `KIND_ENUM` | macro | `progs/settings/settings.c:41` | `#define KIND_ENUM` |
| `KIND_INT` | macro | `progs/settings/settings.c:42` | `#define KIND_INT` |
| `KIND_NAME` | macro | `progs/settings/settings.c:43` | `#define KIND_NAME` |
| `LINE_H` | macro | `progs/settings/settings.c:34` | `#define LINE_H` |
| `ROWS_MAX` | macro | `progs/settings/settings.c:26` | `#define ROWS_MAX` |
| `ROW_TEXT_MAX` | macro | `progs/settings/settings.c:27` | `#define ROW_TEXT_MAX` |
| `SECTIONS_MAX` | macro | `progs/settings/settings.c:29` | `#define SECTIONS_MAX` |
| `SIDEBAR_RATIO` | macro | `progs/settings/settings.c:33` | `#define SIDEBAR_RATIO` |
| `STATUS_MAX` | macro | `progs/settings/settings.c:36` | `#define STATUS_MAX` |
| `THEME_ACTIVE` | macro | `progs/settings/settings.c:39` | `#define THEME_ACTIVE` |
| `THEME_KEY` | macro | `progs/settings/settings.c:38` | `#define THEME_KEY` |
| `about_line` | function | `progs/settings/settings.c:188` | `static void about_line(struct nk_context *ctx, const char *name, const char *value)` |
| `add_choice` | function | `progs/settings/settings.c:65` | `static void add_choice(row_t *r, const char *s, size_t n)` |
| `apply` | function | `progs/settings/settings.c:139` | `static long apply(int id, const char *value)` |
| `draw_about` | function | `progs/settings/settings.c:195` | `static void draw_about(struct nk_context *ctx)` |
| `draw_row` | function | `progs/settings/settings.c:160` | `static void draw_row(struct nk_context *ctx, int id)` |
| `draw_window` | function | `progs/settings/settings.c:225` | `static void draw_window(struct nk_context *ctx)` |
| `load_all` | function | `progs/settings/settings.c:124` | `static void load_all(void)` |
| `load_names` | function | `progs/settings/settings.c:73` | `static void load_names(row_t *r)` |
| `load_row` | function | `progs/settings/settings.c:88` | `static int load_row(int id, row_t *r)` |
| `main` | function | `progs/settings/settings.c:274` | `int main(int argc, char **argv)` |
| `row_t` | struct | `progs/settings/settings.c:47` | `` |
| `selftest` | function | `progs/settings/settings.c:256` | `static int selftest(void)` |
| `use_theme` | function | `progs/settings/settings.c:154` | `static void use_theme(struct nk_context *ctx)` |
| `AES_AFFINE_C` | macro | `progs/src/aes.c:53` | `#define AES_AFFINE_C` |
| `AES_BLOCK` | macro | `progs/src/aes.c:44` | `#define AES_BLOCK` |
| `AES_EXIT_FAIL` | macro | `progs/src/aes.c:61` | `#define AES_EXIT_FAIL` |
| `AES_HDR_SIZE` | macro | `progs/src/aes.c:42` | `#define AES_HDR_SIZE` |
| `AES_KEY_BYTES` | macro | `progs/src/aes.c:45` | `#define AES_KEY_BYTES` |
| `AES_MAGIC0` | macro | `progs/src/aes.c:38` | `#define AES_MAGIC0` |
| `AES_MAGIC1` | macro | `progs/src/aes.c:39` | `#define AES_MAGIC1` |
| `AES_MAGIC2` | macro | `progs/src/aes.c:40` | `#define AES_MAGIC2` |
| `AES_MAGIC3` | macro | `progs/src/aes.c:41` | `#define AES_MAGIC3` |
| `AES_NONCE_BYTES` | macro | `progs/src/aes.c:46` | `#define AES_NONCE_BYTES` |
| `AES_POLY` | macro | `progs/src/aes.c:52` | `#define AES_POLY` |
| `AES_RCON_PAD` | macro | `progs/src/aes.c:54` | `#define AES_RCON_PAD` |
| `AES_RCON_SIZE` | macro | `progs/src/aes.c:50` | `#define AES_RCON_SIZE` |
| `AES_RK_LEN` | macro | `progs/src/aes.c:48` | `#define AES_RK_LEN` |
| `AES_ROUNDS` | macro | `progs/src/aes.c:47` | `#define AES_ROUNDS` |
| `AES_SBOX_SIZE` | macro | `progs/src/aes.c:49` | `#define AES_SBOX_SIZE` |
| `AES_SEEK_END` | macro | `progs/src/aes.c:59` | `#define AES_SEEK_END` |
| `GF` | function | `progs/src/aes.c:8` | `* generated procedurally from the GF(2^8) multiplicative inverse plus the * FIPS-197 affine transform, so the file...` |
| `HEX_KEY_LEN` | macro | `progs/src/aes.c:56` | `#define HEX_KEY_LEN` |
| `HEX_NONCE_LEN` | macro | `progs/src/aes.c:57` | `#define HEX_NONCE_LEN` |
| `aes_add_round_key` | function | `progs/src/aes.c:209` | `static void aes_add_round_key(int round)` |
| `aes_cipher` | function | `progs/src/aes.c:248` | `static void aes_cipher(void)` |
| `aes_ctr_crypt` | function | `progs/src/aes.c:273` | `static void aes_ctr_crypt(char *data, int len)` |
| `aes_gf_mul` | function | `progs/src/aes.c:130` | `static int aes_gf_mul(int a, int b)` |
| `aes_has` | function | `progs/src/aes.c:96` | `static int aes_has(const char *s, const char *needle)` |
| `aes_hdr_get` | function | `progs/src/aes.c:299` | `static int aes_hdr_get(char *h)` |
| `aes_hdr_put` | function | `progs/src/aes.c:288` | `static void aes_hdr_put(char *h, int size)` |
| `aes_init_tables` | function | `progs/src/aes.c:155` | `static void aes_init_tables(void)` |
| `aes_iv_increment` | function | `progs/src/aes.c:263` | `static void aes_iv_increment(void)` |
| `aes_key_expand` | function | `progs/src/aes.c:174` | `static void aes_key_expand(const int *key)` |
| `aes_mix_columns` | function | `progs/src/aes.c:228` | `static void aes_mix_columns(void)` |
| `aes_parse_hex` | function | `progs/src/aes.c:117` | `static int aes_parse_hex(const char *s, int want, int *out)` |
| `aes_read_all` | function | `progs/src/aes.c:69` | `static char *aes_read_all(const char *name, int *len)` |
| `aes_rotl8` | function | `progs/src/aes.c:148` | `static int aes_rotl8(int x, int n)` |
| `aes_run` | function | `progs/src/aes.c:312` | `static int aes_run(int decode, const char *keyhex, const char *noncehex,                    const...` |
| `aes_shift_rows` | function | `progs/src/aes.c:220` | `static void aes_shift_rows(void)` |
| `aes_sub_bytes` | function | `progs/src/aes.c:215` | `static void aes_sub_bytes(void)` |
| `aes_tool_name` | function | `progs/src/aes.c:307` | `static const char *aes_tool_name(int decode)` |
| `aes_write_all` | function | `progs/src/aes.c:86` | `static int aes_write_all(const char *name, char *data, int len)` |
| `aes_xtime` | function | `progs/src/aes.c:142` | `static int aes_xtime(int x)` |
| `fclose` | function | `progs/src/aes.c:29` | `int fclose();` |
| `fopen` | function | `progs/src/aes.c:28` | `void *fopen();` |
| `fread` | function | `progs/src/aes.c:30` | `int fread();` |
| `free` | function | `progs/src/aes.c:36` | `void free();` |
| `fseek` | function | `progs/src/aes.c:32` | `int fseek();` |
| `ftell` | function | `progs/src/aes.c:33` | `int ftell();` |
| `fwrite` | function | `progs/src/aes.c:31` | `int fwrite();` |
| `hex_val` | function | `progs/src/aes.c:110` | `static int hex_val(int c)` |
| `main` | function | `progs/src/aes.c:384` | `int main(int argc, char **argv)` |
| `malloc` | function | `progs/src/aes.c:35` | `void *malloc();` |
| `putchar` | function | `progs/src/aes.c:25` | `int putchar();` |
| `rewind` | function | `progs/src/aes.c:34` | `void rewind();` |
| `strcmp` | function | `progs/src/aes.c:26` | `int strcmp();` |
| `strlen` | function | `progs/src/aes.c:27` | `int strlen();` |
| `APSSE_BAD` | macro | `progs/src/apsse.c:40` | `#define APSSE_BAD` |
| `APSSE_BUF` | macro | `progs/src/apsse.c:34` | `#define APSSE_BUF` |
| `APSSE_MAP_BYTES` | macro | `progs/src/apsse.c:37` | `#define APSSE_MAP_BYTES` |
| `APSSE_MAP_FILL` | macro | `progs/src/apsse.c:38` | `#define APSSE_MAP_FILL` |
| `APSSE_MAP_ROUNDS` | macro | `progs/src/apsse.c:36` | `#define APSSE_MAP_ROUNDS` |
| `APSSE_NEEDLE` | macro | `progs/src/apsse.c:35` | `#define APSSE_NEEDLE` |
| `APSSE_OK` | macro | `progs/src/apsse.c:39` | `#define APSSE_OK` |
| `APSSE_ROUNDS` | macro | `progs/src/apsse.c:32` | `#define APSSE_ROUNDS` |
| `APSSE_SEED` | macro | `progs/src/apsse.c:33` | `#define APSSE_SEED` |
| `APSSE_THREADS` | macro | `progs/src/apsse.c:31` | `#define APSSE_THREADS` |
| `_GNU_SOURCE` | macro | `progs/src/apsse.c:23` | `#define _GNU_SOURCE` |
| `apsse_grind` | function | `progs/src/apsse.c:49` | `static uint64_t apsse_grind(int id)` |
| `apsse_job` | struct | `progs/src/apsse.c:42` | `` |
| `apsse_worker` | function | `progs/src/apsse.c:75` | `static void *apsse_worker(void *arg)` |
| `main` | function | `progs/src/apsse.c:81` | `int main(void)` |
| `as_atou` | function | `progs/src/aslr.c:59` | `static unsigned long as_atou(const char *s)` |
| `as_execve` | function | `progs/src/aslr.c:40` | `static void as_execve(const char *path, const char **argv)` |
| `as_exit` | function | `progs/src/aslr.c:35` | `static void as_exit(long code)` |
| `as_fail` | function | `progs/src/aslr.c:74` | `static void as_fail(int step)` |
| `as_mmap` | function | `progs/src/aslr.c:18` | `static long as_mmap(void)` |
| `as_putu` | function | `progs/src/aslr.c:47` | `static void as_putu(unsigned long v)` |
| `as_rsp` | function | `progs/src/aslr.c:68` | `static unsigned long as_rsp(void)` |
| `as_sc` | function | `progs/src/aslr.c:10` | `static long as_sc(long n, long a1, long a2, long a3)` |
| `as_write` | function | `progs/src/aslr.c:31` | `static void as_write(const char *s, unsigned long len)` |
| `lmain` | function | `progs/src/aslr.c:82` | `int lmain(long argc, char **argv)` |
| `audio_get_volume` | function | `progs/src/audio.c:56` | `unsigned audio_get_volume(void)` |
| `audio_init` | function | `progs/src/audio.c:27` | `int audio_init(void)` |
| `audio_pcm_close` | function | `progs/src/audio.c:48` | `void audio_pcm_close(void)` |
| `audio_pcm_open` | function | `progs/src/audio.c:35` | `int audio_pcm_open(unsigned rate, unsigned channels, unsigned format)` |
| `audio_pcm_pump` | function | `progs/src/audio.c:44` | `void audio_pcm_pump(void)` |
| `audio_pcm_submit` | function | `progs/src/audio.c:40` | `int audio_pcm_submit(const void *buf, unsigned len)` |
| `audio_sb16_present` | function | `progs/src/audio.c:60` | `int audio_sb16_present(void)` |
| `audio_set_volume` | function | `progs/src/audio.c:52` | `void audio_set_volume(unsigned volume)` |
| `audio_stream_close` | function | `progs/src/audio.c:68` | `void audio_stream_close(int id)` |
| `audio_stream_open` | function | `progs/src/audio.c:64` | `int audio_stream_open(void)` |
| `audio_stream_submit` | function | `progs/src/audio.c:72` | `int audio_stream_submit(int id, const void *buf, unsigned len)` |
| `audio_stream_volume` | function | `progs/src/audio.c:76` | `void audio_stream_volume(int id, unsigned char vol)` |
| `audio_tone` | function | `progs/src/audio.c:31` | `void audio_tone(unsigned freq)` |
| `syscall0` | function | `progs/src/audio.c:21` | `static long syscall0(long n)` |
| `syscall1` | function | `progs/src/audio.c:3` | `static long syscall1(long n, long a1)` |
| `syscall2` | function | `progs/src/audio.c:9` | `static long syscall2(long n, long a1, long a2)` |
| `syscall3` | function | `progs/src/audio.c:15` | `static long syscall3(long n, long a1, long a2, long a3)` |
| `BOB_ACT_COOLDOWN` | macro | `progs/src/bob.c:32` | `#define BOB_ACT_COOLDOWN` |
| `BOB_CHOMP_BASE` | macro | `progs/src/bob.c:19` | `#define BOB_CHOMP_BASE` |
| `BOB_CHOMP_FRAMES` | macro | `progs/src/bob.c:20` | `#define BOB_CHOMP_FRAMES` |
| `BOB_CHOMP_TIERS` | macro | `progs/src/bob.c:21` | `#define BOB_CHOMP_TIERS` |
| `BOB_COIN_BASE` | macro | `progs/src/bob.c:16` | `#define BOB_COIN_BASE` |
| `BOB_COIN_FRAMES` | macro | `progs/src/bob.c:17` | `#define BOB_COIN_FRAMES` |
| `BOB_COIN_TIERS` | macro | `progs/src/bob.c:18` | `#define BOB_COIN_TIERS` |
| `BOB_FOCAL_PX` | macro | `progs/src/bob.c:28` | `#define BOB_FOCAL_PX` |
| `BOB_HORIZON_Y` | macro | `progs/src/bob.c:29` | `#define BOB_HORIZON_Y` |
| `BOB_KING_BASE` | macro | `progs/src/bob.c:22` | `#define BOB_KING_BASE` |
| `BOB_KING_TIERS` | macro | `progs/src/bob.c:23` | `#define BOB_KING_TIERS` |
| `BOB_MARIO_FRAMES` | macro | `progs/src/bob.c:15` | `#define BOB_MARIO_FRAMES` |
| `BOB_MID_F` | macro | `progs/src/bob.c:31` | `#define BOB_MID_F` |
| `BOB_MOVE_COOLDOWN` | macro | `progs/src/bob.c:27` | `#define BOB_MOVE_COOLDOWN` |
| `BOB_NEAR_F` | macro | `progs/src/bob.c:30` | `#define BOB_NEAR_F` |
| `BOB_SPR_COUNT` | macro | `progs/src/bob.c:26` | `#define BOB_SPR_COUNT` |
| `BOB_SPR_MARIO` | macro | `progs/src/bob.c:14` | `#define BOB_SPR_MARIO` |
| `BOB_STAR_BASE` | macro | `progs/src/bob.c:24` | `#define BOB_STAR_BASE` |
| `BOB_STAR_TIERS` | macro | `progs/src/bob.c:25` | `#define BOB_STAR_TIERS` |
| `bob_action` | function | `progs/src/bob.c:176` | `void bob_action(void)` |
| `bob_cell_x` | function | `progs/src/bob.c:54` | `int bob_cell_x(int cell)` |
| `bob_cell_z` | function | `progs/src/bob.c:58` | `int bob_cell_z(int cell)` |
| `bob_draw_entities` | function | `progs/src/bob.c:237` | `void bob_draw_entities(void)` |
| `bob_heading_ok` | function | `progs/src/bob.c:80` | `int bob_heading_ok(int h, int cell, int target)` |
| `bob_hud` | function | `progs/src/bob.c:353` | `void bob_hud(void)` |
| `bob_pickups` | function | `progs/src/bob.c:91` | `void bob_pickups(void)` |
| `bob_project` | function | `progs/src/bob.c:209` | `void bob_project(int ex, int ez, int ey, int *sx, int *sy, int *sf)` |
| `bob_reset` | function | `progs/src/bob.c:128` | `void bob_reset(void)` |
| `bob_selftest` | function | `progs/src/bob.c:412` | `int bob_selftest(void)` |
| `bob_set_msg` | function | `progs/src/bob.c:70` | `void bob_set_msg(int id, int t)` |
| `bob_step_move` | function | `progs/src/bob.c:154` | `void bob_step_move(int dir)` |
| `bob_tier` | function | `progs/src/bob.c:231` | `int bob_tier(int f)` |
| `bob_visible` | function | `progs/src/bob.c:75` | `int bob_visible(int from, int to)` |
| `bob_world_x` | function | `progs/src/bob.c:62` | `int bob_world_x(int cell)` |
| `bob_world_z` | function | `progs/src/bob.c:66` | `int bob_world_z(int cell)` |
| `main` | function | `progs/src/bob.c:449` | `int main(int argc, char **argv)` |
| `BOB_CELL` | macro | `progs/src/bobmap.h:5` | `#define BOB_CELL` |
| `BOB_CELLS` | macro | `progs/src/bobmap.h:3` | `#define BOB_CELLS` |
| `BOB_CHOMP_CELL` | macro | `progs/src/bobmap.h:9` | `#define BOB_CHOMP_CELL` |
| `BOB_CHOMP_WORK1` | macro | `progs/src/bobmap.h:10` | `#define BOB_CHOMP_WORK1` |
| `BOB_CHOMP_WORK2` | macro | `progs/src/bobmap.h:11` | `#define BOB_CHOMP_WORK2` |
| `BOB_COINS` | macro | `progs/src/bobmap.h:13` | `#define BOB_COINS` |
| `BOB_COIN_STAR_CELL` | macro | `progs/src/bobmap.h:12` | `#define BOB_COIN_STAR_CELL` |
| `BOB_KING_CELL` | macro | `progs/src/bobmap.h:8` | `#define BOB_KING_CELL` |
| `BOB_N` | macro | `progs/src/bobmap.h:2` | `#define BOB_N` |
| `BOB_START_CELL` | macro | `progs/src/bobmap.h:6` | `#define BOB_START_CELL` |
| `BOB_START_HEADING` | macro | `progs/src/bobmap.h:7` | `#define BOB_START_HEADING` |
| `BOB_VIEWS` | macro | `progs/src/bobmap.h:4` | `#define BOB_VIEWS` |
| `BOB_VIS_STRIDE` | macro | `progs/src/bobmap.h:17` | `#define BOB_VIS_STRIDE` |
| `DIR_MODE` | macro | `progs/src/bsdsec.c:35` | `#define DIR_MODE` |
| `EXIT_RAN` | macro | `progs/src/bsdsec.c:36` | `#define EXIT_RAN` |
| `FILE_IN` | macro | `progs/src/bsdsec.c:29` | `#define FILE_IN` |
| `FILE_LIKE` | macro | `progs/src/bsdsec.c:31` | `#define FILE_LIKE` |
| `FILE_MODE` | macro | `progs/src/bsdsec.c:34` | `#define FILE_MODE` |
| `FILE_NEW` | macro | `progs/src/bsdsec.c:30` | `#define FILE_NEW` |
| `PAGE` | macro | `progs/src/bsdsec.c:33` | `#define PAGE` |
| `SELF` | macro | `progs/src/bsdsec.c:28` | `#define SELF` |
| `UNCLASSIFIED_CALL` | macro | `progs/src/bsdsec.c:32` | `#define UNCLASSIFIED_CALL` |
| `_GNU_SOURCE` | macro | `progs/src/bsdsec.c:12` | `#define _GNU_SOURCE` |
| `bad_word` | function | `progs/src/bsdsec.c:107` | `static int bad_word(void)` |
| `check` | function | `progs/src/bsdsec.c:234` | `static void check(unsigned i)` |
| `code_without_prot_exec` | function | `progs/src/bsdsec.c:85` | `static int code_without_prot_exec(void)` |
| `create_without_cpath` | function | `progs/src/bsdsec.c:69` | `static int create_without_cpath(void)` |
| `error_promise` | function | `progs/src/bsdsec.c:95` | `static int error_promise(void)` |
| `exec_free` | function | `progs/src/bsdsec.c:137` | `static int exec_free(void)` |
| `exec_restricted` | function | `progs/src/bsdsec.c:133` | `static int exec_restricted(void)` |
| `fork_inherits` | function | `progs/src/bsdsec.c:141` | `static int fork_inherits(void)` |
| `fork_without_proc` | function | `progs/src/bsdsec.c:81` | `static int fork_without_proc(void)` |
| `main` | function | `progs/src/bsdsec.c:258` | `int main(int argc, char **argv)` |
| `never_widens` | function | `progs/src/bsdsec.c:100` | `static int never_widens(void)` |
| `only_stdio_runs` | function | `progs/src/bsdsec.c:47` | `static int only_stdio_runs(void)` |
| `open_without_rpath` | function | `progs/src/bsdsec.c:57` | `static int open_without_rpath(void)` |
| `opens` | function | `progs/src/bsdsec.c:40` | `static int opens(const char *path, int flags)` |
| `pledge_closes_unveil` | function | `progs/src/bsdsec.c:196` | `static int pledge_closes_unveil(void)` |
| `read_with_rpath` | function | `progs/src/bsdsec.c:61` | `static int read_with_rpath(void)` |
| `run_self` | function | `progs/src/bsdsec.c:126` | `static int run_self(const char *mode)` |
| `socket_with_inet` | function | `progs/src/bsdsec.c:77` | `static int socket_with_inet(void)` |
| `socket_without_inet` | function | `progs/src/bsdsec.c:73` | `static int socket_without_inet(void)` |
| `thread_opens` | function | `progs/src/bsdsec.c:112` | `static void *thread_opens(void *unused)` |
| `threads_share` | function | `progs/src/bsdsec.c:118` | `static int threads_share(void)` |
| `unknown_call` | function | `progs/src/bsdsec.c:91` | `static int unknown_call(void)` |
| `unveil_exec` | function | `progs/src/bsdsec.c:184` | `static int unveil_exec(void)` |
| `unveil_hides` | function | `progs/src/bsdsec.c:151` | `static int unveil_hides(void)` |
| `unveil_limits` | function | `progs/src/bsdsec.c:162` | `static int unveil_limits(void)` |
| `unveil_longest` | function | `progs/src/bsdsec.c:171` | `static int unveil_longest(void)` |
| `unveil_shrinks` | function | `progs/src/bsdsec.c:177` | `static int unveil_shrinks(void)` |
| `unveil_stays_closed` | function | `progs/src/bsdsec.c:191` | `static int unveil_stays_closed(void)` |
| `write_file` | function | `progs/src/bsdsec.c:252` | `static int write_file(const char *path)` |
| `write_without_wpath` | function | `progs/src/bsdsec.c:65` | `static int write_without_wpath(void)` |
| `bn_exit` | function | `progs/src/burn.c:31` | `static void bn_exit(long code)` |
| `bn_fail` | function | `progs/src/burn.c:54` | `static void bn_fail(void)` |
| `bn_mmap` | function | `progs/src/burn.c:14` | `static long bn_mmap(unsigned long len)` |
| `bn_report` | function | `progs/src/burn.c:38` | `static void bn_report(unsigned long v)` |
| `bn_sc` | function | `progs/src/burn.c:6` | `static long bn_sc(long n, long a1, long a2, long a3)` |
| `bn_write` | function | `progs/src/burn.c:27` | `static void bn_write(const char *s, unsigned long len)` |
| `lmain` | function | `progs/src/burn.c:59` | `int lmain(void)` |
| `BX3D_H` | macro | `progs/src/bx3d.h:28` | `#define BX3D_H` |
| `BX_ATTR_ALT` | macro | `progs/src/bx3d.h:42` | `#define BX_ATTR_ALT` |
| `BX_ATTR_REV` | macro | `progs/src/bx3d.h:41` | `#define BX_ATTR_REV` |
| `BX_CELLS` | macro | `progs/src/bx3d.h:34` | `#define BX_CELLS` |
| `BX_CH` | macro | `progs/src/bx3d.h:33` | `#define BX_CH` |
| `BX_CW` | macro | `progs/src/bx3d.h:32` | `#define BX_CW` |
| `BX_GLYPHS` | macro | `progs/src/bx3d.h:36` | `#define BX_GLYPHS` |
| `BX_GLYPH_BYTES` | macro | `progs/src/bx3d.h:37` | `#define BX_GLYPH_BYTES` |
| `BX_H` | macro | `progs/src/bx3d.h:31` | `#define BX_H` |
| `BX_HDR_BYTES` | macro | `progs/src/bx3d.h:40` | `#define BX_HDR_BYTES` |
| `BX_KEY_1` | macro | `progs/src/bx3d.h:60` | `#define BX_KEY_1` |
| `BX_KEY_2` | macro | `progs/src/bx3d.h:61` | `#define BX_KEY_2` |
| `BX_KEY_3` | macro | `progs/src/bx3d.h:62` | `#define BX_KEY_3` |
| `BX_KEY_4` | macro | `progs/src/bx3d.h:63` | `#define BX_KEY_4` |
| `BX_KEY_5` | macro | `progs/src/bx3d.h:64` | `#define BX_KEY_5` |
| `BX_KEY_A` | macro | `progs/src/bx3d.h:47` | `#define BX_KEY_A` |
| `BX_KEY_D` | macro | `progs/src/bx3d.h:49` | `#define BX_KEY_D` |
| `BX_KEY_DOWN` | macro | `progs/src/bx3d.h:57` | `#define BX_KEY_DOWN` |
| `BX_KEY_E` | macro | `progs/src/bx3d.h:51` | `#define BX_KEY_E` |
| `BX_KEY_ENTER` | macro | `progs/src/bx3d.h:55` | `#define BX_KEY_ENTER` |
| `BX_KEY_ESC` | macro | `progs/src/bx3d.h:45` | `#define BX_KEY_ESC` |
| `BX_KEY_F` | macro | `progs/src/bx3d.h:53` | `#define BX_KEY_F` |
| `BX_KEY_LEFT` | macro | `progs/src/bx3d.h:58` | `#define BX_KEY_LEFT` |
| `BX_KEY_Q` | macro | `progs/src/bx3d.h:50` | `#define BX_KEY_Q` |
| `BX_KEY_R` | macro | `progs/src/bx3d.h:52` | `#define BX_KEY_R` |
| `BX_KEY_RIGHT` | macro | `progs/src/bx3d.h:59` | `#define BX_KEY_RIGHT` |
| `BX_KEY_S` | macro | `progs/src/bx3d.h:48` | `#define BX_KEY_S` |
| `BX_KEY_SPACE` | macro | `progs/src/bx3d.h:54` | `#define BX_KEY_SPACE` |
| `BX_KEY_UP` | macro | `progs/src/bx3d.h:56` | `#define BX_KEY_UP` |
| `BX_KEY_W` | macro | `progs/src/bx3d.h:46` | `#define BX_KEY_W` |
| `BX_LIB_BYTES` | macro | `progs/src/bx3d.h:38` | `#define BX_LIB_BYTES` |
| `BX_PAL_BYTES` | macro | `progs/src/bx3d.h:39` | `#define BX_PAL_BYTES` |
| `BX_TRANSPARENT` | macro | `progs/src/bx3d.h:43` | `#define BX_TRANSPARENT` |
| `BX_VIEW_BYTES` | macro | `progs/src/bx3d.h:35` | `#define BX_VIEW_BYTES` |
| `BX_W` | macro | `progs/src/bx3d.h:30` | `#define BX_W` |
| `attribute` | function | `progs/src/bx3d.h:5` | `* shared glyph code plus one attribute (ink colour, inverted bit, glyph * page). A view is a 40x25 cell map, so...` |
| `bx_clear` | function | `progs/src/bx3d.h:340` | `void bx_clear(int col)` |
| `bx_down` | function | `progs/src/bx3d.h:324` | `int bx_down(long code)` |
| `bx_drain_keys` | function | `progs/src/bx3d.h:278` | `void bx_drain_keys(void)` |
| `bx_draw_sprite` | function | `progs/src/bx3d.h:451` | `void bx_draw_sprite(int id, int dx, int dy)` |
| `bx_fill` | function | `progs/src/bx3d.h:344` | `void bx_fill(int x0, int y0, int w, int h, int col)` |
| `bx_flush_hits` | function | `progs/src/bx3d.h:335` | `void bx_flush_hits(void)` |
| `bx_framebuffer` | function | `progs/src/bx3d.h:214` | `unsigned char *bx_framebuffer(void)` |
| `bx_gfx_blit` | function | `progs/src/bx3d.h:74` | `long bx_gfx_blit(unsigned char *fb);` |
| `bx_gfx_palette` | function | `progs/src/bx3d.h:73` | `long bx_gfx_palette(unsigned char *pal);` |
| `bx_gfx_present` | function | `progs/src/bx3d.h:71` | `long bx_gfx_present(void);` |
| `bx_gfx_title` | function | `progs/src/bx3d.h:75` | `long bx_gfx_title(char *t);` |
| `bx_gfx_zoom` | function | `progs/src/bx3d.h:72` | `long bx_gfx_zoom(long v);` |
| `bx_hit` | function | `progs/src/bx3d.h:329` | `int bx_hit(long code)` |
| `bx_init` | function | `progs/src/bx3d.h:131` | `int bx_init(char *path)` |
| `bx_kbd_raw` | function | `progs/src/bx3d.h:67` | `long bx_kbd_raw(long on);` |
| `bx_libs` | function | `progs/src/bx3d.h:211` | `int bx_libs(void)` |
| `bx_meta` | function | `progs/src/bx3d.h:216` | `unsigned char *bx_meta(void)` |
| `bx_now` | function | `progs/src/bx3d.h:275` | `long bx_now(void)` |
| `bx_palette` | function | `progs/src/bx3d.h:215` | `unsigned char *bx_palette(void)` |
| `bx_parse_int` | function | `progs/src/bx3d.h:500` | `int bx_parse_int(char *s)` |
| `bx_pcspk_init` | function | `progs/src/bx3d.h:76` | `long bx_pcspk_init(void);` |
| `bx_pcspk_tone` | function | `progs/src/bx3d.h:77` | `long bx_pcspk_tone(long f);` |
| `bx_pcspk_vol` | function | `progs/src/bx3d.h:78` | `long bx_pcspk_vol(long v);` |
| `bx_poll` | function | `progs/src/bx3d.h:287` | `void bx_poll(void)` |
| `bx_present` | function | `progs/src/bx3d.h:270` | `void bx_present(void)` |
| `bx_quit` | function | `progs/src/bx3d.h:265` | `int bx_quit(void)` |
| `bx_rd16` | function | `progs/src/bx3d.h:127` | `int bx_rd16(unsigned char *p)` |
| `bx_rd32` | function | `progs/src/bx3d.h:122` | `unsigned int bx_rd32(unsigned char *p)` |
| `bx_render_view` | function | `progs/src/bx3d.h:357` | `void bx_render_view(int view)` |
| `bx_sfx` | function | `progs/src/bx3d.h:249` | `void bx_sfx(long freq, long ms)` |
| `bx_sfx_active` | function | `progs/src/bx3d.h:263` | `int bx_sfx_active(void)` |
| `bx_sfx_poll` | function | `progs/src/bx3d.h:258` | `void bx_sfx_poll(void)` |
| `bx_sfx_stop` | function | `progs/src/bx3d.h:244` | `void bx_sfx_stop(void)` |
| `bx_sprite_pixels` | function | `progs/src/bx3d.h:427` | `unsigned char *bx_sprite_pixels(int id, int *pw, int *ph)` |
| `bx_sprites` | function | `progs/src/bx3d.h:213` | `int bx_sprites(void)` |
| `bx_start` | function | `progs/src/bx3d.h:221` | `void bx_start(char *title)` |
| `bx_stop` | function | `progs/src/bx3d.h:238` | `void bx_stop(void)` |
| `bx_text` | function | `progs/src/bx3d.h:469` | `void bx_text(int x, int y, char *s, int col)` |
| `bx_text_centered` | function | `progs/src/bx3d.h:493` | `void bx_text_centered(int y, char *s, int col)` |
| `bx_time` | function | `progs/src/bx3d.h:68` | `long bx_time(void);` |
| `bx_vga_mode` | function | `progs/src/bx3d.h:70` | `long bx_vga_mode(long on);` |
| `bx_views` | function | `progs/src/bx3d.h:210` | `int bx_views(void)` |
| `bx_views_per_lib` | function | `progs/src/bx3d.h:212` | `int bx_views_per_lib(void)` |
| `bx_wait` | function | `progs/src/bx3d.h:69` | `long bx_wait(long deadline_ms);` |
| `bx_wait_until` | function | `progs/src/bx3d.h:276` | `long bx_wait_until(long deadline_ms)` |
| `fclose` | function | `progs/src/bx3d.h:81` | `int fclose();` |
| `fopen` | function | `progs/src/bx3d.h:80` | `void *fopen();` |
| `fread` | function | `progs/src/bx3d.h:82` | `int fread();` |
| `free` | function | `progs/src/bx3d.h:87` | `void free();` |
| `fseek` | function | `progs/src/bx3d.h:83` | `int fseek();` |
| `ftell` | function | `progs/src/bx3d.h:84` | `long ftell();` |
| `malloc` | function | `progs/src/bx3d.h:86` | `void *malloc();` |
| `memcmp` | function | `progs/src/bx3d.h:90` | `int memcmp();` |
| `memcpy` | function | `progs/src/bx3d.h:88` | `void *memcpy();` |
| `memset` | function | `progs/src/bx3d.h:89` | `void *memset();` |
| `rewind` | function | `progs/src/bx3d.h:85` | `void rewind();` |
| `main` | function | `progs/src/bx3d_probe.c:3` | `int main(int argc, char **argv)` |
| `EX_CELL` | macro | `progs/src/bxexplore.c:14` | `#define EX_CELL` |
| `EX_EYE` | macro | `progs/src/bxexplore.c:13` | `#define EX_EYE` |
| `EX_FOCAL` | macro | `progs/src/bxexplore.c:11` | `#define EX_FOCAL` |
| `EX_FRAME_MS` | macro | `progs/src/bxexplore.c:20` | `#define EX_FRAME_MS` |
| `EX_HORIZON` | macro | `progs/src/bxexplore.c:12` | `#define EX_HORIZON` |
| `EX_MAX` | macro | `progs/src/bxexplore.c:15` | `#define EX_MAX` |
| `EX_MOVE_CD` | macro | `progs/src/bxexplore.c:19` | `#define EX_MOVE_CD` |
| `EX_SLOTS` | macro | `progs/src/bxexplore.c:16` | `#define EX_SLOTS` |
| `EX_SPR_COIN` | macro | `progs/src/bxexplore.c:17` | `#define EX_SPR_COIN` |
| `EX_SPR_STAR` | macro | `progs/src/bxexplore.c:18` | `#define EX_SPR_STAR` |
| `ex_blocked` | function | `progs/src/bxexplore.c:155` | `int ex_blocked(int cell)` |
| `ex_draw_sprites` | function | `progs/src/bxexplore.c:97` | `void ex_draw_sprites(void)` |
| `ex_hud` | function | `progs/src/bxexplore.c:37` | `void ex_hud(void)` |
| `ex_parse_args` | function | `progs/src/bxexplore.c:196` | `int ex_parse_args(int argc, char **argv)` |

Next: [SYMBOLS_p30.md](SYMBOLS_p30.md)

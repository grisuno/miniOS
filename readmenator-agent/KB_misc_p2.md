# Subsystem: misc (page 2 of 3)
Previous: [KB_misc.md](KB_misc.md)

## progs/paint/paint.c
- Doc: Docstring: MiniOS paint program (Nuklear ring-3 app, MiniFS: paint/paint.elf).
- Layer: utility
- Language: c
- Symbols:
  - `paint_clamp` (function, line 93) `static int paint_clamp(int v, int lo, int hi)`
  - `paint_plot` (function, line 100) `static int paint_plot(unsigned char *buf, int w, int h, int x, int y,
                      unsig...`
  - `paint_dab` (function, line 109) `static void paint_dab(unsigned char *buf, int w, int h, int x, int y,
                      unsig...`
  - `paint_line` (function, line 120) `static int paint_line(unsigned char *buf, int w, int h, int x0, int y0,
                      int...`
  - `paint_rect_fill` (function, line 145) `static int paint_rect_fill(unsigned char *buf, int w, int h, int x0, int y0,
                    ...`
  - `paint_circle_fill` (function, line 162) `static int paint_circle_fill(unsigned char *buf, int w, int h, int cx,
                          ...`
  - `paint_flood` (function, line 180) `static int paint_flood(unsigned char *buf, int w, int h, int x, int y,
                       uns...`
  - `paint_nearest` (function, line 224) `static int paint_nearest(const unsigned char *pal, unsigned r, unsigned g,
                      ...`
  - `paint_pal` (function, line 241) `static const unsigned char *paint_pal(void)`
  - `paint_path_ok` (function, line 252) `static int paint_path_ok(const char *p)`
  - `paint_crc_init` (function, line 273) `static void paint_crc_init(void)`
  - `paint_crc_update` (function, line 286) `static unsigned long paint_crc_update(unsigned long c,
                                      cons...`
  - `paint_adler` (function, line 297) `static unsigned long paint_adler(const unsigned char *p, unsigned long n)`
  - `paint_put_u32` (function, line 309) `static int paint_put_u32(unsigned char *dst, unsigned long cap,
                         unsigned...`
  - `paint_put_bytes` (function, line 321) `static int paint_put_bytes(unsigned char *dst, unsigned long cap,
                           unsi...`
  - `paint_png_encode` (function, line 334) `static long paint_png_encode(unsigned char *dst, unsigned long cap,
                             ...`
  - `paint_load_file` (function, line 462) `static int paint_load_file(const char *path)`
  - `paint_save_file` (function, line 515) `static int paint_save_file(const char *path)`
  - `paint_blit` (function, line 550) `static void paint_blit(int ox, int oy)`
  - `paint_ink` (function, line 571) `static unsigned char paint_ink(void)`
  - `paint_handle_input` (function, line 578) `static void paint_handle_input(struct nk_context *ctx)`
  - `paint_ui_build` (function, line 637) `static void paint_ui_build(struct nk_context *ctx)`
  - `paint_pattern_present` (function, line 721) `static int paint_pattern_present(int fw, int fh, int fp, int *ox, int *oy)`
  - `paint_selftest` (function, line 756) `static int paint_selftest(void)`
  - `paint_gui_run` (function, line 943) `static void paint_gui_run(void)`
  - `main` (function, line 993) `int main(int argc, char **argv)`
  - `STB_IMAGE_IMPLEMENTATION` (macro, line 27) `#define STB_IMAGE_IMPLEMENTATION`
  - `STBI_ONLY_PNG` (macro, line 28) `#define STBI_ONLY_PNG`
  - `STBI_NO_STDIO` (macro, line 29) `#define STBI_NO_STDIO`
  - `PAINT_W` (macro, line 33) `#define PAINT_W`
  - `PAINT_H` (macro, line 34) `#define PAINT_H`
  - `PAINT_N` (macro, line 35) `#define PAINT_N`
  - `PAINT_PATH_MAX` (macro, line 36) `#define PAINT_PATH_MAX`
  - `PAINT_FILE_MAX` (macro, line 37) `#define PAINT_FILE_MAX`
  - `PAINT_STATUS_MAX` (macro, line 38) `#define PAINT_STATUS_MAX`
  - `PAINT_UI_MEMORY` (macro, line 39) `#define PAINT_UI_MEMORY`
  - `PAINT_PNG_MAX` (macro, line 40) `#define PAINT_PNG_MAX`
  - `PAINT_PNG_MAX_DIM` (macro, line 41) `#define PAINT_PNG_MAX_DIM`
  - `PAINT_TITLE` (macro, line 42) `#define PAINT_TITLE`
  - `PAINT_DEFAULT_PATH` (macro, line 43) `#define PAINT_DEFAULT_PATH`
  - `PAINT_PANEL_TITLE` (macro, line 44) `#define PAINT_PANEL_TITLE`
  - `PAINT_FILE_BTN_W` (macro, line 45) `#define PAINT_FILE_BTN_W`
  - `PAINT_FRAME_MS` (macro, line 46) `#define PAINT_FRAME_MS`
  - `PAINT_FRAME_ATTEMPTS` (macro, line 47) `#define PAINT_FRAME_ATTEMPTS`
  - `PAINT_NCOLORS` (macro, line 48) `#define PAINT_NCOLORS`
  - `PAINT_NSIZES` (macro, line 49) `#define PAINT_NSIZES`
  - `PAINT_NTOOLS` (macro, line 50) `#define PAINT_NTOOLS`
  - `PAINT_TOOL_BRUSH` (macro, line 53) `#define PAINT_TOOL_BRUSH`
  - `PAINT_TOOL_LINE` (macro, line 54) `#define PAINT_TOOL_LINE`
  - `PAINT_TOOL_RECT` (macro, line 55) `#define PAINT_TOOL_RECT`
  - `PAINT_TOOL_CIRCLE` (macro, line 56) `#define PAINT_TOOL_CIRCLE`
  - `PAINT_TOOL_FILL` (macro, line 57) `#define PAINT_TOOL_FILL`
  - `PAINT_TOOL_ERASER` (macro, line 58) `#define PAINT_TOOL_ERASER`
- Depends on: `arch/arm64/libc/stdio.h`, `arch/arm64/libc/stdlib.h`, `arch/arm64/libc/string.h`, `progs/minios_abi.h`, `progs/nuklear/nuklear_minios.h`, `progs/nuklear/nuklear_theme.h`

## progs/piano/piano.c
- Doc: — a Nuklear piano that plays FM sound through the SB16 driver.
- Layer: utility
- Language: c
- Symbols:
  - `sys_pcm_open` (function, line 93) `static long sys_pcm_open(long flags)`
  - `sys_pcm_write` (function, line 98) `static long sys_pcm_write(const void *buf, long len)`
  - `sys_pcm_close` (function, line 101) `static void sys_pcm_close(void)`
  - `sys_yield` (function, line 104) `static void sys_yield(void)`
  - `sys_present_idx` (function, line 112) `static long sys_present_idx(int *origin)`
  - `o3_op` (function, line 127) `static int o3_op(int ch, int is_car)`
  - `o3_opreg` (function, line 131) `static void o3_opreg(int ch, int is_car, int regbase, int val)`
  - `o3_chreg` (function, line 135) `static void o3_chreg(int ch, int regbase, int val)`
  - `o3_note` (function, line 173) `static void o3_note(int ch, int midi, int on)`
  - `midi_to_key` (function, line 211) `static int midi_to_key(int midi)`
  - `clamp_midi` (function, line 234) `static int clamp_midi(int m)`
  - `pedal_set` (function, line 241) `static void pedal_set(int on)`
  - `voice_alloc` (function, line 255) `static int voice_alloc(void)`
  - `note_off_key` (function, line 268) `static void note_off_key(int key)`
  - `note_on_key` (function, line 281) `static void note_on_key(int key, int midi, int vel)`
  - `kbd_semitone` (function, line 298) `static int kbd_semitone(int code)`
  - `kbd_all_off` (function, line 333) `static void kbd_all_off(void)`
  - `note_on_sc` (function, line 339) `static void note_on_sc(int code, int vel)`
  - `note_off_sc` (function, line 353) `static void note_off_sc(int code)`
  - `piano_scancode` (function, line 369) `static void piano_scancode(int code, int make, int e0, void *ud)`
  - `fx_configure` (function, line 421) `static void fx_configure(int delay_ms, int tremolo_pct, int clip, int vol)`
  - `fx_process` (function, line 440) `static float fx_process(float x)`
  - `sb_flush` (function, line 469) `static void sb_flush(void)`
  - `render_audio` (function, line 484) `static void render_audio(long ms)`
  - `key_rect` (function, line 511) `static void key_rect(int key, int *x, int *y, int *w, int *h)`
  - `hit_key` (function, line 518) `static int hit_key(int mx, int my)`
  - `hit_velocity` (function, line 535) `static int hit_velocity(int key, int my)`
  - `ctrl_hit` (function, line 563) `static int ctrl_hit(int id, int mx, int my)`
  - `ctrl_active` (function, line 567) `static int ctrl_active(int id)`
  - `ctrl_press` (function, line 577) `static void ctrl_press(int id)`
  - `ui_run` (function, line 594) `static void ui_run(int bench_ms)`
  - `rate` (function, line 818) `* wait below caps the frame rate (bench mode skips it so the
         * benchmark still measures ...`
  - `run_selftest` (function, line 836) `static int run_selftest(void)`
  - `run_pcm2_probe` (function, line 1015) `static int run_pcm2_probe(void)`
  - `main` (function, line 1042) `int main(int argc, char **argv)`
  - `UI_MEMORY` (macro, line 54) `#define UI_MEMORY`
  - `SYS_PCM2_OPEN` (macro, line 57) `#define SYS_PCM2_OPEN`
  - `SYS_PCM2_WRITE` (macro, line 58) `#define SYS_PCM2_WRITE`
  - `SYS_PCM2_CLOSE` (macro, line 59) `#define SYS_PCM2_CLOSE`
  - `RATE` (macro, line 61) `#define RATE`
  - `PCM_FRAG` (macro, line 62) `#define PCM_FRAG`
  - `PCM_BUF` (macro, line 63) `#define PCM_BUF`
  - `MAX_AUDIO_MS` (macro, line 76) `#define MAX_AUDIO_MS`
  - `PIANO_FRAME_MS` (macro, line 84) `#define PIANO_FRAME_MS`
  - `PIANO_FRAME_PERIOD` (macro, line 91) `#define PIANO_FRAME_PERIOD`
  - `KEY_W` (macro, line 190) `#define KEY_W`
  - `KEY_H` (macro, line 191) `#define KEY_H`
  - `BK_W` (macro, line 192) `#define BK_W`
  - `BK_H` (macro, line 193) `#define BK_H`
  - `KEY_Y` (macro, line 194) `#define KEY_Y`
  - `PIANO_BASE_MIDI` (macro, line 195) `#define PIANO_BASE_MIDI`
  - `PIANO_OCTAVES` (macro, line 196) `#define PIANO_OCTAVES`
  - `NKEYS` (macro, line 209) `#define NKEYS`
  - `MAX_VOICES` (macro, line 221) `#define MAX_VOICES`
  - `KBD_NO_NOTE` (macro, line 297) `#define KBD_NO_NOTE`
  - `FX_DELAY_CAP` (macro, line 407) `#define FX_DELAY_CAP`
  - `FX_DELAY_MAX_MS` (macro, line 408) `#define FX_DELAY_MAX_MS`
  - `FX_FEEDBACK` (macro, line 409) `#define FX_FEEDBACK`
  - `FX_WET` (macro, line 410) `#define FX_WET`
  - `FX_TREM_FREQ` (macro, line 411) `#define FX_TREM_FREQ`
  - `CTRL_Y` (macro, line 545) `#define CTRL_Y`
  - `CTRL_H` (macro, line 546) `#define CTRL_H`
  - `BTN_W` (macro, line 547) `#define BTN_W`
  - `BTN_GAP` (macro, line 548) `#define BTN_GAP`
  - `NCTRLS` (macro, line 561) `#define NCTRLS`
- Depends on: `arch/arm64/libc/stdio.h`, `arch/arm64/libc/stdlib.h`, `arch/arm64/libc/string.h`, `progs/minios_abi.h`, `progs/nuklear/nuklear_minios.h`, `progs/nuklear/nuklear_theme.h`, `progs/src/opl3.c`

## progs/pokemon/minios_stubs/SDL.h
- Doc: stub for MiniOS cross-compilation
- Layer: testing
- Language: h
- Symbols:
  - `Uint64` (type_alias, line 5) `typedef uint64_t Uint64;`
  - `Uint32` (type_alias, line 6) `typedef uint32_t Uint32;`
  - `Sint32` (type_alias, line 7) `typedef int32_t Sint32;`
  - `Sint16` (type_alias, line 8) `typedef int16_t Sint16;`
  - `Uint8` (type_alias, line 9) `typedef uint8_t Uint8;`
  - `SDL_GetPerformanceCounter` (function, line 11) `static inline Uint64 SDL_GetPerformanceCounter(void)`
  - `SDL_GetPerformanceFrequency` (function, line 12) `static inline Uint64 SDL_GetPerformanceFrequency(void)`
  - `SDL_GetTicks` (function, line 13) `static inline Uint32 SDL_GetTicks(void)`
  - `SDL_Delay` (function, line 14) `static inline void SDL_Delay(Uint32 ms)`
  - `SDL_H_STUB_MINIOS` (macro, line 3) `#define SDL_H_STUB_MINIOS`
- Imported by: `progs/doomgeneric/doomgeneric_sdl.c`, `progs/doomgeneric/i_cdmus.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_system.c`

## progs/settings/settings.c
- Doc: Docstring: MiniOS Settings (Nuklear ring-3 app, MiniFS: bin/settings).
- Layer: infrastructure
- Language: c
- Symbols:
  - `row_t` (struct, line 47)
  - `add_choice` (function, line 65) `static void add_choice(row_t *r, const char *s, size_t n)`
  - `load_names` (function, line 73) `static void load_names(row_t *r)`
  - `load_row` (function, line 88) `static int load_row(int id, row_t *r)`
  - `load_all` (function, line 124) `static void load_all(void)`
  - `apply` (function, line 139) `static long apply(int id, const char *value)`
  - `use_theme` (function, line 154) `static void use_theme(struct nk_context *ctx)`
  - `draw_row` (function, line 160) `static void draw_row(struct nk_context *ctx, int id)`
  - `about_line` (function, line 188) `static void about_line(struct nk_context *ctx, const char *name, const char *value)`
  - `draw_about` (function, line 195) `static void draw_about(struct nk_context *ctx)`
  - `draw_window` (function, line 225) `static void draw_window(struct nk_context *ctx)`
  - `selftest` (function, line 256) `static int selftest(void)`
  - `main` (function, line 274) `int main(int argc, char **argv)`
  - `APP_TITLE` (macro, line 23) `#define APP_TITLE`
  - `APP_UI_MEMORY` (macro, line 24) `#define APP_UI_MEMORY`
  - `APP_FRAME_US` (macro, line 25) `#define APP_FRAME_US`
  - `ROWS_MAX` (macro, line 26) `#define ROWS_MAX`
  - `ROW_TEXT_MAX` (macro, line 27) `#define ROW_TEXT_MAX`
  - `FIELDS` (macro, line 28) `#define FIELDS`
  - `SECTIONS_MAX` (macro, line 29) `#define SECTIONS_MAX`
  - `CHOICES_MAX` (macro, line 30) `#define CHOICES_MAX`
  - `CHOICE_LEN` (macro, line 31) `#define CHOICE_LEN`
  - `DIR_LIST_CAP` (macro, line 32) `#define DIR_LIST_CAP`
  - `SIDEBAR_RATIO` (macro, line 33) `#define SIDEBAR_RATIO`
  - `LINE_H` (macro, line 34) `#define LINE_H`
  - `COMBO_H` (macro, line 35) `#define COMBO_H`
  - `STATUS_MAX` (macro, line 36) `#define STATUS_MAX`
  - `ABOUT_NAME` (macro, line 37) `#define ABOUT_NAME`
  - `THEME_KEY` (macro, line 38) `#define THEME_KEY`
  - `THEME_ACTIVE` (macro, line 39) `#define THEME_ACTIVE`
  - `KIND_BOOL` (macro, line 40) `#define KIND_BOOL`
  - `KIND_ENUM` (macro, line 41) `#define KIND_ENUM`
  - `KIND_INT` (macro, line 42) `#define KIND_INT`
  - `KIND_NAME` (macro, line 43) `#define KIND_NAME`
  - `KIB` (macro, line 44) `#define KIB`
  - `BLOCKS_PER_MIB` (macro, line 45) `#define BLOCKS_PER_MIB`
- Depends on: `arch/arm64/libc/stdio.h`, `arch/arm64/libc/stdlib.h`, `arch/arm64/libc/string.h`, `progs/minios_abi.h`, `progs/minios_call.h`, `progs/nuklear/nuklear_minios.h`, `progs/nuklear/nuklear_theme.h`

## progs/topogpt3/topogpt3.c
- Doc: FILE: topogpt3 -p "prompt" [-n N] [-t T]   Headless mode topogpt3 -i...
- Layer: utility
- Language: c
- Symbols:
  - `FILE` (struct, line 24)
  - `LayerWeights` (struct, line 176)
  - `ModelWeights` (struct, line 224)
  - `tg_exp` (function, line 114) `static float tg_exp(float x)`
  - `tg_tanh` (function, line 128) `static float tg_tanh(float x)`
  - `tg_sin` (function, line 135) `static float tg_sin(float x)`
  - `tg_cos` (function, line 144) `static float tg_cos(float x)`
  - `tg_fabs` (function, line 148) `static float tg_fabs(float x)`
  - `tg_log` (function, line 152) `static float tg_log(float x)`
  - `tg_fmax` (function, line 164) `static float tg_fmax(float a, float b)`
  - `tg_fmin` (function, line 168) `static float tg_fmin(float a, float b)`
  - `load_vocab` (function, line 255) `static void load_vocab(const char *path)`
  - `build_torus_graph` (function, line 296) `static void build_torus_graph(void)`
  - `precompute_rope` (function, line 327) `static void precompute_rope(void)`
  - `matvec` (function, line 359) `static void matvec(const float *W, const float *x, float *y, int rows, int cols)`
  - `matvec_bias` (function, line 370) `static void matvec_bias(const float *W, const float *b, const float *x, float *y,
               ...`
  - `rmsnorm` (function, line 382) `static void rmsnorm(const float *x, const float *w, float *y, int d)`
  - `softmax` (function, line 391) `static void softmax(float *x, int n)`
  - `gelu` (function, line 400) `static void gelu(float *x, int n)`
  - `silu` (function, line 410) `static void silu(float *x, int n)`
  - `swiglu` (function, line 418) `static void swiglu(const float *gate_w, const float *up_w, const float *down_w,
                 ...`
  - `quat_normalize` (function, line 435) `static void quat_normalize(float *q)`
  - `quat_hamilton` (function, line 440) `static void quat_hamilton(const float *a, const float *b, float *c)`
  - `quat_linear` (function, line 448) `static void quat_linear(const float *Ww, const float *Wx, const float *Wy, const float *Wz,
     ...`
  - `ifft_radix2` (function, line 505) `static void ifft_radix2(float *real, float *imag, int n)`
  - `rfft` (function, line 513) `static void rfft(const float *x, float *Xr, float *Xi, int n)`
  - `irfft` (function, line 522) `static void irfft(const float *Xr, const float *Xi, float *x, int n)`
  - `filter1d` (function, line 537) `static void filter1d(const float *x, const float *kr, const float *ki,
                      floa...`
  - `ifft2d` (function, line 580) `static void ifft2d(float *data_r, float *data_i, int h, int w)`
  - `rfft2d_real` (function, line 602) `static void rfft2d_real(const float *data, float *out_r, float *out_i,
                         i...`
  - `irfft2d` (function, line 629) `static void irfft2d(const float *in_r, const float *in_i, float *out,
                     int h,...`
  - `cmul` (function, line 664) `static void cmul(float ar, float ai, float cr, float di, float *rr, float *ri)`
  - `spectral_contract` (function, line 670) `static void spectral_contract(const float *Wr, const float *Wi,
                               co...`
  - `quat_spectral_layer_2d` (function, line 695) `static void quat_spectral_layer_2d(
    const float *x, float *y,
    const float *kr_w, const fl...`
  - `spectral_ae_encode` (function, line 785) `static void spectral_ae_encode(const float *x, float *z, const LayerWeights *lw)`
  - `spectral_ae_decode` (function, line 793) `static void spectral_ae_decode(const float *z, float *x, const LayerWeights *lw)`
  - `process_torus_grid` (function, line 800) `static void process_torus_grid(const float *grid, float *out, const LayerWeights *lw)`
  - `torus_soft_assign` (function, line 821) `static void torus_soft_assign(const float *phi1, const float *phi2,
                             ...`
  - `message_passing` (function, line 843) `static void message_passing(const float *node_feat, float *out,
                             cons...`
  - `torus_brain_forward` (function, line 888) `static void torus_brain_forward(const float *x, float *out, float *recon_loss,
                  ...`
  - `attention_forward` (function, line 978) `static void attention_forward(const float *x, float *out, int layer_idx, int pos, int total_kv_co...`
  - `moe_forward` (function, line 1078) `static void moe_forward(const float *x, float *out, const LayerWeights *lw)`
  - `forward` (function, line 1128) `static void forward(const int *token_ids, int seq_len, float *logits_out)`
  - `tokenize_string` (function, line 1195) `static int tokenize_string(const char *text, int *tokens, int max_tokens)`
  - `apply_temperature` (function, line 1210) `static void apply_temperature(float *logits, int n, float temp)`
  - `apply_repetition_penalty` (function, line 1216) `static void apply_repetition_penalty(float *logits, int n, const int *tokens,
                   ...`
  - `apply_top_k` (function, line 1229) `static void apply_top_k(float *logits, int n, int k)`
  - `sample` (function, line 1248) `static int sample(const float *logits, int n)`
  - `load_weights` (function, line 1282) `static int load_weights(const char *path)`
  - `load_weights_fp16` (function, line 1452) `static int load_weights_fp16(const char *path)`
  - `load_weights_auto` (function, line 1583) `static int load_weights_auto(const char *path)`
  - `time_now_ms` (function, line 1600) `static double time_now_ms(void)`
  - `decode_token` (function, line 1614) `static void decode_token(int tid)`
  - `load_token_file` (function, line 1629) `static int load_token_file(const char *path, int *out_ids, int max_ids)`
  - `decode_token_tiktoken` (function, line 1652) `static void decode_token_tiktoken(int tid)`
  - `generate_tokens` (function, line 1661) `static void generate_tokens(int *prompt_tokens, int n_prompt, int max_new_tokens,
               ...`
  - `generate` (function, line 1725) `static void generate(const char *prompt, int max_new_tokens, float temperature,
                 ...`
  - `interactive_mode` (function, line 1736) `static void interactive_mode(void)`
  - `print_help` (function, line 1850) `static void print_help(void)`
  - `main` (function, line 1885) `int main(int argc, char **argv)`
  - `printf` (function, line 28) `extern int printf(const char *, ...);`
  - `fprintf` (function, line 29) `extern int fprintf(FILE *, const char *, ...);`
  - `sprintf` (function, line 30) `extern int sprintf(char *, const char *, ...);`
  - `snprintf` (function, line 31) `extern int snprintf(char *, unsigned long, const char *, ...);`
  - `puts` (function, line 32) `extern int puts(const char *);`
  - `putchar` (function, line 33) `extern int putchar(int);`
  - `fputc` (function, line 34) `extern int fputc(int, FILE *);`
  - `fputs` (function, line 35) `extern int fputs(const char *, FILE *);`
  - `fopen` (function, line 36) `extern FILE *fopen(const char *, const char *);`
  - `fclose` (function, line 37) `extern int fclose(FILE *);`
  - `fread` (function, line 38) `extern unsigned long fread(void *, unsigned long, unsigned long, FILE *);`
  - `fwrite` (function, line 39) `extern unsigned long fwrite(const void *, unsigned long, unsigned long, FILE *);`
  - `fseek` (function, line 40) `extern int fseek(FILE *, long, int);`
  - `ftell` (function, line 41) `extern long ftell(FILE *);`
  - `fflush` (function, line 42) `extern int fflush(FILE *);`
  - `malloc` (function, line 47) `extern void *malloc(unsigned long);`
  - `free` (function, line 48) `extern void free(void *);`
  - `memcpy` (function, line 49) `extern void *memcpy(void *, const void *, unsigned long);`
  - `memset` (function, line 50) `extern void *memset(void *, int, unsigned long);`
  - `strcmp` (function, line 51) `extern int strcmp(const char *, const char *);`
  - `strncmp` (function, line 52) `extern int strncmp(const char *, const char *, unsigned long);`
  - `strlen` (function, line 53) `extern unsigned long strlen(const char *);`
  - `strstr` (function, line 54) `extern char *strstr(const char *, const char *);`
  - `stdin` (variable, line 25) `extern FILE *stdin;`
  - `stdout` (variable, line 26) `extern FILE *stdout;`
  - `stderr` (variable, line 27) `extern FILE *stderr;`
  - `NULL` (macro, line 43) `#define NULL`
  - `SEEK_SET` (macro, line 44) `#define SEEK_SET`
  - `SEEK_CUR` (macro, line 45) `#define SEEK_CUR`
  - `SEEK_END` (macro, line 46) `#define SEEK_END`
  - `VOCAB_SIZE` (macro, line 65) `#define VOCAB_SIZE`
  - `D_MODEL` (macro, line 66) `#define D_MODEL`
  - `N_HEADS` (macro, line 67) `#define N_HEADS`
  - `N_KV_HEADS` (macro, line 68) `#define N_KV_HEADS`
  - `GQA_GROUPS` (macro, line 69) `#define GQA_GROUPS`
  - `D_HEAD` (macro, line 70) `#define D_HEAD`
  - `D_QUAT` (macro, line 71) `#define D_QUAT`
  - `N_LAYERS` (macro, line 72) `#define N_LAYERS`
  - `MAX_SEQ_LEN` (macro, line 73) `#define MAX_SEQ_LEN`
  - `N_EXPERTS` (macro, line 74) `#define N_EXPERTS`
  - `MOE_TOP_K` (macro, line 75) `#define MOE_TOP_K`
  - `N_NODES` (macro, line 76) `#define N_NODES`
  - `N_RADIAL` (macro, line 77) `#define N_RADIAL`
  - `N_ANGULAR` (macro, line 78) `#define N_ANGULAR`
  - `N_EDGE_TYPES` (macro, line 79) `#define N_EDGE_TYPES`
  - `N_EDGES` (macro, line 80) `#define N_EDGES`
  - `SPECTRAL_LATENT_DIM` (macro, line 81) `#define SPECTRAL_LATENT_DIM`
  - `D_LAT_Q` (macro, line 82) `#define D_LAT_Q`
  - `TORUS_GRID_H` (macro, line 83) `#define TORUS_GRID_H`
  - `TORUS_GRID_W` (macro, line 84) `#define TORUS_GRID_W`
  - `FREQ_W` (macro, line 85) `#define FREQ_W`
  - `N_SPECTRAL_LAYERS` (macro, line 86) `#define N_SPECTRAL_LAYERS`
  - `EXPERT_INNER` (macro, line 87) `#define EXPERT_INNER`
  - `READOUT_INNER` (macro, line 88) `#define READOUT_INNER`
  - `EOS_TOKEN` (macro, line 89) `#define EOS_TOKEN`
  - `EMBED_INNER` (macro, line 90) `#define EMBED_INNER`
  - `PI` (macro, line 91) `#define PI`
  - `EPS_RMS` (macro, line 92) `#define EPS_RMS`
  - `TORUS_TEMP` (macro, line 93) `#define TORUS_TEMP`
  - `MAX_TOKENS` (macro, line 94) `#define MAX_TOKENS`
  - `MAX_PROMPT_LEN` (macro, line 95) `#define MAX_PROMPT_LEN`
  - `MAX_LINE` (macro, line 96) `#define MAX_LINE`
  - `TOK_TAB_SIZE` (macro, line 97) `#define TOK_TAB_SIZE`
  - `TOK_VOCAB_SIZE` (macro, line 98) `#define TOK_VOCAB_SIZE`
  - `SKIP_TENSOR` (macro, line 1300) `#define SKIP_TENSOR()`
  - `READ_TENSOR` (macro, line 1310) `#define READ_TENSOR(dest, count)`
  - `SKIP_TENSOR16` (macro, line 1470) `#define SKIP_TENSOR16()`
  - `READ_TENSOR16` (macro, line 1480) `#define READ_TENSOR16(dest, count)`
- Depends on: `arch/arm64/libc/stdio.h`, `arch/arm64/libc/stdlib.h`, `arch/arm64/libc/string.h`


Next: [KB_misc_p3.md](KB_misc_p3.md)

# Symbols (page 13 of 36)
Previous: [SYMBOLS_p12.md](SYMBOLS_p12.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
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
| `CONSOLE_TURN_SPINS` | macro | `kernel/console.c:210` | `#define CONSOLE_TURN_SPINS` |
| `REDIR_INITIAL_CAP` | macro | `kernel/console.c:79` | `#define REDIR_INITIAL_CAP` |
| `REDIR_MAX_BYTES` | macro | `kernel/console.c:80` | `#define REDIR_MAX_BYTES` |
| `VGA_LINE_MAX` | macro | `kernel/console.c:230` | `#define VGA_LINE_MAX` |
| `XXH_STATIC_LINKING_ONLY` | macro | `kernel/console.c:4` | `#define XXH_STATIC_LINKING_ONLY` |
| `console_flush` | function | `kernel/console.c:244` | `void console_flush(int now)` |
| `console_turn_begin` | function | `kernel/console.c:212` | `void console_turn_begin(console_turn_t *turn)` |
| `console_turn_end` | function | `kernel/console.c:222` | `void console_turn_end(const console_turn_t *turn)` |
| `redir_grow` | function | `kernel/console.c:93` | `static int redir_grow(void)` |
| `redirect_active` | function | `kernel/console.c:103` | `int redirect_active(void)` |
| `redirect_begin` | function | `kernel/console.c:122` | `int redirect_begin(void)` |
| `redirect_commit` | function | `kernel/console.c:130` | `int redirect_commit(const char *path, int append_mode)` |
| `redirect_discard` | function | `kernel/console.c:199` | `void redirect_discard(void)` |
| `redirect_pending` | function | `kernel/console.c:168` | `unsigned long redirect_pending(void)` |
| `redirect_putc` | function | `kernel/console.c:105` | `static int redirect_putc(char c)` |
| `redirect_resume` | function | `kernel/console.c:118` | `void redirect_resume(int was)` |
| `redirect_suspend` | function | `kernel/console.c:112` | `int redirect_suspend(void)` |
| `redirect_take_into` | function | `kernel/console.c:179` | `unsigned long redirect_take_into(char *dst, unsigned long cap,         unsigned long *len_out)` |
| `register_libc_symbols` | function | `kernel/console.c:303` | `void register_libc_symbols(void)` |
| `vga_clear` | function | `kernel/console.c:26` | `void vga_clear(void)` |
| `vga_cursor_enable` | function | `kernel/console.c:67` | `void vga_cursor_enable(int on)` |
| `vga_get_color` | function | `kernel/console.c:22` | `char vga_get_color(void)` |
| `vga_get_x` | function | `kernel/console.c:19` | `int vga_get_x(void)` |
| `vga_get_y` | function | `kernel/console.c:20` | `int vga_get_y(void)` |
| `vga_line_feed` | function | `kernel/console.c:235` | `static void vga_line_feed(void)` |
| `vga_newline` | function | `kernel/console.c:61` | `void vga_newline(void)` |
| `vga_offset` | function | `kernel/console.c:24` | `static inline unsigned vga_offset(int x, int y)` |
| `vga_putc` | function | `kernel/console.c:253` | `void vga_putc(char c)` |
| `vga_puts` | function | `kernel/console.c:299` | `void vga_puts(const char *s)` |
| `vga_raw_space` | function | `kernel/console.c:71` | `static void vga_raw_space(void)` |
| `vga_scroll` | function | `kernel/console.c:42` | `void vga_scroll(void)` |
| `vga_set_cursor` | function | `kernel/console.c:37` | `void vga_set_cursor(int x, int y)` |
| `vga_set_xy` | function | `kernel/console.c:21` | `void vga_set_xy(int x, int y)` |
| `ESC` | function | `kernel/console_in.c:174` | `* The bound keeps a bare ESC (never completed into a sequence) from  * hanging the reader. */ #de...` |
| `MAX_SEQ_POLL` | macro | `kernel/console_in.c:176` | `#define MAX_SEQ_POLL` |
| `PB_LEN` | macro | `kernel/console_in.c:21` | `#define PB_LEN` |
| `SB_EXIT` | macro | `kernel/console_in.c:372` | `#define SB_EXIT` |
| `SB_LEN` | macro | `kernel/console_in.c:347` | `#define SB_LEN` |
| `SB_PGDN` | macro | `kernel/console_in.c:371` | `#define SB_PGDN` |
| `SB_PGUP` | macro | `kernel/console_in.c:370` | `#define SB_PGUP` |
| `console_getc` | function | `kernel/console_in.c:234` | `int console_getc(void)` |
| `console_history_page` | function | `kernel/console_in.c:221` | `void console_history_page(int dir)` |
| `console_input_pending` | function | `kernel/console_in.c:119` | `int console_input_pending(void)` |
| `console_job_get` | function | `kernel/console_in.c:333` | `int console_job_get(void)` |
| `console_job_try` | function | `kernel/console_in.c:323` | `int console_job_try(void)` |
| `console_peek` | function | `kernel/console_in.c:299` | `int console_peek(void)` |
| `console_poll_usb` | function | `kernel/console_in.c:96` | `static void console_poll_usb(void)` |
| `console_ps2_live` | function | `kernel/console_in.c:109` | `static int console_ps2_live(void)` |
| `console_raw_get` | function | `kernel/console_in.c:316` | `int console_raw_get(void)` |
| `console_raw_try` | function | `kernel/console_in.c:312` | `int console_raw_try(void)` |
| `console_stdin_active` | function | `kernel/console_in.c:59` | `int console_stdin_active(void)` |
| `console_stdin_clear` | function | `kernel/console_in.c:49` | `void console_stdin_clear(void)` |
| `console_stdin_push` | function | `kernel/console_in.c:35` | `int console_stdin_push(const char *data, unsigned long len)` |
| `console_tty_read` | function | `kernel/console_in.c:265` | `long console_tty_read(char *buf, unsigned cnt)` |
| `console_ungetc` | function | `kernel/console_in.c:88` | `void console_ungetc(unsigned char c)` |
| `consume_page_after_esc` | function | `kernel/console_in.c:195` | `static int consume_page_after_esc(void)` |
| `pb_count` | function | `kernel/console_in.c:64` | `static int pb_count(void)` |
| `pb_empty` | function | `kernel/console_in.c:63` | `static int pb_empty(void)` |
| `pb_peek` | function | `kernel/console_in.c:81` | `static int pb_peek(void)` |
| `pb_pop` | function | `kernel/console_in.c:75` | `static int pb_pop(void)` |
| `pb_push_back` | function | `kernel/console_in.c:65` | `static void pb_push_back(unsigned char c)` |
| `pb_push_front` | function | `kernel/console_in.c:70` | `static void pb_push_front(unsigned char c)` |
| `raw_try_getc` | function | `kernel/console_in.c:156` | `static int raw_try_getc(void)` |
| `sb_next` | function | `kernel/console_in.c:377` | `static int sb_next(void)` |
| `scrollback_render` | function | `kernel/console_in.c:349` | `static void scrollback_render(int voff, int total, const unsigned char *saved)` |
| `scrollback_view` | function | `kernel/console_in.c:387` | `static void scrollback_view(int initial_dir)` |
| `cred_apply` | function | `kernel/cred.c:151` | `int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d,                uint32...` |
| `cred_exec` | function | `kernel/cred.c:175` | `void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid,                int setuid_bit, in...` |
| `cred_in_group` | function | `kernel/cred.c:39` | `int cred_in_group(const cred_t *c, uint32_t gid)` |
| `cred_is_root` | function | `kernel/cred.c:23` | `int cred_is_root(const cred_t *c)` |
| `cred_root` | function | `kernel/cred.c:11` | `void cred_root(cred_t *c)` |
| `cred_setfsgid` | function | `kernel/cred.c:144` | `uint32_t cred_setfsgid(cred_t *c, uint32_t gid)` |
| `cred_setfsuid` | function | `kernel/cred.c:137` | `uint32_t cred_setfsuid(cred_t *c, uint32_t uid)` |
| `cred_setgid` | function | `kernel/cred.c:63` | `int cred_setgid(cred_t *c, uint32_t gid)` |
| `cred_setgroups` | function | `kernel/cred.c:27` | `int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list)` |
| `cred_setregid` | function | `kernel/cred.c:92` | `int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid)` |
| `cred_setresgid` | function | `kernel/cred.c:121` | `int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid)` |
| `cred_setresuid` | function | `kernel/cred.c:105` | `int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid)` |
| `cred_setreuid` | function | `kernel/cred.c:79` | `int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid)` |
| `cred_setuid` | function | `kernel/cred.c:47` | `int cred_setuid(cred_t *c, uint32_t uid)` |
| `bx_range_ok` | function | `kernel/cvm_host.c:30` | `static int bx_range_ok(const CvmState *vm, uint64_t a, size_t s)` |
| `bx_str_ok` | function | `kernel/cvm_host.c:53` | `static int bx_str_ok(const CvmState *vm, uint64_t a, size_t maxlen)` |
| `cvm_main` | function | `kernel/cvm_host.c:642` | `int cvm_main(int argc, char **argv)` |
| `gfx_win_title` | variable | `kernel/cvm_host.c:28` | `extern const char *gfx_win_title;` |
| `kformat` | function | `kernel/cvm_host.c:445` | `static void kformat(void *ctx, const char *fmt, uint64_t *argv, int argc)` |
| `kout_char` | function | `kernel/cvm_host.c:420` | `static void kout_char(void *ctx, char c)` |
| `kout_sink` | struct | `kernel/cvm_host.c:413` | `` |
| `kout_uint` | function | `kernel/cvm_host.c:432` | `static void kout_uint(void *ctx, unsigned long long v, int base, int upper)` |
| `n_atol` | function | `kernel/cvm_host.c:368` | `static int64_t n_atol(void *vm, int ac, uint64_t *av)` |
| `n_bx_gfx_blit` | function | `kernel/cvm_host.c:112` | `static int64_t n_bx_gfx_blit(void *vm, int ac, uint64_t *av)` |
| `n_bx_gfx_palette` | function | `kernel/cvm_host.c:106` | `static int64_t n_bx_gfx_palette(void *vm, int ac, uint64_t *av)` |
| `n_bx_gfx_present` | function | `kernel/cvm_host.c:96` | `static int64_t n_bx_gfx_present(void *vm, int ac, uint64_t *av)` |
| `n_bx_gfx_title` | function | `kernel/cvm_host.c:120` | `static int64_t n_bx_gfx_title(void *vm, int ac, uint64_t *av)` |
| `n_bx_gfx_zoom` | function | `kernel/cvm_host.c:101` | `static int64_t n_bx_gfx_zoom(void *vm, int ac, uint64_t *av)` |
| `n_bx_kbd` | function | `kernel/cvm_host.c:61` | `static int64_t n_bx_kbd(void *vm, int ac, uint64_t *av)` |
| `n_bx_kbd_raw` | function | `kernel/cvm_host.c:66` | `static int64_t n_bx_kbd_raw(void *vm, int ac, uint64_t *av)` |
| `n_bx_pcspk_init` | function | `kernel/cvm_host.c:131` | `static int64_t n_bx_pcspk_init(void *vm, int ac, uint64_t *av)` |
| `n_bx_pcspk_tone` | function | `kernel/cvm_host.c:137` | `static int64_t n_bx_pcspk_tone(void *vm, int ac, uint64_t *av)` |
| `n_bx_pcspk_vol` | function | `kernel/cvm_host.c:143` | `static int64_t n_bx_pcspk_vol(void *vm, int ac, uint64_t *av)` |
| `n_bx_time` | function | `kernel/cvm_host.c:71` | `static int64_t n_bx_time(void *vm, int ac, uint64_t *av)` |
| `n_bx_vga_mode` | function | `kernel/cvm_host.c:91` | `static int64_t n_bx_vga_mode(void *vm, int ac, uint64_t *av)` |
| `n_calloc` | function | `kernel/cvm_host.c:230` | `static int64_t n_calloc(void *vm, int ac, uint64_t *av)` |
| `n_exit` | function | `kernel/cvm_host.c:246` | `static int64_t n_exit(void *vm, int ac, uint64_t *av)` |
| `n_fclose` | function | `kernel/cvm_host.c:260` | `static int64_t n_fclose(void *vm, int ac, uint64_t *av)` |
| `n_fflush` | function | `kernel/cvm_host.c:323` | `static int64_t n_fflush(void *vm, int ac, uint64_t *av)` |
| `n_fgetc` | function | `kernel/cvm_host.c:311` | `static int64_t n_fgetc(void *vm, int ac, uint64_t *av)` |
| `n_fopen` | function | `kernel/cvm_host.c:253` | `static int64_t n_fopen(void *vm, int ac, uint64_t *av)` |
| `n_fprintf` | function | `kernel/cvm_host.c:522` | `static int64_t n_fprintf(void *vm, int ac, uint64_t *av)` |
| `n_fputc` | function | `kernel/cvm_host.c:305` | `static int64_t n_fputc(void *vm, int ac, uint64_t *av)` |
| `n_fputs` | function | `kernel/cvm_host.c:299` | `static int64_t n_fputs(void *vm, int ac, uint64_t *av)` |
| `n_fread` | function | `kernel/cvm_host.c:266` | `static int64_t n_fread(void *vm, int ac, uint64_t *av)` |
| `n_free` | function | `kernel/cvm_host.c:225` | `static int64_t n_free(void *vm, int ac, uint64_t *av)` |
| `n_fseek` | function | `kernel/cvm_host.c:280` | `static int64_t n_fseek(void *vm, int ac, uint64_t *av)` |
| `n_ftell` | function | `kernel/cvm_host.c:286` | `static int64_t n_ftell(void *vm, int ac, uint64_t *av)` |
| `n_fwrite` | function | `kernel/cvm_host.c:273` | `static int64_t n_fwrite(void *vm, int ac, uint64_t *av)` |
| `n_malloc` | function | `kernel/cvm_host.c:220` | `static int64_t n_malloc(void *vm, int ac, uint64_t *av)` |
| `n_memcmp` | function | `kernel/cvm_host.c:200` | `static int64_t n_memcmp(void *vm, int ac, uint64_t *av)` |
| `n_memcpy` | function | `kernel/cvm_host.c:180` | `static int64_t n_memcpy(void *vm, int ac, uint64_t *av)` |
| `n_memmove` | function | `kernel/cvm_host.c:193` | `static int64_t n_memmove(void *vm, int ac, uint64_t *av)` |
| `n_memset` | function | `kernel/cvm_host.c:187` | `static int64_t n_memset(void *vm, int ac, uint64_t *av)` |
| `n_printf` | function | `kernel/cvm_host.c:535` | `static int64_t n_printf(void *vm, int ac, uint64_t *av)` |
| `n_putchar` | function | `kernel/cvm_host.c:329` | `static int64_t n_putchar(void *vm, int ac, uint64_t *av)` |
| `n_puts` | function | `kernel/cvm_host.c:360` | `static int64_t n_puts(void *vm, int ac, uint64_t *av)` |
| `n_read` | function | `kernel/cvm_host.c:345` | `static int64_t n_read(void *vm, int ac, uint64_t *av)` |
| `n_realloc` | function | `kernel/cvm_host.c:238` | `static int64_t n_realloc(void *vm, int ac, uint64_t *av)` |
| `n_rewind` | function | `kernel/cvm_host.c:292` | `static int64_t n_rewind(void *vm, int ac, uint64_t *av)` |
| `n_sprintf` | function | `kernel/cvm_host.c:550` | `static int64_t n_sprintf(void *vm, int ac, uint64_t *av)` |
| `n_stderr_addr` | function | `kernel/cvm_host.c:394` | `static int64_t n_stderr_addr(void *vm, int ac, uint64_t *av)` |
| `n_stdin_addr` | function | `kernel/cvm_host.c:404` | `static int64_t n_stdin_addr(void *vm, int ac, uint64_t *av)` |
| `n_stdout_addr` | function | `kernel/cvm_host.c:399` | `static int64_t n_stdout_addr(void *vm, int ac, uint64_t *av)` |
| `n_strchr` | function | `kernel/cvm_host.c:207` | `static int64_t n_strchr(void *vm, int ac, uint64_t *av)` |
| `n_strcmp` | function | `kernel/cvm_host.c:154` | `static int64_t n_strcmp(void *vm, int ac, uint64_t *av)` |
| `n_strcpy` | function | `kernel/cvm_host.c:167` | `static int64_t n_strcpy(void *vm, int ac, uint64_t *av)` |
| `n_strlen` | function | `kernel/cvm_host.c:148` | `static int64_t n_strlen(void *vm, int ac, uint64_t *av)` |
| `n_strncmp` | function | `kernel/cvm_host.c:160` | `static int64_t n_strncmp(void *vm, int ac, uint64_t *av)` |
| `n_strncpy` | function | `kernel/cvm_host.c:173` | `static int64_t n_strncpy(void *vm, int ac, uint64_t *av)` |
| `n_strstr` | function | `kernel/cvm_host.c:213` | `static int64_t n_strstr(void *vm, int ac, uint64_t *av)` |
| `n_strtol` | function | `kernel/cvm_host.c:381` | `static int64_t n_strtol(void *vm, int ac, uint64_t *av)` |
| `n_ungetc` | function | `kernel/cvm_host.c:317` | `static int64_t n_ungetc(void *vm, int ac, uint64_t *av)` |
| `n_write` | function | `kernel/cvm_host.c:336` | `static int64_t n_write(void *vm, int ac, uint64_t *av)` |
| `pcspk_init` | function | `kernel/cvm_host.c:25` | `extern void pcspk_init(void);` |
| `pcspk_tone` | function | `kernel/cvm_host.c:26` | `extern void pcspk_tone(unsigned freq);` |
| `register_host_natives` | function | `kernel/cvm_host.c:584` | `static void register_host_natives(CvmState *vm)` |
| `sys_minios_gfx_present` | function | `kernel/cvm_host.c:22` | `extern long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_gfx_zoom` | function | `kernel/cvm_host.c:23` | `extern long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_kbd` | function | `kernel/cvm_host.c:19` | `extern long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_kbd_raw` | function | `kernel/cvm_host.c:20` | `extern long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_pcspk_vol` | function | `kernel/cvm_host.c:24` | `extern long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_vga_mode` | function | `kernel/cvm_host.c:21` | `extern long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `vga_fb_set_gfx_palette` | function | `kernel/cvm_host.c:27` | `extern void vga_fb_set_gfx_palette(const unsigned char *pal);` |
| `ed25519_verify` | function | `kernel/ed25519.c:810` | `int ed25519_verify(const unsigned char sig[64], const unsigned char *msg,                    unsi...` |
| `ed_bytes_lt_q` | function | `kernel/ed25519.c:477` | `static unsigned ed_bytes_lt_q(const unsigned char b[32])` |
| `ed_curve_d` | function | `kernel/ed25519.c:706` | `static void ed_curve_d(ed_fe *d)` |
| `ed_fe` | struct | `kernel/ed25519.c:28` | `` |
| `ed_fe_add` | function | `kernel/ed25519.c:280` | `static void ed_fe_add(ed_fe *r, const ed_fe *a, const ed_fe *b)` |
| `ed_fe_cmov` | function | `kernel/ed25519.c:238` | `static void ed_fe_cmov(ed_fe *r, const ed_fe *b, unsigned flag)` |
| `ed_fe_copy` | function | `kernel/ed25519.c:214` | `static void ed_fe_copy(ed_fe *r, const ed_fe *a)` |
| `ed_fe_eq` | function | `kernel/ed25519.c:470` | `static unsigned ed_fe_eq(const ed_fe *a, const ed_fe *b)` |
| `ed_fe_fold` | function | `kernel/ed25519.c:344` | `static void ed_fe_fold(ed_fe *r, ed_u64 w[8])` |
| `ed_fe_frombytes` | function | `kernel/ed25519.c:449` | `static void ed_fe_frombytes(ed_fe *r, const unsigned char b[32])` |
| `ed_fe_ge` | function | `kernel/ed25519.c:247` | `static unsigned ed_fe_ge(const ed_fe *a, const ed_fe *b)` |
| `ed_fe_inv` | function | `kernel/ed25519.c:438` | `static void ed_fe_inv(ed_fe *r, const ed_fe *a)` |
| `ed_fe_mul` | function | `kernel/ed25519.c:387` | `static void ed_fe_mul(ed_fe *r, const ed_fe *a, const ed_fe *b)` |
| `ed_fe_one` | function | `kernel/ed25519.c:230` | `static void ed_fe_one(ed_fe *r)` |
| `ed_fe_pow` | function | `kernel/ed25519.c:421` | `static void ed_fe_pow(ed_fe *r, const ed_fe *a, const unsigned char *bits, unsigned nbits)` |
| `ed_fe_rawsub` | function | `kernel/ed25519.c:258` | `static void ed_fe_rawsub(ed_fe *r, const ed_fe *a, const ed_fe *b)` |
| `ed_fe_sq` | function | `kernel/ed25519.c:416` | `static void ed_fe_sq(ed_fe *r, const ed_fe *a)` |
| `ed_fe_sub` | function | `kernel/ed25519.c:302` | `static void ed_fe_sub(ed_fe *r, const ed_fe *a, const ed_fe *b)` |
| `ed_fe_tobytes` | function | `kernel/ed25519.c:461` | `static void ed_fe_tobytes(unsigned char b[32], const ed_fe *a)` |
| `ed_fe_zero` | function | `kernel/ed25519.c:222` | `static void ed_fe_zero(ed_fe *r)` |
| `ed_ge` | struct | `kernel/ed25519.c:32` | `` |
| `ed_ge_add` | function | `kernel/ed25519.c:612` | `static void ed_ge_add(ed_ge *r, const ed_ge *p, const ed_ge *q, const ed_fe *d2)` |
| `ed_ge_cmov` | function | `kernel/ed25519.c:604` | `static void ed_ge_cmov(ed_ge *r, const ed_ge *b, unsigned flag)` |
| `ed_ge_copy` | function | `kernel/ed25519.c:596` | `static void ed_ge_copy(ed_ge *r, const ed_ge *a)` |
| `ed_ge_double` | function | `kernel/ed25519.c:644` | `static void ed_ge_double(ed_ge *r, const ed_ge *p)` |
| `ed_ge_scalarmult` | function | `kernel/ed25519.c:686` | `static void ed_ge_scalarmult(ed_ge *r, const ed_ge *p, const unsigned char s[32],                ...` |
| `ed_mod_l` | function | `kernel/ed25519.c:557` | `static void ed_mod_l(ed_fe *r, const unsigned char h[64])` |
| `ed_rem_ge` | function | `kernel/ed25519.c:545` | `static unsigned ed_rem_ge(const ed_u64 a[5], const ed_u64 b[5])` |
| `ed_rem_sub` | function | `kernel/ed25519.c:517` | `static void ed_rem_sub(ed_u64 r[5], const ed_u64 a[5], const ed_u64 b[5])` |
| `ed_rotr` | function | `kernel/ed25519.c:84` | `static ed_u64 ed_rotr(ed_u64 x, unsigned n)` |
| `ed_scalar_lt_l` | function | `kernel/ed25519.c:495` | `static unsigned ed_scalar_lt_l(const unsigned char b[32])` |
| `ed_sha512_final` | function | `kernel/ed25519.c:188` | `void ed_sha512_final(ed_sha *c, unsigned char out[64])` |
| `ed_sha512_init` | function | `kernel/ed25519.c:147` | `void ed_sha512_init(ed_sha *c)` |
| `ed_sha512_update` | function | `kernel/ed25519.c:162` | `void ed_sha512_update(ed_sha *c, const unsigned char *data, unsigned long len)` |
| `ed_sha_block` | function | `kernel/ed25519.c:89` | `static void ed_sha_block(ed_sha *c, const unsigned char *p)` |
| `ed_u64` | type_alias | `kernel/ed25519.c:23` | `typedef unsigned long long ed_u64;` |
| `EDIT_FILE_MAX` | macro | `kernel/editor.c:22` | `#define EDIT_FILE_MAX` |
| `EDIT_LINE_MAX` | macro | `kernel/editor.c:21` | `#define EDIT_LINE_MAX` |
| `EDIT_MAX_LINES` | macro | `kernel/editor.c:20` | `#define EDIT_MAX_LINES` |
| `EditBuf` | struct | `kernel/editor.c:29` | `` |
| `EditLine` | struct | `kernel/editor.c:24` | `` |
| `edit_alloc` | function | `kernel/editor.c:38` | `static EditBuf *edit_alloc(const char *fname)` |
| `edit_arg_line` | function | `kernel/editor.c:213` | `static int edit_arg_line(int argc, char **argv, EditBuf *e, int *out)` |
| `edit_delete` | function | `kernel/editor.c:154` | `static int edit_delete(EditBuf *e, int idx)` |
| `edit_free` | function | `kernel/editor.c:55` | `static void edit_free(EditBuf *e)` |
| `edit_insert` | function | `kernel/editor.c:144` | `static int edit_insert(EditBuf *e, int idx, const char *text)` |
| `edit_line_cstr` | function | `kernel/editor.c:166` | `static void edit_line_cstr(EditLine *l, char *out)` |
| `edit_list` | function | `kernel/editor.c:123` | `static void edit_list(EditBuf *e, int start, int end)` |
| `edit_load` | function | `kernel/editor.c:61` | `static int edit_load(EditBuf *e)` |
| `edit_loop` | function | `kernel/editor.c:224` | `static void edit_loop(EditBuf *e)` |
| `edit_print` | function | `kernel/editor.c:113` | `static void edit_print(EditBuf *e, int idx)` |
| `edit_refuse_save` | function | `kernel/editor.c:207` | `static int edit_refuse_save(EditBuf *e)` |
| `edit_save` | function | `kernel/editor.c:99` | `static int edit_save(EditBuf *e)` |
| `edit_search` | function | `kernel/editor.c:171` | `static void edit_search(EditBuf *e, const char *needle)` |
| `edit_set_line` | function | `kernel/editor.c:135` | `static int edit_set_line(EditBuf *e, int idx, const char *text)` |
| `edit_status` | function | `kernel/editor.c:188` | `static void edit_status(EditBuf *e)` |
| `edit_usage` | function | `kernel/editor.c:196` | `static void edit_usage(void)` |
| `shell_cmd_edit` | function | `kernel/editor.c:329` | `void shell_cmd_edit(int argc, char **argv)` |
| `ETREL_CHILD_STACK_SZ` | macro | `kernel/exec.c:133` | `#define ETREL_CHILD_STACK_SZ` |
| `EXEC_KSTACK_SZ` | macro | `kernel/exec.c:124` | `#define EXEC_KSTACK_SZ` |
| `k_run_rel` | function | `kernel/exec.c:233` | `int k_run_rel(prog_entry_t entry, int argc, char **argv)` |
| `k_user_fault_return` | function | `kernel/exec.c:66` | `void k_user_fault_return(void)` |
| `kexit` | function | `kernel/exec.c:284` | `void kexit(int code)` |
| `setup_user_stack` | function | `kernel/exec.c:83` | `unsigned long *setup_user_stack(char *sbase, unsigned long ssize,                                ...` |
| `syscall_kstack` | variable | `kernel/exec.c:116` | `extern unsigned long syscall_kstack;` |
| `vga_gfx_ran_set` | function | `kernel/exec.c:63` | `void vga_gfx_ran_set(int on)` |
| `vga_mode_is_active` | function | `kernel/exec.c:62` | `int  vga_mode_is_active(void)` |
| `vga_mode_set` | function | `kernel/exec.c:61` | `void vga_mode_set(int on)` |
| `ELF_IDENT_BYTES` | macro | `kernel/exec_image.c:25` | `#define ELF_IDENT_BYTES` |
| `ERR_NOENT` | macro | `kernel/exec_image.c:22` | `#define ERR_NOENT` |
| `ERR_NOEXEC` | macro | `kernel/exec_image.c:23` | `#define ERR_NOEXEC` |
| `ERR_NOMEM` | macro | `kernel/exec_image.c:24` | `#define ERR_NOMEM` |
| `EXEC_IMAGES` | macro | `kernel/exec_image.c:20` | `#define EXEC_IMAGES` |
| `EXEC_IMAGE_NONE` | macro | `kernel/exec_image.c:21` | `#define EXEC_IMAGE_NONE` |
| `exec_image_bind` | function | `kernel/exec_image.c:157` | `void exec_image_bind(int pid, const exec_image_t *img)` |
| `exec_image_close` | function | `kernel/exec_image.c:141` | `void exec_image_close(exec_image_t *img, int keep_window)` |
| `exec_image_inherit` | function | `kernel/exec_image.c:162` | `void exec_image_inherit(int child, int parent)` |
| `exec_image_map` | function | `kernel/exec_image.c:124` | `int exec_image_map(exec_image_t *img)` |
| `exec_image_open` | function | `kernel/exec_image.c:74` | `int exec_image_open(const char *path, exec_image_t *img)` |
| `exec_image_release` | function | `kernel/exec_image.c:151` | `void exec_image_release(int pid)` |
| `keep` | function | `kernel/exec_image.c:100` | `static void keep(exec_image_t *img)` |
| `kept_find` | function | `kernel/exec_image.c:48` | `static int kept_find(int ino, unsigned version)` |
| `kept_put` | function | `kernel/exec_image.c:57` | `static uint64_t kept_put(int slot)` |
| `kept_t` | struct | `kernel/exec_image.c:27` | `` |
| `program_ino` | function | `kernel/exec_image.c:42` | `static int program_ino(const char *path)` |
| `slot_release` | function | `kernel/exec_image.c:64` | `static void slot_release(int slot)` |
| `futex_bucket` | function | `kernel/futex.c:31` | `static futex_bucket_t *futex_bucket(unsigned long uaddr)` |
| `futex_forget` | function | `kernel/futex.c:76` | `void futex_forget(int pid)` |
| `futex_hash` | function | `kernel/futex.c:23` | `static unsigned long futex_hash(unsigned long uaddr)` |
| `futex_init` | function | `kernel/futex.c:36` | `void futex_init(void)` |
| `futex_linux_cmd` | function | `kernel/futex.c:128` | `int futex_linux_cmd(long op)` |
| `futex_table_t` | struct | `kernel/futex.c:16` | `` |
| `futex_timeout_remaining_us` | function | `kernel/futex.c:139` | `long futex_timeout_remaining_us(int cmd, long sec, long nsec, unsigned long now_us)` |
| `futex_unlink_locked` | function | `kernel/futex.c:50` | `static void futex_unlink_locked(futex_bucket_t *b, int pid)` |
| `futex_wake` | function | `kernel/futex.c:158` | `long futex_wake(unsigned long uaddr, int n)` |
| `t_cur_pid` | variable | `kernel/futex.c:13` | `extern int t_cur_pid;` |
| `LINUX_EVENTFD_WORD` | macro | `kernel/kfd_io.c:12` | `#define LINUX_EVENTFD_WORD` |
| `kfile_revents` | function | `kernel/kfd_io.c:86` | `int kfile_revents(KFILE *f)` |
| `kfile_user_read` | function | `kernel/kfd_io.c:18` | `long kfile_user_read(KFILE *f, char *buf, long cnt)` |
| `kfile_user_write` | function | `kernel/kfd_io.c:52` | `long kfile_user_write(KFILE *f, const char *buf, long cnt)` |
| `klog` | function | `kernel/klog.c:41` | `void klog(log_level_t level, log_subsystem_t subsys,           const char *fmt, ...)` |
| `klog_disable` | function | `kernel/klog.c:38` | `void klog_disable(void)` |
| `klog_enable` | function | `kernel/klog.c:39` | `void klog_enable(void)` |
| `klog_hexdump` | function | `kernel/klog.c:119` | `void klog_hexdump(log_level_t level, log_subsystem_t subsys,                   const void *data, ...` |
| `klog_set_level` | function | `kernel/klog.c:29` | `void klog_set_level(log_level_t level)` |
| `klog_set_subsys_level` | function | `kernel/klog.c:33` | `void klog_set_subsys_level(log_subsystem_t subsys, log_level_t level)` |
| `LDSO_DYN_ENT` | macro | `kernel/ldso_parse.c:15` | `#define LDSO_DYN_ENT` |
| `LDSO_EHSIZE` | macro | `kernel/ldso_parse.c:13` | `#define LDSO_EHSIZE` |
| `LDSO_HASH_HDR` | macro | `kernel/ldso_parse.c:16` | `#define LDSO_HASH_HDR` |
| `LDSO_PHENTSZ` | macro | `kernel/ldso_parse.c:14` | `#define LDSO_PHENTSZ` |
| `ldso_basename` | function | `kernel/ldso_parse.c:331` | `void ldso_basename(char *out, const char *src)` |
| `ldso_copy_str` | function | `kernel/ldso_parse.c:227` | `int ldso_copy_str(const unsigned char *file, unsigned long long fsize,         unsigned long long...` |
| `ldso_find_dynamic` | function | `kernel/ldso_parse.c:120` | `int ldso_find_dynamic(const unsigned char *file, unsigned long long fsize,         unsigned long ...` |
| `ldso_name_eq` | function | `kernel/ldso_parse.c:250` | `static int ldso_name_eq(const unsigned char *tab, unsigned long long strsz,         unsigned long...` |
| `ldso_rd16` | function | `kernel/ldso_parse.c:18` | `static unsigned ldso_rd16(const unsigned char *p)` |
| `ldso_rd32` | function | `kernel/ldso_parse.c:22` | `static unsigned long ldso_rd32(const unsigned char *p)` |
| `ldso_rd64` | function | `kernel/ldso_parse.c:27` | `static unsigned long long ldso_rd64(const unsigned char *p)` |
| `ldso_read_rela` | function | `kernel/ldso_parse.c:309` | `int ldso_read_rela(const unsigned char *file, unsigned long long fsize,         unsigned long lon...` |
| `ldso_rela_count` | function | `kernel/ldso_parse.c:296` | `int ldso_rela_count(const LdsoDynInfo *info, unsigned *nrela)` |
| `ldso_scan_dynamic` | function | `kernel/ldso_parse.c:150` | `int ldso_scan_dynamic(const unsigned char *file, unsigned long long fsize,         unsigned long ...` |
| `ldso_segments` | function | `kernel/ldso_parse.c:86` | `int ldso_segments(const unsigned char *file, unsigned long long fsize,         LdsoSeg *segs, uns...` |
| `ldso_slice` | function | `kernel/ldso_parse.c:32` | `static int ldso_slice(const unsigned char *file, unsigned long long fsize,         unsigned long ...` |
| `ldso_sym_count` | function | `kernel/ldso_parse.c:213` | `int ldso_sym_count(const unsigned char *file, unsigned long long fsize,         unsigned long lon...` |
| `ldso_sym_lookup` | function | `kernel/ldso_parse.c:263` | `int ldso_sym_lookup(const unsigned char *file, unsigned long long fsize,         unsigned long lo...` |
| `ldso_vaddr_to_offset` | function | `kernel/ldso_parse.c:54` | `int ldso_vaddr_to_offset(const unsigned char *file,         unsigned long long fsize, unsigned lo...` |
| `ldso_valid_ehdr` | function | `kernel/ldso_parse.c:40` | `static int ldso_valid_ehdr(const unsigned char *file,         unsigned long long fsize)` |
| `ELF64_R_SYM` | macro | `kernel/loader.c:62` | `#define ELF64_R_SYM(i)` |
| `ELF64_R_TYPE` | macro | `kernel/loader.c:63` | `#define ELF64_R_TYPE(i)` |
| `ELF_MAX_SEGMENTS` | macro | `kernel/loader.c:103` | `#define ELF_MAX_SEGMENTS` |
| `ELF_NAME_MAX` | macro | `kernel/loader.c:104` | `#define ELF_NAME_MAX` |
| `ELF_NOTE_ALIGN` | macro | `kernel/loader.c:90` | `#define ELF_NOTE_ALIGN` |
| `ELF_NOTE_HDR` | macro | `kernel/loader.c:89` | `#define ELF_NOTE_HDR` |
| `EM_X86_64` | macro | `kernel/loader.c:81` | `#define EM_X86_64` |
| `ETREL_IMAGE_MAX` | macro | `kernel/loader.c:71` | `#define ETREL_IMAGE_MAX` |
| `Elf64_Phdr` | struct | `kernel/loader.c:51` | `` |
| `Elf64_Rela` | struct | `kernel/loader.c:45` | `` |
| `Elf64_Shdr` | struct | `kernel/loader.c:23` | `` |
| `Elf64_Sym` | struct | `kernel/loader.c:36` | `` |
| `LdsoLibEnt` | struct | `kernel/loader.c:390` | `` |
| `PF_X` | macro | `kernel/loader.c:102` | `#define PF_X` |
| `PT_DYNAMIC` | macro | `kernel/loader.c:83` | `#define PT_DYNAMIC` |
| `PT_INTERP` | macro | `kernel/loader.c:84` | `#define PT_INTERP` |
| `PT_LOAD` | macro | `kernel/loader.c:82` | `#define PT_LOAD` |
| `PT_NOTE` | macro | `kernel/loader.c:85` | `#define PT_NOTE` |
| `R_X86_64_32` | macro | `kernel/loader.c:98` | `#define R_X86_64_32` |
| `R_X86_64_32S` | macro | `kernel/loader.c:99` | `#define R_X86_64_32S` |
| `R_X86_64_64` | macro | `kernel/loader.c:92` | `#define R_X86_64_64` |
| `R_X86_64_GLOB_DAT` | macro | `kernel/loader.c:95` | `#define R_X86_64_GLOB_DAT` |
| `R_X86_64_IRELATIVE` | macro | `kernel/loader.c:100` | `#define R_X86_64_IRELATIVE` |
| `R_X86_64_JUMP_SLOT` | macro | `kernel/loader.c:96` | `#define R_X86_64_JUMP_SLOT` |
| `R_X86_64_PC32` | macro | `kernel/loader.c:93` | `#define R_X86_64_PC32` |
| `R_X86_64_PLT32` | macro | `kernel/loader.c:94` | `#define R_X86_64_PLT32` |
| `R_X86_64_RELATIVE` | macro | `kernel/loader.c:97` | `#define R_X86_64_RELATIVE` |
| `SHF_ALLOC` | macro | `kernel/loader.c:78` | `#define SHF_ALLOC` |
| `SHF_EXECINSTR` | macro | `kernel/loader.c:79` | `#define SHF_EXECINSTR` |
| `SHN_UNDEF` | macro | `kernel/loader.c:64` | `#define SHN_UNDEF` |
| `SHT_NOBITS` | macro | `kernel/loader.c:77` | `#define SHT_NOBITS` |
| `SHT_NOTE` | macro | `kernel/loader.c:1069` | `#define SHT_NOTE` |
| `SHT_PROGBITS` | macro | `kernel/loader.c:76` | `#define SHT_PROGBITS` |
| `SHT_RELA` | macro | `kernel/loader.c:75` | `#define SHT_RELA` |
| `SHT_STRTAB` | macro | `kernel/loader.c:74` | `#define SHT_STRTAB` |
| `SHT_SYMTAB` | macro | `kernel/loader.c:73` | `#define SHT_SYMTAB` |
| `SIGN_NOTE_NAME` | macro | `kernel/loader.c:1071` | `#define SIGN_NOTE_NAME` |
| `apply_exec_relocs` | function | `kernel/loader.c:986` | `static void apply_exec_relocs(void *data, unsigned size, unsigned long base,                     ...` |
| `base_out` | function | `kernel/loader.c:1397` | `* the link base via base_out (0 when the caller runs static images  * only: the dynamic binder ne...` |
| `consistent` | function | `kernel/loader.c:581` | `* consistent (the next exec forgets them, a dying window frees them),  * and only reports. */ sta...` |
| `elf_load` | function | `kernel/loader.c:138` | `void *elf_load(void *data, unsigned size, void **base_out)` |
| `elf_load_fail` | function | `kernel/loader.c:130` | `static void elf_load_fail(void *base, void **sec_addrs, const char *why)` |
| `elf_name_copy` | function | `kernel/loader.c:116` | `static void elf_name_copy(char *out, unsigned out_cap, const char *tab,                          ...` |
| `elf_note_pad` | function | `kernel/loader.c:1074` | `static unsigned long elf_note_pad(unsigned long n)` |
| `elf_sign_note_find` | function | `kernel/loader.c:1110` | `static int elf_sign_note_find(const unsigned char *img, unsigned size,                           ...` |
| `elf_sign_note_span` | function | `kernel/loader.c:1085` | `static int elf_sign_note_span(const unsigned char *img, unsigned long off,                       ...` |
| `elf_sign_section_find` | function | `kernel/loader.c:1134` | `static int elf_sign_section_find(const unsigned char *img, unsigned size,                        ...` |
| `elf_sign_u32` | function | `kernel/loader.c:1183` | `static void elf_sign_u32(ed_sha *c, unsigned v)` |
| `elf_sign_u64` | function | `kernel/loader.c:1174` | `static void elf_sign_u64(ed_sha *c, unsigned long v)` |
| `elf_static_end` | function | `kernel/loader.c:1460` | `unsigned long elf_static_end(const void *data)` |
| `elf_wants_process` | function | `kernel/loader.c:1434` | `int elf_wants_process(const void *data, unsigned size)` |
| `exec_initial_brk` | function | `kernel/loader.c:1476` | `unsigned long exec_initial_brk(unsigned long end)` |
| `exec_range` | struct | `kernel/loader.c:106` | `` |
| `images` | function | `kernel/loader.c:792` | `* Static images (no dynamic section, or none needed) return 0 at * once, so the legacy paths never observe a...` |
| `inodes` | function | `kernel/loader.c:383` | `* Pseudo inodes (LDSO_INO_BASE + slot) keep registry pages apart from * MiniFS inodes in the shared cache. No unload...` |
| `ldso_bind_into` | function | `kernel/loader.c:796` | `int ldso_bind_into(void *data, unsigned size, unsigned long base,         unsigned long cr3, vma_...` |
| `ldso_ensure_slot` | function | `kernel/loader.c:485` | `static int ldso_ensure_slot(const char *needed, int *slot_out)` |
| `ldso_pseudo_read` | function | `kernel/loader.c:418` | `int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len)` |
| `ldso_pseudo_stat` | function | `kernel/loader.c:404` | `int ldso_pseudo_stat(int ino, unsigned long *size_out)` |
| `ldso_read_file` | function | `kernel/loader.c:443` | `static int ldso_read_file(const char *name, unsigned char **out,         unsigned *size_out)` |
| `load_exec_elf` | function | `kernel/loader.c:1264` | `void *load_exec_elf(void *data, unsigned size)` |
| `load_exec_elf_into` | function | `kernel/loader.c:1485` | `void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3,                          u...` |
| `process` | function | `kernel/loader.c:1290` | `* atomic section: a 100 Hz tick between two segments would switch * CR3 into another process (copies landing in its...` |
| `HASH_BITS` | macro | `kernel/lz4_kernel.c:4` | `#define HASH_BITS` |
| `HASH_SIZE` | macro | `kernel/lz4_kernel.c:5` | `#define HASH_SIZE` |
| `LZ4_compressBound` | function | `kernel/lz4_kernel.c:33` | `int LZ4_compressBound(int inputSize)` |
| `LZ4_compress_default` | function | `kernel/lz4_kernel.c:40` | `int LZ4_compress_default(const char *src, char *dst, int srcSize, int dstCapacity)` |
| `LZ4_decompress_safe` | function | `kernel/lz4_kernel.c:176` | `int LZ4_decompress_safe(const char *src, char *dst, int compressedSize, int dstCapacity)` |
| `LZ4_hash` | function | `kernel/lz4_kernel.c:26` | `static unsigned int LZ4_hash(const unsigned char *p)` |
| `LZ4_read16` | function | `kernel/lz4_kernel.c:14` | `static inline unsigned int LZ4_read16(const unsigned char *p)` |
| `LZ4_read32` | function | `kernel/lz4_kernel.c:7` | `static inline unsigned int LZ4_read32(const unsigned char *p)` |
| `LZ4_write16` | function | `kernel/lz4_kernel.c:21` | `static inline void LZ4_write16(unsigned char *dst, unsigned short v)` |
| `slots` | function | `kernel/lz4_kernel.c:43` | `* runs from file writes on 16 KB proc slots (stack discipline, * CLAUDE.md). OOM returns 0 and the caller stores...` |
| `frame` | function | `kernel/minifetch.c:159` | `* frame (stack discipline, CLAUDE.md). Fail-closed on OOM. */ char (*specs)[96] = (char (*)[96])kmalloc(20 * 96);` |
| `minifetch_cfg` | struct | `kernel/minifetch.c:21` | `` |
| `minifetch_logo` | function | `kernel/minifetch.c:81` | `static void minifetch_logo(char rows[16][33])` |
| `minifetch_row` | function | `kernel/minifetch.c:57` | `static void minifetch_row(const unsigned char *img, int w, int h, int row,                       ...` |
| `minifetch_specs` | function | `kernel/minifetch.c:101` | `static int minifetch_specs(char lines[20][96])` |
| `shell_cmd_minifetch` | function | `kernel/minifetch.c:156` | `void shell_cmd_minifetch(void)` |
| `CHUNK_SIZE` | macro | `kernel/mm.c:102` | `#define CHUNK_SIZE(raw)` |
| `GUARD_BYTES` | macro | `kernel/mm.c:64` | `#define GUARD_BYTES` |
| `GUARD_FREED` | macro | `kernel/mm.c:61` | `#define GUARD_FREED` |
| `GUARD_HEAD` | macro | `kernel/mm.c:59` | `#define GUARD_HEAD` |
| `GUARD_LIVE` | macro | `kernel/mm.c:75` | `#define GUARD_LIVE` |
| `GUARD_PAD` | macro | `kernel/mm.c:62` | `#define GUARD_PAD` |
| `GUARD_SLOTS` | macro | `kernel/mm.c:63` | `#define GUARD_SLOTS` |
| `GUARD_TAIL` | macro | `kernel/mm.c:60` | `#define GUARD_TAIL` |
| `KMALLOC_REPORT_EVERY` | macro | `kernel/mm.c:37` | `#define KMALLOC_REPORT_EVERY` |
| `guard_drop` | function | `kernel/mm.c:184` | `static void guard_drop(void *ptr, unsigned long freer)` |
| `guard_evict_locked` | function | `kernel/mm.c:169` | `static unsigned long guard_evict_locked(void)` |
| `guard_head_t` | struct | `kernel/mm.c:66` | `` |
| `guard_live_add` | function | `kernel/mm.c:127` | `static void guard_live_add(guard_head_t *h, unsigned long base)` |
| `guard_new` | function | `kernel/mm.c:145` | `static void *guard_new(unsigned long size, int page, unsigned long owner)` |
| `guard_report` | function | `kernel/mm.c:81` | `static void guard_report(const char *what, unsigned long at, unsigned long base, unsigned long si...` |
| `guard_tail_ok` | function | `kernel/mm.c:95` | `static int guard_tail_ok(unsigned long at)` |
| `guard_tail_write` | function | `kernel/mm.c:90` | `static void guard_tail_write(unsigned long at)` |
| `heap_drop` | macro | `kernel/mm.c:217` | `#define heap_drop(ptr)` |
| `heap_drop` | macro | `kernel/mm.c:221` | `#define heap_drop(ptr)` |
| `heap_new` | macro | `kernel/mm.c:215` | `#define heap_new(size)` |
| `heap_new` | macro | `kernel/mm.c:219` | `#define heap_new(size)` |
| `heap_new_page` | macro | `kernel/mm.c:216` | `#define heap_new_page()` |
| `heap_new_page` | macro | `kernel/mm.c:220` | `#define heap_new_page()` |
| `kallocator_init` | function | `kernel/mm.c:19` | `void kallocator_init(void)` |
| `kcalloc` | function | `kernel/mm.c:268` | `void *kcalloc(unsigned long nmemb, unsigned long size)` |
| `kfree` | function | `kernel/mm.c:248` | `void kfree(void *ptr)` |
| `kfree_aligned` | function | `kernel/mm.c:320` | `void kfree_aligned(void *ptr)` |
| `kheap_guard_scan` | function | `kernel/mm.c:106` | `void kheap_guard_scan(long call)` |
| `kmalloc` | function | `kernel/mm.c:224` | `void *kmalloc(unsigned long size)` |
| `kmalloc_aligned` | function | `kernel/mm.c:304` | `void *kmalloc_aligned(unsigned long size, unsigned long align)` |
| `kmalloc_page` | function | `kernel/mm.c:239` | `void *kmalloc_page(void)` |
| `kmalloc_report_failure` | function | `kernel/mm.c:40` | `static void kmalloc_report_failure(unsigned long size)` |
| `krealloc` | function | `kernel/mm.c:280` | `void *krealloc(void *ptr, unsigned long size)` |
| `COW_BITS` | macro | `kernel/mm/cow.c:35` | `#define COW_BITS` |
| `COW_CAP` | macro | `kernel/mm/cow.c:36` | `#define COW_CAP` |
| `COW_EMPTY` | macro | `kernel/mm/cow.c:40` | `#define COW_EMPTY` |
| `COW_HASH_MUL` | macro | `kernel/mm/cow.c:42` | `#define COW_HASH_MUL` |
| `COW_LOAD_MAX` | macro | `kernel/mm/cow.c:38` | `#define COW_LOAD_MAX` |
| `COW_MASK` | macro | `kernel/mm/cow.c:37` | `#define COW_MASK` |
| `COW_TOMB` | macro | `kernel/mm/cow.c:41` | `#define COW_TOMB` |
| `COW_TOMB_MAX` | macro | `kernel/mm/cow.c:39` | `#define COW_TOMB_MAX` |
| `CPU` | function | `kernel/mm/cow.c:286` | `* address space down on every other CPU (tlb_shootdown in do_fork_ex). */ unsigned long cow_fork_...` |
| `PT_PTE_RW` | macro | `kernel/mm/cow.c:49` | `#define PT_PTE_RW` |
| `PT_USER_RO` | macro | `kernel/mm/cow.c:47` | `#define PT_USER_RO` |
| `PT_USER_RW_ENTRY` | macro | `kernel/mm/cow.c:48` | `#define PT_USER_RW_ENTRY` |
| `alternative` | function | `kernel/mm/cow.c:20` | `* window is one instruction wide and the alternative (no CoW) is * documented, so the trade stands. */ #include...` |
| `cow_copy_demand` | function | `kernel/mm/cow.c:167` | `static void cow_copy_demand(unsigned long pcr3, unsigned long ccr3)` |
| `cow_entry_t` | struct | `kernel/mm/cow.c:59` | `` |
| `cow_find` | function | `kernel/mm/cow.c:74` | `static int cow_find(unsigned long phys)` |
| `cow_fork_one` | function | `kernel/mm/cow.c:254` | `static void cow_fork_one(unsigned long pcr3, unsigned long va,         volatile unsigned long *ppte)` |
| `cow_page_shared` | function | `kernel/mm/cow.c:133` | `int cow_page_shared(unsigned long phys)` |
| `cow_rehash` | function | `kernel/mm/cow.c:111` | `static void cow_rehash(void)` |
| `cow_release_window` | function | `kernel/mm/cow.c:422` | `void cow_release_window(unsigned long cr3)` |
| `cow_remove` | function | `kernel/mm/cow.c:86` | `static void cow_remove(int idx)` |
| `cow_resolve` | function | `kernel/mm/cow.c:357` | `int cow_resolve(unsigned long cr3, unsigned long va)` |
| `cow_shared` | function | `kernel/mm/cow.c:465` | `int cow_shared(void)` |
| `cow_slot` | function | `kernel/mm/cow.c:69` | `static unsigned long cow_slot(unsigned long phys)` |
| `cow_table_ensure` | function | `kernel/mm/cow.c:99` | `static void cow_table_ensure(void)` |
| `cow_track` | function | `kernel/mm/cow.c:192` | `static int cow_track(unsigned long phys)` |
| `cow_walk` | function | `kernel/mm/cow.c:222` | `static void cow_walk(unsigned long cr3, cow_walk_fn fn)` |
| `private` | function | `kernel/mm/cow.c:218` | `* for every present page in a private (non-graphics) slot. Shared * graphics slots are never CoW: the compositor...` |
| `KMM_DEVICE_FLAGS` | macro | `kernel/mm/paging.c:267` | `#define KMM_DEVICE_FLAGS` |
| `KMM_DEVICE_MAX` | macro | `kernel/mm/paging.c:256` | `#define KMM_DEVICE_MAX` |
| `KMM_DEVICE_WINDOWS` | macro | `kernel/mm/paging.c:342` | `#define KMM_DEVICE_WINDOWS` |
| `KMM_MAX_IDENTITY` | macro | `kernel/mm/paging.c:260` | `#define KMM_MAX_IDENTITY` |
| `PTE` | function | `kernel/mm/paging.c:1101` | `* PTE (a cache page stays cached, but no stale writer may reach it).  * Never allocates. */ void ...` |
| `PT_OWNED_BYTES` | macro | `kernel/mm/paging.c:467` | `#define PT_OWNED_BYTES` |
| `_kernel_end` | variable | `kernel/mm/paging.c:101` | `extern char _kernel_end[];` |
| `coherent` | function | `kernel/mm/paging.c:301` | `* for memory a device reads and writes by DMA: a controller that is not cache  * coherent (and an...` |
| `explicitly` | function | `kernel/mm/paging.c:1097` | `* teardown passes the dying window explicitly (zombie-exclusive, no * lock needed). unmap == 0 drops refs only...` |
| `honest` | function | `kernel/mm/paging.c:741` | `* and invlpg keeps the local TLB honest (cross-CPU shootdown rides  * the documented T5 follow-up...` |
| `kmm_ensure_pt` | function | `kernel/mm/paging.c:277` | `static volatile unsigned long *kmm_ensure_pt(unsigned long phys)` |
| `mm_anon_fault` | function | `kernel/mm/paging.c:865` | `int mm_anon_fault(unsigned long cr3, unsigned long va, int write)` |
| `mm_anon_frame` | function | `kernel/mm/paging.c:801` | `static int mm_anon_frame(unsigned long phys)` |
| `mm_copy_user_page` | function | `kernel/mm/paging.c:1235` | `int mm_copy_user_page(unsigned long dst_cr3, unsigned long src_cr3, unsigned long va)` |
| `mm_demand_pte` | function | `kernel/mm/paging.c:790` | `unsigned long mm_demand_pte(unsigned long prot)` |
| `mm_file_break` | function | `kernel/mm/paging.c:1156` | `int mm_file_break(unsigned long cr3, unsigned long va)` |
| `mm_file_page_phys` | function | `kernel/mm/paging.c:947` | `unsigned long mm_file_page_phys(unsigned long cr3, unsigned long va)` |
| `mm_file_pte` | function | `kernel/mm/paging.c:966` | `static volatile unsigned long *mm_file_pte(unsigned long cr3,         unsigned long va)` |
| `mm_lock` | variable | `kernel/mm/paging.c:782` | `extern spinlock_t mm_lock;` |
| `mm_map_kernel_fb` | function | `kernel/mm/paging.c:79` | `static void mm_map_kernel_fb(volatile unsigned long *pdpt)` |
| `mm_map_xrgb_surface` | function | `kernel/mm/paging.c:50` | `static void mm_map_xrgb_surface(unsigned long lo, unsigned long hi)` |
| `mm_page_aligned_alloc` | function | `kernel/mm/paging.c:33` | `static unsigned char *mm_page_aligned_alloc(unsigned size,                                       ...` |
| `mm_setup_protections` | function | `kernel/mm/paging.c:93` | `void mm_setup_protections(void)` |
| `mm_user_ensure_page` | function | `kernel/mm/paging.c:711` | `int mm_user_ensure_page(unsigned long cr3, unsigned long va)` |
| `mm_user_pte_update` | function | `kernel/mm/paging.c:432` | `void mm_user_pte_update(unsigned long vaddr, int exec, unsigned long cr3)` |
| `mm_user_set_exec` | function | `kernel/mm/paging.c:452` | `void mm_user_set_exec(unsigned long start, unsigned long end, unsigned long cr3)` |
| `mt_shared_slot` | function | `kernel/mm/paging.c:641` | `static int mt_shared_slot(unsigned long pd_idx)` |
| `pt_clone_user` | function | `kernel/mm/paging.c:516` | `uint64_t pt_clone_user(uint64_t parent_cr3)` |
| `pt_clone_user_empty` | function | `kernel/mm/paging.c:654` | `unsigned long pt_clone_user_empty(void)` |
| `pt_free_user` | function | `kernel/mm/paging.c:1313` | `void pt_free_user(uint64_t cr3)` |
| `pt_owned_index` | function | `kernel/mm/paging.c:470` | `static int pt_owned_index(unsigned long phys, unsigned long *byte, unsigned *bit)` |
| `pt_page_alloc` | function | `kernel/mm/paging.c:488` | `void *pt_page_alloc(void)` |
| `pt_page_free` | function | `kernel/mm/paging.c:507` | `void pt_page_free(void *ptr)` |
| `pt_page_owned` | function | `kernel/mm/paging.c:481` | `int pt_page_owned(unsigned long phys)` |
| `tables` | function | `kernel/mm/paging.c:1096` | `* tables (munmap/mremap in caller context, under their mm_lock);` |
| `MBR_COUNT_OFF` | macro | `kernel/mm/swap.c:30` | `#define MBR_COUNT_OFF` |
| `MBR_ENTRIES` | macro | `kernel/mm/swap.c:26` | `#define MBR_ENTRIES` |
| `MBR_ENTRY_BYTES` | macro | `kernel/mm/swap.c:27` | `#define MBR_ENTRY_BYTES` |
| `MBR_SIG_OFF` | macro | `kernel/mm/swap.c:24` | `#define MBR_SIG_OFF` |
| `MBR_START_OFF` | macro | `kernel/mm/swap.c:29` | `#define MBR_START_OFF` |
| `MBR_TABLE_OFF` | macro | `kernel/mm/swap.c:25` | `#define MBR_TABLE_OFF` |
| `MBR_TYPE_OFF` | macro | `kernel/mm/swap.c:28` | `#define MBR_TYPE_OFF` |
| `MBR_TYPE_SWAP` | macro | `kernel/mm/swap.c:31` | `#define MBR_TYPE_SWAP` |
| `SWAP_CHUNK_CMP` | macro | `kernel/mm/swap.c:19` | `#define SWAP_CHUNK_CMP` |
| `SWAP_CHUNK_RAW` | macro | `kernel/mm/swap.c:18` | `#define SWAP_CHUNK_RAW` |
| `SWAP_CHUNK_SECTORS` | macro | `kernel/mm/swap.c:20` | `#define SWAP_CHUNK_SECTORS` |
| `SWAP_HDR_SECTORS` | macro | `kernel/mm/swap.c:21` | `#define SWAP_HDR_SECTORS` |
| `SWAP_MAGIC` | macro | `kernel/mm/swap.c:23` | `#define SWAP_MAGIC` |
| `SWAP_MAX_SECTORS` | macro | `kernel/mm/swap.c:22` | `#define SWAP_MAX_SECTORS` |

Next: [SYMBOLS_p14.md](SYMBOLS_p14.md)

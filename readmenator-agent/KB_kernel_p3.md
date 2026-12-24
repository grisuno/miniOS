# Subsystem: kernel (page 3 of 5)
Previous: [KB_kernel_p2.md](KB_kernel_p2.md)

## kernel/seccomp_bpf.c
- Doc: Docstring: seccomp_bpf.c -- classic BPF checker and interpreter for Linux
- Layer: utility
- Language: c
- Symbols:
  - `sbpf_opcode_ok` (function, line 17) `static int sbpf_opcode_ok(const sbpf_insn *in)`
  - `sbpf_check` (function, line 69) `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch)`
  - `sbpf_load_word` (function, line 114) `static unsigned int sbpf_load_word(const sbpf_data *d, unsigned off)`
  - `sbpf_run` (function, line 120) `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d)`
  - `sbpf_action_rank` (function, line 194) `int sbpf_action_rank(unsigned int action)`
  - `SBPF_OP_MASK` (macro, line 8) `#define SBPF_OP_MASK`
  - `SBPF_SRC_MASK` (macro, line 9) `#define SBPF_SRC_MASK`
  - `SBPF_SIZE_MASK` (macro, line 10) `#define SBPF_SIZE_MASK`
  - `SBPF_MODE_MASK` (macro, line 11) `#define SBPF_MODE_MASK`
  - `SBPF_RVAL_MASK` (macro, line 12) `#define SBPF_RVAL_MASK`
  - `SBPF_MISC_MASK` (macro, line 13) `#define SBPF_MISC_MASK`
  - `SBPF_MEM_ALL` (macro, line 14) `#define SBPF_MEM_ALL`
- Depends on: `headers/seccomp_bpf.h`

## kernel/select.c
- Doc: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- Layer: utility
- Language: c
- Symbols:
  - `select_timeout_ms` (function, line 35) `static int select_timeout_ms(const long *t, int pselect, long *out)`
  - `SELECT_EINVAL` (macro, line 12) `#define SELECT_EINVAL`
  - `SELECT_ENOMEM` (macro, line 13) `#define SELECT_ENOMEM`
  - `SELECT_EBADF` (macro, line 14) `#define SELECT_EBADF`
  - `SELECT_NFDS_MAX` (macro, line 24) `#define SELECT_NFDS_MAX`
  - `SELECT_TIMEVAL_BYTES` (macro, line 25) `#define SELECT_TIMEVAL_BYTES`
  - `SELECT_TIMESPEC_BYTES` (macro, line 26) `#define SELECT_TIMESPEC_BYTES`
  - `SELECT_TIMEOUT_MS_MAX` (macro, line 29) `#define SELECT_TIMEOUT_MS_MAX`
- Depends on: `headers/net.h`, `headers/sanitize.h`, `headers/select_map.h`, `headers/syscalls_desktop.h`
- Imported by: `mcp/mcp_dbg_driver.py`, `mcp/mcp_dogfood.py`, `mcp/test_minios_mcp.py`, `progs/src/lxsel.c`, `progs/src/test_py.py`, `tls_test.c`, `tools/boot_wl.py`, `tools/gdb_repro.py`, `tools/minios_cli.py`, `tools/minios_gui.py`, `tools/repro_gui.py`

## kernel/serial.c
- Doc: COM1 16550 UART driver.
- Layer: utility
- Language: c
- Symbols:
  - `serial_init` (function, line 20) `void serial_init(void)`
  - `serial_tx_ready` (function, line 30) `static int serial_tx_ready(void)`
  - `serial_rx_ready` (function, line 31) `static int serial_rx_ready(void)`
  - `serial_putc` (function, line 33) `void serial_putc(char c)`
  - `serial_e_count` (function, line 38) `unsigned long serial_e_count(void)`
  - `serial_puts` (function, line 40) `void serial_puts(const char *s)`
  - `serial_available` (function, line 42) `int serial_available(void)`
  - `serial_getc` (function, line 44) `int serial_getc(void)`
  - `COM1` (macro, line 18) `#define COM1`
- Depends on: `headers/sched.h`

## kernel/settings.c
- Doc: Docstring: settings.c - live system settings (docs/spec/desktop.md).
- Layer: infrastructure
- Language: c
- Symbols:
  - `get_resolution` (function, line 39) `static int get_resolution(void)`
  - `set_resolution` (function, line 40) `static void set_resolution(int v)`
  - `get_effects` (function, line 42) `static int get_effects(void)`
  - `get_volume` (function, line 43) `static int get_volume(void)`
  - `set_volume` (function, line 44) `static void set_volume(int v)`
  - `get_clock` (function, line 45) `static int get_clock(void)`
  - `set_clock` (function, line 46) `static void set_clock(int v)`
  - `get_offset` (function, line 47) `static int get_offset(void)`
  - `set_offset` (function, line 48) `static void set_offset(int v)`
  - `get_speed` (function, line 49) `static int get_speed(void)`
  - `set_speed` (function, line 50) `static void set_speed(int v)`
  - `get_keyboard` (function, line 51) `static int get_keyboard(void)`
  - `set_keyboard` (function, line 52) `static void set_keyboard(int v)`
  - `set_layout` (function, line 53) `static void set_layout(int v)`
  - `get_layout` (function, line 55) `static int get_layout(void)`
  - `get_seconds` (function, line 60) `static int get_seconds(void)`
  - `set_seconds` (function, line 61) `static void set_seconds(int v)`
  - `get_date` (function, line 62) `static int get_date(void)`
  - `set_date` (function, line 63) `static void set_date(int v)`
  - `get_left` (function, line 64) `static int get_left(void)`
  - `set_left` (function, line 65) `static void set_left(int v)`
  - `get_natural` (function, line 66) `static int get_natural(void)`
  - `set_natural` (function, line 67) `static void set_natural(int v)`
  - `get_terminal_size` (function, line 68) `static int get_terminal_size(void)`
  - `set_terminal_size` (function, line 69) `static void set_terminal_size(int v)`
  - `get_name_server` (function, line 77) `static int get_name_server(void)`
  - `set_name_server` (function, line 79) `static void set_name_server(int v)`
  - `settings_clock_chars` (function, line 113) `int settings_clock_chars(void)`
  - `settings_clock_text` (function, line 118) `int settings_clock_text(char *out)`
  - `settings_pointer_buttons` (function, line 137) `int settings_pointer_buttons(int buttons)`
  - `settings_pointer_wheel` (function, line 143) `int settings_pointer_wheel(int ticks)`
  - `settings_pointer_scale` (function, line 147) `int settings_pointer_scale(int axis, int delta)`
  - `settings_describe` (function, line 154) `int settings_describe(int id, char *out)`
  - `settings_get` (function, line 164) `int settings_get(int id, char *value)`
  - `settings_set` (function, line 172) `int settings_set(const char *key, const char *value)`
  - `settings_render` (function, line 186) `static unsigned settings_render(char *out)`
  - `settings_init` (function, line 198) `void settings_init(void)`
  - `settings_poll` (function, line 228) `void settings_poll(int now)`
  - `SETTINGS_FILE_MAX` (macro, line 15) `#define SETTINGS_FILE_MAX`
  - `SETTINGS_POLL_TICKS` (macro, line 16) `#define SETTINGS_POLL_TICKS`
  - `POINTER_BASE` (macro, line 17) `#define POINTER_BASE`
  - `PERCENT` (macro, line 18) `#define PERCENT`
  - `BUTTON_LEFT` (macro, line 19) `#define BUTTON_LEFT`
  - `BUTTON_RIGHT` (macro, line 20) `#define BUTTON_RIGHT`
  - `CLOCK_TIME_CHARS` (macro, line 21) `#define CLOCK_TIME_CHARS`
  - `CLOCK_SECONDS_CHARS` (macro, line 22) `#define CLOCK_SECONDS_CHARS`
  - `CLOCK_HALF_CHARS` (macro, line 23) `#define CLOCK_HALF_CHARS`
  - `CLOCK_DATE_CHARS` (macro, line 24) `#define CLOCK_DATE_CHARS`
- Depends on: `headers/drivers/kbd.h`, `headers/minifs.h`, `headers/net/net_config.h`, `headers/pcspk.h`, `headers/rtc.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/vga_fb.h`, `headers/wm_layout.h`

## kernel/shell.c
- Doc: ShellRunDir: Runnable-file lookup: a bare name is mapped to a toolchain directory by its suffix...
- Layer: utility
- Language: c
- Symbols:
  - `job_row` (struct, line 2216)
  - `ps_row` (struct, line 3970)
  - `ShellRunDir` (struct, line 73)
  - `shell_queue_launch` (function, line 99) `void shell_queue_launch(const char *cmd)`
  - `shell_readline_active` (function, line 127) `int shell_readline_active(void)`
  - `shell_focus_park` (function, line 128) `void shell_focus_park(void)`
  - `shell_focus_restore` (function, line 133) `void shell_focus_restore(void)`
  - `shell_prompt` (function, line 160) `static void shell_prompt(void)`
  - `shell_parse_vol` (function, line 170) `static int shell_parse_vol(const char *s, unsigned *out)`
  - `shell_readline_buf` (function, line 196) `void shell_readline_buf(char *buf, int size)`
  - `shell_name_base` (function, line 225) `static const char *shell_name_base(const char *path)`
  - `shell_login_post` (function, line 241) `int shell_login_post(const cred_t *c)`
  - `shell_session_begin` (function, line 248) `static void shell_session_begin(void)`
  - `shell_session_end` (function, line 257) `static void shell_session_end(void)`
  - `shell_complete_tier` (function, line 281) `static int shell_complete_tier(const char *nm)`
  - `shell_complete_replace` (function, line 293) `static void shell_complete_replace(char *buf, int size, int *pos,
                               ...`
  - `shell_complete_minifs_arg` (function, line 314) `static void shell_complete_minifs_arg(const char *word, unsigned long wlen,
                     ...`
  - `shell_readline` (function, line 381) `static void shell_readline(void)`
  - `shell_hist_show` (function, line 389) `static void shell_hist_show(char *buf, int size, int *pos, const char *text)`
  - `shell_line_repaint` (function, line 411) `static void shell_line_repaint(char *buf, int size, int pos)`
  - `shell_line_insert` (function, line 424) `static void shell_line_insert(char *buf, int size, int *pos, char c)`
  - `shell_line_backspace` (function, line 433) `static void shell_line_backspace(char *buf, int size, int *pos)`
  - `shell_line_delete` (function, line 441) `static void shell_line_delete(char *buf, int size, int *pos)`
  - `shell_line_kill_front` (function, line 448) `static void shell_line_kill_front(char *buf, int size, int *pos)`
  - `shell_line_kill_tail` (function, line 455) `static void shell_line_kill_tail(char *buf, int size, int *pos)`
  - `shell_line_kill_word` (function, line 460) `static void shell_line_kill_word(char *buf, int size, int *pos)`
  - `shell_hist_newest_match` (function, line 472) `static int shell_hist_newest_match(const char *prefix, unsigned long plen)`
  - `line` (function, line 489) `* to the live line (handled by the caller resetting shell_hist_idx). */
static void shell_hist_na...`
  - `shell_readline_hist` (function, line 534) `static void shell_readline_hist(char *buf, int size)`
  - `shell_parse` (function, line 874) `int shell_parse(char *line, char **argv, int max_args)`
  - `shell_run_init` (function, line 915) `static void shell_run_init(void)`
  - `shell_run` (function, line 954) `void shell_run(void)`
  - `shell_load` (function, line 1027) `static int shell_load(const char *fname, char *progname_out, void **entry_out)`
  - `shell_cmd_set` (function, line 1091) `static void shell_cmd_set(int argc, char **argv)`
  - `shell_cmd_poweroff` (function, line 1115) `static void shell_cmd_poweroff(void)`
  - `shell_cmd_reboot` (function, line 1123) `static void shell_cmd_reboot(void)`
  - `shell_run_dir_for` (function, line 1139) `static const ShellRunDir *shell_run_dir_for(const char *name)`
  - `shell_file_is_real` (function, line 1157) `static int shell_file_is_real(const char *resolved)`
  - `shell_resolve_run` (function, line 1169) `static int shell_resolve_run(const char *name, char *out, unsigned cap)`
  - `etrel_path_trusted` (function, line 1211) `static int etrel_path_trusted(const char *full)`
  - `shell_run_elf_buf_path` (function, line 1251) `static int shell_run_elf_buf_path(const char *data, unsigned size, int argc,
                    ...`
  - `shell_run_elf_file` (function, line 1284) `static int shell_run_elf_file(const char *full, int argc, char **argv)`
  - `shell_run_elf_minifs` (function, line 1297) `static int shell_run_elf_minifs(const char *name, int argc, char **argv)`
  - `shell_run_cvm` (function, line 1354) `static int shell_run_cvm(const char *full, int argc, char **argv)`
  - `shell_run_file` (function, line 1390) `static int shell_run_file(const char *name, int argc, char **argv)`
  - `shell_read_elf_bytes` (function, line 1434) `int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size)`
  - `code` (function, line 1499) `* the last exit code (130 when interrupted). */
/* 1 when pid is alive and stopped (job control),...`
  - `shell_wait_fg` (function, line 1510) `static int shell_wait_fg(int *pids, int n, int kill_on_int)`
  - `shell_cmd_mrun` (function, line 1582) `static void shell_cmd_mrun(int argc, char **argv)`
  - `shell_run_bg` (function, line 1631) `static void shell_run_bg(const char *name, int argc, char **argv)`
  - `desktop_path` (function, line 1675) `static void desktop_path(const char *name, char *dst, unsigned cap)`
  - `desktop_flag` (function, line 1684) `static void desktop_flag(const char *name)`
  - `desktop_flag_on` (function, line 1694) `static int desktop_flag_on(const char *name)`
  - `flows` (function, line 1708) `* and external flows (make wl) set it themselves. */
static void desktop_unflag(const char *name)`
  - `desktop_srv_alive` (function, line 1716) `static int desktop_srv_alive(void)`
  - `shell_cmd_desktop` (function, line 1732) `static void shell_cmd_desktop(int argc, char **argv)`
  - `shell_run_any` (function, line 1797) `int shell_run_any(const char *name, int argc, char **argv)`
  - `gfx_parse_int` (function, line 1870) `static int gfx_parse_int(const char *s, int *out)`
  - `shell_cmd_gfx` (function, line 1887) `static void shell_cmd_gfx(int argc, char **argv)`
  - `shell_cmd_wm` (function, line 2039) `static void shell_cmd_wm(int argc, char **argv)`
  - `tree` (function, line 2201) `* tree (mmap-heavy jobs stay best-effort), legacy blocking `run` ignores
 * Ctrl+C (it never poll...`
  - `shell_cmd_jobs` (function, line 2215) `static void shell_cmd_jobs(void)`
  - `shell_has_child` (function, line 2244) `static int shell_has_child(int pid)`
  - `shell_cmd_wait` (function, line 2254) `static void shell_cmd_wait(int argc, char **argv)`
  - `shell_cmd_kill` (function, line 2289) `static void shell_cmd_kill(int argc, char **argv)`
  - `shell_cmd_mem` (function, line 2312) `static void shell_cmd_mem(void)`
  - `VMA` (function, line 2345) `* plus the live VMA (mmap) tree. The walk is bounded (64-deep explicit
 * stack, 128 regions prin...`
  - `to` (function, line 2419) `* actually trap to (brk/mmap/munmap/mprotect) and says so up front. */
static void shell_cmd_trac...`
  - `shell_parse_u64` (function, line 2488) `static int shell_parse_u64(const char *s, unsigned long *out)`
  - `shell_parse_long` (function, line 2504) `int shell_parse_long(const char *s, long *out)`
  - `shell_parse_pid` (function, line 2525) `int shell_parse_pid(const char *s, int min_pid, int *out)`
  - `shell_cmd_gdb` (function, line 2540) `static void shell_cmd_gdb(int argc, char **argv)`
  - `shell_cmd_hash` (function, line 2583) `static void shell_cmd_hash(int argc, char **argv)`
  - `shell_resolve_arg` (function, line 2602) `static int shell_resolve_arg(const char *cmd, const char *arg,
                             const...`
  - `shell_httpd_one` (function, line 2708) `static void shell_httpd_one(int child, const char *root)`
  - `shell_httpd_serve` (function, line 2793) `static void shell_httpd_serve(unsigned short port, const char *root,
        int max_conn)`
  - `shell_cross_ls` (function, line 2960) `static void shell_cross_ls(const char *drv, const char *imgarg,
                           const ...`
  - `shell_cross_cat` (function, line 3001) `static void shell_cross_cat(const char *drv, const char *imgarg,
                            cons...`
  - `shell_exec_builtin` (function, line 3043) `void shell_exec_builtin(int argc, char **argv)`
  - `driver` (function, line 3514) `* stream through the fat: VFS driver ("img:fatpath" per open,
     * registered at boot beside me...`
  - `shell_is_pipe_tok` (function, line 4360) `static int shell_is_pipe_tok(const char *a)`
  - `shell_run_stage` (function, line 4399) `static char *shell_run_stage(char **sargv, int sargc,
        const char *input, unsigned long in...`
  - `shell_run_pipeline` (function, line 163) `static int shell_run_pipeline(char **argv, int argc, const char *redir_path, int redir_append, int redirected);`
  - `text` (function, line 637) `* swallowed the sequence as plain text ("5~" in the * line) and the history was unreachable from the * prompt. */...`
  - `root` (function, line 708) `* MiniFS root (where the big ELFs live under bare names), * and only the highest-priority non-empty tier is kept. An...`
  - `desktop_unflag` (function, line 908) `static void desktop_unflag(const char *name);`
  - `window` (function, line 1427) `* window (proc_spawn_elf) and waits for all of them. The 100 Hz timer * preempts the BSP across the READY set, so...`
  - `this` (function, line 1662) `* boot into the tiled Wayland desktop: every NK app started after * this (paint, vedit, file, nuklear, doomedit...`
  - `context` (function, line 1824) `* ISR context (which corrupts the running program's state) or * nesting a second foreground run inside the wait. */...`
  - `terminal` (function, line 3123) `* sequence clears serial consoles and is swallowed without * garbage by the framebuffer terminal (vedit pattern). */...`
  - `frame` (function, line 3972) `* not live in this frame (stack discipline, CLAUDE.md). */ struct ps_row *snap = (struct ps_row...`
  - `stdout` (function, line 4348) `* the pipe exactly like stdout (`2>` is an alias of `>`). * Per-stage `exit code:` lines report to the console...`
  - `CLOCK_PROBE_US` (macro, line 33) `#define CLOCK_PROBE_US`
  - `CLOCK_HZ_MIN` (macro, line 34) `#define CLOCK_HZ_MIN`
  - `CLOCK_HZ_MAX` (macro, line 35) `#define CLOCK_HZ_MAX`
  - `XXH_STATIC_LINKING_ONLY` (macro, line 37) `#define XXH_STATIC_LINKING_ONLY`
  - `SHELL_CVM_INTERP` (macro, line 65) `#define SHELL_CVM_INTERP`
  - `SHELL_RUN_DIRS` (macro, line 84) `#define SHELL_RUN_DIRS`
  - `SHELL_HIST_MAX` (macro, line 110) `#define SHELL_HIST_MAX`
  - `SHELL_BUILTIN_COUNT` (macro, line 275) `#define SHELL_BUILTIN_COUNT`
  - `HTTPD_REQ_CAP` (macro, line 2701) `#define HTTPD_REQ_CAP`
  - `HTTPD_IO_CHUNK` (macro, line 2702) `#define HTTPD_IO_CHUNK`
  - `SHELL_LS_CAP` (macro, line 2959) `#define SHELL_LS_CAP`
  - `PIPE_HOP_MAX` (macro, line 4358) `#define PIPE_HOP_MAX`
- Depends on: `headers/acpi_hw.h`, `headers/drivers/ahci.h`, `headers/drivers/kbd.h`, `headers/drivers/nvme.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/virtio_net.h`, `headers/drivers/xhci.h`, `headers/editor.h`, `headers/ext4.h`, `headers/fat32.h`, `headers/httpd.h`, `headers/kernel/console_in.h`, `headers/ksignal.h`, `headers/minifetch.h`, `headers/minifs.h`, `headers/net.h`, `headers/net/net_config.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/proc_sec.h`, `headers/rtc.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/shell.h`, `headers/smp.h`, `headers/spawn.h`, `headers/startmenu.h`, `headers/tlb.h`, `headers/tty.h`, `headers/vga_fb.h`, `headers/wm_layout.h`, `headers/wm_notify.h`, `headers/zip.h`

## kernel/signal.c
- Doc: Docstring: signal.c -- per-process signal state and Linux ABI delivery.
- Layer: utility
- Language: c
- Symbols:
  - `sig_shared` (struct, line 25)
  - `sigstate` (struct, line 33)
  - `refcount` (type_alias, line 24) `typedef struct sig_shared { int refcount;`
  - `sig_shared_alloc` (function, line 44) `static sig_shared_t *sig_shared_alloc(void)`
  - `sigstate_alloc` (function, line 52) `static struct sigstate *sigstate_alloc(void)`
  - `sig_shared_release` (function, line 65) `static void sig_shared_release(sig_shared_t *sh)`
  - `sigstate_release` (function, line 69) `void sigstate_release(struct sigstate *st)`
  - `sigstate_fork` (function, line 76) `struct sigstate *sigstate_fork(struct sigstate *parent)`
  - `sigstate_share` (function, line 95) `struct sigstate *sigstate_share(struct sigstate *parent)`
  - `sigstate_exec` (function, line 109) `void sigstate_exec(struct sigstate *st)`
  - `sigstate_ensure_locked` (function, line 122) `static struct sigstate *sigstate_ensure_locked(proc_t *p)`
  - `signal_terminate_self` (function, line 138) `static void signal_terminate_self(int sig)`
  - `signal_stop_self` (function, line 146) `static void signal_stop_self(int sig)`
  - `signal_send` (function, line 174) `int signal_send(int pid, int sig)`
  - `signal_send_pgrp` (function, line 222) `int signal_send_pgrp(int pgid, int sig)`
  - `signal_pending_current` (function, line 243) `int signal_pending_current(void)`
  - `signal_build_frame` (function, line 263) `static int signal_build_frame(syscall_frame_t *f, int sig, uint64_t handler,
                    ...`
  - `signal_deliver_at_return` (function, line 319) `void signal_deliver_at_return(void)`
  - `sys_linux_sigaction` (function, line 367) `long sys_linux_sigaction(long a1, long a2, long a3, long a4,
                         long a5, lo...`
  - `sys_linux_sigprocmask` (function, line 413) `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4,
                           long a5...`
  - `sys_linux_sigreturn` (function, line 451) `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6)`
  - `SIGSTATE_EFAULT` (macro, line 39) `#define SIGSTATE_EFAULT`
  - `SIGSTATE_EINVAL` (macro, line 40) `#define SIGSTATE_EINVAL`
  - `SIGSTATE_ESRCH` (macro, line 41) `#define SIGSTATE_ESRCH`
  - `SIGSTATE_ENOMEM` (macro, line 42) `#define SIGSTATE_ENOMEM`
- Depends on: `headers/ksignal.h`, `headers/sanitize.h`, `headers/sched.h`
- Imported by: `mcp/minios_mcp.py`, `progs/arm64/a64proc.c`, `progs/src/lxabi.c`

## kernel/spawn.c
- Doc: Docstring: Save the caller shared-window view into ctx.
- Layer: utility
- Language: c
- Symbols:
  - `spawn_backup` (function, line 12) `int spawn_backup(spawn_ctx_t *ctx)`
  - `spawn_restore` (function, line 39) `void spawn_restore(spawn_ctx_t *ctx)`
  - `spawn_free_argv` (function, line 88) `void spawn_free_argv(char **kargv, int argc)`
  - `spawn_copy_argv` (function, line 100) `char **spawn_copy_argv(int argc, const char **uargv)`
  - `spawn_validate_argv` (function, line 144) `int spawn_validate_argv(int argc, const char **uargv)`
  - `spawn_load_image` (function, line 162) `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out)`
  - `spawn_image_owner` (function, line 205) `int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid,
                      u...`
  - `spawn_run_rel` (function, line 235) `static int spawn_run_rel(const char *resolved, const char *redirect,
                         uns...`
  - `spawn_run_exec` (function, line 261) `static int spawn_run_exec(const char *resolved, const char *redirect,
                           ...`
  - `spawn_execute` (function, line 307) `int spawn_execute(const char *resolved, const char *redirect,
                  unsigned char *da...`
- Depends on: `headers/arch/x86/msr.h`, `headers/arena.h`, `headers/minifs.h`, `headers/perm.h`, `headers/sched.h`, `headers/spawn.h`, `headers/vga_fb.h`, `headers/vma.h`

## kernel/startmenu.c
- Doc: Docstring: startmenu.c -- draws and drives the start menu
- Layer: utility
- Language: c
- Symbols:
  - `startmenu_is_open` (function, line 47) `int startmenu_is_open(void)`
  - `startmenu_init` (function, line 51) `void startmenu_init(void)`
  - `startmenu_icon` (function, line 74) `const unsigned char *startmenu_icon(const char *name)`
  - `sm_refilter` (function, line 81) `static void sm_refilter(void)`
  - `sm_place` (function, line 87) `static int sm_place(sm_layout_t *l)`
  - `sm_fill` (function, line 92) `static void sm_fill(int x, int y, int w, int h, unsigned long rgb)`
  - `sm_icon` (function, line 98) `static void sm_icon(int x, int y, const unsigned char *px)`
  - `sm_draw_search` (function, line 112) `static void sm_draw_search(const sm_layout_t *l, int th)`
  - `sm_draw_rows` (function, line 125) `static void sm_draw_rows(const sm_layout_t *l, int th)`
  - `sm_draw_footer` (function, line 149) `static void sm_draw_footer(const sm_layout_t *l, int th)`
  - `startmenu_draw` (function, line 162) `void startmenu_draw(void)`
  - `sm_repaint` (function, line 174) `static void sm_repaint(void)`
  - `startmenu_close` (function, line 180) `void startmenu_close(void)`
  - `startmenu_toggle` (function, line 186) `void startmenu_toggle(void)`
  - `sm_choose` (function, line 204) `static void sm_choose(const char *cmd)`
  - `startmenu_take` (function, line 215) `int startmenu_take(char *out, int cap)`
  - `sm_move` (function, line 223) `static void sm_move(int delta, int rows)`
  - `startmenu_key` (function, line 228) `void startmenu_key(int key)`
  - `startmenu_pointer` (function, line 256) `void startmenu_pointer(int x, int y, int wheel, int click)`
  - `startmenu_report` (function, line 290) `void startmenu_report(void)`
  - `SM_CATALOGUE` (macro, line 16) `#define SM_CATALOGUE`
  - `SM_LINE_LEN` (macro, line 17) `#define SM_LINE_LEN`
  - `SM_ICON_PX` (macro, line 18) `#define SM_ICON_PX`
  - `SM_ICON_SRC` (macro, line 19) `#define SM_ICON_SRC`
  - `SM_RGB_PANEL` (macro, line 20) `#define SM_RGB_PANEL`
  - `SM_RGB_FIELD` (macro, line 21) `#define SM_RGB_FIELD`
  - `SM_RGB_EDGE` (macro, line 22) `#define SM_RGB_EDGE`
  - `SM_RGB_SELECT` (macro, line 23) `#define SM_RGB_SELECT`
  - `SM_RGB_TEXT` (macro, line 24) `#define SM_RGB_TEXT`
  - `SM_RGB_DIM` (macro, line 25) `#define SM_RGB_DIM`
  - `SM_WHEEL_ROWS` (macro, line 26) `#define SM_WHEEL_ROWS`
- Depends on: `headers/startmenu.h`, `headers/startmenu_model.h`, `headers/ui_font.h`, `headers/vga_fb.h`

## kernel/string.c
- Doc: Kernel string and memory functions.
- Layer: utility
- Language: c
- Symbols:
  - `kstrlen` (function, line 17) `unsigned long kstrlen(const char *s)`
  - `kstrcpy` (function, line 23) `char *kstrcpy(char *dst, const char *src)`
  - `kstrncpy` (function, line 29) `char *kstrncpy(char *dst, const char *src, unsigned long n)`
  - `kstrncat` (function, line 35) `char *kstrncat(char *dst, const char *src, unsigned long n)`
  - `kstrcmp` (function, line 43) `int kstrcmp(const char *a, const char *b)`
  - `kstrncmp` (function, line 48) `int kstrncmp(const char *a, const char *b, unsigned long n)`
  - `kstrchr` (function, line 53) `char *kstrchr(const char *s, int c)`
  - `kstrstr` (function, line 58) `char *kstrstr(const char *hay, const char *ndl)`
  - `kmemcpy` (function, line 84) `NO_LOOP_IDIOM void *kmemcpy(void *dst, const void *src, unsigned long n)`
  - `kmemset` (function, line 95) `NO_LOOP_IDIOM void *kmemset(void *dst, int c, unsigned long n)`
  - `kmemcmp` (function, line 105) `int kmemcmp(const void *a, const void *b, unsigned long n)`
  - `kmemmove` (function, line 111) `NO_LOOP_IDIOM void *kmemmove(void *dst, const void *src, unsigned long n)`
  - `memcpy` (function, line 123) `void *memcpy(void *dst, const void *src, unsigned long n)`
  - `memmove` (function, line 127) `void *memmove(void *dst, const void *src, unsigned long n)`
  - `memset` (function, line 131) `void *memset(void *dst, int c, unsigned long n)`
  - `memcmp` (function, line 135) `int memcmp(const void *a, const void *b, unsigned long n)`
  - `katol` (function, line 139) `long katol(const char *s)`
  - `NO_LOOP_IDIOM` (macro, line 69) `#define NO_LOOP_IDIOM`
  - `NO_LOOP_IDIOM` (macro, line 71) `#define NO_LOOP_IDIOM`
  - `BULK_MIN` (macro, line 77) `#define BULK_MIN`
  - `BYTE_LANES` (macro, line 79) `#define BYTE_LANES`

## kernel/symtab.c
- Layer: utility
- Language: c
- Symbols:
  - `k_register_symbol` (function, line 10) `void k_register_symbol(const char *name, void *addr)`
  - `ksym_resolve` (function, line 18) `void *ksym_resolve(const char *name)`
  - `kprog_slot` (function, line 34) `KProg *kprog_slot(const char *name)`
  - `kprog_lookup` (function, line 42) `KProg *kprog_lookup(const char *name)`
  - `k_register_program` (function, line 49) `void k_register_program(const char *name, prog_entry_t entry)`
  - `k_register_process` (function, line 57) `void k_register_process(const char *name, void *proc_entry)`
  - `k_spawn` (function, line 65) `int k_spawn(const char *name, int argc, char **argv)`

## kernel/sync.c
- Doc: Blocking synchronization primitives (roadmap Phase 3.1).
- Layer: utility
- Language: c
- Symbols:
  - `wq_init` (function, line 29) `void wq_init(wait_queue_t *q)`
  - `sleep_on` (function, line 35) `void sleep_on(wait_queue_t *q)`
  - `wake_up` (function, line 56) `int wake_up(wait_queue_t *q)`
  - `wake_up_all` (function, line 72) `int wake_up_all(wait_queue_t *q)`
  - `mutex_init` (function, line 78) `void mutex_init(mutex_t *m)`
  - `pi_valid` (function, line 95) `static int pi_valid(int pid)`
  - `pi_set_base` (function, line 101) `void pi_set_base(int pid, int prio)`
  - `pi_get_eff` (function, line 110) `int pi_get_eff(int pid)`
  - `pi_recompute` (function, line 115) `static void pi_recompute(int pid)`
  - `pi_boost` (function, line 126) `static void pi_boost(int waiter, int owner)`
  - `mutex_lock` (function, line 152) `void mutex_lock(mutex_t *m)`
  - `mutex_trylock` (function, line 172) `int mutex_trylock(mutex_t *m)`
  - `mutex_unlock` (function, line 188) `void mutex_unlock(mutex_t *m)`
  - `sem_init` (function, line 209) `void sem_init(sem_t *s, int value)`
  - `sem_wait` (function, line 215) `void sem_wait(sem_t *s)`
  - `sem_post` (function, line 229) `void sem_post(sem_t *s)`
  - `cond_init` (function, line 237) `void cond_init(cond_t *c)`
  - `cond_wait` (function, line 241) `void cond_wait(cond_t *c, mutex_t *m)`
  - `cond_signal` (function, line 247) `void cond_signal(cond_t *c)`
  - `cond_broadcast` (function, line 251) `void cond_broadcast(cond_t *c)`
  - `rwlock_init` (function, line 255) `void rwlock_init(rwlock_t *rw)`
  - `rwlock_read_trylock` (function, line 263) `int rwlock_read_trylock(rwlock_t *rw)`
  - `rwlock_write_trylock` (function, line 277) `int rwlock_write_trylock(rwlock_t *rw)`
  - `rwlock_read_lock` (function, line 289) `void rwlock_read_lock(rwlock_t *rw)`
  - `rwlock_read_unlock` (function, line 296) `void rwlock_read_unlock(rwlock_t *rw)`
  - `rwlock_write_lock` (function, line 306) `void rwlock_write_lock(rwlock_t *rw)`
  - `rwlock_write_unlock` (function, line 328) `void rwlock_write_unlock(rwlock_t *rw)`
  - `t_cur_pid` (variable, line 26) `extern int t_cur_pid;`
- Depends on: `headers/sync.h`


Next: [KB_kernel_p4.md](KB_kernel_p4.md)

# Symbols (page 15 of 36)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `settings_describe` | function | `kernel/settings.c:154` | `int settings_describe(int id, char *out)` |
| `settings_get` | function | `kernel/settings.c:164` | `int settings_get(int id, char *value)` |
| `settings_init` | function | `kernel/settings.c:198` | `void settings_init(void)` |
| `settings_pointer_buttons` | function | `kernel/settings.c:137` | `int settings_pointer_buttons(int buttons)` |
| `settings_pointer_scale` | function | `kernel/settings.c:147` | `int settings_pointer_scale(int axis, int delta)` |
| `settings_pointer_wheel` | function | `kernel/settings.c:143` | `int settings_pointer_wheel(int ticks)` |
| `settings_poll` | function | `kernel/settings.c:228` | `void settings_poll(int now)` |
| `settings_render` | function | `kernel/settings.c:186` | `static unsigned settings_render(char *out)` |
| `settings_set` | function | `kernel/settings.c:172` | `int settings_set(const char *key, const char *value)` |
| `CLOCK_HZ_MAX` | macro | `kernel/shell.c:35` | `#define CLOCK_HZ_MAX` |
| `CLOCK_HZ_MIN` | macro | `kernel/shell.c:34` | `#define CLOCK_HZ_MIN` |
| `CLOCK_PROBE_US` | macro | `kernel/shell.c:33` | `#define CLOCK_PROBE_US` |
| `HTTPD_IO_CHUNK` | macro | `kernel/shell.c:2721` | `#define HTTPD_IO_CHUNK` |
| `HTTPD_REQ_CAP` | macro | `kernel/shell.c:2720` | `#define HTTPD_REQ_CAP` |
| `PIPE_HOP_MAX` | macro | `kernel/shell.c:4378` | `#define PIPE_HOP_MAX` |
| `SHELL_BUILTIN_COUNT` | macro | `kernel/shell.c:275` | `#define SHELL_BUILTIN_COUNT` |
| `SHELL_CVM_INTERP` | macro | `kernel/shell.c:65` | `#define SHELL_CVM_INTERP` |
| `SHELL_HIST_MAX` | macro | `kernel/shell.c:110` | `#define SHELL_HIST_MAX` |
| `SHELL_LS_CAP` | macro | `kernel/shell.c:2978` | `#define SHELL_LS_CAP` |
| `SHELL_RUN_DIRS` | macro | `kernel/shell.c:84` | `#define SHELL_RUN_DIRS` |
| `ShellRunDir` | struct | `kernel/shell.c:73` | `` |
| `VMA` | function | `kernel/shell.c:2364` | `* plus the live VMA (mmap) tree. The walk is bounded (64-deep explicit  * stack, 128 regions prin...` |
| `XXH_STATIC_LINKING_ONLY` | macro | `kernel/shell.c:37` | `#define XXH_STATIC_LINKING_ONLY` |
| `code` | function | `kernel/shell.c:1518` | `* the last exit code (130 when interrupted). */ /* 1 when pid is alive and stopped (job control),...` |
| `context` | function | `kernel/shell.c:1843` | `* ISR context (which corrupts the running program's state) or * nesting a second foreground run inside the wait. */...` |
| `desktop_flag` | function | `kernel/shell.c:1703` | `static void desktop_flag(const char *name)` |
| `desktop_flag_on` | function | `kernel/shell.c:1713` | `static int desktop_flag_on(const char *name)` |
| `desktop_path` | function | `kernel/shell.c:1694` | `static void desktop_path(const char *name, char *dst, unsigned cap)` |
| `desktop_srv_alive` | function | `kernel/shell.c:1735` | `static int desktop_srv_alive(void)` |
| `desktop_unflag` | function | `kernel/shell.c:908` | `static void desktop_unflag(const char *name);` |
| `driver` | function | `kernel/shell.c:3533` | `* stream through the fat: VFS driver ("img:fatpath" per open,      * registered at boot beside me...` |
| `etrel_path_trusted` | function | `kernel/shell.c:1211` | `static int etrel_path_trusted(const char *full)` |
| `flows` | function | `kernel/shell.c:1727` | `* and external flows (make wl) set it themselves. */ static void desktop_unflag(const char *name)` |
| `frame` | function | `kernel/shell.c:3991` | `* not live in this frame (stack discipline, CLAUDE.md). */ struct ps_row *snap = (struct ps_row...` |
| `gfx_parse_int` | function | `kernel/shell.c:1889` | `static int gfx_parse_int(const char *s, int *out)` |
| `job_row` | struct | `kernel/shell.c:2235` | `` |
| `line` | function | `kernel/shell.c:489` | `* to the live line (handled by the caller resetting shell_hist_idx). */ static void shell_hist_na...` |
| `ps_row` | struct | `kernel/shell.c:3989` | `` |
| `root` | function | `kernel/shell.c:708` | `* MiniFS root (where the big ELFs live under bare names), * and only the highest-priority non-empty tier is kept. An...` |
| `shell_cmd_desktop` | function | `kernel/shell.c:1751` | `static void shell_cmd_desktop(int argc, char **argv)` |
| `shell_cmd_gdb` | function | `kernel/shell.c:2559` | `static void shell_cmd_gdb(int argc, char **argv)` |
| `shell_cmd_gfx` | function | `kernel/shell.c:1906` | `static void shell_cmd_gfx(int argc, char **argv)` |
| `shell_cmd_hash` | function | `kernel/shell.c:2602` | `static void shell_cmd_hash(int argc, char **argv)` |
| `shell_cmd_jobs` | function | `kernel/shell.c:2234` | `static void shell_cmd_jobs(void)` |
| `shell_cmd_kill` | function | `kernel/shell.c:2308` | `static void shell_cmd_kill(int argc, char **argv)` |
| `shell_cmd_mem` | function | `kernel/shell.c:2331` | `static void shell_cmd_mem(void)` |
| `shell_cmd_mrun` | function | `kernel/shell.c:1601` | `static void shell_cmd_mrun(int argc, char **argv)` |
| `shell_cmd_poweroff` | function | `kernel/shell.c:1115` | `static void shell_cmd_poweroff(void)` |
| `shell_cmd_reboot` | function | `kernel/shell.c:1123` | `static void shell_cmd_reboot(void)` |
| `shell_cmd_set` | function | `kernel/shell.c:1091` | `static void shell_cmd_set(int argc, char **argv)` |
| `shell_cmd_wait` | function | `kernel/shell.c:2273` | `static void shell_cmd_wait(int argc, char **argv)` |
| `shell_cmd_wm` | function | `kernel/shell.c:2058` | `static void shell_cmd_wm(int argc, char **argv)` |
| `shell_complete_minifs_arg` | function | `kernel/shell.c:314` | `static void shell_complete_minifs_arg(const char *word, unsigned long wlen,                      ...` |
| `shell_complete_replace` | function | `kernel/shell.c:293` | `static void shell_complete_replace(char *buf, int size, int *pos,                                ...` |
| `shell_complete_tier` | function | `kernel/shell.c:281` | `static int shell_complete_tier(const char *nm)` |
| `shell_cross_cat` | function | `kernel/shell.c:3020` | `static void shell_cross_cat(const char *drv, const char *imgarg,                             cons...` |
| `shell_cross_ls` | function | `kernel/shell.c:2979` | `static void shell_cross_ls(const char *drv, const char *imgarg,                            const ...` |
| `shell_exec_builtin` | function | `kernel/shell.c:3062` | `void shell_exec_builtin(int argc, char **argv)` |
| `shell_file_is_real` | function | `kernel/shell.c:1157` | `static int shell_file_is_real(const char *resolved)` |
| `shell_focus_park` | function | `kernel/shell.c:128` | `void shell_focus_park(void)` |
| `shell_focus_restore` | function | `kernel/shell.c:133` | `void shell_focus_restore(void)` |
| `shell_has_child` | function | `kernel/shell.c:2263` | `static int shell_has_child(int pid)` |
| `shell_hist_newest_match` | function | `kernel/shell.c:472` | `static int shell_hist_newest_match(const char *prefix, unsigned long plen)` |
| `shell_hist_show` | function | `kernel/shell.c:389` | `static void shell_hist_show(char *buf, int size, int *pos, const char *text)` |
| `shell_httpd_one` | function | `kernel/shell.c:2727` | `static void shell_httpd_one(int child, const char *root)` |
| `shell_httpd_serve` | function | `kernel/shell.c:2812` | `static void shell_httpd_serve(unsigned short port, const char *root,         int max_conn)` |
| `shell_is_pipe_tok` | function | `kernel/shell.c:4380` | `static int shell_is_pipe_tok(const char *a)` |
| `shell_line_backspace` | function | `kernel/shell.c:433` | `static void shell_line_backspace(char *buf, int size, int *pos)` |
| `shell_line_delete` | function | `kernel/shell.c:441` | `static void shell_line_delete(char *buf, int size, int *pos)` |
| `shell_line_insert` | function | `kernel/shell.c:424` | `static void shell_line_insert(char *buf, int size, int *pos, char c)` |
| `shell_line_kill_front` | function | `kernel/shell.c:448` | `static void shell_line_kill_front(char *buf, int size, int *pos)` |
| `shell_line_kill_tail` | function | `kernel/shell.c:455` | `static void shell_line_kill_tail(char *buf, int size, int *pos)` |
| `shell_line_kill_word` | function | `kernel/shell.c:460` | `static void shell_line_kill_word(char *buf, int size, int *pos)` |
| `shell_line_repaint` | function | `kernel/shell.c:411` | `static void shell_line_repaint(char *buf, int size, int pos)` |
| `shell_load` | function | `kernel/shell.c:1027` | `static int shell_load(const char *fname, char *progname_out, void **entry_out)` |
| `shell_login_post` | function | `kernel/shell.c:241` | `int shell_login_post(const cred_t *c)` |
| `shell_name_base` | function | `kernel/shell.c:225` | `static const char *shell_name_base(const char *path)` |
| `shell_parse` | function | `kernel/shell.c:874` | `int shell_parse(char *line, char **argv, int max_args)` |
| `shell_parse_long` | function | `kernel/shell.c:2523` | `int shell_parse_long(const char *s, long *out)` |
| `shell_parse_pid` | function | `kernel/shell.c:2544` | `int shell_parse_pid(const char *s, int min_pid, int *out)` |
| `shell_parse_u64` | function | `kernel/shell.c:2507` | `static int shell_parse_u64(const char *s, unsigned long *out)` |
| `shell_parse_vol` | function | `kernel/shell.c:170` | `static int shell_parse_vol(const char *s, unsigned *out)` |
| `shell_prompt` | function | `kernel/shell.c:160` | `static void shell_prompt(void)` |
| `shell_queue_launch` | function | `kernel/shell.c:99` | `void shell_queue_launch(const char *cmd)` |
| `shell_read_elf_bytes` | function | `kernel/shell.c:1453` | `int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size)` |
| `shell_readline` | function | `kernel/shell.c:381` | `static void shell_readline(void)` |
| `shell_readline_active` | function | `kernel/shell.c:127` | `int shell_readline_active(void)` |
| `shell_readline_buf` | function | `kernel/shell.c:196` | `void shell_readline_buf(char *buf, int size)` |
| `shell_readline_hist` | function | `kernel/shell.c:534` | `static void shell_readline_hist(char *buf, int size)` |
| `shell_resolve_arg` | function | `kernel/shell.c:2621` | `static int shell_resolve_arg(const char *cmd, const char *arg,                              const...` |
| `shell_resolve_run` | function | `kernel/shell.c:1169` | `static int shell_resolve_run(const char *name, char *out, unsigned cap)` |
| `shell_run` | function | `kernel/shell.c:954` | `void shell_run(void)` |
| `shell_run_any` | function | `kernel/shell.c:1816` | `int shell_run_any(const char *name, int argc, char **argv)` |
| `shell_run_bg` | function | `kernel/shell.c:1650` | `static void shell_run_bg(const char *name, int argc, char **argv)` |
| `shell_run_cvm` | function | `kernel/shell.c:1355` | `static int shell_run_cvm(const char *full, int argc, char **argv)` |
| `shell_run_dir_for` | function | `kernel/shell.c:1139` | `static const ShellRunDir *shell_run_dir_for(const char *name)` |
| `shell_run_elf_buf_path` | function | `kernel/shell.c:1251` | `static int shell_run_elf_buf_path(const char *data, unsigned size, int argc,                     ...` |
| `shell_run_elf_file` | function | `kernel/shell.c:1285` | `static int shell_run_elf_file(const char *full, int argc, char **argv)` |
| `shell_run_elf_minifs` | function | `kernel/shell.c:1298` | `static int shell_run_elf_minifs(const char *name, int argc, char **argv)` |
| `shell_run_file` | function | `kernel/shell.c:1409` | `static int shell_run_file(const char *name, int argc, char **argv)` |
| `shell_run_init` | function | `kernel/shell.c:915` | `static void shell_run_init(void)` |
| `shell_run_pipeline` | function | `kernel/shell.c:163` | `static int shell_run_pipeline(char **argv, int argc, const char *redir_path, int redir_append, int redirected);` |
| `shell_run_stage` | function | `kernel/shell.c:4419` | `static char *shell_run_stage(char **sargv, int sargc,         const char *input, unsigned long in...` |
| `shell_session_begin` | function | `kernel/shell.c:248` | `static void shell_session_begin(void)` |
| `shell_session_end` | function | `kernel/shell.c:257` | `static void shell_session_end(void)` |
| `shell_wait_fg` | function | `kernel/shell.c:1529` | `static int shell_wait_fg(int *pids, int n, int kill_on_int)` |
| `stdout` | function | `kernel/shell.c:4368` | `* the pipe exactly like stdout (`2>` is an alias of `>`). * Per-stage `exit code:` lines report to the console...` |
| `terminal` | function | `kernel/shell.c:3142` | `* sequence clears serial consoles and is swallowed without * garbage by the framebuffer terminal (vedit pattern). */...` |
| `text` | function | `kernel/shell.c:637` | `* swallowed the sequence as plain text ("5~" in the * line) and the history was unreachable from the * prompt. */...` |
| `this` | function | `kernel/shell.c:1681` | `* boot into the tiled Wayland desktop: every NK app started after * this (paint, vedit, file, nuklear, doomedit...` |
| `to` | function | `kernel/shell.c:2438` | `* actually trap to (brk/mmap/munmap/mprotect) and says so up front. */ static void shell_cmd_trac...` |
| `tree` | function | `kernel/shell.c:2220` | `* tree (mmap-heavy jobs stay best-effort), legacy blocking `run` ignores  * Ctrl+C (it never poll...` |
| `window` | function | `kernel/shell.c:1446` | `* window (proc_spawn_elf) and waits for all of them. The 100 Hz timer * preempts the BSP across the READY set, so...` |
| `SIGSTATE_EFAULT` | macro | `kernel/signal.c:40` | `#define SIGSTATE_EFAULT` |
| `SIGSTATE_EINVAL` | macro | `kernel/signal.c:41` | `#define SIGSTATE_EINVAL` |
| `SIGSTATE_ENOMEM` | macro | `kernel/signal.c:43` | `#define SIGSTATE_ENOMEM` |
| `SIGSTATE_ESRCH` | macro | `kernel/signal.c:42` | `#define SIGSTATE_ESRCH` |
| `refcount` | type_alias | `kernel/signal.c:24` | `typedef struct sig_shared { int refcount;` |
| `sig_shared` | struct | `kernel/signal.c:25` | `` |
| `sig_shared_alloc` | function | `kernel/signal.c:45` | `static sig_shared_t *sig_shared_alloc(void)` |
| `sig_shared_release` | function | `kernel/signal.c:67` | `static void sig_shared_release(sig_shared_t *sh)` |
| `signal_blocked_set` | function | `kernel/signal.c:538` | `int signal_blocked_set(uint64_t mask, uint64_t *oldmask)` |
| `signal_build_frame` | function | `kernel/signal.c:340` | `static int signal_build_frame(syscall_frame_t *f, int sig, uint64_t handler,                     ...` |
| `signal_deliver_at_return` | function | `kernel/signal.c:412` | `void signal_deliver_at_return(void)` |
| `signal_on_altstack` | function | `kernel/signal.c:276` | `static int signal_on_altstack(const proc_t *cur)` |
| `signal_pending_current` | function | `kernel/signal.c:266` | `int signal_pending_current(void)` |
| `signal_pending_locked` | function | `kernel/signal.c:254` | `int signal_pending_locked(const proc_t *cur)` |
| `signal_send` | function | `kernel/signal.c:180` | `int signal_send(int pid, int sig)` |
| `signal_send_pgrp` | function | `kernel/signal.c:233` | `int signal_send_pgrp(int pgid, int sig)` |
| `signal_stop_self` | function | `kernel/signal.c:151` | `static void signal_stop_self(int sig)` |
| `signal_terminate_self` | function | `kernel/signal.c:143` | `static void signal_terminate_self(int sig)` |
| `sigstate` | struct | `kernel/signal.c:33` | `` |
| `sigstate_alloc` | function | `kernel/signal.c:53` | `static struct sigstate *sigstate_alloc(void)` |
| `sigstate_ensure_locked` | function | `kernel/signal.c:126` | `static struct sigstate *sigstate_ensure_locked(proc_t *p)` |
| `sigstate_exec` | function | `kernel/signal.c:113` | `void sigstate_exec(struct sigstate *st)` |
| `sigstate_fork` | function | `kernel/signal.c:78` | `struct sigstate *sigstate_fork(struct sigstate *parent)` |
| `sigstate_release` | function | `kernel/signal.c:71` | `void sigstate_release(struct sigstate *st)` |
| `sigstate_share` | function | `kernel/signal.c:98` | `struct sigstate *sigstate_share(struct sigstate *parent)` |
| `sys_linux_sigaction` | function | `kernel/signal.c:460` | `long sys_linux_sigaction(long a1, long a2, long a3, long a4,                          long a5, lo...` |
| `sys_linux_sigaltstack` | function | `kernel/signal.c:286` | `long sys_linux_sigaltstack(long a1, long a2, long a3, long a4,                            long a5...` |
| `sys_linux_sigprocmask` | function | `kernel/signal.c:506` | `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4,                            long a5...` |
| `sys_linux_sigreturn` | function | `kernel/signal.c:562` | `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `spawn_backup` | function | `kernel/spawn.c:12` | `int spawn_backup(spawn_ctx_t *ctx)` |
| `spawn_copy_argv` | function | `kernel/spawn.c:100` | `char **spawn_copy_argv(int argc, const char **uargv)` |
| `spawn_execute` | function | `kernel/spawn.c:307` | `int spawn_execute(const char *resolved, const char *redirect,                   unsigned char *da...` |
| `spawn_free_argv` | function | `kernel/spawn.c:88` | `void spawn_free_argv(char **kargv, int argc)` |
| `spawn_image_owner` | function | `kernel/spawn.c:205` | `int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid,                       u...` |
| `spawn_load_image` | function | `kernel/spawn.c:162` | `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out)` |
| `spawn_restore` | function | `kernel/spawn.c:39` | `void spawn_restore(spawn_ctx_t *ctx)` |
| `spawn_run_exec` | function | `kernel/spawn.c:261` | `static int spawn_run_exec(const char *resolved, const char *redirect,                            ...` |
| `spawn_run_rel` | function | `kernel/spawn.c:235` | `static int spawn_run_rel(const char *resolved, const char *redirect,                          uns...` |
| `spawn_validate_argv` | function | `kernel/spawn.c:144` | `int spawn_validate_argv(int argc, const char **uargv)` |
| `SM_CATALOGUE` | macro | `kernel/startmenu.c:16` | `#define SM_CATALOGUE` |
| `SM_ICON_PX` | macro | `kernel/startmenu.c:18` | `#define SM_ICON_PX` |
| `SM_ICON_SRC` | macro | `kernel/startmenu.c:19` | `#define SM_ICON_SRC` |
| `SM_LINE_LEN` | macro | `kernel/startmenu.c:17` | `#define SM_LINE_LEN` |
| `SM_RGB_DIM` | macro | `kernel/startmenu.c:25` | `#define SM_RGB_DIM` |
| `SM_RGB_EDGE` | macro | `kernel/startmenu.c:22` | `#define SM_RGB_EDGE` |
| `SM_RGB_FIELD` | macro | `kernel/startmenu.c:21` | `#define SM_RGB_FIELD` |
| `SM_RGB_PANEL` | macro | `kernel/startmenu.c:20` | `#define SM_RGB_PANEL` |
| `SM_RGB_SELECT` | macro | `kernel/startmenu.c:23` | `#define SM_RGB_SELECT` |
| `SM_RGB_TEXT` | macro | `kernel/startmenu.c:24` | `#define SM_RGB_TEXT` |
| `SM_WHEEL_ROWS` | macro | `kernel/startmenu.c:26` | `#define SM_WHEEL_ROWS` |
| `sm_choose` | function | `kernel/startmenu.c:204` | `static void sm_choose(const char *cmd)` |
| `sm_draw_footer` | function | `kernel/startmenu.c:149` | `static void sm_draw_footer(const sm_layout_t *l, int th)` |
| `sm_draw_rows` | function | `kernel/startmenu.c:125` | `static void sm_draw_rows(const sm_layout_t *l, int th)` |
| `sm_draw_search` | function | `kernel/startmenu.c:112` | `static void sm_draw_search(const sm_layout_t *l, int th)` |
| `sm_fill` | function | `kernel/startmenu.c:92` | `static void sm_fill(int x, int y, int w, int h, unsigned long rgb)` |
| `sm_icon` | function | `kernel/startmenu.c:98` | `static void sm_icon(int x, int y, const unsigned char *px)` |
| `sm_move` | function | `kernel/startmenu.c:223` | `static void sm_move(int delta, int rows)` |
| `sm_place` | function | `kernel/startmenu.c:87` | `static int sm_place(sm_layout_t *l)` |
| `sm_refilter` | function | `kernel/startmenu.c:81` | `static void sm_refilter(void)` |
| `sm_repaint` | function | `kernel/startmenu.c:174` | `static void sm_repaint(void)` |
| `startmenu_close` | function | `kernel/startmenu.c:180` | `void startmenu_close(void)` |
| `startmenu_draw` | function | `kernel/startmenu.c:162` | `void startmenu_draw(void)` |
| `startmenu_icon` | function | `kernel/startmenu.c:74` | `const unsigned char *startmenu_icon(const char *name)` |
| `startmenu_init` | function | `kernel/startmenu.c:51` | `void startmenu_init(void)` |
| `startmenu_is_open` | function | `kernel/startmenu.c:47` | `int startmenu_is_open(void)` |
| `startmenu_key` | function | `kernel/startmenu.c:228` | `void startmenu_key(int key)` |
| `startmenu_pointer` | function | `kernel/startmenu.c:256` | `void startmenu_pointer(int x, int y, int wheel, int click)` |
| `startmenu_report` | function | `kernel/startmenu.c:290` | `void startmenu_report(void)` |
| `startmenu_take` | function | `kernel/startmenu.c:215` | `int startmenu_take(char *out, int cap)` |
| `startmenu_toggle` | function | `kernel/startmenu.c:186` | `void startmenu_toggle(void)` |
| `BULK_MIN` | macro | `kernel/string.c:77` | `#define BULK_MIN` |
| `BYTE_LANES` | macro | `kernel/string.c:79` | `#define BYTE_LANES` |
| `NO_LOOP_IDIOM` | macro | `kernel/string.c:69` | `#define NO_LOOP_IDIOM` |
| `NO_LOOP_IDIOM` | macro | `kernel/string.c:71` | `#define NO_LOOP_IDIOM` |
| `katol` | function | `kernel/string.c:139` | `long katol(const char *s)` |
| `kmemcmp` | function | `kernel/string.c:105` | `int kmemcmp(const void *a, const void *b, unsigned long n)` |
| `kmemcpy` | function | `kernel/string.c:84` | `NO_LOOP_IDIOM void *kmemcpy(void *dst, const void *src, unsigned long n)` |
| `kmemmove` | function | `kernel/string.c:111` | `NO_LOOP_IDIOM void *kmemmove(void *dst, const void *src, unsigned long n)` |
| `kmemset` | function | `kernel/string.c:95` | `NO_LOOP_IDIOM void *kmemset(void *dst, int c, unsigned long n)` |
| `kstrchr` | function | `kernel/string.c:53` | `char *kstrchr(const char *s, int c)` |
| `kstrcmp` | function | `kernel/string.c:43` | `int kstrcmp(const char *a, const char *b)` |
| `kstrcpy` | function | `kernel/string.c:23` | `char *kstrcpy(char *dst, const char *src)` |
| `kstrlen` | function | `kernel/string.c:17` | `unsigned long kstrlen(const char *s)` |
| `kstrncat` | function | `kernel/string.c:35` | `char *kstrncat(char *dst, const char *src, unsigned long n)` |
| `kstrncmp` | function | `kernel/string.c:48` | `int kstrncmp(const char *a, const char *b, unsigned long n)` |
| `kstrncpy` | function | `kernel/string.c:29` | `char *kstrncpy(char *dst, const char *src, unsigned long n)` |
| `kstrstr` | function | `kernel/string.c:58` | `char *kstrstr(const char *hay, const char *ndl)` |
| `memcmp` | function | `kernel/string.c:135` | `int memcmp(const void *a, const void *b, unsigned long n)` |
| `memcpy` | function | `kernel/string.c:123` | `void *memcpy(void *dst, const void *src, unsigned long n)` |
| `memmove` | function | `kernel/string.c:127` | `void *memmove(void *dst, const void *src, unsigned long n)` |
| `memset` | function | `kernel/string.c:131` | `void *memset(void *dst, int c, unsigned long n)` |
| `k_register_process` | function | `kernel/symtab.c:57` | `void k_register_process(const char *name, void *proc_entry)` |
| `k_register_program` | function | `kernel/symtab.c:49` | `void k_register_program(const char *name, prog_entry_t entry)` |
| `k_register_symbol` | function | `kernel/symtab.c:10` | `void k_register_symbol(const char *name, void *addr)` |
| `k_spawn` | function | `kernel/symtab.c:65` | `int k_spawn(const char *name, int argc, char **argv)` |
| `kprog_lookup` | function | `kernel/symtab.c:42` | `KProg *kprog_lookup(const char *name)` |
| `kprog_slot` | function | `kernel/symtab.c:34` | `KProg *kprog_slot(const char *name)` |
| `ksym_resolve` | function | `kernel/symtab.c:18` | `void *ksym_resolve(const char *name)` |
| `cond_broadcast` | function | `kernel/sync.c:251` | `void cond_broadcast(cond_t *c)` |
| `cond_init` | function | `kernel/sync.c:237` | `void cond_init(cond_t *c)` |
| `cond_signal` | function | `kernel/sync.c:247` | `void cond_signal(cond_t *c)` |
| `cond_wait` | function | `kernel/sync.c:241` | `void cond_wait(cond_t *c, mutex_t *m)` |
| `mutex_init` | function | `kernel/sync.c:78` | `void mutex_init(mutex_t *m)` |
| `mutex_lock` | function | `kernel/sync.c:152` | `void mutex_lock(mutex_t *m)` |
| `mutex_trylock` | function | `kernel/sync.c:172` | `int mutex_trylock(mutex_t *m)` |
| `mutex_unlock` | function | `kernel/sync.c:188` | `void mutex_unlock(mutex_t *m)` |
| `pi_boost` | function | `kernel/sync.c:126` | `static void pi_boost(int waiter, int owner)` |
| `pi_get_eff` | function | `kernel/sync.c:110` | `int pi_get_eff(int pid)` |
| `pi_recompute` | function | `kernel/sync.c:115` | `static void pi_recompute(int pid)` |
| `pi_set_base` | function | `kernel/sync.c:101` | `void pi_set_base(int pid, int prio)` |
| `pi_valid` | function | `kernel/sync.c:95` | `static int pi_valid(int pid)` |
| `rwlock_init` | function | `kernel/sync.c:255` | `void rwlock_init(rwlock_t *rw)` |
| `rwlock_read_lock` | function | `kernel/sync.c:289` | `void rwlock_read_lock(rwlock_t *rw)` |
| `rwlock_read_trylock` | function | `kernel/sync.c:263` | `int rwlock_read_trylock(rwlock_t *rw)` |
| `rwlock_read_unlock` | function | `kernel/sync.c:296` | `void rwlock_read_unlock(rwlock_t *rw)` |
| `rwlock_write_lock` | function | `kernel/sync.c:306` | `void rwlock_write_lock(rwlock_t *rw)` |
| `rwlock_write_trylock` | function | `kernel/sync.c:277` | `int rwlock_write_trylock(rwlock_t *rw)` |
| `rwlock_write_unlock` | function | `kernel/sync.c:328` | `void rwlock_write_unlock(rwlock_t *rw)` |
| `sem_init` | function | `kernel/sync.c:209` | `void sem_init(sem_t *s, int value)` |
| `sem_post` | function | `kernel/sync.c:229` | `void sem_post(sem_t *s)` |
| `sem_wait` | function | `kernel/sync.c:215` | `void sem_wait(sem_t *s)` |
| `sleep_on` | function | `kernel/sync.c:35` | `void sleep_on(wait_queue_t *q)` |
| `t_cur_pid` | variable | `kernel/sync.c:26` | `extern int t_cur_pid;` |
| `wake_up` | function | `kernel/sync.c:56` | `int wake_up(wait_queue_t *q)` |
| `wake_up_all` | function | `kernel/sync.c:72` | `int wake_up_all(wait_queue_t *q)` |
| `wq_init` | function | `kernel/sync.c:29` | `void wq_init(wait_queue_t *q)` |
| `CONSOLE_WRITE_CHUNK` | macro | `kernel/syscalls.c:779` | `#define CONSOLE_WRITE_CHUNK` |
| `Discipline` | function | `kernel/syscalls.c:4066` | `* * Discipline (audit 2026-09, kept as comment, not a deprecation: both * primitives are legitimate): user_range_ok...` |
| `EAGAIN` | function | `kernel/syscalls.c:748` | `* writer open is EAGAIN (-11, retry);` |
| `EOF` | function | `kernel/syscalls.c:749` | `* is EOF (0). */ KFILE *o = kfd_get(0);` |
| `FD_STD_COUNT` | macro | `kernel/syscalls.c:1016` | `#define FD_STD_COUNT` |
| `FIONREAD` | function | `kernel/syscalls.c:2057` | `* descriptor answers FIONREAD (bytes readable now), FIONBIO (O_NONBLOCK),  * FIOCLEX/FIONCLEX (FD...` |
| `LINUX_ADVICE_MAX` | macro | `kernel/syscalls.c:2955` | `#define LINUX_ADVICE_MAX` |
| `LINUX_AT_EACCESS` | macro | `kernel/syscalls.c:2949` | `#define LINUX_AT_EACCESS` |
| `LINUX_AT_EMPTY_PATH` | macro | `kernel/syscalls.c:2950` | `#define LINUX_AT_EMPTY_PATH` |
| `LINUX_AT_FDCWD` | macro | `kernel/syscalls.c:962` | `#define LINUX_AT_FDCWD` |
| `LINUX_AT_SYMLINK_NOFOLLOW` | macro | `kernel/syscalls.c:2951` | `#define LINUX_AT_SYMLINK_NOFOLLOW` |
| `LINUX_CLOCK_BOOTTIME` | macro | `kernel/syscalls.c:2286` | `#define LINUX_CLOCK_BOOTTIME` |
| `LINUX_CLOCK_MONOTONIC` | macro | `kernel/syscalls.c:2285` | `#define LINUX_CLOCK_MONOTONIC` |
| `LINUX_CLOCK_REALTIME` | macro | `kernel/syscalls.c:2284` | `#define LINUX_CLOCK_REALTIME` |
| `LINUX_CLOSE_RANGE_CLOEXEC` | macro | `kernel/syscalls.c:1012` | `#define LINUX_CLOSE_RANGE_CLOEXEC` |
| `LINUX_CLOSE_RANGE_UNSHARE` | macro | `kernel/syscalls.c:1011` | `#define LINUX_CLOSE_RANGE_UNSHARE` |
| `LINUX_CPUMASK_BYTES` | macro | `kernel/syscalls.c:2219` | `#define LINUX_CPUMASK_BYTES` |
| `LINUX_EFD_CLOEXEC` | macro | `kernel/syscalls.c:1015` | `#define LINUX_EFD_CLOEXEC` |
| `LINUX_EFD_NONBLOCK` | macro | `kernel/syscalls.c:1014` | `#define LINUX_EFD_NONBLOCK` |
| `LINUX_EFD_SEMAPHORE` | macro | `kernel/syscalls.c:1013` | `#define LINUX_EFD_SEMAPHORE` |
| `LINUX_ENOTTY` | macro | `kernel/syscalls.c:2032` | `#define LINUX_ENOTTY` |
| `LINUX_FD_CLOEXEC` | macro | `kernel/syscalls.c:1004` | `#define LINUX_FD_CLOEXEC` |
| `LINUX_FIOCLEX` | macro | `kernel/syscalls.c:2027` | `#define LINUX_FIOCLEX` |
| `LINUX_FIONBIO` | macro | `kernel/syscalls.c:2025` | `#define LINUX_FIONBIO` |
| `LINUX_FIONCLEX` | macro | `kernel/syscalls.c:2026` | `#define LINUX_FIONCLEX` |
| `LINUX_FIONREAD` | macro | `kernel/syscalls.c:2024` | `#define LINUX_FIONREAD` |
| `LINUX_F_DUPFD` | macro | `kernel/syscalls.c:1005` | `#define LINUX_F_DUPFD` |
| `LINUX_F_DUPFD_CLOEXEC` | macro | `kernel/syscalls.c:1010` | `#define LINUX_F_DUPFD_CLOEXEC` |
| `LINUX_F_GETFD` | macro | `kernel/syscalls.c:1006` | `#define LINUX_F_GETFD` |
| `LINUX_F_GETFL` | macro | `kernel/syscalls.c:1008` | `#define LINUX_F_GETFL` |
| `LINUX_F_SETFD` | macro | `kernel/syscalls.c:1007` | `#define LINUX_F_SETFD` |
| `LINUX_F_SETFL` | macro | `kernel/syscalls.c:1009` | `#define LINUX_F_SETFL` |
| `LINUX_IOCTL_INT` | macro | `kernel/syscalls.c:2036` | `#define LINUX_IOCTL_INT` |
| `LINUX_MAP_ANONYMOUS` | macro | `kernel/syscalls.c:1394` | `#define LINUX_MAP_ANONYMOUS` |
| `LINUX_MAP_FIXED` | macro | `kernel/syscalls.c:1393` | `#define LINUX_MAP_FIXED` |
| `LINUX_MAP_PRIVATE` | macro | `kernel/syscalls.c:1392` | `#define LINUX_MAP_PRIVATE` |
| `LINUX_MAP_SHARED` | macro | `kernel/syscalls.c:1391` | `#define LINUX_MAP_SHARED` |
| `LINUX_MREMAP_FIXED` | macro | `kernel/syscalls.c:1703` | `#define LINUX_MREMAP_FIXED` |
| `LINUX_MREMAP_MAYMOVE` | macro | `kernel/syscalls.c:1702` | `#define LINUX_MREMAP_MAYMOVE` |
| `LINUX_NS_PER_S` | macro | `kernel/syscalls.c:2290` | `#define LINUX_NS_PER_S` |
| `LINUX_NS_PER_US` | macro | `kernel/syscalls.c:2288` | `#define LINUX_NS_PER_US` |
| `LINUX_O_APPEND` | macro | `kernel/syscalls.c:1000` | `#define LINUX_O_APPEND` |
| `LINUX_O_CLOEXEC` | macro | `kernel/syscalls.c:1003` | `#define LINUX_O_CLOEXEC` |
| `LINUX_O_DIRECT` | macro | `kernel/syscalls.c:1002` | `#define LINUX_O_DIRECT` |
| `LINUX_O_NONBLOCK` | macro | `kernel/syscalls.c:1001` | `#define LINUX_O_NONBLOCK` |
| `LINUX_O_RDONLY` | macro | `kernel/syscalls.c:997` | `#define LINUX_O_RDONLY` |
| `LINUX_O_RDWR` | macro | `kernel/syscalls.c:999` | `#define LINUX_O_RDWR` |
| `LINUX_O_WRONLY` | macro | `kernel/syscalls.c:998` | `#define LINUX_O_WRONLY` |
| `LINUX_PIDFD_NONBLOCK` | macro | `kernel/syscalls.c:3628` | `#define LINUX_PIDFD_NONBLOCK` |
| `LINUX_PIDFD_SIGNAL_TGROUP` | macro | `kernel/syscalls.c:3630` | `#define LINUX_PIDFD_SIGNAL_TGROUP` |
| `LINUX_PIDFD_SIGNAL_THREAD` | macro | `kernel/syscalls.c:3629` | `#define LINUX_PIDFD_SIGNAL_THREAD` |
| `LINUX_RAMFS_MAGIC` | macro | `kernel/syscalls.c:2954` | `#define LINUX_RAMFS_MAGIC` |
| `LINUX_RLIMIT_AS` | macro | `kernel/syscalls.c:2213` | `#define LINUX_RLIMIT_AS` |
| `LINUX_RLIMIT_CPU` | macro | `kernel/syscalls.c:2210` | `#define LINUX_RLIMIT_CPU` |
| `LINUX_RLIMIT_NLIMITS` | macro | `kernel/syscalls.c:2214` | `#define LINUX_RLIMIT_NLIMITS` |
| `LINUX_RLIMIT_NOFILE` | macro | `kernel/syscalls.c:2212` | `#define LINUX_RLIMIT_NOFILE` |
| `LINUX_RLIMIT_PAIR` | macro | `kernel/syscalls.c:2216` | `#define LINUX_RLIMIT_PAIR` |
| `LINUX_RLIMIT_STACK` | macro | `kernel/syscalls.c:2211` | `#define LINUX_RLIMIT_STACK` |
| `LINUX_RLIMIT_TICKS_PER_S` | macro | `kernel/syscalls.c:2218` | `#define LINUX_RLIMIT_TICKS_PER_S` |
| `LINUX_RLIM_INFINITY` | macro | `kernel/syscalls.c:2215` | `#define LINUX_RLIM_INFINITY` |
| `LINUX_SIGINFO_BYTES` | macro | `kernel/syscalls.c:3632` | `#define LINUX_SIGINFO_BYTES` |
| `LINUX_SLEEP_MAX_S` | macro | `kernel/syscalls.c:2291` | `#define LINUX_SLEEP_MAX_S` |
| `LINUX_STATFS_BYTES` | macro | `kernel/syscalls.c:2944` | `#define LINUX_STATFS_BYTES` |
| `LINUX_STATX_BASIC_STATS` | macro | `kernel/syscalls.c:2947` | `#define LINUX_STATX_BASIC_STATS` |
| `LINUX_STATX_BYTES` | macro | `kernel/syscalls.c:2943` | `#define LINUX_STATX_BYTES` |
| `LINUX_STATX_SYNC_MASK` | macro | `kernel/syscalls.c:2948` | `#define LINUX_STATX_SYNC_MASK` |
| `LINUX_STAT_BLKSIZE` | macro | `kernel/syscalls.c:2946` | `#define LINUX_STAT_BLKSIZE` |
| `LINUX_STAT_BLOCK` | macro | `kernel/syscalls.c:2945` | `#define LINUX_STAT_BLOCK` |
| `LINUX_STAT_BYTES` | macro | `kernel/syscalls.c:2941` | `#define LINUX_STAT_BYTES` |
| `LINUX_STAT_WORDS` | macro | `kernel/syscalls.c:2942` | `#define LINUX_STAT_WORDS` |
| `LINUX_SYSCALL_COUNT` | macro | `kernel/syscalls.c:3749` | `#define LINUX_SYSCALL_COUNT` |
| `LINUX_SYSINFO_BYTES` | macro | `kernel/syscalls.c:3631` | `#define LINUX_SYSINFO_BYTES` |
| `LINUX_S_IFCHR_DEV` | macro | `kernel/syscalls.c:2956` | `#define LINUX_S_IFCHR_DEV` |
| `LINUX_S_IFCHR_MODE` | macro | `kernel/syscalls.c:2962` | `#define LINUX_S_IFCHR_MODE` |
| `LINUX_S_IFDIR_MODE` | macro | `kernel/syscalls.c:2957` | `#define LINUX_S_IFDIR_MODE` |
| `LINUX_S_IFIFO_MODE` | macro | `kernel/syscalls.c:2961` | `#define LINUX_S_IFIFO_MODE` |
| `LINUX_S_IFLNK_MODE` | macro | `kernel/syscalls.c:2959` | `#define LINUX_S_IFLNK_MODE` |
| `LINUX_S_IFREG_MODE` | macro | `kernel/syscalls.c:2958` | `#define LINUX_S_IFREG_MODE` |
| `LINUX_S_IFSOCK_MODE` | macro | `kernel/syscalls.c:2960` | `#define LINUX_S_IFSOCK_MODE` |
| `LINUX_TCGETS` | macro | `kernel/syscalls.c:2019` | `#define LINUX_TCGETS` |
| `LINUX_TCGETS2` | macro | `kernel/syscalls.c:2028` | `#define LINUX_TCGETS2` |
| `LINUX_TCSETS` | macro | `kernel/syscalls.c:2020` | `#define LINUX_TCSETS` |
| `LINUX_TCSETS2` | macro | `kernel/syscalls.c:2029` | `#define LINUX_TCSETS2` |
| `LINUX_TCSETSF` | macro | `kernel/syscalls.c:2022` | `#define LINUX_TCSETSF` |
| `LINUX_TCSETSF2` | macro | `kernel/syscalls.c:2031` | `#define LINUX_TCSETSF2` |
| `LINUX_TCSETSW` | macro | `kernel/syscalls.c:2021` | `#define LINUX_TCSETSW` |
| `LINUX_TCSETSW2` | macro | `kernel/syscalls.c:2030` | `#define LINUX_TCSETSW2` |
| `LINUX_TERMIOS2_LEN` | macro | `kernel/syscalls.c:2035` | `#define LINUX_TERMIOS2_LEN` |
| `LINUX_TERMIOS_LEN` | macro | `kernel/syscalls.c:2034` | `#define LINUX_TERMIOS_LEN` |
| `LINUX_TIMER_ABSTIME` | macro | `kernel/syscalls.c:2287` | `#define LINUX_TIMER_ABSTIME` |
| `LINUX_TIOCGWINSZ` | macro | `kernel/syscalls.c:2023` | `#define LINUX_TIOCGWINSZ` |
| `LINUX_US_PER_S` | macro | `kernel/syscalls.c:2289` | `#define LINUX_US_PER_S` |
| `LINUX_UTIME_NOW` | macro | `kernel/syscalls.c:2952` | `#define LINUX_UTIME_NOW` |
| `LINUX_UTIME_OMIT` | macro | `kernel/syscalls.c:2953` | `#define LINUX_UTIME_OMIT` |
| `LINUX_WINSIZE_LEN` | macro | `kernel/syscalls.c:2033` | `#define LINUX_WINSIZE_LEN` |
| `MINIOS_SYSCALL_BASE` | macro | `kernel/syscalls.c:260` | `#define MINIOS_SYSCALL_BASE` |
| `MINIOS_SYSCALL_COUNT` | macro | `kernel/syscalls.c:261` | `#define MINIOS_SYSCALL_COUNT` |
| `NAP_TICK_US` | macro | `kernel/syscalls.c:2307` | `#define NAP_TICK_US` |
| `NULL` | function | `kernel/syscalls.c:183` | `* on NULL (already released or never owned). */ void kfd_view_release(proc_t *p)` |
| `PROC_SELF_EXE` | macro | `kernel/syscalls.c:2510` | `#define PROC_SELF_EXE` |
| `SC_EXTRA_COUNT` | macro | `kernel/syscalls.c:3895` | `#define SC_EXTRA_COUNT` |
| `SC_RECORD_LEN` | macro | `kernel/syscalls.c:3956` | `#define SC_RECORD_LEN` |
| `SYSCALL_TRACE` | macro | `kernel/syscalls.c:693` | `#define SYSCALL_TRACE` |
| `SYS_NOISY_GETC_RAW` | macro | `kernel/syscalls.c:716` | `#define SYS_NOISY_GETC_RAW` |
| `SYS_NOISY_KBD` | macro | `kernel/syscalls.c:714` | `#define SYS_NOISY_KBD` |
| `SYS_NOISY_MOUSE` | macro | `kernel/syscalls.c:715` | `#define SYS_NOISY_MOUSE` |
| `SYS_NOISY_TIME` | macro | `kernel/syscalls.c:713` | `#define SYS_NOISY_TIME` |
| `TRACE_HINT_NONE` | macro | `kernel/syscalls.c:3917` | `#define TRACE_HINT_NONE` |
| `TRACE_HINT_PATH` | macro | `kernel/syscalls.c:3918` | `#define TRACE_HINT_PATH` |
| `access_kpath` | function | `kernel/syscalls.c:2139` | `static long access_kpath(const char *path, long want)` |
| `access_resolved` | function | `kernel/syscalls.c:2112` | `static long access_resolved(const char *resolved, long want, int effective)` |
| `batch_kdispatch` | function | `kernel/syscalls.c:502` | `static long batch_kdispatch(uint32_t opcode)` |
| `by` | function | `kernel/syscalls.c:242` | `* is indexed by (syscall_number - 200). New syscalls are added by: * 1. Adding a MINIOS_SYS_* constant to...` |
| `clock` | function | `kernel/syscalls.c:2344` | `* clock (the monotonic TSC clock times it, as Linux does: glibc sends * every nanosleep here as a relative...` |
| `clock_gettime` | function | `kernel/syscalls.c:2348` | `* clock_gettime(1) reads. */ static long sys_linux_clock_nanosleep(long a1, long a2, long a3, lon...` |
| `console_user_write` | function | `kernel/syscalls.c:784` | `static void console_user_write(const char *buf, long cnt)` |
| `cred_syscall` | function | `kernel/syscalls.c:2660` | `static long cred_syscall(cred_op_t op, long a1, long a2, long a3)` |
| `cwd` | function | `kernel/syscalls.c:960` | `* ENAMETOOLONG instead of silently resolving against the cwd (the bug  * that broke shutil.rmtree...` |
| `do_open_kpath` | function | `kernel/syscalls.c:913` | `static long do_open_kpath(const char *path, long flags)` |
| `do_open_path` | function | `kernel/syscalls.c:946` | `static long do_open_path(const char *path, long flags)` |
| `fd_meta` | function | `kernel/syscalls.c:2913` | `static long fd_meta(long fd, int op, unsigned int a, unsigned int b)` |
| `fd_write` | function | `kernel/syscalls.c:803` | `static long fd_write(long fd, const char *buf, long cnt)` |
| `first` | function | `kernel/syscalls.c:1626` | `* passes under mm_lock: validate every page first (present, user,  * private), then apply, so a h...` |
| `fs_meta_kpath` | function | `kernel/syscalls.c:2876` | `static long fs_meta_kpath(const char *path, int op, unsigned int a, unsigned int b)` |
| `k_syscall_spawn` | function | `kernel/syscalls.c:4410` | `static int k_syscall_spawn(const char *path, const char *redirect,                              i...` |
| `kfd_claim` | function | `kernel/syscalls.c:1047` | `static long kfd_claim(KFILE *f)` |
| `kfd_claim_from` | function | `kernel/syscalls.c:1022` | `static long kfd_claim_from(KFILE *f, long minfd, int cloexec)` |
| `kfd_cloexec_get` | function | `kernel/syscalls.c:1111` | `static int kfd_cloexec_get(long fd)` |
| `kfd_cloexec_set` | function | `kernel/syscalls.c:1121` | `static void kfd_cloexec_set(long fd, int on)` |
| `kfd_get` | function | `kernel/syscalls.c:94` | `KFILE *kfd_get(int fd)` |
| `kfd_install` | function | `kernel/syscalls.c:882` | `static long kfd_install(KFILE *f, int cloexec)` |
| `kfd_poll_revents` | function | `kernel/syscalls.c:1240` | `int kfd_poll_revents(int fd)` |
| `kfd_put` | function | `kernel/syscalls.c:107` | `void kfd_put(KFILE *f)` |
| `kfd_same_file` | function | `kernel/syscalls.c:120` | `int kfd_same_file(int fd, KFILE *f)` |
| `kfd_view_cloexec` | function | `kernel/syscalls.c:214` | `void kfd_view_cloexec(void)` |
| `kfd_view_count` | function | `kernel/syscalls.c:132` | `static int kfd_view_count(kfd_view_t *v)` |
| `kfd_view_current` | function | `kernel/syscalls.c:65` | `static kfd_view_t *kfd_view_current(void)` |
| `kfd_view_root` | function | `kernel/syscalls.c:75` | `kfd_view_t *kfd_view_root(void)` |
| `kfile_readable_bytes` | function | `kernel/syscalls.c:2039` | `static int kfile_readable_bytes(KFILE *f)` |
| `kfile_status_flags` | function | `kernel/syscalls.c:1132` | `static long kfile_status_flags(KFILE *f)` |
| `kiovec` | struct | `kernel/syscalls.c:691` | `` |
| `kstat_clear` | function | `kernel/syscalls.c:3023` | `static void kstat_clear(unsigned long *st)` |
| `kstat_common` | function | `kernel/syscalls.c:3029` | `static void kstat_common(unsigned long *st, unsigned mode, unsigned uid,                         ...` |
| `kstat_fill_fd` | function | `kernel/syscalls.c:3091` | `static long kstat_fill_fd(long fd, unsigned long *st, int *have_times)` |
| `kstat_fill_path` | function | `kernel/syscalls.c:3045` | `static long kstat_fill_path(const char *resolved, unsigned long *st,                             ...` |
| `kstatfs_fill_minifs` | function | `kernel/syscalls.c:3172` | `static void kstatfs_fill_minifs(struct linux_statfs_buf *fs)` |
| `kstatfs_fill_ramdisk` | function | `kernel/syscalls.c:3188` | `static void kstatfs_fill_ramdisk(struct linux_statfs_buf *fs)` |
| `kstatx_fill` | function | `kernel/syscalls.c:3150` | `static void kstatx_fill(const unsigned long *st, struct linux_statx_buf *x,                      ...` |
| `ksyscall` | function | `kernel/syscalls.c:4009` | `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `ksyscall_dispatch` | function | `kernel/syscalls.c:4083` | `static long ksyscall_dispatch(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `linux_sleep_until` | function | `kernel/syscalls.c:2310` | `static int linux_sleep_until(unsigned long (*now)(void), unsigned long deadline_us)` |
| `linux_statfs_buf` | struct | `kernel/syscalls.c:3002` | `` |
| `linux_statx_buf` | struct | `kernel/syscalls.c:2975` | `` |
| `linux_statx_ts` | struct | `kernel/syscalls.c:2969` | `` |
| `linux_sysinfo_buf` | struct | `kernel/syscalls.c:3634` | `` |
| `linux_timespec` | struct | `kernel/syscalls.c:2964` | `` |
| `linux_timespec_us` | function | `kernel/syscalls.c:2295` | `static long linux_timespec_us(long ts)` |
| `long` | function | `kernel/syscalls.c:2350` | `unsigned long (*now)(void);` |
| `minios_syscall_entry_t` | struct | `kernel/syscalls.c:255` | `` |
| `mm_ensure_cur` | function | `kernel/syscalls.c:1349` | `static int mm_ensure_cur(unsigned long start, unsigned long end)` |
| `mmap_range_free` | function | `kernel/syscalls.c:1414` | `static int mmap_range_free(unsigned long base, unsigned long len)` |
| `mmap_tag_file` | function | `kernel/syscalls.c:1399` | `static int mmap_tag_file(unsigned long base, int ino, unsigned long off)` |
| `mprotect_pte` | function | `kernel/syscalls.c:1602` | `static volatile unsigned long *mprotect_pte(unsigned long cr3,         unsigned long va)` |
| `node` | function | `kernel/syscalls.c:1748` | `* mapping is one exact live VMA node (what mmap inserts);` |
| `open_wants` | function | `kernel/syscalls.c:904` | `static unsigned open_wants(long flags)` |
| `path_for` | function | `kernel/syscalls.c:633` | `static long path_for(const char *path, char *out, unsigned want)` |
| `proc_spawn_elf` | function | `kernel/syscalls.c:4395` | `* proc_spawn_elf (the same path mrun uses) and the caller blocks in * do_waitpid, so the parent address space is...` |
| `products` | function | `kernel/syscalls.c:4070` | `* products (writev cnt*sizeof, poll a2*8, spawn (argc+1)*sizeof) are  * pre-bounded against (END-...` |
| `readlink` | function | `kernel/syscalls.c:4256` | `* readlink (89). */ return readlink_path((const char *)a2, (char *)a3, a4);` |
| `readlink_path` | function | `kernel/syscalls.c:2515` | `static long readlink_path(const char *path, char *buf, long bufsz)` |
| `redirect_veiled` | function | `kernel/syscalls.c:4405` | `static int redirect_veiled(const char *redirect)` |
| `rmdir_kpath` | function | `kernel/syscalls.c:2832` | `static long rmdir_kpath(const char *path)` |
| `sb16_audio_device` | function | `kernel/syscalls.c:402` | `static device_t *sb16_audio_device(void)` |
| `sc_extra_name` | struct | `kernel/syscalls.c:3872` | `` |
| `sc_hex` | function | `kernel/syscalls.c:3981` | `static void sc_hex(unsigned long v)` |
| `sc_log` | struct | `kernel/syscalls.c:3958` | `` |
| `sc_record` | struct | `kernel/syscalls.c:3957` | `` |
| `sc_record` | function | `kernel/syscalls.c:3961` | `static void sc_record(long n, long a1, long a2, long a3, long ret)` |
| `sc_record_dump` | function | `kernel/syscalls.c:3991` | `void sc_record_dump(int pid)` |
| `split` | function | `kernel/syscalls.c:1552` | `* hold a split (the mapping is restored untouched). */ static long sys_linux_munmap(long a1, long...` |
| `sys_linux_accept` | function | `kernel/syscalls.c:2189` | `static long sys_linux_accept(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_accept4` | function | `kernel/syscalls.c:2418` | `static long sys_linux_accept4(long a1, long a2, long a3, long a4,                               l...` |
| `sys_linux_access` | function | `kernel/syscalls.c:2146` | `static long sys_linux_access(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_arch_prctl` | function | `kernel/syscalls.c:2624` | `static long sys_linux_arch_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_bind` | function | `kernel/syscalls.c:2178` | `static long sys_linux_bind(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_brk` | function | `kernel/syscalls.c:1358` | `static long sys_linux_brk(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_chdir` | function | `kernel/syscalls.c:3655` | `static long sys_linux_chdir(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_chmod` | function | `kernel/syscalls.c:2895` | `static long sys_linux_chmod(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_chown` | function | `kernel/syscalls.c:2902` | `static long sys_linux_chown(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_close` | function | `kernel/syscalls.c:1308` | `static long sys_linux_close(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_close_range` | function | `kernel/syscalls.c:1193` | `static long sys_linux_close_range(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_connect` | function | `kernel/syscalls.c:2172` | `static long sys_linux_connect(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_copy_file_range` | function | `kernel/syscalls.c:3514` | `static long sys_linux_copy_file_range(long a1, long a2, long a3, long a4,                        ...` |
| `sys_linux_dup` | function | `kernel/syscalls.c:1259` | `static long sys_linux_dup(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_dup2` | function | `kernel/syscalls.c:1274` | `static long sys_linux_dup2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_dup3` | function | `kernel/syscalls.c:1183` | `static long sys_linux_dup3(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_eventfd` | function | `kernel/syscalls.c:1232` | `static long sys_linux_eventfd(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_eventfd2` | function | `kernel/syscalls.c:1219` | `static long sys_linux_eventfd2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_faccessat` | function | `kernel/syscalls.c:2152` | `static long sys_linux_faccessat(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_faccessat2` | function | `kernel/syscalls.c:3476` | `static long sys_linux_faccessat2(long a1, long a2, long a3, long a4,                             ...` |
| `sys_linux_fadvise64` | function | `kernel/syscalls.c:3603` | `static long sys_linux_fadvise64(long a1, long a2, long a3, long a4,                              ...` |
| `sys_linux_fchmod` | function | `kernel/syscalls.c:2930` | `static long sys_linux_fchmod(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fchown` | function | `kernel/syscalls.c:2935` | `static long sys_linux_fchown(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fchownat` | function | `kernel/syscalls.c:3346` | `static long sys_linux_fchownat(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fdatasync` | function | `kernel/syscalls.c:2455` | `static long sys_linux_fdatasync(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_flock` | function | `kernel/syscalls.c:2441` | `static long sys_linux_flock(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fstat` | function | `kernel/syscalls.c:2561` | `static long sys_linux_fstat(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fstatfs` | function | `kernel/syscalls.c:3277` | `static long sys_linux_fstatfs(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fsync` | function | `kernel/syscalls.c:2450` | `static long sys_linux_fsync(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_ftruncate` | function | `kernel/syscalls.c:3332` | `static long sys_linux_ftruncate(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_futex` | function | `kernel/syscalls.c:305` | `static long sys_linux_futex(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getcwd` | function | `kernel/syscalls.c:2460` | `static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getdents64` | function | `kernel/syscalls.c:579` | `static long sys_linux_getdents64(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getegid` | function | `kernel/syscalls.c:2683` | `static long sys_linux_getegid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_geteuid` | function | `kernel/syscalls.c:2678` | `static long sys_linux_geteuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getgid` | function | `kernel/syscalls.c:2673` | `static long sys_linux_getgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getgroups` | function | `kernel/syscalls.c:2718` | `static long sys_linux_getgroups(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getpeername` | function | `kernel/syscalls.c:2388` | `static long sys_linux_getpeername(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getresgid` | function | `kernel/syscalls.c:2761` | `static long sys_linux_getresgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getresuid` | function | `kernel/syscalls.c:2748` | `static long sys_linux_getresuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getsockname` | function | `kernel/syscalls.c:2382` | `static long sys_linux_getsockname(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getsockopt` | function | `kernel/syscalls.c:2375` | `static long sys_linux_getsockopt(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_gettimeofday` | function | `kernel/syscalls.c:2601` | `static long sys_linux_gettimeofday(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getuid` | function | `kernel/syscalls.c:2668` | `static long sys_linux_getuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_listen` | function | `kernel/syscalls.c:2184` | `static long sys_linux_listen(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_lseek` | function | `kernel/syscalls.c:1331` | `static long sys_linux_lseek(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_madvise` | function | `kernel/syscalls.c:2786` | `static long sys_linux_madvise(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mkdir` | function | `kernel/syscalls.c:2794` | `static long sys_linux_mkdir(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mlock` | function | `kernel/syscalls.c:3620` | `static long sys_linux_mlock(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mmap` | function | `kernel/syscalls.c:1423` | `static long sys_linux_mmap(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mremap` | function | `kernel/syscalls.c:1753` | `static long sys_linux_mremap(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_nanosleep` | function | `kernel/syscalls.c:2333` | `static long sys_linux_nanosleep(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_open` | function | `kernel/syscalls.c:951` | `static long sys_linux_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pidfd_open` | function | `kernel/syscalls.c:3703` | `static long sys_linux_pidfd_open(long a1, long a2, long a3, long a4,                             ...` |
| `sys_linux_pidfd_send_signal` | function | `kernel/syscalls.c:3725` | `static long sys_linux_pidfd_send_signal(long a1, long a2, long a3, long a4,                      ...` |
| `sys_linux_pipe` | function | `kernel/syscalls.c:1105` | `static long sys_linux_pipe(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pipe2` | function | `kernel/syscalls.c:1077` | `static long sys_linux_pipe2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_poll` | function | `kernel/syscalls.c:2424` | `static long sys_linux_poll(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_prctl` | function | `kernel/syscalls.c:2537` | `static long sys_linux_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pread64` | function | `kernel/syscalls.c:3300` | `static long sys_linux_pread64(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_prlimit64` | function | `kernel/syscalls.c:2240` | `static long sys_linux_prlimit64(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pselect6` | function | `kernel/syscalls.c:2436` | `static long sys_linux_pselect6(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pwrite64` | function | `kernel/syscalls.c:3316` | `static long sys_linux_pwrite64(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_read` | function | `kernel/syscalls.c:731` | `static long sys_linux_read(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_readlink` | function | `kernel/syscalls.c:2531` | `static long sys_linux_readlink(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_recvfrom` | function | `kernel/syscalls.c:2200` | `static long sys_linux_recvfrom(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_recvmsg` | function | `kernel/syscalls.c:2410` | `static long sys_linux_recvmsg(long a1, long a2, long a3, long a4,                               l...` |
| `sys_linux_rename` | function | `kernel/syscalls.c:2546` | `static long sys_linux_rename(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_rmdir` | function | `kernel/syscalls.c:2855` | `static long sys_linux_rmdir(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sched_getaffinity` | function | `kernel/syscalls.c:2273` | `static long sys_linux_sched_getaffinity(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_select` | function | `kernel/syscalls.c:2431` | `static long sys_linux_select(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendmmsg` | function | `kernel/syscalls.c:2400` | `static long sys_linux_sendmmsg(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendmsg` | function | `kernel/syscalls.c:2394` | `static long sys_linux_sendmsg(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendto` | function | `kernel/syscalls.c:2195` | `static long sys_linux_sendto(long a1, long a2, long a3, long a4, long a5, long a6)` |

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)

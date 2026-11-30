# Subsystem: kernel (page 3 of 5)
Previous: [KB_kernel_p2.md](KB_kernel_p2.md)

## kernel/shell.c
- Doc: ShellRunDir: Runnable-file lookup: a bare name is mapped to a toolchain directory by its suffix...
- Layer: utility
- Language: c
- Symbols:
  - `job_row` (struct, line 2093)
  - `ps_row` (struct, line 3806)
  - `ShellRunDir` (struct, line 63)
  - `shell_queue_launch` (function, line 89) `void shell_queue_launch(const char *cmd)`
  - `shell_readline_active` (function, line 117) `int shell_readline_active(void)`
  - `shell_focus_park` (function, line 118) `void shell_focus_park(void)`
  - `shell_focus_restore` (function, line 123) `void shell_focus_restore(void)`
  - `shell_prompt` (function, line 150) `static void shell_prompt(void)`
  - `shell_parse_vol` (function, line 160) `static int shell_parse_vol(const char *s, unsigned *out)`
  - `shell_readline_buf` (function, line 186) `void shell_readline_buf(char *buf, int size)`
  - `shell_name_base` (function, line 215) `static const char *shell_name_base(const char *path)`
  - `shell_complete_tier` (function, line 240) `static int shell_complete_tier(const char *nm)`
  - `shell_complete_replace` (function, line 252) `static void shell_complete_replace(char *buf, int size, int *pos,
                               ...`
  - `shell_complete_minifs_arg` (function, line 273) `static void shell_complete_minifs_arg(const char *word, unsigned long wlen,
                     ...`
  - `shell_readline` (function, line 340) `static void shell_readline(void)`
  - `shell_hist_show` (function, line 348) `static void shell_hist_show(char *buf, int size, int *pos, const char *text)`
  - `shell_line_repaint` (function, line 370) `static void shell_line_repaint(char *buf, int size, int pos)`
  - `shell_line_insert` (function, line 383) `static void shell_line_insert(char *buf, int size, int *pos, char c)`
  - `shell_line_backspace` (function, line 392) `static void shell_line_backspace(char *buf, int size, int *pos)`
  - `shell_line_delete` (function, line 400) `static void shell_line_delete(char *buf, int size, int *pos)`
  - `shell_line_kill_front` (function, line 407) `static void shell_line_kill_front(char *buf, int size, int *pos)`
  - `shell_line_kill_tail` (function, line 414) `static void shell_line_kill_tail(char *buf, int size, int *pos)`
  - `shell_line_kill_word` (function, line 419) `static void shell_line_kill_word(char *buf, int size, int *pos)`
  - `shell_hist_newest_match` (function, line 431) `static int shell_hist_newest_match(const char *prefix, unsigned long plen)`
  - `line` (function, line 448) `* to the live line (handled by the caller resetting shell_hist_idx). */
static void shell_hist_na...`
  - `shell_readline_hist` (function, line 493) `static void shell_readline_hist(char *buf, int size)`
  - `shell_parse` (function, line 828) `int shell_parse(char *line, char **argv, int max_args)`
  - `shell_run_init` (function, line 857) `static void shell_run_init(void)`
  - `shell_run` (function, line 896) `void shell_run(void)`
  - `shell_load` (function, line 968) `static int shell_load(const char *fname, char *progname_out, void **entry_out)`
  - `shell_cmd_poweroff` (function, line 1033) `static void shell_cmd_poweroff(void)`
  - `shell_cmd_reboot` (function, line 1040) `static void shell_cmd_reboot(void)`
  - `shell_run_dir_for` (function, line 1055) `static const ShellRunDir *shell_run_dir_for(const char *name)`
  - `shell_file_is_real` (function, line 1073) `static int shell_file_is_real(const char *resolved)`
  - `shell_resolve_run` (function, line 1085) `static int shell_resolve_run(const char *name, char *out, unsigned cap)`
  - `etrel_path_trusted` (function, line 1127) `static int etrel_path_trusted(const char *full)`
  - `shell_run_elf_buf_path` (function, line 1167) `static int shell_run_elf_buf_path(const char *data, unsigned size, int argc,
                    ...`
  - `shell_run_elf_file` (function, line 1200) `static int shell_run_elf_file(const char *full, int argc, char **argv)`
  - `shell_run_elf_minifs` (function, line 1213) `static int shell_run_elf_minifs(const char *name, int argc, char **argv)`
  - `shell_run_cvm` (function, line 1270) `static int shell_run_cvm(const char *full, int argc, char **argv)`
  - `shell_run_file` (function, line 1306) `static int shell_run_file(const char *name, int argc, char **argv)`
  - `shell_read_elf_bytes` (function, line 1350) `static int shell_read_elf_bytes(const char *name, unsigned char **out,
                          ...`
  - `code` (function, line 1416) `* the last exit code (130 when interrupted). */
static int shell_wait_fg(int *pids, int n, int ki...`
  - `shell_cmd_mrun` (function, line 1470) `static void shell_cmd_mrun(int argc, char **argv)`
  - `shell_run_bg` (function, line 1518) `static void shell_run_bg(const char *name, int argc, char **argv)`
  - `desktop_path` (function, line 1561) `static void desktop_path(const char *name, char *dst, unsigned cap)`
  - `desktop_flag` (function, line 1570) `static void desktop_flag(const char *name)`
  - `desktop_flag_on` (function, line 1580) `static int desktop_flag_on(const char *name)`
  - `flows` (function, line 1594) `* and external flows (make wl) set it themselves. */
static void desktop_unflag(const char *name)`
  - `desktop_srv_alive` (function, line 1602) `static int desktop_srv_alive(void)`
  - `shell_cmd_desktop` (function, line 1618) `static void shell_cmd_desktop(int argc, char **argv)`
  - `shell_run_any` (function, line 1682) `int shell_run_any(const char *name, int argc, char **argv)`
  - `gfx_parse_int` (function, line 1755) `static int gfx_parse_int(const char *s, int *out)`
  - `gfx_read_palette` (function, line 1775) `static void gfx_read_palette(unsigned char pal[768])`
  - `shell_cmd_gfx` (function, line 1782) `static void shell_cmd_gfx(int argc, char **argv)`
  - `shell_cmd_wm` (function, line 1934) `static void shell_cmd_wm(int argc, char **argv)`
  - `tree` (function, line 2079) `* tree (mmap-heavy jobs stay best-effort), legacy blocking `run` ignores
 * Ctrl+C (it never poll...`
  - `shell_cmd_jobs` (function, line 2092) `static void shell_cmd_jobs(void)`
  - `shell_has_child` (function, line 2121) `static int shell_has_child(int pid)`
  - `shell_cmd_wait` (function, line 2131) `static void shell_cmd_wait(int argc, char **argv)`
  - `shell_cmd_kill` (function, line 2166) `static void shell_cmd_kill(int argc, char **argv)`
  - `shell_cmd_mem` (function, line 2189) `static void shell_cmd_mem(void)`
  - `VMA` (function, line 2222) `* plus the live VMA (mmap) tree. The walk is bounded (64-deep explicit
 * stack, 128 regions prin...`
  - `to` (function, line 2295) `* actually trap to (brk/mmap/munmap/mprotect) and says so up front. */
static void shell_cmd_trac...`
  - `shell_parse_u64` (function, line 2364) `static int shell_parse_u64(const char *s, unsigned long *out)`
  - `shell_parse_long` (function, line 2380) `int shell_parse_long(const char *s, long *out)`
  - `shell_parse_pid` (function, line 2401) `int shell_parse_pid(const char *s, int min_pid, int *out)`
  - `shell_cmd_gdb` (function, line 2416) `static void shell_cmd_gdb(int argc, char **argv)`
  - `shell_cmd_hash` (function, line 2459) `static void shell_cmd_hash(int argc, char **argv)`
  - `shell_resolve_arg` (function, line 2478) `static int shell_resolve_arg(const char *cmd, const char *arg,
                             const...`
  - `shell_httpd_one` (function, line 2584) `static void shell_httpd_one(int child, const char *root)`
  - `shell_httpd_serve` (function, line 2669) `static void shell_httpd_serve(unsigned short port, const char *root,
        int max_conn)`
  - `shell_cross_ls` (function, line 2836) `static void shell_cross_ls(const char *drv, const char *imgarg,
                           const ...`
  - `shell_cross_cat` (function, line 2877) `static void shell_cross_cat(const char *drv, const char *imgarg,
                            cons...`
  - `shell_exec_builtin` (function, line 2919) `void shell_exec_builtin(int argc, char **argv)`
  - `driver` (function, line 3351) `* stream through the fat: VFS driver ("img:fatpath" per open,
     * registered at boot beside me...`
  - `shell_is_pipe_tok` (function, line 4189) `static int shell_is_pipe_tok(const char *a)`
  - `shell_run_stage` (function, line 4228) `static char *shell_run_stage(char **sargv, int sargc,
        const char *input, unsigned long in...`
  - `shell_run_pipeline` (function, line 153) `static int shell_run_pipeline(char **argv, int argc, const char *redir_path, int redir_append, int redirected);`
  - `text` (function, line 596) `* swallowed the sequence as plain text ("5~" in the * line) and the history was unreachable from the * prompt. */...`
  - `root` (function, line 667) `* MiniFS root (where the big ELFs live under bare names), * and only the highest-priority non-empty tier is kept. An...`
  - `desktop_unflag` (function, line 850) `static void desktop_unflag(const char *name);`
  - `window` (function, line 1343) `* window (proc_spawn_elf) and waits for all of them. The 100 Hz timer * preempts the BSP across the READY set, so...`
  - `this` (function, line 1548) `* boot into the tiled Wayland desktop: every NK app started after * this (paint, vedit, file, nuklear, doomedit...`
  - `context` (function, line 1709) `* ISR context (which corrupts the running program's state) or * nesting a second foreground run inside the wait. */...`
  - `terminal` (function, line 2994) `* sequence clears serial consoles and is swallowed without * garbage by the framebuffer terminal (vedit pattern). */...`
  - `frame` (function, line 3808) `* not live in this frame (stack discipline, CLAUDE.md). */ struct ps_row *snap = (struct ps_row...`
  - `stdout` (function, line 4177) `* the pipe exactly like stdout (`2>` is an alias of `>`). * Per-stage `exit code:` lines report to the console...`
  - `XXH_STATIC_LINKING_ONLY` (macro, line 27) `#define XXH_STATIC_LINKING_ONLY`
  - `SHELL_CVM_INTERP` (macro, line 55) `#define SHELL_CVM_INTERP`
  - `SHELL_RUN_DIRS` (macro, line 74) `#define SHELL_RUN_DIRS`
  - `SHELL_HIST_MAX` (macro, line 100) `#define SHELL_HIST_MAX`
  - `SHELL_BUILTIN_COUNT` (macro, line 234) `#define SHELL_BUILTIN_COUNT`
  - `HTTPD_REQ_CAP` (macro, line 2577) `#define HTTPD_REQ_CAP`
  - `HTTPD_IO_CHUNK` (macro, line 2578) `#define HTTPD_IO_CHUNK`
  - `SHELL_LS_CAP` (macro, line 2835) `#define SHELL_LS_CAP`
  - `PIPE_HOP_MAX` (macro, line 4187) `#define PIPE_HOP_MAX`
- Depends on: `headers/acpi_hw.h`, `headers/drivers/ahci.h`, `headers/drivers/kbd.h`, `headers/drivers/nvme.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/virtio_net.h`, `headers/drivers/xhci.h`, `headers/editor.h`, `headers/ext4.h`, `headers/fat32.h`, `headers/httpd.h`, `headers/kernel/console_in.h`, `headers/minifetch.h`, `headers/minifs.h`, `headers/net.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/proc_sec.h`, `headers/rtc.h`, `headers/sb16.h`, `headers/sched.h`, `headers/shell.h`, `headers/smp.h`, `headers/spawn.h`, `headers/tlb.h`, `headers/vga_fb.h`, `headers/wm_layout.h`, `headers/wm_notify.h`, `headers/zip.h`

## kernel/spawn.c
- Doc: Docstring: Save the caller shared-window view into ctx.
- Layer: utility
- Language: c
- Symbols:
  - `spawn_backup` (function, line 11) `int spawn_backup(spawn_ctx_t *ctx)`
  - `spawn_restore` (function, line 38) `void spawn_restore(spawn_ctx_t *ctx)`
  - `spawn_free_argv` (function, line 87) `void spawn_free_argv(char **kargv, int argc)`
  - `spawn_copy_argv` (function, line 99) `char **spawn_copy_argv(int argc, const char **uargv)`
  - `spawn_validate_argv` (function, line 143) `int spawn_validate_argv(int argc, const char **uargv)`
  - `spawn_load_image` (function, line 161) `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out)`
  - `spawn_run_rel` (function, line 196) `static int spawn_run_rel(const char *resolved, const char *redirect,
                         uns...`
  - `spawn_run_exec` (function, line 222) `static int spawn_run_exec(const char *resolved, const char *redirect,
                           ...`
  - `spawn_execute` (function, line 268) `int spawn_execute(const char *resolved, const char *redirect,
                  unsigned char *da...`
- Depends on: `headers/arch/x86/msr.h`, `headers/arena.h`, `headers/minifs.h`, `headers/sched.h`, `headers/spawn.h`, `headers/vga_fb.h`, `headers/vma.h`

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
  - `kmemcpy` (function, line 73) `NO_LOOP_IDIOM void *kmemcpy(void *dst, const void *src, unsigned long n)`
  - `kmemset` (function, line 80) `NO_LOOP_IDIOM void *kmemset(void *dst, int c, unsigned long n)`
  - `kmemcmp` (function, line 86) `int kmemcmp(const void *a, const void *b, unsigned long n)`
  - `kmemmove` (function, line 92) `NO_LOOP_IDIOM void *kmemmove(void *dst, const void *src, unsigned long n)`
  - `memcpy` (function, line 104) `void *memcpy(void *dst, const void *src, unsigned long n)`
  - `memmove` (function, line 108) `void *memmove(void *dst, const void *src, unsigned long n)`
  - `memset` (function, line 112) `void *memset(void *dst, int c, unsigned long n)`
  - `memcmp` (function, line 116) `int memcmp(const void *a, const void *b, unsigned long n)`
  - `katol` (function, line 120) `long katol(const char *s)`
  - `NO_LOOP_IDIOM` (macro, line 68) `#define NO_LOOP_IDIOM`
- Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/doomdef.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/doomgeneric_soso.c`, `progs/doomgeneric/doomgeneric_sosox.c`, `progs/doomgeneric/doomgeneric_xlib.c`, `progs/doomgeneric/f_wipe.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_endoom.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_cheat.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/v_video.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_wad.c`, `progs/file/file.c`, `progs/file/file_assoc.h`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/media_unavailable.c`, `progs/freedomui/platform_minios.c`, `progs/freedomui/ps2_keymap.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/nuklear/nuklear_minios.c`, `progs/nuklear/nuklear_theme.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/quake2generic/q2generic_minios.c`, `progs/quake2generic/snddma_minios.c`, `progs/src/apsse.c`, `progs/src/cvmfmt.c`, `progs/src/freedom.c`, `progs/src/freedom_wl.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxsecc.c`, `progs/src/lxtls.c`, `progs/src/opl3.c`, `progs/src/pip.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wl_pixbuf.h`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_acpi.c`, `tests/test_arena.c`, `tests/test_blur.c`, `tests/test_driver.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fault.c`, `tests/test_file_assoc.c`, `tests/test_freedomui.c`, `tests/test_httpd.c`, `tests/test_ldso.c`, `tests/test_leakcheck.c`, `tests/test_minios_png.c`, `tests/test_paint.c`, `tests/test_pcache.c`, `tests/test_pcm.c`, `tests/test_ps2_keymap.c`, `tests/test_sanitize.c`, `tests/test_seccomp_bpf.c`, `tests/test_select_map.c`, `tests/test_sign.c`, `tests/test_theme.c`, `tests/test_usbhid.c`, `tests/test_vedit_build.c`, `tests/test_wl.c`, `tests/test_xhci.c`, `tls_test.c`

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

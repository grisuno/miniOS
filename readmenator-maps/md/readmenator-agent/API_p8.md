# API (page 8 of 22)
Previous: [API_p7.md](API_p7.md)

## kernel/shell.c
Depends on: `headers/acpi_hw.h`, `headers/drivers/ahci.h`, `headers/drivers/kbd.h`, `headers/drivers/nvme.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/virtio_net.h`, `headers/drivers/xhci.h`, `headers/editor.h`, `headers/ext4.h`, `headers/fat32.h`, `headers/httpd.h`, `headers/kernel/console_in.h`, `headers/ksignal.h`, `headers/minifetch.h`, `headers/minifs.h`, `headers/net.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/proc_sec.h`, `headers/rtc.h`, `headers/sb16.h`, `headers/sched.h`, `headers/shell.h`, `headers/smp.h`, `headers/spawn.h`, `headers/tlb.h`, `headers/tty.h`, `headers/vga_fb.h`, `headers/wm_layout.h`, `headers/wm_notify.h`, `headers/zip.h`
- `shell_queue_launch` (function) `kernel/shell.c:91` `void shell_queue_launch(const char *cmd)` -- Queue a desktop-icon command to run after the current user program exits.
- `shell_readline_active` (function) `kernel/shell.c:119` `int shell_readline_active(void)`
- `shell_focus_park` (function) `kernel/shell.c:120` `void shell_focus_park(void)`
- `shell_focus_restore` (function) `kernel/shell.c:125` `void shell_focus_restore(void)`
- `shell_prompt` (function) `kernel/shell.c:152` `static void shell_prompt(void)`
- `shell_run_pipeline` (function) `kernel/shell.c:155` `static int shell_run_pipeline(char **argv, int argc, const char *redir_path, int redir_append, int redirected);`
- `shell_parse_vol` (function) `kernel/shell.c:162` `static int shell_parse_vol(const char *s, unsigned *out)` -- Strict decimal parse for the `vol` builtin: delegates the digit and overflow work to shell_parse_long and clamps the...
- `shell_readline_buf` (function) `kernel/shell.c:188` `void shell_readline_buf(char *buf, int size)` -- Read one line into buf (at most size-1 chars).
- `shell_name_base` (function) `kernel/shell.c:217` `static const char *shell_name_base(const char *path)` -- The component of a ramdisk path after the last '/', or the whole path when * there is no '/'.
- `shell_login_post` (function) `kernel/shell.c:233` `int shell_login_post(const cred_t *c)`
- `shell_session_begin` (function) `kernel/shell.c:240` `static void shell_session_begin(void)`
- `shell_session_end` (function) `kernel/shell.c:249` `static void shell_session_end(void)`
- `shell_complete_tier` (function) `kernel/shell.c:273` `static int shell_complete_tier(const char *nm)` -- Runnable tier of a file name for first-word TAB completion: 0=.elf, 1=.cvm, 2=.o, 3=anything else.
- `shell_complete_replace` (function) `kernel/shell.c:285` `static void shell_complete_replace(char *buf, int size, int *pos,
                               ...`
- `shell_complete_minifs_arg` (function) `kernel/shell.c:306` `static void shell_complete_minifs_arg(const char *word, unsigned long wlen,
                     ...` -- Complete an argument word from MiniFS (the ramdisk loop at the call site covers the ramdisk half).
- `shell_readline` (function) `kernel/shell.c:373` `static void shell_readline(void)`
- `shell_hist_show` (function) `kernel/shell.c:381` `static void shell_hist_show(char *buf, int size, int *pos, const char *text)` -- Redraw the edit line: erase what is shown, then write `text` into buf and onto the console, leaving the text cursor...
- `shell_line_repaint` (function) `kernel/shell.c:403` `static void shell_line_repaint(char *buf, int size, int pos)` -- Repaint the edit line after a cursor move or mid-line edit: erase the whole visible line, rewrite buf, then back the...
- `shell_line_insert` (function) `kernel/shell.c:416` `static void shell_line_insert(char *buf, int size, int *pos, char c)` -- Insert character c into buf at `pos`, shifting the tail right.
- `shell_line_backspace` (function) `kernel/shell.c:425` `static void shell_line_backspace(char *buf, int size, int *pos)` -- Insert character c into buf at `pos`, shifting the tail right.
- `shell_line_delete` (function) `kernel/shell.c:433` `static void shell_line_delete(char *buf, int size, int *pos)` -- kmemmove(buf + *pos + 1, buf + *pos, (unsigned long)(len - *pos + 1)); buf[*pos] = c; (*pos)++; } /* Delete the...
- `shell_line_kill_front` (function) `kernel/shell.c:440` `static void shell_line_kill_front(char *buf, int size, int *pos)` -- int len = (int)kstrlen(buf); if (*pos <= 0) return; kmemmove(buf + *pos - 1, buf + *pos, (unsigned long)(len - *pos...
- `shell_line_kill_tail` (function) `kernel/shell.c:447` `static void shell_line_kill_tail(char *buf, int size, int *pos)` -- static void shell_line_delete(char *buf, int size, int *pos) { int len = (int)kstrlen(buf); if (*pos >= len) return...
- `shell_line_kill_word` (function) `kernel/shell.c:452` `static void shell_line_kill_word(char *buf, int size, int *pos)` -- /* Delete from the cursor to the start of the line (Ctrl+U). static void shell_line_kill_front(char *buf, int size...
- `shell_hist_newest_match` (function) `kernel/shell.c:464` `static int shell_hist_newest_match(const char *prefix, unsigned long plen)` -- Most recent history entry starting with `prefix` (of length plen) that is strictly longer than the prefix, or -1...
- `line` (function) `kernel/shell.c:481` `* to the live line (handled by the caller resetting shell_hist_idx). */
static void shell_hist_na...`
- `shell_readline_hist` (function) `kernel/shell.c:526` `static void shell_readline_hist(char *buf, int size)` -- Shell prompt readline: like shell_readline_buf plus command history.
- `text` (function) `kernel/shell.c:629` `* swallowed the sequence as plain text ("5~" in the * line) and the history was unreachable from the * prompt. */...`
- `root` (function) `kernel/shell.c:700` `* MiniFS root (where the big ELFs live under bare names), * and only the highest-priority non-empty tier is kept. An...`
- `shell_parse` (function) `kernel/shell.c:861` `int shell_parse(char *line, char **argv, int max_args)`
- `desktop_unflag` (function) `kernel/shell.c:883` `static void desktop_unflag(const char *name);`
- `shell_run_init` (function) `kernel/shell.c:890` `static void shell_run_init(void)` -- Startup commands from etc/init: one shell command per line, `#` comments and blank lines skipped.
- `shell_run` (function) `kernel/shell.c:929` `void shell_run(void)`
- `shell_load` (function) `kernel/shell.c:1002` `static int shell_load(const char *fname, char *progname_out, void **entry_out)`
- `shell_cmd_poweroff` (function) `kernel/shell.c:1067` `static void shell_cmd_poweroff(void)` -- Docstring: `poweroff`: ACPI S5 from the parsed FADT and DSDT, then the * legacy QEMU PM port; never returns.
- `shell_cmd_reboot` (function) `kernel/shell.c:1074` `static void shell_cmd_reboot(void)` -- Docstring: `reboot`: FADT reset register, PCI reset port, keyboard * controller pulse, then a triple fault; never...
- `shell_run_dir_for` (function) `kernel/shell.c:1089` `static const ShellRunDir *shell_run_dir_for(const char *name)` -- The toolchain directory that owns `name`, chosen by suffix.
- `shell_file_is_real` (function) `kernel/shell.c:1107` `static int shell_file_is_real(const char *resolved)` -- Is `resolved` (already normalised against the cwd) a real ramdisk file?
- `shell_resolve_run` (function) `kernel/shell.c:1119` `static int shell_resolve_run(const char *name, char *out, unsigned cap)` -- Resolve `name` to a full ramdisk path suitable for running.
- `etrel_path_trusted` (function) `kernel/shell.c:1161` `static int etrel_path_trusted(const char *full)` -- ET_REL trust gate (boyscout fix for ring-0 .o without validation): relocatables execute as kernel extensions, so...
- `shell_run_elf_buf_path` (function) `kernel/shell.c:1201` `static int shell_run_elf_buf_path(const char *data, unsigned size, int argc,
                    ...` -- Run a raw ELF image (ET_REL, ET_EXEC or ET_DYN) already read into `data`. argv[0] is the program name the program sees.
- `shell_run_elf_file` (function) `kernel/shell.c:1234` `static int shell_run_elf_file(const char *full, int argc, char **argv)` -- Load the ramdisk file at `full` and run it as an ELF.
- `shell_run_elf_minifs` (function) `kernel/shell.c:1247` `static int shell_run_elf_minifs(const char *name, int argc, char **argv)` -- Load a Linux ELF from the MiniFS disk and run it (preserves the historical * `run` fallback when a name is not on...
- `shell_run_cvm` (function) `kernel/shell.c:1304` `static int shell_run_cvm(const char *full, int argc, char **argv)` -- Run a `.cvm` module at the resolved path `full`.
- `shell_run_file` (function) `kernel/shell.c:1340` `static int shell_run_file(const char *name, int argc, char **argv)` -- Run `name` as a ramdisk/MiniFS file: `.cvm` modules through the interpreter, ELF files by content through the...
- `window` (function) `kernel/shell.c:1377` `* window (proc_spawn_elf) and waits for all of them. The 100 Hz timer * preempts the BSP across the READY set, so...`
- `shell_read_elf_bytes` (function) `kernel/shell.c:1384` `static int shell_read_elf_bytes(const char *name, unsigned char **out,
                          ...` -- --- Multitask run (mrun): concurrent isolated ELFs ----  `mrun a.elf b.elf ...` loads each ET_EXEC/ET_DYN into its...
- `code` (function) `kernel/shell.c:1450` `* the last exit code (130 when interrupted). */
/* 1 when pid is alive and stopped (job control),...`
- `shell_wait_fg` (function) `kernel/shell.c:1461` `static int shell_wait_fg(int *pids, int n, int kill_on_int)`
- `shell_cmd_mrun` (function) `kernel/shell.c:1533` `static void shell_cmd_mrun(int argc, char **argv)`
- `shell_run_bg` (function) `kernel/shell.c:1582` `static void shell_run_bg(const char *name, int argc, char **argv)` -- `run <elf> &`: background a single isolated ELF (same spawn path as mrun).
- `this` (function) `kernel/shell.c:1613` `* boot into the tiled Wayland desktop: every NK app started after * this (paint, vedit, file, nuklear, doomedit...`
- `desktop_path` (function) `kernel/shell.c:1626` `static void desktop_path(const char *name, char *dst, unsigned cap)`
- `desktop_flag` (function) `kernel/shell.c:1635` `static void desktop_flag(const char *name)`
- `desktop_flag_on` (function) `kernel/shell.c:1645` `static int desktop_flag_on(const char *name)`
- `flows` (function) `kernel/shell.c:1659` `* and external flows (make wl) set it themselves. */
static void desktop_unflag(const char *name)`
- `desktop_srv_alive` (function) `kernel/shell.c:1667` `static int desktop_srv_alive(void)`
- `shell_cmd_desktop` (function) `kernel/shell.c:1683` `static void shell_cmd_desktop(int argc, char **argv)`
- `shell_run_any` (function) `kernel/shell.c:1748` `int shell_run_any(const char *name, int argc, char **argv)` -- Unified dispatcher used by `run` and by bare commands: a registered program wins, then the runnable-file resolver....
- `context` (function) `kernel/shell.c:1775` `* ISR context (which corrupts the running program's state) or * nesting a second foreground run inside the wait. */...`
- `gfx_parse_int` (function) `kernel/shell.c:1821` `static int gfx_parse_int(const char *s, int *out)` -- --- Graphics debugging (`gfx` builtin) ----  The serial console is the observability surface the BDD suite drives...
- `gfx_read_palette` (function) `kernel/shell.c:1841` `static void gfx_read_palette(unsigned char pal[768])` -- Read the current 256-entry VGA DAC palette (3x6-bit per entry, read at 8-bit precision by the kernel's normalisation).
- `shell_cmd_gfx` (function) `kernel/shell.c:1848` `static void shell_cmd_gfx(int argc, char **argv)`
- `shell_cmd_wm` (function) `kernel/shell.c:2000` `static void shell_cmd_wm(int argc, char **argv)` -- `wm <op>` — window-manager operations, exposed as a shell builtin so the tiling-WM behaviour is observable and...
- `tree` (function) `kernel/shell.c:2146` `* tree (mmap-heavy jobs stay best-effort), legacy blocking `run` ignores
 * Ctrl+C (it never poll...`
- `shell_cmd_jobs` (function) `kernel/shell.c:2160` `static void shell_cmd_jobs(void)`
- `shell_has_child` (function) `kernel/shell.c:2189` `static int shell_has_child(int pid)` -- Live-child check for one pid: a slot that is neither FREE nor reparented still belongs to this shell.
- `shell_cmd_wait` (function) `kernel/shell.c:2199` `static void shell_cmd_wait(int argc, char **argv)`
- `shell_cmd_kill` (function) `kernel/shell.c:2234` `static void shell_cmd_kill(int argc, char **argv)`
- `shell_cmd_mem` (function) `kernel/shell.c:2257` `static void shell_cmd_mem(void)` -- `mem` — memory and disk pressure in one screenful: kernel heap use (dlmalloc), ramdisk use versus its cap, MiniFS...
- `VMA` (function) `kernel/shell.c:2290` `* plus the live VMA (mmap) tree. The walk is bounded (64-deep explicit
 * stack, 128 regions prin...`
- `to` (function) `kernel/shell.c:2363` `* actually trap to (brk/mmap/munmap/mprotect) and says so up front. */
static void shell_cmd_trac...`
- `shell_parse_u64` (function) `kernel/shell.c:2432` `static int shell_parse_u64(const char *s, unsigned long *out)` -- Strict unsigned parse for debugger/inspector operands: `0x`-prefixed hex or plain decimal, no signs, no trailing...
- `shell_parse_long` (function) `kernel/shell.c:2448` `int shell_parse_long(const char *s, long *out)` -- Strict signed decimal twin of shell_parse_u64: optional sign, at least one digit, whole string consumed, overflow...
- `shell_parse_pid` (function) `kernel/shell.c:2469` `int shell_parse_pid(const char *s, int min_pid, int *out)` -- Bounded pid parse shared by wait/kill/vmmap: one range check instead of three open-coded copies. min_pid is 1 for...
- `shell_cmd_gdb` (function) `kernel/shell.c:2484` `static void shell_cmd_gdb(int argc, char **argv)` -- `gdb <op>` -- in-OS inspector half of the debugger story.
- `shell_cmd_hash` (function) `kernel/shell.c:2527` `static void shell_cmd_hash(int argc, char **argv)` -- `hash <file>` — XXH64 (64-bit, seed 0) of a ramdisk/MiniFS file, streamed in bounded chunks so a large MiniFS file...
- `shell_resolve_arg` (function) `kernel/shell.c:2546` `static int shell_resolve_arg(const char *cmd, const char *arg,
                             const...` -- Docstring: Resolve `arg` against the cwd into `out` (`RAMDISK_FNAME_LEN` bytes); on failure print `<cmd>: <arg>...
- `shell_httpd_one` (function) `kernel/shell.c:2652` `static void shell_httpd_one(int child, const char *root)` -- Serve one accepted connection: read one request, map GET path onto the VFS mounts under root, stream head + body, close.
- `shell_httpd_serve` (function) `kernel/shell.c:2737` `static void shell_httpd_serve(unsigned short port, const char *root,
        int max_conn)` -- Accept loop: one connection at a time, Ctrl+C quits.
- `shell_cross_ls` (function) `kernel/shell.c:2904` `static void shell_cross_ls(const char *drv, const char *imgarg,
                           const ...` -- List one directory from a cross-filesystem VFS driver (fat:, ext4:) to the console: same "drv:/img:path" addressing...
- `shell_cross_cat` (function) `kernel/shell.c:2945` `static void shell_cross_cat(const char *drv, const char *imgarg,
                            cons...` -- Stream one file from a cross-filesystem VFS driver (fat:, ext4:) to the console: "drv:/img:path" per open (the...
- `shell_exec_builtin` (function) `kernel/shell.c:2987` `void shell_exec_builtin(int argc, char **argv)`
- `terminal` (function) `kernel/shell.c:3067` `* sequence clears serial consoles and is swallowed without * garbage by the framebuffer terminal (vedit pattern). */...`
- `driver` (function) `kernel/shell.c:3458` `* stream through the fat: VFS driver ("img:fatpath" per open,
     * registered at boot beside me...`
- `frame` (function) `kernel/shell.c:3915` `* not live in this frame (stack discipline, CLAUDE.md). */ struct ps_row *snap = (struct ps_row...`
- `stdout` (function) `kernel/shell.c:4284` `* the pipe exactly like stdout (`2>` is an alias of `>`). * Per-stage `exit code:` lines report to the console...`
- `shell_is_pipe_tok` (function) `kernel/shell.c:4296` `static int shell_is_pipe_tok(const char *a)`
- `shell_run_stage` (function) `kernel/shell.c:4335` `static char *shell_run_stage(char **sargv, int sargc,
        const char *input, unsigned long in...` -- Run one pipeline stage with stdin/out doors installed. input may be 0 (first stage reads the live console).

## kernel/signal.c
Depends on: `headers/ksignal.h`, `headers/sanitize.h`, `headers/sched.h`
Imported by: `mcp/minios_mcp.py`, `progs/src/lxabi.c`
- `sig_shared_alloc` (function) `kernel/signal.c:44` `static sig_shared_t *sig_shared_alloc(void)`
- `sigstate_alloc` (function) `kernel/signal.c:52` `static struct sigstate *sigstate_alloc(void)`
- `sig_shared_release` (function) `kernel/signal.c:65` `static void sig_shared_release(sig_shared_t *sh)`
- `sigstate_release` (function) `kernel/signal.c:69` `void sigstate_release(struct sigstate *st)`
- `sigstate_fork` (function) `kernel/signal.c:76` `struct sigstate *sigstate_fork(struct sigstate *parent)` -- return st; } static void sig_shared_release(sig_shared_t *sh) { if (sh && --sh->refcount == 0) kfree(sh); } void...
- `sigstate_share` (function) `kernel/signal.c:95` `struct sigstate *sigstate_share(struct sigstate *parent)` -- CLONE_SIGHAND thread: the action table is shared, pending and * blocked start as the creator's copy and diverge per...
- `sigstate_exec` (function) `kernel/signal.c:109` `void sigstate_exec(struct sigstate *st)` -- execve: handled dispositions reset to default, ignored ones stay * ignored; the blocked mask and pending set survive...
- `sigstate_ensure_locked` (function) `kernel/signal.c:122` `static struct sigstate *sigstate_ensure_locked(proc_t *p)` -- ignored; the blocked mask and pending set survive (POSIX/Linux). void sigstate_exec(struct sigstate *st) { int s; if...
- `signal_terminate_self` (function) `kernel/signal.c:138` `static void signal_terminate_self(int sig)` -- Terminate the caller by sig through the normal exit path, so wait4 * reports WTERMSIG.
- `signal_stop_self` (function) `kernel/signal.c:146` `static void signal_stop_self(int sig)` -- Stop the caller: publish the stop for wait4(WUNTRACED), tell the parent, then sleep until SIGCONT makes the slot...
- `signal_send` (function) `kernel/signal.c:174` `int signal_send(int pid, int sig)` -- Send sig to pid.
- `signal_send_pgrp` (function) `kernel/signal.c:222` `int signal_send_pgrp(int pgid, int sig)` -- Send sig to every live member of process group pgid (kill(-pgid)).
- `signal_pending_current` (function) `kernel/signal.c:243` `int signal_pending_current(void)` -- The signal a blocking syscall should return -EINTR for: the lowest pending, unblocked one that will have an effect...
- `signal_build_frame` (function) `kernel/signal.c:263` `static int signal_build_frame(syscall_frame_t *f, int sig, uint64_t handler,
                    ...` -- Build the Linux x86-64 signal frame below the parked user rsp and redirect the returning syscall frame to the handler.
- `signal_deliver_at_return` (function) `kernel/signal.c:319` `void signal_deliver_at_return(void)` -- Deliver one pending signal to the caller before it returns to ring 3.
- `sys_linux_sigaction` (function) `kernel/signal.c:367` `long sys_linux_sigaction(long a1, long a2, long a3, long a4,
                         long a5, lo...` -- rt_sigaction (13): install or read one disposition. sigsetsize must be 8 (one 64-bit word).
- `sys_linux_sigprocmask` (function) `kernel/signal.c:413` `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4,
                           long a5...` -- rt_sigprocmask (14): how is BLOCK/UNBLOCK/SETMASK over the caller's * blocked set; KILL and STOP never block....
- `sys_linux_sigreturn` (function) `kernel/signal.c:451` `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6)` -- rt_sigreturn (15): the restorer calls it with rsp just past the pretcode word, so the frame starts at rsp - 8.

## kernel/spawn.c
Depends on: `headers/arch/x86/msr.h`, `headers/arena.h`, `headers/minifs.h`, `headers/perm.h`, `headers/sched.h`, `headers/spawn.h`, `headers/vga_fb.h`, `headers/vma.h`
- `spawn_backup` (function) `kernel/spawn.c:12` `int spawn_backup(spawn_ctx_t *ctx)` -- #include "kernel.h" #include "sched.h" #include "vma.h" #include "spawn.h" #include "arena.h" #include "minifs.h"...
- `spawn_restore` (function) `kernel/spawn.c:39` `void spawn_restore(spawn_ctx_t *ctx)` -- if (!ctx->pool_copy) return 0; for (i = 0; i < vma_pool_n; i++) ctx->pool_copy[i] = vma_pool[i]; } ctx->live_root =...
- `spawn_free_argv` (function) `kernel/spawn.c:88` `void spawn_free_argv(char **kargv, int argc)` -- Docstring: Release a copy produced by spawn_copy_argv.
- `spawn_copy_argv` (function) `kernel/spawn.c:100` `char **spawn_copy_argv(int argc, const char **uargv)` -- Docstring: Copy user argv into kernel memory, zero terminated.
- `spawn_validate_argv` (function) `kernel/spawn.c:144` `int spawn_validate_argv(int argc, const char **uargv)` -- slen = (unsigned long)kstrlen(uargv[i]) + 1; dst = (char *)arena_alloc(&a, (size_t)slen, 1); if (!dst) {...
- `spawn_load_image` (function) `kernel/spawn.c:162` `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out)` -- if (!user_range_ok((unsigned long)uargv, (unsigned long)(argc + 1) * sizeof(char *))) return 0; for (i = 0; i <...
- `spawn_image_owner` (function) `kernel/spawn.c:201` `int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid,
                      u...` -- Docstring: Owner and mode of an executable image.
- `spawn_run_rel` (function) `kernel/spawn.c:231` `static int spawn_run_rel(const char *resolved, const char *redirect,
                         uns...` -- if (ino >= 0) { MiniFSInode mi; if (minifs_stat(ino, &mi) >= 0) { uid = mi.uid; gid = mi.gid; mode = mi.mode; return...
- `spawn_run_exec` (function) `kernel/spawn.c:257` `static int spawn_run_exec(const char *resolved, const char *redirect,
                           ...` -- return EFAULT; } entry = elf_load((void *)data, data_size, &base); if (redirect && redirect[0]) did_redirect =...
- `spawn_execute` (function) `kernel/spawn.c:303` `int spawn_execute(const char *resolved, const char *redirect,
                  unsigned char *da...` -- do_kill(pid); do_waitpid(pid); rc = 130; break; } yield(); } } if (did_redirect && redirect_commit(redirect, 0) !=...

## kernel/string.c
Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/doomdef.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/doomgeneric_soso.c`, `progs/doomgeneric/doomgeneric_sosox.c`, `progs/doomgeneric/doomgeneric_xlib.c`, `progs/doomgeneric/f_wipe.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_endoom.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_cheat.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/v_video.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_wad.c`, `progs/file/file.c`, `progs/file/file_assoc.h`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/media_unavailable.c`, `progs/freedomui/platform_minios.c`, `progs/freedomui/ps2_keymap.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/nuklear/nuklear_minios.c`, `progs/nuklear/nuklear_theme.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/quake2generic/q2generic_minios.c`, `progs/quake2generic/snddma_minios.c`, `progs/src/apsse.c`, `progs/src/cvmfmt.c`, `progs/src/freedom.c`, `progs/src/freedom_wl.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxsecc.c`, `progs/src/lxtls.c`, `progs/src/opl3.c`, `progs/src/pip.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wl_pixbuf.h`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_acpi.c`, `tests/test_arena.c`, `tests/test_blur.c`, `tests/test_driver.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fault.c`, `tests/test_file_assoc.c`, `tests/test_freedomui.c`, `tests/test_httpd.c`, `tests/test_ldso.c`, `tests/test_leakcheck.c`, `tests/test_minios_png.c`, `tests/test_paint.c`, `tests/test_pcache.c`, `tests/test_pcm.c`, `tests/test_ps2_keymap.c`, `tests/test_sanitize.c`, `tests/test_seccomp_bpf.c`, `tests/test_select_map.c`, `tests/test_sign.c`, `tests/test_theme.c`, `tests/test_tty.c`, `tests/test_usbhid.c`, `tests/test_vedit_build.c`, `tests/test_wl.c`, `tests/test_xhci.c`, `tls_test.c`
- `kstrlen` (function) `kernel/string.c:17` `unsigned long kstrlen(const char *s)`
- `kstrcpy` (function) `kernel/string.c:23` `char *kstrcpy(char *dst, const char *src)`
- `kstrncpy` (function) `kernel/string.c:29` `char *kstrncpy(char *dst, const char *src, unsigned long n)`
- `kstrncat` (function) `kernel/string.c:35` `char *kstrncat(char *dst, const char *src, unsigned long n)`
- `kstrcmp` (function) `kernel/string.c:43` `int kstrcmp(const char *a, const char *b)`
- `kstrncmp` (function) `kernel/string.c:48` `int kstrncmp(const char *a, const char *b, unsigned long n)`
- `kstrchr` (function) `kernel/string.c:53` `char *kstrchr(const char *s, int c)`
- `kstrstr` (function) `kernel/string.c:58` `char *kstrstr(const char *hay, const char *ndl)`
- `kmemcpy` (function) `kernel/string.c:73` `NO_LOOP_IDIOM void *kmemcpy(void *dst, const void *src, unsigned long n)` -- Docstring: Byte copy.
- `kmemset` (function) `kernel/string.c:80` `NO_LOOP_IDIOM void *kmemset(void *dst, int c, unsigned long n)`
- `kmemcmp` (function) `kernel/string.c:86` `int kmemcmp(const void *a, const void *b, unsigned long n)`
- `kmemmove` (function) `kernel/string.c:92` `NO_LOOP_IDIOM void *kmemmove(void *dst, const void *src, unsigned long n)`
- `memcpy` (function) `kernel/string.c:104` `void *memcpy(void *dst, const void *src, unsigned long n)` -- Docstring: ISO C entry points the compiler itself emits calls to for struct copies and large initializers, even...
- `memmove` (function) `kernel/string.c:108` `void *memmove(void *dst, const void *src, unsigned long n)`
- `memset` (function) `kernel/string.c:112` `void *memset(void *dst, int c, unsigned long n)`
- `memcmp` (function) `kernel/string.c:116` `int memcmp(const void *a, const void *b, unsigned long n)`
- `katol` (function) `kernel/string.c:120` `long katol(const char *s)`

## kernel/symtab.c
- `k_register_symbol` (function) `kernel/symtab.c:10` `void k_register_symbol(const char *name, void *addr)`
- `ksym_resolve` (function) `kernel/symtab.c:18` `void *ksym_resolve(const char *name)`
- `kprog_slot` (function) `kernel/symtab.c:34` `KProg *kprog_slot(const char *name)`
- `kprog_lookup` (function) `kernel/symtab.c:42` `KProg *kprog_lookup(const char *name)`
- `k_register_program` (function) `kernel/symtab.c:49` `void k_register_program(const char *name, prog_entry_t entry)`
- `k_register_process` (function) `kernel/symtab.c:57` `void k_register_process(const char *name, void *proc_entry)`
- `k_spawn` (function) `kernel/symtab.c:65` `int k_spawn(const char *name, int argc, char **argv)`

## kernel/sync.c
Depends on: `headers/sync.h`
- `wq_init` (function) `kernel/sync.c:29` `void wq_init(wait_queue_t *q)`
- `sleep_on` (function) `kernel/sync.c:35` `void sleep_on(wait_queue_t *q)`
- `wake_up` (function) `kernel/sync.c:56` `int wake_up(wait_queue_t *q)`
- `wake_up_all` (function) `kernel/sync.c:72` `int wake_up_all(wait_queue_t *q)`
- `mutex_init` (function) `kernel/sync.c:78` `void mutex_init(mutex_t *m)`
- `pi_valid` (function) `kernel/sync.c:95` `static int pi_valid(int pid)`
- `pi_set_base` (function) `kernel/sync.c:101` `void pi_set_base(int pid, int prio)`
- `pi_get_eff` (function) `kernel/sync.c:110` `int pi_get_eff(int pid)`
- `pi_recompute` (function) `kernel/sync.c:115` `static void pi_recompute(int pid)`
- `pi_boost` (function) `kernel/sync.c:126` `static void pi_boost(int waiter, int owner)`
- `mutex_lock` (function) `kernel/sync.c:152` `void mutex_lock(mutex_t *m)`
- `mutex_trylock` (function) `kernel/sync.c:172` `int mutex_trylock(mutex_t *m)`
- `mutex_unlock` (function) `kernel/sync.c:188` `void mutex_unlock(mutex_t *m)`
- `sem_init` (function) `kernel/sync.c:209` `void sem_init(sem_t *s, int value)`
- `sem_wait` (function) `kernel/sync.c:215` `void sem_wait(sem_t *s)`
- `sem_post` (function) `kernel/sync.c:229` `void sem_post(sem_t *s)`
- `cond_init` (function) `kernel/sync.c:237` `void cond_init(cond_t *c)`
- `cond_wait` (function) `kernel/sync.c:241` `void cond_wait(cond_t *c, mutex_t *m)`
- `cond_signal` (function) `kernel/sync.c:247` `void cond_signal(cond_t *c)`
- `cond_broadcast` (function) `kernel/sync.c:251` `void cond_broadcast(cond_t *c)`
- `rwlock_init` (function) `kernel/sync.c:255` `void rwlock_init(rwlock_t *rw)`
- `rwlock_read_trylock` (function) `kernel/sync.c:263` `int rwlock_read_trylock(rwlock_t *rw)`
- `rwlock_write_trylock` (function) `kernel/sync.c:277` `int rwlock_write_trylock(rwlock_t *rw)`
- `rwlock_read_lock` (function) `kernel/sync.c:289` `void rwlock_read_lock(rwlock_t *rw)`
- `rwlock_read_unlock` (function) `kernel/sync.c:296` `void rwlock_read_unlock(rwlock_t *rw)`
- `rwlock_write_lock` (function) `kernel/sync.c:306` `void rwlock_write_lock(rwlock_t *rw)`
- `rwlock_write_unlock` (function) `kernel/sync.c:328` `void rwlock_write_unlock(rwlock_t *rw)`

## kernel/syscalls.c
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/hal_io.h`, `headers/arch/x86/msr.h`, `headers/batch.h`, `headers/block.h`, `headers/driver.h`, `headers/drivers/kbd.h`, `headers/futex.h`, `headers/ide.h`, `headers/ktime.h`, `headers/lz4_kernel.h`, `headers/minifs.h`, `headers/net.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/perm.h`, `headers/proc_sec.h`, `headers/randmix.h`, `headers/rcu.h`, `headers/rtc.h`, `headers/sanitize.h`, `headers/sb16.h`, `headers/sched.h`, `headers/select_map.h`, `headers/shell.h`, `headers/spawn.h`, `headers/sync.h`, `headers/syscalls_proc.h`, `headers/tlb.h`, `headers/tty.h`, `headers/vga_fb.h`, `headers/zip.h`
- `kfd_view_current` (function) `kernel/syscalls.c:63` `static kfd_view_t *kfd_view_current(void)` -- Docstring: View owning the caller's fds: its own on isolated procs * and threads, the root on pid 0 and any pid...
- `kfd_view_root` (function) `kernel/syscalls.c:73` `kfd_view_t *kfd_view_root(void)` -- Docstring: Static root view (shell pid 0, pids without their own): * entries are the historical shared table, never...
- `kfd_get` (function) `kernel/syscalls.c:92` `KFILE *kfd_get(int fd)`
- `kfd_put` (function) `kernel/syscalls.c:105` `void kfd_put(KFILE *f)`
- `kfd_view_count` (function) `kernel/syscalls.c:117` `static int kfd_view_count(kfd_view_t *v)` -- } void kfd_put(KFILE *f) { irqflags_t flags; int drop = 0; if (!f) return; spin_lock_irqsave(&fd_lock, &flags)...
- `untouched` (function) `kernel/syscalls.c:141` `* child untouched (caller refuses fail-closed). */
int kfd_view_copy(proc_t *child, proc_t *parent)`
- `NULL` (function) `kernel/syscalls.c:168` `* on NULL (already released or never owned). */
void kfd_view_release(proc_t *p)`
- `kfd_view_cloexec` (function) `kernel/syscalls.c:199` `void kfd_view_cloexec(void)` -- Docstring: Close every CLOEXEC fd in the caller's own view (execve: the image is replaced, marked descriptors must...
- `by` (function) `kernel/syscalls.c:227` `* is indexed by (syscall_number - 200). New syscalls are added by: * 1. Adding a MINIOS_SYS_* constant to...`
- `wall_us_now` (function) `kernel/syscalls.c:258` `unsigned long wall_us_now(void)` -- wall_us_now: RTC-anchored wall clock in microseconds (Phase 0.2/0.3).
- `sys_minios_dns` (function) `kernel/syscalls.c:268` `static long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_tls_retired` (function) `kernel/syscalls.c:273` `static long sys_minios_tls_retired(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_time` (function) `kernel/syscalls.c:286` `static long sys_linux_time(long a1, long a2, long a3, long a4, long a5, long a6)` -- time (201): the retired kernel-TLS handshake number now serves Linux time(2), exactly as 202 serves futex (ADR-0014...
- `sys_linux_futex` (function) `kernel/syscalls.c:295` `static long sys_linux_futex(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_time` (function) `kernel/syscalls.c:344` `static long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_kbd` (function) `kernel/syscalls.c:348` `static long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_palette` (function) `kernel/syscalls.c:368` `static long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_kbd_raw` (function) `kernel/syscalls.c:380` `static long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_vga_mode` (function) `kernel/syscalls.c:386` `static long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_init` (function) `kernel/syscalls.c:393` `static long sys_minios_pcspk_init(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_tone` (function) `kernel/syscalls.c:397` `static long sys_minios_pcspk_tone(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_doom_frame` (function) `kernel/syscalls.c:411` `static long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_gfx_zoom` (function) `kernel/syscalls.c:422` `static long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6)` -- Graphics window scale request (a1): 0 native, 1 2x nearest-neighbour zoom for the 320x200 game window, 2 true...
- `sys_minios_rtc` (function) `kernel/syscalls.c:431` `static long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_fb_info` (function) `kernel/syscalls.c:444` `static long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_vol` (function) `kernel/syscalls.c:464` `static long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6)`
- `boot` (function) `kernel/syscalls.c:481` `* boot (minfo_sleep_init from sched_init);`
- `minfo_sleep_init` (function) `kernel/syscalls.c:488` `void minfo_sleep_init(int tick_ok)`
- `minfo_tick_wake` (function) `kernel/syscalls.c:493` `void minfo_tick_wake(void *ctx)`
- `view` (function) `kernel/syscalls.c:505` `* view (same as the `clear` builtin). Anything else is -EINVAL. Each
 * out-word is range-checked...`
- `sys_minios_spawn` (function) `kernel/syscalls.c:596` `static long sys_minios_spawn(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_lz4_compress` (function) `kernel/syscalls.c:607` `static long sys_minios_lz4_compress(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_lz4_decompress` (function) `kernel/syscalls.c:620` `static long sys_minios_lz4_decompress(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_mouse` (function) `kernel/syscalls.c:634` `static long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_nk_frame` (function) `kernel/syscalls.c:658` `static long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sb16_audio_device` (function) `kernel/syscalls.c:671` `static device_t *sb16_audio_device(void)` -- } static long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6) { (void)a2; (void)a3...
- `sys_minios_sb16_open` (function) `kernel/syscalls.c:677` `static long sys_minios_sb16_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_submit` (function) `kernel/syscalls.c:689` `static long sys_minios_sb16_submit(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_gfx_title` (function) `kernel/syscalls.c:700` `static long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_pump` (function) `kernel/syscalls.c:714` `static long sys_minios_sb16_pump(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_open` (function) `kernel/syscalls.c:718` `static long sys_minios_sb16_stream_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_close` (function) `kernel/syscalls.c:722` `static long sys_minios_sb16_stream_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_submit` (function) `kernel/syscalls.c:726` `static long sys_minios_sb16_stream_submit(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcm2_open` (function) `kernel/syscalls.c:739` `static long sys_minios_pcm2_open(long a1, long a2, long a3, long a4, long a5, long a6)` -- Low-latency PCM path (pcm2, syscalls 246-248): OPEN takes flags, WRITE returns bytes taken (blocking unless...
- `sys_minios_pcm2_write` (function) `kernel/syscalls.c:744` `static long sys_minios_pcm2_write(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcm2_close` (function) `kernel/syscalls.c:752` `static long sys_minios_pcm2_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_clip_set` (function) `kernel/syscalls.c:762` `static long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6)` -- Shared text clipboard (syscalls 249-250): SET copies len bytes in (refused past 4096, never truncated), GET copies...
- `sys_minios_clip_get` (function) `kernel/syscalls.c:772` `static long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_vol` (function) `kernel/syscalls.c:788` `static long sys_minios_sb16_stream_vol(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_futex_wait` (function) `kernel/syscalls.c:801` `static long sys_minios_futex_wait(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_futex_wake` (function) `kernel/syscalls.c:807` `static long sys_minios_futex_wake(long a1, long a2, long a3, long a4, long a5, long a6)`
- `batch_kdispatch` (function) `kernel/syscalls.c:816` `static long batch_kdispatch(uint32_t opcode)`
- `DOOM_FRAME` (function) `kernel/syscalls.c:831` `* DOOM_FRAME (211) and NK_FRAME (220) stay as compat aliases. */
static long sys_minios_gfx_prese...`
- `sys_minios_getc_raw` (function) `kernel/syscalls.c:865` `static long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6)` -- Raw keystroke read for fullscreen ring-3 programs (vedit): one byte from the serial + PS/2 multiplexer with no line...
- `sys_minios_submit_batch` (function) `kernel/syscalls.c:876` `static long sys_minios_submit_batch(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_rlimit` (function) `kernel/syscalls.c:899` `static long sys_minios_rlimit(long a1, long a2, long a3, long a4, long a5, long a6)` -- RLIMIT/cgroups-lite (240): a1 = op (SET/GET), a2 = resource (AS/CPU/NOFILE), a3 = value for SET.
- `sys_linux_getdents64` (function) `kernel/syscalls.c:978` `static long sys_linux_getdents64(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_dir_list` (function) `kernel/syscalls.c:1071` `static long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6)`
- `syscall_trace_enabled` (function) `kernel/syscalls.c:1267` `long syscall_trace_enabled(void)`
- `syscall_trace_set` (function) `kernel/syscalls.c:1268` `void syscall_trace_set(int on)`
- `syscall_trace_verbose_enabled` (function) `kernel/syscalls.c:1269` `long syscall_trace_verbose_enabled(void)`
- `syscall_trace_verbose_set` (function) `kernel/syscalls.c:1270` `void syscall_trace_verbose_set(int on)`
- `syscall_trace_shown` (function) `kernel/syscalls.c:1271` `unsigned long syscall_trace_shown(void)`
- `unchanged` (function) `kernel/syscalls.c:1286` `* unchanged (same code, same order of checks). Numbers >= 200 that * overlap real Linux ABIs stay in the switch as...`
- `sys_linux_read` (function) `kernel/syscalls.c:1297` `static long sys_linux_read(long a1, long a2, long a3, long a4, long a5, long a6)`
- `EAGAIN` (function) `kernel/syscalls.c:1313` `* writer open is EAGAIN (-11, retry);`
- `EOF` (function) `kernel/syscalls.c:1314` `* is EOF (0). */ KFILE *o = kfd_get(0);`
- `fd_write` (function) `kernel/syscalls.c:1343` `static long fd_write(long fd, const char *buf, long cnt)` -- Write cnt validated user bytes to fd: a dup2/pipe override on fd 1/2 (pipeline stage stdout) is served instead of...
- `sys_linux_write` (function) `kernel/syscalls.c:1367` `static long sys_linux_write(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_writev` (function) `kernel/syscalls.c:1374` `static long sys_linux_writev(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_install` (function) `kernel/syscalls.c:1419` `static long kfd_install(KFILE *f, int cloexec)` -- Install an open description as the lowest free fd (>= 3), honouring * close-on-exec; shared by do_open_path's file...
- `do_open_kpath` (function) `kernel/syscalls.c:1442` `static long do_open_kpath(const char *path, long flags)` -- Trusted core: `path` is already a kernel string (syscall argument that * passed SANITIZE_STR, or an *at(2) join...
- `do_open_path` (function) `kernel/syscalls.c:1473` `static long do_open_path(const char *path, long flags)`
- `sys_linux_open` (function) `kernel/syscalls.c:1478` `static long sys_linux_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `cwd` (function) `kernel/syscalls.c:1487` `* ENAMETOOLONG instead of silently resolving against the cwd (the bug
 * that broke shutil.rmtree...`
- `kfd_claim_from` (function) `kernel/syscalls.c:1550` `static long kfd_claim_from(KFILE *f, long minfd, int cloexec)` -- Claim the lowest free fd slot >= minfd for an already-opened KFILE (pipes, dup, eventfd), arming close-on-exec when...
- `kfd_claim` (function) `kernel/syscalls.c:1575` `static long kfd_claim(KFILE *f)`
- `sys_linux_pipe2` (function) `kernel/syscalls.c:1599` `static long sys_linux_pipe2(long a1, long a2, long a3, long a4, long a5, long a6)` -- pipe2 (293): O_CLOEXEC arms close-on-exec on both ends, O_NONBLOCK makes * both descriptions non-blocking; O_DIRECT...
- `sys_linux_pipe` (function) `kernel/syscalls.c:1627` `static long sys_linux_pipe(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_cloexec_get` (function) `kernel/syscalls.c:1633` `static int kfd_cloexec_get(long fd)` -- kfclose(w); return wfd; } ufd[0] = (int)rfd; ufd[1] = (int)wfd; return 0; } static long sys_linux_pipe(long a1, long...
- `kfd_cloexec_set` (function) `kernel/syscalls.c:1643` `static void kfd_cloexec_set(long fd, int on)`
- `kfile_status_flags` (function) `kernel/syscalls.c:1654` `static long kfile_status_flags(KFILE *f)` -- Linux open-file status flags of a description: access mode from its * kind plus O_APPEND and O_NONBLOCK.
- `sys_linux_dup3` (function) `kernel/syscalls.c:1705` `static long sys_linux_dup3(long a1, long a2, long a3, long a4, long a5, long a6)` -- break; case LINUX_F_SETFL: if (f) f->nonblock = (a3 & LINUX_O_NONBLOCK) ?
- `sys_linux_close_range` (function) `kernel/syscalls.c:1715` `static long sys_linux_close_range(long a1, long a2, long a3, long a4, long a5, long a6)` -- return r; } /* dup3 (292): dup2 with O_CLOEXEC as the only flag; old == new is EINVAL. static long...
- `sys_linux_eventfd2` (function) `kernel/syscalls.c:1739` `static long sys_linux_eventfd2(long a1, long a2, long a3, long a4, long a5, long a6)` -- spin_lock_irqsave(&fd_lock, &flags_irq); for (fd = lo; fd <= hi && fd < KFD_MAX; fd++) if (v->f[fd]) v->cloexec |=...
- `sys_linux_eventfd` (function) `kernel/syscalls.c:1752` `static long sys_linux_eventfd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_poll_revents` (function) `kernel/syscalls.c:1760` `int kfd_poll_revents(int fd)` -- Docstring: poll(2) readiness of a non-socket descriptor (pipes, eventfds, files, console), masked by nothing: the...
- `kfile_user_read` (function) `kernel/syscalls.c:1795` `static long kfile_user_read(KFILE *f, char *buf, long cnt)` -- Linux read on a description: an eventfd takes its counter, a pipe read end blocks (yielding) while empty with the...
- `kfile_user_write` (function) `kernel/syscalls.c:1827` `static long kfile_user_write(KFILE *f, const char *buf, long cnt)` -- Linux write on a description: an eventfd adds to its counter, a pipe write end blocks (yielding) while full unless...
- `sys_linux_dup` (function) `kernel/syscalls.c:1858` `static long sys_linux_dup(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_dup2` (function) `kernel/syscalls.c:1873` `static long sys_linux_dup2(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_close` (function) `kernel/syscalls.c:1907` `static long sys_linux_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_lseek` (function) `kernel/syscalls.c:1930` `static long sys_linux_lseek(long a1, long a2, long a3, long a4, long a5, long a6)`
- `mm_ensure_cur` (function) `kernel/syscalls.c:1948` `static int mm_ensure_cur(unsigned long start, unsigned long end)` -- Back isolated user windows (mrun/proc_spawn_elf): their page tables start with only segments + stack mapped, so...
- `sys_linux_brk` (function) `kernel/syscalls.c:1957` `static long sys_linux_brk(long a1, long a2, long a3, long a4, long a5, long a6)`
- `mmap_tag_file` (function) `kernel/syscalls.c:1998` `static int mmap_tag_file(unsigned long base, int ino, unsigned long off)` -- Docstring: Tag a freshly carved live node as file-backed.
- `mmap_range_free` (function) `kernel/syscalls.c:2013` `static int mmap_range_free(unsigned long base, unsigned long len)` -- Invariant guard for every range mmap hands out: it must not overlap a live mapping or reach below the brk heap.
- `sys_linux_mmap` (function) `kernel/syscalls.c:2022` `static long sys_linux_mmap(long a1, long a2, long a3, long a4, long a5, long a6)`
- `vma_live_first_overlap` (function) `kernel/syscalls.c:2120` `static vma_node_t *vma_live_first_overlap(unsigned long base, unsigned long end)` -- Lowest live mapping overlapping [base, end), or VMA_NIL.
- `vma_live_remainder` (function) `kernel/syscalls.c:2137` `static int vma_live_remainder(unsigned long base, unsigned long len,
        int file, int ino, u...` -- int sp = 0; vma_node_t *x = vma_live_root; while (x != VMA_NIL || sp > 0) { while (x != VMA_NIL) { if (sp < 64)...
- `split` (function) `kernel/syscalls.c:2151` `* hold a split (the mapping is restored untouched). */
static long sys_linux_munmap(long a1, long...`
- `mprotect_pte` (function) `kernel/syscalls.c:2201` `static volatile unsigned long *mprotect_pte(unsigned long cr3,
        unsigned long va)` -- Docstring: Locate the PTE for a user address in the caller's live tables (syscall entry keeps the caller CR3 loaded...
- `first` (function) `kernel/syscalls.c:2225` `* passes under mm_lock: validate every page first (present, user,
 * private), then apply, so a h...`
- `vma_free_cover` (function) `kernel/syscalls.c:2306` `static vma_node_t *vma_free_cover(unsigned long base, unsigned long len)` -- Free-tree node covering [base, base+len) entirely, or VMA_NIL.
- `vma_live_overlap` (function) `kernel/syscalls.c:2325` `static int vma_live_overlap(unsigned long base, unsigned long len)` -- while (x != VMA_NIL || sp > 0) { while (x != VMA_NIL) { if (sp < 64) stack[sp++] = x; x = x->left; } x =...
- `node` (function) `kernel/syscalls.c:2347` `* mapping is one exact live VMA node (what mmap inserts);`
- `sys_linux_mremap` (function) `kernel/syscalls.c:2352` `static long sys_linux_mremap(long a1, long a2, long a3, long a4, long a5, long a6)` -- Linux mremap(25): resize or move one mmap region. glibc's realloc calls it when growing large mmap'd chunks (the...
- `kfile_readable_bytes` (function) `kernel/syscalls.c:2635` `static int kfile_readable_bytes(KFILE *f)` -- #define LINUX_TCSETSF    0x5404 #define LINUX_TIOCGWINSZ 0x5413 #define LINUX_FIONREAD   0x541B #define...
- `FIONREAD` (function) `kernel/syscalls.c:2651` `* descriptor answers FIONREAD (bytes readable now), FIONBIO (O_NONBLOCK),
 * FIOCLEX/FIONCLEX (FD...`
- `access_kpath` (function) `kernel/syscalls.c:2701` `static long access_kpath(const char *path, long want)` -- access (21): existence for F_OK, real-id permission otherwise (docs/spec/users.md).
- `sys_linux_access` (function) `kernel/syscalls.c:2728` `static long sys_linux_access(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_faccessat` (function) `kernel/syscalls.c:2734` `static long sys_linux_faccessat(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_socket` (function) `kernel/syscalls.c:2743` `static long sys_linux_socket(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_connect` (function) `kernel/syscalls.c:2748` `static long sys_linux_connect(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_bind` (function) `kernel/syscalls.c:2754` `static long sys_linux_bind(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_listen` (function) `kernel/syscalls.c:2760` `static long sys_linux_listen(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_accept` (function) `kernel/syscalls.c:2765` `static long sys_linux_accept(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendto` (function) `kernel/syscalls.c:2771` `static long sys_linux_sendto(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_recvfrom` (function) `kernel/syscalls.c:2776` `static long sys_linux_recvfrom(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_shutdown` (function) `kernel/syscalls.c:2781` `static long sys_linux_shutdown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_prlimit64` (function) `kernel/syscalls.c:2816` `static long sys_linux_prlimit64(long a1, long a2, long a3, long a4, long a5, long a6)` -- prlimit64(pid, resource, new, old): pid 0 or a live pid.
- `sys_linux_sched_getaffinity` (function) `kernel/syscalls.c:2849` `static long sys_linux_sched_getaffinity(long a1, long a2, long a3, long a4, long a5, long a6)` -- sched_getaffinity(pid, size, mask): every task may run on every CPU, so the mask has the low cpu_count bits set; the...
- `linux_timespec_us` (function) `kernel/syscalls.c:2871` `static long linux_timespec_us(long ts)` -- Microseconds of a user timespec, or -EINVAL when it is malformed * (negative, or tv_nsec outside [0, 1e9)); huge...
- `linux_sleep_until` (function) `kernel/syscalls.c:2883` `static int linux_sleep_until(unsigned long (*now)(void), unsigned long deadline_us)` -- Wait, yielding, until the clock read by now() reaches deadline_us.
- `sys_linux_nanosleep` (function) `kernel/syscalls.c:2904` `static long sys_linux_nanosleep(long a1, long a2, long a3, long a4, long a5, long a6)` -- nanosleep(35): sleep the relative interval at *req on the monotonic * clock; -EINVAL for a malformed interval...
- `clock` (function) `kernel/syscalls.c:2915` `* clock (the monotonic TSC clock times it, as Linux does: glibc sends * every nanosleep here as a relative...`
- `clock_gettime` (function) `kernel/syscalls.c:2919` `* clock_gettime(1) reads. */
static long sys_linux_clock_nanosleep(long a1, long a2, long a3, lon...`
- `long` (function) `kernel/syscalls.c:2921` `unsigned long (*now)(void);`
- `sys_linux_setsockopt` (function) `kernel/syscalls.c:2939` `static long sys_linux_setsockopt(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getsockopt` (function) `kernel/syscalls.c:2946` `static long sys_linux_getsockopt(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getsockname` (function) `kernel/syscalls.c:2953` `static long sys_linux_getsockname(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpeername` (function) `kernel/syscalls.c:2959` `static long sys_linux_getpeername(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendmsg` (function) `kernel/syscalls.c:2965` `static long sys_linux_sendmsg(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendmmsg` (function) `kernel/syscalls.c:2971` `static long sys_linux_sendmmsg(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_poll` (function) `kernel/syscalls.c:2979` `static long sys_linux_poll(long a1, long a2, long a3, long a4, long a5, long a6)`
- `select_timeout_ms` (function) `kernel/syscalls.c:3005` `static int select_timeout_ms(const long *t, int pselect, long *out)` -- Convert a sanitized timeval/timespec to a net_sys_poll budget: 0 polls once, -1 waits forever (net_sys_poll's...
- `sys_linux_select` (function) `kernel/syscalls.c:3090` `static long sys_linux_select(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_pselect6` (function) `kernel/syscalls.c:3095` `static long sys_linux_pselect6(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_flock` (function) `kernel/syscalls.c:3100` `static long sys_linux_flock(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_fsync` (function) `kernel/syscalls.c:3109` `static long sys_linux_fsync(long a1, long a2, long a3, long a4, long a5, long a6)` -- fsync/fdatasync: the ramdisk is memory (always durable) and MiniFS persists through kfclose/minifs_sync, so there is...
- `sys_linux_fdatasync` (function) `kernel/syscalls.c:3114` `static long sys_linux_fdatasync(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getcwd` (function) `kernel/syscalls.c:3119` `static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `unlink_kpath` (function) `kernel/syscalls.c:3132` `static long unlink_kpath(const char *path)` -- static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6) { (void)a3; (void)a4; (void)a5...
- `sys_linux_unlink` (function) `kernel/syscalls.c:3148` `static long sys_linux_unlink(long a1, long a2, long a3, long a4, long a5, long a6)`
- `readlink_path` (function) `kernel/syscalls.c:3160` `static long readlink_path(const char *path, char *buf, long bufsz)` -- readlink of /proc/self/exe answers the caller's image path (absolute, no NUL, truncated to the buffer like Linux)...
- `sys_linux_readlink` (function) `kernel/syscalls.c:3176` `static long sys_linux_readlink(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_prctl` (function) `kernel/syscalls.c:3182` `static long sys_linux_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` -- if (!exe[0]) return -2; len = (long)kstrlen(exe) + 1; if (len > bufsz) len = bufsz; buf[0] = '/'; for (i = 1; i <...
- `sys_linux_rename` (function) `kernel/syscalls.c:3191` `static long sys_linux_rename(long a1, long a2, long a3, long a4, long a5, long a6)` -- rename(82): same-filesystem file move through fs_rename (ramdisk in-place, MiniFS entry move).
- `sys_linux_fstat` (function) `kernel/syscalls.c:3205` `static long sys_linux_fstat(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_gettimeofday` (function) `kernel/syscalls.c:3245` `static long sys_linux_gettimeofday(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_arch_prctl` (function) `kernel/syscalls.c:3268` `static long sys_linux_arch_prctl(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_uname` (function) `kernel/syscalls.c:3280` `static long sys_linux_uname(long a1, long a2, long a3, long a4, long a5, long a6)`
- `cred_syscall` (function) `kernel/syscalls.c:3304` `static long cred_syscall(cred_op_t op, long a1, long a2, long a3)` -- Credentials (docs/spec/users.md): get* report the caller's ids, set* go through the locked thread-group transition...
- `sys_linux_getuid` (function) `kernel/syscalls.c:3312` `static long sys_linux_getuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getgid` (function) `kernel/syscalls.c:3317` `static long sys_linux_getgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_geteuid` (function) `kernel/syscalls.c:3322` `static long sys_linux_geteuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getegid` (function) `kernel/syscalls.c:3327` `static long sys_linux_getegid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setuid` (function) `kernel/syscalls.c:3332` `static long sys_linux_setuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setgid` (function) `kernel/syscalls.c:3337` `static long sys_linux_setgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setreuid` (function) `kernel/syscalls.c:3342` `static long sys_linux_setreuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setregid` (function) `kernel/syscalls.c:3347` `static long sys_linux_setregid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setresuid` (function) `kernel/syscalls.c:3352` `static long sys_linux_setresuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setresgid` (function) `kernel/syscalls.c:3357` `static long sys_linux_setresgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getgroups` (function) `kernel/syscalls.c:3362` `static long sys_linux_getgroups(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setgroups` (function) `kernel/syscalls.c:3378` `static long sys_linux_setgroups(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getresuid` (function) `kernel/syscalls.c:3392` `static long sys_linux_getresuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getresgid` (function) `kernel/syscalls.c:3405` `static long sys_linux_getresgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setfsuid` (function) `kernel/syscalls.c:3418` `static long sys_linux_setfsuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setfsgid` (function) `kernel/syscalls.c:3423` `static long sys_linux_setfsgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_madvise` (function) `kernel/syscalls.c:3430` `static long sys_linux_madvise(long a1, long a2, long a3, long a4, long a5, long a6)` -- madvise (28): advice only; glibc frees thread stacks with it and * ignores the result, MiniOS keeps the pages, so 0...
- `sys_linux_mkdir` (function) `kernel/syscalls.c:3438` `static long sys_linux_mkdir(long a1, long a2, long a3, long a4, long a5, long a6)` -- mkdir (83): a MiniFS directory.
- `rmdir_kpath` (function) `kernel/syscalls.c:3474` `static long rmdir_kpath(const char *path)` -- rmdir (84): remove one empty MiniFS directory (the ramdisk carries no directories of its own; its prefixes come from...
- `sys_linux_rmdir` (function) `kernel/syscalls.c:3495` `static long sys_linux_rmdir(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_umask` (function) `kernel/syscalls.c:3505` `static long sys_linux_umask(long a1, long a2, long a3, long a4, long a5, long a6)` -- umask (95): per-process creation mask, inherited by fork/clone/exec and applied by MiniFS when it creates a file or...
- `fs_meta_kpath` (function) `kernel/syscalls.c:3516` `static long fs_meta_kpath(const char *path, int op, unsigned int a, unsigned int b)` -- chmod (90) and chown (92): real on MiniFS (owner or root, docs/spec/ users.md), a silent no-op on the read-only...
- `sys_linux_chmod` (function) `kernel/syscalls.c:3534` `static long sys_linux_chmod(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_chown` (function) `kernel/syscalls.c:3541` `static long sys_linux_chown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `fd_meta` (function) `kernel/syscalls.c:3552` `static long fd_meta(long fd, int op, unsigned int a, unsigned int b)` -- fchmod (91), fchown (93) and lchown (94, no symlink distinction here): fd-based metadata changes reach the MiniFS...
- `sys_linux_fchmod` (function) `kernel/syscalls.c:3569` `static long sys_linux_fchmod(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_fchown` (function) `kernel/syscalls.c:3574` `static long sys_linux_fchown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `trace_is_noisy` (function) `kernel/syscalls.c:3675` `static int trace_is_noisy(long n)`
- `syscall_name` (function) `kernel/syscalls.c:3704` `const char *syscall_name(long n)` -- define SC_EXTRA_COUNT (sizeof(sc_extra_names) / sizeof(sc_extra_names[0]))
- `trace_hint_print` (function) `kernel/syscalls.c:3745` `static void trace_hint_print(long n, int kind, const char *path,
                             lon...`
- `sc_record` (function) `kernel/syscalls.c:3769` `static void sc_record(long n, long a1, long a2, long a3, long ret)`
- `sc_hex` (function) `kernel/syscalls.c:3789` `static void sc_hex(unsigned long v)`
- `sc_record_dump` (function) `kernel/syscalls.c:3799` `void sc_record_dump(int pid)` -- e->a3 = a3; e->ret = ret; } static void sc_hex(unsigned long v) { static const char digits[] = "0123456789abcdef"...
- `ksyscall` (function) `kernel/syscalls.c:3817` `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
- `user_range_ok` (function) `kernel/syscalls.c:3860` `int user_range_ok(unsigned long p, unsigned long len)`
- `Discipline` (function) `kernel/syscalls.c:3873` `* * Discipline (audit 2026-09, kept as comment, not a deprecation: both * primitives are legitimate): user_range_ok...`
- `products` (function) `kernel/syscalls.c:3877` `* products (writev cnt*sizeof, poll a2*8, spawn (argc+1)*sizeof) are
 * pre-bounded against (END-...`
- `ksyscall_dispatch` (function) `kernel/syscalls.c:3890` `static long ksyscall_dispatch(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
- `readlink` (function) `kernel/syscalls.c:4039` `* readlink (89). */ return readlink_path((const char *)a2, (char *)a3, a4);`
- `proc_spawn_elf` (function) `kernel/syscalls.c:4165` `* proc_spawn_elf (the same path mrun uses) and the caller blocks in * do_waitpid, so the parent address space is...`
- `k_syscall_spawn` (function) `kernel/syscalls.c:4174` `static int k_syscall_spawn(const char *path, const char *redirect,
                             i...`

## kernel/syscalls_proc.c
Depends on: `headers/proc_sec.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/syscalls_proc.h`
- `state` (function) `kernel/syscalls_proc.c:5` `* touches only scheduler state (current_pid, procs[], do_* / * seccomp_* / yield) plus the kernel-wide user_range_ok...`
- `sys_minios_clone` (function) `kernel/syscalls_proc.c:18` `long sys_minios_clone(long flags, long newsp, long a3, long a4, long a5, long a6)`
- `sys_minios_thread_spawn` (function) `kernel/syscalls_proc.c:24` `long sys_minios_thread_spawn(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_seccomp` (function) `kernel/syscalls_proc.c:37` `long sys_minios_seccomp(long a1, long a2, long a3, long a4, long a5, long a6)` -- Seccomp-basic (238): a1 = op (1 deny-one, 2 allow-one, 3 deny-all), a2 = syscall number (ops 1-2).
- `sys_minios_nice` (function) `kernel/syscalls_proc.c:53` `long sys_minios_nice(long a1, long a2, long a3, long a4, long a5, long a6)` -- int pid = current_pid; if (a1 == SECCOMP_OP_DENY_ONE) return seccomp_deny_one(pid, (int)a2); if (a1 ==...
- `sys_linux_yield` (function) `kernel/syscalls_proc.c:66` `long sys_linux_yield(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpid` (function) `kernel/syscalls_proc.c:75` `long sys_linux_getpid(long a1, long a2, long a3, long a4, long a5, long a6)` -- getpid answers the thread group: a CLONE_THREAD member reports its leader, a process its own pid.
- `sys_linux_clone` (function) `kernel/syscalls_proc.c:83` `long sys_linux_clone(long a1, long a2, long a3, long a4, long a5, long a6)` -- getpid answers the thread group: a CLONE_THREAD member reports its leader, a process its own pid.
- `sys_linux_fork` (function) `kernel/syscalls_proc.c:89` `long sys_linux_fork(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_vfork` (function) `kernel/syscalls_proc.c:94` `long sys_linux_vfork(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_execve` (function) `kernel/syscalls_proc.c:99` `long sys_linux_execve(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_exit` (function) `kernel/syscalls_proc.c:184` `long sys_linux_exit(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kill` (function) `kernel/syscalls_proc.c:192` `* historic kill (SIGKILL), -N is signal N (a seccomp kill is -SIGSYS). */
#define LINUX_WNOHANG  ...`
- `groups` (function) `kernel/syscalls_proc.c:213` `* groups (pid 0 and < -1) are not modelled and wait for any child. */
long sys_linux_wait4(long a...`
- `linux_signal_fatal` (function) `kernel/syscalls_proc.c:242` `int linux_signal_fatal(long sig)` -- Signals whose default action terminates the process, for the legacy pid-0 tgkill unwind path.
- `sig` (function) `kernel/syscalls_proc.c:254` `* signal ends it as killed by sig (wait4 reports WTERMSIG), and an
 * ignored default is a no-op....`
- `sys_linux_setpgid` (function) `kernel/syscalls_proc.c:277` `long sys_linux_setpgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpgrp` (function) `kernel/syscalls_proc.c:282` `long sys_linux_getpgrp(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpgid` (function) `kernel/syscalls_proc.c:287` `long sys_linux_getpgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setsid` (function) `kernel/syscalls_proc.c:292` `long sys_linux_setsid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getsid` (function) `kernel/syscalls_proc.c:297` `long sys_linux_getsid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_gettid` (function) `kernel/syscalls_proc.c:302` `long sys_linux_gettid(long a1, long a2, long a3, long a4, long a5, long a6)`

## kernel/tick.c
Depends on: `headers/tick.h`
- `tick_reset` (function) `kernel/tick.c:34` `void tick_reset(void)` -- /** Docstring: Audio listener table. static tick_slot_t tick_audio_slots[TICK_MAX_AUDIO_LISTENERS]; /** Docstring...
- `tick_register_audio` (function) `kernel/tick.c:58` `int tick_register_audio(tick_fn_t fn, void *ctx)` -- Docstring: Register an unconditional BSP audio effect.
- `tick_register_desktop` (function) `kernel/tick.c:76` `int tick_register_desktop(tick_fn_t fn, void *ctx)` -- Docstring: Register a gated desktop effect.
- `tick_register_usb` (function) `kernel/tick.c:89` `int tick_register_usb(tick_fn_t fn, void *ctx)`
- `tick_run_usb` (function) `kernel/tick.c:103` `void tick_run_usb(void)` -- int tick_register_usb(tick_fn_t fn, void *ctx) { if (fn == NULL) { return -1; } if (tick_usb_used < 0 ||...
- `tick_run_audio` (function) `kernel/tick.c:113` `void tick_run_audio(void)` -- return 0; } /** Docstring: Run USB listeners in registration order. void tick_run_usb(void) { int i; for (i = 0; i <...
- `tick_run_desktop` (function) `kernel/tick.c:123` `void tick_run_desktop(void)` -- } } /** Docstring: Run audio listeners in registration order. void tick_run_audio(void) { int i; for (i = 0; i <...
- `tick_audio_count` (function) `kernel/tick.c:133` `int tick_audio_count(void)` -- } } /** Docstring: Run desktop listeners in registration order. void tick_run_desktop(void) { int i; for (i = 0; i <...
- `tick_desktop_count` (function) `kernel/tick.c:144` `int tick_desktop_count(void)` -- } /** Docstring: Count registered audio listeners. int tick_audio_count(void) { if (tick_audio_used < 0) { return 0...
- `tick_desktop_due` (function) `kernel/tick.c:160` `int tick_desktop_due(unsigned long long ticks, unsigned interval)` -- Docstring: Pure desktop gating predicate.

## kernel/time.c
Depends on: `headers/ktime.h`
Imported by: `headers/tls_port.h`, `mcp/mcp_dbg_driver.py`, `mcp/mcp_dogfood.py`, `mcp/minios_addons.py`, `mcp/minios_mcp.py`, `progs/doomgeneric/doomgeneric_xlib.c`, `progs/src/lxabi.c`, `progs/src/lxsel.c`, `progs/src/test_py.py`, `progs/tls_u/tls_u_port.c`, `tests/test_vma_bench.c`, `tools/boot_wl.py`, `tools/gdb_repro.py`, `tools/minios_cli.py`, `tools/minios_gui.py`, `tools/minios_hyper.py`, `tools/probe_compute_vga.py`, `tools/probe_minicraft.py`, `tools/qga_client.py`, `tools/repro_gui.py`, `tools/test_gui_fashion.py`, `tools/test_gui_freedom.py`, `tools/test_gui_gfxview.py`, `tools/test_gui_icon_cwd.py`, `tools/test_gui_menu.py`, `tools/test_gui_wm.py`, `tools/test_gui_zoom.py`, `tools/test_http_server.py`, `tools/test_readme_shot.py`, `tools/tls_test.py`
- `ktime_rdtsc` (function) `kernel/time.c:13` `static unsigned long ktime_rdtsc(void)`
- `ktime_init` (function) `kernel/time.c:19` `static void ktime_init(void)`
- `ktime_ms` (function) `kernel/time.c:33` `unsigned long ktime_ms(void)`
- `ktime_us` (function) `kernel/time.c:41` `unsigned long ktime_us(void)` -- Microsecond resolution over the same calibrated ratio (Phase 0.2/0.3: clock_gettime nsec and gettimeofday usec both...

## kernel/tty.c
Depends on: `headers/tty.h`
- `put32` (function) `kernel/tty.c:21` `static void put32(unsigned char *p, unsigned v)`
- `get32` (function) `kernel/tty.c:28` `static unsigned get32(const unsigned char *p)`
- `tty_init` (function) `kernel/tty.c:33` `void tty_init(tty_t *t, void (*putc)(int))`
- `tty_reset_input` (function) `kernel/tty.c:51` `void tty_reset_input(tty_t *t)`
- `push_ready` (function) `kernel/tty.c:57` `static void push_ready(tty_t *t, int c)`
- `echo_char` (function) `kernel/tty.c:61` `static void echo_char(tty_t *t, int c)`
- `echo_erase` (function) `kernel/tty.c:71` `static void echo_erase(tty_t *t)`
- `flush_canon` (function) `kernel/tty.c:80` `static void flush_canon(tty_t *t, int newline)`
- `tty_feed` (function) `kernel/tty.c:87` `void tty_feed(tty_t *t, int c)`
- `tty_ready` (function) `kernel/tty.c:142` `unsigned tty_ready(const tty_t *t)`
- `tty_take` (function) `kernel/tty.c:146` `unsigned tty_take(tty_t *t, char *buf, unsigned n)`
- `tty_eof` (function) `kernel/tty.c:155` `int tty_eof(tty_t *t)`
- `tty_get_attrs` (function) `kernel/tty.c:161` `int tty_get_attrs(const tty_t *t, unsigned char *out)`
- `tty_set_attrs` (function) `kernel/tty.c:174` `int tty_set_attrs(tty_t *t, const unsigned char *in)`


Next: [API_p9.md](API_p9.md)

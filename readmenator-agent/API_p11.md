# API (page 11 of 27)
Previous: [API_p10.md](API_p10.md)

## kernel/signal.c
Depends on: `headers/ksignal.h`, `headers/sanitize.h`, `headers/sched.h`
Imported by: `mcp/minios_mcp.py`, `progs/port/portproc.c`, `progs/src/bsdsec.c`, `progs/src/lxabi.c`, `progs/src/lxsys.c`, `tools/syscall_gap.py`
- `sig_shared_alloc` (function) `kernel/signal.c:45` `static sig_shared_t *sig_shared_alloc(void)`
- `sigstate_alloc` (function) `kernel/signal.c:53` `static struct sigstate *sigstate_alloc(void)`
- `sig_shared_release` (function) `kernel/signal.c:67` `static void sig_shared_release(sig_shared_t *sh)`
- `sigstate_release` (function) `kernel/signal.c:71` `void sigstate_release(struct sigstate *st)`
- `sigstate_fork` (function) `kernel/signal.c:78` `struct sigstate *sigstate_fork(struct sigstate *parent)` -- return st; } static void sig_shared_release(sig_shared_t *sh) { if (sh && --sh->refcount == 0) kfree(sh); } void...
- `sigstate_share` (function) `kernel/signal.c:98` `struct sigstate *sigstate_share(struct sigstate *parent)` -- CLONE_SIGHAND thread: the action table is shared, pending and * blocked start as the creator's copy and diverge per...
- `sigstate_exec` (function) `kernel/signal.c:113` `void sigstate_exec(struct sigstate *st)` -- execve: handled dispositions reset to default, ignored ones stay * ignored; the blocked mask and pending set survive...
- `sigstate_ensure_locked` (function) `kernel/signal.c:126` `static struct sigstate *sigstate_ensure_locked(proc_t *p)` -- ignored; the blocked mask and pending set survive (POSIX/Linux). void sigstate_exec(struct sigstate *st) { int s; if...
- `signal_terminate_self` (function) `kernel/signal.c:143` `static void signal_terminate_self(int sig)` -- Terminate the caller by sig through the normal exit path, so wait4 * reports WTERMSIG.
- `signal_stop_self` (function) `kernel/signal.c:151` `static void signal_stop_self(int sig)` -- Stop the caller: publish the stop for wait4(WUNTRACED), tell the parent, then sleep until SIGCONT makes the slot...
- `signal_send` (function) `kernel/signal.c:180` `int signal_send(int pid, int sig)` -- Send sig to pid.
- `signal_send_pgrp` (function) `kernel/signal.c:233` `int signal_send_pgrp(int pgid, int sig)` -- Send sig to every live member of process group pgid (kill(-pgid)).
- `signal_pending_locked` (function) `kernel/signal.c:254` `int signal_pending_locked(const proc_t *cur)` -- The signal a blocking syscall should return -EINTR for: the lowest pending, unblocked one that will have an effect...
- `signal_pending_current` (function) `kernel/signal.c:266` `int signal_pending_current(void)`
- `signal_on_altstack` (function) `kernel/signal.c:276` `static int signal_on_altstack(const proc_t *cur)` -- Docstring: True when the thread's parked ring-3 stack pointer is * inside its enabled alternate signal stack.
- `sys_linux_sigaltstack` (function) `kernel/signal.c:286` `long sys_linux_sigaltstack(long a1, long a2, long a3, long a4,
                           long a5...` -- Docstring: sigaltstack(131): query or replace one thread's alternate * signal stack enforcing SS_DISABLE, size and...
- `signal_build_frame` (function) `kernel/signal.c:340` `static int signal_build_frame(syscall_frame_t *f, int sig, uint64_t handler,
                    ...` -- Build the Linux x86-64 signal frame below the parked user rsp and redirect the returning syscall frame to the handler.
- `signal_deliver_at_return` (function) `kernel/signal.c:412` `void signal_deliver_at_return(void)` -- Deliver one pending signal to the caller before it returns to ring 3.
- `sys_linux_sigaction` (function) `kernel/signal.c:460` `long sys_linux_sigaction(long a1, long a2, long a3, long a4,
                         long a5, lo...` -- rt_sigaction (13): install or read one disposition. sigsetsize must be 8 (one 64-bit word).
- `sys_linux_sigprocmask` (function) `kernel/signal.c:506` `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4,
                           long a5...` -- rt_sigprocmask (14): how is BLOCK/UNBLOCK/SETMASK over the caller's * blocked set; KILL and STOP never block....
- `signal_blocked_set` (function) `kernel/signal.c:538` `int signal_blocked_set(uint64_t mask, uint64_t *oldmask)` -- Docstring: Replace the caller's blocked signal mask atomically for * ppoll/epoll_pwait; returns the previous mask...
- `sys_linux_sigreturn` (function) `kernel/signal.c:562` `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6)` -- rt_sigreturn (15): the restorer calls it with rsp just past the pretcode word, so the frame starts at rsp - 8.

## kernel/spawn.c
Depends on: `headers/arch/x86/msr.h`, `headers/arena.h`, `headers/minifs.h`, `headers/perm.h`, `headers/sched.h`, `headers/spawn.h`, `headers/vga_fb.h`, `headers/vma.h`
- `spawn_backup` (function) `kernel/spawn.c:12` `int spawn_backup(spawn_ctx_t *ctx)` -- #include "kernel.h" #include "sched.h" #include "vma.h" #include "spawn.h" #include "arena.h" #include "minifs.h"...
- `spawn_restore` (function) `kernel/spawn.c:39` `void spawn_restore(spawn_ctx_t *ctx)` -- if (!ctx->pool_copy) return 0; for (i = 0; i < vma_pool_n; i++) ctx->pool_copy[i] = vma_pool[i]; } ctx->live_root =...
- `spawn_free_argv` (function) `kernel/spawn.c:88` `void spawn_free_argv(char **kargv, int argc)` -- Docstring: Release a copy produced by spawn_copy_argv.
- `spawn_copy_argv` (function) `kernel/spawn.c:100` `char **spawn_copy_argv(int argc, const char **uargv)` -- Docstring: Copy user argv into kernel memory, zero terminated.
- `spawn_validate_argv` (function) `kernel/spawn.c:144` `int spawn_validate_argv(int argc, const char **uargv)` -- slen = (unsigned long)kstrlen(uargv[i]) + 1; dst = (char *)arena_alloc(&a, (size_t)slen, 1); if (!dst) {...
- `spawn_load_image` (function) `kernel/spawn.c:162` `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out)` -- if (!user_range_ok((unsigned long)uargv, (unsigned long)(argc + 1) * sizeof(char *))) return 0; for (i = 0; i <...
- `spawn_image_owner` (function) `kernel/spawn.c:205` `int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid,
                      u...` -- Docstring: Owner and mode of an executable image.
- `spawn_run_rel` (function) `kernel/spawn.c:235` `static int spawn_run_rel(const char *resolved, const char *redirect,
                         uns...` -- if (ino >= 0) { MiniFSInode mi; if (minifs_stat(ino, &mi) >= 0) { uid = mi.uid; gid = mi.gid; mode = mi.mode; return...
- `spawn_run_exec` (function) `kernel/spawn.c:261` `static int spawn_run_exec(const char *resolved, const char *redirect,
                           ...` -- return EFAULT; } entry = elf_load((void *)data, data_size, &base); if (redirect && redirect[0]) did_redirect =...
- `spawn_execute` (function) `kernel/spawn.c:307` `int spawn_execute(const char *resolved, const char *redirect,
                  unsigned char *da...` -- do_kill(pid); do_waitpid(pid); rc = 130; break; } (void)idle_rest(console_input_pending); } } if (did_redirect &&...

## kernel/startmenu.c
Depends on: `headers/startmenu.h`, `headers/startmenu_model.h`, `headers/ui_font.h`, `headers/vga_fb.h`
- `startmenu_is_open` (function) `kernel/startmenu.c:47` `int startmenu_is_open(void)`
- `startmenu_init` (function) `kernel/startmenu.c:51` `void startmenu_init(void)` -- Docstring: Read the catalogue once.
- `startmenu_icon` (function) `kernel/startmenu.c:74` `const unsigned char *startmenu_icon(const char *name)`
- `sm_refilter` (function) `kernel/startmenu.c:81` `static void sm_refilter(void)`
- `sm_place` (function) `kernel/startmenu.c:87` `static int sm_place(sm_layout_t *l)`
- `sm_fill` (function) `kernel/startmenu.c:92` `static void sm_fill(int x, int y, int w, int h, unsigned long rgb)` -- return 0; } static void sm_refilter(void) { sm_nvis = sm_all ? sm_filter(sm_all, sm_count, sm_query, sm_vis) : 0...
- `sm_icon` (function) `kernel/startmenu.c:98` `static void sm_icon(int x, int y, const unsigned char *px)` -- Docstring: Draw a 32x32 RGBA icon at SM_ICON_PX, nearest neighbour, cut * at half alpha.
- `sm_draw_search` (function) `kernel/startmenu.c:112` `static void sm_draw_search(const sm_layout_t *l, int th)`
- `sm_draw_rows` (function) `kernel/startmenu.c:125` `static void sm_draw_rows(const sm_layout_t *l, int th)`
- `sm_draw_footer` (function) `kernel/startmenu.c:149` `static void sm_draw_footer(const sm_layout_t *l, int th)`
- `startmenu_draw` (function) `kernel/startmenu.c:162` `void startmenu_draw(void)`
- `sm_repaint` (function) `kernel/startmenu.c:174` `static void sm_repaint(void)` -- } void startmenu_draw(void) { sm_layout_t l; int th = ui_text_height(); if (!sm_open || !sm_place(&l)) return...
- `startmenu_close` (function) `kernel/startmenu.c:180` `void startmenu_close(void)`
- `startmenu_toggle` (function) `kernel/startmenu.c:186` `void startmenu_toggle(void)`
- `sm_choose` (function) `kernel/startmenu.c:204` `static void sm_choose(const char *cmd)` -- startmenu_close(); return; } if (!sm_place(&l)) return; sm_query[0] = '\0'; sm_qlen = 0; sm_foot = -1; sm_px = -1...
- `startmenu_take` (function) `kernel/startmenu.c:215` `int startmenu_take(char *out, int cap)`
- `sm_move` (function) `kernel/startmenu.c:223` `static void sm_move(int delta, int rows)`
- `startmenu_key` (function) `kernel/startmenu.c:228` `void startmenu_key(int key)`
- `startmenu_pointer` (function) `kernel/startmenu.c:256` `void startmenu_pointer(int x, int y, int wheel, int click)`
- `startmenu_report` (function) `kernel/startmenu.c:290` `void startmenu_report(void)`

## kernel/string.c
- `kstrlen` (function) `kernel/string.c:17` `unsigned long kstrlen(const char *s)`
- `kstrcpy` (function) `kernel/string.c:23` `char *kstrcpy(char *dst, const char *src)`
- `kstrncpy` (function) `kernel/string.c:29` `char *kstrncpy(char *dst, const char *src, unsigned long n)`
- `kstrncat` (function) `kernel/string.c:35` `char *kstrncat(char *dst, const char *src, unsigned long n)`
- `kstrcmp` (function) `kernel/string.c:43` `int kstrcmp(const char *a, const char *b)`
- `kstrncmp` (function) `kernel/string.c:48` `int kstrncmp(const char *a, const char *b, unsigned long n)`
- `kstrchr` (function) `kernel/string.c:53` `char *kstrchr(const char *s, int c)`
- `kstrstr` (function) `kernel/string.c:58` `char *kstrstr(const char *hay, const char *ndl)`
- `kmemcpy` (function) `kernel/string.c:84` `NO_LOOP_IDIOM void *kmemcpy(void *dst, const void *src, unsigned long n)` -- Docstring: Byte copy.
- `kmemset` (function) `kernel/string.c:95` `NO_LOOP_IDIOM void *kmemset(void *dst, int c, unsigned long n)`
- `kmemcmp` (function) `kernel/string.c:105` `int kmemcmp(const void *a, const void *b, unsigned long n)`
- `kmemmove` (function) `kernel/string.c:111` `NO_LOOP_IDIOM void *kmemmove(void *dst, const void *src, unsigned long n)`
- `memcpy` (function) `kernel/string.c:123` `void *memcpy(void *dst, const void *src, unsigned long n)` -- Docstring: ISO C entry points the compiler itself emits calls to for struct copies and large initializers, even...
- `memmove` (function) `kernel/string.c:127` `void *memmove(void *dst, const void *src, unsigned long n)`
- `memset` (function) `kernel/string.c:131` `void *memset(void *dst, int c, unsigned long n)`
- `memcmp` (function) `kernel/string.c:135` `int memcmp(const void *a, const void *b, unsigned long n)`
- `katol` (function) `kernel/string.c:139` `long katol(const char *s)`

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
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/hal_io.h`, `headers/arch/x86/msr.h`, `headers/batch.h`, `headers/block.h`, `headers/driver.h`, `headers/drivers/kbd.h`, `headers/futex.h`, `headers/ide.h`, `headers/ktime.h`, `headers/lz4_kernel.h`, `headers/minifs.h`, `headers/net.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/perm.h`, `headers/pledge.h`, `headers/proc_sec.h`, `headers/pty.h`, `headers/randmix.h`, `headers/rcu.h`, `headers/rtc.h`, `headers/sanitize.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/shell.h`, `headers/spawn.h`, `headers/sync.h`, `headers/syscalls_desktop.h`, `headers/syscalls_proc.h`, `headers/tlb.h`, `headers/tty.h`, `headers/vga_fb.h`, `headers/zip.h`
- `kfd_view_current` (function) `kernel/syscalls.c:65` `static kfd_view_t *kfd_view_current(void)` -- Docstring: View owning the caller's fds: its own on isolated procs * and threads, the root on pid 0 and any pid...
- `kfd_view_root` (function) `kernel/syscalls.c:75` `kfd_view_t *kfd_view_root(void)` -- Docstring: Static root view (shell pid 0, pids without their own): * entries are the historical shared table, never...
- `kfd_get` (function) `kernel/syscalls.c:94` `KFILE *kfd_get(int fd)`
- `kfd_put` (function) `kernel/syscalls.c:107` `void kfd_put(KFILE *f)`
- `kfd_same_file` (function) `kernel/syscalls.c:120` `int kfd_same_file(int fd, KFILE *f)` -- Docstring: 1 when fd still maps to f in the caller's view; epoll uses * this under its own lock to detect close or...
- `kfd_view_count` (function) `kernel/syscalls.c:132` `static int kfd_view_count(kfd_view_t *v)` -- Docstring: 1 when fd still maps to f in the caller's view; epoll uses * this under its own lock to detect close or...
- `untouched` (function) `kernel/syscalls.c:156` `* child untouched (caller refuses fail-closed). */
int kfd_view_copy(proc_t *child, proc_t *parent)`
- `NULL` (function) `kernel/syscalls.c:183` `* on NULL (already released or never owned). */
void kfd_view_release(proc_t *p)`
- `kfd_view_cloexec` (function) `kernel/syscalls.c:214` `void kfd_view_cloexec(void)` -- Docstring: Close every CLOEXEC fd in the caller's own view (execve: the image is replaced, marked descriptors must...
- `by` (function) `kernel/syscalls.c:242` `* is indexed by (syscall_number - 200). New syscalls are added by: * 1. Adding a MINIOS_SYS_* constant to...`
- `wall_us_now` (function) `kernel/syscalls.c:273` `unsigned long wall_us_now(void)` -- wall_us_now: RTC-anchored wall clock in microseconds (Phase 0.2/0.3).
- `sys_minios_tls_retired` (function) `kernel/syscalls.c:283` `static long sys_minios_tls_retired(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_time` (function) `kernel/syscalls.c:296` `static long sys_linux_time(long a1, long a2, long a3, long a4, long a5, long a6)` -- time (201): the retired kernel-TLS handshake number now serves Linux time(2), exactly as 202 serves futex (ADR-0014...
- `sys_linux_futex` (function) `kernel/syscalls.c:305` `static long sys_linux_futex(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_init` (function) `kernel/syscalls.c:354` `static long sys_minios_pcspk_init(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_tone` (function) `kernel/syscalls.c:358` `static long sys_minios_pcspk_tone(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_spawn` (function) `kernel/syscalls.c:363` `static long sys_minios_spawn(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_lz4_compress` (function) `kernel/syscalls.c:374` `static long sys_minios_lz4_compress(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_lz4_decompress` (function) `kernel/syscalls.c:387` `static long sys_minios_lz4_decompress(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sb16_audio_device` (function) `kernel/syscalls.c:402` `static device_t *sb16_audio_device(void)` -- (void)a5; (void)a6; char *src = (char *)a1; char *dst = (char *)a3; int src_len = (int)a2; int dst_cap = (int)a4; if...
- `sys_minios_sb16_open` (function) `kernel/syscalls.c:408` `static long sys_minios_sb16_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_submit` (function) `kernel/syscalls.c:420` `static long sys_minios_sb16_submit(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_pump` (function) `kernel/syscalls.c:431` `static long sys_minios_sb16_pump(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_open` (function) `kernel/syscalls.c:435` `static long sys_minios_sb16_stream_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_close` (function) `kernel/syscalls.c:439` `static long sys_minios_sb16_stream_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_submit` (function) `kernel/syscalls.c:443` `static long sys_minios_sb16_stream_submit(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcm2_open` (function) `kernel/syscalls.c:456` `static long sys_minios_pcm2_open(long a1, long a2, long a3, long a4, long a5, long a6)` -- Low-latency PCM path (pcm2, syscalls 246-248): OPEN takes flags, WRITE returns bytes taken (blocking unless...
- `sys_minios_pcm2_write` (function) `kernel/syscalls.c:461` `static long sys_minios_pcm2_write(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcm2_close` (function) `kernel/syscalls.c:469` `static long sys_minios_pcm2_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_vol` (function) `kernel/syscalls.c:474` `static long sys_minios_sb16_stream_vol(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_futex_wait` (function) `kernel/syscalls.c:487` `static long sys_minios_futex_wait(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_futex_wake` (function) `kernel/syscalls.c:493` `static long sys_minios_futex_wake(long a1, long a2, long a3, long a4, long a5, long a6)`
- `batch_kdispatch` (function) `kernel/syscalls.c:502` `static long batch_kdispatch(uint32_t opcode)`
- `sys_minios_submit_batch` (function) `kernel/syscalls.c:514` `static long sys_minios_submit_batch(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_rlimit` (function) `kernel/syscalls.c:537` `static long sys_minios_rlimit(long a1, long a2, long a3, long a4, long a5, long a6)` -- RLIMIT/cgroups-lite (240): a1 = op (SET/GET), a2 = resource (AS/CPU/NOFILE), a3 = value for SET.
- `sys_linux_getdents64` (function) `kernel/syscalls.c:579` `static long sys_linux_getdents64(long a1, long a2, long a3, long a4, long a5, long a6)` -- Docstring: unified directory listing for the ring-3 file browser.  a1 = path, a2 = user buffer, a3 = buffer capacity.
- `sys_minios_pledge` (function) `kernel/syscalls.c:620` `static long sys_minios_pledge(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_unveil` (function) `kernel/syscalls.c:625` `static long sys_minios_unveil(long a1, long a2, long a3, long a4, long a5, long a6)`
- `path_for` (function) `kernel/syscalls.c:633` `static long path_for(const char *path, char *out, unsigned want)` -- A program's path to the kernel's name, checked against what the program unveiled.
- `syscall_trace_enabled` (function) `kernel/syscalls.c:703` `long syscall_trace_enabled(void)`
- `syscall_trace_set` (function) `kernel/syscalls.c:704` `void syscall_trace_set(int on)`
- `syscall_trace_verbose_enabled` (function) `kernel/syscalls.c:705` `long syscall_trace_verbose_enabled(void)`
- `syscall_trace_verbose_set` (function) `kernel/syscalls.c:706` `void syscall_trace_verbose_set(int on)`
- `syscall_trace_shown` (function) `kernel/syscalls.c:707` `unsigned long syscall_trace_shown(void)`
- `unchanged` (function) `kernel/syscalls.c:722` `* unchanged (same code, same order of checks). Numbers >= 200 that * overlap real Linux ABIs stay in the switch as...`
- `sys_linux_read` (function) `kernel/syscalls.c:731` `static long sys_linux_read(long a1, long a2, long a3, long a4, long a5, long a6)`
- `EAGAIN` (function) `kernel/syscalls.c:748` `* writer open is EAGAIN (-11, retry);`
- `EOF` (function) `kernel/syscalls.c:749` `* is EOF (0). */ KFILE *o = kfd_get(0);`
- `console_user_write` (function) `kernel/syscalls.c:784` `static void console_user_write(const char *buf, long cnt)` -- Docstring: Print cnt validated user bytes.
- `fd_write` (function) `kernel/syscalls.c:803` `static long fd_write(long fd, const char *buf, long cnt)` -- Write cnt validated user bytes to fd: a dup2/pipe override on fd 1/2 (pipeline stage stdout) is served instead of...
- `sys_linux_write` (function) `kernel/syscalls.c:830` `static long sys_linux_write(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_writev` (function) `kernel/syscalls.c:837` `static long sys_linux_writev(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_install` (function) `kernel/syscalls.c:882` `static long kfd_install(KFILE *f, int cloexec)` -- Install an open description as the lowest free fd (>= 3), honouring * close-on-exec; shared by do_open_path's file...
- `open_wants` (function) `kernel/syscalls.c:904` `static unsigned open_wants(long flags)` -- kfclose(f); return -24; } v->f[fd] = f; if (cloexec) v->cloexec |= (1ULL << (unsigned)fd)...
- `do_open_kpath` (function) `kernel/syscalls.c:913` `static long do_open_kpath(const char *path, long flags)` -- Trusted core: `path` is already a kernel string (syscall argument that * passed SANITIZE_STR, or an *at(2) join...
- `do_open_path` (function) `kernel/syscalls.c:946` `static long do_open_path(const char *path, long flags)`
- `sys_linux_open` (function) `kernel/syscalls.c:951` `static long sys_linux_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `cwd` (function) `kernel/syscalls.c:960` `* ENAMETOOLONG instead of silently resolving against the cwd (the bug
 * that broke shutil.rmtree...`
- `kfd_claim_from` (function) `kernel/syscalls.c:1022` `static long kfd_claim_from(KFILE *f, long minfd, int cloexec)` -- Claim the lowest free fd slot >= minfd for an already-opened KFILE (pipes, dup, eventfd), arming close-on-exec when...
- `kfd_claim` (function) `kernel/syscalls.c:1047` `static long kfd_claim(KFILE *f)`
- `sys_linux_pipe2` (function) `kernel/syscalls.c:1077` `static long sys_linux_pipe2(long a1, long a2, long a3, long a4, long a5, long a6)` -- pipe2 (293): O_CLOEXEC arms close-on-exec on both ends, O_NONBLOCK makes * both descriptions non-blocking; O_DIRECT...
- `sys_linux_pipe` (function) `kernel/syscalls.c:1105` `static long sys_linux_pipe(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_cloexec_get` (function) `kernel/syscalls.c:1111` `static int kfd_cloexec_get(long fd)` -- kfclose(w); return wfd; } ufd[0] = (int)rfd; ufd[1] = (int)wfd; return 0; } static long sys_linux_pipe(long a1, long...
- `kfd_cloexec_set` (function) `kernel/syscalls.c:1121` `static void kfd_cloexec_set(long fd, int on)`
- `kfile_status_flags` (function) `kernel/syscalls.c:1132` `static long kfile_status_flags(KFILE *f)` -- Linux open-file status flags of a description: access mode from its * kind plus O_APPEND and O_NONBLOCK.
- `sys_linux_dup3` (function) `kernel/syscalls.c:1183` `static long sys_linux_dup3(long a1, long a2, long a3, long a4, long a5, long a6)` -- break; case LINUX_F_SETFL: if (f) f->nonblock = (a3 & LINUX_O_NONBLOCK) ?
- `sys_linux_close_range` (function) `kernel/syscalls.c:1193` `static long sys_linux_close_range(long a1, long a2, long a3, long a4, long a5, long a6)` -- return r; } /* dup3 (292): dup2 with O_CLOEXEC as the only flag; old == new is EINVAL. static long...
- `sys_linux_eventfd2` (function) `kernel/syscalls.c:1219` `static long sys_linux_eventfd2(long a1, long a2, long a3, long a4, long a5, long a6)` -- if (v->f[fd]) v->cloexec |= (1ULL << (unsigned)fd); spin_unlock_irqrestore(&fd_lock, flags_irq); return 0; } for (fd...
- `sys_linux_eventfd` (function) `kernel/syscalls.c:1232` `static long sys_linux_eventfd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_poll_revents` (function) `kernel/syscalls.c:1240` `int kfd_poll_revents(int fd)` -- Docstring: poll(2) readiness of a non-socket descriptor (pipes, eventfds, files, console), masked by nothing: the...
- `sys_linux_dup` (function) `kernel/syscalls.c:1259` `static long sys_linux_dup(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_dup2` (function) `kernel/syscalls.c:1274` `static long sys_linux_dup2(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_close` (function) `kernel/syscalls.c:1308` `static long sys_linux_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_lseek` (function) `kernel/syscalls.c:1331` `static long sys_linux_lseek(long a1, long a2, long a3, long a4, long a5, long a6)`
- `mm_ensure_cur` (function) `kernel/syscalls.c:1349` `static int mm_ensure_cur(unsigned long start, unsigned long end)` -- Back isolated user windows (mrun/proc_spawn_elf): their page tables start with only segments + stack mapped, so...
- `sys_linux_brk` (function) `kernel/syscalls.c:1358` `static long sys_linux_brk(long a1, long a2, long a3, long a4, long a5, long a6)`
- `mmap_tag_file` (function) `kernel/syscalls.c:1399` `static int mmap_tag_file(unsigned long base, int ino, unsigned long off)` -- Docstring: Tag a freshly carved live node as file-backed.
- `mmap_range_free` (function) `kernel/syscalls.c:1414` `static int mmap_range_free(unsigned long base, unsigned long len)` -- Invariant guard for every range mmap hands out: it must not overlap a live mapping or reach below the brk heap.
- `sys_linux_mmap` (function) `kernel/syscalls.c:1423` `static long sys_linux_mmap(long a1, long a2, long a3, long a4, long a5, long a6)`
- `vma_live_first_overlap` (function) `kernel/syscalls.c:1521` `static vma_node_t *vma_live_first_overlap(unsigned long base, unsigned long end)` -- Lowest live mapping overlapping [base, end), or VMA_NIL.
- `vma_live_remainder` (function) `kernel/syscalls.c:1538` `static int vma_live_remainder(unsigned long base, unsigned long len,
        int file, int ino, u...` -- int sp = 0; vma_node_t *x = vma_live_root; while (x != VMA_NIL || sp > 0) { while (x != VMA_NIL) { if (sp < 64)...
- `split` (function) `kernel/syscalls.c:1552` `* hold a split (the mapping is restored untouched). */
static long sys_linux_munmap(long a1, long...`
- `mprotect_pte` (function) `kernel/syscalls.c:1602` `static volatile unsigned long *mprotect_pte(unsigned long cr3,
        unsigned long va)` -- Docstring: Locate the PTE for a user address in the caller's live tables (syscall entry keeps the caller CR3 loaded...
- `first` (function) `kernel/syscalls.c:1626` `* passes under mm_lock: validate every page first (present, user,
 * private), then apply, so a h...`
- `vma_free_cover` (function) `kernel/syscalls.c:1707` `static vma_node_t *vma_free_cover(unsigned long base, unsigned long len)` -- Free-tree node covering [base, base+len) entirely, or VMA_NIL.
- `vma_live_overlap` (function) `kernel/syscalls.c:1726` `static int vma_live_overlap(unsigned long base, unsigned long len)` -- while (x != VMA_NIL || sp > 0) { while (x != VMA_NIL) { if (sp < 64) stack[sp++] = x; x = x->left; } x =...
- `node` (function) `kernel/syscalls.c:1748` `* mapping is one exact live VMA node (what mmap inserts);`
- `sys_linux_mremap` (function) `kernel/syscalls.c:1753` `static long sys_linux_mremap(long a1, long a2, long a3, long a4, long a5, long a6)` -- Linux mremap(25): resize or move one mmap region. glibc's realloc calls it when growing large mmap'd chunks (the...
- `kfile_readable_bytes` (function) `kernel/syscalls.c:2039` `static int kfile_readable_bytes(KFILE *f)` -- #define LINUX_FIONBIO    0x5421 #define LINUX_FIONCLEX   0x5450 #define LINUX_FIOCLEX    0x5451 #define...
- `FIONREAD` (function) `kernel/syscalls.c:2057` `* descriptor answers FIONREAD (bytes readable now), FIONBIO (O_NONBLOCK),
 * FIOCLEX/FIONCLEX (FD...`
- `access_resolved` (function) `kernel/syscalls.c:2112` `static long access_resolved(const char *resolved, long want, int effective)` -- access (21): existence for F_OK, real-id permission otherwise (docs/spec/users.md).
- `access_kpath` (function) `kernel/syscalls.c:2139` `static long access_kpath(const char *path, long want)`
- `sys_linux_access` (function) `kernel/syscalls.c:2146` `static long sys_linux_access(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_faccessat` (function) `kernel/syscalls.c:2152` `static long sys_linux_faccessat(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_socket` (function) `kernel/syscalls.c:2161` `static long sys_linux_socket(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_socketpair` (function) `kernel/syscalls.c:2166` `static long sys_linux_socketpair(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_connect` (function) `kernel/syscalls.c:2172` `static long sys_linux_connect(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_bind` (function) `kernel/syscalls.c:2178` `static long sys_linux_bind(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_listen` (function) `kernel/syscalls.c:2184` `static long sys_linux_listen(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_accept` (function) `kernel/syscalls.c:2189` `static long sys_linux_accept(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendto` (function) `kernel/syscalls.c:2195` `static long sys_linux_sendto(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_recvfrom` (function) `kernel/syscalls.c:2200` `static long sys_linux_recvfrom(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_shutdown` (function) `kernel/syscalls.c:2205` `static long sys_linux_shutdown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_prlimit64` (function) `kernel/syscalls.c:2240` `static long sys_linux_prlimit64(long a1, long a2, long a3, long a4, long a5, long a6)` -- prlimit64(pid, resource, new, old): pid 0 or a live pid.
- `sys_linux_sched_getaffinity` (function) `kernel/syscalls.c:2273` `static long sys_linux_sched_getaffinity(long a1, long a2, long a3, long a4, long a5, long a6)` -- sched_getaffinity(pid, size, mask): every task may run on every CPU, so the mask has the low cpu_count bits set; the...
- `linux_timespec_us` (function) `kernel/syscalls.c:2295` `static long linux_timespec_us(long ts)` -- Microseconds of a user timespec, or -EINVAL when it is malformed * (negative, or tv_nsec outside [0, 1e9)); huge...
- `linux_sleep_until` (function) `kernel/syscalls.c:2310` `static int linux_sleep_until(unsigned long (*now)(void), unsigned long deadline_us)` -- Wait, yielding, until the clock read by now() reaches deadline_us.
- `sys_linux_nanosleep` (function) `kernel/syscalls.c:2333` `static long sys_linux_nanosleep(long a1, long a2, long a3, long a4, long a5, long a6)` -- nanosleep(35): sleep the relative interval at *req on the monotonic * clock; -EINVAL for a malformed interval...
- `clock` (function) `kernel/syscalls.c:2344` `* clock (the monotonic TSC clock times it, as Linux does: glibc sends * every nanosleep here as a relative...`
- `clock_gettime` (function) `kernel/syscalls.c:2348` `* clock_gettime(1) reads. */
static long sys_linux_clock_nanosleep(long a1, long a2, long a3, lon...`
- `long` (function) `kernel/syscalls.c:2350` `unsigned long (*now)(void);`
- `sys_linux_setsockopt` (function) `kernel/syscalls.c:2368` `static long sys_linux_setsockopt(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getsockopt` (function) `kernel/syscalls.c:2375` `static long sys_linux_getsockopt(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getsockname` (function) `kernel/syscalls.c:2382` `static long sys_linux_getsockname(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpeername` (function) `kernel/syscalls.c:2388` `static long sys_linux_getpeername(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendmsg` (function) `kernel/syscalls.c:2394` `static long sys_linux_sendmsg(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendmmsg` (function) `kernel/syscalls.c:2400` `static long sys_linux_sendmmsg(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_recvmsg` (function) `kernel/syscalls.c:2410` `static long sys_linux_recvmsg(long a1, long a2, long a3, long a4,
                              l...` -- Docstring: recvmsg(47): validate the msghdr before the net layer * scatters received bytes into the caller's iovecs.
- `sys_linux_accept4` (function) `kernel/syscalls.c:2418` `static long sys_linux_accept4(long a1, long a2, long a3, long a4,
                              l...` -- Docstring: recvmsg(47): validate the msghdr before the net layer * scatters received bytes into the caller's iovecs....
- `sys_linux_poll` (function) `kernel/syscalls.c:2424` `static long sys_linux_poll(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_select` (function) `kernel/syscalls.c:2431` `static long sys_linux_select(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_pselect6` (function) `kernel/syscalls.c:2436` `static long sys_linux_pselect6(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_flock` (function) `kernel/syscalls.c:2441` `static long sys_linux_flock(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_fsync` (function) `kernel/syscalls.c:2450` `static long sys_linux_fsync(long a1, long a2, long a3, long a4, long a5, long a6)` -- fsync/fdatasync: the ramdisk is memory (always durable) and MiniFS persists through kfclose/minifs_sync, so there is...
- `sys_linux_fdatasync` (function) `kernel/syscalls.c:2455` `static long sys_linux_fdatasync(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getcwd` (function) `kernel/syscalls.c:2460` `static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `unlink_kpath` (function) `kernel/syscalls.c:2474` `static long unlink_kpath(const char *path)` -- static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6) { (void)a3; (void)a4; (void)a5...
- `sys_linux_unlink` (function) `kernel/syscalls.c:2491` `static long sys_linux_unlink(long a1, long a2, long a3, long a4, long a5, long a6)`
- `readlink_path` (function) `kernel/syscalls.c:2515` `static long readlink_path(const char *path, char *buf, long bufsz)` -- readlink of /proc/self/exe answers the caller's image path (absolute, no NUL, truncated to the buffer like Linux)...
- `sys_linux_readlink` (function) `kernel/syscalls.c:2531` `static long sys_linux_readlink(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_prctl` (function) `kernel/syscalls.c:2537` `static long sys_linux_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` -- if (!exe[0]) return -2; len = (long)kstrlen(exe) + 1; if (len > bufsz) len = bufsz; buf[0] = '/'; for (i = 1; i <...
- `sys_linux_rename` (function) `kernel/syscalls.c:2546` `static long sys_linux_rename(long a1, long a2, long a3, long a4, long a5, long a6)` -- rename(82): same-filesystem file move through fs_rename (ramdisk in-place, MiniFS entry move).
- `sys_linux_fstat` (function) `kernel/syscalls.c:2561` `static long sys_linux_fstat(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_gettimeofday` (function) `kernel/syscalls.c:2601` `static long sys_linux_gettimeofday(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_arch_prctl` (function) `kernel/syscalls.c:2624` `static long sys_linux_arch_prctl(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_uname` (function) `kernel/syscalls.c:2636` `static long sys_linux_uname(long a1, long a2, long a3, long a4, long a5, long a6)`
- `cred_syscall` (function) `kernel/syscalls.c:2660` `static long cred_syscall(cred_op_t op, long a1, long a2, long a3)` -- Credentials (docs/spec/users.md): get* report the caller's ids, set* go through the locked thread-group transition...
- `sys_linux_getuid` (function) `kernel/syscalls.c:2668` `static long sys_linux_getuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getgid` (function) `kernel/syscalls.c:2673` `static long sys_linux_getgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_geteuid` (function) `kernel/syscalls.c:2678` `static long sys_linux_geteuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getegid` (function) `kernel/syscalls.c:2683` `static long sys_linux_getegid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setuid` (function) `kernel/syscalls.c:2688` `static long sys_linux_setuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setgid` (function) `kernel/syscalls.c:2693` `static long sys_linux_setgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setreuid` (function) `kernel/syscalls.c:2698` `static long sys_linux_setreuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setregid` (function) `kernel/syscalls.c:2703` `static long sys_linux_setregid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setresuid` (function) `kernel/syscalls.c:2708` `static long sys_linux_setresuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setresgid` (function) `kernel/syscalls.c:2713` `static long sys_linux_setresgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getgroups` (function) `kernel/syscalls.c:2718` `static long sys_linux_getgroups(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setgroups` (function) `kernel/syscalls.c:2734` `static long sys_linux_setgroups(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getresuid` (function) `kernel/syscalls.c:2748` `static long sys_linux_getresuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getresgid` (function) `kernel/syscalls.c:2761` `static long sys_linux_getresgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setfsuid` (function) `kernel/syscalls.c:2774` `static long sys_linux_setfsuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setfsgid` (function) `kernel/syscalls.c:2779` `static long sys_linux_setfsgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_madvise` (function) `kernel/syscalls.c:2786` `static long sys_linux_madvise(long a1, long a2, long a3, long a4, long a5, long a6)` -- madvise (28): advice only; glibc frees thread stacks with it and * ignores the result, MiniOS keeps the pages, so 0...
- `sys_linux_mkdir` (function) `kernel/syscalls.c:2794` `static long sys_linux_mkdir(long a1, long a2, long a3, long a4, long a5, long a6)` -- mkdir (83): a MiniFS directory.
- `rmdir_kpath` (function) `kernel/syscalls.c:2832` `static long rmdir_kpath(const char *path)` -- rmdir (84): remove one empty MiniFS directory (the ramdisk carries no directories of its own; its prefixes come from...
- `sys_linux_rmdir` (function) `kernel/syscalls.c:2855` `static long sys_linux_rmdir(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_umask` (function) `kernel/syscalls.c:2865` `static long sys_linux_umask(long a1, long a2, long a3, long a4, long a5, long a6)` -- umask (95): per-process creation mask, inherited by fork/clone/exec and applied by MiniFS when it creates a file or...
- `fs_meta_kpath` (function) `kernel/syscalls.c:2876` `static long fs_meta_kpath(const char *path, int op, unsigned int a, unsigned int b)` -- chmod (90) and chown (92): real on MiniFS (owner or root, docs/spec/ users.md), a silent no-op on the read-only...
- `sys_linux_chmod` (function) `kernel/syscalls.c:2895` `static long sys_linux_chmod(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_chown` (function) `kernel/syscalls.c:2902` `static long sys_linux_chown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `fd_meta` (function) `kernel/syscalls.c:2913` `static long fd_meta(long fd, int op, unsigned int a, unsigned int b)` -- fchmod (91), fchown (93) and lchown (94, no symlink distinction here): fd-based metadata changes reach the MiniFS...
- `sys_linux_fchmod` (function) `kernel/syscalls.c:2930` `static long sys_linux_fchmod(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_fchown` (function) `kernel/syscalls.c:2935` `static long sys_linux_fchown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kstat_clear` (function) `kernel/syscalls.c:3023` `static void kstat_clear(unsigned long *st)` -- unsigned long f_ffree; int f_fsid[2]; long f_namelen; long f_frsize; long f_flags; long f_spare[4]; }...
- `kstat_common` (function) `kernel/syscalls.c:3029` `static void kstat_common(unsigned long *st, unsigned mode, unsigned uid,
                        ...` -- }; _Static_assert(sizeof(struct linux_statx_buf) == LINUX_STATX_BYTES, "linux statx layout")...
- `kstat_fill_path` (function) `kernel/syscalls.c:3045` `static long kstat_fill_path(const char *resolved, unsigned long *st,
                            ...` -- Docstring: Fill Linux stat for one resolved path; -2 when missing. * *have_times reports whether real inode...
- `kstat_fill_fd` (function) `kernel/syscalls.c:3091` `static long kstat_fill_fd(long fd, unsigned long *st, int *have_times)` -- if (ino >= 0 && minifs_stat(ino, &mi) >= 0) { kstat_common(st, mi.mode, mi.uid, mi.gid, (unsigned long)ino, mi.size...
- `kstatx_fill` (function) `kernel/syscalls.c:3150` `static void kstatx_fill(const unsigned long *st, struct linux_statx_buf *x,
                     ...` -- Docstring: Translate one Linux stat into the statx buffer; the mask * omits the time fields when the backing store...
- `kstatfs_fill_minifs` (function) `kernel/syscalls.c:3172` `static void kstatfs_fill_minifs(struct linux_statfs_buf *fs)` -- x->uid = ((unsigned int *)st)[7]; x->gid = ((unsigned int *)st)[8]; x->ino = st[1]; x->size = st[6]; x->blocks =...
- `kstatfs_fill_ramdisk` (function) `kernel/syscalls.c:3188` `static void kstatfs_fill_ramdisk(struct linux_statfs_buf *fs)` -- kmemset(fs, 0, sizeof(*fs)); minifs_usage(&free_b, &total_b, &free_i, &total_i); fs->f_type = (long)MINIFS_MAGIC...
- `sys_linux_stat` (function) `kernel/syscalls.c:3202` `static long sys_linux_stat(long a1, long a2, long a3, long a4, long a5, long a6)` -- static void kstatfs_fill_ramdisk(struct linux_statfs_buf *fs) { unsigned used = 0, cap = 0; kmemset(fs, 0...
- `sys_linux_statx` (function) `kernel/syscalls.c:3219` `static long sys_linux_statx(long a1, long a2, long a3, long a4, long a5, long a6)` -- const char *path = (const char *)a1; long rc; (void)a3; (void)a4; (void)a5; (void)a6; SANITIZE_STR(path...
- `sys_linux_statfs` (function) `kernel/syscalls.c:3252` `static long sys_linux_statfs(long a1, long a2, long a3, long a4, long a5, long a6)` -- char at_path[RAMDISK_FNAME_LEN]; char resolved[RAMDISK_FNAME_LEN]; if (!resolve_at_path(a1, name, at_path...
- `sys_linux_fstatfs` (function) `kernel/syscalls.c:3277` `static long sys_linux_fstatfs(long a1, long a2, long a3, long a4, long a5, long a6)` -- if (minifs_is_mounted()) kstatfs_fill_minifs(&fs); else kstatfs_fill_ramdisk(&fs); } else if (minifs_is_mounted() &&...
- `sys_linux_pread64` (function) `kernel/syscalls.c:3300` `static long sys_linux_pread64(long a1, long a2, long a3, long a4, long a5, long a6)` -- } else { f = kfd_get((int)a1); if (!f) return -9; if (f->minifs_ino >= 0 && minifs_is_mounted())...
- `sys_linux_pwrite64` (function) `kernel/syscalls.c:3316` `static long sys_linux_pwrite64(long a1, long a2, long a3, long a4, long a5, long a6)` -- KFILE *f; long rc; (void)a5; (void)a6; if (a4 < 0 || a3 < 0) return -22; if (a3 > 0) { SANITIZE_RANGE(buf, (unsigned...
- `sys_linux_ftruncate` (function) `kernel/syscalls.c:3332` `static long sys_linux_ftruncate(long a1, long a2, long a3, long a4, long a5, long a6)` -- KFILE *f; long rc; (void)a5; (void)a6; if (a4 < 0 || a3 < 0) return -22; if (a3 > 0) { SANITIZE_RANGE(buf, (unsigned...
- `sys_linux_fchownat` (function) `kernel/syscalls.c:3346` `static long sys_linux_fchownat(long a1, long a2, long a3, long a4, long a5, long a6)` -- static long sys_linux_ftruncate(long a1, long a2, long a3, long a4, long a5, long a6) { KFILE *f; long rc; (void)a3...
- `utimens_pick` (function) `kernel/syscalls.c:3375` `static long utimens_pick(const struct linux_timespec *ts, unsigned int cur,
                     ...` -- if (minifs_resolve_path(resolved) >= 0) { irqflags_t flags; int r; spin_lock_irqsave(&fs_lock, &flags); r =...
- `sys_linux_utimensat` (function) `kernel/syscalls.c:3392` `static long sys_linux_utimensat(long a1, long a2, long a3, long a4,
                             ...` -- out = cur; return 0; } if (ts->tv_nsec == LINUX_UTIME_NOW) { out = (unsigned int)(wall_us_now() / 1000000UL); return...
- `sys_linux_faccessat2` (function) `kernel/syscalls.c:3476` `static long sys_linux_faccessat2(long a1, long a2, long a3, long a4,
                            ...` -- long rc; (void)a4; (void)a5; (void)a6; if (a3 < 0) return -22; SANITIZE_STR(path, RAMDISK_FNAME_LEN); if (a3 > 0)...
- `sys_linux_copy_file_range` (function) `kernel/syscalls.c:3514` `static long sys_linux_copy_file_range(long a1, long a2, long a3, long a4,
                       ...` -- Docstring: copy_file_range(326): copy regular-file bytes between two * descriptions with optional explicit offsets...
- `sys_linux_fadvise64` (function) `kernel/syscalls.c:3603` `static long sys_linux_fadvise64(long a1, long a2, long a3, long a4,
                             ...` -- Docstring: fadvise64(221): advisory only; regular files accept any * advice, pipes/sockets answer ESPIPE.
- `sys_linux_mlock` (function) `kernel/syscalls.c:3620` `static long sys_linux_mlock(long a1, long a2, long a3, long a4, long a5, long a6)` -- Docstring: mlock(149): ranges stay resident because MiniOS never swaps * user pages; validate the window and report...
- `sys_linux_chdir` (function) `kernel/syscalls.c:3655` `static long sys_linux_chdir(long a1, long a2, long a3, long a4, long a5, long a6)` -- unsigned long totalswap; unsigned long freeswap; unsigned short procs; unsigned short pad; unsigned long totalhigh...
- `sys_linux_sysinfo` (function) `kernel/syscalls.c:3674` `static long sys_linux_sysinfo(long a1, long a2, long a3, long a4,
                              l...` -- SANITIZE_STR(path, RAMDISK_FNAME_LEN); rc = path_for(path, resolved, 0); if (rc) return rc; if (resolved[0] != 0 &&...
- `sys_linux_pidfd_open` (function) `kernel/syscalls.c:3703` `static long sys_linux_pidfd_open(long a1, long a2, long a3, long a4,
                            ...` -- } si.uptime = (long)(sys_ticks / 100UL); si.loads[0] = runnable << 16; si.loads[1] = runnable << 16; si.loads[2] =...
- `sys_linux_pidfd_send_signal` (function) `kernel/syscalls.c:3725` `static long sys_linux_pidfd_send_signal(long a1, long a2, long a3, long a4,
                     ...` -- f = (KFILE *)kmalloc(sizeof(*f)); if (!f) return -12; kmemset(f, 0, sizeof(*f)); f->minifs_ino = -1; f->is_pidfd =...
- `trace_is_noisy` (function) `kernel/syscalls.c:3860` `static int trace_is_noisy(long n)`
- `syscall_name` (function) `kernel/syscalls.c:3896` `const char *syscall_name(long n)` -- define SC_EXTRA_COUNT (sizeof(sc_extra_names) / sizeof(sc_extra_names[0]))
- `trace_hint_print` (function) `kernel/syscalls.c:3937` `static void trace_hint_print(long n, int kind, const char *path,
                             lon...`
- `sc_record` (function) `kernel/syscalls.c:3961` `static void sc_record(long n, long a1, long a2, long a3, long ret)`
- `sc_hex` (function) `kernel/syscalls.c:3981` `static void sc_hex(unsigned long v)`
- `sc_record_dump` (function) `kernel/syscalls.c:3991` `void sc_record_dump(int pid)` -- e->a3 = a3; e->ret = ret; } static void sc_hex(unsigned long v) { static const char digits[] = "0123456789abcdef"...
- `ksyscall` (function) `kernel/syscalls.c:4009` `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
- `user_range_ok` (function) `kernel/syscalls.c:4053` `int user_range_ok(unsigned long p, unsigned long len)`
- `Discipline` (function) `kernel/syscalls.c:4066` `* * Discipline (audit 2026-09, kept as comment, not a deprecation: both * primitives are legitimate): user_range_ok...`
- `products` (function) `kernel/syscalls.c:4070` `* products (writev cnt*sizeof, poll a2*8, spawn (argc+1)*sizeof) are
 * pre-bounded against (END-...`
- `ksyscall_dispatch` (function) `kernel/syscalls.c:4083` `static long ksyscall_dispatch(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
- `readlink` (function) `kernel/syscalls.c:4256` `* readlink (89). */ return readlink_path((const char *)a2, (char *)a3, a4);`
- `proc_spawn_elf` (function) `kernel/syscalls.c:4395` `* proc_spawn_elf (the same path mrun uses) and the caller blocks in * do_waitpid, so the parent address space is...`
- `redirect_veiled` (function) `kernel/syscalls.c:4405` `static int redirect_veiled(const char *redirect)` -- SYS_SPAWN (215): run a ramdisk program from inside the OS.
- `k_syscall_spawn` (function) `kernel/syscalls.c:4410` `static int k_syscall_spawn(const char *path, const char *redirect,
                             i...`

## kernel/syscalls_desktop.c
Depends on: `headers/arch/hal_io.h`, `headers/drivers/kbd.h`, `headers/kernel/console_in.h`, `headers/ktime.h`, `headers/minifs.h`, `headers/net.h`, `headers/pledge.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/sync.h`, `headers/syscalls_desktop.h`, `headers/vga_fb.h`
- `sys_minios_time` (function) `kernel/syscalls_desktop.c:35` `long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_kbd` (function) `kernel/syscalls_desktop.c:40` `long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_palette` (function) `kernel/syscalls_desktop.c:61` `long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_kbd_raw` (function) `kernel/syscalls_desktop.c:74` `long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_vga_mode` (function) `kernel/syscalls_desktop.c:81` `long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_doom_frame` (function) `kernel/syscalls_desktop.c:89` `long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_gfx_zoom` (function) `kernel/syscalls_desktop.c:101` `long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6)` -- Graphics window scale request (a1): 0 native, 1 2x nearest-neighbour zoom for the 320x200 game window, 2 true...
- `sys_minios_fb_info` (function) `kernel/syscalls_desktop.c:111` `long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6)`
- `boot` (function) `kernel/syscalls_desktop.c:141` `* boot (minfo_sleep_init from sched_init);`
- `minfo_sleep_init` (function) `kernel/syscalls_desktop.c:148` `void minfo_sleep_init(int tick_ok)`
- `minfo_tick_wake` (function) `kernel/syscalls_desktop.c:153` `void minfo_tick_wake(void *ctx)`
- `view` (function) `kernel/syscalls_desktop.c:164` `* view (same as the `clear` builtin). Anything else is -EINVAL. Each
 * out-word is range-checked...`
- `sys_minios_mouse` (function) `kernel/syscalls_desktop.c:256` `long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_nk_frame` (function) `kernel/syscalls_desktop.c:281` `long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_gfx_title` (function) `kernel/syscalls_desktop.c:294` `long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6)`
- `DOOM_FRAME` (function) `kernel/syscalls_desktop.c:314` `* DOOM_FRAME (211) and NK_FRAME (220) stay as compat aliases. */
long sys_minios_gfx_present(long...`
- `sys_minios_dir_list` (function) `kernel/syscalls_desktop.c:359` `long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_clip_set` (function) `kernel/syscalls_desktop.c:479` `long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6)` -- Shared text clipboard (syscalls 249-250): SET copies len bytes in (refused past 4096, never truncated), GET copies...
- `sys_minios_clip_get` (function) `kernel/syscalls_desktop.c:490` `long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_setting` (function) `kernel/syscalls_desktop.c:510` `long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6)` -- Docstring: System settings (340). a1 = MINIOS_SETTING_ROW: a2 row, a3 buffer of a4 bytes, returns the row's length...
- `sys_minios_dns` (function) `kernel/syscalls_desktop.c:539` `long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_getc_raw` (function) `kernel/syscalls_desktop.c:550` `long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6)` -- Raw keystroke read for fullscreen ring-3 programs (vedit): one byte from the serial + PS/2 multiplexer with no line...
- `sys_minios_rtc` (function) `kernel/syscalls_desktop.c:561` `long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_vol` (function) `kernel/syscalls_desktop.c:575` `long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6)`

## kernel/syscalls_proc.c
Depends on: `headers/ksignal.h`, `headers/pledge.h`, `headers/proc_sec.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/syscalls_proc.h`
- `state` (function) `kernel/syscalls_proc.c:5` `* touches only scheduler state (current_pid, procs[], do_* / * seccomp_* / yield) plus the kernel-wide user_range_ok...`
- `sys_minios_clone` (function) `kernel/syscalls_proc.c:20` `long sys_minios_clone(long flags, long newsp, long a3, long a4, long a5, long a6)`
- `sys_minios_thread_spawn` (function) `kernel/syscalls_proc.c:26` `long sys_minios_thread_spawn(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_seccomp` (function) `kernel/syscalls_proc.c:39` `long sys_minios_seccomp(long a1, long a2, long a3, long a4, long a5, long a6)` -- Seccomp-basic (238): a1 = op (1 deny-one, 2 allow-one, 3 deny-all), a2 = syscall number (ops 1-2).
- `sys_minios_nice` (function) `kernel/syscalls_proc.c:49` `long sys_minios_nice(long a1, long a2, long a3, long a4, long a5, long a6)` -- Seccomp-basic (238): a1 = op (1 deny-one, 2 allow-one, 3 deny-all), a2 = syscall number (ops 1-2).
- `sys_linux_yield` (function) `kernel/syscalls_proc.c:62` `long sys_linux_yield(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpid` (function) `kernel/syscalls_proc.c:71` `long sys_linux_getpid(long a1, long a2, long a3, long a4, long a5, long a6)` -- getpid answers the thread group: a CLONE_THREAD member reports its leader, a process its own pid.
- `sys_linux_getppid` (function) `kernel/syscalls_proc.c:79` `long sys_linux_getppid(long a1, long a2, long a3, long a4, long a5, long a6)` -- getpid answers the thread group: a CLONE_THREAD member reports its leader, a process its own pid.
- `sys_linux_clone` (function) `kernel/syscalls_proc.c:87` `long sys_linux_clone(long a1, long a2, long a3, long a4, long a5, long a6)` -- (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; if (p && p->autoreap) return p->tgid > 0 ? p->tgid : 1...
- `sys_linux_fork` (function) `kernel/syscalls_proc.c:93` `long sys_linux_fork(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_vfork` (function) `kernel/syscalls_proc.c:98` `long sys_linux_vfork(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_execve` (function) `kernel/syscalls_proc.c:103` `long sys_linux_execve(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_exit` (function) `kernel/syscalls_proc.c:190` `long sys_linux_exit(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kill` (function) `kernel/syscalls_proc.c:198` `* historic kill (SIGKILL), -N is signal N (a seccomp kill is -SIGSYS). */
#define LINUX_WNOHANG  ...`
- `rusage_fill` (function) `kernel/syscalls_proc.c:223` `static void rusage_fill(unsigned long *ru, unsigned long ticks)` -- int sig = (code == -1) ?
- `sys_linux_wait4` (function) `kernel/syscalls_proc.c:234` `long sys_linux_wait4(long a1, long a2, long a3, long a4, long a5, long a6)` -- wait4(pid, status, options, rusage): returns the reaped child's pid and stores the Linux status word; WNOHANG...
- `sys_linux_getrusage` (function) `kernel/syscalls_proc.c:267` `long sys_linux_getrusage(long a1, long a2, long a3, long a4,
                         long a5, lo...` -- Docstring: getrusage(98): own or children CPU time from scheduler * tick accounting; unsupported metrics remain...
- `sys_linux_waitid` (function) `kernel/syscalls_proc.c:287` `long sys_linux_waitid(long a1, long a2, long a3, long a4, long a5,
                      long a6)` -- Docstring: waitid(247): extended wait reporting a siginfo_t, including * WNOWAIT peek and P_PGID/P_PIDFD selection.
- `linux_signal_fatal` (function) `kernel/syscalls_proc.c:365` `int linux_signal_fatal(long sig)` -- Signals whose default action terminates the process, for the legacy pid-0 tgkill unwind path.
- `sig` (function) `kernel/syscalls_proc.c:377` `* signal ends it as killed by sig (wait4 reports WTERMSIG), and an
 * ignored default is a no-op....`
- `sys_linux_setpgid` (function) `kernel/syscalls_proc.c:400` `long sys_linux_setpgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpgrp` (function) `kernel/syscalls_proc.c:405` `long sys_linux_getpgrp(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpgid` (function) `kernel/syscalls_proc.c:410` `long sys_linux_getpgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setsid` (function) `kernel/syscalls_proc.c:415` `long sys_linux_setsid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getsid` (function) `kernel/syscalls_proc.c:420` `long sys_linux_getsid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_gettid` (function) `kernel/syscalls_proc.c:425` `long sys_linux_gettid(long a1, long a2, long a3, long a4, long a5, long a6)`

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
- `ktime_rdtsc` (function) `kernel/time.c:13` `static unsigned long ktime_rdtsc(void)`
- `ktime_init` (function) `kernel/time.c:17` `static void ktime_init(void)`
- `ktime_ms` (function) `kernel/time.c:31` `unsigned long ktime_ms(void)`
- `ktime_us` (function) `kernel/time.c:39` `unsigned long ktime_us(void)` -- Microsecond resolution over the same calibrated ratio (Phase 0.2/0.3: clock_gettime nsec and gettimeofday usec both...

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

## kernel/ui_font.c
Depends on: `headers/ui_font.h`, `headers/vga_fb.h`, `headers/wm_chrome.h`, `progs/utf8.h`
- `font_ready` (function) `kernel/ui_font.c:22` `static int font_ready(const char *path, ui_font_t *font, int *state)` -- Docstring: Load a font on first use; a missing or refused file is reported * once and the 8x8 font takes over.
- `ui_font_ready` (function) `kernel/ui_font.c:45` `static int ui_font_ready(void)`
- `term_font_glyph` (function) `kernel/ui_font.c:49` `const unsigned char *term_font_glyph(unsigned long cp)`
- `ui_text_height` (function) `kernel/ui_font.c:59` `int ui_text_height(void)`
- `ui_text_width` (function) `kernel/ui_font.c:63` `int ui_text_width(const char *s)`
- `ui_glyph_blend` (function) `kernel/ui_font.c:79` `static void ui_glyph_blend(int x, int y, const unsigned char *rows, unsigned adv, unsigned long rgb)` -- int have = ui_font_ready(); while (k < len) { unsigned long cp = 0; unsigned adv = FONT_W; int used =...
- `ui_glyph_bitmap` (function) `kernel/ui_font.c:92` `static void ui_glyph_bitmap(int x, int y, unsigned long cp, unsigned long rgb)` -- /** Docstring: Blend one glyph's coverage onto the render target. static void ui_glyph_blend(int x, int y, const...
- `ui_text` (function) `kernel/ui_font.c:100` `int ui_text(int x, int y, int max_w, const char *s, unsigned long rgb)`

## kernel/vga_cursor.c
Depends on: `headers/kernel/vga_cursor.h`, `headers/vga_fb.h`
- `cursor_save_bg` (function) `kernel/vga_cursor.c:40` `static void cursor_save_bg(int mx, int my)` -- The cursor is drawn with its top-left corner at (mx, my), so the sprite spans down-right of the pointer.
- `cursor_is_set` (function) `kernel/vga_cursor.c:50` `static int cursor_is_set(int i, int j)` -- spans down-right of the pointer.
- `cursor_has_set_neighbour` (function) `kernel/vga_cursor.c:57` `static int cursor_has_set_neighbour(int i, int j)` -- int y0 = my - CURSOR_TIP_Y; for (j = 0; j < 8; j++) for (i = 0; i < 8; i++) cursor_save[j][i] = fb_read_packed(x0 +...
- `cursor_draw` (function) `kernel/vga_cursor.c:68` `static void cursor_draw(int mx, int my)`
- `cursor_restore` (function) `kernel/vga_cursor.c:81` `static void cursor_restore(int mx, int my)`
- `cursor_over` (function) `kernel/vga_cursor.c:96` `int cursor_over(int x0, int y0, int w, int h)` -- Docstring: True when the cursor sprite overlaps the given screen rectangle.
- `cursor_place` (function) `kernel/vga_cursor.c:106` `void cursor_place(int mx, int my)` -- Docstring: Paint the pointer at mx/my unconditionally: save the * background, draw the sprite, record the position.
- `cursor_move` (function) `kernel/vga_cursor.c:116` `void cursor_move(int mx, int my)` -- Docstring: Desktop-tick pointer update: repaint only when the position * moved since the last paint, otherwise keep...
- `cursor_erase` (function) `kernel/vga_cursor.c:133` `void cursor_erase(void)` -- Docstring: Restore the saved background when the pointer is up, then mark it hidden.
- `cursor_on_screen` (function) `kernel/vga_cursor.c:140` `int cursor_on_screen(int *x, int *y)` -- Docstring: Restore the saved background when the pointer is up, then mark it hidden.
- `cursor_invalidate` (function) `kernel/vga_cursor.c:148` `void cursor_invalidate(void)` -- Docstring: Mark the pointer hidden without touching the framebuffer. * Used after any repaint that may have covered...
- `cursor_note_repaint` (function) `kernel/vga_cursor.c:154` `void cursor_note_repaint(int x0, int y0, int w, int h)` -- Docstring: Invalidate the pointer when it overlaps a repainted screen * rectangle, so the next move re-saves a fresh...


Next: [API_p12.md](API_p12.md)

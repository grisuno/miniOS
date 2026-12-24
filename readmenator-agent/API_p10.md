# API (page 10 of 25)
Previous: [API_p9.md](API_p9.md)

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
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/hal_io.h`, `headers/arch/x86/msr.h`, `headers/batch.h`, `headers/block.h`, `headers/driver.h`, `headers/drivers/kbd.h`, `headers/futex.h`, `headers/ide.h`, `headers/ktime.h`, `headers/lz4_kernel.h`, `headers/minifs.h`, `headers/net.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/perm.h`, `headers/proc_sec.h`, `headers/pty.h`, `headers/randmix.h`, `headers/rcu.h`, `headers/rtc.h`, `headers/sanitize.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/shell.h`, `headers/spawn.h`, `headers/sync.h`, `headers/syscalls_desktop.h`, `headers/syscalls_proc.h`, `headers/tlb.h`, `headers/tty.h`, `headers/vga_fb.h`, `headers/zip.h`
- `kfd_view_current` (function) `kernel/syscalls.c:66` `static kfd_view_t *kfd_view_current(void)` -- Docstring: View owning the caller's fds: its own on isolated procs * and threads, the root on pid 0 and any pid...
- `kfd_view_root` (function) `kernel/syscalls.c:76` `kfd_view_t *kfd_view_root(void)` -- Docstring: Static root view (shell pid 0, pids without their own): * entries are the historical shared table, never...
- `kfd_get` (function) `kernel/syscalls.c:95` `KFILE *kfd_get(int fd)`
- `kfd_put` (function) `kernel/syscalls.c:108` `void kfd_put(KFILE *f)`
- `kfd_view_count` (function) `kernel/syscalls.c:120` `static int kfd_view_count(kfd_view_t *v)` -- } void kfd_put(KFILE *f) { irqflags_t flags; int drop = 0; if (!f) return; spin_lock_irqsave(&fd_lock, &flags)...
- `untouched` (function) `kernel/syscalls.c:144` `* child untouched (caller refuses fail-closed). */
int kfd_view_copy(proc_t *child, proc_t *parent)`
- `NULL` (function) `kernel/syscalls.c:171` `* on NULL (already released or never owned). */
void kfd_view_release(proc_t *p)`
- `kfd_view_cloexec` (function) `kernel/syscalls.c:202` `void kfd_view_cloexec(void)` -- Docstring: Close every CLOEXEC fd in the caller's own view (execve: the image is replaced, marked descriptors must...
- `by` (function) `kernel/syscalls.c:230` `* is indexed by (syscall_number - 200). New syscalls are added by: * 1. Adding a MINIOS_SYS_* constant to...`
- `wall_us_now` (function) `kernel/syscalls.c:261` `unsigned long wall_us_now(void)` -- wall_us_now: RTC-anchored wall clock in microseconds (Phase 0.2/0.3).
- `sys_minios_tls_retired` (function) `kernel/syscalls.c:271` `static long sys_minios_tls_retired(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_time` (function) `kernel/syscalls.c:284` `static long sys_linux_time(long a1, long a2, long a3, long a4, long a5, long a6)` -- time (201): the retired kernel-TLS handshake number now serves Linux time(2), exactly as 202 serves futex (ADR-0014...
- `sys_linux_futex` (function) `kernel/syscalls.c:293` `static long sys_linux_futex(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_init` (function) `kernel/syscalls.c:342` `static long sys_minios_pcspk_init(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_tone` (function) `kernel/syscalls.c:346` `static long sys_minios_pcspk_tone(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_spawn` (function) `kernel/syscalls.c:350` `static long sys_minios_spawn(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_lz4_compress` (function) `kernel/syscalls.c:361` `static long sys_minios_lz4_compress(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_lz4_decompress` (function) `kernel/syscalls.c:374` `static long sys_minios_lz4_decompress(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sb16_audio_device` (function) `kernel/syscalls.c:389` `static device_t *sb16_audio_device(void)` -- (void)a5; (void)a6; char *src = (char *)a1; char *dst = (char *)a3; int src_len = (int)a2; int dst_cap = (int)a4; if...
- `sys_minios_sb16_open` (function) `kernel/syscalls.c:395` `static long sys_minios_sb16_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_submit` (function) `kernel/syscalls.c:407` `static long sys_minios_sb16_submit(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_pump` (function) `kernel/syscalls.c:418` `static long sys_minios_sb16_pump(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_open` (function) `kernel/syscalls.c:422` `static long sys_minios_sb16_stream_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_close` (function) `kernel/syscalls.c:426` `static long sys_minios_sb16_stream_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_submit` (function) `kernel/syscalls.c:430` `static long sys_minios_sb16_stream_submit(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcm2_open` (function) `kernel/syscalls.c:443` `static long sys_minios_pcm2_open(long a1, long a2, long a3, long a4, long a5, long a6)` -- Low-latency PCM path (pcm2, syscalls 246-248): OPEN takes flags, WRITE returns bytes taken (blocking unless...
- `sys_minios_pcm2_write` (function) `kernel/syscalls.c:448` `static long sys_minios_pcm2_write(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcm2_close` (function) `kernel/syscalls.c:456` `static long sys_minios_pcm2_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_sb16_stream_vol` (function) `kernel/syscalls.c:461` `static long sys_minios_sb16_stream_vol(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_futex_wait` (function) `kernel/syscalls.c:474` `static long sys_minios_futex_wait(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_futex_wake` (function) `kernel/syscalls.c:480` `static long sys_minios_futex_wake(long a1, long a2, long a3, long a4, long a5, long a6)`
- `batch_kdispatch` (function) `kernel/syscalls.c:489` `static long batch_kdispatch(uint32_t opcode)`
- `sys_minios_submit_batch` (function) `kernel/syscalls.c:501` `static long sys_minios_submit_batch(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_rlimit` (function) `kernel/syscalls.c:524` `static long sys_minios_rlimit(long a1, long a2, long a3, long a4, long a5, long a6)` -- RLIMIT/cgroups-lite (240): a1 = op (SET/GET), a2 = resource (AS/CPU/NOFILE), a3 = value for SET.
- `sys_linux_getdents64` (function) `kernel/syscalls.c:566` `static long sys_linux_getdents64(long a1, long a2, long a3, long a4, long a5, long a6)` -- Docstring: unified directory listing for the ring-3 file browser.  a1 = path, a2 = user buffer, a3 = buffer capacity.
- `syscall_trace_enabled` (function) `kernel/syscalls.c:670` `long syscall_trace_enabled(void)`
- `syscall_trace_set` (function) `kernel/syscalls.c:671` `void syscall_trace_set(int on)`
- `syscall_trace_verbose_enabled` (function) `kernel/syscalls.c:672` `long syscall_trace_verbose_enabled(void)`
- `syscall_trace_verbose_set` (function) `kernel/syscalls.c:673` `void syscall_trace_verbose_set(int on)`
- `syscall_trace_shown` (function) `kernel/syscalls.c:674` `unsigned long syscall_trace_shown(void)`
- `unchanged` (function) `kernel/syscalls.c:689` `* unchanged (same code, same order of checks). Numbers >= 200 that * overlap real Linux ABIs stay in the switch as...`
- `sys_linux_read` (function) `kernel/syscalls.c:698` `static long sys_linux_read(long a1, long a2, long a3, long a4, long a5, long a6)`
- `EAGAIN` (function) `kernel/syscalls.c:715` `* writer open is EAGAIN (-11, retry);`
- `EOF` (function) `kernel/syscalls.c:716` `* is EOF (0). */ KFILE *o = kfd_get(0);`
- `console_user_write` (function) `kernel/syscalls.c:751` `static void console_user_write(const char *buf, long cnt)` -- Docstring: Print cnt validated user bytes.
- `fd_write` (function) `kernel/syscalls.c:770` `static long fd_write(long fd, const char *buf, long cnt)` -- Write cnt validated user bytes to fd: a dup2/pipe override on fd 1/2 (pipeline stage stdout) is served instead of...
- `sys_linux_write` (function) `kernel/syscalls.c:797` `static long sys_linux_write(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_writev` (function) `kernel/syscalls.c:804` `static long sys_linux_writev(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_install` (function) `kernel/syscalls.c:849` `static long kfd_install(KFILE *f, int cloexec)` -- Install an open description as the lowest free fd (>= 3), honouring * close-on-exec; shared by do_open_path's file...
- `do_open_kpath` (function) `kernel/syscalls.c:872` `static long do_open_kpath(const char *path, long flags)` -- Trusted core: `path` is already a kernel string (syscall argument that * passed SANITIZE_STR, or an *at(2) join...
- `do_open_path` (function) `kernel/syscalls.c:903` `static long do_open_path(const char *path, long flags)`
- `sys_linux_open` (function) `kernel/syscalls.c:908` `static long sys_linux_open(long a1, long a2, long a3, long a4, long a5, long a6)`
- `cwd` (function) `kernel/syscalls.c:917` `* ENAMETOOLONG instead of silently resolving against the cwd (the bug
 * that broke shutil.rmtree...`
- `kfd_claim_from` (function) `kernel/syscalls.c:979` `static long kfd_claim_from(KFILE *f, long minfd, int cloexec)` -- Claim the lowest free fd slot >= minfd for an already-opened KFILE (pipes, dup, eventfd), arming close-on-exec when...
- `kfd_claim` (function) `kernel/syscalls.c:1004` `static long kfd_claim(KFILE *f)`
- `sys_linux_pipe2` (function) `kernel/syscalls.c:1028` `static long sys_linux_pipe2(long a1, long a2, long a3, long a4, long a5, long a6)` -- pipe2 (293): O_CLOEXEC arms close-on-exec on both ends, O_NONBLOCK makes * both descriptions non-blocking; O_DIRECT...
- `sys_linux_pipe` (function) `kernel/syscalls.c:1056` `static long sys_linux_pipe(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_cloexec_get` (function) `kernel/syscalls.c:1062` `static int kfd_cloexec_get(long fd)` -- kfclose(w); return wfd; } ufd[0] = (int)rfd; ufd[1] = (int)wfd; return 0; } static long sys_linux_pipe(long a1, long...
- `kfd_cloexec_set` (function) `kernel/syscalls.c:1072` `static void kfd_cloexec_set(long fd, int on)`
- `kfile_status_flags` (function) `kernel/syscalls.c:1083` `static long kfile_status_flags(KFILE *f)` -- Linux open-file status flags of a description: access mode from its * kind plus O_APPEND and O_NONBLOCK.
- `sys_linux_dup3` (function) `kernel/syscalls.c:1134` `static long sys_linux_dup3(long a1, long a2, long a3, long a4, long a5, long a6)` -- break; case LINUX_F_SETFL: if (f) f->nonblock = (a3 & LINUX_O_NONBLOCK) ?
- `sys_linux_close_range` (function) `kernel/syscalls.c:1144` `static long sys_linux_close_range(long a1, long a2, long a3, long a4, long a5, long a6)` -- return r; } /* dup3 (292): dup2 with O_CLOEXEC as the only flag; old == new is EINVAL. static long...
- `sys_linux_eventfd2` (function) `kernel/syscalls.c:1170` `static long sys_linux_eventfd2(long a1, long a2, long a3, long a4, long a5, long a6)` -- if (v->f[fd]) v->cloexec |= (1u << (unsigned)fd); spin_unlock_irqrestore(&fd_lock, flags_irq); return 0; } for (fd =...
- `sys_linux_eventfd` (function) `kernel/syscalls.c:1183` `static long sys_linux_eventfd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `kfd_poll_revents` (function) `kernel/syscalls.c:1191` `int kfd_poll_revents(int fd)` -- Docstring: poll(2) readiness of a non-socket descriptor (pipes, eventfds, files, console), masked by nothing: the...
- `sys_linux_dup` (function) `kernel/syscalls.c:1205` `static long sys_linux_dup(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_dup2` (function) `kernel/syscalls.c:1220` `static long sys_linux_dup2(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_close` (function) `kernel/syscalls.c:1254` `static long sys_linux_close(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_lseek` (function) `kernel/syscalls.c:1277` `static long sys_linux_lseek(long a1, long a2, long a3, long a4, long a5, long a6)`
- `mm_ensure_cur` (function) `kernel/syscalls.c:1295` `static int mm_ensure_cur(unsigned long start, unsigned long end)` -- Back isolated user windows (mrun/proc_spawn_elf): their page tables start with only segments + stack mapped, so...
- `sys_linux_brk` (function) `kernel/syscalls.c:1304` `static long sys_linux_brk(long a1, long a2, long a3, long a4, long a5, long a6)`
- `mmap_tag_file` (function) `kernel/syscalls.c:1345` `static int mmap_tag_file(unsigned long base, int ino, unsigned long off)` -- Docstring: Tag a freshly carved live node as file-backed.
- `mmap_range_free` (function) `kernel/syscalls.c:1360` `static int mmap_range_free(unsigned long base, unsigned long len)` -- Invariant guard for every range mmap hands out: it must not overlap a live mapping or reach below the brk heap.
- `sys_linux_mmap` (function) `kernel/syscalls.c:1369` `static long sys_linux_mmap(long a1, long a2, long a3, long a4, long a5, long a6)`
- `vma_live_first_overlap` (function) `kernel/syscalls.c:1467` `static vma_node_t *vma_live_first_overlap(unsigned long base, unsigned long end)` -- Lowest live mapping overlapping [base, end), or VMA_NIL.
- `vma_live_remainder` (function) `kernel/syscalls.c:1484` `static int vma_live_remainder(unsigned long base, unsigned long len,
        int file, int ino, u...` -- int sp = 0; vma_node_t *x = vma_live_root; while (x != VMA_NIL || sp > 0) { while (x != VMA_NIL) { if (sp < 64)...
- `split` (function) `kernel/syscalls.c:1498` `* hold a split (the mapping is restored untouched). */
static long sys_linux_munmap(long a1, long...`
- `mprotect_pte` (function) `kernel/syscalls.c:1548` `static volatile unsigned long *mprotect_pte(unsigned long cr3,
        unsigned long va)` -- Docstring: Locate the PTE for a user address in the caller's live tables (syscall entry keeps the caller CR3 loaded...
- `first` (function) `kernel/syscalls.c:1572` `* passes under mm_lock: validate every page first (present, user,
 * private), then apply, so a h...`
- `vma_free_cover` (function) `kernel/syscalls.c:1653` `static vma_node_t *vma_free_cover(unsigned long base, unsigned long len)` -- Free-tree node covering [base, base+len) entirely, or VMA_NIL.
- `vma_live_overlap` (function) `kernel/syscalls.c:1672` `static int vma_live_overlap(unsigned long base, unsigned long len)` -- while (x != VMA_NIL || sp > 0) { while (x != VMA_NIL) { if (sp < 64) stack[sp++] = x; x = x->left; } x =...
- `node` (function) `kernel/syscalls.c:1694` `* mapping is one exact live VMA node (what mmap inserts);`
- `sys_linux_mremap` (function) `kernel/syscalls.c:1699` `static long sys_linux_mremap(long a1, long a2, long a3, long a4, long a5, long a6)` -- Linux mremap(25): resize or move one mmap region. glibc's realloc calls it when growing large mmap'd chunks (the...
- `kfile_readable_bytes` (function) `kernel/syscalls.c:1985` `static int kfile_readable_bytes(KFILE *f)` -- #define LINUX_FIONBIO    0x5421 #define LINUX_FIONCLEX   0x5450 #define LINUX_FIOCLEX    0x5451 #define...
- `FIONREAD` (function) `kernel/syscalls.c:2002` `* descriptor answers FIONREAD (bytes readable now), FIONBIO (O_NONBLOCK),
 * FIOCLEX/FIONCLEX (FD...`
- `access_kpath` (function) `kernel/syscalls.c:2057` `static long access_kpath(const char *path, long want)` -- access (21): existence for F_OK, real-id permission otherwise (docs/spec/users.md).
- `sys_linux_access` (function) `kernel/syscalls.c:2084` `static long sys_linux_access(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_faccessat` (function) `kernel/syscalls.c:2090` `static long sys_linux_faccessat(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_socket` (function) `kernel/syscalls.c:2099` `static long sys_linux_socket(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_socketpair` (function) `kernel/syscalls.c:2104` `static long sys_linux_socketpair(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_connect` (function) `kernel/syscalls.c:2110` `static long sys_linux_connect(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_bind` (function) `kernel/syscalls.c:2116` `static long sys_linux_bind(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_listen` (function) `kernel/syscalls.c:2122` `static long sys_linux_listen(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_accept` (function) `kernel/syscalls.c:2127` `static long sys_linux_accept(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendto` (function) `kernel/syscalls.c:2133` `static long sys_linux_sendto(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_recvfrom` (function) `kernel/syscalls.c:2138` `static long sys_linux_recvfrom(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_shutdown` (function) `kernel/syscalls.c:2143` `static long sys_linux_shutdown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_prlimit64` (function) `kernel/syscalls.c:2178` `static long sys_linux_prlimit64(long a1, long a2, long a3, long a4, long a5, long a6)` -- prlimit64(pid, resource, new, old): pid 0 or a live pid.
- `sys_linux_sched_getaffinity` (function) `kernel/syscalls.c:2211` `static long sys_linux_sched_getaffinity(long a1, long a2, long a3, long a4, long a5, long a6)` -- sched_getaffinity(pid, size, mask): every task may run on every CPU, so the mask has the low cpu_count bits set; the...
- `linux_timespec_us` (function) `kernel/syscalls.c:2233` `static long linux_timespec_us(long ts)` -- Microseconds of a user timespec, or -EINVAL when it is malformed * (negative, or tv_nsec outside [0, 1e9)); huge...
- `linux_sleep_until` (function) `kernel/syscalls.c:2245` `static int linux_sleep_until(unsigned long (*now)(void), unsigned long deadline_us)` -- Wait, yielding, until the clock read by now() reaches deadline_us.
- `sys_linux_nanosleep` (function) `kernel/syscalls.c:2266` `static long sys_linux_nanosleep(long a1, long a2, long a3, long a4, long a5, long a6)` -- nanosleep(35): sleep the relative interval at *req on the monotonic * clock; -EINVAL for a malformed interval...
- `clock` (function) `kernel/syscalls.c:2277` `* clock (the monotonic TSC clock times it, as Linux does: glibc sends * every nanosleep here as a relative...`
- `clock_gettime` (function) `kernel/syscalls.c:2281` `* clock_gettime(1) reads. */
static long sys_linux_clock_nanosleep(long a1, long a2, long a3, lon...`
- `long` (function) `kernel/syscalls.c:2283` `unsigned long (*now)(void);`
- `sys_linux_setsockopt` (function) `kernel/syscalls.c:2301` `static long sys_linux_setsockopt(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getsockopt` (function) `kernel/syscalls.c:2308` `static long sys_linux_getsockopt(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getsockname` (function) `kernel/syscalls.c:2315` `static long sys_linux_getsockname(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getpeername` (function) `kernel/syscalls.c:2321` `static long sys_linux_getpeername(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendmsg` (function) `kernel/syscalls.c:2327` `static long sys_linux_sendmsg(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_sendmmsg` (function) `kernel/syscalls.c:2333` `static long sys_linux_sendmmsg(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_poll` (function) `kernel/syscalls.c:2341` `static long sys_linux_poll(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_select` (function) `kernel/syscalls.c:2348` `static long sys_linux_select(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_pselect6` (function) `kernel/syscalls.c:2353` `static long sys_linux_pselect6(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_flock` (function) `kernel/syscalls.c:2358` `static long sys_linux_flock(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_fsync` (function) `kernel/syscalls.c:2367` `static long sys_linux_fsync(long a1, long a2, long a3, long a4, long a5, long a6)` -- fsync/fdatasync: the ramdisk is memory (always durable) and MiniFS persists through kfclose/minifs_sync, so there is...
- `sys_linux_fdatasync` (function) `kernel/syscalls.c:2372` `static long sys_linux_fdatasync(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getcwd` (function) `kernel/syscalls.c:2377` `static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `unlink_kpath` (function) `kernel/syscalls.c:2390` `static long unlink_kpath(const char *path)` -- static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6) { (void)a3; (void)a4; (void)a5...
- `sys_linux_unlink` (function) `kernel/syscalls.c:2406` `static long sys_linux_unlink(long a1, long a2, long a3, long a4, long a5, long a6)`
- `readlink_path` (function) `kernel/syscalls.c:2430` `static long readlink_path(const char *path, char *buf, long bufsz)` -- readlink of /proc/self/exe answers the caller's image path (absolute, no NUL, truncated to the buffer like Linux)...
- `sys_linux_readlink` (function) `kernel/syscalls.c:2446` `static long sys_linux_readlink(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_prctl` (function) `kernel/syscalls.c:2452` `static long sys_linux_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` -- if (!exe[0]) return -2; len = (long)kstrlen(exe) + 1; if (len > bufsz) len = bufsz; buf[0] = '/'; for (i = 1; i <...
- `sys_linux_rename` (function) `kernel/syscalls.c:2461` `static long sys_linux_rename(long a1, long a2, long a3, long a4, long a5, long a6)` -- rename(82): same-filesystem file move through fs_rename (ramdisk in-place, MiniFS entry move).
- `sys_linux_fstat` (function) `kernel/syscalls.c:2475` `static long sys_linux_fstat(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_gettimeofday` (function) `kernel/syscalls.c:2515` `static long sys_linux_gettimeofday(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_arch_prctl` (function) `kernel/syscalls.c:2538` `static long sys_linux_arch_prctl(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_uname` (function) `kernel/syscalls.c:2550` `static long sys_linux_uname(long a1, long a2, long a3, long a4, long a5, long a6)`
- `cred_syscall` (function) `kernel/syscalls.c:2574` `static long cred_syscall(cred_op_t op, long a1, long a2, long a3)` -- Credentials (docs/spec/users.md): get* report the caller's ids, set* go through the locked thread-group transition...
- `sys_linux_getuid` (function) `kernel/syscalls.c:2582` `static long sys_linux_getuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getgid` (function) `kernel/syscalls.c:2587` `static long sys_linux_getgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_geteuid` (function) `kernel/syscalls.c:2592` `static long sys_linux_geteuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getegid` (function) `kernel/syscalls.c:2597` `static long sys_linux_getegid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setuid` (function) `kernel/syscalls.c:2602` `static long sys_linux_setuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setgid` (function) `kernel/syscalls.c:2607` `static long sys_linux_setgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setreuid` (function) `kernel/syscalls.c:2612` `static long sys_linux_setreuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setregid` (function) `kernel/syscalls.c:2617` `static long sys_linux_setregid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setresuid` (function) `kernel/syscalls.c:2622` `static long sys_linux_setresuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setresgid` (function) `kernel/syscalls.c:2627` `static long sys_linux_setresgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getgroups` (function) `kernel/syscalls.c:2632` `static long sys_linux_getgroups(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setgroups` (function) `kernel/syscalls.c:2648` `static long sys_linux_setgroups(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getresuid` (function) `kernel/syscalls.c:2662` `static long sys_linux_getresuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_getresgid` (function) `kernel/syscalls.c:2675` `static long sys_linux_getresgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setfsuid` (function) `kernel/syscalls.c:2688` `static long sys_linux_setfsuid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_setfsgid` (function) `kernel/syscalls.c:2693` `static long sys_linux_setfsgid(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_madvise` (function) `kernel/syscalls.c:2700` `static long sys_linux_madvise(long a1, long a2, long a3, long a4, long a5, long a6)` -- madvise (28): advice only; glibc frees thread stacks with it and * ignores the result, MiniOS keeps the pages, so 0...
- `sys_linux_mkdir` (function) `kernel/syscalls.c:2708` `static long sys_linux_mkdir(long a1, long a2, long a3, long a4, long a5, long a6)` -- mkdir (83): a MiniFS directory.
- `rmdir_kpath` (function) `kernel/syscalls.c:2744` `static long rmdir_kpath(const char *path)` -- rmdir (84): remove one empty MiniFS directory (the ramdisk carries no directories of its own; its prefixes come from...
- `sys_linux_rmdir` (function) `kernel/syscalls.c:2765` `static long sys_linux_rmdir(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_umask` (function) `kernel/syscalls.c:2775` `static long sys_linux_umask(long a1, long a2, long a3, long a4, long a5, long a6)` -- umask (95): per-process creation mask, inherited by fork/clone/exec and applied by MiniFS when it creates a file or...
- `fs_meta_kpath` (function) `kernel/syscalls.c:2786` `static long fs_meta_kpath(const char *path, int op, unsigned int a, unsigned int b)` -- chmod (90) and chown (92): real on MiniFS (owner or root, docs/spec/ users.md), a silent no-op on the read-only...
- `sys_linux_chmod` (function) `kernel/syscalls.c:2804` `static long sys_linux_chmod(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_chown` (function) `kernel/syscalls.c:2811` `static long sys_linux_chown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `fd_meta` (function) `kernel/syscalls.c:2822` `static long fd_meta(long fd, int op, unsigned int a, unsigned int b)` -- fchmod (91), fchown (93) and lchown (94, no symlink distinction here): fd-based metadata changes reach the MiniFS...
- `sys_linux_fchmod` (function) `kernel/syscalls.c:2839` `static long sys_linux_fchmod(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_linux_fchown` (function) `kernel/syscalls.c:2844` `static long sys_linux_fchown(long a1, long a2, long a3, long a4, long a5, long a6)`
- `trace_is_noisy` (function) `kernel/syscalls.c:2948` `static int trace_is_noisy(long n)`
- `syscall_name` (function) `kernel/syscalls.c:2977` `const char *syscall_name(long n)` -- define SC_EXTRA_COUNT (sizeof(sc_extra_names) / sizeof(sc_extra_names[0]))
- `trace_hint_print` (function) `kernel/syscalls.c:3018` `static void trace_hint_print(long n, int kind, const char *path,
                             lon...`
- `sc_record` (function) `kernel/syscalls.c:3042` `static void sc_record(long n, long a1, long a2, long a3, long ret)`
- `sc_hex` (function) `kernel/syscalls.c:3062` `static void sc_hex(unsigned long v)`
- `sc_record_dump` (function) `kernel/syscalls.c:3072` `void sc_record_dump(int pid)` -- e->a3 = a3; e->ret = ret; } static void sc_hex(unsigned long v) { static const char digits[] = "0123456789abcdef"...
- `ksyscall` (function) `kernel/syscalls.c:3090` `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
- `user_range_ok` (function) `kernel/syscalls.c:3133` `int user_range_ok(unsigned long p, unsigned long len)`
- `Discipline` (function) `kernel/syscalls.c:3146` `* * Discipline (audit 2026-09, kept as comment, not a deprecation: both * primitives are legitimate): user_range_ok...`
- `products` (function) `kernel/syscalls.c:3150` `* products (writev cnt*sizeof, poll a2*8, spawn (argc+1)*sizeof) are
 * pre-bounded against (END-...`
- `ksyscall_dispatch` (function) `kernel/syscalls.c:3163` `static long ksyscall_dispatch(long n, long a1, long a2, long a3, long a4, long a5, long a6)`
- `readlink` (function) `kernel/syscalls.c:3312` `* readlink (89). */ return readlink_path((const char *)a2, (char *)a3, a4);`
- `proc_spawn_elf` (function) `kernel/syscalls.c:3438` `* proc_spawn_elf (the same path mrun uses) and the caller blocks in * do_waitpid, so the parent address space is...`
- `k_syscall_spawn` (function) `kernel/syscalls.c:3447` `static int k_syscall_spawn(const char *path, const char *redirect,
                             i...`

## kernel/syscalls_desktop.c
Depends on: `headers/arch/hal_io.h`, `headers/drivers/kbd.h`, `headers/kernel/console_in.h`, `headers/ktime.h`, `headers/minifs.h`, `headers/net.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/sync.h`, `headers/syscalls_desktop.h`, `headers/vga_fb.h`
- `sys_minios_time` (function) `kernel/syscalls_desktop.c:34` `long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_kbd` (function) `kernel/syscalls_desktop.c:39` `long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_palette` (function) `kernel/syscalls_desktop.c:60` `long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_kbd_raw` (function) `kernel/syscalls_desktop.c:73` `long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_vga_mode` (function) `kernel/syscalls_desktop.c:80` `long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_doom_frame` (function) `kernel/syscalls_desktop.c:88` `long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_gfx_zoom` (function) `kernel/syscalls_desktop.c:100` `long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6)` -- Graphics window scale request (a1): 0 native, 1 2x nearest-neighbour zoom for the 320x200 game window, 2 true...
- `sys_minios_fb_info` (function) `kernel/syscalls_desktop.c:110` `long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6)`
- `boot` (function) `kernel/syscalls_desktop.c:140` `* boot (minfo_sleep_init from sched_init);`
- `minfo_sleep_init` (function) `kernel/syscalls_desktop.c:147` `void minfo_sleep_init(int tick_ok)`
- `minfo_tick_wake` (function) `kernel/syscalls_desktop.c:152` `void minfo_tick_wake(void *ctx)`
- `view` (function) `kernel/syscalls_desktop.c:163` `* view (same as the `clear` builtin). Anything else is -EINVAL. Each
 * out-word is range-checked...`
- `sys_minios_mouse` (function) `kernel/syscalls_desktop.c:255` `long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_nk_frame` (function) `kernel/syscalls_desktop.c:280` `long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_gfx_title` (function) `kernel/syscalls_desktop.c:293` `long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6)`
- `DOOM_FRAME` (function) `kernel/syscalls_desktop.c:313` `* DOOM_FRAME (211) and NK_FRAME (220) stay as compat aliases. */
long sys_minios_gfx_present(long...`
- `sys_minios_dir_list` (function) `kernel/syscalls_desktop.c:358` `long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_clip_set` (function) `kernel/syscalls_desktop.c:474` `long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6)` -- Shared text clipboard (syscalls 249-250): SET copies len bytes in (refused past 4096, never truncated), GET copies...
- `sys_minios_clip_get` (function) `kernel/syscalls_desktop.c:485` `long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_setting` (function) `kernel/syscalls_desktop.c:505` `long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6)` -- Docstring: System settings (340). a1 = MINIOS_SETTING_ROW: a2 row, a3 buffer of a4 bytes, returns the row's length...
- `sys_minios_dns` (function) `kernel/syscalls_desktop.c:534` `long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_getc_raw` (function) `kernel/syscalls_desktop.c:545` `long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6)` -- Raw keystroke read for fullscreen ring-3 programs (vedit): one byte from the serial + PS/2 multiplexer with no line...
- `sys_minios_rtc` (function) `kernel/syscalls_desktop.c:556` `long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6)`
- `sys_minios_pcspk_vol` (function) `kernel/syscalls_desktop.c:570` `long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6)`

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


Next: [API_p11.md](API_p11.md)

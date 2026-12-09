# Symbols (page 11 of 29)
Previous: [SYMBOLS_p10.md](SYMBOLS_p10.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `wake_up` | function | `kernel/sync.c:56` | `int wake_up(wait_queue_t *q)` |
| `wake_up_all` | function | `kernel/sync.c:72` | `int wake_up_all(wait_queue_t *q)` |
| `wq_init` | function | `kernel/sync.c:29` | `void wq_init(wait_queue_t *q)` |
| `DOOM_FRAME` | function | `kernel/syscalls.c:831` | `* DOOM_FRAME (211) and NK_FRAME (220) stay as compat aliases. */ static long sys_minios_gfx_prese...` |
| `Discipline` | function | `kernel/syscalls.c:3873` | `* * Discipline (audit 2026-09, kept as comment, not a deprecation: both * primitives are legitimate): user_range_ok...` |
| `EAGAIN` | function | `kernel/syscalls.c:1313` | `* writer open is EAGAIN (-11, retry);` |
| `EOF` | function | `kernel/syscalls.c:1314` | `* is EOF (0). */ KFILE *o = kfd_get(0);` |
| `FD_STD_COUNT` | macro | `kernel/syscalls.c:1544` | `#define FD_STD_COUNT` |
| `FIONREAD` | function | `kernel/syscalls.c:2651` | `* descriptor answers FIONREAD (bytes readable now), FIONBIO (O_NONBLOCK),  * FIOCLEX/FIONCLEX (FD...` |
| `GETDENTS64_ALIGN` | macro | `kernel/syscalls.c:952` | `#define GETDENTS64_ALIGN` |
| `GETDENTS64_NAME_OFF` | macro | `kernel/syscalls.c:951` | `#define GETDENTS64_NAME_OFF` |
| `KFD_MAX` | macro | `kernel/syscalls.c:54` | `#define KFD_MAX` |
| `LINUX_AT_FDCWD` | macro | `kernel/syscalls.c:1489` | `#define LINUX_AT_FDCWD` |
| `LINUX_CLOCK_BOOTTIME` | macro | `kernel/syscalls.c:2862` | `#define LINUX_CLOCK_BOOTTIME` |
| `LINUX_CLOCK_MONOTONIC` | macro | `kernel/syscalls.c:2861` | `#define LINUX_CLOCK_MONOTONIC` |
| `LINUX_CLOCK_REALTIME` | macro | `kernel/syscalls.c:2860` | `#define LINUX_CLOCK_REALTIME` |
| `LINUX_CLOSE_RANGE_CLOEXEC` | macro | `kernel/syscalls.c:1539` | `#define LINUX_CLOSE_RANGE_CLOEXEC` |
| `LINUX_CLOSE_RANGE_UNSHARE` | macro | `kernel/syscalls.c:1538` | `#define LINUX_CLOSE_RANGE_UNSHARE` |
| `LINUX_CPUMASK_BYTES` | macro | `kernel/syscalls.c:2795` | `#define LINUX_CPUMASK_BYTES` |
| `LINUX_DT_DIR` | macro | `kernel/syscalls.c:949` | `#define LINUX_DT_DIR` |
| `LINUX_DT_REG` | macro | `kernel/syscalls.c:950` | `#define LINUX_DT_REG` |
| `LINUX_EFD_CLOEXEC` | macro | `kernel/syscalls.c:1542` | `#define LINUX_EFD_CLOEXEC` |
| `LINUX_EFD_NONBLOCK` | macro | `kernel/syscalls.c:1541` | `#define LINUX_EFD_NONBLOCK` |
| `LINUX_EFD_SEMAPHORE` | macro | `kernel/syscalls.c:1540` | `#define LINUX_EFD_SEMAPHORE` |
| `LINUX_ENOTTY` | macro | `kernel/syscalls.c:2628` | `#define LINUX_ENOTTY` |
| `LINUX_EVENTFD_WORD` | macro | `kernel/syscalls.c:1543` | `#define LINUX_EVENTFD_WORD` |
| `LINUX_FD_CLOEXEC` | macro | `kernel/syscalls.c:1531` | `#define LINUX_FD_CLOEXEC` |
| `LINUX_FIOCLEX` | macro | `kernel/syscalls.c:2626` | `#define LINUX_FIOCLEX` |
| `LINUX_FIONBIO` | macro | `kernel/syscalls.c:2624` | `#define LINUX_FIONBIO` |
| `LINUX_FIONCLEX` | macro | `kernel/syscalls.c:2625` | `#define LINUX_FIONCLEX` |
| `LINUX_FIONREAD` | macro | `kernel/syscalls.c:2623` | `#define LINUX_FIONREAD` |
| `LINUX_F_DUPFD` | macro | `kernel/syscalls.c:1532` | `#define LINUX_F_DUPFD` |
| `LINUX_F_DUPFD_CLOEXEC` | macro | `kernel/syscalls.c:1537` | `#define LINUX_F_DUPFD_CLOEXEC` |
| `LINUX_F_GETFD` | macro | `kernel/syscalls.c:1533` | `#define LINUX_F_GETFD` |
| `LINUX_F_GETFL` | macro | `kernel/syscalls.c:1535` | `#define LINUX_F_GETFL` |
| `LINUX_F_SETFD` | macro | `kernel/syscalls.c:1534` | `#define LINUX_F_SETFD` |
| `LINUX_F_SETFL` | macro | `kernel/syscalls.c:1536` | `#define LINUX_F_SETFL` |
| `LINUX_IOCTL_INT` | macro | `kernel/syscalls.c:2632` | `#define LINUX_IOCTL_INT` |
| `LINUX_MAP_ANONYMOUS` | macro | `kernel/syscalls.c:1993` | `#define LINUX_MAP_ANONYMOUS` |
| `LINUX_MAP_FIXED` | macro | `kernel/syscalls.c:1992` | `#define LINUX_MAP_FIXED` |
| `LINUX_MAP_PRIVATE` | macro | `kernel/syscalls.c:1991` | `#define LINUX_MAP_PRIVATE` |
| `LINUX_MAP_SHARED` | macro | `kernel/syscalls.c:1990` | `#define LINUX_MAP_SHARED` |
| `LINUX_MREMAP_FIXED` | macro | `kernel/syscalls.c:2302` | `#define LINUX_MREMAP_FIXED` |
| `LINUX_MREMAP_MAYMOVE` | macro | `kernel/syscalls.c:2301` | `#define LINUX_MREMAP_MAYMOVE` |
| `LINUX_NS_PER_S` | macro | `kernel/syscalls.c:2866` | `#define LINUX_NS_PER_S` |
| `LINUX_NS_PER_US` | macro | `kernel/syscalls.c:2864` | `#define LINUX_NS_PER_US` |
| `LINUX_O_APPEND` | macro | `kernel/syscalls.c:1527` | `#define LINUX_O_APPEND` |
| `LINUX_O_CLOEXEC` | macro | `kernel/syscalls.c:1530` | `#define LINUX_O_CLOEXEC` |
| `LINUX_O_DIRECT` | macro | `kernel/syscalls.c:1529` | `#define LINUX_O_DIRECT` |
| `LINUX_O_NONBLOCK` | macro | `kernel/syscalls.c:1528` | `#define LINUX_O_NONBLOCK` |
| `LINUX_O_RDONLY` | macro | `kernel/syscalls.c:1524` | `#define LINUX_O_RDONLY` |
| `LINUX_O_RDWR` | macro | `kernel/syscalls.c:1526` | `#define LINUX_O_RDWR` |
| `LINUX_O_WRONLY` | macro | `kernel/syscalls.c:1525` | `#define LINUX_O_WRONLY` |
| `LINUX_RLIMIT_AS` | macro | `kernel/syscalls.c:2789` | `#define LINUX_RLIMIT_AS` |
| `LINUX_RLIMIT_CPU` | macro | `kernel/syscalls.c:2786` | `#define LINUX_RLIMIT_CPU` |
| `LINUX_RLIMIT_NLIMITS` | macro | `kernel/syscalls.c:2790` | `#define LINUX_RLIMIT_NLIMITS` |
| `LINUX_RLIMIT_NOFILE` | macro | `kernel/syscalls.c:2788` | `#define LINUX_RLIMIT_NOFILE` |
| `LINUX_RLIMIT_PAIR` | macro | `kernel/syscalls.c:2792` | `#define LINUX_RLIMIT_PAIR` |
| `LINUX_RLIMIT_STACK` | macro | `kernel/syscalls.c:2787` | `#define LINUX_RLIMIT_STACK` |
| `LINUX_RLIMIT_TICKS_PER_S` | macro | `kernel/syscalls.c:2794` | `#define LINUX_RLIMIT_TICKS_PER_S` |
| `LINUX_RLIM_INFINITY` | macro | `kernel/syscalls.c:2791` | `#define LINUX_RLIM_INFINITY` |
| `LINUX_SLEEP_MAX_S` | macro | `kernel/syscalls.c:2867` | `#define LINUX_SLEEP_MAX_S` |
| `LINUX_SYSCALL_COUNT` | macro | `kernel/syscalls.c:3579` | `#define LINUX_SYSCALL_COUNT` |
| `LINUX_TCGETS` | macro | `kernel/syscalls.c:2618` | `#define LINUX_TCGETS` |
| `LINUX_TCGETS2` | macro | `kernel/syscalls.c:2627` | `#define LINUX_TCGETS2` |
| `LINUX_TCSETS` | macro | `kernel/syscalls.c:2619` | `#define LINUX_TCSETS` |
| `LINUX_TCSETSF` | macro | `kernel/syscalls.c:2621` | `#define LINUX_TCSETSF` |
| `LINUX_TCSETSW` | macro | `kernel/syscalls.c:2620` | `#define LINUX_TCSETSW` |
| `LINUX_TERMIOS2_LEN` | macro | `kernel/syscalls.c:2631` | `#define LINUX_TERMIOS2_LEN` |
| `LINUX_TERMIOS_LEN` | macro | `kernel/syscalls.c:2630` | `#define LINUX_TERMIOS_LEN` |
| `LINUX_TIMER_ABSTIME` | macro | `kernel/syscalls.c:2863` | `#define LINUX_TIMER_ABSTIME` |
| `LINUX_TIOCGWINSZ` | macro | `kernel/syscalls.c:2622` | `#define LINUX_TIOCGWINSZ` |
| `LINUX_US_PER_S` | macro | `kernel/syscalls.c:2865` | `#define LINUX_US_PER_S` |
| `LINUX_WINSIZE_LEN` | macro | `kernel/syscalls.c:2629` | `#define LINUX_WINSIZE_LEN` |
| `MINIOS_SYSCALL_BASE` | macro | `kernel/syscalls.c:245` | `#define MINIOS_SYSCALL_BASE` |
| `MINIOS_SYSCALL_COUNT` | macro | `kernel/syscalls.c:246` | `#define MINIOS_SYSCALL_COUNT` |
| `NULL` | function | `kernel/syscalls.c:168` | `* on NULL (already released or never owned). */ void kfd_view_release(proc_t *p)` |
| `PROC_SELF_EXE` | macro | `kernel/syscalls.c:3155` | `#define PROC_SELF_EXE` |
| `SC_EXTRA_COUNT` | macro | `kernel/syscalls.c:3703` | `#define SC_EXTRA_COUNT` |
| `SC_RECORD_LEN` | macro | `kernel/syscalls.c:3764` | `#define SC_RECORD_LEN` |
| `SELECT_NFDS_MAX` | macro | `kernel/syscalls.c:2994` | `#define SELECT_NFDS_MAX` |
| `SELECT_TIMEOUT_MS_MAX` | macro | `kernel/syscalls.c:2999` | `#define SELECT_TIMEOUT_MS_MAX` |
| `SELECT_TIMESPEC_BYTES` | macro | `kernel/syscalls.c:2996` | `#define SELECT_TIMESPEC_BYTES` |
| `SELECT_TIMEVAL_BYTES` | macro | `kernel/syscalls.c:2995` | `#define SELECT_TIMEVAL_BYTES` |
| `SYSCALL_TRACE` | macro | `kernel/syscalls.c:1257` | `#define SYSCALL_TRACE` |
| `SYS_NOISY_GETC_RAW` | macro | `kernel/syscalls.c:1280` | `#define SYS_NOISY_GETC_RAW` |
| `SYS_NOISY_KBD` | macro | `kernel/syscalls.c:1278` | `#define SYS_NOISY_KBD` |
| `SYS_NOISY_MOUSE` | macro | `kernel/syscalls.c:1279` | `#define SYS_NOISY_MOUSE` |
| `SYS_NOISY_TIME` | macro | `kernel/syscalls.c:1277` | `#define SYS_NOISY_TIME` |
| `TRACE_HINT_NONE` | macro | `kernel/syscalls.c:3725` | `#define TRACE_HINT_NONE` |
| `TRACE_HINT_PATH` | macro | `kernel/syscalls.c:3726` | `#define TRACE_HINT_PATH` |
| `access_kpath` | function | `kernel/syscalls.c:2701` | `static long access_kpath(const char *path, long want)` |
| `batch_kdispatch` | function | `kernel/syscalls.c:816` | `static long batch_kdispatch(uint32_t opcode)` |
| `boot` | function | `kernel/syscalls.c:481` | `* boot (minfo_sleep_init from sched_init);` |
| `by` | function | `kernel/syscalls.c:227` | `* is indexed by (syscall_number - 200). New syscalls are added by: * 1. Adding a MINIOS_SYS_* constant to...` |
| `clock` | function | `kernel/syscalls.c:2915` | `* clock (the monotonic TSC clock times it, as Linux does: glibc sends * every nanosleep here as a relative...` |
| `clock_gettime` | function | `kernel/syscalls.c:2919` | `* clock_gettime(1) reads. */ static long sys_linux_clock_nanosleep(long a1, long a2, long a3, lon...` |
| `cred_syscall` | function | `kernel/syscalls.c:3304` | `static long cred_syscall(cred_op_t op, long a1, long a2, long a3)` |
| `cwd` | function | `kernel/syscalls.c:1487` | `* ENAMETOOLONG instead of silently resolving against the cwd (the bug  * that broke shutil.rmtree...` |
| `do_open_kpath` | function | `kernel/syscalls.c:1442` | `static long do_open_kpath(const char *path, long flags)` |
| `do_open_path` | function | `kernel/syscalls.c:1473` | `static long do_open_path(const char *path, long flags)` |
| `fd_meta` | function | `kernel/syscalls.c:3552` | `static long fd_meta(long fd, int op, unsigned int a, unsigned int b)` |
| `fd_write` | function | `kernel/syscalls.c:1343` | `static long fd_write(long fd, const char *buf, long cnt)` |
| `first` | function | `kernel/syscalls.c:2225` | `* passes under mm_lock: validate every page first (present, user,  * private), then apply, so a h...` |
| `fs_meta_kpath` | function | `kernel/syscalls.c:3516` | `static long fs_meta_kpath(const char *path, int op, unsigned int a, unsigned int b)` |
| `gfx_win_title` | variable | `kernel/syscalls.c:705` | `extern const char *gfx_win_title;` |
| `gfx_zoom_2x` | variable | `kernel/syscalls.c:424` | `extern int gfx_zoom_2x;` |
| `k_syscall_spawn` | function | `kernel/syscalls.c:4174` | `static int k_syscall_spawn(const char *path, const char *redirect,                              i...` |
| `kfd_claim` | function | `kernel/syscalls.c:1575` | `static long kfd_claim(KFILE *f)` |
| `kfd_claim_from` | function | `kernel/syscalls.c:1550` | `static long kfd_claim_from(KFILE *f, long minfd, int cloexec)` |
| `kfd_cloexec_get` | function | `kernel/syscalls.c:1633` | `static int kfd_cloexec_get(long fd)` |
| `kfd_cloexec_set` | function | `kernel/syscalls.c:1643` | `static void kfd_cloexec_set(long fd, int on)` |
| `kfd_get` | function | `kernel/syscalls.c:92` | `KFILE *kfd_get(int fd)` |
| `kfd_install` | function | `kernel/syscalls.c:1419` | `static long kfd_install(KFILE *f, int cloexec)` |
| `kfd_poll_revents` | function | `kernel/syscalls.c:1760` | `int kfd_poll_revents(int fd)` |
| `kfd_put` | function | `kernel/syscalls.c:105` | `void kfd_put(KFILE *f)` |
| `kfd_view_cloexec` | function | `kernel/syscalls.c:199` | `void kfd_view_cloexec(void)` |
| `kfd_view_count` | function | `kernel/syscalls.c:117` | `static int kfd_view_count(kfd_view_t *v)` |
| `kfd_view_current` | function | `kernel/syscalls.c:63` | `static kfd_view_t *kfd_view_current(void)` |
| `kfd_view_root` | function | `kernel/syscalls.c:73` | `kfd_view_t *kfd_view_root(void)` |
| `kfile_readable_bytes` | function | `kernel/syscalls.c:2635` | `static int kfile_readable_bytes(KFILE *f)` |
| `kfile_status_flags` | function | `kernel/syscalls.c:1654` | `static long kfile_status_flags(KFILE *f)` |
| `kfile_user_read` | function | `kernel/syscalls.c:1795` | `static long kfile_user_read(KFILE *f, char *buf, long cnt)` |
| `kfile_user_write` | function | `kernel/syscalls.c:1827` | `static long kfile_user_write(KFILE *f, const char *buf, long cnt)` |
| `kiovec` | struct | `kernel/syscalls.c:1255` | `` |
| `ksyscall` | function | `kernel/syscalls.c:3817` | `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `ksyscall_dispatch` | function | `kernel/syscalls.c:3890` | `static long ksyscall_dispatch(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `linux_sleep_until` | function | `kernel/syscalls.c:2883` | `static int linux_sleep_until(unsigned long (*now)(void), unsigned long deadline_us)` |
| `linux_timespec_us` | function | `kernel/syscalls.c:2871` | `static long linux_timespec_us(long ts)` |
| `long` | function | `kernel/syscalls.c:2921` | `unsigned long (*now)(void);` |
| `minfo_sleep_init` | function | `kernel/syscalls.c:488` | `void minfo_sleep_init(int tick_ok)` |
| `minfo_tick_wake` | function | `kernel/syscalls.c:493` | `void minfo_tick_wake(void *ctx)` |
| `minios_syscall_entry_t` | struct | `kernel/syscalls.c:240` | `` |
| `mm_ensure_cur` | function | `kernel/syscalls.c:1948` | `static int mm_ensure_cur(unsigned long start, unsigned long end)` |
| `mmap_range_free` | function | `kernel/syscalls.c:2013` | `static int mmap_range_free(unsigned long base, unsigned long len)` |
| `mmap_tag_file` | function | `kernel/syscalls.c:1998` | `static int mmap_tag_file(unsigned long base, int ino, unsigned long off)` |
| `mprotect_pte` | function | `kernel/syscalls.c:2201` | `static volatile unsigned long *mprotect_pte(unsigned long cr3,         unsigned long va)` |
| `node` | function | `kernel/syscalls.c:2347` | `* mapping is one exact live VMA node (what mmap inserts);` |
| `proc_spawn_elf` | function | `kernel/syscalls.c:4165` | `* proc_spawn_elf (the same path mrun uses) and the caller blocks in * do_waitpid, so the parent address space is...` |
| `products` | function | `kernel/syscalls.c:3877` | `* products (writev cnt*sizeof, poll a2*8, spawn (argc+1)*sizeof) are  * pre-bounded against (END-...` |
| `readlink` | function | `kernel/syscalls.c:4039` | `* readlink (89). */ return readlink_path((const char *)a2, (char *)a3, a4);` |
| `readlink_path` | function | `kernel/syscalls.c:3160` | `static long readlink_path(const char *path, char *buf, long bufsz)` |
| `rmdir_kpath` | function | `kernel/syscalls.c:3474` | `static long rmdir_kpath(const char *path)` |
| `sb16_audio_device` | function | `kernel/syscalls.c:671` | `static device_t *sb16_audio_device(void)` |
| `sc_extra_name` | struct | `kernel/syscalls.c:3687` | `` |
| `sc_hex` | function | `kernel/syscalls.c:3789` | `static void sc_hex(unsigned long v)` |
| `sc_log` | struct | `kernel/syscalls.c:3766` | `` |
| `sc_record` | struct | `kernel/syscalls.c:3765` | `` |
| `sc_record` | function | `kernel/syscalls.c:3769` | `static void sc_record(long n, long a1, long a2, long a3, long ret)` |
| `sc_record_dump` | function | `kernel/syscalls.c:3799` | `void sc_record_dump(int pid)` |
| `select_timeout_ms` | function | `kernel/syscalls.c:3005` | `static int select_timeout_ms(const long *t, int pselect, long *out)` |
| `split` | function | `kernel/syscalls.c:2151` | `* hold a split (the mapping is restored untouched). */ static long sys_linux_munmap(long a1, long...` |
| `sys_linux_accept` | function | `kernel/syscalls.c:2765` | `static long sys_linux_accept(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_access` | function | `kernel/syscalls.c:2728` | `static long sys_linux_access(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_arch_prctl` | function | `kernel/syscalls.c:3268` | `static long sys_linux_arch_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_bind` | function | `kernel/syscalls.c:2754` | `static long sys_linux_bind(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_brk` | function | `kernel/syscalls.c:1957` | `static long sys_linux_brk(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_chmod` | function | `kernel/syscalls.c:3534` | `static long sys_linux_chmod(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_chown` | function | `kernel/syscalls.c:3541` | `static long sys_linux_chown(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_close` | function | `kernel/syscalls.c:1907` | `static long sys_linux_close(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_close_range` | function | `kernel/syscalls.c:1715` | `static long sys_linux_close_range(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_connect` | function | `kernel/syscalls.c:2748` | `static long sys_linux_connect(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_dup` | function | `kernel/syscalls.c:1858` | `static long sys_linux_dup(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_dup2` | function | `kernel/syscalls.c:1873` | `static long sys_linux_dup2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_dup3` | function | `kernel/syscalls.c:1705` | `static long sys_linux_dup3(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_eventfd` | function | `kernel/syscalls.c:1752` | `static long sys_linux_eventfd(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_eventfd2` | function | `kernel/syscalls.c:1739` | `static long sys_linux_eventfd2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_faccessat` | function | `kernel/syscalls.c:2734` | `static long sys_linux_faccessat(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fchmod` | function | `kernel/syscalls.c:3569` | `static long sys_linux_fchmod(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fchown` | function | `kernel/syscalls.c:3574` | `static long sys_linux_fchown(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fdatasync` | function | `kernel/syscalls.c:3114` | `static long sys_linux_fdatasync(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_flock` | function | `kernel/syscalls.c:3100` | `static long sys_linux_flock(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fstat` | function | `kernel/syscalls.c:3205` | `static long sys_linux_fstat(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fsync` | function | `kernel/syscalls.c:3109` | `static long sys_linux_fsync(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_futex` | function | `kernel/syscalls.c:295` | `static long sys_linux_futex(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getcwd` | function | `kernel/syscalls.c:3119` | `static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getdents64` | function | `kernel/syscalls.c:978` | `static long sys_linux_getdents64(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getegid` | function | `kernel/syscalls.c:3327` | `static long sys_linux_getegid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_geteuid` | function | `kernel/syscalls.c:3322` | `static long sys_linux_geteuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getgid` | function | `kernel/syscalls.c:3317` | `static long sys_linux_getgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getgroups` | function | `kernel/syscalls.c:3362` | `static long sys_linux_getgroups(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getpeername` | function | `kernel/syscalls.c:2959` | `static long sys_linux_getpeername(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getresgid` | function | `kernel/syscalls.c:3405` | `static long sys_linux_getresgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getresuid` | function | `kernel/syscalls.c:3392` | `static long sys_linux_getresuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getsockname` | function | `kernel/syscalls.c:2953` | `static long sys_linux_getsockname(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getsockopt` | function | `kernel/syscalls.c:2946` | `static long sys_linux_getsockopt(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_gettimeofday` | function | `kernel/syscalls.c:3245` | `static long sys_linux_gettimeofday(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getuid` | function | `kernel/syscalls.c:3312` | `static long sys_linux_getuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_listen` | function | `kernel/syscalls.c:2760` | `static long sys_linux_listen(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_lseek` | function | `kernel/syscalls.c:1930` | `static long sys_linux_lseek(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_madvise` | function | `kernel/syscalls.c:3430` | `static long sys_linux_madvise(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mkdir` | function | `kernel/syscalls.c:3438` | `static long sys_linux_mkdir(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mmap` | function | `kernel/syscalls.c:2022` | `static long sys_linux_mmap(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mremap` | function | `kernel/syscalls.c:2352` | `static long sys_linux_mremap(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_nanosleep` | function | `kernel/syscalls.c:2904` | `static long sys_linux_nanosleep(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_open` | function | `kernel/syscalls.c:1478` | `static long sys_linux_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pipe` | function | `kernel/syscalls.c:1627` | `static long sys_linux_pipe(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pipe2` | function | `kernel/syscalls.c:1599` | `static long sys_linux_pipe2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_poll` | function | `kernel/syscalls.c:2979` | `static long sys_linux_poll(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_prctl` | function | `kernel/syscalls.c:3182` | `static long sys_linux_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_prlimit64` | function | `kernel/syscalls.c:2816` | `static long sys_linux_prlimit64(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pselect6` | function | `kernel/syscalls.c:3095` | `static long sys_linux_pselect6(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_read` | function | `kernel/syscalls.c:1297` | `static long sys_linux_read(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_readlink` | function | `kernel/syscalls.c:3176` | `static long sys_linux_readlink(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_recvfrom` | function | `kernel/syscalls.c:2776` | `static long sys_linux_recvfrom(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_rename` | function | `kernel/syscalls.c:3191` | `static long sys_linux_rename(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_rmdir` | function | `kernel/syscalls.c:3495` | `static long sys_linux_rmdir(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sched_getaffinity` | function | `kernel/syscalls.c:2849` | `static long sys_linux_sched_getaffinity(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_select` | function | `kernel/syscalls.c:3090` | `static long sys_linux_select(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendmmsg` | function | `kernel/syscalls.c:2971` | `static long sys_linux_sendmmsg(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendmsg` | function | `kernel/syscalls.c:2965` | `static long sys_linux_sendmsg(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendto` | function | `kernel/syscalls.c:2771` | `static long sys_linux_sendto(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setfsgid` | function | `kernel/syscalls.c:3423` | `static long sys_linux_setfsgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setfsuid` | function | `kernel/syscalls.c:3418` | `static long sys_linux_setfsuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setgid` | function | `kernel/syscalls.c:3337` | `static long sys_linux_setgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setgroups` | function | `kernel/syscalls.c:3378` | `static long sys_linux_setgroups(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setregid` | function | `kernel/syscalls.c:3347` | `static long sys_linux_setregid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setresgid` | function | `kernel/syscalls.c:3357` | `static long sys_linux_setresgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setresuid` | function | `kernel/syscalls.c:3352` | `static long sys_linux_setresuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setreuid` | function | `kernel/syscalls.c:3342` | `static long sys_linux_setreuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setsockopt` | function | `kernel/syscalls.c:2939` | `static long sys_linux_setsockopt(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setuid` | function | `kernel/syscalls.c:3332` | `static long sys_linux_setuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_shutdown` | function | `kernel/syscalls.c:2781` | `static long sys_linux_shutdown(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_socket` | function | `kernel/syscalls.c:2743` | `static long sys_linux_socket(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_time` | function | `kernel/syscalls.c:286` | `static long sys_linux_time(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_umask` | function | `kernel/syscalls.c:3505` | `static long sys_linux_umask(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_uname` | function | `kernel/syscalls.c:3280` | `static long sys_linux_uname(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_unlink` | function | `kernel/syscalls.c:3148` | `static long sys_linux_unlink(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_write` | function | `kernel/syscalls.c:1367` | `static long sys_linux_write(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_writev` | function | `kernel/syscalls.c:1374` | `static long sys_linux_writev(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_clip_get` | function | `kernel/syscalls.c:772` | `static long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_clip_set` | function | `kernel/syscalls.c:762` | `static long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_dir_list` | function | `kernel/syscalls.c:1071` | `static long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_dns` | function | `kernel/syscalls.c:268` | `static long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_doom_frame` | function | `kernel/syscalls.c:411` | `static long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_fb_info` | function | `kernel/syscalls.c:444` | `static long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_futex_wait` | function | `kernel/syscalls.c:801` | `static long sys_minios_futex_wait(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_futex_wake` | function | `kernel/syscalls.c:807` | `static long sys_minios_futex_wake(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_getc_raw` | function | `kernel/syscalls.c:865` | `static long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_gfx_title` | function | `kernel/syscalls.c:700` | `static long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_gfx_zoom` | function | `kernel/syscalls.c:422` | `static long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_kbd` | function | `kernel/syscalls.c:348` | `static long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_kbd_raw` | function | `kernel/syscalls.c:380` | `static long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_lz4_compress` | function | `kernel/syscalls.c:607` | `static long sys_minios_lz4_compress(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_lz4_decompress` | function | `kernel/syscalls.c:620` | `static long sys_minios_lz4_decompress(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_mouse` | function | `kernel/syscalls.c:634` | `static long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_nk_frame` | function | `kernel/syscalls.c:658` | `static long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_palette` | function | `kernel/syscalls.c:368` | `static long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcm2_close` | function | `kernel/syscalls.c:752` | `static long sys_minios_pcm2_close(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcm2_open` | function | `kernel/syscalls.c:739` | `static long sys_minios_pcm2_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcm2_write` | function | `kernel/syscalls.c:744` | `static long sys_minios_pcm2_write(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcspk_init` | function | `kernel/syscalls.c:393` | `static long sys_minios_pcspk_init(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcspk_tone` | function | `kernel/syscalls.c:397` | `static long sys_minios_pcspk_tone(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcspk_vol` | function | `kernel/syscalls.c:464` | `static long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_rlimit` | function | `kernel/syscalls.c:899` | `static long sys_minios_rlimit(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_rtc` | function | `kernel/syscalls.c:431` | `static long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_open` | function | `kernel/syscalls.c:677` | `static long sys_minios_sb16_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_pump` | function | `kernel/syscalls.c:714` | `static long sys_minios_sb16_pump(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_stream_close` | function | `kernel/syscalls.c:722` | `static long sys_minios_sb16_stream_close(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_stream_open` | function | `kernel/syscalls.c:718` | `static long sys_minios_sb16_stream_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_stream_submit` | function | `kernel/syscalls.c:726` | `static long sys_minios_sb16_stream_submit(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_stream_vol` | function | `kernel/syscalls.c:788` | `static long sys_minios_sb16_stream_vol(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_submit` | function | `kernel/syscalls.c:689` | `static long sys_minios_sb16_submit(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_spawn` | function | `kernel/syscalls.c:596` | `static long sys_minios_spawn(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_submit_batch` | function | `kernel/syscalls.c:876` | `static long sys_minios_submit_batch(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_time` | function | `kernel/syscalls.c:344` | `static long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_tls_retired` | function | `kernel/syscalls.c:273` | `static long sys_minios_tls_retired(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_vga_mode` | function | `kernel/syscalls.c:386` | `static long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `syscall_name` | function | `kernel/syscalls.c:3704` | `const char *syscall_name(long n)` |
| `syscall_trace_enabled` | function | `kernel/syscalls.c:1267` | `long syscall_trace_enabled(void)` |
| `syscall_trace_set` | function | `kernel/syscalls.c:1268` | `void syscall_trace_set(int on)` |
| `syscall_trace_shown` | function | `kernel/syscalls.c:1271` | `unsigned long syscall_trace_shown(void)` |
| `syscall_trace_verbose_enabled` | function | `kernel/syscalls.c:1269` | `long syscall_trace_verbose_enabled(void)` |
| `syscall_trace_verbose_set` | function | `kernel/syscalls.c:1270` | `void syscall_trace_verbose_set(int on)` |
| `trace_hint_print` | function | `kernel/syscalls.c:3745` | `static void trace_hint_print(long n, int kind, const char *path,                              lon...` |
| `trace_is_noisy` | function | `kernel/syscalls.c:3675` | `static int trace_is_noisy(long n)` |
| `unchanged` | function | `kernel/syscalls.c:1286` | `* unchanged (same code, same order of checks). Numbers >= 200 that * overlap real Linux ABIs stay in the switch as...` |
| `unlink_kpath` | function | `kernel/syscalls.c:3132` | `static long unlink_kpath(const char *path)` |
| `untouched` | function | `kernel/syscalls.c:141` | `* child untouched (caller refuses fail-closed). */ int kfd_view_copy(proc_t *child, proc_t *parent)` |
| `user_range_ok` | function | `kernel/syscalls.c:3860` | `int user_range_ok(unsigned long p, unsigned long len)` |
| `view` | function | `kernel/syscalls.c:505` | `* view (same as the `clear` builtin). Anything else is -EINVAL. Each  * out-word is range-checked...` |
| `vma_free_cover` | function | `kernel/syscalls.c:2306` | `static vma_node_t *vma_free_cover(unsigned long base, unsigned long len)` |
| `vma_live_first_overlap` | function | `kernel/syscalls.c:2120` | `static vma_node_t *vma_live_first_overlap(unsigned long base, unsigned long end)` |
| `vma_live_overlap` | function | `kernel/syscalls.c:2325` | `static int vma_live_overlap(unsigned long base, unsigned long len)` |
| `vma_live_remainder` | function | `kernel/syscalls.c:2137` | `static int vma_live_remainder(unsigned long base, unsigned long len,         int file, int ino, u...` |
| `wall_us_now` | function | `kernel/syscalls.c:258` | `unsigned long wall_us_now(void)` |
| `LINUX_ECHILD` | macro | `kernel/syscalls_proc.c:197` | `#define LINUX_ECHILD` |
| `LINUX_EINVAL` | macro | `kernel/syscalls_proc.c:198` | `#define LINUX_EINVAL` |
| `LINUX_ESRCH` | macro | `kernel/syscalls_proc.c:199` | `#define LINUX_ESRCH` |
| `LINUX_SIGKILL` | macro | `kernel/syscalls_proc.c:194` | `#define LINUX_SIGKILL` |
| `LINUX_STATUS_CODE` | macro | `kernel/syscalls_proc.c:196` | `#define LINUX_STATUS_CODE` |
| `LINUX_STATUS_SHIFT` | macro | `kernel/syscalls_proc.c:195` | `#define LINUX_STATUS_SHIFT` |
| `LINUX_WNOHANG` | macro | `kernel/syscalls_proc.c:193` | `#define LINUX_WNOHANG` |
| `groups` | function | `kernel/syscalls_proc.c:213` | `* groups (pid 0 and < -1) are not modelled and wait for any child. */ long sys_linux_wait4(long a...` |
| `kill` | function | `kernel/syscalls_proc.c:192` | `* historic kill (SIGKILL), -N is signal N (a seccomp kill is -SIGSYS). */ #define LINUX_WNOHANG  ...` |
| `linux_signal_fatal` | function | `kernel/syscalls_proc.c:242` | `int linux_signal_fatal(long sig)` |
| `sig` | function | `kernel/syscalls_proc.c:254` | `* signal ends it as killed by sig (wait4 reports WTERMSIG), and an  * ignored default is a no-op....` |
| `state` | function | `kernel/syscalls_proc.c:5` | `* touches only scheduler state (current_pid, procs[], do_* / * seccomp_* / yield) plus the kernel-wide user_range_ok...` |
| `sys_linux_clone` | function | `kernel/syscalls_proc.c:83` | `long sys_linux_clone(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_execve` | function | `kernel/syscalls_proc.c:99` | `long sys_linux_execve(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_exit` | function | `kernel/syscalls_proc.c:184` | `long sys_linux_exit(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fork` | function | `kernel/syscalls_proc.c:89` | `long sys_linux_fork(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getpgid` | function | `kernel/syscalls_proc.c:287` | `long sys_linux_getpgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getpgrp` | function | `kernel/syscalls_proc.c:282` | `long sys_linux_getpgrp(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getpid` | function | `kernel/syscalls_proc.c:75` | `long sys_linux_getpid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getsid` | function | `kernel/syscalls_proc.c:297` | `long sys_linux_getsid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_gettid` | function | `kernel/syscalls_proc.c:302` | `long sys_linux_gettid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setpgid` | function | `kernel/syscalls_proc.c:277` | `long sys_linux_setpgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setsid` | function | `kernel/syscalls_proc.c:292` | `long sys_linux_setsid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_vfork` | function | `kernel/syscalls_proc.c:94` | `long sys_linux_vfork(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_yield` | function | `kernel/syscalls_proc.c:66` | `long sys_linux_yield(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_clone` | function | `kernel/syscalls_proc.c:18` | `long sys_minios_clone(long flags, long newsp, long a3, long a4, long a5, long a6)` |
| `sys_minios_nice` | function | `kernel/syscalls_proc.c:53` | `long sys_minios_nice(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_seccomp` | function | `kernel/syscalls_proc.c:37` | `long sys_minios_seccomp(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_thread_spawn` | function | `kernel/syscalls_proc.c:24` | `long sys_minios_thread_spawn(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `tick_audio_count` | function | `kernel/tick.c:133` | `int tick_audio_count(void)` |
| `tick_desktop_count` | function | `kernel/tick.c:144` | `int tick_desktop_count(void)` |
| `tick_desktop_due` | function | `kernel/tick.c:160` | `int tick_desktop_due(unsigned long long ticks, unsigned interval)` |
| `tick_register_audio` | function | `kernel/tick.c:58` | `int tick_register_audio(tick_fn_t fn, void *ctx)` |
| `tick_register_desktop` | function | `kernel/tick.c:76` | `int tick_register_desktop(tick_fn_t fn, void *ctx)` |
| `tick_register_usb` | function | `kernel/tick.c:89` | `int tick_register_usb(tick_fn_t fn, void *ctx)` |
| `tick_reset` | function | `kernel/tick.c:34` | `void tick_reset(void)` |
| `tick_run_audio` | function | `kernel/tick.c:113` | `void tick_run_audio(void)` |
| `tick_run_desktop` | function | `kernel/tick.c:123` | `void tick_run_desktop(void)` |
| `tick_run_usb` | function | `kernel/tick.c:103` | `void tick_run_usb(void)` |
| `tick_slot_t` | struct | `kernel/tick.c:15` | `` |
| `ktime_init` | function | `kernel/time.c:19` | `static void ktime_init(void)` |
| `ktime_ms` | function | `kernel/time.c:33` | `unsigned long ktime_ms(void)` |
| `ktime_rdtsc` | function | `kernel/time.c:13` | `static unsigned long ktime_rdtsc(void)` |
| `ktime_us` | function | `kernel/time.c:41` | `unsigned long ktime_us(void)` |
| `echo_char` | function | `kernel/tty.c:61` | `static void echo_char(tty_t *t, int c)` |
| `echo_erase` | function | `kernel/tty.c:71` | `static void echo_erase(tty_t *t)` |
| `flush_canon` | function | `kernel/tty.c:80` | `static void flush_canon(tty_t *t, int newline)` |
| `get32` | function | `kernel/tty.c:28` | `static unsigned get32(const unsigned char *p)` |
| `push_ready` | function | `kernel/tty.c:57` | `static void push_ready(tty_t *t, int c)` |
| `put32` | function | `kernel/tty.c:21` | `static void put32(unsigned char *p, unsigned v)` |
| `tty_eof` | function | `kernel/tty.c:155` | `int tty_eof(tty_t *t)` |
| `tty_feed` | function | `kernel/tty.c:87` | `void tty_feed(tty_t *t, int c)` |
| `tty_get_attrs` | function | `kernel/tty.c:161` | `int tty_get_attrs(const tty_t *t, unsigned char *out)` |
| `tty_init` | function | `kernel/tty.c:33` | `void tty_init(tty_t *t, void (*putc)(int))` |
| `tty_ready` | function | `kernel/tty.c:142` | `unsigned tty_ready(const tty_t *t)` |
| `tty_reset_input` | function | `kernel/tty.c:51` | `void tty_reset_input(tty_t *t)` |
| `tty_set_attrs` | function | `kernel/tty.c:174` | `int tty_set_attrs(tty_t *t, const unsigned char *in)` |
| `tty_take` | function | `kernel/tty.c:146` | `unsigned tty_take(tty_t *t, char *buf, unsigned n)` |
| `CURSOR_TIP_X` | macro | `kernel/vga_cursor.c:28` | `#define CURSOR_TIP_X` |
| `CURSOR_TIP_Y` | macro | `kernel/vga_cursor.c:29` | `#define CURSOR_TIP_Y` |
| `cursor_draw` | function | `kernel/vga_cursor.c:68` | `static void cursor_draw(int mx, int my)` |
| `cursor_erase` | function | `kernel/vga_cursor.c:133` | `void cursor_erase(void)` |
| `cursor_has_set_neighbour` | function | `kernel/vga_cursor.c:57` | `static int cursor_has_set_neighbour(int i, int j)` |
| `cursor_invalidate` | function | `kernel/vga_cursor.c:141` | `void cursor_invalidate(void)` |
| `cursor_is_set` | function | `kernel/vga_cursor.c:50` | `static int cursor_is_set(int i, int j)` |
| `cursor_move` | function | `kernel/vga_cursor.c:116` | `void cursor_move(int mx, int my)` |
| `cursor_note_repaint` | function | `kernel/vga_cursor.c:147` | `void cursor_note_repaint(int x0, int y0, int w, int h)` |
| `cursor_over` | function | `kernel/vga_cursor.c:96` | `int cursor_over(int x0, int y0, int w, int h)` |
| `cursor_place` | function | `kernel/vga_cursor.c:106` | `void cursor_place(int mx, int my)` |
| `cursor_restore` | function | `kernel/vga_cursor.c:81` | `static void cursor_restore(int mx, int my)` |
| `cursor_save_bg` | function | `kernel/vga_cursor.c:40` | `static void cursor_save_bg(int mx, int my)` |
| `DOCK_GLOW_PAD` | macro | `kernel/vga_fb.c:2326` | `#define DOCK_GLOW_PAD` |
| `FBT` | macro | `kernel/vga_fb.c:153` | `#define FBT` |
| `FB_OFFSET` | macro | `kernel/vga_fb.c:1775` | `#define FB_OFFSET(x,y)` |
| `GFX_CURSOR_FOLLOW_TICKS` | macro | `kernel/vga_fb.c:633` | `#define GFX_CURSOR_FOLLOW_TICKS` |
| `GFX_CURSOR_IDLE_TICKS` | macro | `kernel/vga_fb.c:627` | `#define GFX_CURSOR_IDLE_TICKS` |
| `GFX_KEEP_BYTES` | macro | `kernel/vga_fb.c:601` | `#define GFX_KEEP_BYTES` |
| `GFX_PROG_LEN` | macro | `kernel/vga_fb.c:685` | `#define GFX_PROG_LEN` |
| `GFX_SRC_IDX` | macro | `kernel/vga_fb.c:599` | `#define GFX_SRC_IDX` |
| `GFX_SRC_RGB` | macro | `kernel/vga_fb.c:600` | `#define GFX_SRC_RGB` |
| `JELLY_BLOCK` | macro | `kernel/vga_fb.c:3648` | `#define JELLY_BLOCK` |
| `JELLY_ROW_MAX` | macro | `kernel/vga_fb.c:3650` | `#define JELLY_ROW_MAX` |
| `JELLY_SUBSTEPS` | macro | `kernel/vga_fb.c:3649` | `#define JELLY_SUBSTEPS` |
| `LG_LINE` | macro | `kernel/vga_fb.c:312` | `#define LG_LINE(a)` |
| `PROFILE_MARGIN` | macro | `kernel/vga_fb.c:2329` | `#define PROFILE_MARGIN` |
| `PROFILE_PAD` | macro | `kernel/vga_fb.c:2327` | `#define PROFILE_PAD` |
| `PROFILE_RING` | macro | `kernel/vga_fb.c:2328` | `#define PROFILE_RING` |
| `PROFILE_TEXT_COLS` | macro | `kernel/vga_fb.c:2330` | `#define PROFILE_TEXT_COLS` |
| `TB_GFX_TITLE_MAX` | macro | `kernel/vga_fb.c:3118` | `#define TB_GFX_TITLE_MAX` |
| `TEXT_BG_NONE` | macro | `kernel/vga_fb.c:2166` | `#define TEXT_BG_NONE` |
| `WIN_DEF_COLS` | macro | `kernel/vga_fb.c:1018` | `#define WIN_DEF_COLS` |
| `WIN_DEF_ROWS` | macro | `kernel/vga_fb.c:1019` | `#define WIN_DEF_ROWS` |
| `WIN_DEF_X` | macro | `kernel/vga_fb.c:1020` | `#define WIN_DEF_X` |
| `WIN_DEF_Y` | macro | `kernel/vga_fb.c:1021` | `#define WIN_DEF_Y` |
| `WM_ELINE_SZ` | macro | `kernel/vga_fb.c:1051` | `#define WM_ELINE_SZ` |
| `WM_MAX_TERMS` | macro | `kernel/vga_fb.c:1049` | `#define WM_MAX_TERMS` |
| `act_nrows` | function | `kernel/vga_fb.c:387` | `static int act_nrows(void)` |
| `alone` | function | `kernel/vga_fb.c:1487` | `* window alone (an unfocused graphics window minimizes to the taskbar,  * exactly like the hidden...` |
| `app` | function | `kernel/vga_fb.c:1278` | `* a gfx child spawned from another gfx app (file -> vedit) keeps the * terminal focused, so its keys and wheel keep...` |
| `blur_reserve` | function | `kernel/vga_fb.c:2260` | `static void blur_reserve(void)` |
| `blur_usable` | function | `kernel/vga_fb.c:2278` | `static int blur_usable(int w, int h)` |
| `buffer` | function | `kernel/vga_fb.c:3473` | `* owns the buffer (indices reset, render reads an empty ring). */ void term_clear(void)` |
| `chrome_blur_counts` | function | `kernel/vga_fb.c:2252` | `void chrome_blur_counts(int *active, unsigned long *panels)` |
| `chrome_color` | function | `kernel/vga_fb.c:2333` | `static unsigned long chrome_color(unsigned idx)` |
| `chrome_corner_origin` | function | `kernel/vga_fb.c:2412` | `static void chrome_corner_origin(const chrome_win_t *c, int k, int *ox, int *oy)` |
| `chrome_disc` | function | `kernel/vga_fb.c:2626` | `static void chrome_disc(int cx2, int cy2, int r2, unsigned long color, int alpha)` |
| `chrome_frost_begin` | function | `kernel/vga_fb.c:2300` | `static const unsigned int *chrome_frost_begin(int x, int y, int w, int h)` |
| `chrome_frost_buffer` | function | `kernel/vga_fb.c:2287` | `static void chrome_frost_buffer(unsigned int *px, int w, int h)` |
| `chrome_frost_end` | function | `kernel/vga_fb.c:2318` | `static void chrome_frost_end(const unsigned int *frost)` |
| `chrome_glass` | function | `kernel/vga_fb.c:2588` | `static void chrome_glass(int x, int y, int w, int h)` |
| `chrome_glow` | function | `kernel/vga_fb.c:2664` | `static void chrome_glow(int x, int y, int w, int h)` |
| `chrome_panel_coverage` | function | `kernel/vga_fb.c:2574` | `static int chrome_panel_coverage(int xx, int yy, int x, int y, int w, int h)` |
| `chrome_profile_card` | function | `kernel/vga_fb.c:2684` | `static void chrome_profile_card(void)` |
| `chrome_term_fill` | function | `kernel/vga_fb.c:2558` | `static int chrome_term_fill(void)` |
| `chrome_tint_capture` | function | `kernel/vga_fb.c:2511` | `static void chrome_tint_capture(int idx, int x, int y, int w, int h)` |
| `chrome_tint_live` | function | `kernel/vga_fb.c:2544` | `static const chrome_tint_t *chrome_tint_live(void)` |
| `chrome_tint_t` | struct | `kernel/vga_fb.c:436` | `` |
| `chrome_title_strip` | function | `kernel/vga_fb.c:2373` | `static int chrome_title_strip(int x, int y, int w, int focused)` |
| `chrome_traffic_lights` | function | `kernel/vga_fb.c:2648` | `static int chrome_traffic_lights(int bx, int by)` |
| `chrome_win_capture` | function | `kernel/vga_fb.c:2431` | `static void chrome_win_capture(int idx, int x, int y, int w, int h)` |
| `chrome_win_cut` | function | `kernel/vga_fb.c:2461` | `static void chrome_win_cut(const chrome_win_t *c, int k)` |
| `chrome_win_live` | function | `kernel/vga_fb.c:2482` | `static chrome_win_t *chrome_win_live(void)` |
| `chrome_win_rect` | function | `kernel/vga_fb.c:2400` | `static int chrome_win_rect(int id, int *x, int *y, int *w, int *h)` |
| `chrome_win_recut_bottom` | function | `kernel/vga_fb.c:2497` | `static void chrome_win_recut_bottom(int corner)` |
| `chrome_win_t` | struct | `kernel/vga_fb.c:2389` | `` |
| `chrome_wins_reset` | function | `kernel/vga_fb.c:2420` | `static void chrome_wins_reset(void)` |
| `ci_eq` | function | `kernel/vga_fb.c:724` | `static int ci_eq(const char *a, const char *b)` |
| `command` | function | `kernel/vga_fb.c:5185` | `* its launch command (config-driven, covers apps that never set a window * title);` |
| `compositions` | function | `kernel/vga_fb.c:141` | `* compositions (an ISR tick composing inside a syscall composition) draw * into the same shadow and leave the...` |
| `content` | function | `kernel/vga_fb.c:1352` | `* windows would share content (same prompt/output on both) and a park  * would alias src == dst. ...` |
| `coordinates` | function | `kernel/vga_fb.c:864` | `* windows keep the exact historical coordinates (including outside the * window);` |
| `desktop_shortcuts_draw` | function | `kernel/vga_fb.c:5072` | `void desktop_shortcuts_draw(void)` |
| `desktop_shortcuts_hit_test` | function | `kernel/vga_fb.c:5211` | `const char *desktop_shortcuts_hit_test(int mx, int my)` |
| `desktop_shortcuts_load` | function | `kernel/vga_fb.c:4747` | `void desktop_shortcuts_load(void)` |
| `directly` | function | `kernel/vga_fb.c:2802` | `* RGB sources pack directly (quantized to the wallpaper cube in 8-bit). */ static void gfx_scale_...` |
| `disp_clamp` | function | `kernel/vga_fb.c:398` | `static void disp_clamp(void)` |
| `dock_bounce_counts` | function | `kernel/vga_fb.c:4869` | `void dock_bounce_counts(unsigned long *kicks, unsigned long *paints)` |
| `dock_bounce_elapsed` | function | `kernel/vga_fb.c:4885` | `static unsigned long dock_bounce_elapsed(void)` |
| `dock_bounce_live` | function | `kernel/vga_fb.c:4893` | `static int dock_bounce_live(void)` |
| `dock_click_count` | function | `kernel/vga_fb.c:4879` | `void dock_click_count(unsigned long *edges)` |
| `dock_hover_index` | function | `kernel/vga_fb.c:4842` | `static int dock_hover_index(int mx, int my)` |
| `dock_icon_size` | function | `kernel/vga_fb.c:4982` | `static int dock_icon_size(int i, int level)` |
| `dock_label_px` | function | `kernel/vga_fb.c:4713` | `static int dock_label_px(const struct desktop_shortcut *sc)` |
| `dock_mag_counts` | function | `kernel/vga_fb.c:5004` | `void dock_mag_counts(int *level, unsigned long *paints)` |
| `dock_mag_dirty` | function | `kernel/vga_fb.c:4993` | `static int dock_mag_dirty(void)` |
| `dock_mag_level` | function | `kernel/vga_fb.c:4961` | `static int dock_mag_level(void)` |
| `dock_mag_track` | function | `kernel/vga_fb.c:4970` | `static void dock_mag_track(int hover, int mx)` |
| `dock_paint_backing` | function | `kernel/vga_fb.c:5065` | `static void dock_paint_backing(int x0, int y0, int dock_w, int dock_h, int with_shadow)` |
| `dock_paint_hover` | function | `kernel/vga_fb.c:5158` | `static void dock_paint_hover(int hover)` |
| `dock_paint_icon` | function | `kernel/vga_fb.c:5012` | `static void dock_paint_icon(int i, int hover, int size)` |
| `dock_paint_icons` | function | `kernel/vga_fb.c:5045` | `static void dock_paint_icons(int hover)` |
| `dock_pending_active` | function | `kernel/vga_fb.c:4943` | `int dock_pending_active(void)` |
| `draw_scrollbar` | function | `kernel/vga_fb.c:3376` | `static void draw_scrollbar(void)` |
| `draw_speaker_icon` | function | `kernel/vga_fb.c:3151` | `static void draw_speaker_icon(int x, int y, uint8_t color)` |
| `draw_title_win` | function | `kernel/vga_fb.c:3087` | `static void draw_title_win(int idx, int focused)` |
| `escapes` | function | `kernel/vga_fb.c:3542` | `* swallowing them here keeps the escapes (which the serial side needs)      * from printing as li...` |
| `fb_bytes_per_pixel` | function | `kernel/vga_fb.c:125` | `int fb_bytes_per_pixel(void)` |
| `fb_compose_begin` | function | `kernel/vga_fb.c:235` | `static int fb_compose_begin(void)` |
| `fb_compose_end` | function | `kernel/vga_fb.c:248` | `static void fb_compose_end(int owner)` |
| `fb_copy_bytes` | function | `kernel/vga_fb.c:159` | `static void fb_copy_bytes(volatile void *dst, const volatile void *src, unsigned long n)` |
| `fb_fill_run` | function | `kernel/vga_fb.c:1970` | `static void fb_fill_run(int x, int y, int n, unsigned long px)` |
| `fb_fill_u32` | function | `kernel/vga_fb.c:177` | `static void fb_fill_u32(volatile void *dst, unsigned int v, unsigned long n)` |
| `fb_frame_bytes` | function | `kernel/vga_fb.c:191` | `static unsigned long fb_frame_bytes(void)` |
| `fb_glyph` | function | `kernel/vga_fb.c:2058` | `static const uint8_t *fb_glyph(unsigned char c)` |
| `fb_pack_idx` | function | `kernel/vga_fb.c:1853` | `static unsigned long fb_pack_idx(unsigned idx)` |
| `fb_present_shadow` | function | `kernel/vga_fb.c:221` | `static void fb_present_shadow(void)` |
| `fb_read_packed` | function | `kernel/vga_fb.c:1889` | `unsigned long fb_read_packed(int x, int y)` |
| `fb_read_row_packed` | function | `kernel/vga_fb.c:1948` | `void fb_read_row_packed(int x, int y, unsigned int *dst, int n)` |
| `fb_shadow_ready` | function | `kernel/vga_fb.c:197` | `static int fb_shadow_ready(void)` |
| `fb_write_packed` | function | `kernel/vga_fb.c:1869` | `void fb_write_packed(int x, int y, unsigned long rgb)` |
| `fb_write_row_packed` | function | `kernel/vga_fb.c:1918` | `void fb_write_row_packed(int x, int y, const unsigned int *src, int n)` |
| `first` | function | `kernel/vga_fb.c:514` | `* screen ever showing it whole first (the old flash-then-melt). */ static unsigned int *fx_start_...` |
| `flag` | function | `kernel/vga_fb.c:608` | `* is the minimized flag (the program keeps running, nothing composites);` |
| `from` | function | `kernel/vga_fb.c:4119` | `* leaving returns to the view it came from (floating or tiled). Returns  * 0 on success, -1 witho...` |
| `fx_plan_burn` | function | `kernel/vga_fb.c:496` | `static void fx_plan_burn(int x, int y, int w, int h)` |
| `fx_plan_genie` | function | `kernel/vga_fb.c:502` | `static void fx_plan_genie(int x, int y, int w, int h, int tx, int ty, int reverse)` |
| `gfx_animate` | function | `kernel/vga_fb.c:4021` | `static void gfx_animate(const wm_gfxview_rect_t *from, const wm_gfxview_rect_t *to,              ...` |
| `gfx_compose` | function | `kernel/vga_fb.c:2940` | `static void gfx_compose(const volatile uint8_t *src, int kind, int sw, int sh,                   ...` |
| `gfx_covers_screen` | function | `kernel/vga_fb.c:656` | `static int gfx_covers_screen(void)` |
| `gfx_cursor_follow_idle` | function | `kernel/vga_fb.c:3024` | `static void gfx_cursor_follow_idle(void)` |
| `gfx_drop_focus` | function | `kernel/vga_fb.c:4108` | `static void gfx_drop_focus(int source)` |
| `gfx_float_frame` | function | `kernel/vga_fb.c:834` | `static int gfx_float_frame(wm_gfxview_rect_t *out)` |
| `gfx_keep_save` | function | `kernel/vga_fb.c:662` | `static void gfx_keep_save(const volatile uint8_t *src, int kind, int sw, int sh)` |
| `gfx_letterbox` | function | `kernel/vga_fb.c:2907` | `static void gfx_letterbox(const wm_gfxview_t *v)` |
| `gfx_present` | function | `kernel/vga_fb.c:3008` | `static void gfx_present(const volatile uint8_t *bb, int kind, int sw, int sh)` |
| `gfx_prog_icon` | function | `kernel/vga_fb.c:737` | `static const uint8_t *gfx_prog_icon(void)` |
| `gfx_snap` | function | `kernel/vga_fb.c:4274` | `static void gfx_snap(int zone)` |
| `gfx_task_icon` | function | `kernel/vga_fb.c:5190` | `static const uint8_t *gfx_task_icon(void)` |
| `gfx_taskbar_rect` | function | `kernel/vga_fb.c:4071` | `static void gfx_taskbar_rect(wm_gfxview_rect_t *r)` |
| `gfx_title` | function | `kernel/vga_fb.c:2926` | `static void gfx_title(const wm_gfxview_t *v)` |
| `gfx_transition` | function | `kernel/vga_fb.c:1059` | `static void gfx_transition(const wm_gfxview_rect_t *from, int from_titled);` |
| `gfx_view_cfg` | function | `kernel/vga_fb.c:647` | `static wm_gfxview_config_t gfx_view_cfg(void)` |
| `gfx_view_for` | function | `kernel/vga_fb.c:808` | `static int gfx_view_for(int sw, int sh, wm_gfxview_t *v)` |
| `gfx_view_in_rect` | function | `kernel/vga_fb.c:4002` | `static void gfx_view_in_rect(const wm_gfxview_rect_t *r, int titled, wm_gfxview_t *v)` |
| `gfx_view_publish` | function | `kernel/vga_fb.c:820` | `static void gfx_view_publish(const wm_gfxview_t *v)` |
| `icon_decode` | function | `kernel/vga_fb.c:4651` | `static const uint8_t *icon_decode(const char *path)` |
| `icon_embedded` | function | `kernel/vga_fb.c:4631` | `static const uint8_t *icon_embedded(const char *name)` |
| `icon_embedded_rgba` | function | `kernel/vga_fb.c:4685` | `static const uint8_t *icon_embedded_rgba(const uint8_t *idx)` |
| `icon_nearest` | function | `kernel/vga_fb.c:4615` | `static int icon_nearest(int r, int g, int b)` |
| `jelly_advance` | function | `kernel/vga_fb.c:3853` | `static void jelly_advance(void)` |
| `jelly_arm` | function | `kernel/vga_fb.c:3727` | `static void jelly_arm(void)` |
| `jelly_begin` | function | `kernel/vga_fb.c:3675` | `static void jelly_begin(int kind, int gx, int gy)` |
| `jelly_cancel` | function | `kernel/vga_fb.c:3666` | `static void jelly_cancel(void)` |
| `jelly_kick` | function | `kernel/vga_fb.c:3710` | `static void jelly_kick(int mx, int my)` |
| `jelly_live` | function | `kernel/vga_fb.c:3719` | `static int jelly_live(void)` |
| `jelly_present` | function | `kernel/vga_fb.c:3818` | `static void jelly_present(void)` |
| `jelly_put_row` | function | `kernel/vga_fb.c:3763` | `static void jelly_put_row(int x, int y, const unsigned int *src, int n)` |

Next: [SYMBOLS_p12.md](SYMBOLS_p12.md)

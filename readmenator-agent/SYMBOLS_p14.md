# Symbols (page 14 of 33)
Previous: [SYMBOLS_p13.md](SYMBOLS_p13.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `signal_terminate_self` | function | `kernel/signal.c:138` | `static void signal_terminate_self(int sig)` |
| `sigstate` | struct | `kernel/signal.c:33` | `` |
| `sigstate_alloc` | function | `kernel/signal.c:52` | `static struct sigstate *sigstate_alloc(void)` |
| `sigstate_ensure_locked` | function | `kernel/signal.c:122` | `static struct sigstate *sigstate_ensure_locked(proc_t *p)` |
| `sigstate_exec` | function | `kernel/signal.c:109` | `void sigstate_exec(struct sigstate *st)` |
| `sigstate_fork` | function | `kernel/signal.c:76` | `struct sigstate *sigstate_fork(struct sigstate *parent)` |
| `sigstate_release` | function | `kernel/signal.c:69` | `void sigstate_release(struct sigstate *st)` |
| `sigstate_share` | function | `kernel/signal.c:95` | `struct sigstate *sigstate_share(struct sigstate *parent)` |
| `sys_linux_sigaction` | function | `kernel/signal.c:367` | `long sys_linux_sigaction(long a1, long a2, long a3, long a4,                          long a5, lo...` |
| `sys_linux_sigprocmask` | function | `kernel/signal.c:413` | `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4,                            long a5...` |
| `sys_linux_sigreturn` | function | `kernel/signal.c:451` | `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6)` |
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
| `CONSOLE_WRITE_CHUNK` | macro | `kernel/syscalls.c:746` | `#define CONSOLE_WRITE_CHUNK` |
| `Discipline` | function | `kernel/syscalls.c:3146` | `* * Discipline (audit 2026-09, kept as comment, not a deprecation: both * primitives are legitimate): user_range_ok...` |
| `EAGAIN` | function | `kernel/syscalls.c:715` | `* writer open is EAGAIN (-11, retry);` |
| `EOF` | function | `kernel/syscalls.c:716` | `* is EOF (0). */ KFILE *o = kfd_get(0);` |
| `FD_STD_COUNT` | macro | `kernel/syscalls.c:973` | `#define FD_STD_COUNT` |
| `FIONREAD` | function | `kernel/syscalls.c:2002` | `* descriptor answers FIONREAD (bytes readable now), FIONBIO (O_NONBLOCK),  * FIOCLEX/FIONCLEX (FD...` |
| `KFD_MAX` | macro | `kernel/syscalls.c:57` | `#define KFD_MAX` |
| `LINUX_AT_FDCWD` | macro | `kernel/syscalls.c:919` | `#define LINUX_AT_FDCWD` |
| `LINUX_CLOCK_BOOTTIME` | macro | `kernel/syscalls.c:2224` | `#define LINUX_CLOCK_BOOTTIME` |
| `LINUX_CLOCK_MONOTONIC` | macro | `kernel/syscalls.c:2223` | `#define LINUX_CLOCK_MONOTONIC` |
| `LINUX_CLOCK_REALTIME` | macro | `kernel/syscalls.c:2222` | `#define LINUX_CLOCK_REALTIME` |
| `LINUX_CLOSE_RANGE_CLOEXEC` | macro | `kernel/syscalls.c:969` | `#define LINUX_CLOSE_RANGE_CLOEXEC` |
| `LINUX_CLOSE_RANGE_UNSHARE` | macro | `kernel/syscalls.c:968` | `#define LINUX_CLOSE_RANGE_UNSHARE` |
| `LINUX_CPUMASK_BYTES` | macro | `kernel/syscalls.c:2157` | `#define LINUX_CPUMASK_BYTES` |
| `LINUX_EFD_CLOEXEC` | macro | `kernel/syscalls.c:972` | `#define LINUX_EFD_CLOEXEC` |
| `LINUX_EFD_NONBLOCK` | macro | `kernel/syscalls.c:971` | `#define LINUX_EFD_NONBLOCK` |
| `LINUX_EFD_SEMAPHORE` | macro | `kernel/syscalls.c:970` | `#define LINUX_EFD_SEMAPHORE` |
| `LINUX_ENOTTY` | macro | `kernel/syscalls.c:1978` | `#define LINUX_ENOTTY` |
| `LINUX_FD_CLOEXEC` | macro | `kernel/syscalls.c:961` | `#define LINUX_FD_CLOEXEC` |
| `LINUX_FIOCLEX` | macro | `kernel/syscalls.c:1973` | `#define LINUX_FIOCLEX` |
| `LINUX_FIONBIO` | macro | `kernel/syscalls.c:1971` | `#define LINUX_FIONBIO` |
| `LINUX_FIONCLEX` | macro | `kernel/syscalls.c:1972` | `#define LINUX_FIONCLEX` |
| `LINUX_FIONREAD` | macro | `kernel/syscalls.c:1970` | `#define LINUX_FIONREAD` |
| `LINUX_F_DUPFD` | macro | `kernel/syscalls.c:962` | `#define LINUX_F_DUPFD` |
| `LINUX_F_DUPFD_CLOEXEC` | macro | `kernel/syscalls.c:967` | `#define LINUX_F_DUPFD_CLOEXEC` |
| `LINUX_F_GETFD` | macro | `kernel/syscalls.c:963` | `#define LINUX_F_GETFD` |
| `LINUX_F_GETFL` | macro | `kernel/syscalls.c:965` | `#define LINUX_F_GETFL` |
| `LINUX_F_SETFD` | macro | `kernel/syscalls.c:964` | `#define LINUX_F_SETFD` |
| `LINUX_F_SETFL` | macro | `kernel/syscalls.c:966` | `#define LINUX_F_SETFL` |
| `LINUX_IOCTL_INT` | macro | `kernel/syscalls.c:1982` | `#define LINUX_IOCTL_INT` |
| `LINUX_MAP_ANONYMOUS` | macro | `kernel/syscalls.c:1340` | `#define LINUX_MAP_ANONYMOUS` |
| `LINUX_MAP_FIXED` | macro | `kernel/syscalls.c:1339` | `#define LINUX_MAP_FIXED` |
| `LINUX_MAP_PRIVATE` | macro | `kernel/syscalls.c:1338` | `#define LINUX_MAP_PRIVATE` |
| `LINUX_MAP_SHARED` | macro | `kernel/syscalls.c:1337` | `#define LINUX_MAP_SHARED` |
| `LINUX_MREMAP_FIXED` | macro | `kernel/syscalls.c:1649` | `#define LINUX_MREMAP_FIXED` |
| `LINUX_MREMAP_MAYMOVE` | macro | `kernel/syscalls.c:1648` | `#define LINUX_MREMAP_MAYMOVE` |
| `LINUX_NS_PER_S` | macro | `kernel/syscalls.c:2228` | `#define LINUX_NS_PER_S` |
| `LINUX_NS_PER_US` | macro | `kernel/syscalls.c:2226` | `#define LINUX_NS_PER_US` |
| `LINUX_O_APPEND` | macro | `kernel/syscalls.c:957` | `#define LINUX_O_APPEND` |
| `LINUX_O_CLOEXEC` | macro | `kernel/syscalls.c:960` | `#define LINUX_O_CLOEXEC` |
| `LINUX_O_DIRECT` | macro | `kernel/syscalls.c:959` | `#define LINUX_O_DIRECT` |
| `LINUX_O_NONBLOCK` | macro | `kernel/syscalls.c:958` | `#define LINUX_O_NONBLOCK` |
| `LINUX_O_RDONLY` | macro | `kernel/syscalls.c:954` | `#define LINUX_O_RDONLY` |
| `LINUX_O_RDWR` | macro | `kernel/syscalls.c:956` | `#define LINUX_O_RDWR` |
| `LINUX_O_WRONLY` | macro | `kernel/syscalls.c:955` | `#define LINUX_O_WRONLY` |
| `LINUX_RLIMIT_AS` | macro | `kernel/syscalls.c:2151` | `#define LINUX_RLIMIT_AS` |
| `LINUX_RLIMIT_CPU` | macro | `kernel/syscalls.c:2148` | `#define LINUX_RLIMIT_CPU` |
| `LINUX_RLIMIT_NLIMITS` | macro | `kernel/syscalls.c:2152` | `#define LINUX_RLIMIT_NLIMITS` |
| `LINUX_RLIMIT_NOFILE` | macro | `kernel/syscalls.c:2150` | `#define LINUX_RLIMIT_NOFILE` |
| `LINUX_RLIMIT_PAIR` | macro | `kernel/syscalls.c:2154` | `#define LINUX_RLIMIT_PAIR` |
| `LINUX_RLIMIT_STACK` | macro | `kernel/syscalls.c:2149` | `#define LINUX_RLIMIT_STACK` |
| `LINUX_RLIMIT_TICKS_PER_S` | macro | `kernel/syscalls.c:2156` | `#define LINUX_RLIMIT_TICKS_PER_S` |
| `LINUX_RLIM_INFINITY` | macro | `kernel/syscalls.c:2153` | `#define LINUX_RLIM_INFINITY` |
| `LINUX_SLEEP_MAX_S` | macro | `kernel/syscalls.c:2229` | `#define LINUX_SLEEP_MAX_S` |
| `LINUX_SYSCALL_COUNT` | macro | `kernel/syscalls.c:2849` | `#define LINUX_SYSCALL_COUNT` |
| `LINUX_TCGETS` | macro | `kernel/syscalls.c:1965` | `#define LINUX_TCGETS` |
| `LINUX_TCGETS2` | macro | `kernel/syscalls.c:1974` | `#define LINUX_TCGETS2` |
| `LINUX_TCSETS` | macro | `kernel/syscalls.c:1966` | `#define LINUX_TCSETS` |
| `LINUX_TCSETS2` | macro | `kernel/syscalls.c:1975` | `#define LINUX_TCSETS2` |
| `LINUX_TCSETSF` | macro | `kernel/syscalls.c:1968` | `#define LINUX_TCSETSF` |
| `LINUX_TCSETSF2` | macro | `kernel/syscalls.c:1977` | `#define LINUX_TCSETSF2` |
| `LINUX_TCSETSW` | macro | `kernel/syscalls.c:1967` | `#define LINUX_TCSETSW` |
| `LINUX_TCSETSW2` | macro | `kernel/syscalls.c:1976` | `#define LINUX_TCSETSW2` |
| `LINUX_TERMIOS2_LEN` | macro | `kernel/syscalls.c:1981` | `#define LINUX_TERMIOS2_LEN` |
| `LINUX_TERMIOS_LEN` | macro | `kernel/syscalls.c:1980` | `#define LINUX_TERMIOS_LEN` |
| `LINUX_TIMER_ABSTIME` | macro | `kernel/syscalls.c:2225` | `#define LINUX_TIMER_ABSTIME` |
| `LINUX_TIOCGWINSZ` | macro | `kernel/syscalls.c:1969` | `#define LINUX_TIOCGWINSZ` |
| `LINUX_US_PER_S` | macro | `kernel/syscalls.c:2227` | `#define LINUX_US_PER_S` |
| `LINUX_WINSIZE_LEN` | macro | `kernel/syscalls.c:1979` | `#define LINUX_WINSIZE_LEN` |
| `MINIOS_SYSCALL_BASE` | macro | `kernel/syscalls.c:248` | `#define MINIOS_SYSCALL_BASE` |
| `MINIOS_SYSCALL_COUNT` | macro | `kernel/syscalls.c:249` | `#define MINIOS_SYSCALL_COUNT` |
| `NULL` | function | `kernel/syscalls.c:171` | `* on NULL (already released or never owned). */ void kfd_view_release(proc_t *p)` |
| `PROC_SELF_EXE` | macro | `kernel/syscalls.c:2425` | `#define PROC_SELF_EXE` |
| `SC_EXTRA_COUNT` | macro | `kernel/syscalls.c:2976` | `#define SC_EXTRA_COUNT` |
| `SC_RECORD_LEN` | macro | `kernel/syscalls.c:3037` | `#define SC_RECORD_LEN` |
| `SYSCALL_TRACE` | macro | `kernel/syscalls.c:660` | `#define SYSCALL_TRACE` |
| `SYS_NOISY_GETC_RAW` | macro | `kernel/syscalls.c:683` | `#define SYS_NOISY_GETC_RAW` |
| `SYS_NOISY_KBD` | macro | `kernel/syscalls.c:681` | `#define SYS_NOISY_KBD` |
| `SYS_NOISY_MOUSE` | macro | `kernel/syscalls.c:682` | `#define SYS_NOISY_MOUSE` |
| `SYS_NOISY_TIME` | macro | `kernel/syscalls.c:680` | `#define SYS_NOISY_TIME` |
| `TRACE_HINT_NONE` | macro | `kernel/syscalls.c:2998` | `#define TRACE_HINT_NONE` |
| `TRACE_HINT_PATH` | macro | `kernel/syscalls.c:2999` | `#define TRACE_HINT_PATH` |
| `access_kpath` | function | `kernel/syscalls.c:2057` | `static long access_kpath(const char *path, long want)` |
| `batch_kdispatch` | function | `kernel/syscalls.c:489` | `static long batch_kdispatch(uint32_t opcode)` |
| `by` | function | `kernel/syscalls.c:230` | `* is indexed by (syscall_number - 200). New syscalls are added by: * 1. Adding a MINIOS_SYS_* constant to...` |
| `clock` | function | `kernel/syscalls.c:2277` | `* clock (the monotonic TSC clock times it, as Linux does: glibc sends * every nanosleep here as a relative...` |
| `clock_gettime` | function | `kernel/syscalls.c:2281` | `* clock_gettime(1) reads. */ static long sys_linux_clock_nanosleep(long a1, long a2, long a3, lon...` |
| `console_user_write` | function | `kernel/syscalls.c:751` | `static void console_user_write(const char *buf, long cnt)` |
| `cred_syscall` | function | `kernel/syscalls.c:2574` | `static long cred_syscall(cred_op_t op, long a1, long a2, long a3)` |
| `cwd` | function | `kernel/syscalls.c:917` | `* ENAMETOOLONG instead of silently resolving against the cwd (the bug  * that broke shutil.rmtree...` |
| `do_open_kpath` | function | `kernel/syscalls.c:872` | `static long do_open_kpath(const char *path, long flags)` |
| `do_open_path` | function | `kernel/syscalls.c:903` | `static long do_open_path(const char *path, long flags)` |
| `fd_meta` | function | `kernel/syscalls.c:2822` | `static long fd_meta(long fd, int op, unsigned int a, unsigned int b)` |
| `fd_write` | function | `kernel/syscalls.c:770` | `static long fd_write(long fd, const char *buf, long cnt)` |
| `first` | function | `kernel/syscalls.c:1572` | `* passes under mm_lock: validate every page first (present, user,  * private), then apply, so a h...` |
| `fs_meta_kpath` | function | `kernel/syscalls.c:2786` | `static long fs_meta_kpath(const char *path, int op, unsigned int a, unsigned int b)` |
| `k_syscall_spawn` | function | `kernel/syscalls.c:3447` | `static int k_syscall_spawn(const char *path, const char *redirect,                              i...` |
| `kfd_claim` | function | `kernel/syscalls.c:1004` | `static long kfd_claim(KFILE *f)` |
| `kfd_claim_from` | function | `kernel/syscalls.c:979` | `static long kfd_claim_from(KFILE *f, long minfd, int cloexec)` |
| `kfd_cloexec_get` | function | `kernel/syscalls.c:1062` | `static int kfd_cloexec_get(long fd)` |
| `kfd_cloexec_set` | function | `kernel/syscalls.c:1072` | `static void kfd_cloexec_set(long fd, int on)` |
| `kfd_get` | function | `kernel/syscalls.c:95` | `KFILE *kfd_get(int fd)` |
| `kfd_install` | function | `kernel/syscalls.c:849` | `static long kfd_install(KFILE *f, int cloexec)` |
| `kfd_poll_revents` | function | `kernel/syscalls.c:1191` | `int kfd_poll_revents(int fd)` |
| `kfd_put` | function | `kernel/syscalls.c:108` | `void kfd_put(KFILE *f)` |
| `kfd_view_cloexec` | function | `kernel/syscalls.c:202` | `void kfd_view_cloexec(void)` |
| `kfd_view_count` | function | `kernel/syscalls.c:120` | `static int kfd_view_count(kfd_view_t *v)` |
| `kfd_view_current` | function | `kernel/syscalls.c:66` | `static kfd_view_t *kfd_view_current(void)` |
| `kfd_view_root` | function | `kernel/syscalls.c:76` | `kfd_view_t *kfd_view_root(void)` |
| `kfile_readable_bytes` | function | `kernel/syscalls.c:1985` | `static int kfile_readable_bytes(KFILE *f)` |
| `kfile_status_flags` | function | `kernel/syscalls.c:1083` | `static long kfile_status_flags(KFILE *f)` |
| `kiovec` | struct | `kernel/syscalls.c:658` | `` |
| `ksyscall` | function | `kernel/syscalls.c:3090` | `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `ksyscall_dispatch` | function | `kernel/syscalls.c:3163` | `static long ksyscall_dispatch(long n, long a1, long a2, long a3, long a4, long a5, long a6)` |
| `linux_sleep_until` | function | `kernel/syscalls.c:2245` | `static int linux_sleep_until(unsigned long (*now)(void), unsigned long deadline_us)` |
| `linux_timespec_us` | function | `kernel/syscalls.c:2233` | `static long linux_timespec_us(long ts)` |
| `long` | function | `kernel/syscalls.c:2283` | `unsigned long (*now)(void);` |
| `minios_syscall_entry_t` | struct | `kernel/syscalls.c:243` | `` |
| `mm_ensure_cur` | function | `kernel/syscalls.c:1295` | `static int mm_ensure_cur(unsigned long start, unsigned long end)` |
| `mmap_range_free` | function | `kernel/syscalls.c:1360` | `static int mmap_range_free(unsigned long base, unsigned long len)` |
| `mmap_tag_file` | function | `kernel/syscalls.c:1345` | `static int mmap_tag_file(unsigned long base, int ino, unsigned long off)` |
| `mprotect_pte` | function | `kernel/syscalls.c:1548` | `static volatile unsigned long *mprotect_pte(unsigned long cr3,         unsigned long va)` |
| `node` | function | `kernel/syscalls.c:1694` | `* mapping is one exact live VMA node (what mmap inserts);` |
| `proc_spawn_elf` | function | `kernel/syscalls.c:3438` | `* proc_spawn_elf (the same path mrun uses) and the caller blocks in * do_waitpid, so the parent address space is...` |
| `products` | function | `kernel/syscalls.c:3150` | `* products (writev cnt*sizeof, poll a2*8, spawn (argc+1)*sizeof) are  * pre-bounded against (END-...` |
| `readlink` | function | `kernel/syscalls.c:3312` | `* readlink (89). */ return readlink_path((const char *)a2, (char *)a3, a4);` |
| `readlink_path` | function | `kernel/syscalls.c:2430` | `static long readlink_path(const char *path, char *buf, long bufsz)` |
| `rmdir_kpath` | function | `kernel/syscalls.c:2744` | `static long rmdir_kpath(const char *path)` |
| `sb16_audio_device` | function | `kernel/syscalls.c:389` | `static device_t *sb16_audio_device(void)` |
| `sc_extra_name` | struct | `kernel/syscalls.c:2960` | `` |
| `sc_hex` | function | `kernel/syscalls.c:3062` | `static void sc_hex(unsigned long v)` |
| `sc_log` | struct | `kernel/syscalls.c:3039` | `` |
| `sc_record` | struct | `kernel/syscalls.c:3038` | `` |
| `sc_record` | function | `kernel/syscalls.c:3042` | `static void sc_record(long n, long a1, long a2, long a3, long ret)` |
| `sc_record_dump` | function | `kernel/syscalls.c:3072` | `void sc_record_dump(int pid)` |
| `split` | function | `kernel/syscalls.c:1498` | `* hold a split (the mapping is restored untouched). */ static long sys_linux_munmap(long a1, long...` |
| `sys_linux_accept` | function | `kernel/syscalls.c:2127` | `static long sys_linux_accept(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_access` | function | `kernel/syscalls.c:2084` | `static long sys_linux_access(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_arch_prctl` | function | `kernel/syscalls.c:2538` | `static long sys_linux_arch_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_bind` | function | `kernel/syscalls.c:2116` | `static long sys_linux_bind(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_brk` | function | `kernel/syscalls.c:1304` | `static long sys_linux_brk(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_chmod` | function | `kernel/syscalls.c:2804` | `static long sys_linux_chmod(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_chown` | function | `kernel/syscalls.c:2811` | `static long sys_linux_chown(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_close` | function | `kernel/syscalls.c:1254` | `static long sys_linux_close(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_close_range` | function | `kernel/syscalls.c:1144` | `static long sys_linux_close_range(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_connect` | function | `kernel/syscalls.c:2110` | `static long sys_linux_connect(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_dup` | function | `kernel/syscalls.c:1205` | `static long sys_linux_dup(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_dup2` | function | `kernel/syscalls.c:1220` | `static long sys_linux_dup2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_dup3` | function | `kernel/syscalls.c:1134` | `static long sys_linux_dup3(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_eventfd` | function | `kernel/syscalls.c:1183` | `static long sys_linux_eventfd(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_eventfd2` | function | `kernel/syscalls.c:1170` | `static long sys_linux_eventfd2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_faccessat` | function | `kernel/syscalls.c:2090` | `static long sys_linux_faccessat(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fchmod` | function | `kernel/syscalls.c:2839` | `static long sys_linux_fchmod(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fchown` | function | `kernel/syscalls.c:2844` | `static long sys_linux_fchown(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fdatasync` | function | `kernel/syscalls.c:2372` | `static long sys_linux_fdatasync(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_flock` | function | `kernel/syscalls.c:2358` | `static long sys_linux_flock(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fstat` | function | `kernel/syscalls.c:2475` | `static long sys_linux_fstat(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_fsync` | function | `kernel/syscalls.c:2367` | `static long sys_linux_fsync(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_futex` | function | `kernel/syscalls.c:293` | `static long sys_linux_futex(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getcwd` | function | `kernel/syscalls.c:2377` | `static long sys_linux_getcwd(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getdents64` | function | `kernel/syscalls.c:566` | `static long sys_linux_getdents64(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getegid` | function | `kernel/syscalls.c:2597` | `static long sys_linux_getegid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_geteuid` | function | `kernel/syscalls.c:2592` | `static long sys_linux_geteuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getgid` | function | `kernel/syscalls.c:2587` | `static long sys_linux_getgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getgroups` | function | `kernel/syscalls.c:2632` | `static long sys_linux_getgroups(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getpeername` | function | `kernel/syscalls.c:2321` | `static long sys_linux_getpeername(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getresgid` | function | `kernel/syscalls.c:2675` | `static long sys_linux_getresgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getresuid` | function | `kernel/syscalls.c:2662` | `static long sys_linux_getresuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getsockname` | function | `kernel/syscalls.c:2315` | `static long sys_linux_getsockname(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getsockopt` | function | `kernel/syscalls.c:2308` | `static long sys_linux_getsockopt(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_gettimeofday` | function | `kernel/syscalls.c:2515` | `static long sys_linux_gettimeofday(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_getuid` | function | `kernel/syscalls.c:2582` | `static long sys_linux_getuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_listen` | function | `kernel/syscalls.c:2122` | `static long sys_linux_listen(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_lseek` | function | `kernel/syscalls.c:1277` | `static long sys_linux_lseek(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_madvise` | function | `kernel/syscalls.c:2700` | `static long sys_linux_madvise(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mkdir` | function | `kernel/syscalls.c:2708` | `static long sys_linux_mkdir(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mmap` | function | `kernel/syscalls.c:1369` | `static long sys_linux_mmap(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_mremap` | function | `kernel/syscalls.c:1699` | `static long sys_linux_mremap(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_nanosleep` | function | `kernel/syscalls.c:2266` | `static long sys_linux_nanosleep(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_open` | function | `kernel/syscalls.c:908` | `static long sys_linux_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pipe` | function | `kernel/syscalls.c:1056` | `static long sys_linux_pipe(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pipe2` | function | `kernel/syscalls.c:1028` | `static long sys_linux_pipe2(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_poll` | function | `kernel/syscalls.c:2341` | `static long sys_linux_poll(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_prctl` | function | `kernel/syscalls.c:2452` | `static long sys_linux_prctl(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_prlimit64` | function | `kernel/syscalls.c:2178` | `static long sys_linux_prlimit64(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_pselect6` | function | `kernel/syscalls.c:2353` | `static long sys_linux_pselect6(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_read` | function | `kernel/syscalls.c:698` | `static long sys_linux_read(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_readlink` | function | `kernel/syscalls.c:2446` | `static long sys_linux_readlink(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_recvfrom` | function | `kernel/syscalls.c:2138` | `static long sys_linux_recvfrom(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_rename` | function | `kernel/syscalls.c:2461` | `static long sys_linux_rename(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_rmdir` | function | `kernel/syscalls.c:2765` | `static long sys_linux_rmdir(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sched_getaffinity` | function | `kernel/syscalls.c:2211` | `static long sys_linux_sched_getaffinity(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_select` | function | `kernel/syscalls.c:2348` | `static long sys_linux_select(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendmmsg` | function | `kernel/syscalls.c:2333` | `static long sys_linux_sendmmsg(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendmsg` | function | `kernel/syscalls.c:2327` | `static long sys_linux_sendmsg(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_sendto` | function | `kernel/syscalls.c:2133` | `static long sys_linux_sendto(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setfsgid` | function | `kernel/syscalls.c:2693` | `static long sys_linux_setfsgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setfsuid` | function | `kernel/syscalls.c:2688` | `static long sys_linux_setfsuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setgid` | function | `kernel/syscalls.c:2607` | `static long sys_linux_setgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setgroups` | function | `kernel/syscalls.c:2648` | `static long sys_linux_setgroups(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setregid` | function | `kernel/syscalls.c:2617` | `static long sys_linux_setregid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setresgid` | function | `kernel/syscalls.c:2627` | `static long sys_linux_setresgid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setresuid` | function | `kernel/syscalls.c:2622` | `static long sys_linux_setresuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setreuid` | function | `kernel/syscalls.c:2612` | `static long sys_linux_setreuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setsockopt` | function | `kernel/syscalls.c:2301` | `static long sys_linux_setsockopt(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_setuid` | function | `kernel/syscalls.c:2602` | `static long sys_linux_setuid(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_shutdown` | function | `kernel/syscalls.c:2143` | `static long sys_linux_shutdown(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_socket` | function | `kernel/syscalls.c:2099` | `static long sys_linux_socket(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_socketpair` | function | `kernel/syscalls.c:2104` | `static long sys_linux_socketpair(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_time` | function | `kernel/syscalls.c:284` | `static long sys_linux_time(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_umask` | function | `kernel/syscalls.c:2775` | `static long sys_linux_umask(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_uname` | function | `kernel/syscalls.c:2550` | `static long sys_linux_uname(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_unlink` | function | `kernel/syscalls.c:2406` | `static long sys_linux_unlink(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_write` | function | `kernel/syscalls.c:797` | `static long sys_linux_write(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_linux_writev` | function | `kernel/syscalls.c:804` | `static long sys_linux_writev(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_futex_wait` | function | `kernel/syscalls.c:474` | `static long sys_minios_futex_wait(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_futex_wake` | function | `kernel/syscalls.c:480` | `static long sys_minios_futex_wake(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_lz4_compress` | function | `kernel/syscalls.c:361` | `static long sys_minios_lz4_compress(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_lz4_decompress` | function | `kernel/syscalls.c:374` | `static long sys_minios_lz4_decompress(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcm2_close` | function | `kernel/syscalls.c:456` | `static long sys_minios_pcm2_close(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcm2_open` | function | `kernel/syscalls.c:443` | `static long sys_minios_pcm2_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcm2_write` | function | `kernel/syscalls.c:448` | `static long sys_minios_pcm2_write(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcspk_init` | function | `kernel/syscalls.c:342` | `static long sys_minios_pcspk_init(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcspk_tone` | function | `kernel/syscalls.c:346` | `static long sys_minios_pcspk_tone(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_rlimit` | function | `kernel/syscalls.c:524` | `static long sys_minios_rlimit(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_open` | function | `kernel/syscalls.c:395` | `static long sys_minios_sb16_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_pump` | function | `kernel/syscalls.c:418` | `static long sys_minios_sb16_pump(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_stream_close` | function | `kernel/syscalls.c:426` | `static long sys_minios_sb16_stream_close(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_stream_open` | function | `kernel/syscalls.c:422` | `static long sys_minios_sb16_stream_open(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_stream_submit` | function | `kernel/syscalls.c:430` | `static long sys_minios_sb16_stream_submit(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_stream_vol` | function | `kernel/syscalls.c:461` | `static long sys_minios_sb16_stream_vol(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_sb16_submit` | function | `kernel/syscalls.c:407` | `static long sys_minios_sb16_submit(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_spawn` | function | `kernel/syscalls.c:350` | `static long sys_minios_spawn(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_submit_batch` | function | `kernel/syscalls.c:501` | `static long sys_minios_submit_batch(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_tls_retired` | function | `kernel/syscalls.c:271` | `static long sys_minios_tls_retired(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `syscall_name` | function | `kernel/syscalls.c:2977` | `const char *syscall_name(long n)` |
| `syscall_trace_enabled` | function | `kernel/syscalls.c:670` | `long syscall_trace_enabled(void)` |
| `syscall_trace_set` | function | `kernel/syscalls.c:671` | `void syscall_trace_set(int on)` |
| `syscall_trace_shown` | function | `kernel/syscalls.c:674` | `unsigned long syscall_trace_shown(void)` |
| `syscall_trace_verbose_enabled` | function | `kernel/syscalls.c:672` | `long syscall_trace_verbose_enabled(void)` |
| `syscall_trace_verbose_set` | function | `kernel/syscalls.c:673` | `void syscall_trace_verbose_set(int on)` |
| `trace_hint_print` | function | `kernel/syscalls.c:3018` | `static void trace_hint_print(long n, int kind, const char *path,                              lon...` |
| `trace_is_noisy` | function | `kernel/syscalls.c:2948` | `static int trace_is_noisy(long n)` |
| `unchanged` | function | `kernel/syscalls.c:689` | `* unchanged (same code, same order of checks). Numbers >= 200 that * overlap real Linux ABIs stay in the switch as...` |
| `unlink_kpath` | function | `kernel/syscalls.c:2390` | `static long unlink_kpath(const char *path)` |
| `untouched` | function | `kernel/syscalls.c:144` | `* child untouched (caller refuses fail-closed). */ int kfd_view_copy(proc_t *child, proc_t *parent)` |
| `user_range_ok` | function | `kernel/syscalls.c:3133` | `int user_range_ok(unsigned long p, unsigned long len)` |
| `vma_free_cover` | function | `kernel/syscalls.c:1653` | `static vma_node_t *vma_free_cover(unsigned long base, unsigned long len)` |
| `vma_live_first_overlap` | function | `kernel/syscalls.c:1467` | `static vma_node_t *vma_live_first_overlap(unsigned long base, unsigned long end)` |
| `vma_live_overlap` | function | `kernel/syscalls.c:1672` | `static int vma_live_overlap(unsigned long base, unsigned long len)` |
| `vma_live_remainder` | function | `kernel/syscalls.c:1484` | `static int vma_live_remainder(unsigned long base, unsigned long len,         int file, int ino, u...` |
| `wall_us_now` | function | `kernel/syscalls.c:261` | `unsigned long wall_us_now(void)` |
| `DOOM_FRAME` | function | `kernel/syscalls_desktop.c:313` | `* DOOM_FRAME (211) and NK_FRAME (220) stay as compat aliases. */ long sys_minios_gfx_present(long...` |
| `boot` | function | `kernel/syscalls_desktop.c:140` | `* boot (minfo_sleep_init from sched_init);` |
| `gfx_win_title` | variable | `kernel/syscalls_desktop.c:298` | `extern const char *gfx_win_title;` |
| `gfx_zoom_2x` | variable | `kernel/syscalls_desktop.c:102` | `extern int gfx_zoom_2x;` |
| `minfo_sleep_init` | function | `kernel/syscalls_desktop.c:147` | `void minfo_sleep_init(int tick_ok)` |
| `minfo_tick_wake` | function | `kernel/syscalls_desktop.c:152` | `void minfo_tick_wake(void *ctx)` |
| `sys_minios_clip_get` | function | `kernel/syscalls_desktop.c:485` | `long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_clip_set` | function | `kernel/syscalls_desktop.c:474` | `long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_dir_list` | function | `kernel/syscalls_desktop.c:358` | `long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_dns` | function | `kernel/syscalls_desktop.c:534` | `long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_doom_frame` | function | `kernel/syscalls_desktop.c:88` | `long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_fb_info` | function | `kernel/syscalls_desktop.c:110` | `long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_getc_raw` | function | `kernel/syscalls_desktop.c:545` | `long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_gfx_title` | function | `kernel/syscalls_desktop.c:293` | `long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_gfx_zoom` | function | `kernel/syscalls_desktop.c:100` | `long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_kbd` | function | `kernel/syscalls_desktop.c:39` | `long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_kbd_raw` | function | `kernel/syscalls_desktop.c:73` | `long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_mouse` | function | `kernel/syscalls_desktop.c:255` | `long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_nk_frame` | function | `kernel/syscalls_desktop.c:280` | `long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_palette` | function | `kernel/syscalls_desktop.c:60` | `long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_pcspk_vol` | function | `kernel/syscalls_desktop.c:570` | `long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_rtc` | function | `kernel/syscalls_desktop.c:556` | `long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_setting` | function | `kernel/syscalls_desktop.c:505` | `long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_time` | function | `kernel/syscalls_desktop.c:34` | `long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `sys_minios_vga_mode` | function | `kernel/syscalls_desktop.c:80` | `long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `view` | function | `kernel/syscalls_desktop.c:163` | `* view (same as the `clear` builtin). Anything else is -EINVAL. Each  * out-word is range-checked...` |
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
| `ktime_init` | function | `kernel/time.c:17` | `static void ktime_init(void)` |
| `ktime_ms` | function | `kernel/time.c:31` | `unsigned long ktime_ms(void)` |
| `ktime_rdtsc` | function | `kernel/time.c:13` | `static unsigned long ktime_rdtsc(void)` |
| `ktime_us` | function | `kernel/time.c:39` | `unsigned long ktime_us(void)` |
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
| `UI_FONT_ABSENT` | macro | `kernel/ui_font.c:18` | `#define UI_FONT_ABSENT` |
| `UI_FONT_READY` | macro | `kernel/ui_font.c:17` | `#define UI_FONT_READY` |
| `UI_FONT_UNTRIED` | macro | `kernel/ui_font.c:16` | `#define UI_FONT_UNTRIED` |
| `font_ready` | function | `kernel/ui_font.c:22` | `static int font_ready(const char *path, ui_font_t *font, int *state)` |
| `term_font_glyph` | function | `kernel/ui_font.c:49` | `const unsigned char *term_font_glyph(unsigned long cp)` |
| `ui_font_ready` | function | `kernel/ui_font.c:45` | `static int ui_font_ready(void)` |
| `ui_glyph_bitmap` | function | `kernel/ui_font.c:92` | `static void ui_glyph_bitmap(int x, int y, unsigned long cp, unsigned long rgb)` |
| `ui_glyph_blend` | function | `kernel/ui_font.c:79` | `static void ui_glyph_blend(int x, int y, const unsigned char *rows, unsigned adv, unsigned long rgb)` |
| `ui_text` | function | `kernel/ui_font.c:100` | `int ui_text(int x, int y, int max_w, const char *s, unsigned long rgb)` |
| `ui_text_height` | function | `kernel/ui_font.c:59` | `int ui_text_height(void)` |
| `ui_text_width` | function | `kernel/ui_font.c:63` | `int ui_text_width(const char *s)` |
| `CURSOR_TIP_X` | macro | `kernel/vga_cursor.c:28` | `#define CURSOR_TIP_X` |
| `CURSOR_TIP_Y` | macro | `kernel/vga_cursor.c:29` | `#define CURSOR_TIP_Y` |
| `cursor_draw` | function | `kernel/vga_cursor.c:68` | `static void cursor_draw(int mx, int my)` |
| `cursor_erase` | function | `kernel/vga_cursor.c:133` | `void cursor_erase(void)` |
| `cursor_has_set_neighbour` | function | `kernel/vga_cursor.c:57` | `static int cursor_has_set_neighbour(int i, int j)` |
| `cursor_invalidate` | function | `kernel/vga_cursor.c:148` | `void cursor_invalidate(void)` |
| `cursor_is_set` | function | `kernel/vga_cursor.c:50` | `static int cursor_is_set(int i, int j)` |
| `cursor_move` | function | `kernel/vga_cursor.c:116` | `void cursor_move(int mx, int my)` |
| `cursor_note_repaint` | function | `kernel/vga_cursor.c:154` | `void cursor_note_repaint(int x0, int y0, int w, int h)` |
| `cursor_on_screen` | function | `kernel/vga_cursor.c:140` | `int cursor_on_screen(int *x, int *y)` |
| `cursor_over` | function | `kernel/vga_cursor.c:96` | `int cursor_over(int x0, int y0, int w, int h)` |
| `cursor_place` | function | `kernel/vga_cursor.c:106` | `void cursor_place(int mx, int my)` |
| `cursor_restore` | function | `kernel/vga_cursor.c:81` | `static void cursor_restore(int mx, int my)` |
| `cursor_save_bg` | function | `kernel/vga_cursor.c:40` | `static void cursor_save_bg(int mx, int my)` |
| `DESK_PAL_SIZE` | macro | `kernel/vga_fb.c:2066` | `#define DESK_PAL_SIZE` |
| `DOCK_GLOW_PAD` | macro | `kernel/vga_fb.c:2365` | `#define DOCK_GLOW_PAD` |
| `FBT` | macro | `kernel/vga_fb.c:191` | `#define FBT` |
| `FB_OFFSET` | macro | `kernel/vga_fb.c:1834` | `#define FB_OFFSET(x,y)` |
| `GFX_CURSOR_FOLLOW_TICKS` | macro | `kernel/vga_fb.c:665` | `#define GFX_CURSOR_FOLLOW_TICKS` |
| `GFX_CURSOR_IDLE_TICKS` | macro | `kernel/vga_fb.c:659` | `#define GFX_CURSOR_IDLE_TICKS` |
| `GFX_HEAL_TICKS` | macro | `kernel/vga_fb.c:3073` | `#define GFX_HEAL_TICKS` |
| `GFX_PROG_LEN` | macro | `kernel/vga_fb.c:737` | `#define GFX_PROG_LEN` |
| `GFX_SRC_IDX` | macro | `kernel/vga_fb.c:630` | `#define GFX_SRC_IDX` |
| `GFX_SRC_RGB` | macro | `kernel/vga_fb.c:631` | `#define GFX_SRC_RGB` |
| `GFX_SRC_XRGB` | macro | `kernel/vga_fb.c:632` | `#define GFX_SRC_XRGB` |
| `JELLY_BLOCK` | macro | `kernel/vga_fb.c:3979` | `#define JELLY_BLOCK` |
| `JELLY_ROW_MAX` | macro | `kernel/vga_fb.c:3981` | `#define JELLY_ROW_MAX` |
| `JELLY_SUBSTEPS` | macro | `kernel/vga_fb.c:3980` | `#define JELLY_SUBSTEPS` |
| `LG_LINE` | macro | `kernel/vga_fb.c:336` | `#define LG_LINE(a)` |
| `PROFILE_MARGIN` | macro | `kernel/vga_fb.c:2368` | `#define PROFILE_MARGIN` |
| `PROFILE_PAD` | macro | `kernel/vga_fb.c:2366` | `#define PROFILE_PAD` |
| `PROFILE_RING` | macro | `kernel/vga_fb.c:2367` | `#define PROFILE_RING` |
| `PROFILE_TEXT_COLS` | macro | `kernel/vga_fb.c:2369` | `#define PROFILE_TEXT_COLS` |
| `TB_GFX_TITLE_PX` | macro | `kernel/vga_fb.c:3319` | `#define TB_GFX_TITLE_PX` |
| `TERM_SCROLL_TICKS` | macro | `kernel/vga_fb.c:476` | `#define TERM_SCROLL_TICKS` |
| `TEXT_BG_NONE` | macro | `kernel/vga_fb.c:2223` | `#define TEXT_BG_NONE` |
| `WALL_LEVELS` | macro | `kernel/vga_fb.c:2065` | `#define WALL_LEVELS` |
| `WIN_DEF_COLS` | macro | `kernel/vga_fb.c:1070` | `#define WIN_DEF_COLS` |

Next: [SYMBOLS_p15.md](SYMBOLS_p15.md)

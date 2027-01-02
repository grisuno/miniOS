# Symbols (page 10 of 36)
Previous: [SYMBOLS_p9.md](SYMBOLS_p9.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `pcspk_off` | function | `headers/pcspk.h:10` | `void pcspk_off(void);` |
| `pcspk_release` | function | `headers/pcspk.h:14` | `void pcspk_release(int pid);` |
| `pcspk_set_owner` | function | `headers/pcspk.h:13` | `void pcspk_set_owner(int pid);` |
| `pcspk_set_volume` | function | `headers/pcspk.h:11` | `void pcspk_set_volume(unsigned volume);` |
| `pcspk_tone` | function | `headers/pcspk.h:9` | `void pcspk_tone(unsigned freq);` |
| `PERCPU_RQ_H` | macro | `headers/percpu_rq.h:2` | `#define PERCPU_RQ_H` |
| `RQ_DEPTH` | macro | `headers/percpu_rq.h:47` | `#define RQ_DEPTH` |
| `RQ_RESCAN_PERIOD` | macro | `headers/percpu_rq.h:48` | `#define RQ_RESCAN_PERIOD` |
| `RQ_VALIDATE_ATTEMPTS` | macro | `headers/percpu_rq.h:49` | `#define RQ_VALIDATE_ATTEMPTS` |
| `WQ_NONE_HINT` | macro | `headers/percpu_rq.h:50` | `#define WQ_NONE_HINT` |
| `percpu_rq_t` | struct | `headers/percpu_rq.h:52` | `` |
| `rq_empty` | function | `headers/percpu_rq.h:67` | `int rq_empty(int cpu);` |
| `rq_enqueue` | function | `headers/percpu_rq.h:64` | `void rq_enqueue(int cpu, int pid);` |
| `rq_init` | function | `headers/percpu_rq.h:63` | `void rq_init(void);` |
| `rq_note_poll` | function | `headers/percpu_rq.h:69` | `void rq_note_poll(int cpu);` |
| `rq_pop_local` | function | `headers/percpu_rq.h:65` | `int rq_pop_local(int cpu);` |
| `rq_should_rescan` | function | `headers/percpu_rq.h:68` | `int rq_should_rescan(int cpu);` |
| `rq_stats` | function | `headers/percpu_rq.h:70` | `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals, unsigned long *drops);` |
| `rq_steal_once` | function | `headers/percpu_rq.h:66` | `int rq_steal_once(int self_cpu, int *from_cpu);` |
| `sched_pick_allows` | function | `headers/percpu_rq.h:82` | `static inline int sched_pick_allows(int filter, int is_vm)` |
| `PERM_H` | macro | `headers/perm.h:2` | `#define PERM_H` |
| `PERM_MASK` | macro | `headers/perm.h:22` | `#define PERM_MASK` |
| `PERM_R` | macro | `headers/perm.h:15` | `#define PERM_R` |
| `PERM_SHIFT_GROUP` | macro | `headers/perm.h:20` | `#define PERM_SHIFT_GROUP` |
| `PERM_SHIFT_OTHER` | macro | `headers/perm.h:21` | `#define PERM_SHIFT_OTHER` |
| `PERM_SHIFT_OWNER` | macro | `headers/perm.h:19` | `#define PERM_SHIFT_OWNER` |
| `PERM_W` | macro | `headers/perm.h:16` | `#define PERM_W` |
| `PERM_X` | macro | `headers/perm.h:17` | `#define PERM_X` |
| `PERM_X_ANY` | macro | `headers/perm.h:23` | `#define PERM_X_ANY` |
| `decision` | function | `headers/perm.h:6` | `* * The VFS and the syscall handlers share this decision (docs/spec/ * users.md): owner, group, other, root bypass...` |
| `perm_check_groups` | function | `headers/perm.h:29` | `int perm_check_groups(unsigned short mode, uint32_t file_uid, uint32_t file_gid, uint32_t uid, uint32_t gid, const...` |
| `PIPE_CAP_DEFAULT` | macro | `headers/pipe.h:21` | `#define PIPE_CAP_DEFAULT` |
| `PIPE_CAP_MAX` | macro | `headers/pipe.h:22` | `#define PIPE_CAP_MAX` |
| `PIPE_CFG_DEFAULT` | macro | `headers/pipe.h:43` | `#define PIPE_CFG_DEFAULT` |
| `PIPE_EMPTY` | macro | `headers/pipe.h:25` | `#define PIPE_EMPTY` |
| `PIPE_ERR_BOUND` | macro | `headers/pipe.h:24` | `#define PIPE_ERR_BOUND` |
| `PIPE_H` | macro | `headers/pipe.h:19` | `#define PIPE_H` |
| `ends` | function | `headers/pipe.h:4` | `* * Single source of truth for the pipe byte ring shared by the kernel * pipe ends (fs/kfile.c), the pipe/dup/dup2...` |
| `pipe_cfg_t` | struct | `headers/pipe.h:37` | `` |
| `pipe_ring_avail` | function | `headers/pipe.h:64` | `static inline unsigned pipe_ring_avail(const pipe_ring_t *r)` |
| `pipe_ring_close_reader` | function | `headers/pipe.h:128` | `static inline int pipe_ring_close_reader(pipe_ring_t *r)` |
| `pipe_ring_close_writer` | function | `headers/pipe.h:118` | `static inline int pipe_ring_close_writer(pipe_ring_t *r)` |
| `pipe_ring_init` | function | `headers/pipe.h:47` | `static inline int pipe_ring_init(pipe_ring_t *r, unsigned char *buf,         unsigned cap)` |
| `pipe_ring_ropen` | function | `headers/pipe.h:135` | `static inline int pipe_ring_ropen(const pipe_ring_t *r)` |
| `pipe_ring_space` | function | `headers/pipe.h:71` | `static inline unsigned pipe_ring_space(const pipe_ring_t *r)` |
| `pipe_ring_stat` | function | `headers/pipe.h:140` | `static inline int pipe_ring_stat(const pipe_ring_t *r, pipe_cfg_t *out)` |
| `pipe_ring_t` | struct | `headers/pipe.h:27` | `` |
| `pipe_ring_write` | function | `headers/pipe.h:79` | `static inline unsigned pipe_ring_write(pipe_ring_t *r,         const unsigned char *src, unsigned...` |
| `PLEDGE_H` | macro | `headers/pledge.h:10` | `#define PLEDGE_H` |
| `PLEDGE_STRING_MAX` | macro | `headers/pledge.h:19` | `#define PLEDGE_STRING_MAX` |
| `UNVEIL_C` | macro | `headers/pledge.h:16` | `#define UNVEIL_C` |
| `UNVEIL_MAX` | macro | `headers/pledge.h:21` | `#define UNVEIL_MAX` |
| `UNVEIL_R` | macro | `headers/pledge.h:13` | `#define UNVEIL_R` |
| `UNVEIL_W` | macro | `headers/pledge.h:14` | `#define UNVEIL_W` |
| `UNVEIL_X` | macro | `headers/pledge.h:15` | `#define UNVEIL_X` |
| `pledge_active` | function | `headers/pledge.h:34` | `int pledge_active(void);` |
| `pledge_check` | function | `headers/pledge.h:31` | `int pledge_check(long n, long a1, long a2, long a3, long *ret);` |
| `pledge_exec` | function | `headers/pledge.h:26` | `void pledge_exec(int pid);` |
| `pledge_inherit` | function | `headers/pledge.h:24` | `void pledge_inherit(int child, int parent);` |
| `pledge_release` | function | `headers/pledge.h:25` | `void pledge_release(int pid);` |
| `sys_pledge` | function | `headers/pledge.h:40` | `long sys_pledge(long promises, long execpromises);` |
| `sys_unveil` | function | `headers/pledge.h:41` | `long sys_unveil(long path, long permissions);` |
| `unveil_check` | function | `headers/pledge.h:37` | `long unveil_check(const char *resolved, unsigned want);` |
| `NATIVE` | macro | `headers/pledge_calls.h:22` | `#define NATIVE(n)` |
| `NATIVE` | macro | `headers/pledge_calls.h:24` | `#define NATIVE(n)` |
| `NR_CLONE` | macro | `headers/pledge_calls.h:201` | `#define NR_CLONE` |
| `NR_CLONE` | macro | `headers/pledge_calls.h:212` | `#define NR_CLONE` |
| `NR_IOCTL` | macro | `headers/pledge_calls.h:199` | `#define NR_IOCTL` |
| `NR_IOCTL` | macro | `headers/pledge_calls.h:210` | `#define NR_IOCTL` |
| `NR_KILL` | macro | `headers/pledge_calls.h:202` | `#define NR_KILL` |
| `NR_KILL` | macro | `headers/pledge_calls.h:213` | `#define NR_KILL` |
| `NR_MMAP` | macro | `headers/pledge_calls.h:197` | `#define NR_MMAP` |
| `NR_MMAP` | macro | `headers/pledge_calls.h:208` | `#define NR_MMAP` |
| `NR_MPROTECT` | macro | `headers/pledge_calls.h:198` | `#define NR_MPROTECT` |
| `NR_MPROTECT` | macro | `headers/pledge_calls.h:209` | `#define NR_MPROTECT` |
| `NR_OPEN` | macro | `headers/pledge_calls.h:195` | `#define NR_OPEN` |
| `NR_OPEN` | macro | `headers/pledge_calls.h:206` | `#define NR_OPEN` |
| `NR_OPENAT` | macro | `headers/pledge_calls.h:196` | `#define NR_OPENAT` |
| `NR_OPENAT` | macro | `headers/pledge_calls.h:207` | `#define NR_OPENAT` |
| `NR_SOCKET` | macro | `headers/pledge_calls.h:200` | `#define NR_SOCKET` |
| `NR_SOCKET` | macro | `headers/pledge_calls.h:211` | `#define NR_SOCKET` |
| `NR_TGKILL` | macro | `headers/pledge_calls.h:203` | `#define NR_TGKILL` |
| `NR_TGKILL` | macro | `headers/pledge_calls.h:214` | `#define NR_TGKILL` |
| `NR_TKILL` | macro | `headers/pledge_calls.h:204` | `#define NR_TKILL` |
| `NR_TKILL` | macro | `headers/pledge_calls.h:215` | `#define NR_TKILL` |
| `PLEDGE_CALLS_H` | macro | `headers/pledge_calls.h:11` | `#define PLEDGE_CALLS_H` |
| `P_SOCKET` | macro | `headers/pledge_calls.h:27` | `#define P_SOCKET` |
| `pledge_call_t` | struct | `headers/pledge_calls.h:15` | `` |
| `PROC_SEC_ARGS_MAX` | macro | `headers/proc_sec.h:31` | `#define PROC_SEC_ARGS_MAX` |
| `PROC_SEC_H` | macro | `headers/proc_sec.h:13` | `#define PROC_SEC_H` |
| `SECCOMP_FILTERS_MAX` | macro | `headers/proc_sec.h:16` | `#define SECCOMP_FILTERS_MAX` |
| `SECCOMP_KILL_EXIT` | macro | `headers/proc_sec.h:20` | `#define SECCOMP_KILL_EXIT` |
| `it` | function | `headers/proc_sec.h:39` | `* the syscall must answer in *ret when a filter decided it (ERRNO, TRACE, * USER_NOTIF);` |
| `proc_sec_args` | function | `headers/proc_sec.h:36` | `unsigned proc_sec_args(int pid, char *out, unsigned cap);` |
| `proc_sec_exe` | function | `headers/proc_sec.h:28` | `const char *proc_sec_exe(int pid);` |
| `proc_sec_exec` | function | `headers/proc_sec.h:25` | `void proc_sec_exec(int pid);` |
| `proc_sec_filter` | function | `headers/proc_sec.h:42` | `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret);` |
| `proc_sec_inherit` | function | `headers/proc_sec.h:23` | `void proc_sec_inherit(int child, int parent);` |
| `proc_sec_prctl` | function | `headers/proc_sec.h:44` | `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5);` |
| `proc_sec_release` | function | `headers/proc_sec.h:24` | `void proc_sec_release(int pid);` |
| `proc_sec_seccomp` | function | `headers/proc_sec.h:45` | `long proc_sec_seccomp(long op, long flags, long uargs);` |
| `proc_sec_set_args` | function | `headers/proc_sec.h:34` | `void proc_sec_set_args(int pid, int argc, char *const *argv);` |
| `proc_sec_set_exe` | function | `headers/proc_sec.h:26` | `void proc_sec_set_exe(int pid, const char *resolved);` |
| `PROCFS_H` | macro | `headers/procfs.h:6` | `#define PROCFS_H` |
| `PROC_MAPS_LINE` | macro | `headers/procfs.h:11` | `#define PROC_MAPS_LINE` |
| `VMA_WALK_DEPTH` | macro | `headers/procfs.h:14` | `#define VMA_WALK_DEPTH` |
| `arch_proc_maps` | function | `headers/procfs.h:21` | `unsigned arch_proc_maps(char *buf, unsigned cap);` |
| `procfs_kfopen` | function | `headers/procfs.h:18` | `int procfs_kfopen(const char *path, int reading, KFILE **out);` |
| `set` | function | `headers/procfs.h:17` | `* 0 there and kerrno set (ENOENT, EACCES, ENOMEM);` |
| `PTY_CAP` | macro | `headers/pty.h:25` | `#define PTY_CAP` |
| `PTY_DEF_COLS` | macro | `headers/pty.h:37` | `#define PTY_DEF_COLS` |
| `PTY_DEF_ROWS` | macro | `headers/pty.h:38` | `#define PTY_DEF_ROWS` |
| `PTY_H` | macro | `headers/pty.h:14` | `#define PTY_H` |
| `PTY_INDEX_MAX` | macro | `headers/pty.h:34` | `#define PTY_INDEX_MAX` |
| `PTY_PAIRS` | macro | `headers/pty.h:22` | `#define PTY_PAIRS` |
| `PTY_PATH_MASTER` | macro | `headers/pty.h:28` | `#define PTY_PATH_MASTER` |
| `PTY_PATH_SLAVE` | macro | `headers/pty.h:31` | `#define PTY_PATH_SLAVE` |
| `fits` | function | `headers/pty.h:64` | `* in which case it stores what fits (0 with kerrno EAGAIN, or EPIPE when * the peer end is closed). */ unsigned long...` |
| `kfile` | struct | `headers/pty.h:18` | `` |
| `needs` | function | `headers/pty.h:74` | `* the master requests a multiplexer needs (TIOCGPTN, TIOCSPTLCK, * TIOCGWINSZ, FIONREAD). Returns 0, or a negative...` |
| `pty_at_eof` | function | `headers/pty.h:85` | `int pty_at_eof(const struct kfile *f);` |
| `pty_init` | function | `headers/pty.h:41` | `void pty_init(void);` |
| `pty_is_master` | function | `headers/pty.h:52` | `int pty_is_master(const struct kfile *f);` |
| `pty_is_pty` | function | `headers/pty.h:49` | `int pty_is_pty(const struct kfile *f);` |
| `pty_kfopen` | function | `headers/pty.h:46` | `int pty_kfopen(const char *path, struct kfile **out);` |
| `pty_poll` | function | `headers/pty.h:70` | `int pty_poll(struct kfile *f);` |
| `pty_read` | function | `headers/pty.h:59` | `unsigned long pty_read(struct kfile *f, void *buf, unsigned long n);` |
| `pty_readable` | function | `headers/pty.h:79` | `int pty_readable(const struct kfile *f);` |
| `pty_release` | function | `headers/pty.h:88` | `void pty_release(struct kfile *f);` |
| `QGA_BAUD_DIVISOR` | macro | `headers/qga.h:25` | `#define QGA_BAUD_DIVISOR` |
| `QGA_COM2_BASE` | macro | `headers/qga.h:5` | `#define QGA_COM2_BASE` |
| `QGA_COM2_IRQ` | macro | `headers/qga.h:6` | `#define QGA_COM2_IRQ` |
| `QGA_FILE_MAX` | macro | `headers/qga.h:46` | `#define QGA_FILE_MAX` |
| `QGA_FILE_READ_MAX` | macro | `headers/qga.h:34` | `#define QGA_FILE_READ_MAX` |
| `QGA_H` | macro | `headers/qga.h:2` | `#define QGA_H` |
| `QGA_KEY_MAX` | macro | `headers/qga.h:38` | `#define QGA_KEY_MAX` |
| `QGA_LINE_MAX` | macro | `headers/qga.h:30` | `#define QGA_LINE_MAX` |
| `QGA_MAX_DEPTH` | macro | `headers/qga.h:42` | `#define QGA_MAX_DEPTH` |
| `QGA_MAX_PAIRS` | macro | `headers/qga.h:37` | `#define QGA_MAX_PAIRS` |
| `QGA_RESP_MAX` | macro | `headers/qga.h:31` | `#define QGA_RESP_MAX` |
| `QGA_STR_MAX` | macro | `headers/qga.h:39` | `#define QGA_STR_MAX` |
| `QGA_UART_DLL` | macro | `headers/qga.h:11` | `#define QGA_UART_DLL` |
| `QGA_UART_DLM` | macro | `headers/qga.h:12` | `#define QGA_UART_DLM` |
| `QGA_UART_FCR` | macro | `headers/qga.h:14` | `#define QGA_UART_FCR` |
| `QGA_UART_FCR_CFG` | macro | `headers/qga.h:22` | `#define QGA_UART_FCR_CFG` |
| `QGA_UART_IER` | macro | `headers/qga.h:13` | `#define QGA_UART_IER` |
| `QGA_UART_LCR` | macro | `headers/qga.h:15` | `#define QGA_UART_LCR` |
| `QGA_UART_LCR_8N1` | macro | `headers/qga.h:21` | `#define QGA_UART_LCR_8N1` |
| `QGA_UART_LCR_DLAB` | macro | `headers/qga.h:20` | `#define QGA_UART_LCR_DLAB` |
| `QGA_UART_LSR` | macro | `headers/qga.h:16` | `#define QGA_UART_LSR` |
| `QGA_UART_LSR_RX_RDY` | macro | `headers/qga.h:19` | `#define QGA_UART_LSR_RX_RDY` |
| `QGA_UART_LSR_TX_RDY` | macro | `headers/qga.h:18` | `#define QGA_UART_LSR_TX_RDY` |
| `QGA_UART_MCR` | macro | `headers/qga.h:17` | `#define QGA_UART_MCR` |
| `QGA_UART_MCR_CFG` | macro | `headers/qga.h:23` | `#define QGA_UART_MCR_CFG` |
| `QGA_UART_RBR` | macro | `headers/qga.h:10` | `#define QGA_UART_RBR` |
| `QGA_UART_THR` | macro | `headers/qga.h:9` | `#define QGA_UART_THR` |
| `qga_init` | function | `headers/qga.h:48` | `void qga_init(void);` |
| `qga_poll` | function | `headers/qga.h:49` | `void qga_poll(void);` |
| `RANDMIX_H` | macro | `headers/randmix.h:2` | `#define RANDMIX_H` |
| `source` | function | `headers/randmix.h:11` | `* source (all-zero seed) still walks, because the increment is inside  * the mixer, not in the ca...` |
| `RCU_CB_MAX` | macro | `headers/rcu.h:42` | `#define RCU_CB_MAX` |
| `RCU_ERR_FULL` | macro | `headers/rcu.h:46` | `#define RCU_ERR_FULL` |
| `RCU_ERR_TIMEOUT` | macro | `headers/rcu.h:47` | `#define RCU_ERR_TIMEOUT` |
| `RCU_H` | macro | `headers/rcu.h:2` | `#define RCU_H` |
| `RCU_OK` | macro | `headers/rcu.h:45` | `#define RCU_OK` |
| `RCU_SYNC_SPINS` | macro | `headers/rcu.h:43` | `#define RCU_SYNC_SPINS` |
| `rcu_call` | function | `headers/rcu.h:56` | `long rcu_call(rcu_cb_t fn, void *arg);` |
| `rcu_deref` | function | `headers/rcu.h:54` | `void *rcu_deref(void *volatile *pp);` |
| `rcu_init` | function | `headers/rcu.h:51` | `void rcu_init(void);` |
| `rcu_note_idle` | function | `headers/rcu.h:58` | `void rcu_note_idle(int cpu);` |
| `rcu_note_tick` | function | `headers/rcu.h:57` | `void rcu_note_tick(int cpu);` |
| `rcu_poll` | function | `headers/rcu.h:59` | `void rcu_poll(void);` |
| `rcu_publish` | function | `headers/rcu.h:55` | `void rcu_publish(void *volatile *pp, void *v);` |
| `rcu_read_lock` | function | `headers/rcu.h:52` | `void rcu_read_lock(void);` |
| `rcu_read_unlock` | function | `headers/rcu.h:53` | `void rcu_read_unlock(void);` |
| `rcu_synchronize` | function | `headers/rcu.h:60` | `long rcu_synchronize(void);` |
| `retirement` | function | `headers/rcu.h:30` | `* retirement (the writer keeps ownership) instead of dropping the free. * Callbacks run in tick context with...` |
| `RTC_H` | macro | `headers/rtc.h:2` | `#define RTC_H` |
| `rtc_civil_from_days` | function | `headers/rtc.h:30` | `static inline void rtc_civil_from_days(long days, int *y, int *m, int *d)` |
| `rtc_days_from_civil` | function | `headers/rtc.h:18` | `static inline long rtc_days_from_civil(long y, long m, long d)` |
| `rtc_read_date` | function | `headers/rtc.h:11` | `int rtc_read_date(int *year, int *mon, int *day);` |
| `rtc_read_tod` | function | `headers/rtc.h:4` | `int rtc_read_tod(int *hour, int *min, int *sec);` |
| `rtc_wall_seconds` | function | `headers/rtc.h:43` | `int rtc_wall_seconds(unsigned long *out);` |
| `suite` | function | `headers/rtc.h:15` | `* host suite (tests/test_rtc.c);` |
| `SANITIZE_COPY_IN` | macro | `headers/sanitize.h:49` | `#define SANITIZE_COPY_IN(kbuf, uptr, count, elemsz)` |
| `SANITIZE_H` | macro | `headers/sanitize.h:2` | `#define SANITIZE_H` |
| `SANITIZE_LEN_NEG` | macro | `headers/sanitize.h:32` | `#define SANITIZE_LEN_NEG(var)` |
| `SANITIZE_RANGE` | macro | `headers/sanitize.h:37` | `#define SANITIZE_RANGE(ptr, len)` |
| `SANITIZE_STR` | macro | `headers/sanitize.h:43` | `#define SANITIZE_STR(ptr, maxlen)` |
| `SB16_ARM_PERIOD_MS` | macro | `headers/sb16.h:36` | `#define SB16_ARM_PERIOD_MS` |
| `SB16_H` | macro | `headers/sb16.h:2` | `#define SB16_H` |
| `SB16_PCM_BUF` | macro | `headers/sb16.h:32` | `#define SB16_PCM_BUF` |
| `SB16_PCM_RATE` | macro | `headers/sb16.h:33` | `#define SB16_PCM_RATE` |
| `SB16_RING_CAP` | macro | `headers/sb16.h:35` | `#define SB16_RING_CAP` |
| `SB16_SLOTS` | macro | `headers/sb16.h:34` | `#define SB16_SLOTS` |
| `SB16_STREAMS` | macro | `headers/sb16.h:42` | `#define SB16_STREAMS` |
| `SB16_STREAM_BUF` | macro | `headers/sb16.h:43` | `#define SB16_STREAM_BUF` |
| `sb16_counters` | function | `headers/sb16.h:93` | `void sb16_counters(sb16_counters_t *out);` |
| `sb16_counters_t` | struct | `headers/sb16.h:55` | `` |
| `sb16_init` | function | `headers/sb16.h:65` | `int sb16_init(void);` |
| `sb16_irq` | function | `headers/sb16.h:68` | `void sb16_irq(void);` |
| `sb16_legacy_busy` | function | `headers/sb16.h:91` | `int sb16_legacy_busy(void);` |
| `sb16_mode_active` | function | `headers/sb16.h:86` | `int sb16_mode_active(void);` |
| `sb16_pcm_close` | function | `headers/sb16.h:75` | `void sb16_pcm_close(void);` |
| `sb16_pcm_open` | function | `headers/sb16.h:73` | `void sb16_pcm_open(void);` |
| `sb16_pcm_submit` | function | `headers/sb16.h:74` | `int sb16_pcm_submit(const unsigned char *pcm, unsigned len);` |
| `sb16_poll` | function | `headers/sb16.h:69` | `void sb16_poll(void);` |
| `sb16_present` | function | `headers/sb16.h:66` | `int sb16_present(void);` |
| `sb16_pump` | function | `headers/sb16.h:76` | `void sb16_pump(void);` |
| `sb16_ring_free` | function | `headers/sb16.h:85` | `unsigned sb16_ring_free(void);` |
| `sb16_stream_close` | function | `headers/sb16.h:80` | `void sb16_stream_close(int id);` |
| `sb16_stream_count` | function | `headers/sb16.h:83` | `int sb16_stream_count(void);` |
| `sb16_stream_open` | function | `headers/sb16.h:79` | `int sb16_stream_open(void);` |
| `sb16_stream_submit` | function | `headers/sb16.h:81` | `int sb16_stream_submit(int id, const unsigned char *pcm, unsigned len);` |
| `sb16_stream_t` | struct | `headers/sb16.h:46` | `` |
| `sb16_stream_volume` | function | `headers/sb16.h:82` | `void sb16_stream_volume(int id, unsigned char vol);` |
| `sb16_tone` | function | `headers/sb16.h:67` | `void sb16_tone(unsigned freq);` |
| `BOOT_CPU` | macro | `headers/sched.h:40` | `#define BOOT_CPU` |
| `CLONE_FILES` | macro | `headers/sched.h:266` | `#define CLONE_FILES` |
| `CLONE_VM` | macro | `headers/sched.h:265` | `#define CLONE_VM` |
| `CTX_RBP_OFF` | macro | `headers/sched.h:54` | `#define CTX_RBP_OFF` |
| `CTX_RFLAGS_OFF` | macro | `headers/sched.h:57` | `#define CTX_RFLAGS_OFF` |
| `CTX_RIP_OFF` | macro | `headers/sched.h:55` | `#define CTX_RIP_OFF` |
| `CTX_RSP_OFF` | macro | `headers/sched.h:56` | `#define CTX_RSP_OFF` |
| `DESKTOP_TICK_INTERVAL` | macro | `headers/sched.h:382` | `#define DESKTOP_TICK_INTERVAL` |
| `EXECVE_MAX_ARG` | macro | `headers/sched.h:517` | `#define EXECVE_MAX_ARG` |
| `EXECVE_MAX_ARGS` | macro | `headers/sched.h:516` | `#define EXECVE_MAX_ARGS` |
| `FPU_MXCSR_DEFAULT` | macro | `headers/sched.h:227` | `#define FPU_MXCSR_DEFAULT` |
| `FPU_MXCSR_OFF` | macro | `headers/sched.h:226` | `#define FPU_MXCSR_OFF` |
| `FPU_SAVE_SZ` | macro | `headers/sched.h:225` | `#define FPU_SAVE_SZ` |
| `LINUX_CLONE_CHILD_CLEARTID` | macro | `headers/sched.h:282` | `#define LINUX_CLONE_CHILD_CLEARTID` |
| `LINUX_CLONE_CHILD_SETTID` | macro | `headers/sched.h:285` | `#define LINUX_CLONE_CHILD_SETTID` |
| `LINUX_CLONE_DETACHED` | macro | `headers/sched.h:283` | `#define LINUX_CLONE_DETACHED` |
| `LINUX_CLONE_FILES` | macro | `headers/sched.h:271` | `#define LINUX_CLONE_FILES` |
| `LINUX_CLONE_FORK_OK` | macro | `headers/sched.h:296` | `#define LINUX_CLONE_FORK_OK` |
| `LINUX_CLONE_FS` | macro | `headers/sched.h:270` | `#define LINUX_CLONE_FS` |
| `LINUX_CLONE_IO` | macro | `headers/sched.h:287` | `#define LINUX_CLONE_IO` |
| `LINUX_CLONE_NEWNS` | macro | `headers/sched.h:278` | `#define LINUX_CLONE_NEWNS` |
| `LINUX_CLONE_NEWNS_MASK` | macro | `headers/sched.h:286` | `#define LINUX_CLONE_NEWNS_MASK` |
| `LINUX_CLONE_PARENT` | macro | `headers/sched.h:276` | `#define LINUX_CLONE_PARENT` |
| `LINUX_CLONE_PARENT_SETTID` | macro | `headers/sched.h:281` | `#define LINUX_CLONE_PARENT_SETTID` |
| `LINUX_CLONE_PIDFD` | macro | `headers/sched.h:273` | `#define LINUX_CLONE_PIDFD` |
| `LINUX_CLONE_PTRACE` | macro | `headers/sched.h:274` | `#define LINUX_CLONE_PTRACE` |
| `LINUX_CLONE_SETTLS` | macro | `headers/sched.h:280` | `#define LINUX_CLONE_SETTLS` |
| `LINUX_CLONE_SIGHAND` | macro | `headers/sched.h:272` | `#define LINUX_CLONE_SIGHAND` |
| `LINUX_CLONE_SIGNAL_MASK` | macro | `headers/sched.h:268` | `#define LINUX_CLONE_SIGNAL_MASK` |
| `LINUX_CLONE_SYSVSEM` | macro | `headers/sched.h:279` | `#define LINUX_CLONE_SYSVSEM` |
| `LINUX_CLONE_THREAD` | macro | `headers/sched.h:277` | `#define LINUX_CLONE_THREAD` |
| `LINUX_CLONE_THREAD_OK` | macro | `headers/sched.h:291` | `#define LINUX_CLONE_THREAD_OK` |
| `LINUX_CLONE_UNTRACED` | macro | `headers/sched.h:284` | `#define LINUX_CLONE_UNTRACED` |
| `LINUX_CLONE_VFORK` | macro | `headers/sched.h:275` | `#define LINUX_CLONE_VFORK` |
| `LINUX_CLONE_VM` | macro | `headers/sched.h:269` | `#define LINUX_CLONE_VM` |
| `LINUX_P_ALL` | macro | `headers/sched.h:554` | `#define LINUX_P_ALL` |
| `LINUX_P_PGID` | macro | `headers/sched.h:556` | `#define LINUX_P_PGID` |
| `LINUX_P_PID` | macro | `headers/sched.h:555` | `#define LINUX_P_PID` |
| `LINUX_P_PIDFD` | macro | `headers/sched.h:557` | `#define LINUX_P_PIDFD` |
| `LINUX_SIGCHLD` | macro | `headers/sched.h:288` | `#define LINUX_SIGCHLD` |
| `LINUX_WCONTINUED` | macro | `headers/sched.h:549` | `#define LINUX_WCONTINUED` |
| `LINUX_WEXITED` | macro | `headers/sched.h:551` | `#define LINUX_WEXITED` |
| `LINUX_WNOHANG` | macro | `headers/sched.h:543` | `#define LINUX_WNOHANG` |
| `LINUX_WNOWAIT` | macro | `headers/sched.h:552` | `#define LINUX_WNOWAIT` |
| `LINUX_WSTOPPED` | macro | `headers/sched.h:553` | `#define LINUX_WSTOPPED` |
| `LINUX_WUNTRACED` | macro | `headers/sched.h:548` | `#define LINUX_WUNTRACED` |
| `MAX_CPUS` | macro | `headers/sched.h:39` | `#define MAX_CPUS` |
| `MAX_PROCS` | macro | `headers/sched.h:33` | `#define MAX_PROCS` |
| `NAP_IO` | macro | `headers/sched.h:181` | `#define NAP_IO` |
| `NAP_TIME` | macro | `headers/sched.h:182` | `#define NAP_TIME` |
| `NICE_DEFAULT` | macro | `headers/sched.h:254` | `#define NICE_DEFAULT` |
| `NICE_MAX` | macro | `headers/sched.h:253` | `#define NICE_MAX` |
| `NICE_MIN` | macro | `headers/sched.h:252` | `#define NICE_MIN` |
| `PROC_BLOCKED` | macro | `headers/sched.h:21` | `#define PROC_BLOCKED` |
| `PROC_CWD_LEN` | macro | `headers/sched.h:36` | `#define PROC_CWD_LEN` |
| `PROC_FPU_OFF` | macro | `headers/sched.h:215` | `#define PROC_FPU_OFF` |
| `PROC_FREE` | macro | `headers/sched.h:18` | `#define PROC_FREE` |
| `PROC_FSBASE_OFF` | macro | `headers/sched.h:223` | `#define PROC_FSBASE_OFF` |
| `PROC_KSTACK_OFF` | macro | `headers/sched.h:210` | `#define PROC_KSTACK_OFF` |
| `PROC_KSTACK_SZ` | macro | `headers/sched.h:35` | `#define PROC_KSTACK_SZ` |
| `PROC_PID_OFF` | macro | `headers/sched.h:222` | `#define PROC_PID_OFF` |
| `PROC_READY` | macro | `headers/sched.h:19` | `#define PROC_READY` |
| `PROC_RUNNING` | macro | `headers/sched.h:20` | `#define PROC_RUNNING` |
| `PROC_STOPPED` | macro | `headers/sched.h:30` | `#define PROC_STOPPED` |
| `PROC_SWITCHING` | macro | `headers/sched.h:26` | `#define PROC_SWITCHING` |
| `PROC_T_SIZE` | macro | `headers/sched.h:175` | `#define PROC_T_SIZE` |
| `PROC_UMASK_DEFAULT` | macro | `headers/sched.h:34` | `#define PROC_UMASK_DEFAULT` |
| `PROC_ZOMBIE` | macro | `headers/sched.h:22` | `#define PROC_ZOMBIE` |
| `RLIM_AS` | macro | `headers/sched.h:247` | `#define RLIM_AS` |
| `RLIM_CPU` | macro | `headers/sched.h:248` | `#define RLIM_CPU` |
| `RLIM_EXIT_CPU` | macro | `headers/sched.h:250` | `#define RLIM_EXIT_CPU` |
| `RLIM_NOFILE` | macro | `headers/sched.h:249` | `#define RLIM_NOFILE` |
| `RLIM_OP_GET` | macro | `headers/sched.h:246` | `#define RLIM_OP_GET` |
| `RLIM_OP_SET` | macro | `headers/sched.h:245` | `#define RLIM_OP_SET` |
| `SCHED_BASE_QUANTUM` | macro | `headers/sched.h:259` | `#define SCHED_BASE_QUANTUM` |
| `SCHED_H` | macro | `headers/sched.h:2` | `#define SCHED_H` |
| `SCHED_NICE_MULT_CHARGE` | macro | `headers/sched.h:261` | `#define SCHED_NICE_MULT_CHARGE` |
| `SCHED_NICE_MULT_KEY` | macro | `headers/sched.h:260` | `#define SCHED_NICE_MULT_KEY` |
| `SCHED_NICE_OFFSET` | macro | `headers/sched.h:262` | `#define SCHED_NICE_OFFSET` |
| `SECCOMP_MAX` | macro | `headers/sched.h:232` | `#define SECCOMP_MAX` |
| `SECCOMP_MIN` | macro | `headers/sched.h:231` | `#define SECCOMP_MIN` |
| `SECCOMP_OP_ALLOW_ONE` | macro | `headers/sched.h:237` | `#define SECCOMP_OP_ALLOW_ONE` |
| `SECCOMP_OP_DENY_ALL` | macro | `headers/sched.h:238` | `#define SECCOMP_OP_DENY_ALL` |
| `SECCOMP_OP_DENY_ONE` | macro | `headers/sched.h:236` | `#define SECCOMP_OP_DENY_ONE` |
| `SECCOMP_WORDS` | macro | `headers/sched.h:233` | `#define SECCOMP_WORDS` |
| `TSS_SEL` | macro | `headers/sched.h:442` | `#define TSS_SEL(cpu)` |
| `USER_FAULT_SIGNAL` | macro | `headers/sched.h:512` | `#define USER_FAULT_SIGNAL` |
| `WAITPID_EINTR` | macro | `headers/sched.h:544` | `#define WAITPID_EINTR` |
| `WAITPID_NOCHILD` | macro | `headers/sched.h:550` | `#define WAITPID_NOCHILD` |
| `WAITPID_NONE` | macro | `headers/sched.h:540` | `#define WAITPID_NONE` |
| `WAIT_KIND_CONTINUED` | macro | `headers/sched.h:547` | `#define WAIT_KIND_CONTINUED` |
| `WAIT_KIND_NONE` | macro | `headers/sched.h:545` | `#define WAIT_KIND_NONE` |
| `WAIT_KIND_STOPPED` | macro | `headers/sched.h:546` | `#define WAIT_KIND_STOPPED` |
| `__attribute__` | function | `headers/sched.h:445` | `typedef struct __attribute__((packed))` |
| `ap_idle_proc` | variable | `headers/sched.h:426` | `extern proc_t ap_idle_proc[MAX_CPUS];` |
| `aslr_brk_pages` | function | `headers/sched.h:524` | `unsigned long aslr_brk_pages(void);` |
| `aslr_dyn_base` | function | `headers/sched.h:526` | `unsigned long aslr_dyn_base(void);` |
| `aslr_mmap_pages` | function | `headers/sched.h:525` | `unsigned long aslr_mmap_pages(void);` |
| `aslr_stack_bytes` | function | `headers/sched.h:523` | `unsigned long aslr_stack_bytes(void);` |
| `bsp_idtr` | variable | `headers/sched.h:446` | `extern idtr_t bsp_idtr;` |
| `bytes` | function | `headers/sched.h:241` | `* RLIM_AS total user bytes (brk growth + mmap) beyond the load base * RLIM_CPU timer ticks of CPU time, then...` |
| `caller` | function | `headers/sched.h:580` | `* caller (shell mrun) reaps it with do_waitpid. Returns pid or -1. * Programs using mmap/VMA or expecting a shared...` |
| `cpu` | struct | `headers/sched.h:336` | `` |
| `cpu_count` | variable | `headers/sched.h:363` | `extern int cpu_count;` |
| `cpu_idle_ticks` | variable | `headers/sched.h:434` | `extern volatile unsigned long cpu_idle_ticks[MAX_CPUS];` |
| `cpus` | variable | `headers/sched.h:362` | `extern cpu_t cpus[MAX_CPUS];` |
| `cred_group_apply` | function | `headers/sched.h:204` | `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t *old_id);` |
| `cred_group_get` | function | `headers/sched.h:207` | `void cred_group_get(cred_t *out);` |
| `cred_group_setgroups` | function | `headers/sched.h:206` | `int cred_group_setgroups(uint32_t n, const uint32_t *list);` |
| `ctx_regs_t` | struct | `headers/sched.h:43` | `` |
| `current_pid` | macro | `headers/sched.h:378` | `#define current_pid` |
| `cvm_foreground_active` | variable | `headers/sched.h:406` | `extern volatile int cvm_foreground_active;` |
| `do_clone` | function | `headers/sched.h:483` | `long do_clone(long flags, long newsp);` |
| `do_execve` | function | `headers/sched.h:532` | `long do_execve(char *kpath, int kargc, char **kargv);` |
| `do_exit` | function | `headers/sched.h:482` | `void do_exit(int code);` |
| `do_fork` | function | `headers/sched.h:484` | `long do_fork(void);` |
| `do_fork_ex` | function | `headers/sched.h:485` | `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid);` |
| `do_getpgid` | function | `headers/sched.h:567` | `int do_getpgid(int pid);` |
| `do_getsid` | function | `headers/sched.h:570` | `int do_getsid(int pid);` |
| `do_group_exit` | function | `headers/sched.h:488` | `void do_group_exit(int code);` |
| `do_kill` | function | `headers/sched.h:562` | `int do_kill(int pid);` |
| `do_kill_code` | function | `headers/sched.h:492` | `int do_kill_code(int pid, int code);` |
| `do_linux_clone` | function | `headers/sched.h:486` | `long do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid, unsigned long ctid, unsigned long...` |
| `do_setpgid` | function | `headers/sched.h:568` | `int do_setpgid(int pid, int pgid);` |
| `do_setsid` | function | `headers/sched.h:569` | `int do_setsid(void);` |
| `do_thread_spawn` | function | `headers/sched.h:533` | `long do_thread_spawn(unsigned long fn, unsigned long stack, unsigned long arg);` |
| `do_waitid_linux` | function | `headers/sched.h:560` | `int do_waitid_linux(int idtype, long id, int options, int *found, int *kind, int *code, unsigned int *uid, unsigned...` |
| `do_waitpid` | function | `headers/sched.h:535` | `int do_waitpid(int pid);` |
| `do_waitpid_linux` | function | `headers/sched.h:558` | `int do_waitpid_linux(int pid, int options, int *found, int *kind, unsigned long *cpu_out);` |
| `do_waitpid_nb` | function | `headers/sched.h:536` | `int do_waitpid_nb(int pid);` |
| `entry` | function | `headers/sched.h:195` | `* private view with one KFILE ref per live entry (0 on OOM), release * drops the view at reap, cloexec closes marked...` |
| `failure` | function | `headers/sched.h:531` | `* failure (negative errno);` |
| `first` | function | `headers/sched.h:300` | `* address first (SYSCALL_FRAME_WORDS in syscall_asm.h). It ends exactly at * the saved top (sc_top_save[pid]);` |
| `fork_child_settid` | function | `headers/sched.h:513` | `void fork_child_settid(void);` |
| `gdb_dump_report` | function | `headers/sched.h:454` | `void gdb_dump_report(unsigned long addr, unsigned long len);` |
| `gdb_regs_report` | function | `headers/sched.h:453` | `void gdb_regs_report(int pid);` |
| `group` | function | `headers/sched.h:117` | `* process is its own group (tgid == pid);` |
| `idle_rest` | function | `headers/sched.h:192` | `int idle_rest(int (*pending)(void));` |
| `io_event_nap` | function | `headers/sched.h:185` | `void io_event_nap(unsigned seq);` |
| `io_event_post` | function | `headers/sched.h:184` | `void io_event_post(void);` |
| `io_event_seq` | function | `headers/sched.h:183` | `unsigned io_event_seq(void);` |
| `irqstat_report` | function | `headers/sched.h:452` | `void irqstat_report(void);` |
| `isr_cnt_kbd` | variable | `headers/sched.h:455` | `extern volatile unsigned long isr_cnt_kbd;` |
| `isr_cnt_mouse` | variable | `headers/sched.h:456` | `extern volatile unsigned long isr_cnt_mouse;` |
| `isr_cnt_sb16` | variable | `headers/sched.h:457` | `extern volatile unsigned long isr_cnt_sb16;` |
| `kfd_view_cloexec` | function | `headers/sched.h:208` | `void kfd_view_cloexec(void);` |
| `kfd_view_copy` | function | `headers/sched.h:198` | `int kfd_view_copy(proc_t *child, proc_t *parent);` |
| `kfd_view_release` | function | `headers/sched.h:199` | `void kfd_view_release(proc_t *p);` |
| `kfd_view_root` | function | `headers/sched.h:209` | `kfd_view_t *kfd_view_root(void);` |
| `kfd_view_t` | type_alias | `headers/sched.h:12` | `typedef struct kfd_view kfd_view_t;` |
| `kstack_report` | function | `headers/sched.h:450` | `void kstack_report(void);` |
| `limit` | type_alias | `headers/sched.h:445` | `typedef struct __attribute__((packed)) { uint16_t limit;` |
| `mm_view_claim_current` | function | `headers/sched.h:491` | `void mm_view_claim_current(void);` |
| `proc_count` | variable | `headers/sched.h:400` | `extern int proc_count;` |
| `proc_create` | function | `headers/sched.h:460` | `int proc_create(const char *name, int parent_pid);` |
| `proc_get` | function | `headers/sched.h:461` | `proc_t *proc_get(int pid);` |
| `proc_group_of` | function | `headers/sched.h:490` | `int proc_group_of(int pid);` |
| `proc_t` | struct | `headers/sched.h:60` | `` |
| `procs` | variable | `headers/sched.h:399` | `extern proc_t procs[MAX_PROCS];` |
| `pt_clone_user` | function | `headers/sched.h:574` | `uint64_t pt_clone_user(uint64_t parent_cr3);` |
| `pt_free_user` | function | `headers/sched.h:575` | `void pt_free_user(uint64_t cr3);` |
| `resume_iretq` | function | `headers/sched.h:480` | `void resume_iretq(void);` |
| `rlimit_cpu_exceeded` | function | `headers/sched.h:469` | `int rlimit_cpu_exceeded(int pid);` |
| `rlimit_cpu_tick` | function | `headers/sched.h:470` | `void rlimit_cpu_tick(int pid);` |
| `sched_idle_on_kernel_cr3` | function | `headers/sched.h:429` | `int sched_idle_on_kernel_cr3(int cpu);` |
| `sched_init` | function | `headers/sched.h:449` | `void sched_init(void);` |
| `sched_lock` | variable | `headers/sched.h:407` | `extern spinlock_t sched_lock;` |
| `sched_ready` | variable | `headers/sched.h:408` | `extern volatile int sched_ready;` |
| `sched_set_nice` | function | `headers/sched.h:463` | `int sched_set_nice(int pid, int nice);` |
| `schedtop_report` | function | `headers/sched.h:451` | `void schedtop_report(void);` |
| `schedule` | function | `headers/sched.h:462` | `void schedule(void);` |
| `seccomp_allow_one` | function | `headers/sched.h:465` | `int seccomp_allow_one(int pid, int n);` |
| `seccomp_denied` | function | `headers/sched.h:467` | `int seccomp_denied(int pid, int n);` |
| `seccomp_deny_all` | function | `headers/sched.h:466` | `int seccomp_deny_all(int pid);` |
| `seccomp_deny_one` | function | `headers/sched.h:464` | `int seccomp_deny_one(int pid, int n);` |
| `seccomp_mask_word` | function | `headers/sched.h:468` | `unsigned long seccomp_mask_word(int pid, int word);` |
| `shell_nchildren` | function | `headers/sched.h:539` | `int shell_nchildren(void);` |
| `shell_reap_nb` | function | `headers/sched.h:537` | `int shell_reap_nb(int *pid_out, int *code_out);` |
| `shell_reap_one` | function | `headers/sched.h:538` | `int shell_reap_one(int pid, int *code_out);` |
| `signal_blocked_set` | function | `headers/sched.h:502` | `int signal_blocked_set(uint64_t mask, uint64_t *oldmask);` |
| `signal_deliver_at_return` | function | `headers/sched.h:506` | `void signal_deliver_at_return(void);` |
| `signal_notify_locked` | function | `headers/sched.h:505` | `void signal_notify_locked(proc_t *parent, int sig);` |
| `signal_pending_current` | function | `headers/sched.h:501` | `int signal_pending_current(void);` |
| `signal_pending_locked` | function | `headers/sched.h:504` | `int signal_pending_locked(const proc_t *p);` |
| `signal_send` | function | `headers/sched.h:499` | `int signal_send(int pid, int sig);` |
| `signal_send_pgrp` | function | `headers/sched.h:500` | `int signal_send_pgrp(int pgid, int sig);` |
| `sigstate` | struct | `headers/sched.h:15` | `` |
| `sigstate_exec` | function | `headers/sched.h:498` | `void sigstate_exec(struct sigstate *st);` |
| `sigstate_fork` | function | `headers/sched.h:495` | `struct sigstate *sigstate_fork(struct sigstate *parent);` |
| `sigstate_release` | function | `headers/sched.h:497` | `void sigstate_release(struct sigstate *st);` |
| `sigstate_share` | function | `headers/sched.h:496` | `struct sigstate *sigstate_share(struct sigstate *parent);` |
| `smp_ap_idle_loop` | function | `headers/sched.h:459` | `void smp_ap_idle_loop(void);` |
| `smp_dbg_bad_gs` | variable | `headers/sched.h:437` | `extern volatile unsigned smp_dbg_bad_gs;` |
| `smp_dispatches` | variable | `headers/sched.h:430` | `extern volatile unsigned long smp_dispatches[MAX_CPUS];` |
| `smp_idle_polls` | variable | `headers/sched.h:431` | `extern volatile unsigned long smp_idle_polls[MAX_CPUS];` |
| `switch_save_only` | function | `headers/sched.h:473` | `void switch_save_only(proc_t *prev);` |
| `switch_to` | function | `headers/sched.h:471` | `void switch_to(proc_t *prev, proc_t *next);` |
| `switch_to_notrap` | function | `headers/sched.h:472` | `void switch_to_notrap(proc_t *prev, proc_t *next);` |
| `sys_linux_sigaction` | function | `headers/sched.h:507` | `long sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_sigaltstack` | function | `headers/sched.h:508` | `long sys_linux_sigaltstack(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_sigprocmask` | function | `headers/sched.h:509` | `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_sigreturn` | function | `headers/sched.h:510` | `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_ticks` | variable | `headers/sched.h:401` | `extern volatile uint64_t sys_ticks;` |
| `syscall_frame_current` | function | `headers/sched.h:313` | `const syscall_frame_t *syscall_frame_current(void);` |
| `syscall_frame_t` | struct | `headers/sched.h:303` | `` |
| `tick_nap` | function | `headers/sched.h:187` | `void tick_nap(void);` |
| `timer_tick` | function | `headers/sched.h:571` | `void timer_tick(void);` |
| `tss_init_ap` | function | `headers/sched.h:458` | `void tss_init_ap(int cpu);` |
| `user_program_active` | variable | `headers/sched.h:402` | `extern volatile int user_program_active;` |
| `wake_child_waiters_locked` | function | `headers/sched.h:176` | `void wake_child_waiters_locked(int parent);` |
| `yield` | function | `headers/sched.h:481` | `void yield(void);` |
| `SBPF_A` | macro | `headers/seccomp_bpf.h:86` | `#define SBPF_A` |
| `SBPF_ABS` | macro | `headers/seccomp_bpf.h:65` | `#define SBPF_ABS` |
| `SBPF_ADD` | macro | `headers/seccomp_bpf.h:68` | `#define SBPF_ADD` |
| `SBPF_ALU` | macro | `headers/seccomp_bpf.h:59` | `#define SBPF_ALU` |
| `SBPF_AND` | macro | `headers/seccomp_bpf.h:73` | `#define SBPF_AND` |
| `SBPF_AUDIT_ARCH_AARCH64` | macro | `headers/seccomp_bpf.h:50` | `#define SBPF_AUDIT_ARCH_AARCH64` |
| `SBPF_AUDIT_ARCH_RISCV64` | macro | `headers/seccomp_bpf.h:51` | `#define SBPF_AUDIT_ARCH_RISCV64` |
| `SBPF_AUDIT_ARCH_X86_64` | macro | `headers/seccomp_bpf.h:49` | `#define SBPF_AUDIT_ARCH_X86_64` |
| `SBPF_CLASS` | macro | `headers/seccomp_bpf.h:54` | `#define SBPF_CLASS(c)` |
| `SBPF_DATA_SIZE` | macro | `headers/seccomp_bpf.h:31` | `#define SBPF_DATA_SIZE` |
| `SBPF_DIV` | macro | `headers/seccomp_bpf.h:71` | `#define SBPF_DIV` |
| `SBPF_ERR_INVALID` | macro | `headers/seccomp_bpf.h:35` | `#define SBPF_ERR_INVALID` |
| `SBPF_IMM` | macro | `headers/seccomp_bpf.h:64` | `#define SBPF_IMM` |
| `SBPF_JA` | macro | `headers/seccomp_bpf.h:79` | `#define SBPF_JA` |
| `SBPF_JEQ` | macro | `headers/seccomp_bpf.h:80` | `#define SBPF_JEQ` |
| `SBPF_JGE` | macro | `headers/seccomp_bpf.h:82` | `#define SBPF_JGE` |
| `SBPF_JGT` | macro | `headers/seccomp_bpf.h:81` | `#define SBPF_JGT` |
| `SBPF_JMP` | macro | `headers/seccomp_bpf.h:60` | `#define SBPF_JMP` |
| `SBPF_JSET` | macro | `headers/seccomp_bpf.h:83` | `#define SBPF_JSET` |
| `SBPF_K` | macro | `headers/seccomp_bpf.h:84` | `#define SBPF_K` |
| `SBPF_LD` | macro | `headers/seccomp_bpf.h:55` | `#define SBPF_LD` |
| `SBPF_LDX` | macro | `headers/seccomp_bpf.h:56` | `#define SBPF_LDX` |
| `SBPF_LEN` | macro | `headers/seccomp_bpf.h:67` | `#define SBPF_LEN` |
| `SBPF_LSH` | macro | `headers/seccomp_bpf.h:74` | `#define SBPF_LSH` |
| `SBPF_MAX_INSNS` | macro | `headers/seccomp_bpf.h:30` | `#define SBPF_MAX_INSNS` |
| `SBPF_MEM` | macro | `headers/seccomp_bpf.h:66` | `#define SBPF_MEM` |
| `SBPF_MEMWORDS` | macro | `headers/seccomp_bpf.h:32` | `#define SBPF_MEMWORDS` |
| `SBPF_MISC` | macro | `headers/seccomp_bpf.h:62` | `#define SBPF_MISC` |
| `SBPF_MOD` | macro | `headers/seccomp_bpf.h:77` | `#define SBPF_MOD` |
| `SBPF_MUL` | macro | `headers/seccomp_bpf.h:70` | `#define SBPF_MUL` |
| `SBPF_NEG` | macro | `headers/seccomp_bpf.h:76` | `#define SBPF_NEG` |
| `SBPF_OR` | macro | `headers/seccomp_bpf.h:72` | `#define SBPF_OR` |
| `SBPF_RET` | macro | `headers/seccomp_bpf.h:61` | `#define SBPF_RET` |
| `SBPF_RET_ACTION_FULL` | macro | `headers/seccomp_bpf.h:46` | `#define SBPF_RET_ACTION_FULL` |
| `SBPF_RET_ALLOW` | macro | `headers/seccomp_bpf.h:45` | `#define SBPF_RET_ALLOW` |
| `SBPF_RET_DATA` | macro | `headers/seccomp_bpf.h:47` | `#define SBPF_RET_DATA` |
| `SBPF_RET_ERRNO` | macro | `headers/seccomp_bpf.h:41` | `#define SBPF_RET_ERRNO` |
| `SBPF_RET_KILL_PROCESS` | macro | `headers/seccomp_bpf.h:38` | `#define SBPF_RET_KILL_PROCESS` |
| `SBPF_RET_KILL_THREAD` | macro | `headers/seccomp_bpf.h:39` | `#define SBPF_RET_KILL_THREAD` |
| `SBPF_RET_LOG` | macro | `headers/seccomp_bpf.h:44` | `#define SBPF_RET_LOG` |
| `SBPF_RET_TRACE` | macro | `headers/seccomp_bpf.h:43` | `#define SBPF_RET_TRACE` |
| `SBPF_RET_TRAP` | macro | `headers/seccomp_bpf.h:40` | `#define SBPF_RET_TRAP` |
| `SBPF_RET_USER_NOTIF` | macro | `headers/seccomp_bpf.h:42` | `#define SBPF_RET_USER_NOTIF` |
| `SBPF_RSH` | macro | `headers/seccomp_bpf.h:75` | `#define SBPF_RSH` |
| `SBPF_SHIFT_MAX` | macro | `headers/seccomp_bpf.h:34` | `#define SBPF_SHIFT_MAX` |
| `SBPF_ST` | macro | `headers/seccomp_bpf.h:57` | `#define SBPF_ST` |
| `SBPF_STX` | macro | `headers/seccomp_bpf.h:58` | `#define SBPF_STX` |
| `SBPF_SUB` | macro | `headers/seccomp_bpf.h:69` | `#define SBPF_SUB` |
| `SBPF_TAX` | macro | `headers/seccomp_bpf.h:87` | `#define SBPF_TAX` |
| `SBPF_TXA` | macro | `headers/seccomp_bpf.h:88` | `#define SBPF_TXA` |
| `SBPF_W` | macro | `headers/seccomp_bpf.h:63` | `#define SBPF_W` |
| `SBPF_WORD` | macro | `headers/seccomp_bpf.h:33` | `#define SBPF_WORD` |
| `SBPF_X` | macro | `headers/seccomp_bpf.h:85` | `#define SBPF_X` |
| `SBPF_XOR` | macro | `headers/seccomp_bpf.h:78` | `#define SBPF_XOR` |
| `SECCOMP_BPF_H` | macro | `headers/seccomp_bpf.h:12` | `#define SECCOMP_BPF_H` |
| `sbpf_action_rank` | function | `headers/seccomp_bpf.h:106` | `int sbpf_action_rank(unsigned int action);` |
| `sbpf_check` | function | `headers/seccomp_bpf.h:97` | `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch);` |
| `sbpf_data` | struct | `headers/seccomp_bpf.h:23` | `` |
| `sbpf_insn` | struct | `headers/seccomp_bpf.h:15` | `` |
| `sbpf_run` | function | `headers/seccomp_bpf.h:102` | `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d);` |
| `SELECT_FD_SETSIZE` | macro | `headers/select_map.h:20` | `#define SELECT_FD_SETSIZE` |
| `SELECT_FD_SET_BYTES` | macro | `headers/select_map.h:21` | `#define SELECT_FD_SET_BYTES` |
| `SELECT_MAP_H` | macro | `headers/select_map.h:2` | `#define SELECT_MAP_H` |
| `SELECT_POLLERR` | macro | `headers/select_map.h:27` | `#define SELECT_POLLERR` |
| `SELECT_POLLHUP` | macro | `headers/select_map.h:28` | `#define SELECT_POLLHUP` |

Next: [SYMBOLS_p11.md](SYMBOLS_p11.md)

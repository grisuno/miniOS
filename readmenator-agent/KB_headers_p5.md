# Subsystem: headers (page 5 of 9)
Previous: [KB_headers_p4.md](KB_headers_p4.md)

## headers/pcache.h
- Doc: Docstring: pcache.h -- page cache for MiniFS, slice 1 (store only).
- Layer: utility
- Language: h
- Symbols:
  - `pcache_init` (function, line 28) `void pcache_init(void);`
  - `pcache_lookup` (function, line 32) `int pcache_lookup(int ino, unsigned index);`
  - `pcache_get` (function, line 42) `int pcache_get(int ino, unsigned index, int *is_new);`
  - `pcache_publish` (function, line 51) `int pcache_publish(int ino, unsigned index, const unsigned char *data);`
  - `pcache_put` (function, line 55) `void pcache_put(int slot);`
  - `pcache_ref` (function, line 61) `int pcache_ref(int ino, unsigned index);`
  - `pcache_unmap` (function, line 69) `void pcache_unmap(int ino, unsigned index);`
  - `match` (function, line 75) `* a phys match (owned, ref dropped unless already zero), 0 * otherwise. */ int pcache_put_if(int ino, unsigned...`
  - `pcache_ref_if` (function, line 83) `int pcache_ref_if(int ino, unsigned index, unsigned long phys);`
  - `pcache_owns_phys` (function, line 88) `int pcache_owns_phys(unsigned long phys);`
  - `pcache_data` (function, line 93) `unsigned char *pcache_data(int slot);`
  - `pcache_mark_dirty` (function, line 98) `void pcache_mark_dirty(int slot);`
  - `pcache_invalidate_ino` (function, line 102) `void pcache_invalidate_ino(int ino);`
  - `pcache_stats` (function, line 106) `void pcache_stats(unsigned long *pages_out, unsigned long *hits_out, unsigned long *miss_out, unsigned long...`
  - `PCACHE_H` (macro, line 17) `#define PCACHE_H`
  - `PCACHE_PAGES` (macro, line 20) `#define PCACHE_PAGES`
  - `PCACHE_PAGE` (macro, line 23) `#define PCACHE_PAGE`
- Imported by: `arch/common/main.c`, `fs/minifs.c`, `fs/pcache.c`, `kernel.c`, `kernel/loader.c`, `kernel/mm/paging.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`, `tests/test_pcache.c`

## headers/pcm2.h
- Doc: low-latency PCM audio path over SB16 single-cycle DMA.
- Layer: utility
- Language: h
- Symbols:
  - `pcm2_counters_t` (struct, line 67)
  - `pcm2_active` (function, line 77) `int pcm2_active(void);`
  - `pcm2_open` (function, line 78) `int pcm2_open(unsigned flags, int owner);`
  - `pcm2_write` (function, line 79) `int pcm2_write(const unsigned char *user, unsigned len, int owner);`
  - `pcm2_close` (function, line 80) `void pcm2_close(int owner);`
  - `pcm2_irq` (function, line 81) `void pcm2_irq(void);`
  - `pcm2_poll` (function, line 82) `void pcm2_poll(void);`
  - `pcm2_counters` (function, line 83) `void pcm2_counters(pcm2_counters_t *out);`
  - `PCM2_H` (macro, line 2) `#define PCM2_H`
  - `PCM2_RATE` (macro, line 52) `#define PCM2_RATE`
  - `PCM2_FRAG` (macro, line 53) `#define PCM2_FRAG`
  - `PCM2_FRAGS` (macro, line 54) `#define PCM2_FRAGS`
  - `PCM2_DMA_BYTES` (macro, line 55) `#define PCM2_DMA_BYTES`
  - `PCM2_RING` (macro, line 56) `#define PCM2_RING`
  - `PCM2_FLAG_NONBLOCK` (macro, line 58) `#define PCM2_FLAG_NONBLOCK`
  - `PCM2_ERR_BUSY` (macro, line 60) `#define PCM2_ERR_BUSY`
  - `PCM2_ERR_NODEV` (macro, line 61) `#define PCM2_ERR_NODEV`
  - `PCM2_ERR_NOMEM` (macro, line 62) `#define PCM2_ERR_NOMEM`
  - `PCM2_ERR_PERM` (macro, line 63) `#define PCM2_ERR_PERM`
  - `PCM2_ERR_PIPE` (macro, line 64) `#define PCM2_ERR_PIPE`
  - `PCM2_ERR_INVAL` (macro, line 65) `#define PCM2_ERR_INVAL`
- Imported by: `arch/common/absent.c`, `drivers/pcm2.c`, `drivers/sb16.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`

## headers/pcm_ring.h
- Doc: single-producer/single-consumer byte ring for PCM audio.
- Layer: utility
- Language: h
- Symbols:
  - `pcm_ring_t` (struct, line 26)
  - `pcm_ring_init` (function, line 36) `static inline void pcm_ring_init(pcm_ring_t *r, unsigned char *buf,
                             ...`
  - `pcm_ring_used` (function, line 47) `static inline unsigned pcm_ring_used(const pcm_ring_t *r)`
  - `pcm_ring_free` (function, line 51) `static inline unsigned pcm_ring_free(const pcm_ring_t *r)`
  - `pcm_ring_write` (function, line 55) `static inline unsigned pcm_ring_write(pcm_ring_t *r, const unsigned char *src,
                  ...`
  - `pcm_ring_read` (function, line 76) `static inline unsigned pcm_ring_read(pcm_ring_t *r, unsigned char *dst,
                         ...`
  - `PCM_RING_H` (macro, line 2) `#define PCM_RING_H`
- Imported by: `drivers/pcm2.c`, `tests/test_pcm.c`

## headers/pcspk.h
- Layer: utility
- Language: h
- Symbols:
  - `pcspk_init` (function, line 8) `void pcspk_init(void);`
  - `pcspk_tone` (function, line 9) `void pcspk_tone(unsigned freq);`
  - `pcspk_off` (function, line 10) `void pcspk_off(void);`
  - `pcspk_set_volume` (function, line 11) `void pcspk_set_volume(unsigned volume);`
  - `pcspk_get_volume` (function, line 12) `unsigned pcspk_get_volume(void);`
  - `pcspk_set_owner` (function, line 13) `void pcspk_set_owner(int pid);`
  - `pcspk_release` (function, line 14) `void pcspk_release(int pid);`
  - `PCSPK_H` (macro, line 2) `#define PCSPK_H`
  - `PCSPK_VOL_MIN` (macro, line 4) `#define PCSPK_VOL_MIN`
  - `PCSPK_VOL_MAX` (macro, line 5) `#define PCSPK_VOL_MAX`
  - `PCSPK_VOL_DEFAULT` (macro, line 6) `#define PCSPK_VOL_DEFAULT`
- Imported by: `drivers/pcspk.c`, `kernel/sched.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/syscalls.c`

## headers/percpu_rq.h
- Doc: Docstring: percpu_rq.h -- Per-CPU runqueues with work stealing.
- Layer: utility
- Language: h
- Symbols:
  - `percpu_rq_t` (struct, line 52)
  - `sched_pick_allows` (function, line 82) `static inline int sched_pick_allows(int filter, int is_vm)`
  - `rq_init` (function, line 63) `void rq_init(void);`
  - `rq_enqueue` (function, line 64) `void rq_enqueue(int cpu, int pid);`
  - `rq_pop_local` (function, line 65) `int rq_pop_local(int cpu);`
  - `rq_steal_once` (function, line 66) `int rq_steal_once(int self_cpu, int *from_cpu);`
  - `rq_empty` (function, line 67) `int rq_empty(int cpu);`
  - `rq_should_rescan` (function, line 68) `int rq_should_rescan(int cpu);`
  - `rq_note_poll` (function, line 69) `void rq_note_poll(int cpu);`
  - `rq_stats` (function, line 70) `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals, unsigned long *drops);`
  - `PERCPU_RQ_H` (macro, line 2) `#define PERCPU_RQ_H`
  - `RQ_DEPTH` (macro, line 47) `#define RQ_DEPTH`
  - `RQ_RESCAN_PERIOD` (macro, line 48) `#define RQ_RESCAN_PERIOD`
  - `RQ_VALIDATE_ATTEMPTS` (macro, line 49) `#define RQ_VALIDATE_ATTEMPTS`
  - `WQ_NONE_HINT` (macro, line 50) `#define WQ_NONE_HINT`
- Depends on: `headers/sched.h`, `headers/spinlock.h`
- Imported by: `kernel/percpu_rq.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`, `tests/test_percpu_rq.c`

## headers/perm.h
- Doc: Docstring: perm.h -- Unix permission bits, checked once.
- Layer: utility
- Language: h
- Symbols:
  - `decision` (function, line 6) `* * The VFS and the syscall handlers share this decision (docs/spec/ * users.md): owner, group, other, root bypass...`
  - `perm_check_groups` (function, line 29) `int perm_check_groups(unsigned short mode, uint32_t file_uid, uint32_t file_gid, uint32_t uid, uint32_t gid, const...`
  - `PERM_H` (macro, line 2) `#define PERM_H`
  - `PERM_R` (macro, line 15) `#define PERM_R`
  - `PERM_W` (macro, line 16) `#define PERM_W`
  - `PERM_X` (macro, line 17) `#define PERM_X`
  - `PERM_SHIFT_OWNER` (macro, line 19) `#define PERM_SHIFT_OWNER`
  - `PERM_SHIFT_GROUP` (macro, line 20) `#define PERM_SHIFT_GROUP`
  - `PERM_SHIFT_OTHER` (macro, line 21) `#define PERM_SHIFT_OTHER`
  - `PERM_MASK` (macro, line 22) `#define PERM_MASK`
  - `PERM_X_ANY` (macro, line 23) `#define PERM_X_ANY`
- Imported by: `fs/kfile.c`, `fs/minifs.c`, `fs/vfs.c`, `kernel/exec_image.c`, `kernel/perm.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `tests/test_perm.c`

## headers/pipe.h
- Doc: Docstring: pipe.h -- Kernel pipe ring contract (header-only).
- Layer: utility
- Language: h
- Symbols:
  - `pipe_ring_t` (struct, line 27)
  - `pipe_cfg_t` (struct, line 37)
  - `pipe_ring_init` (function, line 47) `static inline int pipe_ring_init(pipe_ring_t *r, unsigned char *buf,
        unsigned cap)`
  - `pipe_ring_avail` (function, line 64) `static inline unsigned pipe_ring_avail(const pipe_ring_t *r)`
  - `pipe_ring_space` (function, line 71) `static inline unsigned pipe_ring_space(const pipe_ring_t *r)`
  - `pipe_ring_write` (function, line 79) `static inline unsigned pipe_ring_write(pipe_ring_t *r,
        const unsigned char *src, unsigned...`
  - `pipe_ring_close_writer` (function, line 118) `static inline int pipe_ring_close_writer(pipe_ring_t *r)`
  - `pipe_ring_close_reader` (function, line 128) `static inline int pipe_ring_close_reader(pipe_ring_t *r)`
  - `pipe_ring_ropen` (function, line 135) `static inline int pipe_ring_ropen(const pipe_ring_t *r)`
  - `pipe_ring_stat` (function, line 140) `static inline int pipe_ring_stat(const pipe_ring_t *r, pipe_cfg_t *out)`
  - `ends` (function, line 4) `* * Single source of truth for the pipe byte ring shared by the kernel * pipe ends (fs/kfile.c), the pipe/dup/dup2...`
  - `PIPE_H` (macro, line 19) `#define PIPE_H`
  - `PIPE_CAP_DEFAULT` (macro, line 21) `#define PIPE_CAP_DEFAULT`
  - `PIPE_CAP_MAX` (macro, line 22) `#define PIPE_CAP_MAX`
  - `PIPE_ERR_BOUND` (macro, line 24) `#define PIPE_ERR_BOUND`
  - `PIPE_EMPTY` (macro, line 25) `#define PIPE_EMPTY`
  - `PIPE_CFG_DEFAULT` (macro, line 43) `#define PIPE_CFG_DEFAULT`
- Imported by: `headers/kernel.h`, `kernel/console_in.c`, `kernel/pty.c`, `tests/test_pipe.c`

## headers/pledge.h
- Doc: Docstring: pledge.h -- the native sandbox: promises and unveiled paths
- Layer: utility
- Language: h
- Symbols:
  - `pledge_inherit` (function, line 24) `void pledge_inherit(int child, int parent);`
  - `pledge_release` (function, line 25) `void pledge_release(int pid);`
  - `pledge_exec` (function, line 26) `void pledge_exec(int pid);`
  - `pledge_check` (function, line 31) `int pledge_check(long n, long a1, long a2, long a3, long *ret);`
  - `pledge_active` (function, line 34) `int pledge_active(void);`
  - `unveil_check` (function, line 37) `long unveil_check(const char *resolved, unsigned want);`
  - `sys_pledge` (function, line 40) `long sys_pledge(long promises, long execpromises);`
  - `sys_unveil` (function, line 41) `long sys_unveil(long path, long permissions);`
  - `PLEDGE_H` (macro, line 10) `#define PLEDGE_H`
  - `UNVEIL_R` (macro, line 13) `#define UNVEIL_R`
  - `UNVEIL_W` (macro, line 14) `#define UNVEIL_W`
  - `UNVEIL_X` (macro, line 15) `#define UNVEIL_X`
  - `UNVEIL_C` (macro, line 16) `#define UNVEIL_C`
  - `PLEDGE_STRING_MAX` (macro, line 19) `#define PLEDGE_STRING_MAX`
  - `UNVEIL_MAX` (macro, line 21) `#define UNVEIL_MAX`
- Imported by: `arch/common/linux_sys.c`, `arch/common/task.c`, `kernel/pledge.c`, `kernel/proc_sec.c`, `kernel/sched.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `kernel/syscalls_proc.c`

## headers/pledge_calls.h
- Doc: Docstring: pledge_calls.h -- which promise each system call needs, for the
- Layer: utility
- Language: h
- Symbols:
  - `pledge_call_t` (struct, line 15)
  - `PLEDGE_CALLS_H` (macro, line 11) `#define PLEDGE_CALLS_H`
  - `NATIVE` (macro, line 22) `#define NATIVE(n)`
  - `NATIVE` (macro, line 24) `#define NATIVE(n)`
  - `P_SOCKET` (macro, line 27) `#define P_SOCKET`
  - `NR_OPEN` (macro, line 195) `#define NR_OPEN`
  - `NR_OPENAT` (macro, line 196) `#define NR_OPENAT`
  - `NR_MMAP` (macro, line 197) `#define NR_MMAP`
  - `NR_MPROTECT` (macro, line 198) `#define NR_MPROTECT`
  - `NR_IOCTL` (macro, line 199) `#define NR_IOCTL`
  - `NR_SOCKET` (macro, line 200) `#define NR_SOCKET`
  - `NR_CLONE` (macro, line 201) `#define NR_CLONE`
  - `NR_KILL` (macro, line 202) `#define NR_KILL`
  - `NR_TGKILL` (macro, line 203) `#define NR_TGKILL`
  - `NR_TKILL` (macro, line 204) `#define NR_TKILL`
  - `NR_OPEN` (macro, line 206) `#define NR_OPEN`
  - `NR_OPENAT` (macro, line 207) `#define NR_OPENAT`
  - `NR_MMAP` (macro, line 208) `#define NR_MMAP`
  - `NR_MPROTECT` (macro, line 209) `#define NR_MPROTECT`
  - `NR_IOCTL` (macro, line 210) `#define NR_IOCTL`
  - `NR_SOCKET` (macro, line 211) `#define NR_SOCKET`
  - `NR_CLONE` (macro, line 212) `#define NR_CLONE`
  - `NR_KILL` (macro, line 213) `#define NR_KILL`
  - `NR_TGKILL` (macro, line 214) `#define NR_TGKILL`
  - `NR_TKILL` (macro, line 215) `#define NR_TKILL`
- Depends on: `progs/minios_abi.h`
- Imported by: `kernel/pledge.c`

## headers/proc_sec.h
- Doc: Docstring: proc_sec.h -- per-process security state behind the Linux
- Layer: utility
- Language: h
- Symbols:
  - `proc_sec_inherit` (function, line 23) `void proc_sec_inherit(int child, int parent);`
  - `proc_sec_release` (function, line 24) `void proc_sec_release(int pid);`
  - `proc_sec_exec` (function, line 25) `void proc_sec_exec(int pid);`
  - `proc_sec_set_exe` (function, line 26) `void proc_sec_set_exe(int pid, const char *resolved);`
  - `proc_sec_exe` (function, line 28) `const char *proc_sec_exe(int pid);`
  - `proc_sec_set_args` (function, line 34) `void proc_sec_set_args(int pid, int argc, char *const *argv);`
  - `proc_sec_args` (function, line 36) `unsigned proc_sec_args(int pid, char *out, unsigned cap);`
  - `it` (function, line 39) `* the syscall must answer in *ret when a filter decided it (ERRNO, TRACE, * USER_NOTIF);`
  - `proc_sec_filter` (function, line 42) `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret);`
  - `proc_sec_prctl` (function, line 44) `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5);`
  - `proc_sec_seccomp` (function, line 45) `long proc_sec_seccomp(long op, long flags, long uargs);`
  - `PROC_SEC_H` (macro, line 13) `#define PROC_SEC_H`
  - `SECCOMP_FILTERS_MAX` (macro, line 16) `#define SECCOMP_FILTERS_MAX`
  - `SECCOMP_KILL_EXIT` (macro, line 20) `#define SECCOMP_KILL_EXIT`
  - `PROC_SEC_ARGS_MAX` (macro, line 31) `#define PROC_SEC_ARGS_MAX`
- Imported by: `arch/common/clone.c`, `arch/common/linux_sys.c`, `arch/common/task.c`, `fs/procfs.c`, `kernel/exec.c`, `kernel/proc_sec.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`, `kernel/syscalls_proc.c`

## headers/procfs.h
- Doc: Docstring: procfs.h -- the read-only /proc files (fs/procfs.c,
- Layer: utility
- Language: h
- Symbols:
  - `set` (function, line 17) `* 0 there and kerrno set (ENOENT, EACCES, ENOMEM);`
  - `procfs_kfopen` (function, line 18) `int procfs_kfopen(const char *path, int reading, KFILE **out);`
  - `arch_proc_maps` (function, line 21) `unsigned arch_proc_maps(char *buf, unsigned cap);`
  - `PROCFS_H` (macro, line 6) `#define PROCFS_H`
  - `PROC_MAPS_LINE` (macro, line 11) `#define PROC_MAPS_LINE`
  - `VMA_WALK_DEPTH` (macro, line 14) `#define VMA_WALK_DEPTH`
- Depends on: `headers/kernel.h`
- Imported by: `fs/kfile.c`, `fs/procfs.c`, `kernel/sched.c`

## headers/pty.h
- Doc: Docstring: Pseudo-terminal pair contract (/dev/ptmx, /dev/pts/N), the
- Layer: utility
- Language: h
- Symbols:
  - `kfile` (struct, line 18)
  - `pty_init` (function, line 41) `void pty_init(void);`
  - `pty_kfopen` (function, line 46) `int pty_kfopen(const char *path, struct kfile **out);`
  - `pty_is_pty` (function, line 49) `int pty_is_pty(const struct kfile *f);`
  - `pty_is_master` (function, line 52) `int pty_is_master(const struct kfile *f);`
  - `pty_read` (function, line 59) `unsigned long pty_read(struct kfile *f, void *buf, unsigned long n);`
  - `fits` (function, line 64) `* in which case it stores what fits (0 with kerrno EAGAIN, or EPIPE when * the peer end is closed). */ unsigned long...`
  - `pty_poll` (function, line 70) `int pty_poll(struct kfile *f);`
  - `needs` (function, line 74) `* the master requests a multiplexer needs (TIOCGPTN, TIOCSPTLCK, * TIOCGWINSZ, FIONREAD). Returns 0, or a negative...`
  - `pty_readable` (function, line 79) `int pty_readable(const struct kfile *f);`
  - `pty_at_eof` (function, line 85) `int pty_at_eof(const struct kfile *f);`
  - `pty_release` (function, line 88) `void pty_release(struct kfile *f);`
  - `PTY_H` (macro, line 14) `#define PTY_H`
  - `PTY_PAIRS` (macro, line 22) `#define PTY_PAIRS`
  - `PTY_CAP` (macro, line 25) `#define PTY_CAP`
  - `PTY_PATH_MASTER` (macro, line 28) `#define PTY_PATH_MASTER`
  - `PTY_PATH_SLAVE` (macro, line 31) `#define PTY_PATH_SLAVE`
  - `PTY_INDEX_MAX` (macro, line 34) `#define PTY_INDEX_MAX`
  - `PTY_DEF_COLS` (macro, line 37) `#define PTY_DEF_COLS`
  - `PTY_DEF_ROWS` (macro, line 38) `#define PTY_DEF_ROWS`
- Imported by: `fs/kfile.c`, `kernel.c`, `kernel/kfd_io.c`, `kernel/pty.c`, `kernel/syscalls.c`

## headers/qga.h
- Layer: utility
- Language: h
- Symbols:
  - `qga_init` (function, line 48) `void qga_init(void);`
  - `qga_poll` (function, line 49) `void qga_poll(void);`
  - `QGA_H` (macro, line 2) `#define QGA_H`
  - `QGA_COM2_BASE` (macro, line 5) `#define QGA_COM2_BASE`
  - `QGA_COM2_IRQ` (macro, line 6) `#define QGA_COM2_IRQ`
  - `QGA_UART_THR` (macro, line 9) `#define QGA_UART_THR`
  - `QGA_UART_RBR` (macro, line 10) `#define QGA_UART_RBR`
  - `QGA_UART_DLL` (macro, line 11) `#define QGA_UART_DLL`
  - `QGA_UART_DLM` (macro, line 12) `#define QGA_UART_DLM`
  - `QGA_UART_IER` (macro, line 13) `#define QGA_UART_IER`
  - `QGA_UART_FCR` (macro, line 14) `#define QGA_UART_FCR`
  - `QGA_UART_LCR` (macro, line 15) `#define QGA_UART_LCR`
  - `QGA_UART_LSR` (macro, line 16) `#define QGA_UART_LSR`
  - `QGA_UART_MCR` (macro, line 17) `#define QGA_UART_MCR`
  - `QGA_UART_LSR_TX_RDY` (macro, line 18) `#define QGA_UART_LSR_TX_RDY`
  - `QGA_UART_LSR_RX_RDY` (macro, line 19) `#define QGA_UART_LSR_RX_RDY`
  - `QGA_UART_LCR_DLAB` (macro, line 20) `#define QGA_UART_LCR_DLAB`
  - `QGA_UART_LCR_8N1` (macro, line 21) `#define QGA_UART_LCR_8N1`
  - `QGA_UART_FCR_CFG` (macro, line 22) `#define QGA_UART_FCR_CFG`
  - `QGA_UART_MCR_CFG` (macro, line 23) `#define QGA_UART_MCR_CFG`
  - `QGA_BAUD_DIVISOR` (macro, line 25) `#define QGA_BAUD_DIVISOR`
  - `QGA_LINE_MAX` (macro, line 30) `#define QGA_LINE_MAX`
  - `QGA_RESP_MAX` (macro, line 31) `#define QGA_RESP_MAX`
  - `QGA_FILE_READ_MAX` (macro, line 34) `#define QGA_FILE_READ_MAX`
  - `QGA_MAX_PAIRS` (macro, line 37) `#define QGA_MAX_PAIRS`
  - `QGA_KEY_MAX` (macro, line 38) `#define QGA_KEY_MAX`
  - `QGA_STR_MAX` (macro, line 39) `#define QGA_STR_MAX`
  - `QGA_MAX_DEPTH` (macro, line 42) `#define QGA_MAX_DEPTH`
  - `QGA_FILE_MAX` (macro, line 46) `#define QGA_FILE_MAX`
- Imported by: `qga.c`

## headers/randmix.h
- Doc: entropy mixer for getrandom (318).
- Layer: utility
- Language: h
- Symbols:
  - `source` (function, line 11) `* source (all-zero seed) still walks, because the increment is inside
 * the mixer, not in the ca...`
  - `RANDMIX_H` (macro, line 2) `#define RANDMIX_H`
- Imported by: `arch/common/user.c`, `kernel/syscalls.c`, `net/net_config.c`, `tests/test_randmix.c`

## headers/rcu.h
- Doc: Docstring: rcu.h -- Read-copy-update, lite epoch edition.
- Layer: utility
- Language: h
- Symbols:
  - `retirement` (function, line 30) `* retirement (the writer keeps ownership) instead of dropping the free. * Callbacks run in tick context with...`
  - `rcu_init` (function, line 51) `void rcu_init(void);`
  - `rcu_read_lock` (function, line 52) `void rcu_read_lock(void);`
  - `rcu_read_unlock` (function, line 53) `void rcu_read_unlock(void);`
  - `rcu_deref` (function, line 54) `void *rcu_deref(void *volatile *pp);`
  - `rcu_publish` (function, line 55) `void rcu_publish(void *volatile *pp, void *v);`
  - `rcu_call` (function, line 56) `long rcu_call(rcu_cb_t fn, void *arg);`
  - `rcu_note_tick` (function, line 57) `void rcu_note_tick(int cpu);`
  - `rcu_note_idle` (function, line 58) `void rcu_note_idle(int cpu);`
  - `rcu_poll` (function, line 59) `void rcu_poll(void);`
  - `rcu_synchronize` (function, line 60) `long rcu_synchronize(void);`
  - `RCU_H` (macro, line 2) `#define RCU_H`
  - `RCU_CB_MAX` (macro, line 42) `#define RCU_CB_MAX`
  - `RCU_SYNC_SPINS` (macro, line 43) `#define RCU_SYNC_SPINS`
  - `RCU_OK` (macro, line 45) `#define RCU_OK`
  - `RCU_ERR_FULL` (macro, line 46) `#define RCU_ERR_FULL`
  - `RCU_ERR_TIMEOUT` (macro, line 47) `#define RCU_ERR_TIMEOUT`
- Depends on: `headers/sched.h`, `headers/spinlock.h`
- Imported by: `kernel/rcu.c`, `kernel/sched.c`, `kernel/syscalls.c`, `tests/test_rcu.c`

## headers/rtc.h
- Doc: rtc_days_from_civil: Days since 1970-01-01 for a civil date (Howard Hinnant's algorithm, pure...
- Layer: utility
- Language: h
- Symbols:
  - `rtc_days_from_civil` (function, line 18) `static inline long rtc_days_from_civil(long y, long m, long d)`
  - `rtc_civil_from_days` (function, line 30) `static inline void rtc_civil_from_days(long days, int *y, int *m, int *d)`
  - `rtc_read_tod` (function, line 4) `int rtc_read_tod(int *hour, int *min, int *sec);`
  - `rtc_read_date` (function, line 11) `int rtc_read_date(int *year, int *mon, int *day);`
  - `suite` (function, line 15) `* host suite (tests/test_rtc.c);`
  - `rtc_wall_seconds` (function, line 43) `int rtc_wall_seconds(unsigned long *out);`
  - `RTC_H` (macro, line 2) `#define RTC_H`
- Imported by: `arch/common/clock.c`, `drivers/rtc.c`, `kernel/minifetch.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/syscalls.c`, `qga.c`, `tests/test_rtc.c`

## headers/sanitize.h
- Doc: Docstring: sanitize.h -- Single choke point for syscall argument checks.
- Layer: utility
- Language: h
- Symbols:
  - `SANITIZE_H` (macro, line 2) `#define SANITIZE_H`
  - `SANITIZE_LEN_NEG` (macro, line 32) `#define SANITIZE_LEN_NEG(var)`
  - `SANITIZE_RANGE` (macro, line 37) `#define SANITIZE_RANGE(ptr, len)`
  - `SANITIZE_STR` (macro, line 43) `#define SANITIZE_STR(ptr, maxlen)`
  - `SANITIZE_COPY_IN` (macro, line 49) `#define SANITIZE_COPY_IN(kbuf, uptr, count, elemsz)`
- Imported by: `arch/common/linux_sys.c`, `arch/common/process.c`, `arch/common/user.c`, `kernel/pledge.c`, `kernel/proc_sec.c`, `kernel/select.c`, `kernel/signal.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `kernel/syscalls_proc.c`, `tests/test_sanitize.c`

## headers/sb16.h
- Doc: Sound Blaster 16 DMA audio driver contract.
- Layer: utility
- Language: h
- Symbols:
  - `sb16_stream_t` (struct, line 46)
  - `sb16_counters_t` (struct, line 55)
  - `sb16_init` (function, line 65) `int sb16_init(void);`
  - `sb16_present` (function, line 66) `int sb16_present(void);`
  - `sb16_tone` (function, line 67) `void sb16_tone(unsigned freq);`
  - `sb16_irq` (function, line 68) `void sb16_irq(void);`
  - `sb16_poll` (function, line 69) `void sb16_poll(void);`
  - `sb16_pcm_open` (function, line 73) `void sb16_pcm_open(void);`
  - `sb16_pcm_submit` (function, line 74) `int sb16_pcm_submit(const unsigned char *pcm, unsigned len);`
  - `sb16_pcm_close` (function, line 75) `void sb16_pcm_close(void);`
  - `sb16_pump` (function, line 76) `void sb16_pump(void);`
  - `sb16_stream_open` (function, line 79) `int sb16_stream_open(void);`
  - `sb16_stream_close` (function, line 80) `void sb16_stream_close(int id);`
  - `sb16_stream_submit` (function, line 81) `int sb16_stream_submit(int id, const unsigned char *pcm, unsigned len);`
  - `sb16_stream_volume` (function, line 82) `void sb16_stream_volume(int id, unsigned char vol);`
  - `sb16_stream_count` (function, line 83) `int sb16_stream_count(void);`
  - `sb16_ring_free` (function, line 85) `unsigned sb16_ring_free(void);`
  - `sb16_mode_active` (function, line 86) `int sb16_mode_active(void);`
  - `sb16_legacy_busy` (function, line 91) `int sb16_legacy_busy(void);`
  - `sb16_counters` (function, line 93) `void sb16_counters(sb16_counters_t *out);`
  - `SB16_H` (macro, line 2) `#define SB16_H`
  - `SB16_PCM_BUF` (macro, line 32) `#define SB16_PCM_BUF`
  - `SB16_PCM_RATE` (macro, line 33) `#define SB16_PCM_RATE`
  - `SB16_SLOTS` (macro, line 34) `#define SB16_SLOTS`
  - `SB16_RING_CAP` (macro, line 35) `#define SB16_RING_CAP`
  - `SB16_ARM_PERIOD_MS` (macro, line 36) `#define SB16_ARM_PERIOD_MS`
  - `SB16_STREAMS` (macro, line 42) `#define SB16_STREAMS`
  - `SB16_STREAM_BUF` (macro, line 43) `#define SB16_STREAM_BUF`
- Imported by: `arch/common/absent.c`, `drivers/pcm2.c`, `drivers/sb16.c`, `kernel.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`


Next: [KB_headers_p6.md](KB_headers_p6.md)

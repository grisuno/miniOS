# Symbols (page 13 of 33)
Previous: [SYMBOLS_p12.md](SYMBOLS_p12.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `MBR_ENTRIES` | macro | `kernel/mm/swap.c:26` | `#define MBR_ENTRIES` |
| `MBR_ENTRY_BYTES` | macro | `kernel/mm/swap.c:27` | `#define MBR_ENTRY_BYTES` |
| `MBR_SIG_OFF` | macro | `kernel/mm/swap.c:24` | `#define MBR_SIG_OFF` |
| `MBR_START_OFF` | macro | `kernel/mm/swap.c:29` | `#define MBR_START_OFF` |
| `MBR_TABLE_OFF` | macro | `kernel/mm/swap.c:25` | `#define MBR_TABLE_OFF` |
| `MBR_TYPE_OFF` | macro | `kernel/mm/swap.c:28` | `#define MBR_TYPE_OFF` |
| `MBR_TYPE_SWAP` | macro | `kernel/mm/swap.c:31` | `#define MBR_TYPE_SWAP` |
| `SWAP_CHUNK_CMP` | macro | `kernel/mm/swap.c:19` | `#define SWAP_CHUNK_CMP` |
| `SWAP_CHUNK_RAW` | macro | `kernel/mm/swap.c:18` | `#define SWAP_CHUNK_RAW` |
| `SWAP_CHUNK_SECTORS` | macro | `kernel/mm/swap.c:20` | `#define SWAP_CHUNK_SECTORS` |
| `SWAP_HDR_SECTORS` | macro | `kernel/mm/swap.c:21` | `#define SWAP_HDR_SECTORS` |
| `SWAP_MAGIC` | macro | `kernel/mm/swap.c:23` | `#define SWAP_MAGIC` |
| `SWAP_MAX_SECTORS` | macro | `kernel/mm/swap.c:22` | `#define SWAP_MAX_SECTORS` |
| `swap_ensure` | function | `kernel/mm/swap.c:37` | `static int swap_ensure(void)` |
| `swap_in` | function | `kernel/mm/swap.c:123` | `int swap_in(void)` |
| `swap_lba` | function | `kernel/mm/swap.c:54` | `static unsigned long swap_lba(void)` |
| `swap_out` | function | `kernel/mm/swap.c:72` | `int swap_out(unsigned long window_sz)` |
| `unwired` | function | `kernel/mm/swap.c:7` | `* * Currently unwired (the isolated-window spawn path superseded the * swap-out design);` |
| `TLB_SHOOT_SPIN_MAX` | macro | `kernel/mm/tlb.c:24` | `#define TLB_SHOOT_SPIN_MAX` |
| `tlb_others_on` | function | `kernel/mm/tlb.c:36` | `static int tlb_others_on(unsigned long cr3)` |
| `tlb_shootdown` | function | `kernel/mm/tlb.c:49` | `void tlb_shootdown(unsigned long cr3)` |
| `tlb_shootdown_count` | function | `kernel/mm/tlb.c:71` | `unsigned long tlb_shootdown_count(void)` |
| `tlb_shootdown_timeouts` | function | `kernel/mm/tlb.c:75` | `unsigned long tlb_shootdown_timeouts(void)` |
| `panic_fb_hex` | function | `kernel/panic.c:61` | `static void panic_fb_hex(unsigned long v, int digits)` |
| `panic_fb_puts` | function | `kernel/panic.c:30` | `static void panic_fb_puts(const char *s)` |
| `panic_hex` | function | `kernel/panic.c:23` | `static void panic_hex(unsigned long v, int digits)` |
| `panic_screen` | function | `kernel/panic.c:98` | `void panic_screen(unsigned long vector, unsigned long err,         unsigned long rip, unsigned lo...` |
| `rq_cpu_valid` | function | `kernel/percpu_rq.c:14` | `static int rq_cpu_valid(int cpu)` |
| `rq_empty` | function | `kernel/percpu_rq.c:115` | `int rq_empty(int cpu)` |
| `rq_enqueue` | function | `kernel/percpu_rq.c:41` | `void rq_enqueue(int cpu, int pid)` |
| `rq_init` | function | `kernel/percpu_rq.c:19` | `void rq_init(void)` |
| `rq_note_poll` | function | `kernel/percpu_rq.c:127` | `void rq_note_poll(int cpu)` |
| `rq_pop_local` | function | `kernel/percpu_rq.c:61` | `int rq_pop_local(int cpu)` |
| `rq_should_rescan` | function | `kernel/percpu_rq.c:137` | `int rq_should_rescan(int cpu)` |
| `rq_stats` | function | `kernel/percpu_rq.c:152` | `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals,               unsigned long *d...` |
| `rq_steal_once` | function | `kernel/percpu_rq.c:89` | `int rq_steal_once(int self_cpu, int *from_cpu)` |
| `in_list` | function | `kernel/perm.c:10` | `static int in_list(uint32_t gid, const uint32_t *groups, uint32_t n)` |
| `perm_check` | function | `kernel/perm.c:33` | `int perm_check(unsigned short mode, uint32_t file_uid, uint32_t file_gid,                uint32_t...` |
| `perm_check_groups` | function | `kernel/perm.c:17` | `int perm_check_groups(unsigned short mode, uint32_t file_uid,                       uint32_t file...` |
| `emit_num` | function | `kernel/printf.c:26` | `static void emit_num(void (*emit)(char, void *, int *), void *ctx, int *written,                 ...` |
| `kformat` | function | `kernel/printf.c:44` | `static void kformat(void (*emit)(char, void *, int *), void *ctx,                     int *writte...` |
| `kfprintf` | function | `kernel/printf.c:161` | `int kfprintf(KFILE *f, const char *fmt, ...)` |
| `ksnprintf` | function | `kernel/printf.c:188` | `int ksnprintf(char *buf, unsigned long size, const char *fmt, ...)` |
| `ksprintf` | function | `kernel/printf.c:170` | `int ksprintf(char *buf, const char *fmt, ...)` |
| `putc_buf` | function | `kernel/printf.c:7` | `static void putc_buf(char c, void *ctx, int *written)` |
| `putc_file` | function | `kernel/printf.c:13` | `static void putc_file(char c, void *ctx, int *written)` |
| `putc_snbuf` | function | `kernel/printf.c:182` | `static void putc_snbuf(char c, void *ctx, int *written)` |
| `putc_str` | function | `kernel/printf.c:19` | `static void putc_str(char c, void *ctx, int *written)` |
| `snctx` | struct | `kernel/printf.c:181` | `` |
| `ERR_EACCES` | macro | `kernel/proc_sec.c:53` | `#define ERR_EACCES` |
| `ERR_EINVAL` | macro | `kernel/proc_sec.c:54` | `#define ERR_EINVAL` |
| `ERR_ENOMEM` | macro | `kernel/proc_sec.c:52` | `#define ERR_ENOMEM` |
| `ERR_ENOSYS` | macro | `kernel/proc_sec.c:55` | `#define ERR_ENOSYS` |
| `ERR_EOPNOTSUPP` | macro | `kernel/proc_sec.c:56` | `#define ERR_EOPNOTSUPP` |
| `LINUX_ERRNO_MAX` | macro | `kernel/proc_sec.c:46` | `#define LINUX_ERRNO_MAX` |
| `LINUX_NR_EXIT` | macro | `kernel/proc_sec.c:38` | `#define LINUX_NR_EXIT` |
| `LINUX_NR_EXIT` | macro | `kernel/proc_sec.c:44` | `#define LINUX_NR_EXIT` |
| `LINUX_NR_READ` | macro | `kernel/proc_sec.c:35` | `#define LINUX_NR_READ` |
| `LINUX_NR_READ` | macro | `kernel/proc_sec.c:41` | `#define LINUX_NR_READ` |
| `LINUX_NR_RT_SIGRETURN` | macro | `kernel/proc_sec.c:37` | `#define LINUX_NR_RT_SIGRETURN` |
| `LINUX_NR_RT_SIGRETURN` | macro | `kernel/proc_sec.c:43` | `#define LINUX_NR_RT_SIGRETURN` |
| `LINUX_NR_WRITE` | macro | `kernel/proc_sec.c:36` | `#define LINUX_NR_WRITE` |
| `LINUX_NR_WRITE` | macro | `kernel/proc_sec.c:42` | `#define LINUX_NR_WRITE` |
| `LINUX_PR_GET_DUMPABLE` | macro | `kernel/proc_sec.c:18` | `#define LINUX_PR_GET_DUMPABLE` |
| `LINUX_PR_GET_NAME` | macro | `kernel/proc_sec.c:21` | `#define LINUX_PR_GET_NAME` |
| `LINUX_PR_GET_NO_NEW_PRIVS` | macro | `kernel/proc_sec.c:25` | `#define LINUX_PR_GET_NO_NEW_PRIVS` |
| `LINUX_PR_GET_SECCOMP` | macro | `kernel/proc_sec.c:22` | `#define LINUX_PR_GET_SECCOMP` |
| `LINUX_PR_SET_DUMPABLE` | macro | `kernel/proc_sec.c:19` | `#define LINUX_PR_SET_DUMPABLE` |
| `LINUX_PR_SET_NAME` | macro | `kernel/proc_sec.c:20` | `#define LINUX_PR_SET_NAME` |
| `LINUX_PR_SET_NO_NEW_PRIVS` | macro | `kernel/proc_sec.c:24` | `#define LINUX_PR_SET_NO_NEW_PRIVS` |
| `LINUX_PR_SET_SECCOMP` | macro | `kernel/proc_sec.c:23` | `#define LINUX_PR_SET_SECCOMP` |
| `LINUX_SECCOMP_GET_ACTION_AVAIL` | macro | `kernel/proc_sec.c:31` | `#define LINUX_SECCOMP_GET_ACTION_AVAIL` |
| `LINUX_SECCOMP_MODE_DISABLED` | macro | `kernel/proc_sec.c:26` | `#define LINUX_SECCOMP_MODE_DISABLED` |
| `LINUX_SECCOMP_MODE_FILTER` | macro | `kernel/proc_sec.c:28` | `#define LINUX_SECCOMP_MODE_FILTER` |
| `LINUX_SECCOMP_MODE_STRICT` | macro | `kernel/proc_sec.c:27` | `#define LINUX_SECCOMP_MODE_STRICT` |
| `LINUX_SECCOMP_SET_MODE_FILTER` | macro | `kernel/proc_sec.c:30` | `#define LINUX_SECCOMP_SET_MODE_FILTER` |
| `LINUX_SECCOMP_SET_MODE_STRICT` | macro | `kernel/proc_sec.c:29` | `#define LINUX_SECCOMP_SET_MODE_STRICT` |
| `LINUX_TASK_COMM_LEN` | macro | `kernel/proc_sec.c:47` | `#define LINUX_TASK_COMM_LEN` |
| `SEC_AUDIT_ARCH` | macro | `kernel/proc_sec.c:34` | `#define SEC_AUDIT_ARCH` |
| `SEC_AUDIT_ARCH` | macro | `kernel/proc_sec.c:40` | `#define SEC_AUDIT_ARCH` |
| `SEC_STRICT_LEN` | macro | `kernel/proc_sec.c:82` | `#define SEC_STRICT_LEN` |
| `SOCK_FPROG_FILTER_OFF` | macro | `kernel/proc_sec.c:50` | `#define SOCK_FPROG_FILTER_OFF` |
| `SOCK_FPROG_SIZE` | macro | `kernel/proc_sec.c:49` | `#define SOCK_FPROG_SIZE` |
| `chain_put` | function | `kernel/proc_sec.c:88` | `static void chain_put(sec_filter_t *f)` |
| `pid_ok` | function | `kernel/proc_sec.c:84` | `static int pid_ok(int pid)` |
| `proc_sec_exe` | function | `kernel/proc_sec.c:135` | `const char *proc_sec_exe(int pid)` |
| `proc_sec_exec` | function | `kernel/proc_sec.c:125` | `void proc_sec_exec(int pid)` |
| `proc_sec_filter` | function | `kernel/proc_sec.c:146` | `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret)` |
| `proc_sec_inherit` | function | `kernel/proc_sec.c:97` | `void proc_sec_inherit(int child, int parent)` |
| `proc_sec_prctl` | function | `kernel/proc_sec.c:245` | `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5)` |
| `proc_sec_release` | function | `kernel/proc_sec.c:111` | `void proc_sec_release(int pid)` |
| `proc_sec_seccomp` | function | `kernel/proc_sec.c:300` | `long proc_sec_seccomp(long op, long flags, long uargs)` |
| `proc_sec_set_exe` | function | `kernel/proc_sec.c:129` | `void proc_sec_set_exe(int pid, const char *resolved)` |
| `ref` | type_alias | `kernel/proc_sec.c:57` | `typedef struct sec_filter { int ref;` |
| `sec_filter` | struct | `kernel/proc_sec.c:58` | `` |
| `sec_install` | function | `kernel/proc_sec.c:201` | `static long sec_install(const sbpf_insn *prog, unsigned len, int strict)` |
| `sec_install_user` | function | `kernel/proc_sec.c:234` | `static long sec_install_user(long ufprog)` |
| `sec_kill` | function | `kernel/proc_sec.c:140` | `static void sec_kill(long n, int whole_group)` |
| `PTY_TCGETS` | macro | `kernel/pty.c:329` | `#define PTY_TCGETS` |
| `PTY_TCGETS2` | macro | `kernel/pty.c:333` | `#define PTY_TCGETS2` |
| `PTY_TCSETS` | macro | `kernel/pty.c:330` | `#define PTY_TCSETS` |
| `PTY_TCSETS2` | macro | `kernel/pty.c:334` | `#define PTY_TCSETS2` |
| `PTY_TCSETSF` | macro | `kernel/pty.c:332` | `#define PTY_TCSETSF` |
| `PTY_TCSETSF2` | macro | `kernel/pty.c:336` | `#define PTY_TCSETSF2` |
| `PTY_TCSETSW` | macro | `kernel/pty.c:331` | `#define PTY_TCSETSW` |
| `PTY_TCSETSW2` | macro | `kernel/pty.c:335` | `#define PTY_TCSETSW2` |
| `PTY_TERMIOS2_LEN` | macro | `kernel/pty.c:337` | `#define PTY_TERMIOS2_LEN` |
| `in_use` | type_alias | `kernel/pty.c:21` | `typedef struct pty_pair { int in_use;` |
| `pointer` | function | `kernel/pty.c:52` | `* context pointer (the console installs its own single sink the same way). */ static void pty_put...` |
| `pty_at_eof` | function | `kernel/pty.c:310` | `int pty_at_eof(const struct kfile *f)` |
| `pty_init` | function | `kernel/pty.c:74` | `void pty_init(void)` |
| `pty_is_master` | function | `kernel/pty.c:175` | `int pty_is_master(const struct kfile *f)` |
| `pty_is_pty` | function | `kernel/pty.c:170` | `int pty_is_pty(const struct kfile *f)` |
| `pty_kfile` | function | `kernel/pty.c:87` | `static KFILE *pty_kfile(pty_pair_t *p, int master)` |
| `pty_kfopen` | function | `kernel/pty.c:114` | `int pty_kfopen(const char *path, struct kfile **out)` |
| `pty_pair` | struct | `kernel/pty.c:21` | `` |
| `pty_pair_of` | function | `kernel/pty.c:39` | `static pty_pair_t *pty_pair_of(const struct kfile *f)` |
| `pty_poll` | function | `kernel/pty.c:275` | `int pty_poll(struct kfile *f)` |
| `pty_putc0` | function | `kernel/pty.c:58` | `static void pty_putc0(int c)` |
| `pty_putc1` | function | `kernel/pty.c:59` | `static void pty_putc1(int c)` |
| `pty_putc2` | function | `kernel/pty.c:60` | `static void pty_putc2(int c)` |
| `pty_putc3` | function | `kernel/pty.c:61` | `static void pty_putc3(int c)` |
| `pty_read` | function | `kernel/pty.c:180` | `unsigned long pty_read(struct kfile *f, void *buf, unsigned long n)` |
| `pty_readable` | function | `kernel/pty.c:298` | `int pty_readable(const struct kfile *f)` |
| `pty_release` | function | `kernel/pty.c:409` | `void pty_release(struct kfile *f)` |
| `pty_sig_pgrp` | function | `kernel/pty.c:68` | `static void pty_sig_pgrp(int pgid, int sig)` |
| `pty_slave_index` | function | `kernel/pty.c:104` | `static int pty_slave_index(const char *path)` |
| `pty_write` | function | `kernel/pty.c:230` | `unsigned long pty_write(struct kfile *f, const void *buf, unsigned long n)` |
| `expires` | function | `kernel/rcu.c:193` | `* expires (ticks stalled, never a hang). No completion assert is  * possible here by design: a re...` |
| `rcu_cpu_valid` | function | `kernel/rcu.c:40` | `static int rcu_cpu_valid(int cpu)` |
| `rcu_deref` | function | `kernel/rcu.c:88` | `void *rcu_deref(void *volatile *pp)` |
| `rcu_init` | function | `kernel/rcu.c:45` | `void rcu_init(void)` |
| `rcu_me` | function | `kernel/rcu.c:13` | `static cpu_t *rcu_me(void)` |
| `rcu_me` | function | `kernel/rcu.c:17` | `static cpu_t *rcu_me(void)` |
| `rcu_note_idle` | function | `kernel/rcu.c:137` | `void rcu_note_idle(int cpu)` |
| `rcu_note_tick` | function | `kernel/rcu.c:126` | `void rcu_note_tick(int cpu)` |
| `rcu_poll` | function | `kernel/rcu.c:152` | `void rcu_poll(void)` |
| `rcu_publish` | function | `kernel/rcu.c:94` | `void rcu_publish(void *volatile *pp, void *v)` |
| `rcu_read_lock` | function | `kernel/rcu.c:63` | `void rcu_read_lock(void)` |
| `rcu_read_unlock` | function | `kernel/rcu.c:75` | `void rcu_read_unlock(void)` |
| `rcu_slot_t` | struct | `kernel/rcu.c:22` | `` |
| `rcu_state_t` | struct | `kernel/rcu.c:28` | `` |
| `SHELL_CODE_MEMORY_FAULT` | macro | `kernel/redirect.c:18` | `#define SHELL_CODE_MEMORY_FAULT` |
| `shell_report` | function | `kernel/redirect.c:27` | `void shell_report(const char *what, const char *detail)` |
| `shell_report_crash` | function | `kernel/redirect.c:20` | `void shell_report_crash(const char *name)` |
| `shell_report_exit` | function | `kernel/redirect.c:11` | `void shell_report_exit(int code)` |
| `shell_take_redirect` | function | `kernel/redirect.c:35` | `int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode)` |
| `BSP` | function | `kernel/sched.c:1799` | `* CPU believe it is the BSP (wrong per-CPU identity, two CPUs          * running the shell contex...` |
| `FSBASE` | function | `kernel/sched.c:927` | `* for FSBASE (per-proc TLS): a thread preempted after arch_prctl * would otherwise resume with whatever base the...` |
| `IRQ4` | function | `kernel/sched.c:810` | `* IRQ4 (COM1, UART IER stays 0 so it never fires) + * IRQ5 (Sound Blaster 16 DMA done). In the mask register a bit...` |
| `KSTACK_CANARY` | macro | `kernel/sched.c:184` | `#define KSTACK_CANARY` |
| `KSTACK_PAINT` | macro | `kernel/sched.c:183` | `#define KSTACK_PAINT` |
| `KSTACK_SZ` | macro | `kernel/sched.c:170` | `#define KSTACK_SZ` |
| `MSR` | function | `kernel/sched.c:2752` | `* in the MSR (the PCB field refreshes on switch-out) and its FPU * regs live in the CPU (the PCB image refreshes on...` |
| `MXCSR` | function | `kernel/sched.c:321` | `* A fresh image is explicit zeros plus the default MXCSR (0x1F80, all  * exceptions masked): fxsa...` |
| `MY_SYS_KSTK_TOP` | macro | `kernel/sched.c:55` | `#define MY_SYS_KSTK_TOP` |
| `MY_USER_LOAD_BASE` | macro | `kernel/sched.c:57` | `#define MY_USER_LOAD_BASE` |
| `MY_USER_STACK_TOP` | macro | `kernel/sched.c:56` | `#define MY_USER_STACK_TOP` |
| `NMI_IST_SLOT` | macro | `kernel/sched.c:140` | `#define NMI_IST_SLOT` |
| `NMI_IST_STACK_SZ` | macro | `kernel/sched.c:138` | `#define NMI_IST_STACK_SZ` |
| `NMI_VECTOR` | macro | `kernel/sched.c:139` | `#define NMI_VECTOR` |
| `PROC_KSTACK_OFF` | function | `kernel/sched.c:97` | `* PROC_KSTACK_OFF (it cannot use C here). The asm derives both * immediates from headers/syscall_asm.h, so this...` |
| `__attribute__` | function | `kernel/sched.c:124` | `typedef struct __attribute__((packed))` |
| `__attribute__` | function | `kernel/sched.c:158` | `typedef struct __attribute__((packed))` |
| `adopt` | function | `kernel/sched.c:3071` | `* adopt (armed by Linux O_CLOEXEC on open);` |
| `alloc_kstack` | function | `kernel/sched.c:277` | `static uint64_t alloc_kstack(void)` |
| `alloc_pid_locked` | function | `kernel/sched.c:3339` | `static int alloc_pid_locked(void)` |
| `aslr_brk_pages` | function | `kernel/sched.c:3046` | `unsigned long aslr_brk_pages(void)` |
| `aslr_dyn_base` | function | `kernel/sched.c:3048` | `unsigned long aslr_dyn_base(void)` |
| `aslr_mix` | function | `kernel/sched.c:3036` | `static unsigned long aslr_mix(unsigned long salt)` |
| `aslr_mmap_pages` | function | `kernel/sched.c:3047` | `unsigned long aslr_mmap_pages(void)` |
| `aslr_stack_bytes` | function | `kernel/sched.c:3045` | `unsigned long aslr_stack_bytes(void)` |
| `cli` | function | `kernel/sched.c:3057` | `* cli (disk PIO must never run with the timer held off);` |
| `context` | function | `kernel/sched.c:902` | `* context (anything entered via k_exec_user) is inside a syscall  * (entry swapped 0 in), and a c...` |
| `copy` | function | `kernel/sched.c:377` | `* copy (fail closed, fork refuses) instead of forging pointers. */ /* Name the link a fork could ...` |
| `cred_group_apply` | function | `kernel/sched.c:1947` | `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c,                      uint3...` |
| `cred_group_get` | function | `kernel/sched.c:1984` | `void cred_group_get(cred_t *out)` |
| `cred_group_setgroups` | function | `kernel/sched.c:1966` | `int cred_group_setgroups(uint32_t n, const uint32_t *list)` |
| `ctx_from_frame` | function | `kernel/sched.c:2653` | `static void ctx_from_frame(ctx_regs_t *c, const syscall_frame_t *f)` |
| `descriptor` | function | `kernel/sched.c:112` | `* descriptor (two slots) per CPU past the 5 stage-2 entries. */ _Static_assert((5 + 2 * MAX_CPUS) * 8 ==...` |
| `do_clone_thread` | function | `kernel/sched.c:2859` | `static long do_clone_thread(unsigned long flags, unsigned long newsp,                            ...` |
| `do_execve` | function | `kernel/sched.c:3075` | `long do_execve(char *kpath, int kargc, char **kargv)` |
| `do_exit` | function | `kernel/sched.c:2337` | `void do_exit(int code)` |
| `do_fork` | function | `kernel/sched.c:2680` | `long do_fork(void)` |
| `do_fork_ex` | function | `kernel/sched.c:2693` | `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid)` |
| `do_getpgid` | function | `kernel/sched.c:3561` | `int do_getpgid(int pid)` |
| `do_getsid` | function | `kernel/sched.c:3577` | `int do_getsid(int pid)` |
| `do_group_exit` | function | `kernel/sched.c:3007` | `void do_group_exit(int code)` |
| `do_kill` | function | `kernel/sched.c:3523` | `int do_kill(int pid)` |
| `do_kill_code` | function | `kernel/sched.c:3529` | `int do_kill_code(int pid, int code)` |
| `do_setpgid` | function | `kernel/sched.c:3593` | `int do_setpgid(int pid, int pgid)` |
| `do_setsid` | function | `kernel/sched.c:3625` | `int do_setsid(void)` |
| `do_thread_spawn` | function | `kernel/sched.c:2403` | `long do_thread_spawn(unsigned long fn, unsigned long stack,                      unsigned long arg)` |
| `do_waitpid` | function | `kernel/sched.c:3383` | `int do_waitpid(int pid)` |
| `do_waitpid_linux` | function | `kernel/sched.c:3452` | `int do_waitpid_linux(int pid, int options, int *found, int *kind)` |
| `exec_enter` | function | `kernel/sched.c:87` | `extern void exec_enter(unsigned long frame);` |
| `fork_child_settid` | function | `kernel/sched.c:2671` | `void fork_child_settid(void)` |
| `fork_report` | function | `kernel/sched.c:2686` | `static void fork_report(const char *what)` |
| `fork_trampoline` | function | `kernel/sched.c:69` | `extern void fork_trampoline(void);` |
| `fpu_alloc_clean` | function | `kernel/sched.c:333` | `static void *fpu_alloc_clean(void)` |
| `fpu_free_proc` | function | `kernel/sched.c:351` | `static void fpu_free_proc(proc_t *p)` |
| `fpu_restore_from` | function | `kernel/sched.c:329` | `static inline void fpu_restore_from(void *area)` |
| `gdb_dump_report` | function | `kernel/sched.c:711` | `void gdb_dump_report(unsigned long addr, unsigned long len)` |
| `group_threads_live_locked` | function | `kernel/sched.c:3351` | `static int group_threads_live_locked(int tgid)` |
| `here` | function | `kernel/sched.c:143` | `* smp_ap_idle_loop here (idle_proc ctx.rsp points at the top). */ static char ap_idle_stack[MAX_CPUS][4096]...` |
| `idt_init` | function | `kernel/sched.c:770` | `static void idt_init(void)` |
| `idt_set` | function | `kernel/sched.c:759` | `static void idt_set(int vec, void (*h)(void))` |
| `irqstat_report` | function | `kernel/sched.c:646` | `void irqstat_report(void)` |
| `isr_dispatch` | function | `kernel/sched.c:1220` | `void isr_dispatch(int vector, trap_frame_t *frame)` |
| `isr_stub_table` | variable | `kernel/sched.c:167` | `extern void *isr_stub_table[];` |
| `it` | function | `kernel/sched.c:3656` | `* it (SPAWN/exec point proc 0 here transiently);` |
| `itself` | function | `kernel/sched.c:2630` | `* the shell itself (use mrun first), and a CLONE_VM thread forking  * would duplicate shared stat...` |
| `kill_group_threads_locked` | function | `kernel/sched.c:2986` | `static void kill_group_threads_locked(int tgid, int except)` |
| `kstack_is_slot_end` | function | `kernel/sched.c:214` | `static int kstack_is_slot_end(uint64_t v)` |
| `kstack_of` | function | `kernel/sched.c:224` | `static uint64_t kstack_of(int j)` |
| `kstack_owner` | function | `kernel/sched.c:231` | `static int kstack_owner(uint64_t top)` |
| `kstack_paint` | function | `kernel/sched.c:186` | `static void kstack_paint(uint64_t top, unsigned long size)` |
| `kstack_report` | function | `kernel/sched.c:535` | `void kstack_report(void)` |
| `kstack_scan_serial` | function | `kernel/sched.c:246` | `static void kstack_scan_serial(void)` |
| `kstack_usage` | function | `kernel/sched.c:195` | `static int kstack_usage(uint64_t top, unsigned long size,                         unsigned long *...` |
| `live` | function | `kernel/sched.c:301` | `* every reap leaked its own stack and released a neighbour that could  * still be live (two procs...` |
| `mm_lock` | variable | `kernel/sched.c:896` | `extern spinlock_t mm_lock;` |
| `mm_owner` | function | `kernel/sched.c:487` | `static proc_t *mm_owner(proc_t *p)` |
| `mm_view_claim_current` | function | `kernel/sched.c:528` | `void mm_view_claim_current(void)` |
| `mm_view_enter` | function | `kernel/sched.c:509` | `static void mm_view_enter(proc_t *nxt)` |
| `net_counters` | function | `kernel/sched.c:649` | `extern void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);` |
| `net_rx_dropped` | variable | `kernel/sched.c:650` | `extern unsigned int net_rx_dropped;` |
| `off_lo` | type_alias | `kernel/sched.c:158` | `typedef struct __attribute__((packed)) { uint16_t off_lo;` |
| `park` | function | `kernel/sched.c:3709` | `* an image its live FPU registers would be dropped by the preempt * park (the save path skips a null area). */...` |
| `pic_eoi` | function | `kernel/sched.c:828` | `static void pic_eoi(int irq)` |
| `pic_init` | function | `kernel/sched.c:786` | `static void pic_init(void)` |
| `pit_init` | function | `kernel/sched.c:821` | `static void pit_init(void)` |
| `point` | function | `kernel/sched.c:915` | `* return address as the resume point ("continue the ISR"), which  * required the stranded ISR fra...` |
| `proc_create` | function | `kernel/sched.c:1846` | `int proc_create(const char *name, int parent_pid)` |
| `proc_get` | function | `kernel/sched.c:1840` | `proc_t *proc_get(int pid)` |
| `proc_inherit_ids` | function | `kernel/sched.c:78` | `static void proc_inherit_ids(proc_t *child, const proc_t *parent)` |
| `proc_running_anywhere` | function | `kernel/sched.c:3318` | `static int proc_running_anywhere(int pid)` |
| `proc_spawn_elf` | function | `kernel/sched.c:2185` | `int proc_spawn_elf(const char *name, void *data, unsigned size,                    int argc, char...` |
| `proc_spawn_elf_inner` | function | `kernel/sched.c:2014` | `static int proc_spawn_elf_inner(const char *name, void *data, unsigned size,                    i...` |
| `read_cr3` | function | `kernel/sched.c:89` | `static inline unsigned long read_cr3(void)` |
| `reap_autoreap_locked` | function | `kernel/sched.c:3327` | `static void reap_autoreap_locked(int tgid)` |
| `registers` | function | `kernel/sched.c:2441` | `* registers (float args would need XMM inheritance, which the * arg-passing contract does not carry: fn takes one...` |
| `res0` | type_alias | `kernel/sched.c:124` | `typedef struct __attribute__((packed)) { uint32_t res0;` |
| `returns` | function | `kernel/sched.c:2330` | `* that returns (and the resumed thread returns with IF=1). */ __asm__ volatile("cli");` |
| `rlimit_cpu_exceeded` | function | `kernel/sched.c:1199` | `int rlimit_cpu_exceeded(int pid)` |
| `sc_top_save` | variable | `kernel/sched.c:71` | `extern unsigned long sc_top_save[];` |
| `sched_ap_preempt` | function | `kernel/sched.c:1093` | `static void sched_ap_preempt(trap_frame_t *frame)` |
| `sched_idle_on_kernel_cr3` | function | `kernel/sched.c:737` | `int sched_idle_on_kernel_cr3(int cpu)` |
| `sched_init` | function | `kernel/sched.c:3646` | `void sched_init(void)` |
| `sched_lock` | function | `kernel/sched.c:467` | `* hold sched_lock (+mm_lock at the swap sites);` |
| `sched_next_locked` | function | `kernel/sched.c:947` | `static int sched_next_locked(int start, int filter)` |
| `sched_set_nice` | function | `kernel/sched.c:965` | `int sched_set_nice(int pid, int nice)` |
| `sched_tick_audio` | function | `kernel/sched.c:28` | `static void sched_tick_audio(void *ctx)` |
| `sched_tick_desktop` | function | `kernel/sched.c:34` | `static void sched_tick_desktop(void *ctx)` |
| `sched_tick_usb` | function | `kernel/sched.c:45` | `static void sched_tick_usb(void *ctx)` |
| `schedtop_report` | function | `kernel/sched.c:578` | `void schedtop_report(void)` |
| `schedule` | function | `kernel/sched.c:2227` | `* that keeps schedule()'s own rbp runs the caller's frame accesses  * (locals, leave/ret) on the ...` |
| `schedule` | function | `kernel/sched.c:2234` | `void schedule(void)` |
| `seccomp_allow_one` | function | `kernel/sched.c:981` | `int seccomp_allow_one(int pid, int n)` |
| `seccomp_denied` | function | `kernel/sched.c:988` | `int seccomp_denied(int pid, int n)` |
| `seccomp_deny_one` | function | `kernel/sched.c:974` | `int seccomp_deny_one(int pid, int n)` |
| `shares` | function | `kernel/sched.c:2711` | `* thread on another CPU kept its writable translation and wrote straight * into frames the child now shares (the...` |
| `shell_nchildren` | function | `kernel/sched.c:3497` | `int shell_nchildren(void)` |
| `shell_reap_nb` | function | `kernel/sched.c:3471` | `int shell_reap_nb(int *pid_out, int *code_out)` |
| `shell_reap_one` | function | `kernel/sched.c:3485` | `int shell_reap_one(int pid, int *code_out)` |
| `slot` | function | `kernel/sched.c:582` | `* must not eat a quarter of a 16 KB slot (see the stack discipline * contract in CLAUDE.md). Fail-closed on OOM. */...` |
| `smp_any_ap_idle` | function | `kernel/sched.c:1163` | `static int smp_any_ap_idle(void)` |
| `smp_ap_idle_loop` | function | `kernel/sched.c:1059` | `void smp_ap_idle_loop(void)` |
| `smp_claim_thread_v` | function | `kernel/sched.c:1013` | `static int smp_claim_thread_v(int vm_only)` |
| `smp_try_claim_hint` | function | `kernel/sched.c:997` | `static int smp_try_claim_hint(int pid, int vm_only)` |
| `stop_row` | struct | `kernel/sched.c:579` | `` |
| `stub` | function | `kernel/sched.c:664` | `* gdb stub (`make gdb`, then `target remote :1234` from the host). These  * helpers are the seria...` |
| `sys_ticks` | function | `kernel/sched.c:642` | `* sys_ticks (PIT 100 Hz on the BSP, broadcast as IPIs to APs);` |
| `syscall` | function | `kernel/sched.c:1339` | `* outgoing syscall (see sched_rearm_kgs). Without * this the next entry swapgs puts garbage under GS * and the pid...` |
| `timer_tick` | function | `kernel/sched.c:3641` | `void timer_tick(void)` |
| `trap_frame_t` | struct | `kernel/sched.c:743` | `` |
| `tss_init` | function | `kernel/sched.c:852` | `static void tss_init(void)` |
| `tss_init_ap` | function | `kernel/sched.c:884` | `void tss_init_ap(int cpu)` |
| `tss_write_desc` | function | `kernel/sched.c:835` | `static void tss_write_desc(int cpu)` |
| `user_trampoline` | function | `kernel/sched.c:68` | `extern void user_trampoline(void);` |
| `vma_ctx_alloc` | function | `kernel/sched.c:357` | `vma_ctx_t *vma_ctx_alloc(void)` |
| `vma_ctx_copy` | function | `kernel/sched.c:386` | `static vma_ctx_t *vma_ctx_copy(vma_ctx_t *src)` |
| `vma_ctx_free` | function | `kernel/sched.c:367` | `void vma_ctx_free(vma_ctx_t *c)` |
| `vma_load_proc` | function | `kernel/sched.c:473` | `static void vma_load_proc(proc_t *p)` |
| `vma_owned` | function | `kernel/sched.c:461` | `static int vma_owned(proc_t *p)` |
| `vma_save_proc` | function | `kernel/sched.c:469` | `static void vma_save_proc(proc_t *p)` |
| `waitpid_has_child` | function | `kernel/sched.c:3400` | `static int waitpid_has_child(int pid)` |
| `waitpid_scan` | function | `kernel/sched.c:3362` | `static int waitpid_scan(int pid, int *found)` |
| `yield` | function | `kernel/sched.c:2322` | `void yield(void)` |
| `zeroed` | function | `kernel/sched.c:3720` | `* still zeroed (kmemset happens inside idt_init) faults through a * null gate. Handlers for 32/33/44 are safe...` |
| `SCROLLBACK_ROWS` | macro | `kernel/scrollback.c:12` | `#define SCROLLBACK_ROWS` |
| `sb_capture_row0` | function | `kernel/scrollback.c:23` | `void sb_capture_row0(void)` |
| `sb_get_char` | function | `kernel/scrollback.c:41` | `char sb_get_char(int row, int col)` |
| `sb_get_count` | function | `kernel/scrollback.c:38` | `int sb_get_count(void)` |
| `sb_get_head` | function | `kernel/scrollback.c:39` | `int sb_get_head(void)` |
| `sb_init` | function | `kernel/scrollback.c:17` | `void sb_init(void)` |
| `sb_reset` | function | `kernel/scrollback.c:34` | `void sb_reset(void)` |
| `vga_scroll` | function | `kernel/scrollback.c:4` | `* Captured lazily from vga_scroll();` |
| `SBPF_MEM_ALL` | macro | `kernel/seccomp_bpf.c:14` | `#define SBPF_MEM_ALL` |
| `SBPF_MISC_MASK` | macro | `kernel/seccomp_bpf.c:13` | `#define SBPF_MISC_MASK` |
| `SBPF_MODE_MASK` | macro | `kernel/seccomp_bpf.c:11` | `#define SBPF_MODE_MASK` |
| `SBPF_OP_MASK` | macro | `kernel/seccomp_bpf.c:8` | `#define SBPF_OP_MASK` |
| `SBPF_RVAL_MASK` | macro | `kernel/seccomp_bpf.c:12` | `#define SBPF_RVAL_MASK` |
| `SBPF_SIZE_MASK` | macro | `kernel/seccomp_bpf.c:10` | `#define SBPF_SIZE_MASK` |
| `SBPF_SRC_MASK` | macro | `kernel/seccomp_bpf.c:9` | `#define SBPF_SRC_MASK` |
| `sbpf_action_rank` | function | `kernel/seccomp_bpf.c:194` | `int sbpf_action_rank(unsigned int action)` |
| `sbpf_check` | function | `kernel/seccomp_bpf.c:69` | `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch)` |
| `sbpf_load_word` | function | `kernel/seccomp_bpf.c:114` | `static unsigned int sbpf_load_word(const sbpf_data *d, unsigned off)` |
| `sbpf_opcode_ok` | function | `kernel/seccomp_bpf.c:17` | `static int sbpf_opcode_ok(const sbpf_insn *in)` |
| `sbpf_run` | function | `kernel/seccomp_bpf.c:120` | `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d)` |
| `SELECT_EBADF` | macro | `kernel/select.c:14` | `#define SELECT_EBADF` |
| `SELECT_EINVAL` | macro | `kernel/select.c:12` | `#define SELECT_EINVAL` |
| `SELECT_ENOMEM` | macro | `kernel/select.c:13` | `#define SELECT_ENOMEM` |
| `SELECT_NFDS_MAX` | macro | `kernel/select.c:24` | `#define SELECT_NFDS_MAX` |
| `SELECT_TIMEOUT_MS_MAX` | macro | `kernel/select.c:29` | `#define SELECT_TIMEOUT_MS_MAX` |
| `SELECT_TIMESPEC_BYTES` | macro | `kernel/select.c:26` | `#define SELECT_TIMESPEC_BYTES` |
| `SELECT_TIMEVAL_BYTES` | macro | `kernel/select.c:25` | `#define SELECT_TIMEVAL_BYTES` |
| `select_timeout_ms` | function | `kernel/select.c:35` | `static int select_timeout_ms(const long *t, int pselect, long *out)` |
| `COM1` | macro | `kernel/serial.c:18` | `#define COM1` |
| `serial_available` | function | `kernel/serial.c:42` | `int serial_available(void)` |
| `serial_e_count` | function | `kernel/serial.c:38` | `unsigned long serial_e_count(void)` |
| `serial_getc` | function | `kernel/serial.c:44` | `int serial_getc(void)` |
| `serial_init` | function | `kernel/serial.c:20` | `void serial_init(void)` |
| `serial_putc` | function | `kernel/serial.c:33` | `void serial_putc(char c)` |
| `serial_puts` | function | `kernel/serial.c:40` | `void serial_puts(const char *s)` |
| `serial_rx_ready` | function | `kernel/serial.c:31` | `static int serial_rx_ready(void)` |
| `serial_tx_ready` | function | `kernel/serial.c:30` | `static int serial_tx_ready(void)` |
| `BUTTON_LEFT` | macro | `kernel/settings.c:19` | `#define BUTTON_LEFT` |
| `BUTTON_RIGHT` | macro | `kernel/settings.c:20` | `#define BUTTON_RIGHT` |
| `CLOCK_DATE_CHARS` | macro | `kernel/settings.c:24` | `#define CLOCK_DATE_CHARS` |
| `CLOCK_HALF_CHARS` | macro | `kernel/settings.c:23` | `#define CLOCK_HALF_CHARS` |
| `CLOCK_SECONDS_CHARS` | macro | `kernel/settings.c:22` | `#define CLOCK_SECONDS_CHARS` |
| `CLOCK_TIME_CHARS` | macro | `kernel/settings.c:21` | `#define CLOCK_TIME_CHARS` |
| `PERCENT` | macro | `kernel/settings.c:18` | `#define PERCENT` |
| `POINTER_BASE` | macro | `kernel/settings.c:17` | `#define POINTER_BASE` |
| `SETTINGS_FILE_MAX` | macro | `kernel/settings.c:15` | `#define SETTINGS_FILE_MAX` |
| `SETTINGS_POLL_TICKS` | macro | `kernel/settings.c:16` | `#define SETTINGS_POLL_TICKS` |
| `get_clock` | function | `kernel/settings.c:45` | `static int get_clock(void)` |
| `get_date` | function | `kernel/settings.c:62` | `static int get_date(void)` |
| `get_effects` | function | `kernel/settings.c:42` | `static int get_effects(void)` |
| `get_keyboard` | function | `kernel/settings.c:51` | `static int get_keyboard(void)` |
| `get_layout` | function | `kernel/settings.c:55` | `static int get_layout(void)` |
| `get_left` | function | `kernel/settings.c:64` | `static int get_left(void)` |
| `get_name_server` | function | `kernel/settings.c:77` | `static int get_name_server(void)` |
| `get_natural` | function | `kernel/settings.c:66` | `static int get_natural(void)` |
| `get_offset` | function | `kernel/settings.c:47` | `static int get_offset(void)` |
| `get_resolution` | function | `kernel/settings.c:39` | `static int get_resolution(void)` |
| `get_seconds` | function | `kernel/settings.c:60` | `static int get_seconds(void)` |
| `get_speed` | function | `kernel/settings.c:49` | `static int get_speed(void)` |
| `get_terminal_size` | function | `kernel/settings.c:68` | `static int get_terminal_size(void)` |
| `get_volume` | function | `kernel/settings.c:43` | `static int get_volume(void)` |
| `set_clock` | function | `kernel/settings.c:46` | `static void set_clock(int v)` |
| `set_date` | function | `kernel/settings.c:63` | `static void set_date(int v)` |
| `set_keyboard` | function | `kernel/settings.c:52` | `static void set_keyboard(int v)` |
| `set_layout` | function | `kernel/settings.c:53` | `static void set_layout(int v)` |
| `set_left` | function | `kernel/settings.c:65` | `static void set_left(int v)` |
| `set_name_server` | function | `kernel/settings.c:79` | `static void set_name_server(int v)` |
| `set_natural` | function | `kernel/settings.c:67` | `static void set_natural(int v)` |
| `set_offset` | function | `kernel/settings.c:48` | `static void set_offset(int v)` |
| `set_resolution` | function | `kernel/settings.c:40` | `static void set_resolution(int v)` |
| `set_seconds` | function | `kernel/settings.c:61` | `static void set_seconds(int v)` |
| `set_speed` | function | `kernel/settings.c:50` | `static void set_speed(int v)` |
| `set_terminal_size` | function | `kernel/settings.c:69` | `static void set_terminal_size(int v)` |
| `set_volume` | function | `kernel/settings.c:44` | `static void set_volume(int v)` |
| `settings_clock_chars` | function | `kernel/settings.c:113` | `int settings_clock_chars(void)` |
| `settings_clock_text` | function | `kernel/settings.c:118` | `int settings_clock_text(char *out)` |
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
| `HTTPD_IO_CHUNK` | macro | `kernel/shell.c:2702` | `#define HTTPD_IO_CHUNK` |
| `HTTPD_REQ_CAP` | macro | `kernel/shell.c:2701` | `#define HTTPD_REQ_CAP` |
| `PIPE_HOP_MAX` | macro | `kernel/shell.c:4358` | `#define PIPE_HOP_MAX` |
| `SHELL_BUILTIN_COUNT` | macro | `kernel/shell.c:275` | `#define SHELL_BUILTIN_COUNT` |
| `SHELL_CVM_INTERP` | macro | `kernel/shell.c:65` | `#define SHELL_CVM_INTERP` |
| `SHELL_HIST_MAX` | macro | `kernel/shell.c:110` | `#define SHELL_HIST_MAX` |
| `SHELL_LS_CAP` | macro | `kernel/shell.c:2959` | `#define SHELL_LS_CAP` |
| `SHELL_RUN_DIRS` | macro | `kernel/shell.c:84` | `#define SHELL_RUN_DIRS` |
| `ShellRunDir` | struct | `kernel/shell.c:73` | `` |
| `VMA` | function | `kernel/shell.c:2345` | `* plus the live VMA (mmap) tree. The walk is bounded (64-deep explicit  * stack, 128 regions prin...` |
| `XXH_STATIC_LINKING_ONLY` | macro | `kernel/shell.c:37` | `#define XXH_STATIC_LINKING_ONLY` |
| `code` | function | `kernel/shell.c:1499` | `* the last exit code (130 when interrupted). */ /* 1 when pid is alive and stopped (job control),...` |
| `context` | function | `kernel/shell.c:1824` | `* ISR context (which corrupts the running program's state) or * nesting a second foreground run inside the wait. */...` |
| `desktop_flag` | function | `kernel/shell.c:1684` | `static void desktop_flag(const char *name)` |
| `desktop_flag_on` | function | `kernel/shell.c:1694` | `static int desktop_flag_on(const char *name)` |
| `desktop_path` | function | `kernel/shell.c:1675` | `static void desktop_path(const char *name, char *dst, unsigned cap)` |
| `desktop_srv_alive` | function | `kernel/shell.c:1716` | `static int desktop_srv_alive(void)` |
| `desktop_unflag` | function | `kernel/shell.c:908` | `static void desktop_unflag(const char *name);` |
| `driver` | function | `kernel/shell.c:3514` | `* stream through the fat: VFS driver ("img:fatpath" per open,      * registered at boot beside me...` |
| `etrel_path_trusted` | function | `kernel/shell.c:1211` | `static int etrel_path_trusted(const char *full)` |
| `flows` | function | `kernel/shell.c:1708` | `* and external flows (make wl) set it themselves. */ static void desktop_unflag(const char *name)` |
| `frame` | function | `kernel/shell.c:3972` | `* not live in this frame (stack discipline, CLAUDE.md). */ struct ps_row *snap = (struct ps_row...` |
| `gfx_parse_int` | function | `kernel/shell.c:1870` | `static int gfx_parse_int(const char *s, int *out)` |
| `job_row` | struct | `kernel/shell.c:2216` | `` |
| `line` | function | `kernel/shell.c:489` | `* to the live line (handled by the caller resetting shell_hist_idx). */ static void shell_hist_na...` |
| `ps_row` | struct | `kernel/shell.c:3970` | `` |
| `root` | function | `kernel/shell.c:708` | `* MiniFS root (where the big ELFs live under bare names), * and only the highest-priority non-empty tier is kept. An...` |
| `shell_cmd_desktop` | function | `kernel/shell.c:1732` | `static void shell_cmd_desktop(int argc, char **argv)` |
| `shell_cmd_gdb` | function | `kernel/shell.c:2540` | `static void shell_cmd_gdb(int argc, char **argv)` |
| `shell_cmd_gfx` | function | `kernel/shell.c:1887` | `static void shell_cmd_gfx(int argc, char **argv)` |
| `shell_cmd_hash` | function | `kernel/shell.c:2583` | `static void shell_cmd_hash(int argc, char **argv)` |
| `shell_cmd_jobs` | function | `kernel/shell.c:2215` | `static void shell_cmd_jobs(void)` |
| `shell_cmd_kill` | function | `kernel/shell.c:2289` | `static void shell_cmd_kill(int argc, char **argv)` |
| `shell_cmd_mem` | function | `kernel/shell.c:2312` | `static void shell_cmd_mem(void)` |
| `shell_cmd_mrun` | function | `kernel/shell.c:1582` | `static void shell_cmd_mrun(int argc, char **argv)` |
| `shell_cmd_poweroff` | function | `kernel/shell.c:1115` | `static void shell_cmd_poweroff(void)` |
| `shell_cmd_reboot` | function | `kernel/shell.c:1123` | `static void shell_cmd_reboot(void)` |
| `shell_cmd_set` | function | `kernel/shell.c:1091` | `static void shell_cmd_set(int argc, char **argv)` |
| `shell_cmd_wait` | function | `kernel/shell.c:2254` | `static void shell_cmd_wait(int argc, char **argv)` |
| `shell_cmd_wm` | function | `kernel/shell.c:2039` | `static void shell_cmd_wm(int argc, char **argv)` |
| `shell_complete_minifs_arg` | function | `kernel/shell.c:314` | `static void shell_complete_minifs_arg(const char *word, unsigned long wlen,                      ...` |
| `shell_complete_replace` | function | `kernel/shell.c:293` | `static void shell_complete_replace(char *buf, int size, int *pos,                                ...` |
| `shell_complete_tier` | function | `kernel/shell.c:281` | `static int shell_complete_tier(const char *nm)` |
| `shell_cross_cat` | function | `kernel/shell.c:3001` | `static void shell_cross_cat(const char *drv, const char *imgarg,                             cons...` |
| `shell_cross_ls` | function | `kernel/shell.c:2960` | `static void shell_cross_ls(const char *drv, const char *imgarg,                            const ...` |
| `shell_exec_builtin` | function | `kernel/shell.c:3043` | `void shell_exec_builtin(int argc, char **argv)` |
| `shell_file_is_real` | function | `kernel/shell.c:1157` | `static int shell_file_is_real(const char *resolved)` |
| `shell_focus_park` | function | `kernel/shell.c:128` | `void shell_focus_park(void)` |
| `shell_focus_restore` | function | `kernel/shell.c:133` | `void shell_focus_restore(void)` |
| `shell_has_child` | function | `kernel/shell.c:2244` | `static int shell_has_child(int pid)` |
| `shell_hist_newest_match` | function | `kernel/shell.c:472` | `static int shell_hist_newest_match(const char *prefix, unsigned long plen)` |
| `shell_hist_show` | function | `kernel/shell.c:389` | `static void shell_hist_show(char *buf, int size, int *pos, const char *text)` |
| `shell_httpd_one` | function | `kernel/shell.c:2708` | `static void shell_httpd_one(int child, const char *root)` |
| `shell_httpd_serve` | function | `kernel/shell.c:2793` | `static void shell_httpd_serve(unsigned short port, const char *root,         int max_conn)` |
| `shell_is_pipe_tok` | function | `kernel/shell.c:4360` | `static int shell_is_pipe_tok(const char *a)` |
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
| `shell_parse_long` | function | `kernel/shell.c:2504` | `int shell_parse_long(const char *s, long *out)` |
| `shell_parse_pid` | function | `kernel/shell.c:2525` | `int shell_parse_pid(const char *s, int min_pid, int *out)` |
| `shell_parse_u64` | function | `kernel/shell.c:2488` | `static int shell_parse_u64(const char *s, unsigned long *out)` |
| `shell_parse_vol` | function | `kernel/shell.c:170` | `static int shell_parse_vol(const char *s, unsigned *out)` |
| `shell_prompt` | function | `kernel/shell.c:160` | `static void shell_prompt(void)` |
| `shell_queue_launch` | function | `kernel/shell.c:99` | `void shell_queue_launch(const char *cmd)` |
| `shell_read_elf_bytes` | function | `kernel/shell.c:1434` | `int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size)` |
| `shell_readline` | function | `kernel/shell.c:381` | `static void shell_readline(void)` |
| `shell_readline_active` | function | `kernel/shell.c:127` | `int shell_readline_active(void)` |
| `shell_readline_buf` | function | `kernel/shell.c:196` | `void shell_readline_buf(char *buf, int size)` |
| `shell_readline_hist` | function | `kernel/shell.c:534` | `static void shell_readline_hist(char *buf, int size)` |
| `shell_resolve_arg` | function | `kernel/shell.c:2602` | `static int shell_resolve_arg(const char *cmd, const char *arg,                              const...` |
| `shell_resolve_run` | function | `kernel/shell.c:1169` | `static int shell_resolve_run(const char *name, char *out, unsigned cap)` |
| `shell_run` | function | `kernel/shell.c:954` | `void shell_run(void)` |
| `shell_run_any` | function | `kernel/shell.c:1797` | `int shell_run_any(const char *name, int argc, char **argv)` |
| `shell_run_bg` | function | `kernel/shell.c:1631` | `static void shell_run_bg(const char *name, int argc, char **argv)` |
| `shell_run_cvm` | function | `kernel/shell.c:1354` | `static int shell_run_cvm(const char *full, int argc, char **argv)` |
| `shell_run_dir_for` | function | `kernel/shell.c:1139` | `static const ShellRunDir *shell_run_dir_for(const char *name)` |
| `shell_run_elf_buf_path` | function | `kernel/shell.c:1251` | `static int shell_run_elf_buf_path(const char *data, unsigned size, int argc,                     ...` |
| `shell_run_elf_file` | function | `kernel/shell.c:1284` | `static int shell_run_elf_file(const char *full, int argc, char **argv)` |
| `shell_run_elf_minifs` | function | `kernel/shell.c:1297` | `static int shell_run_elf_minifs(const char *name, int argc, char **argv)` |
| `shell_run_file` | function | `kernel/shell.c:1390` | `static int shell_run_file(const char *name, int argc, char **argv)` |
| `shell_run_init` | function | `kernel/shell.c:915` | `static void shell_run_init(void)` |
| `shell_run_pipeline` | function | `kernel/shell.c:163` | `static int shell_run_pipeline(char **argv, int argc, const char *redir_path, int redir_append, int redirected);` |
| `shell_run_stage` | function | `kernel/shell.c:4399` | `static char *shell_run_stage(char **sargv, int sargc,         const char *input, unsigned long in...` |
| `shell_session_begin` | function | `kernel/shell.c:248` | `static void shell_session_begin(void)` |
| `shell_session_end` | function | `kernel/shell.c:257` | `static void shell_session_end(void)` |
| `shell_wait_fg` | function | `kernel/shell.c:1510` | `static int shell_wait_fg(int *pids, int n, int kill_on_int)` |
| `stdout` | function | `kernel/shell.c:4348` | `* the pipe exactly like stdout (`2>` is an alias of `>`). * Per-stage `exit code:` lines report to the console...` |
| `terminal` | function | `kernel/shell.c:3123` | `* sequence clears serial consoles and is swallowed without * garbage by the framebuffer terminal (vedit pattern). */...` |
| `text` | function | `kernel/shell.c:637` | `* swallowed the sequence as plain text ("5~" in the * line) and the history was unreachable from the * prompt. */...` |
| `this` | function | `kernel/shell.c:1662` | `* boot into the tiled Wayland desktop: every NK app started after * this (paint, vedit, file, nuklear, doomedit...` |
| `to` | function | `kernel/shell.c:2419` | `* actually trap to (brk/mmap/munmap/mprotect) and says so up front. */ static void shell_cmd_trac...` |
| `tree` | function | `kernel/shell.c:2201` | `* tree (mmap-heavy jobs stay best-effort), legacy blocking `run` ignores  * Ctrl+C (it never poll...` |
| `window` | function | `kernel/shell.c:1427` | `* window (proc_spawn_elf) and waits for all of them. The 100 Hz timer * preempts the BSP across the READY set, so...` |
| `SIGSTATE_EFAULT` | macro | `kernel/signal.c:39` | `#define SIGSTATE_EFAULT` |
| `SIGSTATE_EINVAL` | macro | `kernel/signal.c:40` | `#define SIGSTATE_EINVAL` |
| `SIGSTATE_ENOMEM` | macro | `kernel/signal.c:42` | `#define SIGSTATE_ENOMEM` |
| `SIGSTATE_ESRCH` | macro | `kernel/signal.c:41` | `#define SIGSTATE_ESRCH` |
| `refcount` | type_alias | `kernel/signal.c:24` | `typedef struct sig_shared { int refcount;` |
| `sig_shared` | struct | `kernel/signal.c:25` | `` |
| `sig_shared_alloc` | function | `kernel/signal.c:44` | `static sig_shared_t *sig_shared_alloc(void)` |
| `sig_shared_release` | function | `kernel/signal.c:65` | `static void sig_shared_release(sig_shared_t *sh)` |
| `signal_build_frame` | function | `kernel/signal.c:263` | `static int signal_build_frame(syscall_frame_t *f, int sig, uint64_t handler,                     ...` |
| `signal_deliver_at_return` | function | `kernel/signal.c:319` | `void signal_deliver_at_return(void)` |
| `signal_pending_current` | function | `kernel/signal.c:243` | `int signal_pending_current(void)` |
| `signal_send` | function | `kernel/signal.c:174` | `int signal_send(int pid, int sig)` |
| `signal_send_pgrp` | function | `kernel/signal.c:222` | `int signal_send_pgrp(int pgid, int sig)` |
| `signal_stop_self` | function | `kernel/signal.c:146` | `static void signal_stop_self(int sig)` |

Next: [SYMBOLS_p14.md](SYMBOLS_p14.md)

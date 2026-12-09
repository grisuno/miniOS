# Symbols (page 7 of 29)
Previous: [SYMBOLS_p6.md](SYMBOLS_p6.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `rcu_poll` | function | `headers/rcu.h:59` | `void rcu_poll(void);` |
| `rcu_publish` | function | `headers/rcu.h:55` | `void rcu_publish(void *volatile *pp, void *v);` |
| `rcu_read_lock` | function | `headers/rcu.h:52` | `void rcu_read_lock(void);` |
| `rcu_read_unlock` | function | `headers/rcu.h:53` | `void rcu_read_unlock(void);` |
| `rcu_synchronize` | function | `headers/rcu.h:60` | `long rcu_synchronize(void);` |
| `retirement` | function | `headers/rcu.h:30` | `* retirement (the writer keeps ownership) instead of dropping the free. * Callbacks run in tick context with...` |
| `RTC_H` | macro | `headers/rtc.h:2` | `#define RTC_H` |
| `rtc_days_from_civil` | function | `headers/rtc.h:18` | `static inline long rtc_days_from_civil(long y, long m, long d)` |
| `rtc_read_date` | function | `headers/rtc.h:11` | `int rtc_read_date(int *year, int *mon, int *day);` |
| `rtc_read_tod` | function | `headers/rtc.h:4` | `int rtc_read_tod(int *hour, int *min, int *sec);` |
| `rtc_wall_seconds` | function | `headers/rtc.h:33` | `int rtc_wall_seconds(unsigned long *out);` |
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
| `BOOT_CPU` | macro | `headers/sched.h:39` | `#define BOOT_CPU` |
| `CLONE_FILES` | macro | `headers/sched.h:238` | `#define CLONE_FILES` |
| `CLONE_VM` | macro | `headers/sched.h:237` | `#define CLONE_VM` |
| `CTX_RBP_OFF` | macro | `headers/sched.h:53` | `#define CTX_RBP_OFF` |
| `CTX_RFLAGS_OFF` | macro | `headers/sched.h:56` | `#define CTX_RFLAGS_OFF` |
| `CTX_RIP_OFF` | macro | `headers/sched.h:54` | `#define CTX_RIP_OFF` |
| `CTX_RSP_OFF` | macro | `headers/sched.h:55` | `#define CTX_RSP_OFF` |
| `DESKTOP_TICK_INTERVAL` | macro | `headers/sched.h:356` | `#define DESKTOP_TICK_INTERVAL` |
| `EXECVE_MAX_ARG` | macro | `headers/sched.h:479` | `#define EXECVE_MAX_ARG` |
| `EXECVE_MAX_ARGS` | macro | `headers/sched.h:478` | `#define EXECVE_MAX_ARGS` |
| `FPU_MXCSR_DEFAULT` | macro | `headers/sched.h:199` | `#define FPU_MXCSR_DEFAULT` |
| `FPU_MXCSR_OFF` | macro | `headers/sched.h:198` | `#define FPU_MXCSR_OFF` |
| `FPU_SAVE_SZ` | macro | `headers/sched.h:197` | `#define FPU_SAVE_SZ` |
| `LINUX_CLONE_CHILD_CLEARTID` | macro | `headers/sched.h:254` | `#define LINUX_CLONE_CHILD_CLEARTID` |
| `LINUX_CLONE_CHILD_SETTID` | macro | `headers/sched.h:257` | `#define LINUX_CLONE_CHILD_SETTID` |
| `LINUX_CLONE_DETACHED` | macro | `headers/sched.h:255` | `#define LINUX_CLONE_DETACHED` |
| `LINUX_CLONE_FILES` | macro | `headers/sched.h:243` | `#define LINUX_CLONE_FILES` |
| `LINUX_CLONE_FORK_OK` | macro | `headers/sched.h:268` | `#define LINUX_CLONE_FORK_OK` |
| `LINUX_CLONE_FS` | macro | `headers/sched.h:242` | `#define LINUX_CLONE_FS` |
| `LINUX_CLONE_IO` | macro | `headers/sched.h:259` | `#define LINUX_CLONE_IO` |
| `LINUX_CLONE_NEWNS` | macro | `headers/sched.h:250` | `#define LINUX_CLONE_NEWNS` |
| `LINUX_CLONE_NEWNS_MASK` | macro | `headers/sched.h:258` | `#define LINUX_CLONE_NEWNS_MASK` |
| `LINUX_CLONE_PARENT` | macro | `headers/sched.h:248` | `#define LINUX_CLONE_PARENT` |
| `LINUX_CLONE_PARENT_SETTID` | macro | `headers/sched.h:253` | `#define LINUX_CLONE_PARENT_SETTID` |
| `LINUX_CLONE_PIDFD` | macro | `headers/sched.h:245` | `#define LINUX_CLONE_PIDFD` |
| `LINUX_CLONE_PTRACE` | macro | `headers/sched.h:246` | `#define LINUX_CLONE_PTRACE` |
| `LINUX_CLONE_SETTLS` | macro | `headers/sched.h:252` | `#define LINUX_CLONE_SETTLS` |
| `LINUX_CLONE_SIGHAND` | macro | `headers/sched.h:244` | `#define LINUX_CLONE_SIGHAND` |
| `LINUX_CLONE_SIGNAL_MASK` | macro | `headers/sched.h:240` | `#define LINUX_CLONE_SIGNAL_MASK` |
| `LINUX_CLONE_SYSVSEM` | macro | `headers/sched.h:251` | `#define LINUX_CLONE_SYSVSEM` |
| `LINUX_CLONE_THREAD` | macro | `headers/sched.h:249` | `#define LINUX_CLONE_THREAD` |
| `LINUX_CLONE_THREAD_OK` | macro | `headers/sched.h:263` | `#define LINUX_CLONE_THREAD_OK` |
| `LINUX_CLONE_UNTRACED` | macro | `headers/sched.h:256` | `#define LINUX_CLONE_UNTRACED` |
| `LINUX_CLONE_VFORK` | macro | `headers/sched.h:247` | `#define LINUX_CLONE_VFORK` |
| `LINUX_CLONE_VM` | macro | `headers/sched.h:241` | `#define LINUX_CLONE_VM` |
| `LINUX_SIGCHLD` | macro | `headers/sched.h:260` | `#define LINUX_SIGCHLD` |
| `LINUX_WCONTINUED` | macro | `headers/sched.h:511` | `#define LINUX_WCONTINUED` |
| `LINUX_WNOHANG` | macro | `headers/sched.h:505` | `#define LINUX_WNOHANG` |
| `LINUX_WUNTRACED` | macro | `headers/sched.h:510` | `#define LINUX_WUNTRACED` |
| `MAX_CPUS` | macro | `headers/sched.h:38` | `#define MAX_CPUS` |
| `MAX_PROCS` | macro | `headers/sched.h:33` | `#define MAX_PROCS` |
| `NICE_DEFAULT` | macro | `headers/sched.h:226` | `#define NICE_DEFAULT` |
| `NICE_MAX` | macro | `headers/sched.h:225` | `#define NICE_MAX` |
| `NICE_MIN` | macro | `headers/sched.h:224` | `#define NICE_MIN` |
| `PROC_BLOCKED` | macro | `headers/sched.h:21` | `#define PROC_BLOCKED` |
| `PROC_FPU_OFF` | macro | `headers/sched.h:187` | `#define PROC_FPU_OFF` |
| `PROC_FREE` | macro | `headers/sched.h:18` | `#define PROC_FREE` |
| `PROC_FSBASE_OFF` | macro | `headers/sched.h:195` | `#define PROC_FSBASE_OFF` |
| `PROC_KSTACK_OFF` | macro | `headers/sched.h:182` | `#define PROC_KSTACK_OFF` |
| `PROC_KSTACK_SZ` | macro | `headers/sched.h:35` | `#define PROC_KSTACK_SZ` |
| `PROC_PID_OFF` | macro | `headers/sched.h:194` | `#define PROC_PID_OFF` |
| `PROC_READY` | macro | `headers/sched.h:19` | `#define PROC_READY` |
| `PROC_RUNNING` | macro | `headers/sched.h:20` | `#define PROC_RUNNING` |
| `PROC_STOPPED` | macro | `headers/sched.h:30` | `#define PROC_STOPPED` |
| `PROC_SWITCHING` | macro | `headers/sched.h:26` | `#define PROC_SWITCHING` |
| `PROC_T_SIZE` | macro | `headers/sched.h:164` | `#define PROC_T_SIZE` |
| `PROC_UMASK_DEFAULT` | macro | `headers/sched.h:34` | `#define PROC_UMASK_DEFAULT` |
| `PROC_ZOMBIE` | macro | `headers/sched.h:22` | `#define PROC_ZOMBIE` |
| `RLIM_AS` | macro | `headers/sched.h:219` | `#define RLIM_AS` |
| `RLIM_CPU` | macro | `headers/sched.h:220` | `#define RLIM_CPU` |
| `RLIM_EXIT_CPU` | macro | `headers/sched.h:222` | `#define RLIM_EXIT_CPU` |
| `RLIM_NOFILE` | macro | `headers/sched.h:221` | `#define RLIM_NOFILE` |
| `RLIM_OP_GET` | macro | `headers/sched.h:218` | `#define RLIM_OP_GET` |
| `RLIM_OP_SET` | macro | `headers/sched.h:217` | `#define RLIM_OP_SET` |
| `SCHED_BASE_QUANTUM` | macro | `headers/sched.h:231` | `#define SCHED_BASE_QUANTUM` |
| `SCHED_H` | macro | `headers/sched.h:2` | `#define SCHED_H` |
| `SCHED_NICE_MULT_CHARGE` | macro | `headers/sched.h:233` | `#define SCHED_NICE_MULT_CHARGE` |
| `SCHED_NICE_MULT_KEY` | macro | `headers/sched.h:232` | `#define SCHED_NICE_MULT_KEY` |
| `SCHED_NICE_OFFSET` | macro | `headers/sched.h:234` | `#define SCHED_NICE_OFFSET` |
| `SECCOMP_BIT` | macro | `headers/sched.h:205` | `#define SECCOMP_BIT(n)` |
| `SECCOMP_MAX` | macro | `headers/sched.h:204` | `#define SECCOMP_MAX` |
| `SECCOMP_MIN` | macro | `headers/sched.h:203` | `#define SECCOMP_MIN` |
| `SECCOMP_OP_ALLOW_ONE` | macro | `headers/sched.h:209` | `#define SECCOMP_OP_ALLOW_ONE` |
| `SECCOMP_OP_DENY_ALL` | macro | `headers/sched.h:210` | `#define SECCOMP_OP_DENY_ALL` |
| `SECCOMP_OP_DENY_ONE` | macro | `headers/sched.h:208` | `#define SECCOMP_OP_DENY_ONE` |
| `TSS_SEL` | macro | `headers/sched.h:412` | `#define TSS_SEL(cpu)` |
| `USER_FAULT_SIGNAL` | macro | `headers/sched.h:474` | `#define USER_FAULT_SIGNAL` |
| `WAITPID_EINTR` | macro | `headers/sched.h:506` | `#define WAITPID_EINTR` |
| `WAITPID_NOCHILD` | macro | `headers/sched.h:512` | `#define WAITPID_NOCHILD` |
| `WAITPID_NONE` | macro | `headers/sched.h:502` | `#define WAITPID_NONE` |
| `WAIT_KIND_CONTINUED` | macro | `headers/sched.h:509` | `#define WAIT_KIND_CONTINUED` |
| `WAIT_KIND_NONE` | macro | `headers/sched.h:507` | `#define WAIT_KIND_NONE` |
| `WAIT_KIND_STOPPED` | macro | `headers/sched.h:508` | `#define WAIT_KIND_STOPPED` |
| `__attribute__` | function | `headers/sched.h:415` | `typedef struct __attribute__((packed))` |
| `ap_idle_proc` | variable | `headers/sched.h:396` | `extern proc_t ap_idle_proc[MAX_CPUS];` |
| `aslr_brk_pages` | function | `headers/sched.h:486` | `unsigned long aslr_brk_pages(void);` |
| `aslr_dyn_base` | function | `headers/sched.h:488` | `unsigned long aslr_dyn_base(void);` |
| `aslr_mmap_pages` | function | `headers/sched.h:487` | `unsigned long aslr_mmap_pages(void);` |
| `aslr_stack_bytes` | function | `headers/sched.h:485` | `unsigned long aslr_stack_bytes(void);` |
| `bsp_idtr` | variable | `headers/sched.h:416` | `extern idtr_t bsp_idtr;` |
| `bytes` | function | `headers/sched.h:213` | `* RLIM_AS total user bytes (brk growth + mmap) beyond the load base * RLIM_CPU timer ticks of CPU time, then...` |
| `caller` | function | `headers/sched.h:532` | `* caller (shell mrun) reaps it with do_waitpid. Returns pid or -1. * Programs using mmap/VMA or expecting a shared...` |
| `cpu` | struct | `headers/sched.h:308` | `` |
| `cpu_count` | variable | `headers/sched.h:335` | `extern int cpu_count;` |
| `cpu_idle_ticks` | variable | `headers/sched.h:404` | `extern volatile unsigned long cpu_idle_ticks[MAX_CPUS];` |
| `cpus` | variable | `headers/sched.h:334` | `extern cpu_t cpus[MAX_CPUS];` |
| `cred_group_apply` | function | `headers/sched.h:176` | `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t *old_id);` |
| `cred_group_get` | function | `headers/sched.h:179` | `void cred_group_get(cred_t *out);` |
| `cred_group_setgroups` | function | `headers/sched.h:178` | `int cred_group_setgroups(uint32_t n, const uint32_t *list);` |
| `ctx_regs_t` | struct | `headers/sched.h:42` | `` |
| `current_pid` | macro | `headers/sched.h:352` | `#define current_pid` |
| `do_clone` | function | `headers/sched.h:451` | `long do_clone(long flags, long newsp);` |
| `do_execve` | function | `headers/sched.h:494` | `long do_execve(char *kpath, int kargc, char **kargv);` |
| `do_exit` | function | `headers/sched.h:450` | `void do_exit(int code);` |
| `do_fork` | function | `headers/sched.h:452` | `long do_fork(void);` |
| `do_fork_ex` | function | `headers/sched.h:453` | `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid);` |
| `do_getpgid` | function | `headers/sched.h:519` | `int do_getpgid(int pid);` |
| `do_getsid` | function | `headers/sched.h:522` | `int do_getsid(int pid);` |
| `do_group_exit` | function | `headers/sched.h:456` | `void do_group_exit(int code);` |
| `do_kill` | function | `headers/sched.h:514` | `int do_kill(int pid);` |
| `do_kill_code` | function | `headers/sched.h:458` | `int do_kill_code(int pid, int code);` |
| `do_linux_clone` | function | `headers/sched.h:454` | `long do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid, unsigned long ctid, unsigned long...` |
| `do_setpgid` | function | `headers/sched.h:520` | `int do_setpgid(int pid, int pgid);` |
| `do_setsid` | function | `headers/sched.h:521` | `int do_setsid(void);` |
| `do_thread_spawn` | function | `headers/sched.h:495` | `long do_thread_spawn(unsigned long fn, unsigned long stack, unsigned long arg);` |
| `do_waitpid` | function | `headers/sched.h:497` | `int do_waitpid(int pid);` |
| `do_waitpid_linux` | function | `headers/sched.h:513` | `int do_waitpid_linux(int pid, int options, int *found, int *kind);` |
| `do_waitpid_nb` | function | `headers/sched.h:498` | `int do_waitpid_nb(int pid);` |
| `entry` | function | `headers/sched.h:167` | `* private view with one KFILE ref per live entry (0 on OOM), release * drops the view at reap, cloexec closes marked...` |
| `failure` | function | `headers/sched.h:493` | `* failure (negative errno);` |
| `first` | function | `headers/sched.h:272` | `* address first (SYSCALL_FRAME_WORDS in syscall_asm.h). It ends exactly at * the saved top (sc_top_save[pid]);` |
| `fork_child_settid` | function | `headers/sched.h:475` | `void fork_child_settid(void);` |
| `gdb_dump_report` | function | `headers/sched.h:424` | `void gdb_dump_report(unsigned long addr, unsigned long len);` |
| `gdb_regs_report` | function | `headers/sched.h:423` | `void gdb_regs_report(int pid);` |
| `group` | function | `headers/sched.h:117` | `* process is its own group (tgid == pid);` |
| `irqstat_report` | function | `headers/sched.h:422` | `void irqstat_report(void);` |
| `isr_cnt_kbd` | variable | `headers/sched.h:425` | `extern volatile unsigned long isr_cnt_kbd;` |
| `isr_cnt_mouse` | variable | `headers/sched.h:426` | `extern volatile unsigned long isr_cnt_mouse;` |
| `isr_cnt_sb16` | variable | `headers/sched.h:427` | `extern volatile unsigned long isr_cnt_sb16;` |
| `kfd_view_cloexec` | function | `headers/sched.h:180` | `void kfd_view_cloexec(void);` |
| `kfd_view_copy` | function | `headers/sched.h:170` | `int kfd_view_copy(proc_t *child, proc_t *parent);` |
| `kfd_view_release` | function | `headers/sched.h:171` | `void kfd_view_release(proc_t *p);` |
| `kfd_view_root` | function | `headers/sched.h:181` | `kfd_view_t *kfd_view_root(void);` |
| `kfd_view_t` | type_alias | `headers/sched.h:12` | `typedef struct kfd_view kfd_view_t;` |
| `kstack_report` | function | `headers/sched.h:420` | `void kstack_report(void);` |
| `limit` | type_alias | `headers/sched.h:415` | `typedef struct __attribute__((packed)) { uint16_t limit;` |
| `mm_view_claim_current` | function | `headers/sched.h:457` | `void mm_view_claim_current(void);` |
| `proc_count` | variable | `headers/sched.h:374` | `extern int proc_count;` |
| `proc_create` | function | `headers/sched.h:430` | `int proc_create(const char *name, int parent_pid);` |
| `proc_get` | function | `headers/sched.h:431` | `proc_t *proc_get(int pid);` |
| `proc_t` | struct | `headers/sched.h:59` | `` |
| `procs` | variable | `headers/sched.h:373` | `extern proc_t procs[MAX_PROCS];` |
| `pt_clone_user` | function | `headers/sched.h:526` | `uint64_t pt_clone_user(uint64_t parent_cr3);` |
| `pt_free_user` | function | `headers/sched.h:527` | `void pt_free_user(uint64_t cr3);` |
| `resume_iretq` | function | `headers/sched.h:448` | `void resume_iretq(void);` |
| `rlimit_cpu_exceeded` | function | `headers/sched.h:437` | `int rlimit_cpu_exceeded(int pid);` |
| `rlimit_cpu_tick` | function | `headers/sched.h:438` | `void rlimit_cpu_tick(int pid);` |
| `sched_idle_on_kernel_cr3` | function | `headers/sched.h:399` | `int sched_idle_on_kernel_cr3(int cpu);` |
| `sched_init` | function | `headers/sched.h:419` | `void sched_init(void);` |
| `sched_lock` | variable | `headers/sched.h:377` | `extern spinlock_t sched_lock;` |
| `sched_ready` | variable | `headers/sched.h:378` | `extern volatile int sched_ready;` |
| `sched_set_nice` | function | `headers/sched.h:433` | `int sched_set_nice(int pid, int nice);` |
| `schedtop_report` | function | `headers/sched.h:421` | `void schedtop_report(void);` |
| `schedule` | function | `headers/sched.h:432` | `void schedule(void);` |
| `seccomp_allow_one` | function | `headers/sched.h:435` | `int seccomp_allow_one(int pid, int n);` |
| `seccomp_denied` | function | `headers/sched.h:436` | `int seccomp_denied(int pid, int n);` |
| `seccomp_deny_one` | function | `headers/sched.h:434` | `int seccomp_deny_one(int pid, int n);` |
| `shell_nchildren` | function | `headers/sched.h:501` | `int shell_nchildren(void);` |
| `shell_reap_nb` | function | `headers/sched.h:499` | `int shell_reap_nb(int *pid_out, int *code_out);` |
| `shell_reap_one` | function | `headers/sched.h:500` | `int shell_reap_one(int pid, int *code_out);` |
| `signal_deliver_at_return` | function | `headers/sched.h:469` | `void signal_deliver_at_return(void);` |
| `signal_notify_locked` | function | `headers/sched.h:468` | `void signal_notify_locked(proc_t *parent, int sig);` |
| `signal_pending_current` | function | `headers/sched.h:467` | `int signal_pending_current(void);` |
| `signal_send` | function | `headers/sched.h:465` | `int signal_send(int pid, int sig);` |
| `signal_send_pgrp` | function | `headers/sched.h:466` | `int signal_send_pgrp(int pgid, int sig);` |
| `sigstate` | struct | `headers/sched.h:15` | `` |
| `sigstate_exec` | function | `headers/sched.h:464` | `void sigstate_exec(struct sigstate *st);` |
| `sigstate_fork` | function | `headers/sched.h:461` | `struct sigstate *sigstate_fork(struct sigstate *parent);` |
| `sigstate_release` | function | `headers/sched.h:463` | `void sigstate_release(struct sigstate *st);` |
| `sigstate_share` | function | `headers/sched.h:462` | `struct sigstate *sigstate_share(struct sigstate *parent);` |
| `smp_ap_idle_loop` | function | `headers/sched.h:429` | `void smp_ap_idle_loop(void);` |
| `smp_dbg_bad_gs` | variable | `headers/sched.h:407` | `extern volatile unsigned smp_dbg_bad_gs;` |
| `smp_dispatches` | variable | `headers/sched.h:400` | `extern volatile unsigned long smp_dispatches[MAX_CPUS];` |
| `smp_idle_polls` | variable | `headers/sched.h:401` | `extern volatile unsigned long smp_idle_polls[MAX_CPUS];` |
| `switch_save_only` | function | `headers/sched.h:441` | `void switch_save_only(proc_t *prev);` |
| `switch_to` | function | `headers/sched.h:439` | `void switch_to(proc_t *prev, proc_t *next);` |
| `switch_to_notrap` | function | `headers/sched.h:440` | `void switch_to_notrap(proc_t *prev, proc_t *next);` |
| `sys_linux_sigaction` | function | `headers/sched.h:470` | `long sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_sigprocmask` | function | `headers/sched.h:471` | `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_sigreturn` | function | `headers/sched.h:472` | `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_ticks` | variable | `headers/sched.h:375` | `extern volatile uint64_t sys_ticks;` |
| `syscall_frame_current` | function | `headers/sched.h:285` | `const syscall_frame_t *syscall_frame_current(void);` |
| `syscall_frame_t` | struct | `headers/sched.h:275` | `` |
| `timer_tick` | function | `headers/sched.h:523` | `void timer_tick(void);` |
| `tss_init_ap` | function | `headers/sched.h:428` | `void tss_init_ap(int cpu);` |
| `user_program_active` | variable | `headers/sched.h:376` | `extern volatile int user_program_active;` |
| `yield` | function | `headers/sched.h:449` | `void yield(void);` |
| `SBPF_A` | macro | `headers/seccomp_bpf.h:84` | `#define SBPF_A` |
| `SBPF_ABS` | macro | `headers/seccomp_bpf.h:63` | `#define SBPF_ABS` |
| `SBPF_ADD` | macro | `headers/seccomp_bpf.h:66` | `#define SBPF_ADD` |
| `SBPF_ALU` | macro | `headers/seccomp_bpf.h:57` | `#define SBPF_ALU` |
| `SBPF_AND` | macro | `headers/seccomp_bpf.h:71` | `#define SBPF_AND` |
| `SBPF_AUDIT_ARCH_X86_64` | macro | `headers/seccomp_bpf.h:49` | `#define SBPF_AUDIT_ARCH_X86_64` |
| `SBPF_CLASS` | macro | `headers/seccomp_bpf.h:52` | `#define SBPF_CLASS(c)` |
| `SBPF_DATA_SIZE` | macro | `headers/seccomp_bpf.h:31` | `#define SBPF_DATA_SIZE` |
| `SBPF_DIV` | macro | `headers/seccomp_bpf.h:69` | `#define SBPF_DIV` |
| `SBPF_ERR_INVALID` | macro | `headers/seccomp_bpf.h:35` | `#define SBPF_ERR_INVALID` |
| `SBPF_IMM` | macro | `headers/seccomp_bpf.h:62` | `#define SBPF_IMM` |
| `SBPF_JA` | macro | `headers/seccomp_bpf.h:77` | `#define SBPF_JA` |
| `SBPF_JEQ` | macro | `headers/seccomp_bpf.h:78` | `#define SBPF_JEQ` |
| `SBPF_JGE` | macro | `headers/seccomp_bpf.h:80` | `#define SBPF_JGE` |
| `SBPF_JGT` | macro | `headers/seccomp_bpf.h:79` | `#define SBPF_JGT` |
| `SBPF_JMP` | macro | `headers/seccomp_bpf.h:58` | `#define SBPF_JMP` |
| `SBPF_JSET` | macro | `headers/seccomp_bpf.h:81` | `#define SBPF_JSET` |
| `SBPF_K` | macro | `headers/seccomp_bpf.h:82` | `#define SBPF_K` |
| `SBPF_LD` | macro | `headers/seccomp_bpf.h:53` | `#define SBPF_LD` |
| `SBPF_LDX` | macro | `headers/seccomp_bpf.h:54` | `#define SBPF_LDX` |
| `SBPF_LEN` | macro | `headers/seccomp_bpf.h:65` | `#define SBPF_LEN` |
| `SBPF_LSH` | macro | `headers/seccomp_bpf.h:72` | `#define SBPF_LSH` |
| `SBPF_MAX_INSNS` | macro | `headers/seccomp_bpf.h:30` | `#define SBPF_MAX_INSNS` |
| `SBPF_MEM` | macro | `headers/seccomp_bpf.h:64` | `#define SBPF_MEM` |
| `SBPF_MEMWORDS` | macro | `headers/seccomp_bpf.h:32` | `#define SBPF_MEMWORDS` |
| `SBPF_MISC` | macro | `headers/seccomp_bpf.h:60` | `#define SBPF_MISC` |
| `SBPF_MOD` | macro | `headers/seccomp_bpf.h:75` | `#define SBPF_MOD` |
| `SBPF_MUL` | macro | `headers/seccomp_bpf.h:68` | `#define SBPF_MUL` |
| `SBPF_NEG` | macro | `headers/seccomp_bpf.h:74` | `#define SBPF_NEG` |
| `SBPF_OR` | macro | `headers/seccomp_bpf.h:70` | `#define SBPF_OR` |
| `SBPF_RET` | macro | `headers/seccomp_bpf.h:59` | `#define SBPF_RET` |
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
| `SBPF_RSH` | macro | `headers/seccomp_bpf.h:73` | `#define SBPF_RSH` |
| `SBPF_SHIFT_MAX` | macro | `headers/seccomp_bpf.h:34` | `#define SBPF_SHIFT_MAX` |
| `SBPF_ST` | macro | `headers/seccomp_bpf.h:55` | `#define SBPF_ST` |
| `SBPF_STX` | macro | `headers/seccomp_bpf.h:56` | `#define SBPF_STX` |
| `SBPF_SUB` | macro | `headers/seccomp_bpf.h:67` | `#define SBPF_SUB` |
| `SBPF_TAX` | macro | `headers/seccomp_bpf.h:85` | `#define SBPF_TAX` |
| `SBPF_TXA` | macro | `headers/seccomp_bpf.h:86` | `#define SBPF_TXA` |
| `SBPF_W` | macro | `headers/seccomp_bpf.h:61` | `#define SBPF_W` |
| `SBPF_WORD` | macro | `headers/seccomp_bpf.h:33` | `#define SBPF_WORD` |
| `SBPF_X` | macro | `headers/seccomp_bpf.h:83` | `#define SBPF_X` |
| `SBPF_XOR` | macro | `headers/seccomp_bpf.h:76` | `#define SBPF_XOR` |
| `SECCOMP_BPF_H` | macro | `headers/seccomp_bpf.h:12` | `#define SECCOMP_BPF_H` |
| `sbpf_action_rank` | function | `headers/seccomp_bpf.h:104` | `int sbpf_action_rank(unsigned int action);` |
| `sbpf_check` | function | `headers/seccomp_bpf.h:95` | `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch);` |
| `sbpf_data` | struct | `headers/seccomp_bpf.h:23` | `` |
| `sbpf_insn` | struct | `headers/seccomp_bpf.h:15` | `` |
| `sbpf_run` | function | `headers/seccomp_bpf.h:100` | `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d);` |
| `SELECT_FD_SETSIZE` | macro | `headers/select_map.h:20` | `#define SELECT_FD_SETSIZE` |
| `SELECT_FD_SET_BYTES` | macro | `headers/select_map.h:21` | `#define SELECT_FD_SET_BYTES` |
| `SELECT_MAP_H` | macro | `headers/select_map.h:2` | `#define SELECT_MAP_H` |
| `SELECT_POLLERR` | macro | `headers/select_map.h:27` | `#define SELECT_POLLERR` |
| `SELECT_POLLHUP` | macro | `headers/select_map.h:28` | `#define SELECT_POLLHUP` |
| `SELECT_POLLIN` | macro | `headers/select_map.h:24` | `#define SELECT_POLLIN` |
| `SELECT_POLLNVAL` | macro | `headers/select_map.h:29` | `#define SELECT_POLLNVAL` |
| `SELECT_POLLOUT` | macro | `headers/select_map.h:26` | `#define SELECT_POLLOUT` |
| `SELECT_POLLPRI` | macro | `headers/select_map.h:25` | `#define SELECT_POLLPRI` |
| `select_fd_isset` | function | `headers/select_map.h:37` | `static inline int select_fd_isset(const unsigned char *set, int fd)` |
| `select_fd_put` | function | `headers/select_map.h:41` | `static inline void select_fd_put(unsigned char *set, int fd)` |
| `select_poll_badfd` | function | `headers/select_map.h:131` | `static inline int select_poll_badfd(const select_pollfd_t *pfd,                                  ...` |
| `select_poll_build` | function | `headers/select_map.h:66` | `static inline unsigned select_poll_build(select_pollfd_t *pfd,                                   ...` |
| `select_poll_count` | function | `headers/select_map.h:46` | `static inline unsigned select_poll_count(const unsigned char *r,                                 ...` |
| `select_poll_result` | function | `headers/select_map.h:95` | `static inline unsigned select_poll_result(unsigned char *rout,                                   ...` |
| `select_pollfd_t` | struct | `headers/select_map.h:31` | `` |
| `CMD_BUF_SZ` | macro | `headers/shell.h:14` | `#define CMD_BUF_SZ` |
| `MAX_ARGS` | macro | `headers/shell.h:15` | `#define MAX_ARGS` |
| `SHELL_H` | macro | `headers/shell.h:2` | `#define SHELL_H` |
| `shell_cmd_sh` | function | `headers/shell.h:45` | `int shell_cmd_sh(int argc, char **argv);` |
| `shell_login_post` | function | `headers/shell.h:40` | `int shell_login_post(const cred_t *c);` |
| `shell_parse` | function | `headers/shell.h:22` | `int shell_parse(char *line, char **argv, int max_args);` |
| `shell_parse_long` | function | `headers/shell.h:30` | `int shell_parse_long(const char *s, long *out);` |
| `shell_parse_pid` | function | `headers/shell.h:35` | `int shell_parse_pid(const char *s, int min_pid, int *out);` |
| `shell_readline_buf` | function | `headers/shell.h:19` | `void shell_readline_buf(char *buf, int size);` |
| `SIGN_DESC_BYTES` | macro | `headers/sign.h:24` | `#define SIGN_DESC_BYTES` |
| `SIGN_H` | macro | `headers/sign.h:17` | `#define SIGN_H` |
| `SIGN_KEYS` | macro | `headers/sign.h:21` | `#define SIGN_KEYS` |
| `SIGN_KEY_DEV` | macro | `headers/sign.h:19` | `#define SIGN_KEY_DEV` |
| `SIGN_KEY_PROD` | macro | `headers/sign.h:20` | `#define SIGN_KEY_PROD` |
| `SIGN_NOTE_TYPE` | macro | `headers/sign.h:25` | `#define SIGN_NOTE_TYPE` |
| `SIGN_PUB_BYTES` | macro | `headers/sign.h:22` | `#define SIGN_PUB_BYTES` |
| `SIGN_SIG_BYTES` | macro | `headers/sign.h:23` | `#define SIGN_SIG_BYTES` |
| `ed25519_verify` | function | `headers/sign.h:75` | `int ed25519_verify(const unsigned char sig[64], const unsigned char *msg, unsigned long msglen, const unsigned char...` |
| `ed_sha` | struct | `headers/sign.h:61` | `` |
| `ed_sha512_final` | function | `headers/sign.h:71` | `void ed_sha512_final(ed_sha *c, unsigned char out[64]);` |
| `ed_sha512_init` | function | `headers/sign.h:69` | `void ed_sha512_init(ed_sha *c);` |
| `ed_sha512_update` | function | `headers/sign.h:70` | `void ed_sha512_update(ed_sha *c, const unsigned char *data, unsigned long len);` |
| `sign_pubkey` | function | `headers/sign.h:47` | `static inline const unsigned char *sign_pubkey(unsigned id)` |
| `SMP_H` | macro | `headers/smp.h:2` | `#define SMP_H` |
| `lapic_cal_10ms` | variable | `headers/smp.h:38` | `extern unsigned lapic_cal_10ms;` |
| `lapic_cal_valid` | variable | `headers/smp.h:39` | `extern int lapic_cal_valid;` |
| `smp_ap_entry` | function | `headers/smp.h:42` | `void smp_ap_entry(void);` |
| `smp_dbg_ipis` | variable | `headers/smp.h:32` | `extern volatile unsigned smp_dbg_ipis;` |
| `smp_dbg_lvt` | variable | `headers/smp.h:31` | `extern volatile unsigned smp_dbg_lvt;` |
| `smp_dbg_sent` | variable | `headers/smp.h:33` | `extern volatile unsigned smp_dbg_sent;` |
| `smp_dbg_svr` | variable | `headers/smp.h:30` | `extern volatile unsigned smp_dbg_svr;` |
| `smp_init` | function | `headers/smp.h:41` | `void smp_init(void);` |
| `smp_ipi_broadcast` | function | `headers/smp.h:43` | `void smp_ipi_broadcast(int vector);` |
| `smp_lock` | variable | `headers/smp.h:25` | `extern spinlock_t smp_lock;` |
| `smp_nmi_broadcast` | function | `headers/smp.h:44` | `void smp_nmi_broadcast(void);` |
| `SPAWN_H` | macro | `headers/spawn.h:2` | `#define SPAWN_H` |
| `spawn_backup` | function | `headers/spawn.h:28` | `int spawn_backup(spawn_ctx_t *ctx);` |
| `spawn_copy_argv` | function | `headers/spawn.h:39` | `char **spawn_copy_argv(int argc, const char **uargv);` |
| `spawn_ctx_t` | struct | `headers/spawn.h:9` | `` |
| `spawn_execute` | function | `headers/spawn.h:50` | `int spawn_execute(const char *resolved, const char *redirect, unsigned char *data, unsigned data_size, int argc...` |
| `spawn_free_argv` | function | `headers/spawn.h:42` | `void spawn_free_argv(char **kargv, int argc);` |
| `spawn_image_owner` | function | `headers/spawn.h:46` | `int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid, uint32_t *mode);` |
| `spawn_load_image` | function | `headers/spawn.h:45` | `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out);` |
| `spawn_restore` | function | `headers/spawn.h:31` | `void spawn_restore(spawn_ctx_t *ctx);` |
| `spawn_validate_argv` | function | `headers/spawn.h:34` | `int spawn_validate_argv(int argc, const char **uargv);` |
| `SPINLOCK_H` | macro | `headers/spinlock.h:2` | `#define SPINLOCK_H` |
| `SPINLOCK_INIT` | macro | `headers/spinlock.h:44` | `#define SPINLOCK_INIT` |
| `irqflags_t` | type_alias | `headers/spinlock.h:41` | `typedef unsigned long irqflags_t;` |
| `spin_init` | function | `headers/spinlock.h:46` | `static inline void spin_init(spinlock_t *lock)` |
| `spin_lock` | function | `headers/spinlock.h:58` | `static inline void spin_lock(spinlock_t *lock)` |
| `spin_lock` | function | `headers/spinlock.h:107` | `static inline void spin_lock(spinlock_t *lock)` |
| `spin_lock_irqsave` | function | `headers/spinlock.h:68` | `static inline void spin_lock_irqsave(spinlock_t *lock, irqflags_t *flags)` |
| `spin_restore_irq` | function | `headers/spinlock.h:57` | `static inline void spin_restore_irq(irqflags_t flags)` |
| `spin_restore_irq` | function | `headers/spinlock.h:99` | `static inline void spin_restore_irq(irqflags_t flags)` |
| `spin_save_irq` | function | `headers/spinlock.h:56` | `static inline irqflags_t spin_save_irq(void)` |
| `spin_save_irq` | function | `headers/spinlock.h:92` | `static inline irqflags_t spin_save_irq(void)` |
| `spin_trylock` | function | `headers/spinlock.h:84` | `static inline int spin_trylock(spinlock_t *lock)` |
| `spin_unlock` | function | `headers/spinlock.h:64` | `static inline void spin_unlock(spinlock_t *lock)` |
| `spin_unlock` | function | `headers/spinlock.h:118` | `static inline void spin_unlock(spinlock_t *lock)` |
| `spin_unlock_irqrestore` | function | `headers/spinlock.h:75` | `static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)` |
| `spin_unlock_irqrestore` | function | `headers/spinlock.h:150` | `static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)` |
| `spin_unlock_keep_irq` | function | `headers/spinlock.h:80` | `static inline void spin_unlock_keep_irq(spinlock_t *lock)` |
| `spin_unlock_keep_irq` | function | `headers/spinlock.h:130` | `static inline void spin_unlock_keep_irq(spinlock_t *lock)` |
| `spinlock_t` | struct | `headers/spinlock.h:38` | `` |
| `COND_INIT` | macro | `headers/sync.h:101` | `#define COND_INIT` |
| `MUTEX_INIT` | macro | `headers/sync.h:70` | `#define MUTEX_INIT` |
| `RWLOCK_INIT` | macro | `headers/sync.h:122` | `#define RWLOCK_INIT` |
| `SEM_INIT` | macro | `headers/sync.h:87` | `#define SEM_INIT(n)` |
| `SYNC_H` | macro | `headers/sync.h:2` | `#define SYNC_H` |
| `WAIT_QUEUE_INIT` | macro | `headers/sync.h:48` | `#define WAIT_QUEUE_INIT` |
| `WQ_NONE` | macro | `headers/sync.h:39` | `#define WQ_NONE` |
| `cond_broadcast` | function | `headers/sync.h:106` | `void cond_broadcast(cond_t *c);` |
| `cond_init` | function | `headers/sync.h:103` | `void cond_init(cond_t *c);` |
| `cond_signal` | function | `headers/sync.h:105` | `void cond_signal(cond_t *c);` |
| `cond_t` | struct | `headers/sync.h:97` | `` |
| `cond_wait` | function | `headers/sync.h:104` | `void cond_wait(cond_t *c, mutex_t *m);` |
| `inheritance` | function | `headers/sync.h:56` | `* Priority inheritance (thesis correction 3): a low-priority holder that * blocks a high-priority waiter is boosted...` |
| `mutex_init` | function | `headers/sync.h:72` | `void mutex_init(mutex_t *m);` |
| `mutex_lock` | function | `headers/sync.h:73` | `void mutex_lock(mutex_t *m);` |
| `mutex_note_waiter` | function | `headers/sync.h:76` | `void mutex_note_waiter(mutex_t *m, int waiter);` |
| `mutex_t` | struct | `headers/sync.h:63` | `` |
| `mutex_trylock` | function | `headers/sync.h:75` | `int mutex_trylock(mutex_t *m);` |
| `mutex_unlock` | function | `headers/sync.h:74` | `void mutex_unlock(mutex_t *m);` |
| `now` | function | `headers/sync.h:130` | `* available right now (a reader never takes it while a writer waits). */ int rwlock_read_trylock(rwlock_t *rw);` |
| `pi_get_eff` | function | `headers/sync.h:78` | `int pi_get_eff(int pid);` |
| `pi_set_base` | function | `headers/sync.h:77` | `void pi_set_base(int pid, int prio);` |
| `rwlock_init` | function | `headers/sync.h:124` | `void rwlock_init(rwlock_t *rw);` |
| `rwlock_read_lock` | function | `headers/sync.h:125` | `void rwlock_read_lock(rwlock_t *rw);` |
| `rwlock_read_unlock` | function | `headers/sync.h:126` | `void rwlock_read_unlock(rwlock_t *rw);` |
| `rwlock_t` | struct | `headers/sync.h:114` | `` |
| `rwlock_write_lock` | function | `headers/sync.h:127` | `void rwlock_write_lock(rwlock_t *rw);` |
| `rwlock_write_trylock` | function | `headers/sync.h:132` | `int rwlock_write_trylock(rwlock_t *rw);` |
| `rwlock_write_unlock` | function | `headers/sync.h:128` | `void rwlock_write_unlock(rwlock_t *rw);` |
| `sem_init` | function | `headers/sync.h:89` | `void sem_init(sem_t *s, int value);` |
| `sem_post` | function | `headers/sync.h:91` | `void sem_post(sem_t *s);` |
| `sem_t` | struct | `headers/sync.h:81` | `` |
| `sem_wait` | function | `headers/sync.h:90` | `void sem_wait(sem_t *s);` |
| `sleep_on` | function | `headers/sync.h:51` | `void sleep_on(wait_queue_t *q);` |
| `wait_queue_t` | struct | `headers/sync.h:42` | `` |
| `wake_up` | function | `headers/sync.h:52` | `int wake_up(wait_queue_t *q);` |
| `wake_up_all` | function | `headers/sync.h:53` | `int wake_up_all(wait_queue_t *q);` |
| `wq_init` | function | `headers/sync.h:50` | `void wq_init(wait_queue_t *q);` |
| `SYSCALL_ASM_H` | macro | `headers/syscall_asm.h:2` | `#define SYSCALL_ASM_H` |
| `SYSCALL_CPU_CUR_PID_OFF` | macro | `headers/syscall_asm.h:20` | `#define SYSCALL_CPU_CUR_PID_OFF` |
| `SYSCALL_CPU_SC_N_OFF` | macro | `headers/syscall_asm.h:21` | `#define SYSCALL_CPU_SC_N_OFF` |
| `SYSCALL_CPU_SC_PID_OFF` | macro | `headers/syscall_asm.h:23` | `#define SYSCALL_CPU_SC_PID_OFF` |
| `SYSCALL_CPU_SC_RET_OFF` | macro | `headers/syscall_asm.h:24` | `#define SYSCALL_CPU_SC_RET_OFF` |
| `SYSCALL_CPU_SC_RIP_OFF` | macro | `headers/syscall_asm.h:22` | `#define SYSCALL_CPU_SC_RIP_OFF` |
| `SYSCALL_CPU_SC_TMP_OFF` | macro | `headers/syscall_asm.h:25` | `#define SYSCALL_CPU_SC_TMP_OFF` |
| `SYSCALL_FRAME_WORDS` | macro | `headers/syscall_asm.h:29` | `#define SYSCALL_FRAME_WORDS` |
| `SYSCALL_MAX_PROCS` | macro | `headers/syscall_asm.h:19` | `#define SYSCALL_MAX_PROCS` |
| `SYSCALL_PROC_KSTACK_OFF` | macro | `headers/syscall_asm.h:18` | `#define SYSCALL_PROC_KSTACK_OFF` |
| `SYSCALL_PROC_T_SIZE` | macro | `headers/syscall_asm.h:17` | `#define SYSCALL_PROC_T_SIZE` |
| `SYSCALL_USER_WIN_HI` | macro | `headers/syscall_asm.h:16` | `#define SYSCALL_USER_WIN_HI` |
| `SYSCALL_USER_WIN_LO` | macro | `headers/syscall_asm.h:15` | `#define SYSCALL_USER_WIN_LO` |
| `LINUX_EXIT_STATUS_MASK` | macro | `headers/syscalls_proc.h:35` | `#define LINUX_EXIT_STATUS_MASK` |
| `LINUX_SIGNAL_EXIT_BASE` | macro | `headers/syscalls_proc.h:34` | `#define LINUX_SIGNAL_EXIT_BASE` |
| `LINUX_SIGNAL_MAX` | macro | `headers/syscalls_proc.h:33` | `#define LINUX_SIGNAL_MAX` |
| `SYSCALLS_PROC_H` | macro | `headers/syscalls_proc.h:2` | `#define SYSCALLS_PROC_H` |
| `dispatcher` | function | `headers/syscalls_proc.h:5` | `* dispatcher (kernel/syscalls.c). These handlers touch only scheduler * state (current_pid, procs[], do_* /...` |
| `do_proc_exit` | function | `headers/syscalls_proc.h:39` | `long do_proc_exit(long code);` |
| `linux_signal_fatal` | function | `headers/syscalls_proc.h:36` | `int linux_signal_fatal(long sig);` |
| `sys_linux_clone` | function | `headers/syscalls_proc.h:19` | `long sys_linux_clone(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_execve` | function | `headers/syscalls_proc.h:21` | `long sys_linux_execve(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_exit` | function | `headers/syscalls_proc.h:22` | `long sys_linux_exit(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_fork` | function | `headers/syscalls_proc.h:18` | `long sys_linux_fork(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_getpgid` | function | `headers/syscalls_proc.h:27` | `long sys_linux_getpgid(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_getpgrp` | function | `headers/syscalls_proc.h:26` | `long sys_linux_getpgrp(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_getpid` | function | `headers/syscalls_proc.h:16` | `long sys_linux_getpid(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_getsid` | function | `headers/syscalls_proc.h:29` | `long sys_linux_getsid(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_gettid` | function | `headers/syscalls_proc.h:17` | `long sys_linux_gettid(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_kill` | function | `headers/syscalls_proc.h:24` | `long sys_linux_kill(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_setpgid` | function | `headers/syscalls_proc.h:25` | `long sys_linux_setpgid(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_setsid` | function | `headers/syscalls_proc.h:28` | `long sys_linux_setsid(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_vfork` | function | `headers/syscalls_proc.h:20` | `long sys_linux_vfork(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_wait4` | function | `headers/syscalls_proc.h:23` | `long sys_linux_wait4(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_yield` | function | `headers/syscalls_proc.h:15` | `long sys_linux_yield(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_clone` | function | `headers/syscalls_proc.h:13` | `long sys_minios_clone(long flags, long newsp, long a3, long a4, long a5, long a6);` |
| `sys_minios_nice` | function | `headers/syscalls_proc.h:12` | `long sys_minios_nice(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_thread_spawn` | function | `headers/syscalls_proc.h:14` | `long sys_minios_thread_spawn(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `TICK_CONFIG_DEFAULT` | macro | `headers/tick.h:37` | `#define TICK_CONFIG_DEFAULT` |
| `TICK_H` | macro | `headers/tick.h:19` | `#define TICK_H` |
| `TICK_MAX_AUDIO_LISTENERS` | macro | `headers/tick.h:29` | `#define TICK_MAX_AUDIO_LISTENERS` |
| `TICK_MAX_DESKTOP_LISTENERS` | macro | `headers/tick.h:31` | `#define TICK_MAX_DESKTOP_LISTENERS` |
| `TICK_MAX_USB_LISTENERS` | macro | `headers/tick.h:34` | `#define TICK_MAX_USB_LISTENERS` |
| `tick_audio_count` | function | `headers/tick.h:81` | `int tick_audio_count(void);` |
| `tick_config_t` | struct | `headers/tick.h:22` | `` |
| `tick_desktop_count` | function | `headers/tick.h:84` | `int tick_desktop_count(void);` |
| `tick_desktop_due` | function | `headers/tick.h:92` | `int tick_desktop_due(unsigned long long ticks, unsigned interval);` |
| `tick_register_audio` | function | `headers/tick.h:54` | `int tick_register_audio(tick_fn_t fn, void *ctx);` |
| `tick_register_desktop` | function | `headers/tick.h:61` | `int tick_register_desktop(tick_fn_t fn, void *ctx);` |
| `tick_register_usb` | function | `headers/tick.h:69` | `int tick_register_usb(tick_fn_t fn, void *ctx);` |
| `tick_reset` | function | `headers/tick.h:47` | `void tick_reset(void);` |
| `tick_run_audio` | function | `headers/tick.h:75` | `void tick_run_audio(void);` |
| `tick_run_desktop` | function | `headers/tick.h:78` | `void tick_run_desktop(void);` |
| `tick_run_usb` | function | `headers/tick.h:72` | `void tick_run_usb(void);` |
| `TLB_H` | macro | `headers/tlb.h:10` | `#define TLB_H` |
| `TLB_RELEASE_BATCH` | macro | `headers/tlb.h:13` | `#define TLB_RELEASE_BATCH` |
| `space` | function | `headers/tlb.h:4` | `* while that CPU keeps running the same address space (CLONE_VM threads on * an AP). Callers clear the PTEs, flush...` |
| `tlb_nmi_entry` | function | `headers/tlb.h:26` | `void tlb_nmi_entry(void);` |
| `tlb_shoot_acks` | variable | `headers/tlb.h:27` | `extern volatile unsigned int tlb_shoot_acks;` |
| `tlb_shootdown_count` | function | `headers/tlb.h:22` | `unsigned long tlb_shootdown_count(void);` |
| `tlb_shootdown_timeouts` | function | `headers/tlb.h:23` | `unsigned long tlb_shootdown_timeouts(void);` |
| `TLS_ALERT_LEVEL_FATAL` | macro | `headers/tls.h:47` | `#define TLS_ALERT_LEVEL_FATAL` |
| `TLS_ALERT_LEVEL_WARNING` | macro | `headers/tls.h:46` | `#define TLS_ALERT_LEVEL_WARNING` |
| `TLS_BN_384_WORDS` | macro | `headers/tls.h:63` | `#define TLS_BN_384_WORDS` |
| `TLS_BN_4096_WORDS` | macro | `headers/tls.h:62` | `#define TLS_BN_4096_WORDS` |
| `TLS_CERT_MAX` | macro | `headers/tls.h:58` | `#define TLS_CERT_MAX` |
| `TLS_CHAIN_MAX` | macro | `headers/tls.h:57` | `#define TLS_CHAIN_MAX` |
| `TLS_CSUITE_ECDHE_ECDSA_AES128GCM` | macro | `headers/tls.h:29` | `#define TLS_CSUITE_ECDHE_ECDSA_AES128GCM` |
| `TLS_CSUITE_ECDHE_RSA_AES128GCM` | macro | `headers/tls.h:28` | `#define TLS_CSUITE_ECDHE_RSA_AES128GCM` |
| `TLS_CT_ALERT` | macro | `headers/tls.h:8` | `#define TLS_CT_ALERT` |
| `TLS_CT_APPDATA` | macro | `headers/tls.h:10` | `#define TLS_CT_APPDATA` |
| `TLS_CT_CCS` | macro | `headers/tls.h:7` | `#define TLS_CT_CCS` |
| `TLS_CT_HANDSHAKE` | macro | `headers/tls.h:9` | `#define TLS_CT_HANDSHAKE` |
| `TLS_EXT_EC_POINT_FORMATS` | macro | `headers/tls.h:42` | `#define TLS_EXT_EC_POINT_FORMATS` |
| `TLS_EXT_SERVER_NAME` | macro | `headers/tls.h:40` | `#define TLS_EXT_SERVER_NAME` |
| `TLS_EXT_SIGNATURE_ALGS` | macro | `headers/tls.h:43` | `#define TLS_EXT_SIGNATURE_ALGS` |
| `TLS_EXT_SUPPORTED_GROUPS` | macro | `headers/tls.h:41` | `#define TLS_EXT_SUPPORTED_GROUPS` |
| `TLS_GROUP_SECP256R1` | macro | `headers/tls.h:37` | `#define TLS_GROUP_SECP256R1` |
| `TLS_H` | macro | `headers/tls.h:2` | `#define TLS_H` |
| `TLS_HOST_MAX` | macro | `headers/tls.h:54` | `#define TLS_HOST_MAX` |
| `TLS_HS_CERTIFICATE` | macro | `headers/tls.h:21` | `#define TLS_HS_CERTIFICATE` |
| `TLS_HS_CLIENT_HELLO` | macro | `headers/tls.h:19` | `#define TLS_HS_CLIENT_HELLO` |
| `TLS_HS_CLIENT_KEY_EXCHANGE` | macro | `headers/tls.h:24` | `#define TLS_HS_CLIENT_KEY_EXCHANGE` |
| `TLS_HS_FINISHED` | macro | `headers/tls.h:25` | `#define TLS_HS_FINISHED` |
| `TLS_HS_SERVER_HELLO` | macro | `headers/tls.h:20` | `#define TLS_HS_SERVER_HELLO` |

Next: [SYMBOLS_p8.md](SYMBOLS_p8.md)

# API (page 5 of 22)
Previous: [API_p4.md](API_p4.md)

## headers/pcm2.h
Imported by: `drivers/pcm2.c`, `drivers/sb16.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `pcm2_active` (function) `headers/pcm2.h:77` `int pcm2_active(void);`
- `pcm2_open` (function) `headers/pcm2.h:78` `int pcm2_open(unsigned flags, int owner);`
- `pcm2_write` (function) `headers/pcm2.h:79` `int pcm2_write(const unsigned char *user, unsigned len, int owner);`
- `pcm2_close` (function) `headers/pcm2.h:80` `void pcm2_close(int owner);`
- `pcm2_irq` (function) `headers/pcm2.h:81` `void pcm2_irq(void);`
- `pcm2_poll` (function) `headers/pcm2.h:82` `void pcm2_poll(void);`
- `pcm2_counters` (function) `headers/pcm2.h:83` `void pcm2_counters(pcm2_counters_t *out);`

## headers/pcm_ring.h
Imported by: `drivers/pcm2.c`, `tests/test_pcm.c`
- `pcm_ring_init` (function) `headers/pcm_ring.h:36` `static inline void pcm_ring_init(pcm_ring_t *r, unsigned char *buf,
                             ...`
- `pcm_ring_used` (function) `headers/pcm_ring.h:47` `static inline unsigned pcm_ring_used(const pcm_ring_t *r)`
- `pcm_ring_free` (function) `headers/pcm_ring.h:51` `static inline unsigned pcm_ring_free(const pcm_ring_t *r)`
- `pcm_ring_write` (function) `headers/pcm_ring.h:55` `static inline unsigned pcm_ring_write(pcm_ring_t *r, const unsigned char *src,
                  ...`
- `pcm_ring_read` (function) `headers/pcm_ring.h:76` `static inline unsigned pcm_ring_read(pcm_ring_t *r, unsigned char *dst,
                         ...`

## headers/pcspk.h
Imported by: `drivers/pcspk.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `pcspk_init` (function) `headers/pcspk.h:8` `void pcspk_init(void);`
- `pcspk_tone` (function) `headers/pcspk.h:9` `void pcspk_tone(unsigned freq);`
- `pcspk_off` (function) `headers/pcspk.h:10` `void pcspk_off(void);`
- `pcspk_set_volume` (function) `headers/pcspk.h:11` `void pcspk_set_volume(unsigned volume);`
- `pcspk_get_volume` (function) `headers/pcspk.h:12` `unsigned pcspk_get_volume(void);`

## headers/percpu_rq.h
Depends on: `headers/sched.h`, `headers/spinlock.h`
Imported by: `kernel/percpu_rq.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`, `tests/test_percpu_rq.c`
- `rq_init` (function) `headers/percpu_rq.h:61` `void rq_init(void);`
- `rq_enqueue` (function) `headers/percpu_rq.h:62` `void rq_enqueue(int cpu, int pid);`
- `rq_pop_local` (function) `headers/percpu_rq.h:63` `int rq_pop_local(int cpu);`
- `rq_steal_once` (function) `headers/percpu_rq.h:64` `int rq_steal_once(int self_cpu, int *from_cpu);`
- `rq_empty` (function) `headers/percpu_rq.h:65` `int rq_empty(int cpu);`
- `rq_should_rescan` (function) `headers/percpu_rq.h:66` `int rq_should_rescan(int cpu);`
- `rq_note_poll` (function) `headers/percpu_rq.h:67` `void rq_note_poll(int cpu);`
- `rq_stats` (function) `headers/percpu_rq.h:68` `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals, unsigned long *drops);`

## headers/perm.h
Imported by: `fs/kfile.c`, `fs/minifs.c`, `fs/vfs.c`, `kernel/perm.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `tests/test_perm.c`
- `decision` (function) `headers/perm.h:6` `* * The VFS and the syscall handlers share this decision (docs/spec/ * users.md): owner, group, other, root bypass...`
- `perm_check_groups` (function) `headers/perm.h:29` `int perm_check_groups(unsigned short mode, uint32_t file_uid, uint32_t file_gid, uint32_t uid, uint32_t gid, const...`

## headers/pipe.h
Imported by: `headers/kernel.h`, `kernel/console_in.c`, `tests/test_pipe.c`
- `ends` (function) `headers/pipe.h:4` `* * Single source of truth for the pipe byte ring shared by the kernel * pipe ends (fs/kfile.c), the pipe/dup/dup2...`
- `pipe_ring_init` (function) `headers/pipe.h:47` `static inline int pipe_ring_init(pipe_ring_t *r, unsigned char *buf,
        unsigned cap)` -- Docstring: Bind a caller-owned buffer to a ring.
- `pipe_ring_avail` (function) `headers/pipe.h:64` `static inline unsigned pipe_ring_avail(const pipe_ring_t *r)` -- return PIPE_ERR_BOUND; if (cap == 0u || cap > PIPE_CAP_MAX) return PIPE_ERR_BOUND; r->buf = buf; r->cap = cap...
- `pipe_ring_space` (function) `headers/pipe.h:71` `static inline unsigned pipe_ring_space(const pipe_ring_t *r)` -- r->count = 0u; r->wopen = 1; r->ropen = 1; return 0; } /** Docstring: Bytes available to read.
- `pipe_ring_write` (function) `headers/pipe.h:79` `static inline unsigned pipe_ring_write(pipe_ring_t *r,
        const unsigned char *src, unsigned...` -- Docstring: Append up to len bytes, return bytes stored.
- `pipe_ring_close_writer` (function) `headers/pipe.h:118` `static inline int pipe_ring_close_writer(pipe_ring_t *r)` -- Docstring: Mark the writer closed.
- `pipe_ring_close_reader` (function) `headers/pipe.h:128` `static inline int pipe_ring_close_reader(pipe_ring_t *r)` -- Docstring: Mark the reader closed.
- `pipe_ring_ropen` (function) `headers/pipe.h:135` `static inline int pipe_ring_ropen(const pipe_ring_t *r)` -- Docstring: Mark the reader closed.
- `pipe_ring_stat` (function) `headers/pipe.h:140` `static inline int pipe_ring_stat(const pipe_ring_t *r, pipe_cfg_t *out)` -- Docstring: Snapshot ring geometry into a caller struct.

## headers/proc_sec.h
Imported by: `kernel/exec.c`, `kernel/proc_sec.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`, `kernel/syscalls_proc.c`
- `proc_sec_inherit` (function) `headers/proc_sec.h:23` `void proc_sec_inherit(int child, int parent);` -- Exit code of a process or thread a filter kills: a death by SIGSYS (31), recorded negative like every MiniOS signal...
- `proc_sec_release` (function) `headers/proc_sec.h:24` `void proc_sec_release(int pid);`
- `proc_sec_exec` (function) `headers/proc_sec.h:25` `void proc_sec_exec(int pid);`
- `proc_sec_set_exe` (function) `headers/proc_sec.h:26` `void proc_sec_set_exe(int pid, const char *resolved);`
- `proc_sec_exe` (function) `headers/proc_sec.h:28` `const char *proc_sec_exe(int pid);` -- Exit code of a process or thread a filter kills: a death by SIGSYS (31), recorded negative like every MiniOS signal...
- `it` (function) `headers/proc_sec.h:31` `* the syscall must answer in *ret when a filter decided it (ERRNO, TRACE, * USER_NOTIF);`
- `proc_sec_filter` (function) `headers/proc_sec.h:34` `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret);` -- Run the caller's filters for syscall n.
- `proc_sec_prctl` (function) `headers/proc_sec.h:36` `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5);`
- `proc_sec_seccomp` (function) `headers/proc_sec.h:37` `long proc_sec_seccomp(long op, long flags, long uargs);`

## headers/qga.h
Imported by: `qga.c`
- `qga_init` (function) `headers/qga.h:48` `void qga_init(void);`
- `qga_poll` (function) `headers/qga.h:49` `void qga_poll(void);`

## headers/randmix.h
Imported by: `kernel/syscalls.c`, `tests/test_randmix.c`
- `source` (function) `headers/randmix.h:11` `* source (all-zero seed) still walks, because the increment is inside
 * the mixer, not in the ca...`

## headers/rcu.h
Depends on: `headers/sched.h`, `headers/spinlock.h`
Imported by: `kernel/rcu.c`, `kernel/sched.c`, `kernel/syscalls.c`, `tests/test_rcu.c`
- `retirement` (function) `headers/rcu.h:30` `* retirement (the writer keeps ownership) instead of dropping the free. * Callbacks run in tick context with...`
- `rcu_init` (function) `headers/rcu.h:51` `void rcu_init(void);`
- `rcu_read_lock` (function) `headers/rcu.h:52` `void rcu_read_lock(void);`
- `rcu_read_unlock` (function) `headers/rcu.h:53` `void rcu_read_unlock(void);`
- `rcu_deref` (function) `headers/rcu.h:54` `void *rcu_deref(void *volatile *pp);`
- `rcu_publish` (function) `headers/rcu.h:55` `void rcu_publish(void *volatile *pp, void *v);`
- `rcu_call` (function) `headers/rcu.h:56` `long rcu_call(rcu_cb_t fn, void *arg);`
- `rcu_note_tick` (function) `headers/rcu.h:57` `void rcu_note_tick(int cpu);`
- `rcu_note_idle` (function) `headers/rcu.h:58` `void rcu_note_idle(int cpu);`
- `rcu_poll` (function) `headers/rcu.h:59` `void rcu_poll(void);`
- `rcu_synchronize` (function) `headers/rcu.h:60` `long rcu_synchronize(void);`

## headers/rtc.h
Imported by: `drivers/rtc.c`, `kernel/minifetch.c`, `kernel/shell.c`, `kernel/syscalls.c`, `qga.c`, `tests/test_rtc.c`
- `rtc_read_tod` (function) `headers/rtc.h:4` `int rtc_read_tod(int *hour, int *min, int *sec);`
- `rtc_read_date` (function) `headers/rtc.h:11` `int rtc_read_date(int *year, int *mon, int *day);` -- Calendar date from the CMOS RTC (registers 0x07-0x09).
- `suite` (function) `headers/rtc.h:15` `* host suite (tests/test_rtc.c);`
- `rtc_days_from_civil` (function) `headers/rtc.h:18` `static inline long rtc_days_from_civil(long y, long m, long d)` -- Days since 1970-01-01 for a civil date (Howard Hinnant's algorithm, pure integer arithmetic, no tables).
- `rtc_wall_seconds` (function) `headers/rtc.h:33` `int rtc_wall_seconds(unsigned long *out);` -- Wall-clock seconds since the Unix epoch from one RTC snapshot.

## headers/sb16.h
Imported by: `drivers/pcm2.c`, `drivers/sb16.c`, `kernel.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `sb16_init` (function) `headers/sb16.h:65` `int sb16_init(void);`
- `sb16_present` (function) `headers/sb16.h:66` `int sb16_present(void);`
- `sb16_tone` (function) `headers/sb16.h:67` `void sb16_tone(unsigned freq);`
- `sb16_irq` (function) `headers/sb16.h:68` `void sb16_irq(void);`
- `sb16_poll` (function) `headers/sb16.h:69` `void sb16_poll(void);`
- `sb16_pcm_open` (function) `headers/sb16.h:73` `void sb16_pcm_open(void);` -- Legacy single-stream API (maps to mixer stream 0: pcm_open allocates it, * pcm_submit forwards into it, pcm_close...
- `sb16_pcm_submit` (function) `headers/sb16.h:74` `int sb16_pcm_submit(const unsigned char *pcm, unsigned len);`
- `sb16_pcm_close` (function) `headers/sb16.h:75` `void sb16_pcm_close(void);`
- `sb16_pump` (function) `headers/sb16.h:76` `void sb16_pump(void);`
- `sb16_stream_open` (function) `headers/sb16.h:79` `int sb16_stream_open(void);` -- Legacy single-stream API (maps to mixer stream 0: pcm_open allocates it, * pcm_submit forwards into it, pcm_close...
- `sb16_stream_close` (function) `headers/sb16.h:80` `void sb16_stream_close(int id);`
- `sb16_stream_submit` (function) `headers/sb16.h:81` `int sb16_stream_submit(int id, const unsigned char *pcm, unsigned len);`
- `sb16_stream_volume` (function) `headers/sb16.h:82` `void sb16_stream_volume(int id, unsigned char vol);`
- `sb16_stream_count` (function) `headers/sb16.h:83` `int sb16_stream_count(void);`
- `sb16_ring_free` (function) `headers/sb16.h:85` `unsigned sb16_ring_free(void);`
- `sb16_mode_active` (function) `headers/sb16.h:86` `int sb16_mode_active(void);`
- `sb16_legacy_busy` (function) `headers/sb16.h:91` `int sb16_legacy_busy(void);` -- True while the legacy engine audibly owns the DSP (PCM stream open or a tone sounding). pcm2_open consults it for...
- `sb16_counters` (function) `headers/sb16.h:93` `void sb16_counters(sb16_counters_t *out);`

## headers/sched.h
Depends on: `headers/cred.h`, `headers/spinlock.h`, `headers/vma.h`
Imported by: `drivers/kbd.c`, `drivers/pcm2.c`, `fs/minifs.c`, `headers/futex.h`, `headers/percpu_rq.h`, `headers/rcu.h`, `headers/spawn.h`, `headers/sync.h`, `kernel.c`, `kernel/console.c`, `kernel/exec.c`, `kernel/loader.c`, `kernel/minifetch.c`, `kernel/mm.c`, `kernel/mm/cow.c`, `kernel/mm/tlb.c`, `kernel/panic.c`, `kernel/proc_sec.c`, `kernel/sched.c`, `kernel/serial.c`, `kernel/shell.c`, `kernel/signal.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `kernel/syscalls_proc.c`, `kernel/vga_fb.c`, `net/net.c`, `net/rtl8139.c`, `progs/src/lxabi.c`, `smp.c`
- `group` (function) `headers/sched.h:117` `* process is its own group (tgid == pid);`
- `entry` (function) `headers/sched.h:167` `* private view with one KFILE ref per live entry (0 on OOM), release * drops the view at reap, cloexec closes marked...`
- `kfd_view_copy` (function) `headers/sched.h:170` `int kfd_view_copy(proc_t *child, proc_t *parent);`
- `kfd_view_release` (function) `headers/sched.h:171` `void kfd_view_release(proc_t *p);`
- `cred_group_apply` (function) `headers/sched.h:176` `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t *old_id);` -- Thread-group credentials: a transition is applied to every live slot of the caller's group under sched_lock (0 or...
- `cred_group_setgroups` (function) `headers/sched.h:178` `int cred_group_setgroups(uint32_t n, const uint32_t *list);`
- `cred_group_get` (function) `headers/sched.h:179` `void cred_group_get(cred_t *out);`
- `kfd_view_cloexec` (function) `headers/sched.h:180` `void kfd_view_cloexec(void);`
- `kfd_view_root` (function) `headers/sched.h:181` `kfd_view_t *kfd_view_root(void);`
- `bytes` (function) `headers/sched.h:213` `* RLIM_AS total user bytes (brk growth + mmap) beyond the load base * RLIM_CPU timer ticks of CPU time, then...`
- `first` (function) `headers/sched.h:272` `* address first (SYSCALL_FRAME_WORDS in syscall_asm.h). It ends exactly at * the saved top (sc_top_save[pid]);`
- `syscall_frame_current` (function) `headers/sched.h:285` `const syscall_frame_t *syscall_frame_current(void);` -- The frame syscall_entry.S builds on the per-proc kernel stack, lowest address first (SYSCALL_FRAME_WORDS in...
- `sched_idle_on_kernel_cr3` (function) `headers/sched.h:399` `int sched_idle_on_kernel_cr3(int cpu);` -- 1 when cpu's idle context is parked on the kernel page tables, never on * a process's (whose tables are freed when...
- `sched_init` (function) `headers/sched.h:419` `void sched_init(void);` -- Per-CPU TSS selectors: slot 5 + 2*cpu in the runtime GDT (each TSS descriptor occupies two 8-byte slots).
- `kstack_report` (function) `headers/sched.h:420` `void kstack_report(void);`
- `schedtop_report` (function) `headers/sched.h:421` `void schedtop_report(void);`
- `irqstat_report` (function) `headers/sched.h:422` `void irqstat_report(void);`
- `gdb_regs_report` (function) `headers/sched.h:423` `void gdb_regs_report(int pid);`
- `gdb_dump_report` (function) `headers/sched.h:424` `void gdb_dump_report(unsigned long addr, unsigned long len);`
- `tss_init_ap` (function) `headers/sched.h:428` `void tss_init_ap(int cpu);`
- `smp_ap_idle_loop` (function) `headers/sched.h:429` `void smp_ap_idle_loop(void);`
- `proc_create` (function) `headers/sched.h:430` `int proc_create(const char *name, int parent_pid);`
- `proc_get` (function) `headers/sched.h:431` `proc_t *proc_get(int pid);`
- `schedule` (function) `headers/sched.h:432` `void schedule(void);`
- `sched_set_nice` (function) `headers/sched.h:433` `int sched_set_nice(int pid, int nice);`
- `seccomp_deny_one` (function) `headers/sched.h:434` `int seccomp_deny_one(int pid, int n);`
- `seccomp_allow_one` (function) `headers/sched.h:435` `int seccomp_allow_one(int pid, int n);`
- `seccomp_denied` (function) `headers/sched.h:436` `int seccomp_denied(int pid, int n);`
- `rlimit_cpu_exceeded` (function) `headers/sched.h:437` `int rlimit_cpu_exceeded(int pid);`
- `rlimit_cpu_tick` (function) `headers/sched.h:438` `void rlimit_cpu_tick(int pid);`
- `switch_to` (function) `headers/sched.h:439` `void switch_to(proc_t *prev, proc_t *next);`
- `switch_to_notrap` (function) `headers/sched.h:440` `void switch_to_notrap(proc_t *prev, proc_t *next);`
- `switch_save_only` (function) `headers/sched.h:441` `void switch_save_only(proc_t *prev);`
- `resume_iretq` (function) `headers/sched.h:448` `void resume_iretq(void);`
- `yield` (function) `headers/sched.h:449` `void yield(void);`
- `do_exit` (function) `headers/sched.h:450` `void do_exit(int code);`
- `do_clone` (function) `headers/sched.h:451` `long do_clone(long flags, long newsp);`
- `do_fork` (function) `headers/sched.h:452` `long do_fork(void);`
- `do_fork_ex` (function) `headers/sched.h:453` `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid);`
- `do_linux_clone` (function) `headers/sched.h:454` `long do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid, unsigned long ctid, unsigned long...`
- `do_group_exit` (function) `headers/sched.h:456` `void do_group_exit(int code);`
- `mm_view_claim_current` (function) `headers/sched.h:457` `void mm_view_claim_current(void);`
- `do_kill_code` (function) `headers/sched.h:458` `int do_kill_code(int pid, int code);`
- `sigstate_fork` (function) `headers/sched.h:461` `struct sigstate *sigstate_fork(struct sigstate *parent);` -- Signals (kernel/signal.c): lifecycle of the per-process state and the * delivery hook the syscall return path calls.
- `sigstate_share` (function) `headers/sched.h:462` `struct sigstate *sigstate_share(struct sigstate *parent);`
- `sigstate_release` (function) `headers/sched.h:463` `void sigstate_release(struct sigstate *st);`
- `sigstate_exec` (function) `headers/sched.h:464` `void sigstate_exec(struct sigstate *st);`
- `signal_send` (function) `headers/sched.h:465` `int signal_send(int pid, int sig);`
- `signal_send_pgrp` (function) `headers/sched.h:466` `int signal_send_pgrp(int pgid, int sig);`
- `signal_pending_current` (function) `headers/sched.h:467` `int signal_pending_current(void);`
- `signal_notify_locked` (function) `headers/sched.h:468` `void signal_notify_locked(proc_t *parent, int sig);`
- `signal_deliver_at_return` (function) `headers/sched.h:469` `void signal_deliver_at_return(void);`
- `sys_linux_sigaction` (function) `headers/sched.h:470` `long sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_sigprocmask` (function) `headers/sched.h:471` `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_sigreturn` (function) `headers/sched.h:472` `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6);`
- `fork_child_settid` (function) `headers/sched.h:475` `void fork_child_settid(void);` -- struct sigstate *sigstate_fork(struct sigstate *parent); struct sigstate *sigstate_share(struct sigstate *parent)...
- `aslr_stack_bytes` (function) `headers/sched.h:485` `unsigned long aslr_stack_bytes(void);` -- ASLR jitter, fresh per exec (TSC + ticks + per-exec counter, never zero for stack/brk so consecutive execs differ...
- `aslr_brk_pages` (function) `headers/sched.h:486` `unsigned long aslr_brk_pages(void);`
- `aslr_mmap_pages` (function) `headers/sched.h:487` `unsigned long aslr_mmap_pages(void);`
- `aslr_dyn_base` (function) `headers/sched.h:488` `unsigned long aslr_dyn_base(void);`
- `failure` (function) `headers/sched.h:493` `* failure (negative errno);`
- `do_execve` (function) `headers/sched.h:494` `long do_execve(char *kpath, int kargc, char **kargv);` -- do_execve() - replace the caller's image with a fresh ET_EXEC/ET_DYN program (kernel/sched.c).
- `do_thread_spawn` (function) `headers/sched.h:495` `long do_thread_spawn(unsigned long fn, unsigned long stack, unsigned long arg);`
- `do_waitpid` (function) `headers/sched.h:497` `int do_waitpid(int pid);`
- `do_waitpid_nb` (function) `headers/sched.h:498` `int do_waitpid_nb(int pid);`
- `shell_reap_nb` (function) `headers/sched.h:499` `int shell_reap_nb(int *pid_out, int *code_out);`
- `shell_reap_one` (function) `headers/sched.h:500` `int shell_reap_one(int pid, int *code_out);`
- `shell_nchildren` (function) `headers/sched.h:501` `int shell_nchildren(void);`
- `do_waitpid_linux` (function) `headers/sched.h:513` `int do_waitpid_linux(int pid, int options, int *found, int *kind);` -- int      shell_reap_nb(int *pid_out, int *code_out); int      shell_reap_one(int pid, int *code_out); int...
- `do_kill` (function) `headers/sched.h:514` `int do_kill(int pid);`
- `do_getpgid` (function) `headers/sched.h:519` `int do_getpgid(int pid);` -- Process groups and sessions (POSIX job control): 0 means the caller for the pid argument and "the target's own pid"...
- `do_setpgid` (function) `headers/sched.h:520` `int do_setpgid(int pid, int pgid);`
- `do_setsid` (function) `headers/sched.h:521` `int do_setsid(void);`
- `do_getsid` (function) `headers/sched.h:522` `int do_getsid(int pid);`
- `timer_tick` (function) `headers/sched.h:523` `void timer_tick(void);`
- `pt_clone_user` (function) `headers/sched.h:526` `uint64_t pt_clone_user(uint64_t parent_cr3);` -- Process groups and sessions (POSIX job control): 0 means the caller for the pid argument and "the target's own pid"...
- `pt_free_user` (function) `headers/sched.h:527` `void pt_free_user(uint64_t cr3);`
- `caller` (function) `headers/sched.h:532` `* caller (shell mrun) reaps it with do_waitpid. Returns pid or -1. * Programs using mmap/VMA or expecting a shared...`

## headers/seccomp_bpf.h
Imported by: `kernel/proc_sec.c`, `kernel/seccomp_bpf.c`, `tests/test_seccomp_bpf.c`
- `sbpf_check` (function) `headers/seccomp_bpf.h:95` `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch);` -- Validate a program before it ever runs: 1..SBPF_MAX_INSNS instructions, only the opcodes Linux accepts for seccomp...
- `sbpf_run` (function) `headers/seccomp_bpf.h:100` `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d);` -- Run a program sbpf_check accepted over one syscall's data; returns the 32-bit action.
- `sbpf_action_rank` (function) `headers/seccomp_bpf.h:104` `int sbpf_action_rank(unsigned int action);` -- Restrictiveness rank of an action (0 = most restrictive): the order * stacked filters are combined in.

## headers/select_map.h
Imported by: `kernel/syscalls.c`, `tests/test_select_map.c`
- `select_fd_isset` (function) `headers/select_map.h:37` `static inline int select_fd_isset(const unsigned char *set, int fd)`
- `select_fd_put` (function) `headers/select_map.h:41` `static inline void select_fd_put(unsigned char *set, int fd)`
- `select_poll_count` (function) `headers/select_map.h:46` `static inline unsigned select_poll_count(const unsigned char *r,
                                ...` -- int fd; short events; short revents; } select_pollfd_t; static inline int select_fd_isset(const unsigned char *set...
- `select_poll_build` (function) `headers/select_map.h:66` `static inline unsigned select_poll_build(select_pollfd_t *pfd,
                                  ...` -- Docstring: Build the pollfd array for the fds the sets request.
- `select_poll_result` (function) `headers/select_map.h:95` `static inline unsigned select_poll_result(unsigned char *rout,
                                  ...` -- Docstring: Map poll revents into fresh result sets (Linux classes).
- `select_poll_badfd` (function) `headers/select_map.h:131` `static inline int select_poll_badfd(const select_pollfd_t *pfd,
                                 ...` -- (rv & (SELECT_POLLOUT | SELECT_POLLERR))) { select_fd_put(wout, fd); any = 1; } if (eout && select_fd_isset(ein, fd)...

## headers/shell.h
Depends on: `headers/cred.h`, `headers/kernel.h`, `headers/kernel/console_in.h`
Imported by: `kernel/editor.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `shell_readline_buf` (function) `headers/shell.h:19` `void shell_readline_buf(char *buf, int size);` -- Read one line into buf with arrow-key editing; used by the built-in * editor to edit file text.
- `shell_parse` (function) `headers/shell.h:22` `int shell_parse(char *line, char **argv, int max_args);` -- Read one line into buf with arrow-key editing; used by the built-in * editor to edit file text. void...
- `shell_parse_long` (function) `headers/shell.h:30` `int shell_parse_long(const char *s, long *out);` -- Strict signed decimal parse for numeric shell/editor operands: an optional sign followed by at least one digit...
- `shell_parse_pid` (function) `headers/shell.h:35` `int shell_parse_pid(const char *s, int min_pid, int *out);` -- Bounded pid parse: strict shell_parse_long plus min_pid <= pid < MAX_PROCS.
- `shell_login_post` (function) `headers/shell.h:40` `int shell_login_post(const cred_t *c);` -- Post a login-session request the native shell picks up when it regains control: it swaps in c's identity until `exit`.
- `shell_cmd_sh` (function) `headers/shell.h:45` `int shell_cmd_sh(int argc, char **argv);` -- Execute a shell script: read `path` line by line, skip blanks and `#` comments, parse each line and dispatch it...

## headers/sign.h
Imported by: `kernel/ed25519.c`, `kernel/loader.c`, `tests/test_sign.c`
- `sign_pubkey` (function) `headers/sign.h:47` `static inline const unsigned char *sign_pubkey(unsigned id)` -- Docstring: Look up the trusted public key for a key id. * Answers 0 for unknown ids and for the unprovisioned slot.
- `ed_sha512_init` (function) `headers/sign.h:69` `void ed_sha512_init(ed_sha *c);`
- `ed_sha512_update` (function) `headers/sign.h:70` `void ed_sha512_update(ed_sha *c, const unsigned char *data, unsigned long len);`
- `ed_sha512_final` (function) `headers/sign.h:71` `void ed_sha512_final(ed_sha *c, unsigned char out[64]);`
- `ed25519_verify` (function) `headers/sign.h:75` `int ed25519_verify(const unsigned char sig[64], const unsigned char *msg, unsigned long msglen, const unsigned char...` -- Docstring: Verify an Ed25519 signature, 1 valid else 0. * See kernel/ed25519.c for the full contract.

## headers/smp.h
Depends on: `headers/spinlock.h`
Imported by: `kernel.c`, `kernel/mm/tlb.c`, `kernel/sched.c`, `kernel/shell.c`, `smp.c`
- `smp_init` (function) `headers/smp.h:41` `void smp_init(void);`
- `smp_ap_entry` (function) `headers/smp.h:42` `void smp_ap_entry(void);`
- `smp_ipi_broadcast` (function) `headers/smp.h:43` `void smp_ipi_broadcast(int vector);` -- PIT-anchored LAPIC calibration (ticks per 10 ms at divide-by-16).
- `smp_nmi_broadcast` (function) `headers/smp.h:44` `void smp_nmi_broadcast(void);` -- PIT-anchored LAPIC calibration (ticks per 10 ms at divide-by-16).

## headers/spawn.h
Depends on: `headers/kernel.h`, `headers/sched.h`, `headers/vma.h`
Imported by: `kernel/sched.c`, `kernel/shell.c`, `kernel/spawn.c`, `kernel/syscalls.c`
- `spawn_backup` (function) `headers/spawn.h:28` `int spawn_backup(spawn_ctx_t *ctx);` -- Docstring: Save the caller shared-window view into ctx.
- `spawn_restore` (function) `headers/spawn.h:31` `void spawn_restore(spawn_ctx_t *ctx);` -- Docstring: Save the caller shared-window view into ctx.
- `spawn_validate_argv` (function) `headers/spawn.h:34` `int spawn_validate_argv(int argc, const char **uargv);` -- Docstring: Save the caller shared-window view into ctx.
- `spawn_copy_argv` (function) `headers/spawn.h:39` `char **spawn_copy_argv(int argc, const char **uargv);` -- Docstring: Copy user argv into kernel memory, zero terminated.
- `spawn_free_argv` (function) `headers/spawn.h:42` `void spawn_free_argv(char **kargv, int argc);` -- Docstring: Copy user argv into kernel memory, zero terminated.
- `spawn_load_image` (function) `headers/spawn.h:45` `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out);` -- Docstring: Copy user argv into kernel memory, zero terminated.
- `spawn_image_owner` (function) `headers/spawn.h:46` `int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid, uint32_t *mode);`
- `spawn_execute` (function) `headers/spawn.h:50` `int spawn_execute(const char *resolved, const char *redirect, unsigned char *data, unsigned data_size, int argc...` -- Docstring: Copy user argv into kernel memory, zero terminated.

## headers/spinlock.h
Imported by: `drivers/pcm2.c`, `headers/futex.h`, `headers/kernel.h`, `headers/percpu_rq.h`, `headers/rcu.h`, `headers/sched.h`, `headers/smp.h`, `headers/sync.h`, `kernel/mm/tlb.c`
- `spin_init` (function) `headers/spinlock.h:46` `static inline void spin_init(spinlock_t *lock)`
- `spin_save_irq` (function) `headers/spinlock.h:56` `static inline irqflags_t spin_save_irq(void)` -- Host unit-test variants (tests/test_sync.c, `make test-sync`): cli/sti and pushf/popf are privileged and fault in...
- `spin_restore_irq` (function) `headers/spinlock.h:57` `static inline void spin_restore_irq(irqflags_t flags)`
- `spin_lock` (function) `headers/spinlock.h:58` `static inline void spin_lock(spinlock_t *lock)`
- `spin_unlock` (function) `headers/spinlock.h:64` `static inline void spin_unlock(spinlock_t *lock)`
- `spin_lock_irqsave` (function) `headers/spinlock.h:68` `static inline void spin_lock_irqsave(spinlock_t *lock, irqflags_t *flags)`
- `spin_unlock_irqrestore` (function) `headers/spinlock.h:75` `static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)`
- `spin_unlock_keep_irq` (function) `headers/spinlock.h:80` `static inline void spin_unlock_keep_irq(spinlock_t *lock)`
- `spin_trylock` (function) `headers/spinlock.h:84` `static inline int spin_trylock(spinlock_t *lock)`
- `spin_save_irq` (function) `headers/spinlock.h:92` `static inline irqflags_t spin_save_irq(void)` -- __sync_lock_release(&lock->locked); } static inline void spin_unlock_keep_irq(spinlock_t *lock) {...
- `spin_restore_irq` (function) `headers/spinlock.h:99` `static inline void spin_restore_irq(irqflags_t flags)` -- int was = __sync_lock_test_and_set(&lock->locked, 1); if (!was) __sync_synchronize(); return !was; } #else /* Read...
- `spin_lock` (function) `headers/spinlock.h:107` `static inline void spin_lock(spinlock_t *lock)` -- Acquire the lock and disable interrupts.
- `spin_unlock` (function) `headers/spinlock.h:118` `static inline void spin_unlock(spinlock_t *lock)` -- Release the lock and re-enable interrupts.
- `spin_unlock_keep_irq` (function) `headers/spinlock.h:130` `static inline void spin_unlock_keep_irq(spinlock_t *lock)` -- Release the lock WITHOUT touching interrupts (IF stays as-is).
- `spin_unlock_irqrestore` (function) `headers/spinlock.h:150` `static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)` -- Release the lock and restore the saved interrupt state.

## headers/sync.h
Depends on: `headers/sched.h`, `headers/spinlock.h`
Imported by: `drivers/sb16.c`, `headers/futex.h`, `kernel/futex.c`, `kernel/sched.c`, `kernel/sync.c`, `kernel/syscalls.c`, `tests/test_sync.c`
- `wq_init` (function) `headers/sync.h:50` `void wq_init(wait_queue_t *q);`
- `sleep_on` (function) `headers/sync.h:51` `void sleep_on(wait_queue_t *q);`
- `wake_up` (function) `headers/sync.h:52` `int wake_up(wait_queue_t *q);`
- `wake_up_all` (function) `headers/sync.h:53` `int wake_up_all(wait_queue_t *q);`
- `inheritance` (function) `headers/sync.h:56` `* Priority inheritance (thesis correction 3): a low-priority holder that * blocks a high-priority waiter is boosted...`
- `mutex_init` (function) `headers/sync.h:72` `void mutex_init(mutex_t *m);`
- `mutex_lock` (function) `headers/sync.h:73` `void mutex_lock(mutex_t *m);`
- `mutex_unlock` (function) `headers/sync.h:74` `void mutex_unlock(mutex_t *m);`
- `mutex_trylock` (function) `headers/sync.h:75` `int mutex_trylock(mutex_t *m);`
- `mutex_note_waiter` (function) `headers/sync.h:76` `void mutex_note_waiter(mutex_t *m, int waiter);`
- `pi_set_base` (function) `headers/sync.h:77` `void pi_set_base(int pid, int prio);`
- `pi_get_eff` (function) `headers/sync.h:78` `int pi_get_eff(int pid);`
- `sem_init` (function) `headers/sync.h:89` `void sem_init(sem_t *s, int value);`
- `sem_wait` (function) `headers/sync.h:90` `void sem_wait(sem_t *s);`
- `sem_post` (function) `headers/sync.h:91` `void sem_post(sem_t *s);`
- `cond_init` (function) `headers/sync.h:103` `void cond_init(cond_t *c);`
- `cond_wait` (function) `headers/sync.h:104` `void cond_wait(cond_t *c, mutex_t *m);`
- `cond_signal` (function) `headers/sync.h:105` `void cond_signal(cond_t *c);`
- `cond_broadcast` (function) `headers/sync.h:106` `void cond_broadcast(cond_t *c);`
- `rwlock_init` (function) `headers/sync.h:124` `void rwlock_init(rwlock_t *rw);`
- `rwlock_read_lock` (function) `headers/sync.h:125` `void rwlock_read_lock(rwlock_t *rw);`
- `rwlock_read_unlock` (function) `headers/sync.h:126` `void rwlock_read_unlock(rwlock_t *rw);`
- `rwlock_write_lock` (function) `headers/sync.h:127` `void rwlock_write_lock(rwlock_t *rw);`
- `rwlock_write_unlock` (function) `headers/sync.h:128` `void rwlock_write_unlock(rwlock_t *rw);`
- `now` (function) `headers/sync.h:130` `* available right now (a reader never takes it while a writer waits). */ int rwlock_read_trylock(rwlock_t *rw);`
- `rwlock_write_trylock` (function) `headers/sync.h:132` `int rwlock_write_trylock(rwlock_t *rw);`

## headers/syscalls_proc.h
Imported by: `kernel/proc_sec.c`, `kernel/syscalls.c`, `kernel/syscalls_proc.c`
- `dispatcher` (function) `headers/syscalls_proc.h:5` `* dispatcher (kernel/syscalls.c). These handlers touch only scheduler * state (current_pid, procs[], do_* /...`
- `sys_minios_nice` (function) `headers/syscalls_proc.h:12` `long sys_minios_nice(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_clone` (function) `headers/syscalls_proc.h:13` `long sys_minios_clone(long flags, long newsp, long a3, long a4, long a5, long a6);`
- `sys_minios_thread_spawn` (function) `headers/syscalls_proc.h:14` `long sys_minios_thread_spawn(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_yield` (function) `headers/syscalls_proc.h:15` `long sys_linux_yield(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_getpid` (function) `headers/syscalls_proc.h:16` `long sys_linux_getpid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_gettid` (function) `headers/syscalls_proc.h:17` `long sys_linux_gettid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_fork` (function) `headers/syscalls_proc.h:18` `long sys_linux_fork(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_clone` (function) `headers/syscalls_proc.h:19` `long sys_linux_clone(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_vfork` (function) `headers/syscalls_proc.h:20` `long sys_linux_vfork(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_execve` (function) `headers/syscalls_proc.h:21` `long sys_linux_execve(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_exit` (function) `headers/syscalls_proc.h:22` `long sys_linux_exit(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_wait4` (function) `headers/syscalls_proc.h:23` `long sys_linux_wait4(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_kill` (function) `headers/syscalls_proc.h:24` `long sys_linux_kill(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_setpgid` (function) `headers/syscalls_proc.h:25` `long sys_linux_setpgid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_getpgrp` (function) `headers/syscalls_proc.h:26` `long sys_linux_getpgrp(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_getpgid` (function) `headers/syscalls_proc.h:27` `long sys_linux_getpgid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_setsid` (function) `headers/syscalls_proc.h:28` `long sys_linux_setsid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_getsid` (function) `headers/syscalls_proc.h:29` `long sys_linux_getsid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `linux_signal_fatal` (function) `headers/syscalls_proc.h:36` `int linux_signal_fatal(long sig);` -- Linux signal numbers 1..LINUX_SIGNAL_MAX; a fatal one ends its target. * The foreground shell reports a signal death...
- `do_proc_exit` (function) `headers/syscalls_proc.h:39` `long do_proc_exit(long code);` -- Linux signal numbers 1..LINUX_SIGNAL_MAX; a fatal one ends its target. * The foreground shell reports a signal death...

## headers/tick.h
Imported by: `kernel/sched.c`, `kernel/tick.c`, `tests/test_tick.c`
- `tick_reset` (function) `headers/tick.h:47` `void tick_reset(void);` -- needs; the bound exists so the tables stay fixed-size. #define TICK_MAX_USB_LISTENERS 2 /** Docstring: Default bus...
- `tick_register_audio` (function) `headers/tick.h:54` `int tick_register_audio(tick_fn_t fn, void *ctx);` -- Docstring: Register an unconditional BSP audio effect.
- `tick_register_desktop` (function) `headers/tick.h:61` `int tick_register_desktop(tick_fn_t fn, void *ctx);` -- Docstring: Register a gated desktop effect.
- `tick_register_usb` (function) `headers/tick.h:69` `int tick_register_usb(tick_fn_t fn, void *ctx);` -- Docstring: Register a polled USB controller effect.
- `tick_run_usb` (function) `headers/tick.h:72` `void tick_run_usb(void);` -- Docstring: Register a polled USB controller effect.
- `tick_run_audio` (function) `headers/tick.h:75` `void tick_run_audio(void);` -- Docstring: Register a polled USB controller effect.
- `tick_run_desktop` (function) `headers/tick.h:78` `void tick_run_desktop(void);` -- The xHCI event ring is polled by decision rather than interrupt-driven, so this listener is the polling trigger.
- `tick_audio_count` (function) `headers/tick.h:81` `int tick_audio_count(void);` -- handler is null or the USB table is full.
- `tick_desktop_count` (function) `headers/tick.h:84` `int tick_desktop_count(void);` -- /** Docstring: Run USB listeners in registration order. void tick_run_usb(void); /** Docstring: Run audio listeners...
- `tick_desktop_due` (function) `headers/tick.h:92` `int tick_desktop_due(unsigned long long ticks, unsigned interval);` -- Docstring: Pure desktop gating predicate.

## headers/tlb.h
Imported by: `kernel/mm/cow.c`, `kernel/mm/paging.c`, `kernel/mm/tlb.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `space` (function) `headers/tlb.h:4` `* while that CPU keeps running the same address space (CLONE_VM threads on * an AP). Callers clear the PTEs, flush...`
- `tlb_shootdown_count` (function) `headers/tlb.h:22` `unsigned long tlb_shootdown_count(void);` -- Shootdowns broadcast and acknowledgement waits that ran out of budget * (reported by the smp builtin).
- `tlb_shootdown_timeouts` (function) `headers/tlb.h:23` `unsigned long tlb_shootdown_timeouts(void);`
- `tlb_nmi_entry` (function) `headers/tlb.h:26` `void tlb_nmi_entry(void);` -- Shootdowns broadcast and acknowledgement waits that ran out of budget * (reported by the smp builtin). unsigned long...

## headers/tls.h
Imported by: `net/net.c`, `net/tls.c`, `net/tls_crypto.c`, `net/tls_x509.c`, `progs/tls_u/tls_u_main.c`, `tls_test.c`
- `sha256_init` (function) `headers/tls.h:168` `void sha256_init(struct sha256_ctx *c);`
- `sha256_update` (function) `headers/tls.h:169` `void sha256_update(struct sha256_ctx *c, const unsigned char *data, unsigned len);`
- `sha256_final` (function) `headers/tls.h:170` `void sha256_final(struct sha256_ctx *c, unsigned char out[32]);`
- `sha256` (function) `headers/tls.h:171` `void sha256(const unsigned char *data, unsigned len, unsigned char out[32]);`
- `sha384` (function) `headers/tls.h:172` `void sha384(const unsigned char *data, unsigned len, unsigned char out[48]);`
- `hmac_sha256` (function) `headers/tls.h:174` `void hmac_sha256(const unsigned char *key, unsigned klen, const unsigned char *data, unsigned dlen, unsigned char...`
- `tls_prf` (function) `headers/tls.h:179` `void tls_prf(const unsigned char *secret, unsigned secret_len, const char *label, const unsigned char *seed...`
- `aes128_encrypt_block` (function) `headers/tls.h:184` `void aes128_encrypt_block(const unsigned char key[16], const unsigned char in[16], unsigned char out[16]);` -- void sha256_final(struct sha256_ctx *c, unsigned char out[32]); void sha256(const unsigned char *data, unsigned len...
- `aes128_gcm_seal` (function) `headers/tls.h:189` `int aes128_gcm_seal(const unsigned char key[16], const unsigned char salt[4], unsigned long long seq, const unsigned...` -- GCM.
- `aes128_gcm_open` (function) `headers/tls.h:197` `int aes128_gcm_open(const unsigned char key[16], const unsigned char salt[4], unsigned long long seq, const unsigned...` -- GCM.
- `aes128_gcm_seal_core` (function) `headers/tls.h:208` `int aes128_gcm_seal_core(const unsigned char key[16], const unsigned char nonce[12], const unsigned char *aad...` -- Core GCM with an arbitrary 12-byte nonce (the TLS API above is the 4-byte salt + 8-byte sequence special case).
- `aes128_gcm_open_core` (function) `headers/tls.h:213` `int aes128_gcm_open_core(const unsigned char key[16], const unsigned char nonce[12], const unsigned char *aad...`
- `p256_scalar_mult` (function) `headers/tls.h:222` `int p256_scalar_mult(const unsigned char scalar[32], const unsigned char qx[32], const unsigned char qy[32]...` -- secp256r1 / secp384r1: shared Jacobian point arithmetic over NIST * primes. curve: 0 = P-256, 1 = P-384.
- `p384_scalar_mult` (function) `headers/tls.h:225` `int p384_scalar_mult(const unsigned char scalar[48], const unsigned char qx[48], const unsigned char qy[48]...`
- `p256_ecdh` (function) `headers/tls.h:231` `int p256_ecdh(const unsigned char priv[32], const unsigned char peer_x[32], const unsigned char peer_y[32], unsigned...` -- ECDH shared secret: Z = priv * peer_pub (P-256).
- `p256_point_valid` (function) `headers/tls.h:236` `int p256_point_valid(const unsigned char x[32], const unsigned char y[32]);` -- ECDH shared secret: Z = priv * peer_pub (P-256).
- `p256_pub` (function) `headers/tls.h:237` `int p256_pub(const unsigned char priv[32], unsigned char x[32], unsigned char y[32]);`
- `p256_scalar_valid` (function) `headers/tls.h:239` `int p256_scalar_valid(const unsigned char scalar[32]);`
- `ecdsa_verify` (function) `headers/tls.h:243` `int ecdsa_verify(int curve, const unsigned char pub_x[], const unsigned char pub_y[], const unsigned char digest[]...` -- ECDSA verify over a SHA-256 or SHA-384 digest. curve: 0 = P-256, * 1 = P-384.
- `rsa_pkcs1_verify_sha256` (function) `headers/tls.h:249` `int rsa_pkcs1_verify_sha256(const unsigned char *n, unsigned n_len, const unsigned char *e, unsigned e_len, const...` -- RSA PKCS#1 v1.5 signature verify with SHA-256. modulus up to 4096 bits. * digest is the SHA-256 of the signed data.
- `rsa_pkcs1_verify_sha384` (function) `headers/tls.h:253` `int rsa_pkcs1_verify_sha384(const unsigned char *n, unsigned n_len, const unsigned char *e, unsigned e_len, const...`
- `tls_x509_parse_pubkey` (function) `headers/tls.h:261` `int tls_x509_parse_pubkey(const unsigned char *der, unsigned len, struct tls_pubkey *pk);` -- RSA PKCS#1 v1.5 signature verify with SHA-256. modulus up to 4096 bits. * digest is the SHA-256 of the signed data.
- `now` (function) `headers/tls.h:267` `* window against now (days since epoch). Returns 0 on success. */ int tls_x509_verify_chain(const unsigned char...`
- `tls_handshake` (function) `headers/tls.h:277` `int tls_handshake(int fd, const char *host);` -- Blocking TLS 1.2 handshake over an open TCP socket (net fd index). host is the SNI + certificate hostname.
- `tls_send` (function) `headers/tls.h:280` `int tls_send(int fd, const char *buf, int len);` -- Blocking TLS 1.2 handshake over an open TCP socket (net fd index). host is the SNI + certificate hostname.
- `tls_recv` (function) `headers/tls.h:284` `int tls_recv(int fd, char *buf, int len);` -- Receive decrypted application bytes.
- `tls_free_fd` (function) `headers/tls.h:293` `static inline void tls_free_fd(int fd)` -- Kernel built without the TLS engine (net/tls*.c unlinked): no session can ever exist, so the net.c close path needs...
- `tls_sys_handshake` (function) `headers/tls.h:297` `long tls_sys_handshake(long fd, long host);` -- Kernel built without the TLS engine (net/tls*.c unlinked): no session can ever exist, so the net.c close path needs...
- `tls_sys_send` (function) `headers/tls.h:298` `long tls_sys_send(long fd, long buf, long len);`
- `tls_sys_recv` (function) `headers/tls.h:299` `long tls_sys_recv(long fd, long buf, long len);`

## headers/tls_port.h
Depends on: `headers/kernel.h`, `headers/net.h`, `kernel/string.c`, `kernel/time.c`
Imported by: `net/tls.c`, `net/tls_crypto.c`, `net/tls_x509.c`, `progs/tls_u/tls_u_main.c`, `tls_test.c`
- `these` (function) `headers/tls_port.h:29` `* of these (tls_test.c). */ extern int tls_test_send(int fd, const char *buf, int len);`
- `tls_test_recv` (function) `headers/tls_port.h:31` `extern int tls_test_recv(int fd, char *buf, int len);`
- `tls_test_recv_timeout` (function) `headers/tls_port.h:32` `extern int tls_test_recv_timeout(int fd, char *buf, int len, unsigned long ms);`
- `tls_test_close` (function) `headers/tls_port.h:33` `extern void tls_test_close(int fd);`
- `tls_now_days` (function) `headers/tls_port.h:40` `static inline long tls_now_days(void)`
- `tls_random` (function) `headers/tls_port.h:44` `static inline void tls_random(unsigned char *out, unsigned len)`
- `sockets` (function) `headers/tls_port.h:62` `* sockets (glibc maps socket/connect/send/recv/poll onto the MiniOS * Linux ABI numbers the kernel implements);`
- `gettimeofday` (function) `headers/tls_port.h:64` `* gettimeofday(96) and entropy from /dev/urandom with a time/pid * fallback. Session slots are indexed by raw OS fd...`
- `tls_u_recv` (function) `headers/tls_port.h:82` `int tls_u_recv(int fd, char *buf, int len);`
- `tls_u_recv_timeout` (function) `headers/tls_port.h:83` `int tls_u_recv_timeout(int fd, char *buf, int len, unsigned long ms);`
- `tls_u_close` (function) `headers/tls_port.h:84` `void tls_u_close(int fd);`
- `syscall` (function) `headers/tls_port.h:95` `* the MiniOS DNS syscall (200, invoked sig-0-safe). 0 on success. */ int tls_u_resolve(const char *host, unsigned...`

## headers/tty.h
Imported by: `kernel.c`, `kernel/console_in.c`, `kernel/shell.c`, `kernel/syscalls.c`, `kernel/tty.c`, `tests/test_tty.c`
- `programs` (function) `headers/tty.h:6` `* programs (glibc, libc-less ones with raw syscalls) share one ABI: * [0..3] c_iflag [4..7] c_oflag [8..11] c_cflag...`
- `tty_init` (function) `headers/tty.h:66` `void tty_init(tty_t *t, void (*putc)(int));`
- `tty_reset_input` (function) `headers/tty.h:67` `void tty_reset_input(tty_t *t);`
- `tty_feed` (function) `headers/tty.h:68` `void tty_feed(tty_t *t, int c);`
- `tty_ready` (function) `headers/tty.h:69` `unsigned tty_ready(const tty_t *t);`
- `tty_take` (function) `headers/tty.h:70` `unsigned tty_take(tty_t *t, char *buf, unsigned n);`
- `tty_eof` (function) `headers/tty.h:71` `int tty_eof(tty_t *t);`
- `tty_get_attrs` (function) `headers/tty.h:72` `int tty_get_attrs(const tty_t *t, unsigned char *out);`
- `tty_set_attrs` (function) `headers/tty.h:73` `int tty_set_attrs(tty_t *t, const unsigned char *in);`


Next: [API_p6.md](API_p6.md)

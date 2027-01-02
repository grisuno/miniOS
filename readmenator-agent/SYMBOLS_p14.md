# Symbols (page 14 of 36)
Previous: [SYMBOLS_p13.md](SYMBOLS_p13.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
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
| `CLONE_THREAD_FLAG` | macro | `kernel/pledge.c:52` | `#define CLONE_THREAD_FLAG` |
| `DOMAIN_UNIX` | macro | `kernel/pledge.c:53` | `#define DOMAIN_UNIX` |
| `ERR_2BIG` | macro | `kernel/pledge.c:39` | `#define ERR_2BIG` |
| `ERR_ACCES` | macro | `kernel/pledge.c:41` | `#define ERR_ACCES` |
| `ERR_INVAL` | macro | `kernel/pledge.c:42` | `#define ERR_INVAL` |
| `ERR_NAMETOOLONG` | macro | `kernel/pledge.c:43` | `#define ERR_NAMETOOLONG` |
| `ERR_NOENT` | macro | `kernel/pledge.c:38` | `#define ERR_NOENT` |
| `ERR_NOMEM` | macro | `kernel/pledge.c:40` | `#define ERR_NOMEM` |
| `ERR_NOSYS` | macro | `kernel/pledge.c:44` | `#define ERR_NOSYS` |
| `ERR_PERM` | macro | `kernel/pledge.c:37` | `#define ERR_PERM` |
| `IOCTL_TCSETS` | macro | `kernel/pledge.c:56` | `#define IOCTL_TCSETS` |
| `IOCTL_TCSETS2` | macro | `kernel/pledge.c:61` | `#define IOCTL_TCSETS2` |
| `IOCTL_TCSETSF` | macro | `kernel/pledge.c:57` | `#define IOCTL_TCSETSF` |
| `IOCTL_TCSETSF2` | macro | `kernel/pledge.c:62` | `#define IOCTL_TCSETSF2` |
| `IOCTL_TIOCSPGRP` | macro | `kernel/pledge.c:58` | `#define IOCTL_TIOCSPGRP` |
| `IOCTL_TIOCSTI` | macro | `kernel/pledge.c:59` | `#define IOCTL_TIOCSTI` |
| `IOCTL_TIOCSWINSZ` | macro | `kernel/pledge.c:60` | `#define IOCTL_TIOCSWINSZ` |
| `OPEN_CREATE` | macro | `kernel/pledge.c:50` | `#define OPEN_CREATE` |
| `OPEN_WRITE` | macro | `kernel/pledge.c:49` | `#define OPEN_WRITE` |
| `PLEDGE_ALWAYS` | macro | `kernel/pledge.c:33` | `#define PLEDGE_ALWAYS` |
| `PLEDGE_KILL_EXIT` | macro | `kernel/pledge.c:47` | `#define PLEDGE_KILL_EXIT` |
| `PROMISE_WORDS` | macro | `kernel/pledge.c:74` | `#define PROMISE_WORDS` |
| `PROTECT_EXEC` | macro | `kernel/pledge.c:51` | `#define PROTECT_EXEC` |
| `P_AUDIO` | macro | `kernel/pledge.c:30` | `#define P_AUDIO` |
| `P_CHOWN` | macro | `kernel/pledge.c:20` | `#define P_CHOWN` |
| `P_CPATH` | macro | `kernel/pledge.c:18` | `#define P_CPATH` |
| `P_DNS` | macro | `kernel/pledge.c:23` | `#define P_DNS` |
| `P_ERROR` | macro | `kernel/pledge.c:32` | `#define P_ERROR` |
| `P_EXEC` | macro | `kernel/pledge.c:25` | `#define P_EXEC` |
| `P_FATTR` | macro | `kernel/pledge.c:19` | `#define P_FATTR` |
| `P_ID` | macro | `kernel/pledge.c:27` | `#define P_ID` |
| `P_INET` | macro | `kernel/pledge.c:21` | `#define P_INET` |
| `P_PROC` | macro | `kernel/pledge.c:24` | `#define P_PROC` |
| `P_PROT_EXEC` | macro | `kernel/pledge.c:28` | `#define P_PROT_EXEC` |
| `P_RPATH` | macro | `kernel/pledge.c:16` | `#define P_RPATH` |
| `P_STDIO` | macro | `kernel/pledge.c:15` | `#define P_STDIO` |
| `P_TTY` | macro | `kernel/pledge.c:26` | `#define P_TTY` |
| `P_UNIX` | macro | `kernel/pledge.c:22` | `#define P_UNIX` |
| `P_UNVEIL` | macro | `kernel/pledge.c:31` | `#define P_UNVEIL` |
| `P_VIDEO` | macro | `kernel/pledge.c:29` | `#define P_VIDEO` |
| `P_WPATH` | macro | `kernel/pledge.c:17` | `#define P_WPATH` |
| `bare` | function | `kernel/pledge.c:228` | `static const char *bare(const char *path)` |
| `below` | function | `kernel/pledge.c:234` | `static int below(const char *path, const char *prefix)` |
| `call_find` | function | `kernel/pledge.c:152` | `static const pledge_call_t *call_find(long n)` |
| `call_lacks` | function | `kernel/pledge.c:176` | `static unsigned call_lacks(const pledge_call_t *c, unsigned have, long a1, long a2, long a3)` |
| `open_needs` | function | `kernel/pledge.c:166` | `static unsigned open_needs(long flags)` |
| `permissions_parse` | function | `kernel/pledge.c:321` | `static long permissions_parse(long user, unsigned *out)` |
| `pid_ok` | function | `kernel/pledge.c:103` | `static int pid_ok(int pid)` |
| `pledge_active` | function | `kernel/pledge.c:243` | `int pledge_active(void)` |
| `pledge_check` | function | `kernel/pledge.c:208` | `int pledge_check(long n, long a1, long a2, long a3, long *ret)` |
| `pledge_exec` | function | `kernel/pledge.c:139` | `void pledge_exec(int pid)` |
| `pledge_inherit` | function | `kernel/pledge.c:129` | `void pledge_inherit(int child, int parent)` |
| `pledge_release` | function | `kernel/pledge.c:135` | `void pledge_release(int pid)` |
| `pledge_state_t` | struct | `kernel/pledge.c:85` | `` |
| `promises_parse` | function | `kernel/pledge.c:273` | `static long promises_parse(long user, unsigned *out)` |
| `report` | function | `kernel/pledge.c:196` | `static void report(const pledge_call_t *c, long n, unsigned lacks)` |
| `set_drop_locked` | function | `kernel/pledge.c:108` | `static unveil_set_t *set_drop_locked(unveil_set_t *set)` |
| `set_edit` | function | `kernel/pledge.c:338` | `static long set_edit(unveil_set_t *set, const char *path, unsigned allow)` |
| `state_store` | function | `kernel/pledge.c:113` | `static void state_store(int pid, const pledge_state_t *from)` |
| `sys_pledge` | function | `kernel/pledge.c:295` | `long sys_pledge(long promises, long execpromises)` |
| `sys_unveil` | function | `kernel/pledge.c:351` | `long sys_unveil(long upath, long permissions)` |
| `terminal_change` | function | `kernel/pledge.c:159` | `static int terminal_change(unsigned long request)` |
| `unveil_check` | function | `kernel/pledge.c:250` | `long unveil_check(const char *resolved, unsigned want)` |
| `visible_pid` | function | `kernel/pledge.c:98` | `static int visible_pid(int pid)` |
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
| `ERR_EACCES` | macro | `kernel/proc_sec.c:58` | `#define ERR_EACCES` |
| `ERR_EINVAL` | macro | `kernel/proc_sec.c:59` | `#define ERR_EINVAL` |
| `ERR_ENOMEM` | macro | `kernel/proc_sec.c:57` | `#define ERR_ENOMEM` |
| `ERR_ENOSYS` | macro | `kernel/proc_sec.c:60` | `#define ERR_ENOSYS` |
| `ERR_EOPNOTSUPP` | macro | `kernel/proc_sec.c:61` | `#define ERR_EOPNOTSUPP` |
| `LINUX_ERRNO_MAX` | macro | `kernel/proc_sec.c:51` | `#define LINUX_ERRNO_MAX` |
| `LINUX_NR_EXIT` | macro | `kernel/proc_sec.c:43` | `#define LINUX_NR_EXIT` |
| `LINUX_NR_EXIT` | macro | `kernel/proc_sec.c:49` | `#define LINUX_NR_EXIT` |
| `LINUX_NR_READ` | macro | `kernel/proc_sec.c:40` | `#define LINUX_NR_READ` |
| `LINUX_NR_READ` | macro | `kernel/proc_sec.c:46` | `#define LINUX_NR_READ` |
| `LINUX_NR_RT_SIGRETURN` | macro | `kernel/proc_sec.c:42` | `#define LINUX_NR_RT_SIGRETURN` |
| `LINUX_NR_RT_SIGRETURN` | macro | `kernel/proc_sec.c:48` | `#define LINUX_NR_RT_SIGRETURN` |
| `LINUX_NR_WRITE` | macro | `kernel/proc_sec.c:41` | `#define LINUX_NR_WRITE` |
| `LINUX_NR_WRITE` | macro | `kernel/proc_sec.c:47` | `#define LINUX_NR_WRITE` |
| `LINUX_PR_GET_DUMPABLE` | macro | `kernel/proc_sec.c:19` | `#define LINUX_PR_GET_DUMPABLE` |
| `LINUX_PR_GET_NAME` | macro | `kernel/proc_sec.c:22` | `#define LINUX_PR_GET_NAME` |
| `LINUX_PR_GET_NO_NEW_PRIVS` | macro | `kernel/proc_sec.c:26` | `#define LINUX_PR_GET_NO_NEW_PRIVS` |
| `LINUX_PR_GET_SECCOMP` | macro | `kernel/proc_sec.c:23` | `#define LINUX_PR_GET_SECCOMP` |
| `LINUX_PR_SET_DUMPABLE` | macro | `kernel/proc_sec.c:20` | `#define LINUX_PR_SET_DUMPABLE` |
| `LINUX_PR_SET_NAME` | macro | `kernel/proc_sec.c:21` | `#define LINUX_PR_SET_NAME` |
| `LINUX_PR_SET_NO_NEW_PRIVS` | macro | `kernel/proc_sec.c:25` | `#define LINUX_PR_SET_NO_NEW_PRIVS` |
| `LINUX_PR_SET_SECCOMP` | macro | `kernel/proc_sec.c:24` | `#define LINUX_PR_SET_SECCOMP` |
| `LINUX_SECCOMP_GET_ACTION_AVAIL` | macro | `kernel/proc_sec.c:32` | `#define LINUX_SECCOMP_GET_ACTION_AVAIL` |
| `LINUX_SECCOMP_MODE_DISABLED` | macro | `kernel/proc_sec.c:27` | `#define LINUX_SECCOMP_MODE_DISABLED` |
| `LINUX_SECCOMP_MODE_FILTER` | macro | `kernel/proc_sec.c:29` | `#define LINUX_SECCOMP_MODE_FILTER` |
| `LINUX_SECCOMP_MODE_STRICT` | macro | `kernel/proc_sec.c:28` | `#define LINUX_SECCOMP_MODE_STRICT` |
| `LINUX_SECCOMP_SET_MODE_FILTER` | macro | `kernel/proc_sec.c:31` | `#define LINUX_SECCOMP_SET_MODE_FILTER` |
| `LINUX_SECCOMP_SET_MODE_STRICT` | macro | `kernel/proc_sec.c:30` | `#define LINUX_SECCOMP_SET_MODE_STRICT` |
| `LINUX_TASK_COMM_LEN` | macro | `kernel/proc_sec.c:52` | `#define LINUX_TASK_COMM_LEN` |
| `SEC_AUDIT_ARCH` | macro | `kernel/proc_sec.c:36` | `#define SEC_AUDIT_ARCH` |
| `SEC_AUDIT_ARCH` | macro | `kernel/proc_sec.c:38` | `#define SEC_AUDIT_ARCH` |
| `SEC_AUDIT_ARCH` | macro | `kernel/proc_sec.c:45` | `#define SEC_AUDIT_ARCH` |
| `SEC_STRICT_LEN` | macro | `kernel/proc_sec.c:100` | `#define SEC_STRICT_LEN` |
| `SOCK_FPROG_FILTER_OFF` | macro | `kernel/proc_sec.c:55` | `#define SOCK_FPROG_FILTER_OFF` |
| `SOCK_FPROG_SIZE` | macro | `kernel/proc_sec.c:54` | `#define SOCK_FPROG_SIZE` |
| `args_replace` | function | `kernel/proc_sec.c:116` | `static void args_replace(int pid, sec_args_t *fresh)` |
| `args_share` | function | `kernel/proc_sec.c:127` | `static void args_share(int child, int parent)` |
| `chain_put` | function | `kernel/proc_sec.c:106` | `static void chain_put(sec_filter_t *f)` |
| `pid_ok` | function | `kernel/proc_sec.c:102` | `static int pid_ok(int pid)` |
| `proc_sec_args` | function | `kernel/proc_sec.c:157` | `unsigned proc_sec_args(int pid, char *out, unsigned cap)` |
| `proc_sec_exe` | function | `kernel/proc_sec.c:216` | `const char *proc_sec_exe(int pid)` |
| `proc_sec_exec` | function | `kernel/proc_sec.c:204` | `void proc_sec_exec(int pid)` |
| `proc_sec_filter` | function | `kernel/proc_sec.c:272` | `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret)` |
| `proc_sec_inherit` | function | `kernel/proc_sec.c:170` | `void proc_sec_inherit(int child, int parent)` |
| `proc_sec_prctl` | function | `kernel/proc_sec.c:371` | `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5)` |
| `proc_sec_release` | function | `kernel/proc_sec.c:187` | `void proc_sec_release(int pid)` |
| `proc_sec_seccomp` | function | `kernel/proc_sec.c:426` | `long proc_sec_seccomp(long op, long flags, long uargs)` |
| `proc_sec_set_args` | function | `kernel/proc_sec.c:135` | `void proc_sec_set_args(int pid, int argc, char *const *argv)` |
| `proc_sec_set_exe` | function | `kernel/proc_sec.c:210` | `void proc_sec_set_exe(int pid, const char *resolved)` |
| `ref` | type_alias | `kernel/proc_sec.c:62` | `typedef struct sec_filter { int ref;` |
| `sec_args_t` | struct | `kernel/proc_sec.c:80` | `` |
| `sec_bit` | function | `kernel/proc_sec.c:221` | `static int sec_bit(int n, int *word, unsigned long long *bit)` |
| `sec_filter` | struct | `kernel/proc_sec.c:63` | `` |
| `sec_install` | function | `kernel/proc_sec.c:327` | `static long sec_install(const sbpf_insn *prog, unsigned len, int strict)` |
| `sec_install_user` | function | `kernel/proc_sec.c:360` | `static long sec_install_user(long ufprog)` |
| `sec_kill` | function | `kernel/proc_sec.c:266` | `static void sec_kill(long n, int whole_group)` |
| `seccomp_allow_one` | function | `kernel/proc_sec.c:237` | `int seccomp_allow_one(int pid, int n)` |
| `seccomp_denied` | function | `kernel/proc_sec.c:252` | `int seccomp_denied(int pid, int n)` |
| `seccomp_deny_all` | function | `kernel/proc_sec.c:246` | `int seccomp_deny_all(int pid)` |
| `seccomp_deny_one` | function | `kernel/proc_sec.c:228` | `int seccomp_deny_one(int pid, int n)` |
| `seccomp_mask_word` | function | `kernel/proc_sec.c:260` | `unsigned long seccomp_mask_word(int pid, int word)` |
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
| `BSP` | function | `kernel/sched.c:1802` | `* CPU believe it is the BSP (wrong per-CPU identity, two CPUs          * running the shell contex...` |
| `FSBASE` | function | `kernel/sched.c:948` | `* for FSBASE (per-proc TLS): a thread preempted after arch_prctl * would otherwise resume with whatever base the...` |
| `IDLE_HALTED` | macro | `kernel/sched.c:2312` | `#define IDLE_HALTED` |
| `IDLE_RESTS` | macro | `kernel/sched.c:2311` | `#define IDLE_RESTS` |
| `IRQ4` | function | `kernel/sched.c:831` | `* IRQ4 (COM1 receive, only to end a halt) + * IRQ5 (Sound Blaster 16 DMA done). In the mask register a bit set *...` |
| `KSTACK_CANARY` | macro | `kernel/sched.c:190` | `#define KSTACK_CANARY` |
| `KSTACK_PAINT` | macro | `kernel/sched.c:189` | `#define KSTACK_PAINT` |
| `KSTACK_SZ` | macro | `kernel/sched.c:176` | `#define KSTACK_SZ` |
| `MSR` | function | `kernel/sched.c:2966` | `* in the MSR (the PCB field refreshes on switch-out) and its FPU * regs live in the CPU (the PCB image refreshes on...` |
| `MXCSR` | function | `kernel/sched.c:327` | `* A fresh image is explicit zeros plus the default MXCSR (0x1F80, all  * exceptions masked): fxsa...` |
| `MY_SYS_KSTK_TOP` | macro | `kernel/sched.c:59` | `#define MY_SYS_KSTK_TOP` |
| `MY_USER_LOAD_BASE` | macro | `kernel/sched.c:61` | `#define MY_USER_LOAD_BASE` |
| `MY_USER_STACK_TOP` | macro | `kernel/sched.c:60` | `#define MY_USER_STACK_TOP` |
| `NMI_IST_SLOT` | macro | `kernel/sched.c:146` | `#define NMI_IST_SLOT` |
| `NMI_IST_STACK_SZ` | macro | `kernel/sched.c:144` | `#define NMI_IST_STACK_SZ` |
| `NMI_VECTOR` | macro | `kernel/sched.c:145` | `#define NMI_VECTOR` |
| `PROC_KSTACK_OFF` | function | `kernel/sched.c:102` | `* PROC_KSTACK_OFF (it cannot use C here). The asm derives both * immediates from headers/syscall_asm.h, so this...` |
| `__attribute__` | function | `kernel/sched.c:130` | `typedef struct __attribute__((packed))` |
| `__attribute__` | function | `kernel/sched.c:164` | `typedef struct __attribute__((packed))` |
| `adopt` | function | `kernel/sched.c:3289` | `* adopt (armed by Linux O_CLOEXEC on open);` |
| `alloc_kstack` | function | `kernel/sched.c:283` | `static uint64_t alloc_kstack(void)` |
| `alloc_pid_locked` | function | `kernel/sched.c:3524` | `static int alloc_pid_locked(void)` |
| `arch_proc_maps` | function | `kernel/sched.c:2883` | `unsigned arch_proc_maps(char *buf, unsigned cap)` |
| `aslr_brk_pages` | function | `kernel/sched.c:3264` | `unsigned long aslr_brk_pages(void)` |
| `aslr_dyn_base` | function | `kernel/sched.c:3266` | `unsigned long aslr_dyn_base(void)` |
| `aslr_mix` | function | `kernel/sched.c:3254` | `static unsigned long aslr_mix(unsigned long salt)` |
| `aslr_mmap_pages` | function | `kernel/sched.c:3265` | `unsigned long aslr_mmap_pages(void)` |
| `aslr_stack_bytes` | function | `kernel/sched.c:3263` | `unsigned long aslr_stack_bytes(void)` |
| `child_of_current` | function | `kernel/sched.c:2843` | `static int child_of_current(const proc_t *child)` |
| `child_wait_sleep_locked` | function | `kernel/sched.c:3570` | `static void child_wait_sleep_locked(proc_t *cur)` |
| `cli` | function | `kernel/sched.c:3275` | `* cli (disk PIO must never run with the timer held off);` |
| `context` | function | `kernel/sched.c:923` | `* context (anything entered via k_exec_user) is inside a syscall  * (entry swapped 0 in), and a c...` |
| `copy` | function | `kernel/sched.c:383` | `* copy (fail closed, fork refuses) instead of forging pointers. */ /* Name the link a fork could ...` |
| `cred_group_apply` | function | `kernel/sched.c:1952` | `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c,                      uint3...` |
| `cred_group_get` | function | `kernel/sched.c:1989` | `void cred_group_get(cred_t *out)` |
| `cred_group_setgroups` | function | `kernel/sched.c:1971` | `int cred_group_setgroups(uint32_t n, const uint32_t *list)` |
| `ctx_from_frame` | function | `kernel/sched.c:2789` | `static void ctx_from_frame(ctx_regs_t *c, const syscall_frame_t *f)` |
| `cwd_sync_current_locked` | function | `kernel/sched.c:537` | `static void cwd_sync_current_locked(void)` |
| `descriptor` | function | `kernel/sched.c:118` | `* descriptor (two slots) per CPU past the 5 stage-2 entries. */ _Static_assert((5 + 2 * MAX_CPUS) * 8 ==...` |
| `do_clone_thread` | function | `kernel/sched.c:3074` | `static long do_clone_thread(unsigned long flags, unsigned long newsp,                            ...` |
| `do_execve` | function | `kernel/sched.c:3293` | `long do_execve(char *kpath, int kargc, char **kargv)` |
| `do_exit` | function | `kernel/sched.c:2452` | `void do_exit(int code)` |
| `do_fork` | function | `kernel/sched.c:2816` | `long do_fork(void)` |
| `do_fork_ex` | function | `kernel/sched.c:2910` | `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid)` |
| `do_getpgid` | function | `kernel/sched.c:3858` | `int do_getpgid(int pid)` |
| `do_getsid` | function | `kernel/sched.c:3874` | `int do_getsid(int pid)` |
| `do_group_exit` | function | `kernel/sched.c:3224` | `void do_group_exit(int code)` |
| `do_kill` | function | `kernel/sched.c:3819` | `int do_kill(int pid)` |
| `do_kill_code` | function | `kernel/sched.c:3825` | `int do_kill_code(int pid, int code)` |
| `do_setpgid` | function | `kernel/sched.c:3890` | `int do_setpgid(int pid, int pgid)` |
| `do_setsid` | function | `kernel/sched.c:3922` | `int do_setsid(void)` |
| `do_thread_spawn` | function | `kernel/sched.c:2535` | `long do_thread_spawn(unsigned long fn, unsigned long stack,                      unsigned long arg)` |
| `do_waitid_linux` | function | `kernel/sched.c:3740` | `int do_waitid_linux(int idtype, long id, int options, int *found, int *kind,                     ...` |
| `do_waitpid` | function | `kernel/sched.c:3575` | `int do_waitpid(int pid)` |
| `do_waitpid_linux` | function | `kernel/sched.c:3647` | `int do_waitpid_linux(int pid, int options, int *found, int *kind,                      unsigned l...` |
| `end_naps` | function | `kernel/sched.c:2254` | `static void end_naps(int kinds)` |
| `exec_enter` | function | `kernel/sched.c:92` | `extern void exec_enter(unsigned long frame);` |
| `fork_child_settid` | function | `kernel/sched.c:2807` | `void fork_child_settid(void)` |
| `fork_copy_mm` | function | `kernel/sched.c:2864` | `static void fork_copy_mm(proc_t *child, proc_t *cur)` |
| `fork_report` | function | `kernel/sched.c:2822` | `static void fork_report(const char *what)` |
| `fork_trampoline` | function | `kernel/sched.c:74` | `extern void fork_trampoline(void);` |
| `fpu_alloc_clean` | function | `kernel/sched.c:339` | `static void *fpu_alloc_clean(void)` |
| `fpu_free_proc` | function | `kernel/sched.c:357` | `static void fpu_free_proc(proc_t *p)` |
| `fpu_restore_from` | function | `kernel/sched.c:335` | `static inline void fpu_restore_from(void *area)` |
| `frame_posted` | function | `kernel/sched.c:2283` | `static int frame_posted(void)` |
| `gdb_dump_report` | function | `kernel/sched.c:732` | `void gdb_dump_report(unsigned long addr, unsigned long len)` |
| `globals` | function | `kernel/sched.c:2861` | `* running address space lives in the globals (mm_view_enter);` |
| `group_threads_live_locked` | function | `kernel/sched.c:3536` | `static int group_threads_live_locked(int tgid)` |
| `here` | function | `kernel/sched.c:149` | `* smp_ap_idle_loop here (idle_proc ctx.rsp points at the top). */ static char ap_idle_stack[MAX_CPUS][4096]...` |
| `idle_rest` | function | `kernel/sched.c:2326` | `int idle_rest(int (*pending)(void))` |
| `idt_init` | function | `kernel/sched.c:791` | `static void idt_init(void)` |
| `idt_set` | function | `kernel/sched.c:780` | `static void idt_set(int vec, void (*h)(void))` |
| `io_event_nap` | function | `kernel/sched.c:2302` | `void io_event_nap(unsigned seq)` |
| `io_event_post` | function | `kernel/sched.c:2261` | `void io_event_post(void)` |
| `io_event_seq` | function | `kernel/sched.c:2248` | `unsigned io_event_seq(void)` |
| `irqstat_report` | function | `kernel/sched.c:667` | `void irqstat_report(void)` |
| `isr_dispatch` | function | `kernel/sched.c:1222` | `void isr_dispatch(int vector, trap_frame_t *frame)` |
| `isr_stub_table` | variable | `kernel/sched.c:173` | `extern void *isr_stub_table[];` |
| `it` | function | `kernel/sched.c:3953` | `* it (SPAWN/exec point proc 0 here transiently);` |
| `itself` | function | `kernel/sched.c:2766` | `* the shell itself (use mrun first), and a CLONE_VM thread forking  * would duplicate shared stat...` |
| `kill_group_threads_locked` | function | `kernel/sched.c:3203` | `static void kill_group_threads_locked(int tgid, int except)` |
| `kstack_is_slot_end` | function | `kernel/sched.c:220` | `static int kstack_is_slot_end(uint64_t v)` |
| `kstack_of` | function | `kernel/sched.c:230` | `static uint64_t kstack_of(int j)` |
| `kstack_owner` | function | `kernel/sched.c:237` | `static int kstack_owner(uint64_t top)` |
| `kstack_paint` | function | `kernel/sched.c:192` | `static void kstack_paint(uint64_t top, unsigned long size)` |
| `kstack_report` | function | `kernel/sched.c:556` | `void kstack_report(void)` |
| `kstack_scan_serial` | function | `kernel/sched.c:252` | `static void kstack_scan_serial(void)` |
| `kstack_usage` | function | `kernel/sched.c:201` | `static int kstack_usage(uint64_t top, unsigned long size,                         unsigned long *...` |
| `live` | function | `kernel/sched.c:307` | `* every reap leaked its own stack and released a neighbour that could  * still be live (two procs...` |
| `mm_lock` | variable | `kernel/sched.c:917` | `extern spinlock_t mm_lock;` |
| `mm_owner` | function | `kernel/sched.c:493` | `static proc_t *mm_owner(proc_t *p)` |
| `mm_view_claim_current` | function | `kernel/sched.c:549` | `void mm_view_claim_current(void)` |
| `mm_view_enter` | function | `kernel/sched.c:515` | `static void mm_view_enter(proc_t *nxt)` |
| `nap` | function | `kernel/sched.c:2287` | `static void nap(int kind, unsigned seq)` |
| `net_counters` | function | `kernel/sched.c:670` | `extern void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);` |
| `net_rx_dropped` | variable | `kernel/sched.c:671` | `extern unsigned int net_rx_dropped;` |
| `off_lo` | type_alias | `kernel/sched.c:164` | `typedef struct __attribute__((packed)) { uint16_t off_lo;` |
| `others_ready` | function | `kernel/sched.c:2316` | `static int others_ready(void)` |
| `park` | function | `kernel/sched.c:4006` | `* an image its live FPU registers would be dropped by the preempt * park (the save path skips a null area). */...` |
| `pic_eoi` | function | `kernel/sched.c:849` | `static void pic_eoi(int irq)` |
| `pic_init` | function | `kernel/sched.c:807` | `static void pic_init(void)` |
| `pit_init` | function | `kernel/sched.c:842` | `static void pit_init(void)` |
| `point` | function | `kernel/sched.c:936` | `* return address as the resume point ("continue the ISR"), which  * required the stranded ISR fra...` |
| `proc_create` | function | `kernel/sched.c:1849` | `int proc_create(const char *name, int parent_pid)` |
| `proc_get` | function | `kernel/sched.c:1843` | `proc_t *proc_get(int pid)` |
| `proc_group` | function | `kernel/sched.c:2831` | `static int proc_group(const proc_t *p)` |
| `proc_group_of` | function | `kernel/sched.c:2835` | `int proc_group_of(int pid)` |
| `proc_inherit_ids` | function | `kernel/sched.c:83` | `static void proc_inherit_ids(proc_t *child, const proc_t *parent)` |
| `proc_running_anywhere` | function | `kernel/sched.c:3503` | `static int proc_running_anywhere(int pid)` |
| `proc_spawn_elf` | function | `kernel/sched.c:2194` | `int proc_spawn_elf(const char *name, void *data, unsigned size,                    int argc, char...` |
| `proc_spawn_elf_inner` | function | `kernel/sched.c:2019` | `static int proc_spawn_elf_inner(const char *name, void *data, unsigned size,                    i...` |
| `publish_parked` | function | `kernel/sched.c:2269` | `static void publish_parked(proc_t *p)` |
| `read_cr3` | function | `kernel/sched.c:94` | `static inline unsigned long read_cr3(void)` |
| `reap_autoreap_locked` | function | `kernel/sched.c:3512` | `static void reap_autoreap_locked(int tgid)` |
| `registers` | function | `kernel/sched.c:2575` | `* registers (float args would need XMM inheritance, which the * arg-passing contract does not carry: fn takes one...` |
| `res0` | type_alias | `kernel/sched.c:130` | `typedef struct __attribute__((packed)) { uint32_t res0;` |
| `returns` | function | `kernel/sched.c:2445` | `* that returns (and the resumed thread returns with IF=1). */ arch_irq_disable();` |
| `rlimit_cpu_exceeded` | function | `kernel/sched.c:1199` | `int rlimit_cpu_exceeded(int pid)` |
| `sc_top_save` | variable | `kernel/sched.c:76` | `extern unsigned long sc_top_save[];` |
| `sched_ap_preempt` | function | `kernel/sched.c:1093` | `static void sched_ap_preempt(trap_frame_t *frame)` |
| `sched_idle_on_kernel_cr3` | function | `kernel/sched.c:758` | `int sched_idle_on_kernel_cr3(int cpu)` |
| `sched_init` | function | `kernel/sched.c:3943` | `void sched_init(void)` |
| `sched_lock` | function | `kernel/sched.c:473` | `* hold sched_lock (+mm_lock at the swap sites);` |
| `sched_next_locked` | function | `kernel/sched.c:968` | `static int sched_next_locked(int start, int filter)` |
| `sched_set_nice` | function | `kernel/sched.c:986` | `int sched_set_nice(int pid, int nice)` |
| `sched_tick_audio` | function | `kernel/sched.c:32` | `static void sched_tick_audio(void *ctx)` |
| `sched_tick_desktop` | function | `kernel/sched.c:38` | `static void sched_tick_desktop(void *ctx)` |
| `sched_tick_usb` | function | `kernel/sched.c:49` | `static void sched_tick_usb(void *ctx)` |
| `schedtop_report` | function | `kernel/sched.c:599` | `void schedtop_report(void)` |
| `schedule` | function | `kernel/sched.c:2236` | `* that keeps schedule()'s own rbp runs the caller's frame accesses  * (locals, leave/ret) on the ...` |
| `schedule` | function | `kernel/sched.c:2348` | `void schedule(void)` |
| `shares` | function | `kernel/sched.c:2928` | `* thread on another CPU kept its writable translation and wrote straight * into frames the child now shares (the...` |
| `shell_nchildren` | function | `kernel/sched.c:3793` | `int shell_nchildren(void)` |
| `shell_reap_nb` | function | `kernel/sched.c:3767` | `int shell_reap_nb(int *pid_out, int *code_out)` |
| `shell_reap_one` | function | `kernel/sched.c:3781` | `int shell_reap_one(int pid, int *code_out)` |
| `slot` | function | `kernel/sched.c:603` | `* must not eat a quarter of a 16 KB slot (see the stack discipline * contract in CLAUDE.md). Fail-closed on OOM. */...` |
| `smp_any_ap_idle` | function | `kernel/sched.c:1163` | `static int smp_any_ap_idle(void)` |
| `smp_ap_idle_loop` | function | `kernel/sched.c:1059` | `void smp_ap_idle_loop(void)` |
| `smp_claim_thread_v` | function | `kernel/sched.c:1013` | `static int smp_claim_thread_v(int vm_only)` |
| `smp_try_claim_hint` | function | `kernel/sched.c:997` | `static int smp_try_claim_hint(int pid, int vm_only)` |
| `stop_row` | struct | `kernel/sched.c:600` | `` |
| `stub` | function | `kernel/sched.c:685` | `* gdb stub (`make gdb`, then `target remote :1234` from the host). These  * helpers are the seria...` |
| `sys_ticks` | function | `kernel/sched.c:663` | `* sys_ticks (PIT 100 Hz on the BSP, broadcast as IPIs to APs);` |
| `syscall` | function | `kernel/sched.c:1342` | `* outgoing syscall (see sched_rearm_kgs). Without * this the next entry swapgs puts garbage under GS * and the pid...` |
| `tick_nap` | function | `kernel/sched.c:2306` | `void tick_nap(void)` |
| `timer_tick` | function | `kernel/sched.c:3938` | `void timer_tick(void)` |
| `trap_frame_t` | struct | `kernel/sched.c:764` | `` |
| `tss_init` | function | `kernel/sched.c:873` | `static void tss_init(void)` |
| `tss_init_ap` | function | `kernel/sched.c:905` | `void tss_init_ap(int cpu)` |
| `tss_write_desc` | function | `kernel/sched.c:856` | `static void tss_write_desc(int cpu)` |
| `user_trampoline` | function | `kernel/sched.c:73` | `extern void user_trampoline(void);` |
| `vma_ctx_alloc` | function | `kernel/sched.c:363` | `vma_ctx_t *vma_ctx_alloc(void)` |
| `vma_ctx_copy` | function | `kernel/sched.c:392` | `static vma_ctx_t *vma_ctx_copy(vma_ctx_t *src)` |
| `vma_ctx_free` | function | `kernel/sched.c:373` | `void vma_ctx_free(vma_ctx_t *c)` |
| `vma_load_proc` | function | `kernel/sched.c:479` | `static void vma_load_proc(proc_t *p)` |
| `vma_owned` | function | `kernel/sched.c:467` | `static int vma_owned(proc_t *p)` |
| `vma_save_proc` | function | `kernel/sched.c:475` | `static void vma_save_proc(proc_t *p)` |
| `waitid_has_child` | function | `kernel/sched.c:3730` | `static int waitid_has_child(int idtype, long id)` |
| `waitid_match` | function | `kernel/sched.c:3669` | `static int waitid_match(const proc_t *p, int idtype, long id)` |
| `waitid_scan_locked` | function | `kernel/sched.c:3683` | `static int waitid_scan_locked(int idtype, long id, int options, int *found,                      ...` |
| `waitpid_has_child` | function | `kernel/sched.c:3593` | `static int waitpid_has_child(int pid)` |
| `waitpid_scan` | function | `kernel/sched.c:3547` | `static int waitpid_scan(int pid, int *found)` |
| `wake_child_waiters_locked` | function | `kernel/sched.c:2851` | `void wake_child_waiters_locked(int parent)` |
| `yield` | function | `kernel/sched.c:2437` | `void yield(void)` |
| `zeroed` | function | `kernel/sched.c:4017` | `* still zeroed (kmemset happens inside idt_init) faults through a * null gate. Handlers for 32/33/44 are safe...` |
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
| `EPOLLERR` | macro | `kernel/select.c:132` | `#define EPOLLERR` |
| `EPOLLET` | macro | `kernel/select.c:144` | `#define EPOLLET` |
| `EPOLLEXCLUSIVE` | macro | `kernel/select.c:142` | `#define EPOLLEXCLUSIVE` |
| `EPOLLHUP` | macro | `kernel/select.c:133` | `#define EPOLLHUP` |
| `EPOLLIN` | macro | `kernel/select.c:129` | `#define EPOLLIN` |
| `EPOLLMSG` | macro | `kernel/select.c:139` | `#define EPOLLMSG` |
| `EPOLLNVAL` | macro | `kernel/select.c:134` | `#define EPOLLNVAL` |
| `EPOLLONESHOT` | macro | `kernel/select.c:143` | `#define EPOLLONESHOT` |
| `EPOLLOUT` | macro | `kernel/select.c:131` | `#define EPOLLOUT` |
| `EPOLLPRI` | macro | `kernel/select.c:130` | `#define EPOLLPRI` |
| `EPOLLRDBAND` | macro | `kernel/select.c:136` | `#define EPOLLRDBAND` |
| `EPOLLRDHUP` | macro | `kernel/select.c:140` | `#define EPOLLRDHUP` |
| `EPOLLRDNORM` | macro | `kernel/select.c:135` | `#define EPOLLRDNORM` |
| `EPOLLWAKEUP` | macro | `kernel/select.c:141` | `#define EPOLLWAKEUP` |
| `EPOLLWRBAND` | macro | `kernel/select.c:138` | `#define EPOLLWRBAND` |
| `EPOLLWRNORM` | macro | `kernel/select.c:137` | `#define EPOLLWRNORM` |
| `EPOLL_CLOEXEC` | macro | `kernel/select.c:128` | `#define EPOLL_CLOEXEC` |
| `EPOLL_CTL_ADD` | macro | `kernel/select.c:125` | `#define EPOLL_CTL_ADD` |
| `EPOLL_CTL_DEL` | macro | `kernel/select.c:126` | `#define EPOLL_CTL_DEL` |
| `EPOLL_CTL_MOD` | macro | `kernel/select.c:127` | `#define EPOLL_CTL_MOD` |
| `EPOLL_ERR_MASK` | macro | `kernel/select.c:150` | `#define EPOLL_ERR_MASK` |
| `EPOLL_EVENT_BYTES` | macro | `kernel/select.c:124` | `#define EPOLL_EVENT_BYTES` |
| `EPOLL_MAX_EVENTS` | macro | `kernel/select.c:123` | `#define EPOLL_MAX_EVENTS` |
| `EPOLL_MAX_ITEMS` | macro | `kernel/select.c:122` | `#define EPOLL_MAX_ITEMS` |
| `EPOLL_VALID_MASK` | macro | `kernel/select.c:145` | `#define EPOLL_VALID_MASK` |
| `SELECT_EBADF` | macro | `kernel/select.c:16` | `#define SELECT_EBADF` |
| `SELECT_EINVAL` | macro | `kernel/select.c:14` | `#define SELECT_EINVAL` |
| `SELECT_ENOMEM` | macro | `kernel/select.c:15` | `#define SELECT_ENOMEM` |
| `SELECT_NFDS_MAX` | macro | `kernel/select.c:26` | `#define SELECT_NFDS_MAX` |
| `SELECT_TIMEOUT_MS_MAX` | macro | `kernel/select.c:31` | `#define SELECT_TIMEOUT_MS_MAX` |
| `SELECT_TIMESPEC_BYTES` | macro | `kernel/select.c:28` | `#define SELECT_TIMESPEC_BYTES` |
| `SELECT_TIMEVAL_BYTES` | macro | `kernel/select.c:27` | `#define SELECT_TIMEVAL_BYTES` |
| `epoll_item` | struct | `kernel/select.c:152` | `` |
| `epoll_item_live_locked` | function | `kernel/select.c:193` | `static int epoll_item_live_locked(const struct epoll_item *it)` |
| `epoll_map_poll` | function | `kernel/select.c:180` | `static unsigned int epoll_map_poll(int poll_rev, unsigned int want)` |
| `epoll_poll_revents` | function | `kernel/select.c:433` | `int epoll_poll_revents(KFILE *f)` |
| `epoll_release` | function | `kernel/select.c:241` | `void epoll_release(struct epoll_state *st)` |
| `epoll_state` | struct | `kernel/select.c:164` | `` |
| `epoll_wait_file` | function | `kernel/select.c:351` | `static long epoll_wait_file(long epfd, long out, long maxevents, long timeout_ms)` |
| `linux_epoll_event` | struct | `kernel/select.c:170` | `` |
| `select_timeout_ms` | function | `kernel/select.c:37` | `static int select_timeout_ms(const long *t, int pselect, long *out)` |
| `sys_linux_epoll_create1` | function | `kernel/select.c:214` | `long sys_linux_epoll_create1(long a1, long a2, long a3, long a4,                              lon...` |
| `sys_linux_epoll_ctl` | function | `kernel/select.c:468` | `long sys_linux_epoll_ctl(long a1, long a2, long a3, long a4,                          long a5, lo...` |
| `sys_linux_epoll_pwait` | function | `kernel/select.c:504` | `long sys_linux_epoll_pwait(long a1, long a2, long a3, long a4,                            long a5...` |
| `sys_linux_epoll_wait` | function | `kernel/select.c:492` | `long sys_linux_epoll_wait(long a1, long a2, long a3, long a4,                           long a5, ...` |
| `sys_linux_ppoll` | function | `kernel/select.c:530` | `long sys_linux_ppoll(long a1, long a2, long a3, long a4, long a5, long a6)` |
| `COM1` | macro | `kernel/serial.c:18` | `#define COM1` |
| `SERIAL_ABSENT` | macro | `kernel/serial.c:19` | `#define SERIAL_ABSENT` |
| `SERIAL_IER_RX` | macro | `kernel/serial.c:20` | `#define SERIAL_IER_RX` |
| `reg_write` | function | `kernel/serial.c:22` | `static void reg_write(int reg, unsigned char value)` |
| `serial_available` | function | `kernel/serial.c:58` | `int serial_available(void)` |
| `serial_e_count` | function | `kernel/serial.c:54` | `unsigned long serial_e_count(void)` |
| `serial_getc` | function | `kernel/serial.c:60` | `int serial_getc(void)` |
| `serial_init` | function | `kernel/serial.c:26` | `void serial_init(void)` |
| `serial_irq_enable` | function | `kernel/serial.c:45` | `void serial_irq_enable(void)` |
| `serial_putc` | function | `kernel/serial.c:49` | `void serial_putc(char c)` |
| `serial_puts` | function | `kernel/serial.c:56` | `void serial_puts(const char *s)` |
| `serial_rx_ready` | function | `kernel/serial.c:38` | `static int serial_rx_ready(void)` |
| `serial_tx_ready` | function | `kernel/serial.c:36` | `static int serial_tx_ready(void)` |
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

Next: [SYMBOLS_p15.md](SYMBOLS_p15.md)

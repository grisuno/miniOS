# Symbols (page 10 of 33)
Previous: [SYMBOLS_p9.md](SYMBOLS_p9.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `signal_pending_current` | function | `headers/sched.h:465` | `int signal_pending_current(void);` |
| `signal_send` | function | `headers/sched.h:463` | `int signal_send(int pid, int sig);` |
| `signal_send_pgrp` | function | `headers/sched.h:464` | `int signal_send_pgrp(int pgid, int sig);` |
| `sigstate` | struct | `headers/sched.h:15` | `` |
| `sigstate_exec` | function | `headers/sched.h:462` | `void sigstate_exec(struct sigstate *st);` |
| `sigstate_fork` | function | `headers/sched.h:459` | `struct sigstate *sigstate_fork(struct sigstate *parent);` |
| `sigstate_release` | function | `headers/sched.h:461` | `void sigstate_release(struct sigstate *st);` |
| `sigstate_share` | function | `headers/sched.h:460` | `struct sigstate *sigstate_share(struct sigstate *parent);` |
| `smp_ap_idle_loop` | function | `headers/sched.h:427` | `void smp_ap_idle_loop(void);` |
| `smp_dbg_bad_gs` | variable | `headers/sched.h:405` | `extern volatile unsigned smp_dbg_bad_gs;` |
| `smp_dispatches` | variable | `headers/sched.h:398` | `extern volatile unsigned long smp_dispatches[MAX_CPUS];` |
| `smp_idle_polls` | variable | `headers/sched.h:399` | `extern volatile unsigned long smp_idle_polls[MAX_CPUS];` |
| `switch_save_only` | function | `headers/sched.h:439` | `void switch_save_only(proc_t *prev);` |
| `switch_to` | function | `headers/sched.h:437` | `void switch_to(proc_t *prev, proc_t *next);` |
| `switch_to_notrap` | function | `headers/sched.h:438` | `void switch_to_notrap(proc_t *prev, proc_t *next);` |
| `sys_linux_sigaction` | function | `headers/sched.h:468` | `long sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_sigprocmask` | function | `headers/sched.h:469` | `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_sigreturn` | function | `headers/sched.h:470` | `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_ticks` | variable | `headers/sched.h:373` | `extern volatile uint64_t sys_ticks;` |
| `syscall_frame_current` | function | `headers/sched.h:285` | `const syscall_frame_t *syscall_frame_current(void);` |
| `syscall_frame_t` | struct | `headers/sched.h:275` | `` |
| `timer_tick` | function | `headers/sched.h:521` | `void timer_tick(void);` |
| `tss_init_ap` | function | `headers/sched.h:426` | `void tss_init_ap(int cpu);` |
| `user_program_active` | variable | `headers/sched.h:374` | `extern volatile int user_program_active;` |
| `yield` | function | `headers/sched.h:447` | `void yield(void);` |
| `SBPF_A` | macro | `headers/seccomp_bpf.h:85` | `#define SBPF_A` |
| `SBPF_ABS` | macro | `headers/seccomp_bpf.h:64` | `#define SBPF_ABS` |
| `SBPF_ADD` | macro | `headers/seccomp_bpf.h:67` | `#define SBPF_ADD` |
| `SBPF_ALU` | macro | `headers/seccomp_bpf.h:58` | `#define SBPF_ALU` |
| `SBPF_AND` | macro | `headers/seccomp_bpf.h:72` | `#define SBPF_AND` |
| `SBPF_AUDIT_ARCH_AARCH64` | macro | `headers/seccomp_bpf.h:50` | `#define SBPF_AUDIT_ARCH_AARCH64` |
| `SBPF_AUDIT_ARCH_X86_64` | macro | `headers/seccomp_bpf.h:49` | `#define SBPF_AUDIT_ARCH_X86_64` |
| `SBPF_CLASS` | macro | `headers/seccomp_bpf.h:53` | `#define SBPF_CLASS(c)` |
| `SBPF_DATA_SIZE` | macro | `headers/seccomp_bpf.h:31` | `#define SBPF_DATA_SIZE` |
| `SBPF_DIV` | macro | `headers/seccomp_bpf.h:70` | `#define SBPF_DIV` |
| `SBPF_ERR_INVALID` | macro | `headers/seccomp_bpf.h:35` | `#define SBPF_ERR_INVALID` |
| `SBPF_IMM` | macro | `headers/seccomp_bpf.h:63` | `#define SBPF_IMM` |
| `SBPF_JA` | macro | `headers/seccomp_bpf.h:78` | `#define SBPF_JA` |
| `SBPF_JEQ` | macro | `headers/seccomp_bpf.h:79` | `#define SBPF_JEQ` |
| `SBPF_JGE` | macro | `headers/seccomp_bpf.h:81` | `#define SBPF_JGE` |
| `SBPF_JGT` | macro | `headers/seccomp_bpf.h:80` | `#define SBPF_JGT` |
| `SBPF_JMP` | macro | `headers/seccomp_bpf.h:59` | `#define SBPF_JMP` |
| `SBPF_JSET` | macro | `headers/seccomp_bpf.h:82` | `#define SBPF_JSET` |
| `SBPF_K` | macro | `headers/seccomp_bpf.h:83` | `#define SBPF_K` |
| `SBPF_LD` | macro | `headers/seccomp_bpf.h:54` | `#define SBPF_LD` |
| `SBPF_LDX` | macro | `headers/seccomp_bpf.h:55` | `#define SBPF_LDX` |
| `SBPF_LEN` | macro | `headers/seccomp_bpf.h:66` | `#define SBPF_LEN` |
| `SBPF_LSH` | macro | `headers/seccomp_bpf.h:73` | `#define SBPF_LSH` |
| `SBPF_MAX_INSNS` | macro | `headers/seccomp_bpf.h:30` | `#define SBPF_MAX_INSNS` |
| `SBPF_MEM` | macro | `headers/seccomp_bpf.h:65` | `#define SBPF_MEM` |
| `SBPF_MEMWORDS` | macro | `headers/seccomp_bpf.h:32` | `#define SBPF_MEMWORDS` |
| `SBPF_MISC` | macro | `headers/seccomp_bpf.h:61` | `#define SBPF_MISC` |
| `SBPF_MOD` | macro | `headers/seccomp_bpf.h:76` | `#define SBPF_MOD` |
| `SBPF_MUL` | macro | `headers/seccomp_bpf.h:69` | `#define SBPF_MUL` |
| `SBPF_NEG` | macro | `headers/seccomp_bpf.h:75` | `#define SBPF_NEG` |
| `SBPF_OR` | macro | `headers/seccomp_bpf.h:71` | `#define SBPF_OR` |
| `SBPF_RET` | macro | `headers/seccomp_bpf.h:60` | `#define SBPF_RET` |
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
| `SBPF_RSH` | macro | `headers/seccomp_bpf.h:74` | `#define SBPF_RSH` |
| `SBPF_SHIFT_MAX` | macro | `headers/seccomp_bpf.h:34` | `#define SBPF_SHIFT_MAX` |
| `SBPF_ST` | macro | `headers/seccomp_bpf.h:56` | `#define SBPF_ST` |
| `SBPF_STX` | macro | `headers/seccomp_bpf.h:57` | `#define SBPF_STX` |
| `SBPF_SUB` | macro | `headers/seccomp_bpf.h:68` | `#define SBPF_SUB` |
| `SBPF_TAX` | macro | `headers/seccomp_bpf.h:86` | `#define SBPF_TAX` |
| `SBPF_TXA` | macro | `headers/seccomp_bpf.h:87` | `#define SBPF_TXA` |
| `SBPF_W` | macro | `headers/seccomp_bpf.h:62` | `#define SBPF_W` |
| `SBPF_WORD` | macro | `headers/seccomp_bpf.h:33` | `#define SBPF_WORD` |
| `SBPF_X` | macro | `headers/seccomp_bpf.h:84` | `#define SBPF_X` |
| `SBPF_XOR` | macro | `headers/seccomp_bpf.h:77` | `#define SBPF_XOR` |
| `SECCOMP_BPF_H` | macro | `headers/seccomp_bpf.h:12` | `#define SECCOMP_BPF_H` |
| `sbpf_action_rank` | function | `headers/seccomp_bpf.h:105` | `int sbpf_action_rank(unsigned int action);` |
| `sbpf_check` | function | `headers/seccomp_bpf.h:96` | `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch);` |
| `sbpf_data` | struct | `headers/seccomp_bpf.h:23` | `` |
| `sbpf_insn` | struct | `headers/seccomp_bpf.h:15` | `` |
| `sbpf_run` | function | `headers/seccomp_bpf.h:101` | `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d);` |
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
| `SETTINGS_CLOCK_MAX` | macro | `headers/settings.h:29` | `#define SETTINGS_CLOCK_MAX` |
| `SETTINGS_H` | macro | `headers/settings.h:8` | `#define SETTINGS_H` |
| `SETTINGS_PATH` | macro | `headers/settings.h:11` | `#define SETTINGS_PATH` |
| `SETTINGS_PATH_TMP` | macro | `headers/settings.h:12` | `#define SETTINGS_PATH_TMP` |
| `SETTINGS_ROW_MAX` | macro | `headers/settings.h:42` | `#define SETTINGS_ROW_MAX` |
| `settings_clock_chars` | function | `headers/settings.h:31` | `int settings_clock_chars(void);` |
| `settings_clock_text` | function | `headers/settings.h:30` | `int settings_clock_text(char *out);` |
| `settings_get` | function | `headers/settings.h:21` | `int settings_get(int id, char *value);` |
| `settings_init` | function | `headers/settings.h:16` | `void settings_init(void);` |
| `settings_pointer_buttons` | function | `headers/settings.h:34` | `int settings_pointer_buttons(int buttons);` |
| `settings_pointer_scale` | function | `headers/settings.h:38` | `int settings_pointer_scale(int axis, int delta);` |
| `settings_pointer_wheel` | function | `headers/settings.h:35` | `int settings_pointer_wheel(int ticks);` |
| `settings_poll` | function | `headers/settings.h:25` | `void settings_poll(int now);` |
| `settings_set` | function | `headers/settings.h:19` | `int settings_set(const char *key, const char *value);` |
| `spec` | function | `headers/settings.h:40` | `* spec ("-" when empty), min, max, step, value. out holds SETTINGS_ROW_MAX * bytes. Returns the length, -2 past the...` |
| `SETTINGS_MODEL_H` | macro | `headers/settings_model.h:9` | `#define SETTINGS_MODEL_H` |
| `SET_BOOL` | macro | `headers/settings_model.h:18` | `#define SET_BOOL` |
| `SET_ENUM` | macro | `headers/settings_model.h:19` | `#define SET_ENUM` |
| `SET_INT` | macro | `headers/settings_model.h:20` | `#define SET_INT` |
| `SET_KEY_MAX` | macro | `headers/settings_model.h:11` | `#define SET_KEY_MAX` |
| `SET_LINE_MAX` | macro | `headers/settings_model.h:13` | `#define SET_LINE_MAX` |
| `SET_NAME` | macro | `headers/settings_model.h:21` | `#define SET_NAME` |
| `SET_VALUE_MAX` | macro | `headers/settings_model.h:12` | `#define SET_VALUE_MAX` |
| `set_def_t` | struct | `headers/settings_model.h:23` | `` |
| `set_enum_word` | function | `headers/settings_model.h:95` | `static inline int set_enum_word(const char *spec, int idx, char *out, int cap)` |
| `set_find` | function | `headers/settings_model.h:72` | `static inline int set_find(const char *key)` |
| `set_format_value` | function | `headers/settings_model.h:165` | `static inline void set_format_value(int id, int v, char *out)` |
| `set_month_days` | function | `headers/settings_model.h:215` | `static inline int set_month_days(int year, int month)` |
| `set_name_ok` | function | `headers/settings_model.h:125` | `static inline int set_name_ok(const char *s)` |
| `set_parse_address` | function | `headers/settings_model.h:234` | `static inline int set_parse_address(const char *s, unsigned char out[4])` |
| `set_parse_int` | function | `headers/settings_model.h:81` | `static inline int set_parse_int(const char *s, int *out)` |
| `set_parse_size` | function | `headers/settings_model.h:108` | `static inline int set_parse_size(const char *s, int *w, int *h)` |
| `set_parse_value` | function | `headers/settings_model.h:139` | `static inline int set_parse_value(int id, const char *text, int *out)` |
| `set_shift_clock` | function | `headers/settings_model.h:206` | `static inline int set_shift_clock(int *h, int *m, int offset)` |
| `set_shift_date` | function | `headers/settings_model.h:222` | `static inline void set_shift_date(int *year, int *month, int *day, int days)` |
| `set_split_line` | function | `headers/settings_model.h:189` | `static inline int set_split_line(char *line, char **key, char **value)` |
| `set_streq` | function | `headers/settings_model.h:66` | `static inline int set_streq(const char *a, const char *b)` |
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
| `SPINLOCK_INIT` | macro | `headers/spinlock.h:46` | `#define SPINLOCK_INIT` |
| `irqflags_t` | type_alias | `headers/spinlock.h:43` | `typedef unsigned long irqflags_t;` |
| `spin_init` | function | `headers/spinlock.h:48` | `static inline void spin_init(spinlock_t *lock)` |
| `spin_lock` | function | `headers/spinlock.h:60` | `static inline void spin_lock(spinlock_t *lock)` |
| `spin_lock` | function | `headers/spinlock.h:107` | `static inline void spin_lock(spinlock_t *lock)` |
| `spin_lock_irqsave` | function | `headers/spinlock.h:70` | `static inline void spin_lock_irqsave(spinlock_t *lock, irqflags_t *flags)` |
| `spin_restore_irq` | function | `headers/spinlock.h:59` | `static inline void spin_restore_irq(irqflags_t flags)` |
| `spin_restore_irq` | function | `headers/spinlock.h:99` | `static inline void spin_restore_irq(irqflags_t flags)` |
| `spin_save_irq` | function | `headers/spinlock.h:58` | `static inline irqflags_t spin_save_irq(void)` |
| `spin_save_irq` | function | `headers/spinlock.h:94` | `static inline irqflags_t spin_save_irq(void)` |
| `spin_trylock` | function | `headers/spinlock.h:86` | `static inline int spin_trylock(spinlock_t *lock)` |
| `spin_unlock` | function | `headers/spinlock.h:66` | `static inline void spin_unlock(spinlock_t *lock)` |
| `spin_unlock` | function | `headers/spinlock.h:118` | `static inline void spin_unlock(spinlock_t *lock)` |
| `spin_unlock_irqrestore` | function | `headers/spinlock.h:77` | `static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)` |
| `spin_unlock_irqrestore` | function | `headers/spinlock.h:150` | `static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)` |
| `spin_unlock_keep_irq` | function | `headers/spinlock.h:82` | `static inline void spin_unlock_keep_irq(spinlock_t *lock)` |
| `spin_unlock_keep_irq` | function | `headers/spinlock.h:130` | `static inline void spin_unlock_keep_irq(spinlock_t *lock)` |
| `spinlock_t` | struct | `headers/spinlock.h:40` | `` |
| `STARTMENU_CMD_MAX` | macro | `headers/startmenu.h:7` | `#define STARTMENU_CMD_MAX` |
| `STARTMENU_H` | macro | `headers/startmenu.h:4` | `#define STARTMENU_H` |
| `startmenu_close` | function | `headers/startmenu.h:29` | `void startmenu_close(void);` |
| `startmenu_draw` | function | `headers/startmenu.h:35` | `void startmenu_draw(void);` |
| `startmenu_icon` | function | `headers/startmenu.h:23` | `const unsigned char *startmenu_icon(const char *name);` |
| `startmenu_init` | function | `headers/startmenu.h:21` | `void startmenu_init(void);` |
| `startmenu_is_open` | function | `headers/startmenu.h:25` | `int startmenu_is_open(void);` |
| `startmenu_key` | function | `headers/startmenu.h:31` | `void startmenu_key(int key);` |
| `startmenu_pointer` | function | `headers/startmenu.h:33` | `void startmenu_pointer(int x, int y, int wheel, int click);` |
| `startmenu_report` | function | `headers/startmenu.h:40` | `void startmenu_report(void);` |
| `startmenu_take` | function | `headers/startmenu.h:38` | `int startmenu_take(char *out, int cap);` |
| `startmenu_toggle` | function | `headers/startmenu.h:27` | `void startmenu_toggle(void);` |
| `SM_CMD_LEN` | macro | `headers/startmenu_model.h:14` | `#define SM_CMD_LEN` |
| `SM_FOOTER_BTNS` | macro | `headers/startmenu_model.h:33` | `#define SM_FOOTER_BTNS` |
| `SM_FOOTER_H` | macro | `headers/startmenu_model.h:30` | `#define SM_FOOTER_H` |
| `SM_GROUP_LEN` | macro | `headers/startmenu_model.h:11` | `#define SM_GROUP_LEN` |
| `SM_ICON_LEN` | macro | `headers/startmenu_model.h:13` | `#define SM_ICON_LEN` |
| `SM_MARGIN` | macro | `headers/startmenu_model.h:31` | `#define SM_MARGIN` |
| `SM_MAX_ENTRIES` | macro | `headers/startmenu_model.h:10` | `#define SM_MAX_ENTRIES` |
| `SM_MAX_ROWS` | macro | `headers/startmenu_model.h:32` | `#define SM_MAX_ROWS` |
| `SM_NAME_LEN` | macro | `headers/startmenu_model.h:12` | `#define SM_NAME_LEN` |
| `SM_PAD` | macro | `headers/startmenu_model.h:27` | `#define SM_PAD` |
| `SM_QUERY_LEN` | macro | `headers/startmenu_model.h:15` | `#define SM_QUERY_LEN` |
| `SM_ROW_H` | macro | `headers/startmenu_model.h:29` | `#define SM_ROW_H` |
| `SM_SEARCH_H` | macro | `headers/startmenu_model.h:28` | `#define SM_SEARCH_H` |
| `SM_W` | macro | `headers/startmenu_model.h:26` | `#define SM_W` |
| `STARTMENU_MODEL_H` | macro | `headers/startmenu_model.h:8` | `#define STARTMENU_MODEL_H` |
| `sm_clamp` | function | `headers/startmenu_model.h:143` | `static inline void sm_clamp(int count, int rows, int *sel, int *top)` |
| `sm_contains` | function | `headers/startmenu_model.h:84` | `static inline int sm_contains(const char *hay, const char *needle)` |
| `sm_entry_t` | struct | `headers/startmenu_model.h:18` | `` |
| `sm_field` | function | `headers/startmenu_model.h:52` | `static inline const char *sm_field(const char *s, char *dst, int cap, int last)` |
| `sm_filter` | function | `headers/startmenu_model.h:96` | `static inline int sm_filter(const sm_entry_t *all, int n, const char *query, unsigned char *out)` |
| `sm_hit` | function | `headers/startmenu_model.h:127` | `static inline int sm_hit(const sm_layout_t *l, int px, int py, int *idx)` |
| `sm_layout` | function | `headers/startmenu_model.h:107` | `static inline int sm_layout(int w, int h, int bar, sm_layout_t *l)` |
| `sm_layout_t` | struct | `headers/startmenu_model.h:44` | `` |
| `sm_lower` | function | `headers/startmenu_model.h:79` | `static inline char sm_lower(char c)` |
| `sm_parse` | function | `headers/startmenu_model.h:69` | `static inline int sm_parse(const char *line, sm_entry_t *e)` |
| `sm_rows_y` | function | `headers/startmenu_model.h:121` | `static inline int sm_rows_y(const sm_layout_t *l)` |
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
| `SYSCALLS_DESKTOP_H` | macro | `headers/syscalls_desktop.h:5` | `#define SYSCALLS_DESKTOP_H` |
| `select_common` | function | `headers/syscalls_desktop.h:31` | `long select_common(long nfds, long rp, long wp, long ep, long tp, int pselect);` |
| `sys_minios_clip_get` | function | `headers/syscalls_desktop.h:22` | `long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_clip_set` | function | `headers/syscalls_desktop.h:21` | `long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_dir_list` | function | `headers/syscalls_desktop.h:20` | `long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_dns` | function | `headers/syscalls_desktop.h:24` | `long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_doom_frame` | function | `headers/syscalls_desktop.h:12` | `long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_fb_info` | function | `headers/syscalls_desktop.h:14` | `long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_getc_raw` | function | `headers/syscalls_desktop.h:27` | `long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_gfx_present` | function | `headers/syscalls_desktop.h:19` | `long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_gfx_title` | function | `headers/syscalls_desktop.h:18` | `long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_gfx_zoom` | function | `headers/syscalls_desktop.h:13` | `long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_kbd` | function | `headers/syscalls_desktop.h:8` | `long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_kbd_raw` | function | `headers/syscalls_desktop.h:10` | `long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_minfo` | function | `headers/syscalls_desktop.h:15` | `long sys_minios_minfo(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_mouse` | function | `headers/syscalls_desktop.h:16` | `long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_nk_frame` | function | `headers/syscalls_desktop.h:17` | `long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_palette` | function | `headers/syscalls_desktop.h:9` | `long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_pcspk_vol` | function | `headers/syscalls_desktop.h:26` | `long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_rtc` | function | `headers/syscalls_desktop.h:25` | `long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_setting` | function | `headers/syscalls_desktop.h:23` | `long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_time` | function | `headers/syscalls_desktop.h:7` | `long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_minios_vga_mode` | function | `headers/syscalls_desktop.h:11` | `long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6);` |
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
| `TLS_HS_SERVER_HELLO_DONE` | macro | `headers/tls.h:23` | `#define TLS_HS_SERVER_HELLO_DONE` |
| `TLS_HS_SERVER_KEY_EXCHANGE` | macro | `headers/tls.h:22` | `#define TLS_HS_SERVER_KEY_EXCHANGE` |
| `TLS_HS_TIMEOUT_MS` | macro | `headers/tls.h:50` | `#define TLS_HS_TIMEOUT_MS` |
| `TLS_MSG_MAX` | macro | `headers/tls.h:13` | `#define TLS_MSG_MAX` |
| `TLS_PLAIN_MAX` | macro | `headers/tls.h:14` | `#define TLS_PLAIN_MAX` |
| `TLS_READ_TIMEOUT_MS` | macro | `headers/tls.h:51` | `#define TLS_READ_TIMEOUT_MS` |
| `TLS_REC_HEADER` | macro | `headers/tls.h:11` | `#define TLS_REC_HEADER` |
| `TLS_REC_MAX` | macro | `headers/tls.h:12` | `#define TLS_REC_MAX` |
| `TLS_ROOT_COUNT` | macro | `headers/tls.h:68` | `#define TLS_ROOT_COUNT` |
| `TLS_SIG_ECDSA_P256_SHA256` | macro | `headers/tls.h:33` | `#define TLS_SIG_ECDSA_P256_SHA256` |
| `TLS_SIG_ECDSA_P384_SHA384` | macro | `headers/tls.h:34` | `#define TLS_SIG_ECDSA_P384_SHA384` |
| `TLS_SIG_RSA_PKCS1_SHA256` | macro | `headers/tls.h:32` | `#define TLS_SIG_RSA_PKCS1_SHA256` |
| `TLS_VERSION_TLS10` | macro | `headers/tls.h:16` | `#define TLS_VERSION_TLS10` |
| `TLS_VERSION_TLS12` | macro | `headers/tls.h:15` | `#define TLS_VERSION_TLS12` |
| `aes128_encrypt_block` | function | `headers/tls.h:184` | `void aes128_encrypt_block(const unsigned char key[16], const unsigned char in[16], unsigned char out[16]);` |
| `aes128_gcm_open` | function | `headers/tls.h:197` | `int aes128_gcm_open(const unsigned char key[16], const unsigned char salt[4], unsigned long long seq, const unsigned...` |
| `aes128_gcm_open_core` | function | `headers/tls.h:213` | `int aes128_gcm_open_core(const unsigned char key[16], const unsigned char nonce[12], const unsigned char *aad...` |
| `aes128_gcm_seal` | function | `headers/tls.h:189` | `int aes128_gcm_seal(const unsigned char key[16], const unsigned char salt[4], unsigned long long seq, const unsigned...` |
| `aes128_gcm_seal_core` | function | `headers/tls.h:208` | `int aes128_gcm_seal_core(const unsigned char key[16], const unsigned char nonce[12], const unsigned char *aad...` |
| `ecdsa_verify` | function | `headers/tls.h:243` | `int ecdsa_verify(int curve, const unsigned char pub_x[], const unsigned char pub_y[], const unsigned char digest[]...` |
| `hmac_sha256` | function | `headers/tls.h:174` | `void hmac_sha256(const unsigned char *key, unsigned klen, const unsigned char *data, unsigned dlen, unsigned char...` |
| `now` | function | `headers/tls.h:267` | `* window against now (days since epoch). Returns 0 on success. */ int tls_x509_verify_chain(const unsigned char...` |
| `p256_ecdh` | function | `headers/tls.h:231` | `int p256_ecdh(const unsigned char priv[32], const unsigned char peer_x[32], const unsigned char peer_y[32], unsigned...` |
| `p256_point_valid` | function | `headers/tls.h:236` | `int p256_point_valid(const unsigned char x[32], const unsigned char y[32]);` |
| `p256_pub` | function | `headers/tls.h:237` | `int p256_pub(const unsigned char priv[32], unsigned char x[32], unsigned char y[32]);` |
| `p256_scalar_mult` | function | `headers/tls.h:222` | `int p256_scalar_mult(const unsigned char scalar[32], const unsigned char qx[32], const unsigned char qy[32]...` |
| `p256_scalar_valid` | function | `headers/tls.h:239` | `int p256_scalar_valid(const unsigned char scalar[32]);` |
| `p384_scalar_mult` | function | `headers/tls.h:225` | `int p384_scalar_mult(const unsigned char scalar[48], const unsigned char qx[48], const unsigned char qy[48]...` |
| `rsa_pkcs1_verify_sha256` | function | `headers/tls.h:249` | `int rsa_pkcs1_verify_sha256(const unsigned char *n, unsigned n_len, const unsigned char *e, unsigned e_len, const...` |
| `rsa_pkcs1_verify_sha384` | function | `headers/tls.h:253` | `int rsa_pkcs1_verify_sha384(const unsigned char *n, unsigned n_len, const unsigned char *e, unsigned e_len, const...` |
| `sha256` | function | `headers/tls.h:171` | `void sha256(const unsigned char *data, unsigned len, unsigned char out[32]);` |
| `sha256_ctx` | struct | `headers/tls.h:79` | `` |
| `sha256_final` | function | `headers/tls.h:170` | `void sha256_final(struct sha256_ctx *c, unsigned char out[32]);` |
| `sha256_init` | function | `headers/tls.h:168` | `void sha256_init(struct sha256_ctx *c);` |
| `sha256_update` | function | `headers/tls.h:169` | `void sha256_update(struct sha256_ctx *c, const unsigned char *data, unsigned len);` |
| `sha384` | function | `headers/tls.h:172` | `void sha384(const unsigned char *data, unsigned len, unsigned char out[48]);` |
| `tls_free_fd` | function | `headers/tls.h:293` | `static inline void tls_free_fd(int fd)` |
| `tls_handshake` | function | `headers/tls.h:277` | `int tls_handshake(int fd, const char *host);` |
| `tls_prf` | function | `headers/tls.h:179` | `void tls_prf(const unsigned char *secret, unsigned secret_len, const char *label, const unsigned char *seed...` |
| `tls_pubkey` | struct | `headers/tls.h:85` | `` |
| `tls_recv` | function | `headers/tls.h:284` | `int tls_recv(int fd, char *buf, int len);` |
| `tls_root` | struct | `headers/tls.h:70` | `` |
| `tls_roots` | variable | `headers/tls.h:75` | `extern const struct tls_root tls_roots[TLS_ROOT_COUNT];` |
| `tls_send` | function | `headers/tls.h:280` | `int tls_send(int fd, const char *buf, int len);` |
| `tls_session` | struct | `headers/tls.h:95` | `` |
| `tls_sys_handshake` | function | `headers/tls.h:297` | `long tls_sys_handshake(long fd, long host);` |
| `tls_sys_recv` | function | `headers/tls.h:299` | `long tls_sys_recv(long fd, long buf, long len);` |
| `tls_sys_send` | function | `headers/tls.h:298` | `long tls_sys_send(long fd, long buf, long len);` |
| `tls_x509_parse_pubkey` | function | `headers/tls.h:261` | `int tls_x509_parse_pubkey(const unsigned char *der, unsigned len, struct tls_pubkey *pk);` |
| `TLS_CLOSE` | macro | `headers/tls_port.h:38` | `#define TLS_CLOSE` |
| `TLS_CLOSE` | macro | `headers/tls_port.h:89` | `#define TLS_CLOSE` |
| `TLS_CLOSE` | macro | `headers/tls_port.h:114` | `#define TLS_CLOSE` |
| `TLS_FD_MAX` | macro | `headers/tls_port.h:18` | `#define TLS_FD_MAX` |
| `TLS_FD_MAX` | macro | `headers/tls_port.h:71` | `#define TLS_FD_MAX` |
| `TLS_FD_MAX` | macro | `headers/tls_port.h:115` | `#define TLS_FD_MAX` |
| `TLS_FREE` | macro | `headers/tls_port.h:22` | `#define TLS_FREE(p)` |
| `TLS_FREE` | macro | `headers/tls_port.h:75` | `#define TLS_FREE(p)` |
| `TLS_FREE` | macro | `headers/tls_port.h:105` | `#define TLS_FREE(p)` |
| `TLS_MALLOC` | macro | `headers/tls_port.h:21` | `#define TLS_MALLOC(n)` |
| `TLS_MALLOC` | macro | `headers/tls_port.h:74` | `#define TLS_MALLOC(n)` |
| `TLS_MALLOC` | macro | `headers/tls_port.h:104` | `#define TLS_MALLOC(n)` |
| `TLS_MEMCMP` | macro | `headers/tls_port.h:25` | `#define TLS_MEMCMP` |
| `TLS_MEMCMP` | macro | `headers/tls_port.h:78` | `#define TLS_MEMCMP` |
| `TLS_MEMCMP` | macro | `headers/tls_port.h:108` | `#define TLS_MEMCMP` |
| `TLS_MEMCPY` | macro | `headers/tls_port.h:23` | `#define TLS_MEMCPY` |
| `TLS_MEMCPY` | macro | `headers/tls_port.h:76` | `#define TLS_MEMCPY` |
| `TLS_MEMCPY` | macro | `headers/tls_port.h:106` | `#define TLS_MEMCPY` |
| `TLS_MEMSET` | macro | `headers/tls_port.h:24` | `#define TLS_MEMSET` |
| `TLS_MEMSET` | macro | `headers/tls_port.h:77` | `#define TLS_MEMSET` |
| `TLS_MEMSET` | macro | `headers/tls_port.h:107` | `#define TLS_MEMSET` |
| `TLS_PORT_H` | macro | `headers/tls_port.h:2` | `#define TLS_PORT_H` |
| `TLS_PRINTF` | macro | `headers/tls_port.h:20` | `#define TLS_PRINTF` |
| `TLS_PRINTF` | macro | `headers/tls_port.h:73` | `#define TLS_PRINTF` |
| `TLS_PRINTF` | macro | `headers/tls_port.h:103` | `#define TLS_PRINTF` |
| `TLS_RECV` | macro | `headers/tls_port.h:36` | `#define TLS_RECV` |
| `TLS_RECV` | macro | `headers/tls_port.h:87` | `#define TLS_RECV` |
| `TLS_RECV` | macro | `headers/tls_port.h:112` | `#define TLS_RECV` |
| `TLS_RECV_TIMEOUT` | macro | `headers/tls_port.h:37` | `#define TLS_RECV_TIMEOUT` |
| `TLS_RECV_TIMEOUT` | macro | `headers/tls_port.h:88` | `#define TLS_RECV_TIMEOUT` |
| `TLS_RECV_TIMEOUT` | macro | `headers/tls_port.h:113` | `#define TLS_RECV_TIMEOUT` |
| `TLS_SEND` | macro | `headers/tls_port.h:35` | `#define TLS_SEND` |
| `TLS_SEND` | macro | `headers/tls_port.h:86` | `#define TLS_SEND` |
| `TLS_SEND` | macro | `headers/tls_port.h:111` | `#define TLS_SEND` |
| `TLS_STRLEN` | macro | `headers/tls_port.h:26` | `#define TLS_STRLEN` |
| `TLS_STRLEN` | macro | `headers/tls_port.h:79` | `#define TLS_STRLEN` |
| `TLS_STRLEN` | macro | `headers/tls_port.h:109` | `#define TLS_STRLEN` |
| `gettimeofday` | function | `headers/tls_port.h:64` | `* gettimeofday(96) and entropy from /dev/urandom with a time/pid * fallback. Session slots are indexed by raw OS fd...` |
| `sockets` | function | `headers/tls_port.h:62` | `* sockets (glibc maps socket/connect/send/recv/poll onto the MiniOS * Linux ABI numbers the kernel implements);` |
| `syscall` | function | `headers/tls_port.h:95` | `* the MiniOS DNS syscall (200, invoked sig-0-safe). 0 on success. */ int tls_u_resolve(const char *host, unsigned...` |
| `these` | function | `headers/tls_port.h:29` | `* of these (tls_test.c). */ extern int tls_test_send(int fd, const char *buf, int len);` |
| `tls_now_days` | function | `headers/tls_port.h:40` | `static inline long tls_now_days(void)` |
| `tls_random` | function | `headers/tls_port.h:44` | `static inline void tls_random(unsigned char *out, unsigned len)` |
| `tls_test_close` | function | `headers/tls_port.h:33` | `extern void tls_test_close(int fd);` |
| `tls_test_recv` | function | `headers/tls_port.h:31` | `extern int tls_test_recv(int fd, char *buf, int len);` |
| `tls_test_recv_timeout` | function | `headers/tls_port.h:32` | `extern int tls_test_recv_timeout(int fd, char *buf, int len, unsigned long ms);` |
| `tls_u_close` | function | `headers/tls_port.h:84` | `void tls_u_close(int fd);` |
| `tls_u_recv` | function | `headers/tls_port.h:82` | `int tls_u_recv(int fd, char *buf, int len);` |
| `tls_u_recv_timeout` | function | `headers/tls_port.h:83` | `int tls_u_recv_timeout(int fd, char *buf, int len, unsigned long ms);` |
| `TTY_ATTRS_LEN` | macro | `headers/tty.h:14` | `#define TTY_ATTRS_LEN` |
| `TTY_ECHO` | macro | `headers/tty.h:26` | `#define TTY_ECHO` |
| `TTY_ECHOCTL` | macro | `headers/tty.h:30` | `#define TTY_ECHOCTL` |
| `TTY_ECHOE` | macro | `headers/tty.h:27` | `#define TTY_ECHOE` |
| `TTY_ECHOK` | macro | `headers/tty.h:28` | `#define TTY_ECHOK` |
| `TTY_ECHONL` | macro | `headers/tty.h:29` | `#define TTY_ECHONL` |
| `TTY_H` | macro | `headers/tty.h:2` | `#define TTY_H` |
| `TTY_ICANON` | macro | `headers/tty.h:25` | `#define TTY_ICANON` |
| `TTY_ICRNL` | macro | `headers/tty.h:16` | `#define TTY_ICRNL` |
| `TTY_ISIG` | macro | `headers/tty.h:24` | `#define TTY_ISIG` |

Next: [SYMBOLS_p11.md](SYMBOLS_p11.md)

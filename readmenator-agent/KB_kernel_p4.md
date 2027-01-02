# Subsystem: kernel (page 4 of 6)
Previous: [KB_kernel_p3.md](KB_kernel_p3.md)

## kernel/signal.c
- Doc: Docstring: signal.c -- per-process signal state and Linux ABI delivery.
- Layer: utility
- Language: c
- Symbols:
  - `sig_shared` (struct, line 25)
  - `sigstate` (struct, line 33)
  - `refcount` (type_alias, line 24) `typedef struct sig_shared { int refcount;`
  - `sig_shared_alloc` (function, line 45) `static sig_shared_t *sig_shared_alloc(void)`
  - `sigstate_alloc` (function, line 53) `static struct sigstate *sigstate_alloc(void)`
  - `sig_shared_release` (function, line 67) `static void sig_shared_release(sig_shared_t *sh)`
  - `sigstate_release` (function, line 71) `void sigstate_release(struct sigstate *st)`
  - `sigstate_fork` (function, line 78) `struct sigstate *sigstate_fork(struct sigstate *parent)`
  - `sigstate_share` (function, line 98) `struct sigstate *sigstate_share(struct sigstate *parent)`
  - `sigstate_exec` (function, line 113) `void sigstate_exec(struct sigstate *st)`
  - `sigstate_ensure_locked` (function, line 126) `static struct sigstate *sigstate_ensure_locked(proc_t *p)`
  - `signal_terminate_self` (function, line 143) `static void signal_terminate_self(int sig)`
  - `signal_stop_self` (function, line 151) `static void signal_stop_self(int sig)`
  - `signal_send` (function, line 180) `int signal_send(int pid, int sig)`
  - `signal_send_pgrp` (function, line 233) `int signal_send_pgrp(int pgid, int sig)`
  - `signal_pending_locked` (function, line 254) `int signal_pending_locked(const proc_t *cur)`
  - `signal_pending_current` (function, line 266) `int signal_pending_current(void)`
  - `signal_on_altstack` (function, line 276) `static int signal_on_altstack(const proc_t *cur)`
  - `sys_linux_sigaltstack` (function, line 286) `long sys_linux_sigaltstack(long a1, long a2, long a3, long a4,
                           long a5...`
  - `signal_build_frame` (function, line 340) `static int signal_build_frame(syscall_frame_t *f, int sig, uint64_t handler,
                    ...`
  - `signal_deliver_at_return` (function, line 412) `void signal_deliver_at_return(void)`
  - `sys_linux_sigaction` (function, line 460) `long sys_linux_sigaction(long a1, long a2, long a3, long a4,
                         long a5, lo...`
  - `sys_linux_sigprocmask` (function, line 506) `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4,
                           long a5...`
  - `signal_blocked_set` (function, line 538) `int signal_blocked_set(uint64_t mask, uint64_t *oldmask)`
  - `sys_linux_sigreturn` (function, line 562) `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6)`
  - `SIGSTATE_EFAULT` (macro, line 40) `#define SIGSTATE_EFAULT`
  - `SIGSTATE_EINVAL` (macro, line 41) `#define SIGSTATE_EINVAL`
  - `SIGSTATE_ESRCH` (macro, line 42) `#define SIGSTATE_ESRCH`
  - `SIGSTATE_ENOMEM` (macro, line 43) `#define SIGSTATE_ENOMEM`
- Depends on: `headers/ksignal.h`, `headers/sanitize.h`, `headers/sched.h`
- Imported by: `mcp/minios_mcp.py`, `progs/port/portproc.c`, `progs/src/bsdsec.c`, `progs/src/lxabi.c`, `progs/src/lxsys.c`, `tools/syscall_gap.py`

## kernel/spawn.c
- Doc: Docstring: Save the caller shared-window view into ctx.
- Layer: utility
- Language: c
- Symbols:
  - `spawn_backup` (function, line 12) `int spawn_backup(spawn_ctx_t *ctx)`
  - `spawn_restore` (function, line 39) `void spawn_restore(spawn_ctx_t *ctx)`
  - `spawn_free_argv` (function, line 88) `void spawn_free_argv(char **kargv, int argc)`
  - `spawn_copy_argv` (function, line 100) `char **spawn_copy_argv(int argc, const char **uargv)`
  - `spawn_validate_argv` (function, line 144) `int spawn_validate_argv(int argc, const char **uargv)`
  - `spawn_load_image` (function, line 162) `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out)`
  - `spawn_image_owner` (function, line 205) `int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid,
                      u...`
  - `spawn_run_rel` (function, line 235) `static int spawn_run_rel(const char *resolved, const char *redirect,
                         uns...`
  - `spawn_run_exec` (function, line 261) `static int spawn_run_exec(const char *resolved, const char *redirect,
                           ...`
  - `spawn_execute` (function, line 307) `int spawn_execute(const char *resolved, const char *redirect,
                  unsigned char *da...`
- Depends on: `headers/arch/x86/msr.h`, `headers/arena.h`, `headers/minifs.h`, `headers/perm.h`, `headers/sched.h`, `headers/spawn.h`, `headers/vga_fb.h`, `headers/vma.h`

## kernel/startmenu.c
- Doc: Docstring: startmenu.c -- draws and drives the start menu
- Layer: utility
- Language: c
- Symbols:
  - `startmenu_is_open` (function, line 47) `int startmenu_is_open(void)`
  - `startmenu_init` (function, line 51) `void startmenu_init(void)`
  - `startmenu_icon` (function, line 74) `const unsigned char *startmenu_icon(const char *name)`
  - `sm_refilter` (function, line 81) `static void sm_refilter(void)`
  - `sm_place` (function, line 87) `static int sm_place(sm_layout_t *l)`
  - `sm_fill` (function, line 92) `static void sm_fill(int x, int y, int w, int h, unsigned long rgb)`
  - `sm_icon` (function, line 98) `static void sm_icon(int x, int y, const unsigned char *px)`
  - `sm_draw_search` (function, line 112) `static void sm_draw_search(const sm_layout_t *l, int th)`
  - `sm_draw_rows` (function, line 125) `static void sm_draw_rows(const sm_layout_t *l, int th)`
  - `sm_draw_footer` (function, line 149) `static void sm_draw_footer(const sm_layout_t *l, int th)`
  - `startmenu_draw` (function, line 162) `void startmenu_draw(void)`
  - `sm_repaint` (function, line 174) `static void sm_repaint(void)`
  - `startmenu_close` (function, line 180) `void startmenu_close(void)`
  - `startmenu_toggle` (function, line 186) `void startmenu_toggle(void)`
  - `sm_choose` (function, line 204) `static void sm_choose(const char *cmd)`
  - `startmenu_take` (function, line 215) `int startmenu_take(char *out, int cap)`
  - `sm_move` (function, line 223) `static void sm_move(int delta, int rows)`
  - `startmenu_key` (function, line 228) `void startmenu_key(int key)`
  - `startmenu_pointer` (function, line 256) `void startmenu_pointer(int x, int y, int wheel, int click)`
  - `startmenu_report` (function, line 290) `void startmenu_report(void)`
  - `SM_CATALOGUE` (macro, line 16) `#define SM_CATALOGUE`
  - `SM_LINE_LEN` (macro, line 17) `#define SM_LINE_LEN`
  - `SM_ICON_PX` (macro, line 18) `#define SM_ICON_PX`
  - `SM_ICON_SRC` (macro, line 19) `#define SM_ICON_SRC`
  - `SM_RGB_PANEL` (macro, line 20) `#define SM_RGB_PANEL`
  - `SM_RGB_FIELD` (macro, line 21) `#define SM_RGB_FIELD`
  - `SM_RGB_EDGE` (macro, line 22) `#define SM_RGB_EDGE`
  - `SM_RGB_SELECT` (macro, line 23) `#define SM_RGB_SELECT`
  - `SM_RGB_TEXT` (macro, line 24) `#define SM_RGB_TEXT`
  - `SM_RGB_DIM` (macro, line 25) `#define SM_RGB_DIM`
  - `SM_WHEEL_ROWS` (macro, line 26) `#define SM_WHEEL_ROWS`
- Depends on: `headers/startmenu.h`, `headers/startmenu_model.h`, `headers/ui_font.h`, `headers/vga_fb.h`

## kernel/string.c
- Doc: Kernel string and memory functions.
- Layer: utility
- Language: c
- Symbols:
  - `kstrlen` (function, line 17) `unsigned long kstrlen(const char *s)`
  - `kstrcpy` (function, line 23) `char *kstrcpy(char *dst, const char *src)`
  - `kstrncpy` (function, line 29) `char *kstrncpy(char *dst, const char *src, unsigned long n)`
  - `kstrncat` (function, line 35) `char *kstrncat(char *dst, const char *src, unsigned long n)`
  - `kstrcmp` (function, line 43) `int kstrcmp(const char *a, const char *b)`
  - `kstrncmp` (function, line 48) `int kstrncmp(const char *a, const char *b, unsigned long n)`
  - `kstrchr` (function, line 53) `char *kstrchr(const char *s, int c)`
  - `kstrstr` (function, line 58) `char *kstrstr(const char *hay, const char *ndl)`
  - `kmemcpy` (function, line 84) `NO_LOOP_IDIOM void *kmemcpy(void *dst, const void *src, unsigned long n)`
  - `kmemset` (function, line 95) `NO_LOOP_IDIOM void *kmemset(void *dst, int c, unsigned long n)`
  - `kmemcmp` (function, line 105) `int kmemcmp(const void *a, const void *b, unsigned long n)`
  - `kmemmove` (function, line 111) `NO_LOOP_IDIOM void *kmemmove(void *dst, const void *src, unsigned long n)`
  - `memcpy` (function, line 123) `void *memcpy(void *dst, const void *src, unsigned long n)`
  - `memmove` (function, line 127) `void *memmove(void *dst, const void *src, unsigned long n)`
  - `memset` (function, line 131) `void *memset(void *dst, int c, unsigned long n)`
  - `memcmp` (function, line 135) `int memcmp(const void *a, const void *b, unsigned long n)`
  - `katol` (function, line 139) `long katol(const char *s)`
  - `NO_LOOP_IDIOM` (macro, line 69) `#define NO_LOOP_IDIOM`
  - `NO_LOOP_IDIOM` (macro, line 71) `#define NO_LOOP_IDIOM`
  - `BULK_MIN` (macro, line 77) `#define BULK_MIN`
  - `BYTE_LANES` (macro, line 79) `#define BYTE_LANES`

## kernel/symtab.c
- Layer: utility
- Language: c
- Symbols:
  - `k_register_symbol` (function, line 10) `void k_register_symbol(const char *name, void *addr)`
  - `ksym_resolve` (function, line 18) `void *ksym_resolve(const char *name)`
  - `kprog_slot` (function, line 34) `KProg *kprog_slot(const char *name)`
  - `kprog_lookup` (function, line 42) `KProg *kprog_lookup(const char *name)`
  - `k_register_program` (function, line 49) `void k_register_program(const char *name, prog_entry_t entry)`
  - `k_register_process` (function, line 57) `void k_register_process(const char *name, void *proc_entry)`
  - `k_spawn` (function, line 65) `int k_spawn(const char *name, int argc, char **argv)`

## kernel/sync.c
- Doc: Blocking synchronization primitives (roadmap Phase 3.1).
- Layer: utility
- Language: c
- Symbols:
  - `wq_init` (function, line 29) `void wq_init(wait_queue_t *q)`
  - `sleep_on` (function, line 35) `void sleep_on(wait_queue_t *q)`
  - `wake_up` (function, line 56) `int wake_up(wait_queue_t *q)`
  - `wake_up_all` (function, line 72) `int wake_up_all(wait_queue_t *q)`
  - `mutex_init` (function, line 78) `void mutex_init(mutex_t *m)`
  - `pi_valid` (function, line 95) `static int pi_valid(int pid)`
  - `pi_set_base` (function, line 101) `void pi_set_base(int pid, int prio)`
  - `pi_get_eff` (function, line 110) `int pi_get_eff(int pid)`
  - `pi_recompute` (function, line 115) `static void pi_recompute(int pid)`
  - `pi_boost` (function, line 126) `static void pi_boost(int waiter, int owner)`
  - `mutex_lock` (function, line 152) `void mutex_lock(mutex_t *m)`
  - `mutex_trylock` (function, line 172) `int mutex_trylock(mutex_t *m)`
  - `mutex_unlock` (function, line 188) `void mutex_unlock(mutex_t *m)`
  - `sem_init` (function, line 209) `void sem_init(sem_t *s, int value)`
  - `sem_wait` (function, line 215) `void sem_wait(sem_t *s)`
  - `sem_post` (function, line 229) `void sem_post(sem_t *s)`
  - `cond_init` (function, line 237) `void cond_init(cond_t *c)`
  - `cond_wait` (function, line 241) `void cond_wait(cond_t *c, mutex_t *m)`
  - `cond_signal` (function, line 247) `void cond_signal(cond_t *c)`
  - `cond_broadcast` (function, line 251) `void cond_broadcast(cond_t *c)`
  - `rwlock_init` (function, line 255) `void rwlock_init(rwlock_t *rw)`
  - `rwlock_read_trylock` (function, line 263) `int rwlock_read_trylock(rwlock_t *rw)`
  - `rwlock_write_trylock` (function, line 277) `int rwlock_write_trylock(rwlock_t *rw)`
  - `rwlock_read_lock` (function, line 289) `void rwlock_read_lock(rwlock_t *rw)`
  - `rwlock_read_unlock` (function, line 296) `void rwlock_read_unlock(rwlock_t *rw)`
  - `rwlock_write_lock` (function, line 306) `void rwlock_write_lock(rwlock_t *rw)`
  - `rwlock_write_unlock` (function, line 328) `void rwlock_write_unlock(rwlock_t *rw)`
  - `t_cur_pid` (variable, line 26) `extern int t_cur_pid;`
- Depends on: `headers/sync.h`


Next: [KB_kernel_p5.md](KB_kernel_p5.md)

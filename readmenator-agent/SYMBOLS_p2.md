# Symbols (page 2 of 33)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `syscall_trace_verbose_set` | function | `arch/arm64/process.c:97` | `void syscall_trace_verbose_set(int on)` |
| `tlb_shootdown_count` | function | `arch/arm64/process.c:101` | `unsigned long tlb_shootdown_count(void)` |
| `tlb_shootdown_timeouts` | function | `arch/arm64/process.c:102` | `unsigned long tlb_shootdown_timeouts(void)` |
| `tls_free_fd` | function | `arch/arm64/process.c:118` | `void tls_free_fd(int fd)` |
| `vga_gfx_ran_set` | function | `arch/arm64/process.c:20` | `void vga_gfx_ran_set(int on)` |
| `arm64_ramdisk` | function | `arch/arm64/ramdisk.S:7` | `` |
| `arm64_ramdisk_end` | function | `arch/arm64/ramdisk.S:9` | `` |
| `_start` | function | `arch/arm64/start.S:12` | `` |
| `arm64_mmu_on` | function | `arch/arm64/start.S:85` | `` |
| `arm64_switch` | function | `arch/arm64/start.S:292` | `` |
| `arm64_user_enter` | function | `arch/arm64/start.S:221` | `` |
| `arm64_user_ksp` | function | `arch/arm64/start.S:329` | `` |
| `arm64_user_leave` | function | `arch/arm64/start.S:276` | `` |
| `arm64_user_resume` | function | `arch/arm64/start.S:250` | `` |
| `arm64_vectors` | function | `arch/arm64/start.S:348` | `` |
| `at_el1` | function | `arch/arm64/start.S:57` | `` |
| `fault_entry` | function | `arch/arm64/start.S:333` | `` |
| `irq_entry` | function | `arch/arm64/start.S:153` | `` |
| `park` | function | `arch/arm64/start.S:78` | `` |
| `user_irq_entry` | function | `arch/arm64/start.S:211` | `` |
| `user_sync_entry` | function | `arch/arm64/start.S:202` | `` |
| `EXIT_KILLED` | macro | `arch/arm64/task.c:25` | `#define EXIT_KILLED` |
| `E_AGAIN` | macro | `arch/arm64/task.c:28` | `#define E_AGAIN` |
| `E_NOMEM` | macro | `arch/arm64/task.c:29` | `#define E_NOMEM` |
| `E_PERM` | macro | `arch/arm64/task.c:26` | `#define E_PERM` |
| `E_SRCH` | macro | `arch/arm64/task.c:27` | `#define E_SRCH` |
| `KEY_CTRL_C` | macro | `arch/arm64/task.c:30` | `#define KEY_CTRL_C` |
| `KSTACK_ALIGN` | macro | `arch/arm64/task.c:21` | `#define KSTACK_ALIGN` |
| `KSTACK_MARK` | macro | `arch/arm64/task.c:24` | `#define KSTACK_MARK` |
| `SHELL_NAME` | macro | `arch/arm64/task.c:31` | `#define SHELL_NAME` |
| `arch_wait` | function | `arch/arm64/task.c:165` | `void arch_wait(void)` |
| `arm64_alive` | function | `arch/arm64/task.c:40` | `int arm64_alive(int pid)` |
| `arm64_check_interrupt` | function | `arch/arm64/task.c:239` | `void arm64_check_interrupt(void)` |
| `arm64_cwd_changed` | function | `arch/arm64/task.c:298` | `void arm64_cwd_changed(void)` |
| `arm64_desktop_turn` | function | `arch/arm64/task.c:154` | `void arm64_desktop_turn(void)` |
| `arm64_end_group` | function | `arch/arm64/task.c:182` | `void arm64_end_group(int group, int code, int exited)` |
| `arm64_futex_wake` | function | `arch/arm64/task.c:205` | `int arm64_futex_wake(unsigned long addr, int most)` |
| `arm64_graphics_claim` | function | `arch/arm64/task.c:49` | `int arm64_graphics_claim(void)` |
| `arm64_graphics_mine` | function | `arch/arm64/task.c:45` | `int arm64_graphics_mine(void)` |
| `arm64_graphics_release` | function | `arch/arm64/task.c:61` | `void arm64_graphics_release(void)` |
| `arm64_group_others` | function | `arch/arm64/task.c:175` | `int arm64_group_others(void)` |
| `arm64_program_end` | function | `arch/arm64/task.c:287` | `int arm64_program_end(int code)` |
| `arm64_reap` | function | `arch/arm64/task.c:418` | `int arm64_reap(int pid, int forked, int *code, int *exited)` |
| `arm64_slot_cancel` | function | `arch/arm64/task.c:382` | `void arm64_slot_cancel(int pid)` |
| `arm64_slot_new` | function | `arch/arm64/task.c:349` | `int arm64_slot_new(const char *name)` |
| `arm64_slot_start` | function | `arch/arm64/task.c:388` | `void arm64_slot_start(int pid)` |
| `arm64_task_alone` | function | `arch/arm64/task.c:114` | `int arm64_task_alone(void)` |
| `arm64_task_exit` | function | `arch/arm64/task.c:198` | `void arm64_task_exit(int code, int whole_program)` |
| `arm64_task_first` | function | `arch/arm64/task.c:307` | `void arm64_task_first(void)` |
| `arm64_task_has_terminal` | function | `arch/arm64/task.c:486` | `int arm64_task_has_terminal(void)` |
| `arm64_task_wait` | function | `arch/arm64/task.c:494` | `int arm64_task_wait(int pid, const char *redirect)` |
| `arm64_tasks_init` | function | `arch/arm64/task.c:76` | `void arm64_tasks_init(void)` |
| `arm64_terminal_signal` | function | `arch/arm64/task.c:246` | `void arm64_terminal_signal(int group, int sig)` |
| `arm64_user_exit` | function | `arch/arm64/task.c:192` | `void arm64_user_exit(int code)` |
| `bury` | function | `arch/arm64/task.c:342` | `static void bury(void)` |
| `do_kill` | function | `arch/arm64/task.c:464` | `int do_kill(int pid)` |
| `do_setpgid` | function | `arch/arm64/task.c:468` | `int do_setpgid(int pid, int pgid)` |
| `end_foreground` | function | `arch/arm64/task.c:232` | `static void end_foreground(int code)` |
| `end_task` | function | `arch/arm64/task.c:457` | `static int end_task(int pid, int code)` |
| `group_finish` | function | `arch/arm64/task.c:263` | `static int group_finish(int code)` |
| `interrupt_waiting` | function | `arch/arm64/task.c:222` | `static int interrupt_waiting(void)` |
| `next_ready` | function | `arch/arm64/task.c:104` | `static int next_ready(void)` |
| `proc_get` | function | `arch/arm64/task.c:88` | `proc_t *proc_get(int pid)` |
| `proc_spawn_elf` | function | `arch/arm64/task.c:392` | `int proc_spawn_elf(const char *name, void *data, unsigned size, int argc, char **argv)` |
| `schedule` | function | `arch/arm64/task.c:150` | `void schedule(void)` |
| `shell_nchildren` | function | `arch/arm64/task.c:432` | `int shell_nchildren(void)` |
| `shell_reap_nb` | function | `arch/arm64/task.c:441` | `int shell_reap_nb(int *pid_out, int *code_out)` |
| `shell_reap_one` | function | `arch/arm64/task.c:449` | `int shell_reap_one(int pid, int *code_out)` |
| `signal_send_pgrp` | function | `arch/arm64/task.c:476` | `int signal_send_pgrp(int pgid, int sig)` |
| `slot_free` | function | `arch/arm64/task.c:334` | `static void slot_free(int pid)` |
| `spawn_execute` | function | `arch/arm64/task.c:521` | `int spawn_execute(const char *resolved, const char *redirect, unsigned char *data,               ...` |
| `tasks` | macro | `arch/arm64/task.c:34` | `#define tasks` |
| `thread_gone` | function | `arch/arm64/task.c:253` | `static void thread_gone(task_t *t)` |
| `vga_mode_is_active` | function | `arch/arm64/task.c:38` | `int vga_mode_is_active(void)` |
| `vga_mode_set` | function | `arch/arm64/task.c:37` | `void vga_mode_set(int on)` |
| `wake_due` | function | `arch/arm64/task.c:94` | `static void wake_due(void)` |
| `yield` | function | `arch/arm64/task.c:120` | `void yield(void)` |
| `ARM64_TASK_H` | macro | `arch/arm64/task.h:4` | `#define ARM64_TASK_H` |
| `FIRST_TASK` | macro | `arch/arm64/task.h:11` | `#define FIRST_TASK` |
| `KILL_CODE` | macro | `arch/arm64/task.h:15` | `#define KILL_CODE(k)` |
| `KILL_MARK` | macro | `arch/arm64/task.h:14` | `#define KILL_MARK` |
| `KSTACK_BYTES` | macro | `arch/arm64/task.h:12` | `#define KSTACK_BYTES` |
| `arm64_alive` | function | `arch/arm64/task.h:61` | `int arm64_alive(int pid);` |
| `arm64_end_group` | function | `arch/arm64/task.h:72` | `void arm64_end_group(int group, int code, int exited);` |
| `arm64_futex_wake` | function | `arch/arm64/task.h:74` | `int arm64_futex_wake(unsigned long addr, int most);` |
| `arm64_group_others` | function | `arch/arm64/task.h:76` | `int arm64_group_others(void);` |
| `arm64_reap` | function | `arch/arm64/task.h:70` | `int arm64_reap(int pid, int forked, int *code, int *exited);` |
| `arm64_slot_cancel` | function | `arch/arm64/task.h:66` | `void arm64_slot_cancel(int pid);` |
| `arm64_slot_new` | function | `arch/arm64/task.h:65` | `int arm64_slot_new(const char *name);` |
| `arm64_slot_start` | function | `arch/arm64/task.h:67` | `void arm64_slot_start(int pid);` |
| `arm64_tasks` | variable | `arch/arm64/task.h:54` | `extern task_t arm64_tasks[MAX_PROCS];` |
| `task_group` | function | `arch/arm64/task.h:56` | `static inline int task_group(void)` |
| `task_t` | struct | `arch/arm64/task.h:17` | `` |
| `ARGV_BYTES_MAX` | macro | `arch/arm64/user.c:72` | `#define ARGV_BYTES_MAX` |
| `ARGV_COUNT_MAX` | macro | `arch/arm64/user.c:73` | `#define ARGV_COUNT_MAX` |
| `AUX_PAIRS` | macro | `arch/arm64/user.c:74` | `#define AUX_PAIRS` |
| `DESC_ADDR` | macro | `arch/arm64/user.c:48` | `#define DESC_ADDR` |
| `DESC_AF` | macro | `arch/arm64/user.c:53` | `#define DESC_AF` |
| `DESC_ATTR` | macro | `arch/arm64/user.c:49` | `#define DESC_ATTR(i)` |
| `DESC_BLOCK` | macro | `arch/arm64/user.c:47` | `#define DESC_BLOCK` |
| `DESC_BORROWED` | macro | `arch/arm64/user.c:58` | `#define DESC_BORROWED` |
| `DESC_EL0` | macro | `arch/arm64/user.c:50` | `#define DESC_EL0` |
| `DESC_INNER` | macro | `arch/arm64/user.c:52` | `#define DESC_INNER` |
| `DESC_PAGE` | macro | `arch/arm64/user.c:46` | `#define DESC_PAGE` |
| `DESC_PXN` | macro | `arch/arm64/user.c:54` | `#define DESC_PXN` |
| `DESC_RO` | macro | `arch/arm64/user.c:51` | `#define DESC_RO` |
| `DESC_TABLE` | macro | `arch/arm64/user.c:45` | `#define DESC_TABLE` |
| `DESC_UXN` | macro | `arch/arm64/user.c:55` | `#define DESC_UXN` |
| `EC_DATA_ABORT` | macro | `arch/arm64/user.c:63` | `#define EC_DATA_ABORT` |
| `EC_ILLEGAL` | macro | `arch/arm64/user.c:60` | `#define EC_ILLEGAL` |
| `EC_INSN_ABORT` | macro | `arch/arm64/user.c:62` | `#define EC_INSN_ABORT` |
| `EC_SVC` | macro | `arch/arm64/user.c:61` | `#define EC_SVC` |
| `EM_AARCH64` | macro | `arch/arm64/user.c:66` | `#define EM_AARCH64` |
| `ESR_WNR` | macro | `arch/arm64/user.c:64` | `#define ESR_WNR` |
| `E_ACCES` | macro | `arch/arm64/user.c:77` | `#define E_ACCES` |
| `E_INVAL` | macro | `arch/arm64/user.c:78` | `#define E_INVAL` |
| `E_NOMEM` | macro | `arch/arm64/user.c:76` | `#define E_NOMEM` |
| `Elf64_Phdr` | struct | `arch/arm64/user.c:81` | `` |
| `GB` | macro | `arch/arm64/user.c:21` | `#define GB` |
| `HIGH_END` | macro | `arch/arm64/user.c:35` | `#define HIGH_END` |
| `HIGH_GB` | macro | `arch/arm64/user.c:30` | `#define HIGH_GB` |
| `HIGH_START` | macro | `arch/arm64/user.c:34` | `#define HIGH_START` |
| `LOW_END` | macro | `arch/arm64/user.c:25` | `#define LOW_END` |
| `LOW_START` | macro | `arch/arm64/user.c:24` | `#define LOW_START` |
| `MB2` | macro | `arch/arm64/user.c:22` | `#define MB2` |
| `PF_R` | macro | `arch/arm64/user.c:71` | `#define PF_R` |
| `PF_W` | macro | `arch/arm64/user.c:70` | `#define PF_W` |
| `PF_X` | macro | `arch/arm64/user.c:69` | `#define PF_X` |
| `PIE_BASE` | macro | `arch/arm64/user.c:27` | `#define PIE_BASE` |
| `PT_INTERP` | macro | `arch/arm64/user.c:68` | `#define PT_INTERP` |
| `PT_LOAD` | macro | `arch/arm64/user.c:67` | `#define PT_LOAD` |
| `REGIONS_MAX` | macro | `arch/arm64/user.c:96` | `#define REGIONS_MAX` |
| `STACK_BYTES` | macro | `arch/arm64/user.c:36` | `#define STACK_BYTES` |
| `STACK_GUARD` | macro | `arch/arm64/user.c:39` | `#define STACK_GUARD` |
| `STACK_TOP` | macro | `arch/arm64/user.c:37` | `#define STACK_TOP` |
| `SURFACE_END` | macro | `arch/arm64/user.c:33` | `#define SURFACE_END` |
| `SURFACE_START` | macro | `arch/arm64/user.c:32` | `#define SURFACE_START` |
| `TABLE_ENTRIES` | macro | `arch/arm64/user.c:20` | `#define TABLE_ENTRIES` |
| `UPROT_FILE` | macro | `arch/arm64/user.c:43` | `#define UPROT_FILE` |
| `arm64_space_current` | function | `arch/arm64/user.c:159` | `uspace_t *arm64_space_current(void)` |
| `arm64_space_delete` | function | `arch/arm64/user.c:509` | `void arm64_space_delete(uspace_t *sp)` |
| `arm64_space_empty_shell` | function | `arch/arm64/user.c:502` | `void arm64_space_empty_shell(void)` |
| `arm64_space_fork` | function | `arch/arm64/user.c:485` | `uspace_t *arm64_space_fork(void)` |
| `arm64_space_new` | function | `arch/arm64/user.c:144` | `uspace_t *arm64_space_new(void)` |
| `arm64_space_share` | function | `arch/arm64/user.c:154` | `uspace_t *arm64_space_share(uspace_t *sp)` |
| `arm64_space_shell` | function | `arch/arm64/user.c:140` | `uspace_t *arm64_space_shell(void)` |
| `arm64_space_use` | function | `arch/arm64/user.c:165` | `void arm64_space_use(uspace_t *sp)` |
| `arm64_user_brk` | function | `arch/arm64/user.c:369` | `long arm64_user_brk(unsigned long end)` |
| `arm64_user_data_max` | function | `arch/arm64/user.c:277` | `void arm64_user_data_max(unsigned long bytes)` |
| `arm64_user_discard` | function | `arch/arm64/user.c:358` | `long arm64_user_discard(unsigned long addr, unsigned long len)` |
| `arm64_user_irq` | function | `arch/arm64/user.c:723` | `void arm64_user_irq(arm64_frame_t *f)` |
| `arm64_user_map` | function | `arch/arm64/user.c:304` | `long arm64_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed)` |
| `arm64_user_mark_file` | function | `arch/arm64/user.c:351` | `void arm64_user_mark_file(unsigned long addr)` |
| `arm64_user_owns` | function | `arch/arm64/user.c:688` | `int arm64_user_owns(unsigned long va)` |
| `arm64_user_poke` | function | `arch/arm64/user.c:382` | `int arm64_user_poke(unsigned long va, const void *src, unsigned long len)` |
| `arm64_user_protect` | function | `arch/arm64/user.c:327` | `long arm64_user_protect(unsigned long addr, unsigned long len, unsigned prot)` |
| `arm64_user_stack` | function | `arch/arm64/user.c:649` | `unsigned long arm64_user_stack(int argc, char **argv, char **envp)` |
| `arm64_user_sync` | function | `arch/arm64/user.c:699` | `void arm64_user_sync(arm64_frame_t *f, unsigned long esr, unsigned long far)` |
| `arm64_user_tables` | function | `arch/arm64/user.c:135` | `void arm64_user_tables(unsigned long *l1)` |
| `arm64_user_unmap` | function | `arch/arm64/user.c:288` | `long arm64_user_unmap(unsigned long addr, unsigned long len)` |
| `arm64_user_writable` | function | `arch/arm64/user.c:414` | `int arm64_user_writable(unsigned long p, unsigned long len)` |
| `build_stack` | function | `arch/arm64/user.c:612` | `static unsigned long build_stack(int argc, char **argv, int nenv, const char *const *env)` |
| `copy_pages` | function | `arch/arm64/user.c:452` | `static int copy_pages(unsigned long *to, const unsigned long *from)` |
| `copy_tables` | function | `arch/arm64/user.c:471` | `static int copy_tables(unsigned long *to, const unsigned long *from, int low)` |
| `data_allowed` | function | `arch/arm64/user.c:265` | `static int data_allowed(unsigned long more)` |
| `in_window` | function | `arch/arm64/user.c:172` | `static int in_window(unsigned long start, unsigned long end)` |
| `k_exec_user` | function | `arch/arm64/user.c:664` | `int k_exec_user(void *entry, int argc, char **argv)` |
| `load_exec_elf` | function | `arch/arm64/user.c:561` | `void *load_exec_elf(void *data, unsigned size)` |
| `load_refuse` | function | `arch/arm64/user.c:518` | `static void *load_refuse(const char *why)` |
| `load_segment` | function | `arch/arm64/user.c:526` | `static int load_segment(const unsigned char *data, unsigned size, const Elf64_Phdr *ph,          ...` |
| `low_slot` | function | `arch/arm64/user.c:87` | `static int low_slot(unsigned long va)` |
| `map_surfaces` | function | `arch/arm64/user.c:546` | `static int map_surfaces(void)` |
| `page_at` | function | `arch/arm64/user.c:216` | `static unsigned char *page_at(unsigned long va, unsigned prot)` |
| `page_drop` | function | `arch/arm64/user.c:229` | `static void page_drop(unsigned long va)` |
| `pte_bits` | function | `arch/arm64/user.c:195` | `static unsigned long pte_bits(unsigned prot)` |
| `pte_of` | function | `arch/arm64/user.c:179` | `static unsigned long *pte_of(unsigned long va, int create)` |
| `push_string` | function | `arch/arm64/user.c:603` | `static unsigned long push_string(unsigned long *sp, const char *s)` |
| `range_free` | function | `arch/arm64/user.c:281` | `static int range_free(unsigned long start, unsigned long end)` |
| `region_add` | function | `arch/arm64/user.c:239` | `static int region_add(unsigned long start, unsigned long end, unsigned prot)` |
| `region_at` | function | `arch/arm64/user.c:207` | `static uregion_t *region_at(unsigned long va)` |
| `regions_split` | function | `arch/arm64/user.c:250` | `static int regions_split(unsigned long start, unsigned long end)` |
| `space_free` | function | `arch/arm64/user.c:433` | `static void space_free(void)` |
| `space_tables` | function | `arch/arm64/user.c:125` | `static void space_tables(uspace_t *sp, unsigned long *l1)` |
| `tlb_flush_page` | function | `arch/arm64/user.c:203` | `static void tlb_flush_page(unsigned long va)` |
| `uregion_t` | struct | `arch/arm64/user.c:92` | `` |
| `user_fault` | function | `arch/arm64/user.c:692` | `static void user_fault(const arm64_frame_t *f, unsigned long esr, unsigned long far, int code)` |
| `user_range_ok` | function | `arch/arm64/user.c:404` | `int user_range_ok(unsigned long p, unsigned long len)` |
| `user_str_ok` | function | `arch/arm64/user.c:423` | `int user_str_ok(unsigned long p, unsigned long maxlen)` |
| `uspace` | struct | `arch/arm64/user.c:101` | `` |
| `ARM64_USER_H` | macro | `arch/arm64/user.h:5` | `#define ARM64_USER_H` |
| `UEXIT_FAULT` | macro | `arch/arm64/user.h:21` | `#define UEXIT_FAULT` |
| `UEXIT_ILLEGAL` | macro | `arch/arm64/user.h:19` | `#define UEXIT_ILLEGAL` |
| `UEXIT_INTERRUPT` | macro | `arch/arm64/user.h:18` | `#define UEXIT_INTERRUPT` |
| `UEXIT_NO_MEMORY` | macro | `arch/arm64/user.h:20` | `#define UEXIT_NO_MEMORY` |
| `UPAGE` | macro | `arch/arm64/user.h:9` | `#define UPAGE` |
| `UPAGE_UP` | macro | `arch/arm64/user.h:10` | `#define UPAGE_UP(v)` |
| `UPROT_EXEC` | macro | `arch/arm64/user.h:14` | `#define UPROT_EXEC` |
| `UPROT_READ` | macro | `arch/arm64/user.h:12` | `#define UPROT_READ` |
| `UPROT_WRITE` | macro | `arch/arm64/user.h:13` | `#define UPROT_WRITE` |
| `arm64_check_interrupt` | function | `arch/arm64/user.h:74` | `void arm64_check_interrupt(void);` |
| `arm64_clear_tid` | function | `arch/arm64/user.h:135` | `void arm64_clear_tid(unsigned long addr);` |
| `arm64_clone` | function | `arch/arm64/user.h:125` | `long arm64_clone(const arm64_frame_t *f, unsigned long flags, unsigned long stack, unsigned long parent_tid...` |
| `arm64_cwd_changed` | function | `arch/arm64/user.h:139` | `void arm64_cwd_changed(void);` |
| `arm64_desktop_turn` | function | `arch/arm64/user.h:71` | `void arm64_desktop_turn(void);` |
| `arm64_exe_path` | function | `arch/arm64/user.h:137` | `const char *arm64_exe_path(void);` |
| `arm64_exec` | function | `arch/arm64/user.h:127` | `long arm64_exec(arm64_frame_t *f, const char *path, int argc, char **argv, char **envp);` |
| `arm64_files_drop` | function | `arch/arm64/user.h:98` | `void arm64_files_drop(int pid);` |
| `arm64_files_exec` | function | `arch/arm64/user.h:100` | `void arm64_files_exec(void);` |
| `arm64_files_fork` | function | `arch/arm64/user.h:96` | `int arm64_files_fork(int pid);` |
| `arm64_files_new` | function | `arch/arm64/user.h:95` | `int arm64_files_new(int pid);` |
| `arm64_files_share` | function | `arch/arm64/user.h:97` | `void arm64_files_share(int pid);` |
| `arm64_futex` | function | `arch/arm64/user.h:129` | `long arm64_futex(const unsigned long *a);` |
| `arm64_graphics_claim` | function | `arch/arm64/user.h:116` | `int arm64_graphics_claim(void);` |
| `arm64_graphics_release` | function | `arch/arm64/user.h:117` | `void arm64_graphics_release(void);` |
| `arm64_group_pid` | function | `arch/arm64/user.h:132` | `long arm64_group_pid(void);` |
| `arm64_kill` | function | `arch/arm64/user.h:130` | `long arm64_kill(long pid, long sig);` |
| `arm64_parent_pid` | function | `arch/arm64/user.h:134` | `long arm64_parent_pid(void);` |
| `arm64_program_begin` | function | `arch/arm64/user.h:79` | `void arm64_program_begin(const char *name);` |
| `arm64_program_end` | function | `arch/arm64/user.h:80` | `int arm64_program_end(int code);` |
| `arm64_space_current` | function | `arch/arm64/user.h:32` | `uspace_t *arm64_space_current(void);` |
| `arm64_space_delete` | function | `arch/arm64/user.h:36` | `void arm64_space_delete(uspace_t *sp);` |
| `arm64_space_empty_shell` | function | `arch/arm64/user.h:40` | `void arm64_space_empty_shell(void);` |
| `arm64_space_fork` | function | `arch/arm64/user.h:38` | `uspace_t *arm64_space_fork(void);` |
| `arm64_space_new` | function | `arch/arm64/user.h:31` | `uspace_t *arm64_space_new(void);` |
| `arm64_space_share` | function | `arch/arm64/user.h:35` | `uspace_t *arm64_space_share(uspace_t *sp);` |
| `arm64_space_shell` | function | `arch/arm64/user.h:30` | `uspace_t *arm64_space_shell(void);` |
| `arm64_space_use` | function | `arch/arm64/user.h:33` | `void arm64_space_use(uspace_t *sp);` |
| `arm64_switch` | function | `arch/arm64/user.h:119` | `void arm64_switch(unsigned long *save, unsigned long next);` |
| `arm64_syscall` | function | `arch/arm64/user.h:87` | `long arm64_syscall(arm64_frame_t *f);` |
| `arm64_syscall_finish` | function | `arch/arm64/user.h:92` | `void arm64_syscall_finish(int terminal);` |
| `arm64_syscall_start` | function | `arch/arm64/user.h:91` | `void arm64_syscall_start(int terminal);` |
| `arm64_task_alone` | function | `arch/arm64/user.h:108` | `int arm64_task_alone(void);` |
| `arm64_task_exit` | function | `arch/arm64/user.h:67` | `void arm64_task_exit(int code, int whole_program) __attribute__((noreturn));` |
| `arm64_task_first` | function | `arch/arm64/user.h:120` | `void arm64_task_first(void);` |
| `arm64_task_has_terminal` | function | `arch/arm64/user.h:112` | `int arm64_task_has_terminal(void);` |
| `arm64_task_wait` | function | `arch/arm64/user.h:110` | `int arm64_task_wait(int pid, const char *redirect);` |
| `arm64_tasks_init` | function | `arch/arm64/user.h:107` | `void arm64_tasks_init(void);` |
| `arm64_terminal_signal` | function | `arch/arm64/user.h:76` | `void arm64_terminal_signal(int group, int sig);` |
| `arm64_thread_id` | function | `arch/arm64/user.h:133` | `long arm64_thread_id(void);` |
| `arm64_user_brk` | function | `arch/arm64/user.h:47` | `long arm64_user_brk(unsigned long end);` |
| `arm64_user_data_max` | function | `arch/arm64/user.h:55` | `void arm64_user_data_max(unsigned long bytes);` |
| `arm64_user_enter` | function | `arch/arm64/user.h:142` | `long arm64_user_enter(unsigned long entry, unsigned long sp);` |
| `arm64_user_exit` | function | `arch/arm64/user.h:63` | `void arm64_user_exit(int code) __attribute__((noreturn));` |
| `arm64_user_ksp` | variable | `arch/arm64/user.h:121` | `extern unsigned long arm64_user_ksp;` |
| `arm64_user_leave` | function | `arch/arm64/user.h:144` | `void arm64_user_leave(long code) __attribute__((noreturn));` |
| `arm64_user_map` | function | `arch/arm64/user.h:48` | `long arm64_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed);` |
| `arm64_user_mark_file` | function | `arch/arm64/user.h:54` | `void arm64_user_mark_file(unsigned long addr);` |
| `arm64_user_out_ok` | function | `arch/arm64/user.h:102` | `int arm64_user_out_ok(unsigned long p, unsigned long len);` |
| `arm64_user_owns` | function | `arch/arm64/user.h:84` | `int arm64_user_owns(unsigned long va);` |
| `arm64_user_poke` | function | `arch/arm64/user.h:59` | `int arm64_user_poke(unsigned long va, const void *src, unsigned long len);` |
| `arm64_user_protect` | function | `arch/arm64/user.h:50` | `long arm64_user_protect(unsigned long addr, unsigned long len, unsigned prot);` |
| `arm64_user_resume` | function | `arch/arm64/user.h:143` | `long arm64_user_resume(const void *frame, unsigned long sp, unsigned long tls);` |
| `arm64_user_stack` | function | `arch/arm64/user.h:43` | `unsigned long arm64_user_stack(int argc, char **argv, char **envp);` |
| `arm64_user_tables` | function | `arch/arm64/user.h:25` | `void arm64_user_tables(unsigned long *l1);` |
| `arm64_user_unmap` | function | `arch/arm64/user.h:49` | `long arm64_user_unmap(unsigned long addr, unsigned long len);` |
| `arm64_user_writable` | function | `arch/arm64/user.h:57` | `int arm64_user_writable(unsigned long p, unsigned long len);` |
| `arm64_wait4` | function | `arch/arm64/user.h:128` | `long arm64_wait4(long pid, int *status, long options);` |
| `it` | function | `arch/arm64/user.h:114` | `* claim it (0 when another has it), give it back. */ int arm64_graphics_mine(void);` |
| `memory` | function | `arch/arm64/user.h:52` | `* limit writable memory (0 for none). */ long arm64_user_discard(unsigned long addr, unsigned long len);` |
| `uspace_t` | type_alias | `arch/arm64/user.h:29` | `typedef struct uspace uspace_t;` |
| `ap_gdt32` | function | `arch/x86/ap_entry.S:84` | `` |
| `ap_gdt32_end` | function | `arch/x86/ap_entry.S:91` | `` |
| `ap_gdt32_ptr` | function | `arch/x86/ap_entry.S:88` | `` |
| `ap_gdt64_ptr` | function | `arch/x86/ap_entry.S:93` | `` |
| `ap_lm` | function | `arch/x86/ap_entry.S:62` | `` |
| `ap_patch_slot` | function | `arch/x86/ap_entry.S:80` | `` |
| `ap_pm` | function | `arch/x86/ap_entry.S:39` | `` |
| `ap_stub_end` | function | `arch/x86/ap_entry.S:98` | `` |
| `ap_stub_start` | function | `arch/x86/ap_entry.S:21` | `` |
| `DISPI_BPP` | macro | `arch/x86/bochs_vbe.c:22` | `#define DISPI_BPP` |
| `DISPI_DATA_PORT` | macro | `arch/x86/bochs_vbe.c:11` | `#define DISPI_DATA_PORT` |
| `DISPI_ID_BASE` | macro | `arch/x86/bochs_vbe.c:18` | `#define DISPI_ID_BASE` |
| `DISPI_ID_MASK` | macro | `arch/x86/bochs_vbe.c:19` | `#define DISPI_ID_MASK` |
| `DISPI_INDEX_PORT` | macro | `arch/x86/bochs_vbe.c:10` | `#define DISPI_INDEX_PORT` |
| `DISPI_OFF` | macro | `arch/x86/bochs_vbe.c:20` | `#define DISPI_OFF` |
| `DISPI_ON_LINEAR` | macro | `arch/x86/bochs_vbe.c:21` | `#define DISPI_ON_LINEAR` |
| `DISPI_REG_BPP` | macro | `arch/x86/bochs_vbe.c:15` | `#define DISPI_REG_BPP` |
| `DISPI_REG_ENABLE` | macro | `arch/x86/bochs_vbe.c:16` | `#define DISPI_REG_ENABLE` |
| `DISPI_REG_ID` | macro | `arch/x86/bochs_vbe.c:12` | `#define DISPI_REG_ID` |
| `DISPI_REG_VIRT_W` | macro | `arch/x86/bochs_vbe.c:17` | `#define DISPI_REG_VIRT_W` |
| `DISPI_REG_XRES` | macro | `arch/x86/bochs_vbe.c:13` | `#define DISPI_REG_XRES` |
| `DISPI_REG_YRES` | macro | `arch/x86/bochs_vbe.c:14` | `#define DISPI_REG_YRES` |
| `bochs_vbe_present` | function | `arch/x86/bochs_vbe.c:34` | `int bochs_vbe_present(void)` |
| `bochs_vbe_set` | function | `arch/x86/bochs_vbe.c:49` | `int bochs_vbe_set(int w, int h, int *pitch)` |
| `dispi_read` | function | `arch/x86/bochs_vbe.c:29` | `static unsigned short dispi_read(unsigned short reg)` |
| `dispi_try` | function | `arch/x86/bochs_vbe.c:39` | `static int dispi_try(unsigned short w, unsigned short h, unsigned short bpp)` |
| `fail` | function | `arch/x86/boot/stage1.S:85` | `` |
| `halt` | function | `arch/x86/boot/stage1.S:88` | `` |
| `main` | function | `arch/x86/boot/stage1.S:28` | `` |
| `msg_no_lba` | function | `arch/x86/boot/stage1.S:107` | `` |
| `msg_read` | function | `arch/x86/boot/stage1.S:109` | `` |
| `no_extensions` | function | `arch/x86/boot/stage1.S:78` | `` |
| `normalize` | function | `arch/x86/boot/stage1.S:32` | `` |
| `puts` | function | `arch/x86/boot/stage1.S:93` | `` |
| `puts_done` | function | `arch/x86/boot/stage1.S:103` | `` |
| `puts_next` | function | `arch/x86/boot/stage1.S:97` | `` |
| `read_failed` | function | `arch/x86/boot/stage1.S:82` | `` |
| `a20_ready` | function | `arch/x86/boot/stage2.S:54` | `` |
| `chunk_copy` | function | `arch/x86/boot/stage2.S:139` | `` |
| `chunk_leave_pm` | function | `arch/x86/boot/stage2.S:152` | `` |
| `chunk_resume` | function | `arch/x86/boot/stage2.S:162` | `` |
| `chunk_sectors` | function | `arch/x86/boot/stage2.S:530` | `` |
| `chunk_size_ready` | function | `arch/x86/boot/stage2.S:95` | `` |
| `cpu_too_old` | function | `arch/x86/boot/stage2.S:310` | `` |
| `dest_addr` | function | `arch/x86/boot/stage2.S:534` | `` |
| `dma_uncache` | function | `arch/x86/boot/stage2.S:229` | `` |
| `enter_long_mode` | function | `arch/x86/boot/stage2.S:183` | `` |
| `fill_page_directory` | function | `arch/x86/boot/stage2.S:281` | `` |
| `fill_pt0_kernel` | function | `arch/x86/boot/stage2.S:237` | `` |
| `fill_pt0_low` | function | `arch/x86/boot/stage2.S:211` | `` |
| `fill_pt1_bss` | function | `arch/x86/boot/stage2.S:265` | `` |
| `fill_pt1_kernel` | function | `arch/x86/boot/stage2.S:256` | `` |
| `gdt32_end` | function | `arch/x86/boot/stage2.S:509` | `` |
| `gdt32_ptr` | function | `arch/x86/boot/stage2.S:510` | `` |
| `gdt32_start` | function | `arch/x86/boot/stage2.S:503` | `` |
| `gdt64_image` | function | `arch/x86/boot/stage2.S:515` | `` |
| `gdt64_ptr` | function | `arch/x86/boot/stage2.S:521` | `` |
| `halt` | function | `arch/x86/boot/stage2.S:319` | `` |
| `kaslr_dest` | function | `arch/x86/boot/stage2.S:536` | `` |
| `kaslr_pick` | function | `arch/x86/boot/stage2.S:466` | `` |
| `load_chunk` | function | `arch/x86/boot/stage2.S:90` | `` |
| `msg_cpu` | function | `arch/x86/boot/stage2.S:340` | `` |
| `msg_read` | function | `arch/x86/boot/stage2.S:338` | `` |
| `next_lba` | function | `arch/x86/boot/stage2.S:532` | `` |
| `piece_size_ready` | function | `arch/x86/boot/stage2.S:107` | `` |
| `puts` | function | `arch/x86/boot/stage2.S:324` | `` |
| `puts_done` | function | `arch/x86/boot/stage2.S:334` | `` |
| `puts_next` | function | `arch/x86/boot/stage2.S:328` | `` |
| `read_failed` | function | `arch/x86/boot/stage2.S:315` | `` |
| `read_piece` | function | `arch/x86/boot/stage2.S:102` | `` |
| `saved_gdtr` | function | `arch/x86/boot/stage2.S:525` | `` |
| `sectors_left` | function | `arch/x86/boot/stage2.S:528` | `` |
| `stage2_main` | function | `arch/x86/boot/stage2.S:39` | `` |
| `vbe_ok` | function | `arch/x86/boot/stage2.S:457` | `` |
| `vbe_probe` | function | `arch/x86/boot/stage2.S:353` | `` |
| `vbe_set_fail` | function | `arch/x86/boot/stage2.S:448` | `` |
| `vbe_try_bpp_ok` | function | `arch/x86/boot/stage2.S:423` | `` |
| `vbe_try_fail` | function | `arch/x86/boot/stage2.S:451` | `` |
| `vbe_try_mode` | function | `arch/x86/boot/stage2.S:392` | `` |
| `exec_enter` | function | `arch/x86/ctx_sw.S:273` | `` |
| `fork_trampoline` | function | `arch/x86/ctx_sw.S:233` | `` |
| `k_run_on_stack` | function | `arch/x86/ctx_sw.S:342` | `` |
| `resume_iretq` | function | `arch/x86/ctx_sw.S:302` | `` |
| `sched_park_capture` | function | `arch/x86/ctx_sw.S:70` | `` |
| `switch_save_only` | function | `arch/x86/ctx_sw.S:82` | `` |
| `switch_to` | function | `arch/x86/ctx_sw.S:91` | `` |
| `switch_to_notrap` | function | `arch/x86/ctx_sw.S:134` | `` |
| `user_trampoline` | function | `arch/x86/ctx_sw.S:221` | `` |
| `isr_common` | function | `arch/x86/isr_stubs.S:96` | `` |
| `isr_stub_table` | function | `arch/x86/isr_stubs.S:195` | `` |
| `tf_cs` | function | `arch/x86/isr_stubs.S:83` | `` |
| `tf_errcode` | function | `arch/x86/isr_stubs.S:88` | `` |
| `tf_r10` | function | `arch/x86/isr_stubs.S:76` | `` |
| `tf_r11` | function | `arch/x86/isr_stubs.S:77` | `` |
| `tf_r12` | function | `arch/x86/isr_stubs.S:78` | `` |
| `tf_r13` | function | `arch/x86/isr_stubs.S:79` | `` |
| `tf_r14` | function | `arch/x86/isr_stubs.S:80` | `` |
| `tf_r15` | function | `arch/x86/isr_stubs.S:81` | `` |
| `tf_r8` | function | `arch/x86/isr_stubs.S:74` | `` |
| `tf_r9` | function | `arch/x86/isr_stubs.S:75` | `` |
| `tf_rax` | function | `arch/x86/isr_stubs.S:67` | `` |
| `tf_rbp` | function | `arch/x86/isr_stubs.S:73` | `` |
| `tf_rbx` | function | `arch/x86/isr_stubs.S:68` | `` |
| `tf_rcx` | function | `arch/x86/isr_stubs.S:69` | `` |
| `tf_rdi` | function | `arch/x86/isr_stubs.S:72` | `` |
| `tf_rdx` | function | `arch/x86/isr_stubs.S:70` | `` |
| `tf_rflags` | function | `arch/x86/isr_stubs.S:84` | `` |
| `tf_rip` | function | `arch/x86/isr_stubs.S:82` | `` |
| `tf_rsi` | function | `arch/x86/isr_stubs.S:71` | `` |
| `tf_rsp` | function | `arch/x86/isr_stubs.S:85` | `` |
| `tf_ss` | function | `arch/x86/isr_stubs.S:86` | `` |
| `tf_vector` | function | `arch/x86/isr_stubs.S:87` | `` |
| `kstack_base` | function | `arch/x86/syscall_entry.S:52` | `` |
| `sc_top_save_addr` | function | `arch/x86/syscall_entry.S:55` | `` |
| `syscall_entry` | function | `arch/x86/syscall_entry.S:65` | `` |
| `syscall_kstack` | function | `arch/x86/syscall_entry.S:49` | `` |
| `tlb_nmi_entry` | function | `arch/x86/tlb_nmi.S:21` | `` |
| `COM1_POLLS` | macro | `boot/uefi_stub.c:214` | `#define COM1_POLLS` |
| `EFIABI` | macro | `boot/uefi_stub.c:49` | `#define EFIABI` |
| `EFIABI` | macro | `boot/uefi_stub.c:51` | `#define EFIABI` |
| `EFI_BUFFER_TOO_SMALL` | macro | `boot/uefi_stub.c:313` | `#define EFI_BUFFER_TOO_SMALL` |
| `EFI_FILE_MODE_READ` | macro | `boot/uefi_stub.c:312` | `#define EFI_FILE_MODE_READ` |
| `EFI_LOADER_DATA` | macro | `boot/uefi_stub.c:311` | `#define EFI_LOADER_DATA` |
| `EFI_SUCCESS` | macro | `boot/uefi_stub.c:54` | `#define EFI_SUCCESS` |
| `GOP_FORMAT_BGR` | macro | `boot/uefi_stub.c:368` | `#define GOP_FORMAT_BGR` |
| `UBOOT_EXIT_TRIES` | macro | `boot/uefi_stub.c:363` | `#define UBOOT_EXIT_TRIES` |
| `UBOOT_GDT` | macro | `boot/uefi_stub.c:370` | `#define UBOOT_GDT` |
| `UBOOT_KERN_SPAN` | macro | `boot/uefi_stub.c:369` | `#define UBOOT_KERN_SPAN` |
| `UBOOT_LOW_END` | macro | `boot/uefi_stub.c:362` | `#define UBOOT_LOW_END` |
| `UBOOT_LOW_START` | macro | `boot/uefi_stub.c:361` | `#define UBOOT_LOW_START` |
| `UBOOT_MAX_H` | macro | `boot/uefi_stub.c:367` | `#define UBOOT_MAX_H` |
| `UBOOT_MAX_W` | macro | `boot/uefi_stub.c:366` | `#define UBOOT_MAX_W` |
| `UBOOT_MIN_H` | macro | `boot/uefi_stub.c:365` | `#define UBOOT_MIN_H` |
| `UBOOT_MIN_W` | macro | `boot/uefi_stub.c:364` | `#define UBOOT_MIN_W` |
| `UEFI_KERNEL_MAX` | macro | `boot/uefi_stub.c:314` | `#define UEFI_KERNEL_MAX` |
| `above_kernel` | function | `boot/uefi_stub.c:466` | `static int above_kernel(const void *p)` |
| `boot_kernel` | function | `boot/uefi_stub.c:513` | `static void boot_kernel(unsigned long src, unsigned long len)` |
| `choose_mode` | function | `boot/uefi_stub.c:489` | `static void choose_mode(efi_gop *gop)` |
| `com1_putc` | function | `boot/uefi_stub.c:216` | `static void com1_putc(char c)` |
| `console_putc` | function | `boot/uefi_stub.c:226` | `static void console_putc(char c)` |
| `efi_block_io` | struct | `boot/uefi_stub.c:279` | `` |
| `efi_block_media` | struct | `boot/uefi_stub.c:289` | `` |
| `efi_boot_services` | struct | `boot/uefi_stub.c:127` | `` |
| `efi_config_table` | struct | `boot/uefi_stub.c:185` | `` |
| `efi_file` | type_alias | `boot/uefi_stub.c:322` | `typedef struct efi_file efi_file;` |
| `efi_file` | struct | `boot/uefi_stub.c:331` | `` |
| `efi_gop` | type_alias | `boot/uefi_stub.c:109` | `typedef struct efi_gop efi_gop;` |
| `efi_gop` | struct | `boot/uefi_stub.c:111` | `` |
| `efi_gop_mode` | struct | `boot/uefi_stub.c:101` | `` |
| `efi_gop_mode_info` | struct | `boot/uefi_stub.c:92` | `` |
| `efi_input_key` | struct | `boot/uefi_stub.c:64` | `` |
| `efi_loaded_image` | struct | `boot/uefi_stub.c:316` | `` |
| `efi_main` | function | `boot/uefi_stub.c:555` | `efi_status EFIABI efi_main(efi_handle image, efi_system_table *systab)` |
| `efi_mem_desc` | struct | `boot/uefi_stub.c:119` | `` |
| `efi_physical_addr` | type_alias | `boot/uefi_stub.c:37` | `typedef u64 efi_physical_addr;` |
| `efi_pixel_bitmask` | struct | `boot/uefi_stub.c:85` | `` |
| `efi_sfs` | struct | `boot/uefi_stub.c:345` | `` |
| `efi_simple_text_output` | type_alias | `boot/uefi_stub.c:68` | `typedef struct efi_simple_text_output efi_simple_text_output;` |
| `efi_simple_text_output` | struct | `boot/uefi_stub.c:72` | `` |
| `efi_status` | type_alias | `boot/uefi_stub.c:35` | `typedef uintn efi_status;` |
| `efi_system_table` | struct | `boot/uefi_stub.c:190` | `` |
| `efi_table_header` | struct | `boot/uefi_stub.c:56` | `` |
| `efi_virtual_addr` | type_alias | `boot/uefi_stub.c:38` | `typedef u64 efi_virtual_addr;` |
| `find_rsdp` | function | `boot/uefi_stub.c:385` | `static u64 find_rsdp(void)` |
| `halt_with` | function | `boot/uefi_stub.c:431` | `static void halt_with(const char *why)` |
| `leave_firmware` | function | `boot/uefi_stub.c:475` | `static int leave_firmware(efi_handle image)` |
| `put_hex` | function | `boot/uefi_stub.c:264` | `static void put_hex(u64 v)` |
| `put_number` | function | `boot/uefi_stub.c:253` | `static void put_number(uintn v)` |
| `puts_both` | function | `boot/uefi_stub.c:237` | `static void puts_both(const char *s)` |
| `puts_con` | function | `boot/uefi_stub.c:248` | `static void puts_con(const u16 *s)` |
| `range_is_ram` | function | `boot/uefi_stub.c:449` | `static int range_is_ram(u64 start, u64 end)` |
| `read_memory_map` | function | `boot/uefi_stub.c:438` | `static int read_memory_map(void)` |
| `u16` | type_alias | `boot/uefi_stub.c:30` | `typedef unsigned short u16;` |
| `u32` | type_alias | `boot/uefi_stub.c:29` | `typedef unsigned int u32;` |
| `u64` | type_alias | `boot/uefi_stub.c:27` | `typedef unsigned long long u64;` |
| `u8` | type_alias | `boot/uefi_stub.c:31` | `typedef unsigned char u8;` |
| `uintn` | type_alias | `boot/uefi_stub.c:34` | `typedef unsigned long uintn;` |
| `w_u16` | function | `boot/uefi_stub.c:409` | `static void w_u16(unsigned long addr, unsigned v)` |
| `w_u32` | function | `boot/uefi_stub.c:415` | `static void w_u32(unsigned long addr, unsigned long v)` |
| `w_u64` | function | `boot/uefi_stub.c:423` | `static void w_u64(unsigned long addr, unsigned long long v)` |
| `KSECTORS` | macro | `bootloader.c:19` | `#define KSECTORS` |
| `main` | function | `bootloader.c:21` | `void main(void)` |
| `AHCI_ABAR_INDEX` | macro | `drivers/ahci.c:41` | `#define AHCI_ABAR_INDEX` |
| `AHCI_ALL_ONES` | macro | `drivers/ahci.c:90` | `#define AHCI_ALL_ONES` |
| `AHCI_BOHC_BB` | macro | `drivers/ahci.c:58` | `#define AHCI_BOHC_BB` |
| `AHCI_BOHC_BOS` | macro | `drivers/ahci.c:56` | `#define AHCI_BOHC_BOS` |
| `AHCI_BOHC_OOS` | macro | `drivers/ahci.c:57` | `#define AHCI_BOHC_OOS` |
| `AHCI_CAP2_BOH` | macro | `drivers/ahci.c:55` | `#define AHCI_CAP2_BOH` |
| `AHCI_CAP_S64A` | macro | `drivers/ahci.c:51` | `#define AHCI_CAP_S64A` |
| `AHCI_CAP_SSS` | macro | `drivers/ahci.c:52` | `#define AHCI_CAP_SSS` |
| `AHCI_CH_BYTES` | macro | `drivers/ahci.c:111` | `#define AHCI_CH_BYTES` |
| `AHCI_CH_CFL_H2D` | macro | `drivers/ahci.c:113` | `#define AHCI_CH_CFL_H2D` |
| `AHCI_CH_PRDTL_SHIFT` | macro | `drivers/ahci.c:115` | `#define AHCI_CH_PRDTL_SHIFT` |
| `AHCI_CH_WRITE` | macro | `drivers/ahci.c:114` | `#define AHCI_CH_WRITE` |
| `AHCI_CLASS_BASE` | macro | `drivers/ahci.c:38` | `#define AHCI_CLASS_BASE` |
| `AHCI_CLASS_PI` | macro | `drivers/ahci.c:40` | `#define AHCI_CLASS_PI` |
| `AHCI_CLASS_SUB` | macro | `drivers/ahci.c:39` | `#define AHCI_CLASS_SUB` |
| `AHCI_CL_ALIGN` | macro | `drivers/ahci.c:104` | `#define AHCI_CL_ALIGN` |
| `AHCI_CL_BYTES` | macro | `drivers/ahci.c:103` | `#define AHCI_CL_BYTES` |
| `AHCI_CMD_CR` | macro | `drivers/ahci.c:82` | `#define AHCI_CMD_CR` |
| `AHCI_CMD_FR` | macro | `drivers/ahci.c:81` | `#define AHCI_CMD_FR` |
| `AHCI_CMD_FRE` | macro | `drivers/ahci.c:80` | `#define AHCI_CMD_FRE` |
| `AHCI_CMD_ICC_ACTIVE` | macro | `drivers/ahci.c:84` | `#define AHCI_CMD_ICC_ACTIVE` |
| `AHCI_CMD_ICC_MASK` | macro | `drivers/ahci.c:83` | `#define AHCI_CMD_ICC_MASK` |
| `AHCI_CMD_POD` | macro | `drivers/ahci.c:79` | `#define AHCI_CMD_POD` |
| `AHCI_CMD_ST` | macro | `drivers/ahci.c:77` | `#define AHCI_CMD_ST` |
| `AHCI_CMD_SUD` | macro | `drivers/ahci.c:78` | `#define AHCI_CMD_SUD` |
| `AHCI_CT_ALIGN` | macro | `drivers/ahci.c:108` | `#define AHCI_CT_ALIGN` |
| `AHCI_CT_BYTES` | macro | `drivers/ahci.c:107` | `#define AHCI_CT_BYTES` |
| `AHCI_CT_PRDT_OFF` | macro | `drivers/ahci.c:109` | `#define AHCI_CT_PRDT_OFF` |
| `AHCI_DMA_LIMIT_32` | macro | `drivers/ahci.c:142` | `#define AHCI_DMA_LIMIT_32` |
| `AHCI_FIS_ALIGN` | macro | `drivers/ahci.c:106` | `#define AHCI_FIS_ALIGN` |
| `AHCI_FIS_BYTES` | macro | `drivers/ahci.c:105` | `#define AHCI_FIS_BYTES` |
| `AHCI_FIS_BYTES_H2D` | macro | `drivers/ahci.c:121` | `#define AHCI_FIS_BYTES_H2D` |
| `AHCI_FIS_DEV_LBA` | macro | `drivers/ahci.c:120` | `#define AHCI_FIS_DEV_LBA` |
| `AHCI_FIS_H2D_CMD` | macro | `drivers/ahci.c:119` | `#define AHCI_FIS_H2D_CMD` |
| `AHCI_FIS_TYPE_H2D` | macro | `drivers/ahci.c:118` | `#define AHCI_FIS_TYPE_H2D` |
| `AHCI_GHC_AE` | macro | `drivers/ahci.c:53` | `#define AHCI_GHC_AE` |
| `AHCI_GHC_IE` | macro | `drivers/ahci.c:54` | `#define AHCI_GHC_IE` |
| `AHCI_IS_TFES` | macro | `drivers/ahci.c:89` | `#define AHCI_IS_TFES` |
| `AHCI_LBA48_LIMIT` | macro | `drivers/ahci.c:141` | `#define AHCI_LBA48_LIMIT` |
| `AHCI_MAX_PORTS` | macro | `drivers/ahci.c:60` | `#define AHCI_MAX_PORTS` |
| `AHCI_MAX_SECTORS` | macro | `drivers/ahci.c:138` | `#define AHCI_MAX_SECTORS` |
| `AHCI_PORT_BASE` | macro | `drivers/ahci.c:61` | `#define AHCI_PORT_BASE` |
| `AHCI_PORT_STRIDE` | macro | `drivers/ahci.c:62` | `#define AHCI_PORT_STRIDE` |
| `AHCI_PRD_BYTES` | macro | `drivers/ahci.c:110` | `#define AHCI_PRD_BYTES` |
| `AHCI_PRD_DBC_MASK` | macro | `drivers/ahci.c:116` | `#define AHCI_PRD_DBC_MASK` |
| `AHCI_PX_CI` | macro | `drivers/ahci.c:75` | `#define AHCI_PX_CI` |
| `AHCI_PX_CLB` | macro | `drivers/ahci.c:63` | `#define AHCI_PX_CLB` |
| `AHCI_PX_CLBU` | macro | `drivers/ahci.c:64` | `#define AHCI_PX_CLBU` |
| `AHCI_PX_CMD` | macro | `drivers/ahci.c:69` | `#define AHCI_PX_CMD` |
| `AHCI_PX_FB` | macro | `drivers/ahci.c:65` | `#define AHCI_PX_FB` |
| `AHCI_PX_FBU` | macro | `drivers/ahci.c:66` | `#define AHCI_PX_FBU` |

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)

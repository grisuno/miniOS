# Symbols (page 2 of 36)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `NET_FRAME_MAX` | macro | `arch/common/net_mmio.c:18` | `#define NET_FRAME_MAX` |
| `NET_FRAME_MIN` | macro | `arch/common/net_mmio.c:17` | `#define NET_FRAME_MIN` |
| `NET_F_MAC` | macro | `arch/common/net_mmio.c:11` | `#define NET_F_MAC` |
| `NET_F_STATUS` | macro | `arch/common/net_mmio.c:12` | `#define NET_F_STATUS` |
| `NET_HDR_LEGACY` | macro | `arch/common/net_mmio.c:24` | `#define NET_HDR_LEGACY` |
| `NET_HDR_MODERN` | macro | `arch/common/net_mmio.c:25` | `#define NET_HDR_MODERN` |
| `NET_LINK_UP` | macro | `arch/common/net_mmio.c:13` | `#define NET_LINK_UP` |
| `NET_QUEUE_RX` | macro | `arch/common/net_mmio.c:20` | `#define NET_QUEUE_RX` |
| `NET_QUEUE_TX` | macro | `arch/common/net_mmio.c:21` | `#define NET_QUEUE_TX` |
| `NET_RX_BUFS` | macro | `arch/common/net_mmio.c:14` | `#define NET_RX_BUFS` |
| `NET_TX_BUFS` | macro | `arch/common/net_mmio.c:15` | `#define NET_TX_BUFS` |
| `NET_TX_TMO_MS` | macro | `arch/common/net_mmio.c:19` | `#define NET_TX_TMO_MS` |
| `VERSION_LEGACY` | macro | `arch/common/net_mmio.c:22` | `#define VERSION_LEGACY` |
| `net_time_ms` | function | `arch/common/net_mmio.c:132` | `unsigned long net_time_ms(void)` |
| `tx_reap` | function | `arch/common/net_mmio.c:67` | `static void tx_reap(void)` |
| `vnet_counters` | function | `arch/common/net_mmio.c:121` | `void vnet_counters(unsigned int *t, unsigned int *r)` |
| `vnet_get_mac` | function | `arch/common/net_mmio.c:113` | `void vnet_get_mac(unsigned char out[6])` |
| `vnet_init` | function | `arch/common/net_mmio.c:34` | `int vnet_init(void)` |
| `vnet_iobase` | function | `arch/common/net_mmio.c:117` | `unsigned short vnet_iobase(void)` |
| `vnet_link_up` | function | `arch/common/net_mmio.c:126` | `int vnet_link_up(void)` |
| `vnet_poll` | function | `arch/common/net_mmio.c:101` | `void vnet_poll(void)` |
| `vnet_present` | function | `arch/common/net_mmio.c:62` | `int vnet_present(void)` |
| `vnet_send` | function | `arch/common/net_mmio.c:72` | `int vnet_send(const unsigned char *frame, unsigned len)` |
| `PORT_H` | macro | `arch/common/port.h:4` | `#define PORT_H` |
| `PORT_TICK_HZ` | macro | `arch/common/port.h:9` | `#define PORT_TICK_HZ` |
| `port_display_init` | function | `arch/common/port.h:42` | `int port_display_init(int width, int height);` |
| `port_entropy` | function | `arch/common/port.h:48` | `int port_entropy(void *out, unsigned long len);` |
| `port_fdt` | variable | `arch/common/port.h:25` | `extern const void *port_fdt;` |
| `port_firmware_stop` | function | `arch/common/port.h:22` | `void port_firmware_stop(int restart);` |
| `port_input_init` | function | `arch/common/port.h:45` | `int port_input_init(void);` |
| `port_input_poll` | function | `arch/common/port.h:50` | `void port_input_poll(void);` |
| `port_irq` | function | `arch/common/port.h:12` | `void port_irq(port_frame_t *f);` |
| `port_memory_init` | function | `arch/common/port.h:28` | `int port_memory_init(const void *fdt);` |
| `port_mmu_on` | function | `arch/common/port.h:29` | `void port_mmu_on(unsigned long table);` |
| `port_ram_bytes` | function | `arch/common/port.h:31` | `unsigned long port_ram_bytes(void);` |
| `port_rtc_seconds` | function | `arch/common/port.h:20` | `unsigned long port_rtc_seconds(void);` |
| `port_tick` | function | `arch/common/port.h:14` | `void port_tick(void);` |
| `port_tick_period` | function | `arch/common/port.h:16` | `unsigned long port_tick_period(void);` |
| `port_tick_start` | function | `arch/common/port.h:38` | `int port_tick_start(void);` |
| `port_timer_hz` | function | `arch/common/port.h:18` | `unsigned long port_timer_hz(void);` |
| `port_uart_init` | function | `arch/common/port.h:34` | `void port_uart_init(void);` |
| `EPERM_NOPROC` | macro | `arch/common/process.c:13` | `#define EPERM_NOPROC` |
| `ESRCH_NOPROC` | macro | `arch/common/process.c:14` | `#define ESRCH_NOPROC` |
| `acpi_report` | function | `arch/common/process.c:111` | `void acpi_report(void)` |
| `bootlog_report` | function | `arch/common/process.c:110` | `void bootlog_report(void)` |
| `do_group_exit` | function | `arch/common/process.c:73` | `void do_group_exit(int code)` |
| `do_proc_exit` | function | `arch/common/process.c:69` | `long do_proc_exit(long code)` |
| `elf_load` | function | `arch/common/process.c:42` | `void *elf_load(void *data, unsigned size, void **base_out)` |
| `elf_wants_process` | function | `arch/common/process.c:49` | `int elf_wants_process(const void *data, unsigned size)` |
| `gdb_dump_report` | function | `arch/common/process.c:109` | `void gdb_dump_report(unsigned long addr, unsigned long len)` |
| `gdb_regs_report` | function | `arch/common/process.c:108` | `void gdb_regs_report(int pid)` |
| `irqstat_report` | function | `arch/common/process.c:107` | `void irqstat_report(void)` |
| `k_run_rel` | function | `arch/common/process.c:54` | `int k_run_rel(prog_entry_t entry, int argc, char **argv)` |
| `kexit` | function | `arch/common/process.c:63` | `void kexit(int code)` |
| `kfd_override` | function | `arch/common/process.c:77` | `KFILE *kfd_override(int fd, KFILE *f)` |
| `kfd_put` | function | `arch/common/process.c:82` | `void kfd_put(KFILE *f)` |
| `kstack_report` | function | `arch/common/process.c:106` | `void kstack_report(void)` |
| `not_here` | function | `arch/common/process.c:100` | `static void not_here(const char *what)` |
| `sc_record_dump` | function | `arch/common/process.c:104` | `void sc_record_dump(int pid)` |
| `sched_idle_on_kernel_cr3` | function | `arch/common/process.c:33` | `int sched_idle_on_kernel_cr3(int cpu)` |
| `schedtop_report` | function | `arch/common/process.c:105` | `void schedtop_report(void)` |
| `signal_blocked_set` | function | `arch/common/process.c:86` | `int signal_blocked_set(uint64_t mask, uint64_t *oldmask)` |
| `signal_pending_current` | function | `arch/common/process.c:59` | `int signal_pending_current(void)` |
| `syscall_frame_current` | function | `arch/common/process.c:38` | `const syscall_frame_t *syscall_frame_current(void)` |
| `syscall_trace_enabled` | function | `arch/common/process.c:94` | `long syscall_trace_enabled(void)` |
| `syscall_trace_set` | function | `arch/common/process.c:92` | `void syscall_trace_set(int on)` |
| `syscall_trace_shown` | function | `arch/common/process.c:96` | `unsigned long syscall_trace_shown(void)` |
| `syscall_trace_verbose_enabled` | function | `arch/common/process.c:95` | `long syscall_trace_verbose_enabled(void)` |
| `syscall_trace_verbose_set` | function | `arch/common/process.c:93` | `void syscall_trace_verbose_set(int on)` |
| `tlb_shootdown_count` | function | `arch/common/process.c:97` | `unsigned long tlb_shootdown_count(void)` |
| `tlb_shootdown_timeouts` | function | `arch/common/process.c:98` | `unsigned long tlb_shootdown_timeouts(void)` |
| `tls_free_fd` | function | `arch/common/process.c:114` | `void tls_free_fd(int fd)` |
| `vga_gfx_ran_set` | function | `arch/common/process.c:20` | `void vga_gfx_ran_set(int on)` |
| `port_ramdisk` | function | `arch/common/ramdisk.S:7` | `` |
| `port_ramdisk_end` | function | `arch/common/ramdisk.S:9` | `` |
| `EXIT_KILLED` | macro | `arch/common/task.c:25` | `#define EXIT_KILLED` |
| `E_AGAIN` | macro | `arch/common/task.c:28` | `#define E_AGAIN` |
| `E_NOMEM` | macro | `arch/common/task.c:29` | `#define E_NOMEM` |
| `E_PERM` | macro | `arch/common/task.c:26` | `#define E_PERM` |
| `E_SRCH` | macro | `arch/common/task.c:27` | `#define E_SRCH` |
| `KEY_CTRL_C` | macro | `arch/common/task.c:30` | `#define KEY_CTRL_C` |
| `KSTACK_ALIGN` | macro | `arch/common/task.c:21` | `#define KSTACK_ALIGN` |
| `KSTACK_MARK` | macro | `arch/common/task.c:24` | `#define KSTACK_MARK` |
| `SHELL_NAME` | macro | `arch/common/task.c:31` | `#define SHELL_NAME` |
| `arch_proc_maps` | function | `arch/common/task.c:570` | `unsigned arch_proc_maps(char *buf, unsigned cap)` |
| `arch_wait` | function | `arch/common/task.c:171` | `void arch_wait(void)` |
| `bury` | function | `arch/common/task.c:360` | `static void bury(void)` |
| `do_kill` | function | `arch/common/task.c:487` | `int do_kill(int pid)` |
| `do_setpgid` | function | `arch/common/task.c:491` | `int do_setpgid(int pid, int pgid)` |
| `end_foreground` | function | `arch/common/task.c:238` | `static void end_foreground(int code)` |
| `end_task` | function | `arch/common/task.c:480` | `static int end_task(int pid, int code)` |
| `group_finish` | function | `arch/common/task.c:269` | `static int group_finish(int code)` |
| `idle_rest` | function | `arch/common/task.c:165` | `int idle_rest(int (*pending)(void))` |
| `interrupt_waiting` | function | `arch/common/task.c:228` | `static int interrupt_waiting(void)` |
| `io_event_nap` | function | `arch/common/task.c:560` | `void io_event_nap(unsigned seq)` |
| `io_event_post` | function | `arch/common/task.c:558` | `void io_event_post(void)` |
| `io_event_seq` | function | `arch/common/task.c:554` | `unsigned io_event_seq(void)` |
| `next_ready` | function | `arch/common/task.c:104` | `static int next_ready(void)` |
| `port_alive` | function | `arch/common/task.c:40` | `int port_alive(int pid)` |
| `port_check_interrupt` | function | `arch/common/task.c:245` | `void port_check_interrupt(void)` |
| `port_cwd_changed` | function | `arch/common/task.c:304` | `void port_cwd_changed(void)` |
| `port_desktop_turn` | function | `arch/common/task.c:154` | `void port_desktop_turn(void)` |
| `port_end_group` | function | `arch/common/task.c:188` | `void port_end_group(int group, int code, int exited)` |
| `port_futex_wake` | function | `arch/common/task.c:211` | `int port_futex_wake(unsigned long addr, int most)` |
| `port_graphics_claim` | function | `arch/common/task.c:49` | `int port_graphics_claim(void)` |
| `port_graphics_mine` | function | `arch/common/task.c:45` | `int port_graphics_mine(void)` |
| `port_graphics_release` | function | `arch/common/task.c:61` | `void port_graphics_release(void)` |
| `port_group_others` | function | `arch/common/task.c:181` | `int port_group_others(void)` |
| `port_program_end` | function | `arch/common/task.c:293` | `int port_program_end(int code)` |
| `port_reap` | function | `arch/common/task.c:441` | `int port_reap(int pid, int forked, int *code, int *exited)` |
| `port_slot_cancel` | function | `arch/common/task.c:402` | `void port_slot_cancel(int pid)` |
| `port_slot_new` | function | `arch/common/task.c:367` | `int port_slot_new(const char *name)` |
| `port_slot_start` | function | `arch/common/task.c:408` | `void port_slot_start(int pid)` |
| `port_task_alone` | function | `arch/common/task.c:114` | `int port_task_alone(void)` |
| `port_task_exit` | function | `arch/common/task.c:204` | `void port_task_exit(int code, int whole_program)` |
| `port_task_first` | function | `arch/common/task.c:313` | `void port_task_first(void)` |
| `port_task_has_terminal` | function | `arch/common/task.c:509` | `int port_task_has_terminal(void)` |
| `port_task_wait` | function | `arch/common/task.c:517` | `int port_task_wait(int pid, const char *redirect)` |
| `port_tasks_init` | function | `arch/common/task.c:76` | `void port_tasks_init(void)` |
| `port_terminal_signal` | function | `arch/common/task.c:252` | `void port_terminal_signal(int group, int sig)` |
| `port_user_exit` | function | `arch/common/task.c:198` | `void port_user_exit(int code)` |
| `proc_get` | function | `arch/common/task.c:88` | `proc_t *proc_get(int pid)` |
| `proc_spawn_elf` | function | `arch/common/task.c:412` | `int proc_spawn_elf(const char *name, void *data, unsigned size, int argc, char **argv)` |
| `schedule` | function | `arch/common/task.c:150` | `void schedule(void)` |
| `shell_nchildren` | function | `arch/common/task.c:455` | `int shell_nchildren(void)` |
| `shell_reap_nb` | function | `arch/common/task.c:464` | `int shell_reap_nb(int *pid_out, int *code_out)` |
| `shell_reap_one` | function | `arch/common/task.c:472` | `int shell_reap_one(int pid, int *code_out)` |
| `signal_send_pgrp` | function | `arch/common/task.c:499` | `int signal_send_pgrp(int pgid, int sig)` |
| `slot_free` | function | `arch/common/task.c:352` | `static void slot_free(int pid)` |
| `spawn_execute` | function | `arch/common/task.c:544` | `int spawn_execute(const char *resolved, const char *redirect, unsigned char *data,               ...` |
| `tasks` | macro | `arch/common/task.c:34` | `#define tasks` |
| `thread_gone` | function | `arch/common/task.c:259` | `static void thread_gone(task_t *t)` |
| `tick_nap` | function | `arch/common/task.c:565` | `void tick_nap(void)` |
| `vga_mode_is_active` | function | `arch/common/task.c:38` | `int vga_mode_is_active(void)` |
| `vga_mode_set` | function | `arch/common/task.c:37` | `void vga_mode_set(int on)` |
| `wake_due` | function | `arch/common/task.c:94` | `static void wake_due(void)` |
| `yield` | function | `arch/common/task.c:120` | `void yield(void)` |
| `FIRST_TASK` | macro | `arch/common/task.h:11` | `#define FIRST_TASK` |
| `KILL_CODE` | macro | `arch/common/task.h:15` | `#define KILL_CODE(k)` |
| `KILL_MARK` | macro | `arch/common/task.h:14` | `#define KILL_MARK` |
| `KSTACK_BYTES` | macro | `arch/common/task.h:12` | `#define KSTACK_BYTES` |
| `PORT_TASK_H` | macro | `arch/common/task.h:4` | `#define PORT_TASK_H` |
| `port_alive` | function | `arch/common/task.h:61` | `int port_alive(int pid);` |
| `port_end_group` | function | `arch/common/task.h:76` | `void port_end_group(int group, int code, int exited);` |
| `port_futex_wake` | function | `arch/common/task.h:78` | `int port_futex_wake(unsigned long addr, int most);` |
| `port_group_others` | function | `arch/common/task.h:80` | `int port_group_others(void);` |
| `port_reap` | function | `arch/common/task.h:70` | `int port_reap(int pid, int forked, int *code, int *exited);` |
| `port_slot_cancel` | function | `arch/common/task.h:66` | `void port_slot_cancel(int pid);` |
| `port_slot_new` | function | `arch/common/task.h:65` | `int port_slot_new(const char *name);` |
| `port_slot_start` | function | `arch/common/task.h:67` | `void port_slot_start(int pid);` |
| `port_tasks` | variable | `arch/common/task.h:54` | `extern task_t port_tasks[MAX_PROCS];` |
| `port_waitid` | function | `arch/common/task.h:73` | `long port_waitid(int idtype, long id, int options, int *pid_out, int *code_out, int *exited_out, int *uid_out);` |
| `task_group` | function | `arch/common/task.h:56` | `static inline int task_group(void)` |
| `task_t` | struct | `arch/common/task.h:17` | `` |
| `ARGV_BYTES_MAX` | macro | `arch/common/user.c:48` | `#define ARGV_BYTES_MAX` |
| `ARGV_COUNT_MAX` | macro | `arch/common/user.c:49` | `#define ARGV_COUNT_MAX` |
| `AUX_PAIRS` | macro | `arch/common/user.c:50` | `#define AUX_PAIRS` |
| `E_ACCES` | macro | `arch/common/user.c:53` | `#define E_ACCES` |
| `E_INVAL` | macro | `arch/common/user.c:54` | `#define E_INVAL` |
| `E_NOMEM` | macro | `arch/common/user.c:52` | `#define E_NOMEM` |
| `Elf64_Phdr` | struct | `arch/common/user.c:57` | `` |
| `GB` | macro | `arch/common/user.c:21` | `#define GB` |
| `HIGH_END` | macro | `arch/common/user.c:33` | `#define HIGH_END` |
| `HIGH_GB` | macro | `arch/common/user.c:28` | `#define HIGH_GB` |
| `HIGH_START` | macro | `arch/common/user.c:32` | `#define HIGH_START` |
| `LOW_END` | macro | `arch/common/user.c:25` | `#define LOW_END` |
| `LOW_START` | macro | `arch/common/user.c:24` | `#define LOW_START` |
| `MB2` | macro | `arch/common/user.c:22` | `#define MB2` |
| `PF_R` | macro | `arch/common/user.c:47` | `#define PF_R` |
| `PF_W` | macro | `arch/common/user.c:46` | `#define PF_W` |
| `PF_X` | macro | `arch/common/user.c:45` | `#define PF_X` |
| `PIE_BASE` | macro | `arch/common/user.c:27` | `#define PIE_BASE` |
| `PT_INTERP` | macro | `arch/common/user.c:44` | `#define PT_INTERP` |
| `PT_LOAD` | macro | `arch/common/user.c:43` | `#define PT_LOAD` |
| `REGIONS_MAX` | macro | `arch/common/user.c:72` | `#define REGIONS_MAX` |
| `STACK_BYTES` | macro | `arch/common/user.c:34` | `#define STACK_BYTES` |
| `STACK_GUARD` | macro | `arch/common/user.c:37` | `#define STACK_GUARD` |
| `STACK_TOP` | macro | `arch/common/user.c:35` | `#define STACK_TOP` |
| `SURFACE_END` | macro | `arch/common/user.c:31` | `#define SURFACE_END` |
| `SURFACE_START` | macro | `arch/common/user.c:30` | `#define SURFACE_START` |
| `TABLE_ENTRIES` | macro | `arch/common/user.c:20` | `#define TABLE_ENTRIES` |
| `UPROT_FILE` | macro | `arch/common/user.c:41` | `#define UPROT_FILE` |
| `build_stack` | function | `arch/common/user.c:576` | `static unsigned long build_stack(int argc, char **argv, int nenv, const char *const *env)` |
| `copy_pages` | function | `arch/common/user.c:417` | `static int copy_pages(unsigned long *to, const unsigned long *from)` |
| `copy_tables` | function | `arch/common/user.c:435` | `static int copy_tables(unsigned long *to, const unsigned long *from, int low)` |
| `data_allowed` | function | `arch/common/user.c:232` | `static int data_allowed(unsigned long more)` |
| `in_window` | function | `arch/common/user.c:147` | `static int in_window(unsigned long start, unsigned long end)` |
| `k_exec_user` | function | `arch/common/user.c:628` | `int k_exec_user(void *entry, int argc, char **argv)` |
| `load_exec_elf` | function | `arch/common/user.c:525` | `void *load_exec_elf(void *data, unsigned size)` |
| `load_refuse` | function | `arch/common/user.c:482` | `static void *load_refuse(const char *why)` |
| `load_segment` | function | `arch/common/user.c:490` | `static int load_segment(const unsigned char *data, unsigned size, const Elf64_Phdr *ph,          ...` |
| `low_slot` | function | `arch/common/user.c:63` | `static int low_slot(unsigned long va)` |
| `map_surfaces` | function | `arch/common/user.c:510` | `static int map_surfaces(void)` |
| `page_at` | function | `arch/common/user.c:183` | `static unsigned char *page_at(unsigned long va, unsigned prot)` |
| `page_drop` | function | `arch/common/user.c:196` | `static void page_drop(unsigned long va)` |
| `page_entry` | function | `arch/common/user.c:170` | `static unsigned long page_entry(unsigned long pa, unsigned prot)` |
| `port_space_current` | function | `arch/common/user.c:135` | `uspace_t *port_space_current(void)` |
| `port_space_delete` | function | `arch/common/user.c:473` | `void port_space_delete(uspace_t *sp)` |
| `port_space_empty_shell` | function | `arch/common/user.c:466` | `void port_space_empty_shell(void)` |
| `port_space_fork` | function | `arch/common/user.c:449` | `uspace_t *port_space_fork(void)` |
| `port_space_new` | function | `arch/common/user.c:120` | `uspace_t *port_space_new(void)` |
| `port_space_share` | function | `arch/common/user.c:130` | `uspace_t *port_space_share(uspace_t *sp)` |
| `port_space_shell` | function | `arch/common/user.c:116` | `uspace_t *port_space_shell(void)` |
| `port_space_use` | function | `arch/common/user.c:141` | `void port_space_use(uspace_t *sp)` |
| `port_user_brk` | function | `arch/common/user.c:336` | `long port_user_brk(unsigned long end)` |
| `port_user_call` | function | `arch/common/user.c:661` | `void port_user_call(port_frame_t *f)` |
| `port_user_data_max` | function | `arch/common/user.c:244` | `void port_user_data_max(unsigned long bytes)` |
| `port_user_discard` | function | `arch/common/user.c:325` | `long port_user_discard(unsigned long addr, unsigned long len)` |
| `port_user_fault` | function | `arch/common/user.c:656` | `void port_user_fault(const port_frame_t *f, unsigned long cause, unsigned long addr, int code)` |
| `port_user_irq` | function | `arch/common/user.c:679` | `void port_user_irq(port_frame_t *f)` |
| `port_user_map` | function | `arch/common/user.c:271` | `long port_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed)` |
| `port_user_mark_file` | function | `arch/common/user.c:318` | `void port_user_mark_file(unsigned long addr)` |
| `port_user_owns` | function | `arch/common/user.c:652` | `int port_user_owns(unsigned long va)` |
| `port_user_poke` | function | `arch/common/user.c:349` | `int port_user_poke(unsigned long va, const void *src, unsigned long len)` |
| `port_user_protect` | function | `arch/common/user.c:294` | `long port_user_protect(unsigned long addr, unsigned long len, unsigned prot)` |
| `port_user_stack` | function | `arch/common/user.c:613` | `unsigned long port_user_stack(int argc, char **argv, char **envp)` |
| `port_user_tables` | function | `arch/common/user.c:111` | `void port_user_tables(unsigned long *l1)` |
| `port_user_touch` | function | `arch/common/user.c:668` | `void port_user_touch(port_frame_t *f, unsigned long cause, unsigned long addr, unsigned need)` |
| `port_user_unmap` | function | `arch/common/user.c:255` | `long port_user_unmap(unsigned long addr, unsigned long len)` |
| `port_user_writable` | function | `arch/common/user.c:379` | `int port_user_writable(unsigned long p, unsigned long len)` |
| `pte_of` | function | `arch/common/user.c:154` | `static unsigned long *pte_of(unsigned long va, int create)` |
| `push_string` | function | `arch/common/user.c:567` | `static unsigned long push_string(unsigned long *sp, const char *s)` |
| `range_free` | function | `arch/common/user.c:248` | `static int range_free(unsigned long start, unsigned long end)` |
| `region_add` | function | `arch/common/user.c:206` | `static int region_add(unsigned long start, unsigned long end, unsigned prot)` |
| `region_at` | function | `arch/common/user.c:174` | `static uregion_t *region_at(unsigned long va)` |
| `regions_split` | function | `arch/common/user.c:217` | `static int regions_split(unsigned long start, unsigned long end)` |
| `space_free` | function | `arch/common/user.c:398` | `static void space_free(void)` |
| `space_tables` | function | `arch/common/user.c:101` | `static void space_tables(uspace_t *sp, unsigned long *l1)` |
| `uregion_t` | struct | `arch/common/user.c:68` | `` |
| `user_range_ok` | function | `arch/common/user.c:369` | `int user_range_ok(unsigned long p, unsigned long len)` |
| `user_str_ok` | function | `arch/common/user.c:388` | `int user_str_ok(unsigned long p, unsigned long maxlen)` |
| `uspace` | struct | `arch/common/user.c:77` | `` |
| `PORT_USER_H` | macro | `arch/common/user.h:5` | `#define PORT_USER_H` |
| `UEXIT_FAULT` | macro | `arch/common/user.h:21` | `#define UEXIT_FAULT` |
| `UEXIT_ILLEGAL` | macro | `arch/common/user.h:19` | `#define UEXIT_ILLEGAL` |
| `UEXIT_INTERRUPT` | macro | `arch/common/user.h:18` | `#define UEXIT_INTERRUPT` |
| `UEXIT_NO_MEMORY` | macro | `arch/common/user.h:20` | `#define UEXIT_NO_MEMORY` |
| `UPAGE` | macro | `arch/common/user.h:9` | `#define UPAGE` |
| `UPAGE_UP` | macro | `arch/common/user.h:10` | `#define UPAGE_UP(v)` |
| `UPROT_EXEC` | macro | `arch/common/user.h:14` | `#define UPROT_EXEC` |
| `UPROT_READ` | macro | `arch/common/user.h:12` | `#define UPROT_READ` |
| `UPROT_WRITE` | macro | `arch/common/user.h:13` | `#define UPROT_WRITE` |
| `call` | function | `arch/common/user.h:87` | `* call (interrupts are masked again on return);` |
| `it` | function | `arch/common/user.h:126` | `* claim it (0 when another has it), give it back. */ int port_graphics_mine(void);` |
| `memory` | function | `arch/common/user.h:52` | `* limit writable memory (0 for none). */ long port_user_discard(unsigned long addr, unsigned long len);` |
| `port_check_interrupt` | function | `arch/common/user.h:74` | `void port_check_interrupt(void);` |
| `port_clear_tid` | function | `arch/common/user.h:147` | `void port_clear_tid(unsigned long addr);` |
| `port_clone` | function | `arch/common/user.h:137` | `long port_clone(const port_frame_t *f, unsigned long flags, unsigned long stack, unsigned long parent_tid, unsigned...` |
| `port_cwd_changed` | function | `arch/common/user.h:151` | `void port_cwd_changed(void);` |
| `port_desktop_turn` | function | `arch/common/user.h:71` | `void port_desktop_turn(void);` |
| `port_exe_path` | function | `arch/common/user.h:149` | `const char *port_exe_path(void);` |
| `port_exec` | function | `arch/common/user.h:139` | `long port_exec(port_frame_t *f, const char *path, int argc, char **argv, char **envp);` |
| `port_files_drop` | function | `arch/common/user.h:110` | `void port_files_drop(int pid);` |
| `port_files_exec` | function | `arch/common/user.h:112` | `void port_files_exec(void);` |
| `port_files_fork` | function | `arch/common/user.h:108` | `int port_files_fork(int pid);` |
| `port_files_new` | function | `arch/common/user.h:107` | `int port_files_new(int pid);` |
| `port_files_share` | function | `arch/common/user.h:109` | `void port_files_share(int pid);` |
| `port_futex` | function | `arch/common/user.h:141` | `long port_futex(const unsigned long *a);` |
| `port_graphics_claim` | function | `arch/common/user.h:128` | `int port_graphics_claim(void);` |
| `port_graphics_release` | function | `arch/common/user.h:129` | `void port_graphics_release(void);` |
| `port_group_pid` | function | `arch/common/user.h:144` | `long port_group_pid(void);` |
| `port_kill` | function | `arch/common/user.h:142` | `long port_kill(long pid, long sig);` |
| `port_parent_pid` | function | `arch/common/user.h:146` | `long port_parent_pid(void);` |
| `port_program_begin` | function | `arch/common/user.h:79` | `void port_program_begin(const char *name);` |
| `port_program_end` | function | `arch/common/user.h:80` | `int port_program_end(int code);` |
| `port_space_current` | function | `arch/common/user.h:32` | `uspace_t *port_space_current(void);` |
| `port_space_delete` | function | `arch/common/user.h:36` | `void port_space_delete(uspace_t *sp);` |
| `port_space_empty_shell` | function | `arch/common/user.h:40` | `void port_space_empty_shell(void);` |
| `port_space_fork` | function | `arch/common/user.h:38` | `uspace_t *port_space_fork(void);` |
| `port_space_new` | function | `arch/common/user.h:31` | `uspace_t *port_space_new(void);` |
| `port_space_share` | function | `arch/common/user.h:35` | `uspace_t *port_space_share(uspace_t *sp);` |
| `port_space_shell` | function | `arch/common/user.h:30` | `uspace_t *port_space_shell(void);` |
| `port_space_use` | function | `arch/common/user.h:33` | `void port_space_use(uspace_t *sp);` |
| `port_switch` | function | `arch/common/user.h:131` | `void port_switch(unsigned long *save, unsigned long next);` |
| `port_syscall` | function | `arch/common/user.h:99` | `long port_syscall(port_frame_t *f);` |
| `port_syscall_finish` | function | `arch/common/user.h:104` | `void port_syscall_finish(int terminal);` |
| `port_syscall_start` | function | `arch/common/user.h:103` | `void port_syscall_start(int terminal);` |
| `port_task_alone` | function | `arch/common/user.h:120` | `int port_task_alone(void);` |
| `port_task_exit` | function | `arch/common/user.h:67` | `void port_task_exit(int code, int whole_program) __attribute__((noreturn));` |
| `port_task_first` | function | `arch/common/user.h:132` | `void port_task_first(void);` |
| `port_task_has_terminal` | function | `arch/common/user.h:124` | `int port_task_has_terminal(void);` |
| `port_task_wait` | function | `arch/common/user.h:122` | `int port_task_wait(int pid, const char *redirect);` |
| `port_tasks_init` | function | `arch/common/user.h:119` | `void port_tasks_init(void);` |
| `port_terminal_signal` | function | `arch/common/user.h:76` | `void port_terminal_signal(int group, int sig);` |
| `port_thread_id` | function | `arch/common/user.h:145` | `long port_thread_id(void);` |
| `port_user_brk` | function | `arch/common/user.h:47` | `long port_user_brk(unsigned long end);` |
| `port_user_call` | function | `arch/common/user.h:90` | `void port_user_call(port_frame_t *f);` |
| `port_user_data_max` | function | `arch/common/user.h:55` | `void port_user_data_max(unsigned long bytes);` |
| `port_user_enter` | function | `arch/common/user.h:154` | `long port_user_enter(unsigned long entry, unsigned long sp);` |
| `port_user_exit` | function | `arch/common/user.h:63` | `void port_user_exit(int code) __attribute__((noreturn));` |
| `port_user_fault` | function | `arch/common/user.h:92` | `void port_user_fault(const port_frame_t *f, unsigned long cause, unsigned long addr, int code)...` |
| `port_user_irq` | function | `arch/common/user.h:96` | `void port_user_irq(port_frame_t *f);` |
| `port_user_ksp` | variable | `arch/common/user.h:133` | `extern unsigned long port_user_ksp;` |
| `port_user_leave` | function | `arch/common/user.h:156` | `void port_user_leave(long code) __attribute__((noreturn));` |
| `port_user_map` | function | `arch/common/user.h:48` | `long port_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed);` |
| `port_user_mark_file` | function | `arch/common/user.h:54` | `void port_user_mark_file(unsigned long addr);` |
| `port_user_out_ok` | function | `arch/common/user.h:114` | `int port_user_out_ok(unsigned long p, unsigned long len);` |
| `port_user_owns` | function | `arch/common/user.h:84` | `int port_user_owns(unsigned long va);` |
| `port_user_poke` | function | `arch/common/user.h:59` | `int port_user_poke(unsigned long va, const void *src, unsigned long len);` |
| `port_user_protect` | function | `arch/common/user.h:50` | `long port_user_protect(unsigned long addr, unsigned long len, unsigned prot);` |
| `port_user_resume` | function | `arch/common/user.h:155` | `long port_user_resume(const void *frame, unsigned long sp, unsigned long tls);` |
| `port_user_stack` | function | `arch/common/user.h:43` | `unsigned long port_user_stack(int argc, char **argv, char **envp);` |
| `port_user_tables` | function | `arch/common/user.h:25` | `void port_user_tables(unsigned long *l1);` |
| `port_user_touch` | function | `arch/common/user.h:91` | `void port_user_touch(port_frame_t *f, unsigned long cause, unsigned long addr, unsigned need);` |
| `port_user_unmap` | function | `arch/common/user.h:49` | `long port_user_unmap(unsigned long addr, unsigned long len);` |
| `port_user_writable` | function | `arch/common/user.h:57` | `int port_user_writable(unsigned long p, unsigned long len);` |
| `port_wait4` | function | `arch/common/user.h:140` | `long port_wait4(long pid, int *status, long options);` |
| `uspace_t` | type_alias | `arch/common/user.h:29` | `typedef struct uspace uspace_t;` |
| `ALIAS_BASE` | macro | `arch/riscv64/platform.c:31` | `#define ALIAS_BASE` |
| `ALIAS_BYTES` | macro | `arch/riscv64/platform.c:32` | `#define ALIAS_BYTES` |
| `NS_PER_S` | macro | `arch/riscv64/platform.c:30` | `#define NS_PER_S` |
| `REGISTERS` | macro | `arch/riscv64/platform.c:34` | `#define REGISTERS` |
| `RTC_TIME_HIGH` | macro | `arch/riscv64/platform.c:29` | `#define RTC_TIME_HIGH` |
| `RTC_TIME_LOW` | macro | `arch/riscv64/platform.c:28` | `#define RTC_TIME_LOW` |
| `SBI_BASE_PROBE` | macro | `arch/riscv64/platform.c:20` | `#define SBI_BASE_PROBE` |
| `SBI_EXT_BASE` | macro | `arch/riscv64/platform.c:19` | `#define SBI_EXT_BASE` |
| `SBI_EXT_RESET` | macro | `arch/riscv64/platform.c:22` | `#define SBI_EXT_RESET` |
| `SBI_EXT_TIME` | macro | `arch/riscv64/platform.c:21` | `#define SBI_EXT_TIME` |
| `SBI_RESET_COLD` | macro | `arch/riscv64/platform.c:24` | `#define SBI_RESET_COLD` |
| `SBI_RESET_SHUTDOWN` | macro | `arch/riscv64/platform.c:23` | `#define SBI_RESET_SHUTDOWN` |
| `UART_DATA` | macro | `arch/riscv64/platform.c:12` | `#define UART_DATA` |
| `UART_LSR` | macro | `arch/riscv64/platform.c:13` | `#define UART_LSR` |
| `UART_LSR_RX_READY` | macro | `arch/riscv64/platform.c:14` | `#define UART_LSR_RX_READY` |
| `UART_LSR_TX_EMPTY` | macro | `arch/riscv64/platform.c:15` | `#define UART_LSR_TX_EMPTY` |
| `UART_POLLS` | macro | `arch/riscv64/platform.c:17` | `#define UART_POLLS` |
| `port_firmware_stop` | function | `arch/riscv64/platform.c:182` | `void port_firmware_stop(int restart)` |
| `port_irq` | function | `arch/riscv64/platform.c:121` | `void port_irq(port_frame_t *f)` |
| `port_kernel_trap` | function | `arch/riscv64/platform.c:130` | `void port_kernel_trap(port_frame_t *f)` |
| `port_program_trap` | function | `arch/riscv64/platform.c:149` | `void port_program_trap(port_frame_t *f)` |
| `port_rtc_seconds` | function | `arch/riscv64/platform.c:174` | `unsigned long port_rtc_seconds(void)` |
| `port_tick_start` | function | `arch/riscv64/platform.c:100` | `int port_tick_start(void)` |
| `port_timer_hz` | function | `arch/riscv64/platform.c:169` | `unsigned long port_timer_hz(void)` |
| `port_uart_init` | function | `arch/riscv64/platform.c:62` | `void port_uart_init(void)` |
| `sbi_call` | function | `arch/riscv64/platform.c:44` | `static sbi_result_t sbi_call(unsigned long extension, unsigned long function, unsigned long arg0)` |
| `sbi_has` | function | `arch/riscv64/platform.c:57` | `static int sbi_has(unsigned long extension)` |
| `sbi_result_t` | struct | `arch/riscv64/platform.c:39` | `` |
| `serial_available` | function | `arch/riscv64/platform.c:83` | `int serial_available(void)` |
| `serial_getc` | function | `arch/riscv64/platform.c:87` | `int serial_getc(void)` |
| `serial_init` | function | `arch/riscv64/platform.c:68` | `void serial_init(void)` |
| `serial_putc` | function | `arch/riscv64/platform.c:72` | `void serial_putc(char c)` |
| `serial_puts` | function | `arch/riscv64/platform.c:79` | `void serial_puts(const char *s)` |
| `timer_rearm` | function | `arch/riscv64/platform.c:93` | `static void timer_rearm(void)` |
| `trap_cause` | function | `arch/riscv64/platform.c:109` | `static unsigned long trap_cause(void)` |
| `trap_value` | function | `arch/riscv64/platform.c:115` | `static unsigned long trap_value(void)` |
| `_start` | function | `arch/riscv64/start.S:16` | `` |
| `from_program` | function | `arch/riscv64/start.S:120` | `` |
| `port_mmu_on` | function | `arch/riscv64/start.S:62` | `` |
| `port_switch` | function | `arch/riscv64/start.S:218` | `` |
| `port_user_enter` | function | `arch/riscv64/start.S:172` | `` |
| `port_user_ksp` | function | `arch/riscv64/start.S:230` | `` |
| `port_user_leave` | function | `arch/riscv64/start.S:207` | `` |
| `port_user_resume` | function | `arch/riscv64/start.S:190` | `` |
| `to_program` | function | `arch/riscv64/start.S:132` | `` |
| `trap_entry` | function | `arch/riscv64/start.S:101` | `` |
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
| `exec_enter` | function | `arch/x86/ctx_sw.S:274` | `` |
| `fork_trampoline` | function | `arch/x86/ctx_sw.S:234` | `` |
| `k_run_on_stack` | function | `arch/x86/ctx_sw.S:343` | `` |
| `resume_iretq` | function | `arch/x86/ctx_sw.S:303` | `` |
| `sched_park_capture` | function | `arch/x86/ctx_sw.S:70` | `` |
| `switch_save_only` | function | `arch/x86/ctx_sw.S:82` | `` |
| `switch_to` | function | `arch/x86/ctx_sw.S:91` | `` |
| `switch_to_notrap` | function | `arch/x86/ctx_sw.S:135` | `` |
| `user_trampoline` | function | `arch/x86/ctx_sw.S:222` | `` |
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

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)

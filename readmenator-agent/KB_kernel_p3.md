# Subsystem: kernel (page 3 of 6)
Previous: [KB_kernel_p2.md](KB_kernel_p2.md)

## kernel/sched.c
- Doc: trap_frame_t: 1 when cpu's idle context runs on the kernel tables (the `smp` builtin * reports...
- Layer: utility
- Language: c
- Symbols:
  - `stop_row` (struct, line 600)
  - `trap_frame_t` (struct, line 764)
  - `res0` (type_alias, line 130) `typedef struct __attribute__((packed)) { uint32_t res0;`
  - `off_lo` (type_alias, line 164) `typedef struct __attribute__((packed)) { uint16_t off_lo;`
  - `sched_tick_audio` (function, line 32) `static void sched_tick_audio(void *ctx)`
  - `sched_tick_desktop` (function, line 38) `static void sched_tick_desktop(void *ctx)`
  - `sched_tick_usb` (function, line 49) `static void sched_tick_usb(void *ctx)`
  - `proc_inherit_ids` (function, line 83) `static void proc_inherit_ids(proc_t *child, const proc_t *parent)`
  - `read_cr3` (function, line 94) `static inline unsigned long read_cr3(void)`
  - `__attribute__` (function, line 130) `typedef struct __attribute__((packed))`
  - `__attribute__` (function, line 164) `typedef struct __attribute__((packed))`
  - `kstack_paint` (function, line 192) `static void kstack_paint(uint64_t top, unsigned long size)`
  - `kstack_usage` (function, line 201) `static int kstack_usage(uint64_t top, unsigned long size,
                        unsigned long *...`
  - `kstack_is_slot_end` (function, line 220) `static int kstack_is_slot_end(uint64_t v)`
  - `kstack_of` (function, line 230) `static uint64_t kstack_of(int j)`
  - `kstack_owner` (function, line 237) `static int kstack_owner(uint64_t top)`
  - `kstack_scan_serial` (function, line 252) `static void kstack_scan_serial(void)`
  - `alloc_kstack` (function, line 283) `static uint64_t alloc_kstack(void)`
  - `live` (function, line 307) `* every reap leaked its own stack and released a neighbour that could
 * still be live (two procs...`
  - `MXCSR` (function, line 327) `* A fresh image is explicit zeros plus the default MXCSR (0x1F80, all
 * exceptions masked): fxsa...`
  - `fpu_restore_from` (function, line 335) `static inline void fpu_restore_from(void *area)`
  - `fpu_alloc_clean` (function, line 339) `static void *fpu_alloc_clean(void)`
  - `fpu_free_proc` (function, line 357) `static void fpu_free_proc(proc_t *p)`
  - `vma_ctx_alloc` (function, line 363) `vma_ctx_t *vma_ctx_alloc(void)`
  - `vma_ctx_free` (function, line 373) `void vma_ctx_free(vma_ctx_t *c)`
  - `copy` (function, line 383) `* copy (fail closed, fork refuses) instead of forging pointers. */
/* Name the link a fork could ...`
  - `vma_ctx_copy` (function, line 392) `static vma_ctx_t *vma_ctx_copy(vma_ctx_t *src)`
  - `vma_owned` (function, line 467) `static int vma_owned(proc_t *p)`
  - `vma_save_proc` (function, line 475) `static void vma_save_proc(proc_t *p)`
  - `vma_load_proc` (function, line 479) `static void vma_load_proc(proc_t *p)`
  - `mm_owner` (function, line 493) `static proc_t *mm_owner(proc_t *p)`
  - `mm_view_enter` (function, line 515) `static void mm_view_enter(proc_t *nxt)`
  - `cwd_sync_current_locked` (function, line 537) `static void cwd_sync_current_locked(void)`
  - `mm_view_claim_current` (function, line 549) `void mm_view_claim_current(void)`
  - `kstack_report` (function, line 556) `void kstack_report(void)`
  - `schedtop_report` (function, line 599) `void schedtop_report(void)`
  - `irqstat_report` (function, line 667) `void irqstat_report(void)`
  - `stub` (function, line 685) `* gdb stub (`make gdb`, then `target remote :1234` from the host). These
 * helpers are the seria...`
  - `gdb_dump_report` (function, line 732) `void gdb_dump_report(unsigned long addr, unsigned long len)`
  - `sched_idle_on_kernel_cr3` (function, line 758) `int sched_idle_on_kernel_cr3(int cpu)`
  - `idt_set` (function, line 780) `static void idt_set(int vec, void (*h)(void))`
  - `idt_init` (function, line 791) `static void idt_init(void)`
  - `pic_init` (function, line 807) `static void pic_init(void)`
  - `pit_init` (function, line 842) `static void pit_init(void)`
  - `pic_eoi` (function, line 849) `static void pic_eoi(int irq)`
  - `tss_write_desc` (function, line 856) `static void tss_write_desc(int cpu)`
  - `tss_init` (function, line 873) `static void tss_init(void)`
  - `tss_init_ap` (function, line 905) `void tss_init_ap(int cpu)`
  - `context` (function, line 923) `* context (anything entered via k_exec_user) is inside a syscall
 * (entry swapped 0 in), and a c...`
  - `point` (function, line 936) `* return address as the resume point ("continue the ISR"), which
 * required the stranded ISR fra...`
  - `sched_next_locked` (function, line 968) `static int sched_next_locked(int start, int filter)`
  - `sched_set_nice` (function, line 986) `int sched_set_nice(int pid, int nice)`
  - `smp_try_claim_hint` (function, line 997) `static int smp_try_claim_hint(int pid, int vm_only)`
  - `smp_claim_thread_v` (function, line 1013) `static int smp_claim_thread_v(int vm_only)`
  - `smp_ap_idle_loop` (function, line 1059) `void smp_ap_idle_loop(void)`
  - `sched_ap_preempt` (function, line 1093) `static void sched_ap_preempt(trap_frame_t *frame)`
  - `smp_any_ap_idle` (function, line 1163) `static int smp_any_ap_idle(void)`
  - `rlimit_cpu_exceeded` (function, line 1199) `int rlimit_cpu_exceeded(int pid)`
  - `isr_dispatch` (function, line 1222) `void isr_dispatch(int vector, trap_frame_t *frame)`
  - `BSP` (function, line 1802) `* CPU believe it is the BSP (wrong per-CPU identity, two CPUs
         * running the shell contex...`
  - `proc_get` (function, line 1843) `proc_t *proc_get(int pid)`
  - `proc_create` (function, line 1849) `int proc_create(const char *name, int parent_pid)`
  - `cred_group_apply` (function, line 1952) `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c,
                     uint3...`
  - `cred_group_setgroups` (function, line 1971) `int cred_group_setgroups(uint32_t n, const uint32_t *list)`
  - `cred_group_get` (function, line 1989) `void cred_group_get(cred_t *out)`
  - `proc_spawn_elf_inner` (function, line 2019) `static int proc_spawn_elf_inner(const char *name, void *data, unsigned size,
                   i...`
  - `proc_spawn_elf` (function, line 2194) `int proc_spawn_elf(const char *name, void *data, unsigned size,
                   int argc, char...`
  - `schedule` (function, line 2236) `* that keeps schedule()'s own rbp runs the caller's frame accesses
 * (locals, leave/ret) on the ...`
  - `io_event_seq` (function, line 2248) `unsigned io_event_seq(void)`
  - `end_naps` (function, line 2254) `static void end_naps(int kinds)`
  - `io_event_post` (function, line 2261) `void io_event_post(void)`
  - `publish_parked` (function, line 2269) `static void publish_parked(proc_t *p)`
  - `frame_posted` (function, line 2283) `static int frame_posted(void)`
  - `nap` (function, line 2287) `static void nap(int kind, unsigned seq)`
  - `io_event_nap` (function, line 2302) `void io_event_nap(unsigned seq)`
  - `tick_nap` (function, line 2306) `void tick_nap(void)`
  - `others_ready` (function, line 2316) `static int others_ready(void)`
  - `idle_rest` (function, line 2326) `int idle_rest(int (*pending)(void))`
  - `schedule` (function, line 2348) `void schedule(void)`
  - `yield` (function, line 2437) `void yield(void)`
  - `do_exit` (function, line 2452) `void do_exit(int code)`
  - `do_thread_spawn` (function, line 2535) `long do_thread_spawn(unsigned long fn, unsigned long stack,
                     unsigned long arg)`
  - `itself` (function, line 2766) `* the shell itself (use mrun first), and a CLONE_VM thread forking
 * would duplicate shared stat...`
  - `ctx_from_frame` (function, line 2789) `static void ctx_from_frame(ctx_regs_t *c, const syscall_frame_t *f)`
  - `fork_child_settid` (function, line 2807) `void fork_child_settid(void)`
  - `do_fork` (function, line 2816) `long do_fork(void)`
  - `fork_report` (function, line 2822) `static void fork_report(const char *what)`
  - `proc_group` (function, line 2831) `static int proc_group(const proc_t *p)`
  - `proc_group_of` (function, line 2835) `int proc_group_of(int pid)`
  - `child_of_current` (function, line 2843) `static int child_of_current(const proc_t *child)`
  - `wake_child_waiters_locked` (function, line 2851) `void wake_child_waiters_locked(int parent)`
  - `fork_copy_mm` (function, line 2864) `static void fork_copy_mm(proc_t *child, proc_t *cur)`
  - `arch_proc_maps` (function, line 2883) `unsigned arch_proc_maps(char *buf, unsigned cap)`
  - `do_fork_ex` (function, line 2910) `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid)`
  - `do_clone_thread` (function, line 3074) `static long do_clone_thread(unsigned long flags, unsigned long newsp,
                           ...`
  - `kill_group_threads_locked` (function, line 3203) `static void kill_group_threads_locked(int tgid, int except)`
  - `do_group_exit` (function, line 3224) `void do_group_exit(int code)`
  - `aslr_mix` (function, line 3254) `static unsigned long aslr_mix(unsigned long salt)`
  - `aslr_stack_bytes` (function, line 3263) `unsigned long aslr_stack_bytes(void)`
  - `aslr_brk_pages` (function, line 3264) `unsigned long aslr_brk_pages(void)`
  - `aslr_mmap_pages` (function, line 3265) `unsigned long aslr_mmap_pages(void)`
  - `aslr_dyn_base` (function, line 3266) `unsigned long aslr_dyn_base(void)`
  - `do_execve` (function, line 3293) `long do_execve(char *kpath, int kargc, char **kargv)`
  - `proc_running_anywhere` (function, line 3503) `static int proc_running_anywhere(int pid)`
  - `reap_autoreap_locked` (function, line 3512) `static void reap_autoreap_locked(int tgid)`
  - `alloc_pid_locked` (function, line 3524) `static int alloc_pid_locked(void)`
  - `group_threads_live_locked` (function, line 3536) `static int group_threads_live_locked(int tgid)`
  - `waitpid_scan` (function, line 3547) `static int waitpid_scan(int pid, int *found)`
  - `child_wait_sleep_locked` (function, line 3570) `static void child_wait_sleep_locked(proc_t *cur)`
  - `do_waitpid` (function, line 3575) `int do_waitpid(int pid)`
  - `waitpid_has_child` (function, line 3593) `static int waitpid_has_child(int pid)`
  - `do_waitpid_linux` (function, line 3647) `int do_waitpid_linux(int pid, int options, int *found, int *kind,
                     unsigned l...`
  - `waitid_match` (function, line 3669) `static int waitid_match(const proc_t *p, int idtype, long id)`
  - `waitid_scan_locked` (function, line 3683) `static int waitid_scan_locked(int idtype, long id, int options, int *found,
                     ...`
  - `waitid_has_child` (function, line 3730) `static int waitid_has_child(int idtype, long id)`
  - `do_waitid_linux` (function, line 3740) `int do_waitid_linux(int idtype, long id, int options, int *found, int *kind,
                    ...`
  - `shell_reap_nb` (function, line 3767) `int shell_reap_nb(int *pid_out, int *code_out)`
  - `shell_reap_one` (function, line 3781) `int shell_reap_one(int pid, int *code_out)`
  - `shell_nchildren` (function, line 3793) `int shell_nchildren(void)`
  - `do_kill` (function, line 3819) `int do_kill(int pid)`
  - `do_kill_code` (function, line 3825) `int do_kill_code(int pid, int code)`
  - `do_getpgid` (function, line 3858) `int do_getpgid(int pid)`
  - `do_getsid` (function, line 3874) `int do_getsid(int pid)`
  - `do_setpgid` (function, line 3890) `int do_setpgid(int pid, int pgid)`
  - `do_setsid` (function, line 3922) `int do_setsid(void)`
  - `timer_tick` (function, line 3938) `void timer_tick(void)`
  - `sched_init` (function, line 3943) `void sched_init(void)`
  - `user_trampoline` (function, line 73) `extern void user_trampoline(void);`
  - `fork_trampoline` (function, line 74) `extern void fork_trampoline(void);`
  - `exec_enter` (function, line 92) `extern void exec_enter(unsigned long frame);`
  - `PROC_KSTACK_OFF` (function, line 102) `* PROC_KSTACK_OFF (it cannot use C here). The asm derives both * immediates from headers/syscall_asm.h, so this...`
  - `descriptor` (function, line 118) `* descriptor (two slots) per CPU past the 5 stage-2 entries. */ _Static_assert((5 + 2 * MAX_CPUS) * 8 ==...`
  - `here` (function, line 149) `* smp_ap_idle_loop here (idle_proc ctx.rsp points at the top). */ static char ap_idle_stack[MAX_CPUS][4096]...`
  - `sched_lock` (function, line 473) `* hold sched_lock (+mm_lock at the swap sites);`
  - `slot` (function, line 603) `* must not eat a quarter of a 16 KB slot (see the stack discipline * contract in CLAUDE.md). Fail-closed on OOM. */...`
  - `sys_ticks` (function, line 663) `* sys_ticks (PIT 100 Hz on the BSP, broadcast as IPIs to APs);`
  - `net_counters` (function, line 670) `extern void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);`
  - `IRQ4` (function, line 831) `* IRQ4 (COM1 receive, only to end a halt) + * IRQ5 (Sound Blaster 16 DMA done). In the mask register a bit set *...`
  - `FSBASE` (function, line 948) `* for FSBASE (per-proc TLS): a thread preempted after arch_prctl * would otherwise resume with whatever base the...`
  - `syscall` (function, line 1342) `* outgoing syscall (see sched_rearm_kgs). Without * this the next entry swapgs puts garbage under GS * and the pid...`
  - `returns` (function, line 2445) `* that returns (and the resumed thread returns with IF=1). */ arch_irq_disable();`
  - `registers` (function, line 2575) `* registers (float args would need XMM inheritance, which the * arg-passing contract does not carry: fn takes one...`
  - `globals` (function, line 2861) `* running address space lives in the globals (mm_view_enter);`
  - `shares` (function, line 2928) `* thread on another CPU kept its writable translation and wrote straight * into frames the child now shares (the...`
  - `MSR` (function, line 2966) `* in the MSR (the PCB field refreshes on switch-out) and its FPU * regs live in the CPU (the PCB image refreshes on...`
  - `cli` (function, line 3275) `* cli (disk PIO must never run with the timer held off);`
  - `adopt` (function, line 3289) `* adopt (armed by Linux O_CLOEXEC on open);`
  - `it` (function, line 3953) `* it (SPAWN/exec point proc 0 here transiently);`
  - `park` (function, line 4006) `* an image its live FPU registers would be dropped by the preempt * park (the save path skips a null area). */...`
  - `zeroed` (function, line 4017) `* still zeroed (kmemset happens inside idt_init) faults through a * null gate. Handlers for 32/33/44 are safe...`
  - `sc_top_save` (variable, line 76) `extern unsigned long sc_top_save[];`
  - `isr_stub_table` (variable, line 173) `extern void *isr_stub_table[];`
  - `net_rx_dropped` (variable, line 671) `extern unsigned int net_rx_dropped;`
  - `mm_lock` (variable, line 917) `extern spinlock_t mm_lock;`
  - `MY_SYS_KSTK_TOP` (macro, line 59) `#define MY_SYS_KSTK_TOP`
  - `MY_USER_STACK_TOP` (macro, line 60) `#define MY_USER_STACK_TOP`
  - `MY_USER_LOAD_BASE` (macro, line 61) `#define MY_USER_LOAD_BASE`
  - `NMI_IST_STACK_SZ` (macro, line 144) `#define NMI_IST_STACK_SZ`
  - `NMI_VECTOR` (macro, line 145) `#define NMI_VECTOR`
  - `NMI_IST_SLOT` (macro, line 146) `#define NMI_IST_SLOT`
  - `KSTACK_SZ` (macro, line 176) `#define KSTACK_SZ`
  - `KSTACK_PAINT` (macro, line 189) `#define KSTACK_PAINT`
  - `KSTACK_CANARY` (macro, line 190) `#define KSTACK_CANARY`
  - `IDLE_RESTS` (macro, line 2311) `#define IDLE_RESTS`
  - `IDLE_HALTED` (macro, line 2312) `#define IDLE_HALTED`
- Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/hal_io.h`, `headers/arch/x86/msr.h`, `headers/drivers/mouse.h`, `headers/drivers/xhci.h`, `headers/exec_image.h`, `headers/futex.h`, `headers/ksignal.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/pledge.h`, `headers/proc_sec.h`, `headers/procfs.h`, `headers/rcu.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/smp.h`, `headers/spawn.h`, `headers/sync.h`, `headers/tick.h`, `headers/tlb.h`, `headers/vga_fb.h`

## kernel/scrollback.c
- Doc: Console scrollback ring buffer.
- Layer: utility
- Language: c
- Symbols:
  - `sb_init` (function, line 17) `void sb_init(void)`
  - `sb_capture_row0` (function, line 23) `void sb_capture_row0(void)`
  - `sb_reset` (function, line 34) `void sb_reset(void)`
  - `sb_get_count` (function, line 38) `int sb_get_count(void)`
  - `sb_get_head` (function, line 39) `int sb_get_head(void)`
  - `sb_get_char` (function, line 41) `char sb_get_char(int row, int col)`
  - `vga_scroll` (function, line 4) `* Captured lazily from vga_scroll();`
  - `SCROLLBACK_ROWS` (macro, line 12) `#define SCROLLBACK_ROWS`

## kernel/seccomp_bpf.c
- Doc: Docstring: seccomp_bpf.c -- classic BPF checker and interpreter for Linux
- Layer: utility
- Language: c
- Symbols:
  - `sbpf_opcode_ok` (function, line 17) `static int sbpf_opcode_ok(const sbpf_insn *in)`
  - `sbpf_check` (function, line 69) `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch)`
  - `sbpf_load_word` (function, line 114) `static unsigned int sbpf_load_word(const sbpf_data *d, unsigned off)`
  - `sbpf_run` (function, line 120) `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d)`
  - `sbpf_action_rank` (function, line 194) `int sbpf_action_rank(unsigned int action)`
  - `SBPF_OP_MASK` (macro, line 8) `#define SBPF_OP_MASK`
  - `SBPF_SRC_MASK` (macro, line 9) `#define SBPF_SRC_MASK`
  - `SBPF_SIZE_MASK` (macro, line 10) `#define SBPF_SIZE_MASK`
  - `SBPF_MODE_MASK` (macro, line 11) `#define SBPF_MODE_MASK`
  - `SBPF_RVAL_MASK` (macro, line 12) `#define SBPF_RVAL_MASK`
  - `SBPF_MISC_MASK` (macro, line 13) `#define SBPF_MISC_MASK`
  - `SBPF_MEM_ALL` (macro, line 14) `#define SBPF_MEM_ALL`
- Depends on: `headers/seccomp_bpf.h`

## kernel/select.c
- Doc: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- Layer: utility
- Language: c
- Symbols:
  - `epoll_item` (struct, line 152)
  - `epoll_state` (struct, line 164)
  - `linux_epoll_event` (struct, line 170)
  - `select_timeout_ms` (function, line 37) `static int select_timeout_ms(const long *t, int pselect, long *out)`
  - `epoll_map_poll` (function, line 180) `static unsigned int epoll_map_poll(int poll_rev, unsigned int want)`
  - `epoll_item_live_locked` (function, line 193) `static int epoll_item_live_locked(const struct epoll_item *it)`
  - `sys_linux_epoll_create1` (function, line 214) `long sys_linux_epoll_create1(long a1, long a2, long a3, long a4,
                             lon...`
  - `epoll_release` (function, line 241) `void epoll_release(struct epoll_state *st)`
  - `epoll_wait_file` (function, line 351) `static long epoll_wait_file(long epfd, long out, long maxevents, long timeout_ms)`
  - `epoll_poll_revents` (function, line 433) `int epoll_poll_revents(KFILE *f)`
  - `sys_linux_epoll_ctl` (function, line 468) `long sys_linux_epoll_ctl(long a1, long a2, long a3, long a4,
                         long a5, lo...`
  - `sys_linux_epoll_wait` (function, line 492) `long sys_linux_epoll_wait(long a1, long a2, long a3, long a4,
                          long a5, ...`
  - `sys_linux_epoll_pwait` (function, line 504) `long sys_linux_epoll_pwait(long a1, long a2, long a3, long a4,
                           long a5...`
  - `sys_linux_ppoll` (function, line 530) `long sys_linux_ppoll(long a1, long a2, long a3, long a4, long a5, long a6)`
  - `SELECT_EINVAL` (macro, line 14) `#define SELECT_EINVAL`
  - `SELECT_ENOMEM` (macro, line 15) `#define SELECT_ENOMEM`
  - `SELECT_EBADF` (macro, line 16) `#define SELECT_EBADF`
  - `SELECT_NFDS_MAX` (macro, line 26) `#define SELECT_NFDS_MAX`
  - `SELECT_TIMEVAL_BYTES` (macro, line 27) `#define SELECT_TIMEVAL_BYTES`
  - `SELECT_TIMESPEC_BYTES` (macro, line 28) `#define SELECT_TIMESPEC_BYTES`
  - `SELECT_TIMEOUT_MS_MAX` (macro, line 31) `#define SELECT_TIMEOUT_MS_MAX`
  - `EPOLL_MAX_ITEMS` (macro, line 122) `#define EPOLL_MAX_ITEMS`
  - `EPOLL_MAX_EVENTS` (macro, line 123) `#define EPOLL_MAX_EVENTS`
  - `EPOLL_EVENT_BYTES` (macro, line 124) `#define EPOLL_EVENT_BYTES`
  - `EPOLL_CTL_ADD` (macro, line 125) `#define EPOLL_CTL_ADD`
  - `EPOLL_CTL_DEL` (macro, line 126) `#define EPOLL_CTL_DEL`
  - `EPOLL_CTL_MOD` (macro, line 127) `#define EPOLL_CTL_MOD`
  - `EPOLL_CLOEXEC` (macro, line 128) `#define EPOLL_CLOEXEC`
  - `EPOLLIN` (macro, line 129) `#define EPOLLIN`
  - `EPOLLPRI` (macro, line 130) `#define EPOLLPRI`
  - `EPOLLOUT` (macro, line 131) `#define EPOLLOUT`
  - `EPOLLERR` (macro, line 132) `#define EPOLLERR`
  - `EPOLLHUP` (macro, line 133) `#define EPOLLHUP`
  - `EPOLLNVAL` (macro, line 134) `#define EPOLLNVAL`
  - `EPOLLRDNORM` (macro, line 135) `#define EPOLLRDNORM`
  - `EPOLLRDBAND` (macro, line 136) `#define EPOLLRDBAND`
  - `EPOLLWRNORM` (macro, line 137) `#define EPOLLWRNORM`
  - `EPOLLWRBAND` (macro, line 138) `#define EPOLLWRBAND`
  - `EPOLLMSG` (macro, line 139) `#define EPOLLMSG`
  - `EPOLLRDHUP` (macro, line 140) `#define EPOLLRDHUP`
  - `EPOLLWAKEUP` (macro, line 141) `#define EPOLLWAKEUP`
  - `EPOLLEXCLUSIVE` (macro, line 142) `#define EPOLLEXCLUSIVE`
  - `EPOLLONESHOT` (macro, line 143) `#define EPOLLONESHOT`
  - `EPOLLET` (macro, line 144) `#define EPOLLET`
  - `EPOLL_VALID_MASK` (macro, line 145) `#define EPOLL_VALID_MASK`
  - `EPOLL_ERR_MASK` (macro, line 150) `#define EPOLL_ERR_MASK`
- Depends on: `headers/ksignal.h`, `headers/net.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/select_map.h`, `headers/syscalls_desktop.h`
- Imported by: `mcp/mcp_dbg_driver.py`, `mcp/mcp_dogfood.py`, `mcp/test_minios_mcp.py`, `progs/src/lxsel.c`, `progs/src/test_py.py`, `tls_test.c`, `tools/boot_wl.py`, `tools/gdb_repro.py`, `tools/minios_cli.py`, `tools/minios_gui.py`, `tools/repro_gui.py`

## kernel/serial.c
- Doc: COM1 16550 UART driver.
- Layer: utility
- Language: c
- Symbols:
  - `reg_write` (function, line 22) `static void reg_write(int reg, unsigned char value)`
  - `serial_init` (function, line 26) `void serial_init(void)`
  - `serial_tx_ready` (function, line 36) `static int serial_tx_ready(void)`
  - `serial_rx_ready` (function, line 38) `static int serial_rx_ready(void)`
  - `serial_irq_enable` (function, line 45) `void serial_irq_enable(void)`
  - `serial_putc` (function, line 49) `void serial_putc(char c)`
  - `serial_e_count` (function, line 54) `unsigned long serial_e_count(void)`
  - `serial_puts` (function, line 56) `void serial_puts(const char *s)`
  - `serial_available` (function, line 58) `int serial_available(void)`
  - `serial_getc` (function, line 60) `int serial_getc(void)`
  - `COM1` (macro, line 18) `#define COM1`
  - `SERIAL_ABSENT` (macro, line 19) `#define SERIAL_ABSENT`
  - `SERIAL_IER_RX` (macro, line 20) `#define SERIAL_IER_RX`
- Depends on: `headers/sched.h`

## kernel/settings.c
- Doc: Docstring: settings.c - live system settings (docs/spec/desktop.md).
- Layer: infrastructure
- Language: c
- Symbols:
  - `get_resolution` (function, line 39) `static int get_resolution(void)`
  - `set_resolution` (function, line 40) `static void set_resolution(int v)`
  - `get_effects` (function, line 42) `static int get_effects(void)`
  - `get_volume` (function, line 43) `static int get_volume(void)`
  - `set_volume` (function, line 44) `static void set_volume(int v)`
  - `get_clock` (function, line 45) `static int get_clock(void)`
  - `set_clock` (function, line 46) `static void set_clock(int v)`
  - `get_offset` (function, line 47) `static int get_offset(void)`
  - `set_offset` (function, line 48) `static void set_offset(int v)`
  - `get_speed` (function, line 49) `static int get_speed(void)`
  - `set_speed` (function, line 50) `static void set_speed(int v)`
  - `get_keyboard` (function, line 51) `static int get_keyboard(void)`
  - `set_keyboard` (function, line 52) `static void set_keyboard(int v)`
  - `set_layout` (function, line 53) `static void set_layout(int v)`
  - `get_layout` (function, line 55) `static int get_layout(void)`
  - `get_seconds` (function, line 60) `static int get_seconds(void)`
  - `set_seconds` (function, line 61) `static void set_seconds(int v)`
  - `get_date` (function, line 62) `static int get_date(void)`
  - `set_date` (function, line 63) `static void set_date(int v)`
  - `get_left` (function, line 64) `static int get_left(void)`
  - `set_left` (function, line 65) `static void set_left(int v)`
  - `get_natural` (function, line 66) `static int get_natural(void)`
  - `set_natural` (function, line 67) `static void set_natural(int v)`
  - `get_terminal_size` (function, line 68) `static int get_terminal_size(void)`
  - `set_terminal_size` (function, line 69) `static void set_terminal_size(int v)`
  - `get_name_server` (function, line 77) `static int get_name_server(void)`
  - `set_name_server` (function, line 79) `static void set_name_server(int v)`
  - `settings_clock_chars` (function, line 113) `int settings_clock_chars(void)`
  - `settings_clock_text` (function, line 118) `int settings_clock_text(char *out)`
  - `settings_pointer_buttons` (function, line 137) `int settings_pointer_buttons(int buttons)`
  - `settings_pointer_wheel` (function, line 143) `int settings_pointer_wheel(int ticks)`
  - `settings_pointer_scale` (function, line 147) `int settings_pointer_scale(int axis, int delta)`
  - `settings_describe` (function, line 154) `int settings_describe(int id, char *out)`
  - `settings_get` (function, line 164) `int settings_get(int id, char *value)`
  - `settings_set` (function, line 172) `int settings_set(const char *key, const char *value)`
  - `settings_render` (function, line 186) `static unsigned settings_render(char *out)`
  - `settings_init` (function, line 198) `void settings_init(void)`
  - `settings_poll` (function, line 228) `void settings_poll(int now)`
  - `SETTINGS_FILE_MAX` (macro, line 15) `#define SETTINGS_FILE_MAX`
  - `SETTINGS_POLL_TICKS` (macro, line 16) `#define SETTINGS_POLL_TICKS`
  - `POINTER_BASE` (macro, line 17) `#define POINTER_BASE`
  - `PERCENT` (macro, line 18) `#define PERCENT`
  - `BUTTON_LEFT` (macro, line 19) `#define BUTTON_LEFT`
  - `BUTTON_RIGHT` (macro, line 20) `#define BUTTON_RIGHT`
  - `CLOCK_TIME_CHARS` (macro, line 21) `#define CLOCK_TIME_CHARS`
  - `CLOCK_SECONDS_CHARS` (macro, line 22) `#define CLOCK_SECONDS_CHARS`
  - `CLOCK_HALF_CHARS` (macro, line 23) `#define CLOCK_HALF_CHARS`
  - `CLOCK_DATE_CHARS` (macro, line 24) `#define CLOCK_DATE_CHARS`
- Depends on: `headers/drivers/kbd.h`, `headers/minifs.h`, `headers/net/net_config.h`, `headers/pcspk.h`, `headers/rtc.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/vga_fb.h`, `headers/wm_layout.h`

## kernel/shell.c
- Doc: ShellRunDir: Runnable-file lookup: a bare name is mapped to a toolchain directory by its suffix...
- Layer: utility
- Language: c
- Symbols:
  - `job_row` (struct, line 2235)
  - `ps_row` (struct, line 3989)
  - `ShellRunDir` (struct, line 73)
  - `shell_queue_launch` (function, line 99) `void shell_queue_launch(const char *cmd)`
  - `shell_readline_active` (function, line 127) `int shell_readline_active(void)`
  - `shell_focus_park` (function, line 128) `void shell_focus_park(void)`
  - `shell_focus_restore` (function, line 133) `void shell_focus_restore(void)`
  - `shell_prompt` (function, line 160) `static void shell_prompt(void)`
  - `shell_parse_vol` (function, line 170) `static int shell_parse_vol(const char *s, unsigned *out)`
  - `shell_readline_buf` (function, line 196) `void shell_readline_buf(char *buf, int size)`
  - `shell_name_base` (function, line 225) `static const char *shell_name_base(const char *path)`
  - `shell_login_post` (function, line 241) `int shell_login_post(const cred_t *c)`
  - `shell_session_begin` (function, line 248) `static void shell_session_begin(void)`
  - `shell_session_end` (function, line 257) `static void shell_session_end(void)`
  - `shell_complete_tier` (function, line 281) `static int shell_complete_tier(const char *nm)`
  - `shell_complete_replace` (function, line 293) `static void shell_complete_replace(char *buf, int size, int *pos,
                               ...`
  - `shell_complete_minifs_arg` (function, line 314) `static void shell_complete_minifs_arg(const char *word, unsigned long wlen,
                     ...`
  - `shell_readline` (function, line 381) `static void shell_readline(void)`
  - `shell_hist_show` (function, line 389) `static void shell_hist_show(char *buf, int size, int *pos, const char *text)`
  - `shell_line_repaint` (function, line 411) `static void shell_line_repaint(char *buf, int size, int pos)`
  - `shell_line_insert` (function, line 424) `static void shell_line_insert(char *buf, int size, int *pos, char c)`
  - `shell_line_backspace` (function, line 433) `static void shell_line_backspace(char *buf, int size, int *pos)`
  - `shell_line_delete` (function, line 441) `static void shell_line_delete(char *buf, int size, int *pos)`
  - `shell_line_kill_front` (function, line 448) `static void shell_line_kill_front(char *buf, int size, int *pos)`
  - `shell_line_kill_tail` (function, line 455) `static void shell_line_kill_tail(char *buf, int size, int *pos)`
  - `shell_line_kill_word` (function, line 460) `static void shell_line_kill_word(char *buf, int size, int *pos)`
  - `shell_hist_newest_match` (function, line 472) `static int shell_hist_newest_match(const char *prefix, unsigned long plen)`
  - `line` (function, line 489) `* to the live line (handled by the caller resetting shell_hist_idx). */
static void shell_hist_na...`
  - `shell_readline_hist` (function, line 534) `static void shell_readline_hist(char *buf, int size)`
  - `shell_parse` (function, line 874) `int shell_parse(char *line, char **argv, int max_args)`
  - `shell_run_init` (function, line 915) `static void shell_run_init(void)`
  - `shell_run` (function, line 954) `void shell_run(void)`
  - `shell_load` (function, line 1027) `static int shell_load(const char *fname, char *progname_out, void **entry_out)`
  - `shell_cmd_set` (function, line 1091) `static void shell_cmd_set(int argc, char **argv)`
  - `shell_cmd_poweroff` (function, line 1115) `static void shell_cmd_poweroff(void)`
  - `shell_cmd_reboot` (function, line 1123) `static void shell_cmd_reboot(void)`
  - `shell_run_dir_for` (function, line 1139) `static const ShellRunDir *shell_run_dir_for(const char *name)`
  - `shell_file_is_real` (function, line 1157) `static int shell_file_is_real(const char *resolved)`
  - `shell_resolve_run` (function, line 1169) `static int shell_resolve_run(const char *name, char *out, unsigned cap)`
  - `etrel_path_trusted` (function, line 1211) `static int etrel_path_trusted(const char *full)`
  - `shell_run_elf_buf_path` (function, line 1251) `static int shell_run_elf_buf_path(const char *data, unsigned size, int argc,
                    ...`
  - `shell_run_elf_file` (function, line 1285) `static int shell_run_elf_file(const char *full, int argc, char **argv)`
  - `shell_run_elf_minifs` (function, line 1298) `static int shell_run_elf_minifs(const char *name, int argc, char **argv)`
  - `shell_run_cvm` (function, line 1355) `static int shell_run_cvm(const char *full, int argc, char **argv)`
  - `shell_run_file` (function, line 1409) `static int shell_run_file(const char *name, int argc, char **argv)`
  - `shell_read_elf_bytes` (function, line 1453) `int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size)`
  - `code` (function, line 1518) `* the last exit code (130 when interrupted). */
/* 1 when pid is alive and stopped (job control),...`
  - `shell_wait_fg` (function, line 1529) `static int shell_wait_fg(int *pids, int n, int kill_on_int)`
  - `shell_cmd_mrun` (function, line 1601) `static void shell_cmd_mrun(int argc, char **argv)`
  - `shell_run_bg` (function, line 1650) `static void shell_run_bg(const char *name, int argc, char **argv)`
  - `desktop_path` (function, line 1694) `static void desktop_path(const char *name, char *dst, unsigned cap)`
  - `desktop_flag` (function, line 1703) `static void desktop_flag(const char *name)`
  - `desktop_flag_on` (function, line 1713) `static int desktop_flag_on(const char *name)`
  - `flows` (function, line 1727) `* and external flows (make wl) set it themselves. */
static void desktop_unflag(const char *name)`
  - `desktop_srv_alive` (function, line 1735) `static int desktop_srv_alive(void)`
  - `shell_cmd_desktop` (function, line 1751) `static void shell_cmd_desktop(int argc, char **argv)`
  - `shell_run_any` (function, line 1816) `int shell_run_any(const char *name, int argc, char **argv)`
  - `gfx_parse_int` (function, line 1889) `static int gfx_parse_int(const char *s, int *out)`
  - `shell_cmd_gfx` (function, line 1906) `static void shell_cmd_gfx(int argc, char **argv)`
  - `shell_cmd_wm` (function, line 2058) `static void shell_cmd_wm(int argc, char **argv)`
  - `tree` (function, line 2220) `* tree (mmap-heavy jobs stay best-effort), legacy blocking `run` ignores
 * Ctrl+C (it never poll...`
  - `shell_cmd_jobs` (function, line 2234) `static void shell_cmd_jobs(void)`
  - `shell_has_child` (function, line 2263) `static int shell_has_child(int pid)`
  - `shell_cmd_wait` (function, line 2273) `static void shell_cmd_wait(int argc, char **argv)`
  - `shell_cmd_kill` (function, line 2308) `static void shell_cmd_kill(int argc, char **argv)`
  - `shell_cmd_mem` (function, line 2331) `static void shell_cmd_mem(void)`
  - `VMA` (function, line 2364) `* plus the live VMA (mmap) tree. The walk is bounded (64-deep explicit
 * stack, 128 regions prin...`
  - `to` (function, line 2438) `* actually trap to (brk/mmap/munmap/mprotect) and says so up front. */
static void shell_cmd_trac...`
  - `shell_parse_u64` (function, line 2507) `static int shell_parse_u64(const char *s, unsigned long *out)`
  - `shell_parse_long` (function, line 2523) `int shell_parse_long(const char *s, long *out)`
  - `shell_parse_pid` (function, line 2544) `int shell_parse_pid(const char *s, int min_pid, int *out)`
  - `shell_cmd_gdb` (function, line 2559) `static void shell_cmd_gdb(int argc, char **argv)`
  - `shell_cmd_hash` (function, line 2602) `static void shell_cmd_hash(int argc, char **argv)`
  - `shell_resolve_arg` (function, line 2621) `static int shell_resolve_arg(const char *cmd, const char *arg,
                             const...`
  - `shell_httpd_one` (function, line 2727) `static void shell_httpd_one(int child, const char *root)`
  - `shell_httpd_serve` (function, line 2812) `static void shell_httpd_serve(unsigned short port, const char *root,
        int max_conn)`
  - `shell_cross_ls` (function, line 2979) `static void shell_cross_ls(const char *drv, const char *imgarg,
                           const ...`
  - `shell_cross_cat` (function, line 3020) `static void shell_cross_cat(const char *drv, const char *imgarg,
                            cons...`
  - `shell_exec_builtin` (function, line 3062) `void shell_exec_builtin(int argc, char **argv)`
  - `driver` (function, line 3533) `* stream through the fat: VFS driver ("img:fatpath" per open,
     * registered at boot beside me...`
  - `shell_is_pipe_tok` (function, line 4380) `static int shell_is_pipe_tok(const char *a)`
  - `shell_run_stage` (function, line 4419) `static char *shell_run_stage(char **sargv, int sargc,
        const char *input, unsigned long in...`
  - `shell_run_pipeline` (function, line 163) `static int shell_run_pipeline(char **argv, int argc, const char *redir_path, int redir_append, int redirected);`
  - `text` (function, line 637) `* swallowed the sequence as plain text ("5~" in the * line) and the history was unreachable from the * prompt. */...`
  - `root` (function, line 708) `* MiniFS root (where the big ELFs live under bare names), * and only the highest-priority non-empty tier is kept. An...`
  - `desktop_unflag` (function, line 908) `static void desktop_unflag(const char *name);`
  - `window` (function, line 1446) `* window (proc_spawn_elf) and waits for all of them. The 100 Hz timer * preempts the BSP across the READY set, so...`
  - `this` (function, line 1681) `* boot into the tiled Wayland desktop: every NK app started after * this (paint, vedit, file, nuklear, doomedit...`
  - `context` (function, line 1843) `* ISR context (which corrupts the running program's state) or * nesting a second foreground run inside the wait. */...`
  - `terminal` (function, line 3142) `* sequence clears serial consoles and is swallowed without * garbage by the framebuffer terminal (vedit pattern). */...`
  - `frame` (function, line 3991) `* not live in this frame (stack discipline, CLAUDE.md). */ struct ps_row *snap = (struct ps_row...`
  - `stdout` (function, line 4368) `* the pipe exactly like stdout (`2>` is an alias of `>`). * Per-stage `exit code:` lines report to the console...`
  - `CLOCK_PROBE_US` (macro, line 33) `#define CLOCK_PROBE_US`
  - `CLOCK_HZ_MIN` (macro, line 34) `#define CLOCK_HZ_MIN`
  - `CLOCK_HZ_MAX` (macro, line 35) `#define CLOCK_HZ_MAX`
  - `XXH_STATIC_LINKING_ONLY` (macro, line 37) `#define XXH_STATIC_LINKING_ONLY`
  - `SHELL_CVM_INTERP` (macro, line 65) `#define SHELL_CVM_INTERP`
  - `SHELL_RUN_DIRS` (macro, line 84) `#define SHELL_RUN_DIRS`
  - `SHELL_HIST_MAX` (macro, line 110) `#define SHELL_HIST_MAX`
  - `SHELL_BUILTIN_COUNT` (macro, line 275) `#define SHELL_BUILTIN_COUNT`
  - `HTTPD_REQ_CAP` (macro, line 2720) `#define HTTPD_REQ_CAP`
  - `HTTPD_IO_CHUNK` (macro, line 2721) `#define HTTPD_IO_CHUNK`
  - `SHELL_LS_CAP` (macro, line 2978) `#define SHELL_LS_CAP`
  - `PIPE_HOP_MAX` (macro, line 4378) `#define PIPE_HOP_MAX`
- Depends on: `headers/acpi_hw.h`, `headers/drivers/ahci.h`, `headers/drivers/kbd.h`, `headers/drivers/nvme.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/virtio_net.h`, `headers/drivers/xhci.h`, `headers/editor.h`, `headers/ext4.h`, `headers/fat32.h`, `headers/httpd.h`, `headers/kernel/console_in.h`, `headers/ksignal.h`, `headers/minifetch.h`, `headers/minifs.h`, `headers/net.h`, `headers/net/net_config.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/proc_sec.h`, `headers/rtc.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/shell.h`, `headers/smp.h`, `headers/spawn.h`, `headers/startmenu.h`, `headers/tlb.h`, `headers/tty.h`, `headers/vga_fb.h`, `headers/wm_layout.h`, `headers/wm_notify.h`, `headers/zip.h`


Next: [KB_kernel_p4.md](KB_kernel_p4.md)

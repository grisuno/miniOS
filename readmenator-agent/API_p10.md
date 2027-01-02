# API (page 10 of 27)
Previous: [API_p9.md](API_p9.md)

## kernel/pledge.c
Depends on: `headers/pledge.h`, `headers/pledge_calls.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/syscalls_proc.h`
- `visible_pid` (function) `kernel/pledge.c:98` `static int visible_pid(int pid)` -- typedef struct { int           pledged, exec_pledged; unsigned      promises, exec_promises; int           veiled...
- `pid_ok` (function) `kernel/pledge.c:103` `static int pid_ok(int pid)` -- int           closed;   /* no further unveil unveil_set_t *set; } pledge_state_t; static pledge_state_t...
- `set_drop_locked` (function) `kernel/pledge.c:108` `static unveil_set_t *set_drop_locked(unveil_set_t *set)` -- /* Leaf lock of states and of the sets' reference counts. static spinlock_t pledge_lock = SPINLOCK_INIT; /**...
- `state_store` (function) `kernel/pledge.c:113` `static void state_store(int pid, const pledge_state_t *from)` -- return pid > 0 ? pid : 1; } /** Docstring: 1 when pid names a slot of the process table. static int pid_ok(int pid)...
- `pledge_inherit` (function) `kernel/pledge.c:129` `void pledge_inherit(int child, int parent)`
- `pledge_release` (function) `kernel/pledge.c:135` `void pledge_release(int pid)`
- `pledge_exec` (function) `kernel/pledge.c:139` `void pledge_exec(int pid)`
- `call_find` (function) `kernel/pledge.c:152` `static const pledge_call_t *call_find(long n)`
- `terminal_change` (function) `kernel/pledge.c:159` `static int terminal_change(unsigned long request)`
- `open_needs` (function) `kernel/pledge.c:166` `static unsigned open_needs(long flags)` -- static const pledge_call_t *call_find(long n) { unsigned i; for (i = 0; i < sizeof(pledge_calls) /...
- `call_lacks` (function) `kernel/pledge.c:176` `static unsigned call_lacks(const pledge_call_t *c, unsigned have, long a1, long a2, long a3)` -- Docstring: What the call still lacks, 0 when it may run.
- `report` (function) `kernel/pledge.c:196` `static void report(const pledge_call_t *c, long n, unsigned lacks)` -- Docstring: Tell the console what was missing: the first promise that would * have helped.
- `pledge_check` (function) `kernel/pledge.c:208` `int pledge_check(long n, long a1, long a2, long a3, long *ret)`
- `bare` (function) `kernel/pledge.c:228` `static const char *bare(const char *path)` -- Docstring: Resolved names carry a leading slash or not, depending on where * they come from.
- `below` (function) `kernel/pledge.c:234` `static int below(const char *path, const char *prefix)` -- Docstring: Resolved names carry a leading slash or not, depending on where * they come from. static const char...
- `pledge_active` (function) `kernel/pledge.c:243` `int pledge_active(void)`
- `unveil_check` (function) `kernel/pledge.c:250` `long unveil_check(const char *resolved, unsigned want)`
- `promises_parse` (function) `kernel/pledge.c:273` `static long promises_parse(long user, unsigned *out)` -- spin_lock_irqsave(&pledge_lock, &flags); for (i = 0; s->set && i < s->set->count; i++) { int n = below(resolved...
- `sys_pledge` (function) `kernel/pledge.c:295` `long sys_pledge(long promises, long execpromises)`
- `permissions_parse` (function) `kernel/pledge.c:321` `static long permissions_parse(long user, unsigned *out)`
- `set_edit` (function) `kernel/pledge.c:338` `static long set_edit(unveil_set_t *set, const char *path, unsigned allow)` -- char c; SANITIZE_STR(user, PLEDGE_STRING_MAX); for (i = 0; i < PLEDGE_STRING_MAX && (c = p[i]) != 0; i++) { if (c ==...
- `sys_unveil` (function) `kernel/pledge.c:351` `long sys_unveil(long upath, long permissions)`

## kernel/printf.c
- `putc_buf` (function) `kernel/printf.c:7` `static void putc_buf(char c, void *ctx, int *written)`
- `putc_file` (function) `kernel/printf.c:13` `static void putc_file(char c, void *ctx, int *written)`
- `putc_str` (function) `kernel/printf.c:19` `static void putc_str(char c, void *ctx, int *written)`
- `emit_num` (function) `kernel/printf.c:26` `static void emit_num(void (*emit)(char, void *, int *), void *ctx, int *written,
                ...`
- `kformat` (function) `kernel/printf.c:44` `static void kformat(void (*emit)(char, void *, int *), void *ctx,
                    int *writte...`
- `kfprintf` (function) `kernel/printf.c:161` `int kfprintf(KFILE *f, const char *fmt, ...)`
- `ksprintf` (function) `kernel/printf.c:170` `int ksprintf(char *buf, const char *fmt, ...)`
- `putc_snbuf` (function) `kernel/printf.c:182` `static void putc_snbuf(char c, void *ctx, int *written)`
- `ksnprintf` (function) `kernel/printf.c:188` `int ksnprintf(char *buf, unsigned long size, const char *fmt, ...)`

## kernel/proc_sec.c
Depends on: `headers/pledge.h`, `headers/proc_sec.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/seccomp_bpf.h`, `headers/syscalls_proc.h`
- `pid_ok` (function) `kernel/proc_sec.c:102` `static int pid_ok(int pid)`
- `chain_put` (function) `kernel/proc_sec.c:106` `static void chain_put(sec_filter_t *f)`
- `args_replace` (function) `kernel/proc_sec.c:116` `static void args_replace(int pid, sec_args_t *fresh)` -- static int pid_ok(int pid) { return pid >= 0 && pid < MAX_PROCS; } static void chain_put(sec_filter_t *f) { while...
- `args_share` (function) `kernel/proc_sec.c:127` `static void args_share(int child, int parent)`
- `proc_sec_set_args` (function) `kernel/proc_sec.c:135` `void proc_sec_set_args(int pid, int argc, char *const *argv)`
- `proc_sec_args` (function) `kernel/proc_sec.c:157` `unsigned proc_sec_args(int pid, char *out, unsigned cap)`
- `proc_sec_inherit` (function) `kernel/proc_sec.c:170` `void proc_sec_inherit(int child, int parent)`
- `proc_sec_release` (function) `kernel/proc_sec.c:187` `void proc_sec_release(int pid)`
- `proc_sec_exec` (function) `kernel/proc_sec.c:204` `void proc_sec_exec(int pid)` -- execve keeps the filters and no_new_privs (Linux) and makes the fresh * image dumpable again.
- `proc_sec_set_exe` (function) `kernel/proc_sec.c:210` `void proc_sec_set_exe(int pid, const char *resolved)`
- `proc_sec_exe` (function) `kernel/proc_sec.c:216` `const char *proc_sec_exe(int pid)`
- `sec_bit` (function) `kernel/proc_sec.c:221` `static int sec_bit(int n, int *word, unsigned long long *bit)`
- `seccomp_deny_one` (function) `kernel/proc_sec.c:228` `int seccomp_deny_one(int pid, int n)`
- `seccomp_allow_one` (function) `kernel/proc_sec.c:237` `int seccomp_allow_one(int pid, int n)`
- `seccomp_deny_all` (function) `kernel/proc_sec.c:246` `int seccomp_deny_all(int pid)`
- `seccomp_denied` (function) `kernel/proc_sec.c:252` `int seccomp_denied(int pid, int n)`
- `seccomp_mask_word` (function) `kernel/proc_sec.c:260` `unsigned long seccomp_mask_word(int pid, int word)`
- `sec_kill` (function) `kernel/proc_sec.c:266` `static void sec_kill(long n, int whole_group)` -- int seccomp_denied(int pid, int n) { int w; unsigned long long b; if (!pid_ok(pid)) return 0; if (!sec_bit(n, &w...
- `proc_sec_filter` (function) `kernel/proc_sec.c:272` `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret)`
- `sec_install` (function) `kernel/proc_sec.c:327` `static long sec_install(const sbpf_insn *prog, unsigned len, int strict)` -- Validate and push one program onto the caller's chain. strict skips the * no_new_privs requirement, as Linux strict...
- `sec_install_user` (function) `kernel/proc_sec.c:360` `static long sec_install_user(long ufprog)` -- return ERR_EINVAL; } kfree(scratch); node->ref = 1; node->len = len; node->depth = depth; node->prev = head...
- `proc_sec_prctl` (function) `kernel/proc_sec.c:371` `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5)`
- `proc_sec_seccomp` (function) `kernel/proc_sec.c:426` `long proc_sec_seccomp(long op, long flags, long uargs)`

## kernel/pty.c
Depends on: `headers/pipe.h`, `headers/pty.h`, `headers/sched.h`, `headers/tty.h`
- `pty_pair_of` (function) `kernel/pty.c:39` `static pty_pair_t *pty_pair_of(const struct kfile *f)` -- Docstring: Pair table, heap-owned so .bss stays flat; null when the * allocation failed and every entry point fails...
- `pointer` (function) `kernel/pty.c:52` `* context pointer (the console installs its own single sink the same way). */
static void pty_put...`
- `pty_putc0` (function) `kernel/pty.c:58` `static void pty_putc0(int c)`
- `pty_putc1` (function) `kernel/pty.c:59` `static void pty_putc1(int c)`
- `pty_putc2` (function) `kernel/pty.c:60` `static void pty_putc2(int c)`
- `pty_putc3` (function) `kernel/pty.c:61` `static void pty_putc3(int c)`
- `pty_sig_pgrp` (function) `kernel/pty.c:68` `static void pty_sig_pgrp(int pgid, int sig)` -- Docstring: ISIG hook of a pty slave: the signal character goes to the * slave's foreground group, never to the...
- `pty_init` (function) `kernel/pty.c:74` `void pty_init(void)`
- `pty_kfile` (function) `kernel/pty.c:87` `static KFILE *pty_kfile(pty_pair_t *p, int master)` -- void pty_init(void) { if (ptys != 0) return; ptys = (pty_pair_t *)kmalloc(PTY_PAIRS * sizeof(*ptys)); if (ptys == 0)...
- `pty_slave_index` (function) `kernel/pty.c:104` `static int pty_slave_index(const char *path)` -- Docstring: Parse "/dev/pts/<d>" into its index; -1 when the name is not * exactly the prefix plus one decimal digit.
- `pty_kfopen` (function) `kernel/pty.c:114` `int pty_kfopen(const char *path, struct kfile **out)`
- `pty_is_pty` (function) `kernel/pty.c:170` `int pty_is_pty(const struct kfile *f)`
- `pty_is_master` (function) `kernel/pty.c:175` `int pty_is_master(const struct kfile *f)`
- `pty_read` (function) `kernel/pty.c:180` `unsigned long pty_read(struct kfile *f, void *buf, unsigned long n)`
- `pty_write` (function) `kernel/pty.c:230` `unsigned long pty_write(struct kfile *f, const void *buf, unsigned long n)`
- `pty_poll` (function) `kernel/pty.c:275` `int pty_poll(struct kfile *f)`
- `pty_readable` (function) `kernel/pty.c:298` `int pty_readable(const struct kfile *f)`
- `pty_at_eof` (function) `kernel/pty.c:310` `int pty_at_eof(const struct kfile *f)`
- `pty_release` (function) `kernel/pty.c:409` `void pty_release(struct kfile *f)`

## kernel/rcu.c
Depends on: `headers/rcu.h`
- `rcu_me` (function) `kernel/rcu.c:13` `static cpu_t *rcu_me(void)`
- `rcu_me` (function) `kernel/rcu.c:17` `static cpu_t *rcu_me(void)` -- else
- `rcu_cpu_valid` (function) `kernel/rcu.c:40` `static int rcu_cpu_valid(int cpu)`
- `rcu_init` (function) `kernel/rcu.c:45` `void rcu_init(void)` -- unsigned long qs[MAX_CPUS]; unsigned long depth[MAX_CPUS]; rcu_slot_t pending[RCU_CB_MAX]; int pending_count...
- `rcu_read_lock` (function) `kernel/rcu.c:63` `void rcu_read_lock(void)` -- for (i = 0; i < MAX_CPUS; i++) { rcu_state.qs[i] = 0; rcu_state.depth[i] = 0; } for (i = 0; i < RCU_CB_MAX; i++) {...
- `rcu_read_unlock` (function) `kernel/rcu.c:75` `void rcu_read_unlock(void)` -- /** Docstring: Enter a read section on the current CPU.
- `rcu_deref` (function) `kernel/rcu.c:88` `void *rcu_deref(void *volatile *pp)` -- /** Docstring: Leave a read section.
- `rcu_publish` (function) `kernel/rcu.c:94` `void rcu_publish(void *volatile *pp, void *v)` -- return; spin_lock_irqsave(&rcu_state.lock, &flags); if (rcu_state.depth[cpu] > 0) rcu_state.depth[cpu]...
- `rcu_note_tick` (function) `kernel/rcu.c:126` `void rcu_note_tick(int cpu)` -- if (rcu_state.pending_count >= RCU_CB_MAX) { r = RCU_ERR_FULL; } else { rcu_slot_t *s =...
- `rcu_note_idle` (function) `kernel/rcu.c:137` `void rcu_note_idle(int cpu)` -- } /** Docstring: Record a quiescent state for cpu at the current epoch. void rcu_note_tick(int cpu) { irqflags_t...
- `rcu_poll` (function) `kernel/rcu.c:152` `void rcu_poll(void)` -- Docstring: Advance the epoch and run due callbacks.
- `expires` (function) `kernel/rcu.c:193` `* expires (ticks stalled, never a hang). No completion assert is
 * possible here by design: a re...`

## kernel/redirect.c
- `shell_report_exit` (function) `kernel/redirect.c:11` `void shell_report_exit(int code)`
- `shell_report_crash` (function) `kernel/redirect.c:20` `void shell_report_crash(const char *name)`
- `shell_report` (function) `kernel/redirect.c:27` `void shell_report(const char *what, const char *detail)`
- `shell_take_redirect` (function) `kernel/redirect.c:35` `int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode)`

## kernel/sched.c
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/hal_io.h`, `headers/arch/x86/msr.h`, `headers/drivers/mouse.h`, `headers/drivers/xhci.h`, `headers/exec_image.h`, `headers/futex.h`, `headers/ksignal.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/pledge.h`, `headers/proc_sec.h`, `headers/procfs.h`, `headers/rcu.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/smp.h`, `headers/spawn.h`, `headers/sync.h`, `headers/tick.h`, `headers/tlb.h`, `headers/vga_fb.h`
- `sched_tick_audio` (function) `kernel/sched.c:32` `static void sched_tick_audio(void *ctx)` -- #include "ksignal.h" #include "bootdefs.h" #include "vga_fb.h" #include "sb16.h" #include "pcm2.h" #include...
- `sched_tick_desktop` (function) `kernel/sched.c:38` `static void sched_tick_desktop(void *ctx)` -- #include "tick.h" #include "arch/x86/hal_io.h" #include "arch/x86/msr.h" #include "drivers/mouse.h" #include...
- `sched_tick_usb` (function) `kernel/sched.c:49` `static void sched_tick_usb(void *ctx)` -- Docstring: USB tick adapter.
- `user_trampoline` (function) `kernel/sched.c:73` `extern void user_trampoline(void);`
- `fork_trampoline` (function) `kernel/sched.c:74` `extern void fork_trampoline(void);`
- `proc_inherit_ids` (function) `kernel/sched.c:83` `static void proc_inherit_ids(proc_t *child, const proc_t *parent)` -- New slots inherit the parent's process group and session like fork does; a parentless slot (the pid-0 shell) leads...
- `exec_enter` (function) `kernel/sched.c:92` `extern void exec_enter(unsigned long frame);`
- `read_cr3` (function) `kernel/sched.c:94` `static inline unsigned long read_cr3(void)`
- `PROC_KSTACK_OFF` (function) `kernel/sched.c:102` `* PROC_KSTACK_OFF (it cannot use C here). The asm derives both * immediates from headers/syscall_asm.h, so this...`
- `descriptor` (function) `kernel/sched.c:118` `* descriptor (two slots) per CPU past the 5 stage-2 entries. */ _Static_assert((5 + 2 * MAX_CPUS) * 8 ==...`
- `here` (function) `kernel/sched.c:149` `* smp_ap_idle_loop here (idle_proc ctx.rsp points at the top). */ static char ap_idle_stack[MAX_CPUS][4096]...`
- `kstack_paint` (function) `kernel/sched.c:192` `static void kstack_paint(uint64_t top, unsigned long size)`
- `kstack_usage` (function) `kernel/sched.c:201` `static int kstack_usage(uint64_t top, unsigned long size,
                        unsigned long *...` -- allocation rate only, never in the ISR path; the report is fail-closed * (a dead canary prints OVERFLOW, never a...
- `kstack_is_slot_end` (function) `kernel/sched.c:220` `static int kstack_is_slot_end(uint64_t v)` -- pid of a live process still standing on the stack slot ending at top (its kernel stack, or the stack its open...
- `kstack_of` (function) `kernel/sched.c:230` `static uint64_t kstack_of(int j)` -- The stack slot process j stands on: PCB.kstack between syscalls, the entry's saved top while a syscall is open (the...
- `kstack_owner` (function) `kernel/sched.c:237` `static int kstack_owner(uint64_t top)`
- `kstack_scan_serial` (function) `kernel/sched.c:252` `static void kstack_scan_serial(void)` -- Serial-only stack census for the exception dump: every pool slot in use, its owner and high-water mark, and "CANARY...
- `alloc_kstack` (function) `kernel/sched.c:283` `static uint64_t alloc_kstack(void)`
- `live` (function) `kernel/sched.c:307` `* every reap leaked its own stack and released a neighbour that could
 * still be live (two procs...`
- `MXCSR` (function) `kernel/sched.c:327` `* A fresh image is explicit zeros plus the default MXCSR (0x1F80, all
 * exceptions masked): fxsa...`
- `fpu_restore_from` (function) `kernel/sched.c:335` `static inline void fpu_restore_from(void *area)`
- `fpu_alloc_clean` (function) `kernel/sched.c:339` `static void *fpu_alloc_clean(void)`
- `fpu_free_proc` (function) `kernel/sched.c:357` `static void fpu_free_proc(proc_t *p)`
- `vma_ctx_alloc` (function) `kernel/sched.c:363` `vma_ctx_t *vma_ctx_alloc(void)` -- Per-process VMA contexts (vma.h contract; defined here so vma.c stays * host-testable).
- `vma_ctx_free` (function) `kernel/sched.c:373` `void vma_ctx_free(vma_ctx_t *c)`
- `copy` (function) `kernel/sched.c:383` `* copy (fail closed, fork refuses) instead of forging pointers. */
/* Name the link a fork could ...`
- `vma_ctx_copy` (function) `kernel/sched.c:392` `static vma_ctx_t *vma_ctx_copy(vma_ctx_t *src)`
- `vma_owned` (function) `kernel/sched.c:467` `static int vma_owned(proc_t *p)`
- `sched_lock` (function) `kernel/sched.c:473` `* hold sched_lock (+mm_lock at the swap sites);`
- `vma_save_proc` (function) `kernel/sched.c:475` `static void vma_save_proc(proc_t *p)` -- Rebind the global VMA view alongside the brk/mmap view.
- `vma_load_proc` (function) `kernel/sched.c:479` `static void vma_load_proc(proc_t *p)`
- `mm_owner` (function) `kernel/sched.c:493` `static proc_t *mm_owner(proc_t *p)` -- The process whose brk/mmap/VMA view an address space lives in: p itself unless p is a CLONE_VM thread, then the...
- `mm_view_enter` (function) `kernel/sched.c:515` `static void mm_view_enter(proc_t *nxt)` -- Make the globals describe nxt's address space before nxt runs, from any entry path (a switch, the timer, or the idle...
- `cwd_sync_current_locked` (function) `kernel/sched.c:537` `static void cwd_sync_current_locked(void)` -- Docstring: Flush the live fs_cwd into the address-space owner before creating a child, since cwd edits happen in the...
- `mm_view_claim_current` (function) `kernel/sched.c:549` `void mm_view_claim_current(void)` -- The running process installed a fresh view itself (execve, spawn * restore): it is the holder from now on.
- `kstack_report` (function) `kernel/sched.c:556` `void kstack_report(void)` -- Serial-observable stack health: per-proc high-water marks plus the legacy 32 KB syscall stack, ending in `kstack...
- `schedtop_report` (function) `kernel/sched.c:599` `void schedtop_report(void)` -- `schedtop` -- one screenful of scheduler state: uptime from the 100 Hz tick, per-CPU current pid, then one row per...
- `slot` (function) `kernel/sched.c:603` `* must not eat a quarter of a 16 KB slot (see the stack discipline * contract in CLAUDE.md). Fail-closed on OOM. */...`
- `sys_ticks` (function) `kernel/sched.c:663` `* sys_ticks (PIT 100 Hz on the BSP, broadcast as IPIs to APs);`
- `irqstat_report` (function) `kernel/sched.c:667` `void irqstat_report(void)` -- `irqstat` -- interrupt arrivals per source.
- `net_counters` (function) `kernel/sched.c:670` `extern void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);`
- `stub` (function) `kernel/sched.c:685` `* gdb stub (`make gdb`, then `target remote :1234` from the host). These
 * helpers are the seria...`
- `gdb_dump_report` (function) `kernel/sched.c:732` `void gdb_dump_report(unsigned long addr, unsigned long len)`
- `sched_idle_on_kernel_cr3` (function) `kernel/sched.c:758` `int sched_idle_on_kernel_cr3(int cpu)` -- 1 when cpu's idle context runs on the kernel tables (the `smp` builtin * reports it as idle_cr3=kernel|stale).
- `idt_set` (function) `kernel/sched.c:780` `static void idt_set(int vec, void (*h)(void))` -- Parked trap frames for preempted ring-3 contexts, one slot per pid.
- `idt_init` (function) `kernel/sched.c:791` `static void idt_init(void)`
- `pic_init` (function) `kernel/sched.c:807` `static void pic_init(void)` -- NMI is the TLB shootdown (kernel/mm/tlb.c): its own gate, its own * IST stack, never the trap-frame path....
- `IRQ4` (function) `kernel/sched.c:831` `* IRQ4 (COM1 receive, only to end a halt) + * IRQ5 (Sound Blaster 16 DMA done). In the mask register a bit set *...`
- `pit_init` (function) `kernel/sched.c:842` `static void pit_init(void)` -- Master: unmask IRQ0 (timer) + IRQ1 (keyboard) + IRQ2 (cascade) + IRQ4 (COM1 receive, only to end a halt) + IRQ5...
- `pic_eoi` (function) `kernel/sched.c:849` `static void pic_eoi(int irq)`
- `tss_write_desc` (function) `kernel/sched.c:856` `static void tss_write_desc(int cpu)`
- `tss_init` (function) `kernel/sched.c:873` `static void tss_init(void)`
- `tss_init_ap` (function) `kernel/sched.c:905` `void tss_init_ap(int cpu)` -- Load this AP's task register.
- `context` (function) `kernel/sched.c:923` `* context (anything entered via k_exec_user) is inside a syscall
 * (entry swapped 0 in), and a c...`
- `point` (function) `kernel/sched.c:936` `* return address as the resume point ("continue the ISR"), which
 * required the stranded ISR fra...`
- `FSBASE` (function) `kernel/sched.c:948` `* for FSBASE (per-proc TLS): a thread preempted after arch_prctl * would otherwise resume with whatever base the...`
- `sched_next_locked` (function) `kernel/sched.c:968` `static int sched_next_locked(int start, int filter)` -- Fair-share scan with sched_lock HELD.
- `sched_set_nice` (function) `kernel/sched.c:986` `int sched_set_nice(int pid, int nice)` -- for (t = 0; t < MAX_PROCS; t++) { int cand = (start + 1 + t) % MAX_PROCS; unsigned long key; if (procs[cand].state...
- `smp_try_claim_hint` (function) `kernel/sched.c:997` `static int smp_try_claim_hint(int pid, int vm_only)` -- Claim one READY thread for this CPU's idle loop (the AP only claims CLONE_VM threads): marks it RUNNING under lock...
- `smp_claim_thread_v` (function) `kernel/sched.c:1013` `static int smp_claim_thread_v(int vm_only)`
- `smp_ap_idle_loop` (function) `kernel/sched.c:1059` `void smp_ap_idle_loop(void)` -- AP idle loop: hlt until a CLONE_VM thread is ready, run it, repeat.
- `sched_ap_preempt` (function) `kernel/sched.c:1093` `static void sched_ap_preempt(trap_frame_t *frame)` -- AP timer preemption: time-slice the AP's current CLONE_VM thread with the next READY one.
- `smp_any_ap_idle` (function) `kernel/sched.c:1163` `static int smp_any_ap_idle(void)` -- True when some AP is idle.
- `rlimit_cpu_exceeded` (function) `kernel/sched.c:1199` `int rlimit_cpu_exceeded(int pid)`
- `isr_dispatch` (function) `kernel/sched.c:1222` `void isr_dispatch(int vector, trap_frame_t *frame)`
- `syscall` (function) `kernel/sched.c:1342` `* outgoing syscall (see sched_rearm_kgs). Without * this the next entry swapgs puts garbage under GS * and the pid...`
- `BSP` (function) `kernel/sched.c:1802` `* CPU believe it is the BSP (wrong per-CPU identity, two CPUs
         * running the shell contex...`
- `proc_get` (function) `kernel/sched.c:1843` `proc_t *proc_get(int pid)`
- `proc_create` (function) `kernel/sched.c:1849` `int proc_create(const char *name, int parent_pid)`
- `cred_group_apply` (function) `kernel/sched.c:1952` `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c,
                     uint3...`
- `cred_group_setgroups` (function) `kernel/sched.c:1971` `int cred_group_setgroups(uint32_t n, const uint32_t *list)`
- `cred_group_get` (function) `kernel/sched.c:1989` `void cred_group_get(cred_t *out)`
- `proc_spawn_elf_inner` (function) `kernel/sched.c:2019` `static int proc_spawn_elf_inner(const char *name, void *data, unsigned size,
                   i...` -- Spawn body: runs with the timer held off by the wrapper below, so page-table construction, heap allocation and the...
- `proc_spawn_elf` (function) `kernel/sched.c:2194` `int proc_spawn_elf(const char *name, void *data, unsigned size,
                   int argc, char...` -- Atomic spawn wrapper: the whole construction (page tables, image copy, stack, publish) runs with the timer held off...
- `schedule` (function) `kernel/sched.c:2236` `* that keeps schedule()'s own rbp runs the caller's frame accesses
 * (locals, leave/ret) on the ...`
- `io_event_seq` (function) `kernel/sched.c:2248` `unsigned io_event_seq(void)`
- `end_naps` (function) `kernel/sched.c:2254` `static void end_naps(int kinds)` -- Make napping slots runnable.
- `io_event_post` (function) `kernel/sched.c:2261` `void io_event_post(void)`
- `publish_parked` (function) `kernel/sched.c:2269` `static void publish_parked(proc_t *p)` -- Publish a slot whose context is complete: runnable after a plain yield, asleep for a nap.
- `frame_posted` (function) `kernel/sched.c:2283` `static int frame_posted(void)`
- `nap` (function) `kernel/sched.c:2287` `static void nap(int kind, unsigned seq)`
- `io_event_nap` (function) `kernel/sched.c:2302` `void io_event_nap(unsigned seq)`
- `tick_nap` (function) `kernel/sched.c:2306` `void tick_nap(void)`
- `others_ready` (function) `kernel/sched.c:2316` `static int others_ready(void)` -- 1 when a process other than the caller has work: ready and not itself in * idle_rest.
- `idle_rest` (function) `kernel/sched.c:2326` `int idle_rest(int (*pending)(void))` -- Several processes may rest at once, each waiting for something of its own, so the round after a halt yields: every...
- `schedule` (function) `kernel/sched.c:2348` `void schedule(void)`
- `yield` (function) `kernel/sched.c:2437` `void yield(void)`
- `returns` (function) `kernel/sched.c:2445` `* that returns (and the resumed thread returns with IF=1). */ arch_irq_disable();`
- `do_exit` (function) `kernel/sched.c:2452` `void do_exit(int code)`
- `do_thread_spawn` (function) `kernel/sched.c:2535` `long do_thread_spawn(unsigned long fn, unsigned long stack,
                     unsigned long arg)` -- frame is ambiguous, this one starts cleanly at fn(arg) on the given stack:  child RIP = fn, child RSP = stack, child...
- `registers` (function) `kernel/sched.c:2575` `* registers (float args would need XMM inheritance, which the * arg-passing contract does not carry: fn takes one...`
- `itself` (function) `kernel/sched.c:2766` `* the shell itself (use mrun first), and a CLONE_VM thread forking
 * would duplicate shared stat...`
- `ctx_from_frame` (function) `kernel/sched.c:2789` `static void ctx_from_frame(ctx_regs_t *c, const syscall_frame_t *f)` -- Every register Linux preserves across a syscall, copied into a child's * PCB so it resumes after the syscall exactly...
- `fork_child_settid` (function) `kernel/sched.c:2807` `void fork_child_settid(void)` -- First code a fork or clone child runs (fork_trampoline, its own window live): store its tid at the...
- `do_fork` (function) `kernel/sched.c:2816` `long do_fork(void)`
- `fork_report` (function) `kernel/sched.c:2822` `static void fork_report(const char *what)` -- A fork that fails names the resource that ran out (failure paths * report): -ENOMEM alone cannot tell a heap leak...
- `proc_group` (function) `kernel/sched.c:2831` `static int proc_group(const proc_t *p)` -- Thread group a slot belongs to: the leader's pid for a CLONE_THREAD * member, the slot itself otherwise.
- `proc_group_of` (function) `kernel/sched.c:2835` `int proc_group_of(int pid)`
- `child_of_current` (function) `kernel/sched.c:2843` `static int child_of_current(const proc_t *child)` -- 1 when child belongs to the caller's process: recorded under its thread * group, or created by this very thread...
- `wake_child_waiters_locked` (function) `kernel/sched.c:2851` `void wake_child_waiters_locked(int parent)` -- Wake the threads of a process sleeping in wait4: a child may be waited * for by any of them.
- `globals` (function) `kernel/sched.c:2861` `* running address space lives in the globals (mm_view_enter);`
- `fork_copy_mm` (function) `kernel/sched.c:2864` `static void fork_copy_mm(proc_t *child, proc_t *cur)` -- Give a fork child its parent's break, map cursor and VMA tree.
- `arch_proc_maps` (function) `kernel/sched.c:2883` `unsigned arch_proc_maps(char *buf, unsigned cap)` -- One line per region of the caller's address space, lowest address first * within each group: the image with its...
- `do_fork_ex` (function) `kernel/sched.c:2910` `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid)`
- `shares` (function) `kernel/sched.c:2928` `* thread on another CPU kept its writable translation and wrote straight * into frames the child now shares (the...`
- `MSR` (function) `kernel/sched.c:2966` `* in the MSR (the PCB field refreshes on switch-out) and its FPU * regs live in the CPU (the PCB image refreshes on...`
- `do_clone_thread` (function) `kernel/sched.c:3074` `static long do_clone_thread(unsigned long flags, unsigned long newsp,
                           ...` -- NPTL thread (clone with CLONE_VM|CLONE_SIGHAND|CLONE_THREAD): same window and fd view, resumes after the syscall on...
- `kill_group_threads_locked` (function) `kernel/sched.c:3203` `static void kill_group_threads_locked(int tgid, int except)` -- Zombify every live CLONE_THREAD member of a group except one pid.
- `do_group_exit` (function) `kernel/sched.c:3224` `void do_group_exit(int code)` -- Linux exit_group(2) and fatal-signal semantics, minus the caller's own exit (the caller follows with do_exit or...
- `aslr_mix` (function) `kernel/sched.c:3254` `static unsigned long aslr_mix(unsigned long salt)`
- `aslr_stack_bytes` (function) `kernel/sched.c:3263` `unsigned long aslr_stack_bytes(void)`
- `aslr_brk_pages` (function) `kernel/sched.c:3264` `unsigned long aslr_brk_pages(void)`
- `aslr_mmap_pages` (function) `kernel/sched.c:3265` `unsigned long aslr_mmap_pages(void)`
- `aslr_dyn_base` (function) `kernel/sched.c:3266` `unsigned long aslr_dyn_base(void)`
- `cli` (function) `kernel/sched.c:3275` `* cli (disk PIO must never run with the timer held off);`
- `adopt` (function) `kernel/sched.c:3289` `* adopt (armed by Linux O_CLOEXEC on open);`
- `do_execve` (function) `kernel/sched.c:3293` `long do_execve(char *kpath, int kargc, char **kargv)` -- Scope, fail-closed: the caller must be an isolated non-CLONE_VM ring-3 proc (pid 0 has no own window; a thread...
- `proc_running_anywhere` (function) `kernel/sched.c:3503` `static int proc_running_anywhere(int pid)` -- A zombie may still be finishing its exit tail (schedule()'s save and switch) on its own kernel stack on some CPU...
- `reap_autoreap_locked` (function) `kernel/sched.c:3512` `static void reap_autoreap_locked(int tgid)` -- Reclaim every auto-reaped (CLONE_THREAD) zombie, or only those of one * thread group when tgid >= 0.
- `alloc_pid_locked` (function) `kernel/sched.c:3524` `static int alloc_pid_locked(void)` -- First free pid slot after reclaiming finished threads, or -1.
- `group_threads_live_locked` (function) `kernel/sched.c:3536` `static int group_threads_live_locked(int tgid)` -- 1 while a thread of group tgid has not finished exiting: still alive, or a zombie some CPU is still running on.
- `waitpid_scan` (function) `kernel/sched.c:3547` `static int waitpid_scan(int pid, int *found)`
- `child_wait_sleep_locked` (function) `kernel/sched.c:3570` `static void child_wait_sleep_locked(proc_t *cur)` -- Mark the caller asleep in wait4.
- `do_waitpid` (function) `kernel/sched.c:3575` `int do_waitpid(int pid)`
- `waitpid_has_child` (function) `kernel/sched.c:3593` `static int waitpid_has_child(int pid)` -- 1 when the caller has a waitable child matching pid (-1 = any): one that is not an auto-reaped thread, in any state...
- `do_waitpid_linux` (function) `kernel/sched.c:3647` `int do_waitpid_linux(int pid, int options, int *found, int *kind,
                     unsigned l...`
- `waitid_match` (function) `kernel/sched.c:3669` `static int waitid_match(const proc_t *p, int idtype, long id)` -- rc = waitpid_scan_event(pid, options, found, kind, cpu_out); if (rc == WAITPID_NONE && !waitpid_has_child(pid)) rc =...
- `waitid_scan_locked` (function) `kernel/sched.c:3683` `static int waitid_scan_locked(int idtype, long id, int options, int *found,
                     ...` -- Docstring: Scan children for waitid under sched_lock; returns 1 when * one matched, filling pid/kind/code/uid/cpu...
- `waitid_has_child` (function) `kernel/sched.c:3730` `static int waitid_has_child(int idtype, long id)`
- `do_waitid_linux` (function) `kernel/sched.c:3740` `int do_waitid_linux(int idtype, long id, int options, int *found, int *kind,
                    ...`
- `shell_reap_nb` (function) `kernel/sched.c:3767` `int shell_reap_nb(int *pid_out, int *code_out)` -- Reap one zombie child for `jobs`/auto-reap messages: returns 1 with * pid+code, or 0 when none is ready.
- `shell_reap_one` (function) `kernel/sched.c:3781` `int shell_reap_one(int pid, int *code_out)` -- Reap one specific zombie child (foreground wait).
- `shell_nchildren` (function) `kernel/sched.c:3793` `int shell_nchildren(void)` -- Reap one specific zombie child (foreground wait).
- `do_kill` (function) `kernel/sched.c:3819` `int do_kill(int pid)` -- True kill: the TARGET becomes a zombie for its parent to reap (its stack/tables free in do_waitpid, never here).
- `do_kill_code` (function) `kernel/sched.c:3825` `int do_kill_code(int pid, int code)` -- End pid with exit code (negative: killed by signal -code, as wait4 * reports it).
- `do_getpgid` (function) `kernel/sched.c:3858` `int do_getpgid(int pid)` -- Process group and session helpers (docs/spec/users.md): the syscall layer passes raw Linux arguments here, so 0...
- `do_getsid` (function) `kernel/sched.c:3874` `int do_getsid(int pid)`
- `do_setpgid` (function) `kernel/sched.c:3890` `int do_setpgid(int pid, int pgid)`
- `do_setsid` (function) `kernel/sched.c:3922` `int do_setsid(void)`
- `timer_tick` (function) `kernel/sched.c:3938` `void timer_tick(void)`
- `sched_init` (function) `kernel/sched.c:3943` `void sched_init(void)`
- `it` (function) `kernel/sched.c:3953` `* it (SPAWN/exec point proc 0 here transiently);`
- `park` (function) `kernel/sched.c:4006` `* an image its live FPU registers would be dropped by the preempt * park (the save path skips a null area). */...`
- `zeroed` (function) `kernel/sched.c:4017` `* still zeroed (kmemset happens inside idt_init) faults through a * null gate. Handlers for 32/33/44 are safe...`

## kernel/scrollback.c
- `vga_scroll` (function) `kernel/scrollback.c:4` `* Captured lazily from vga_scroll();`
- `sb_init` (function) `kernel/scrollback.c:17` `void sb_init(void)`
- `sb_capture_row0` (function) `kernel/scrollback.c:23` `void sb_capture_row0(void)`
- `sb_reset` (function) `kernel/scrollback.c:34` `void sb_reset(void)`
- `sb_get_count` (function) `kernel/scrollback.c:38` `int sb_get_count(void)`
- `sb_get_head` (function) `kernel/scrollback.c:39` `int sb_get_head(void)`
- `sb_get_char` (function) `kernel/scrollback.c:41` `char sb_get_char(int row, int col)`

## kernel/seccomp_bpf.c
Depends on: `headers/seccomp_bpf.h`
- `sbpf_opcode_ok` (function) `kernel/seccomp_bpf.c:17` `static int sbpf_opcode_ok(const sbpf_insn *in)` -- Freestanding: no libc, no kernel state; the same object links into the kernel and into the host test.  #include...
- `sbpf_check` (function) `kernel/seccomp_bpf.c:69` `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch)`
- `sbpf_load_word` (function) `kernel/seccomp_bpf.c:114` `static unsigned int sbpf_load_word(const sbpf_data *d, unsigned off)` -- scratch[pc + 1u + in->k] &= (unsigned short)memvalid; } else { scratch[pc + 1u + in->jt] &= (unsigned...
- `sbpf_run` (function) `kernel/seccomp_bpf.c:120` `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d)`
- `sbpf_action_rank` (function) `kernel/seccomp_bpf.c:194` `int sbpf_action_rank(unsigned int action)`

## kernel/select.c
Depends on: `headers/ksignal.h`, `headers/net.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/select_map.h`, `headers/syscalls_desktop.h`
Imported by: `mcp/mcp_dbg_driver.py`, `mcp/mcp_dogfood.py`, `mcp/test_minios_mcp.py`, `progs/src/lxsel.c`, `progs/src/test_py.py`, `tls_test.c`, `tools/boot_wl.py`, `tools/gdb_repro.py`, `tools/minios_cli.py`, `tools/minios_gui.py`, `tools/repro_gui.py`
- `select_timeout_ms` (function) `kernel/select.c:37` `static int select_timeout_ms(const long *t, int pselect, long *out)` -- Convert a sanitized timeval/timespec to a net_sys_poll budget: 0 polls once, -1 waits forever (net_sys_poll's...
- `epoll_map_poll` (function) `kernel/select.c:180` `static unsigned int epoll_map_poll(int poll_rev, unsigned int want)` -- Docstring: Translate poll(2) bits into the requested epoll event set * plus the always-reported error/hangup bits.
- `epoll_item_live_locked` (function) `kernel/select.c:193` `static int epoll_item_live_locked(const struct epoll_item *it)` -- Docstring: 1 when the watched fd still names the same description.
- `sys_linux_epoll_create1` (function) `kernel/select.c:214` `long sys_linux_epoll_create1(long a1, long a2, long a3, long a4,
                             lon...` -- Docstring: Create one epoll instance descriptor, close-on-exec when * EPOLL_CLOEXEC is set.
- `epoll_release` (function) `kernel/select.c:241` `void epoll_release(struct epoll_state *st)`
- `epoll_wait_file` (function) `kernel/select.c:351` `static long epoll_wait_file(long epfd, long out, long maxevents, long timeout_ms)` -- Docstring: epoll_wait core: scans the interest set under the per-epoll lock, polls each live item outside it, honors...
- `epoll_poll_revents` (function) `kernel/select.c:433` `int epoll_poll_revents(KFILE *f)` -- Docstring: Readiness of the epoll descriptor itself for poll/epoll: translated from each live item's epoll event...
- `sys_linux_epoll_ctl` (function) `kernel/select.c:468` `long sys_linux_epoll_ctl(long a1, long a2, long a3, long a4,
                         long a5, lo...` -- Docstring: epoll_ctl(233): validate and copy one epoll_event then * call the instance mutator.
- `sys_linux_epoll_wait` (function) `kernel/select.c:492` `long sys_linux_epoll_wait(long a1, long a2, long a3, long a4,
                          long a5, ...` -- kmemcpy(&events, raw, sizeof(events)); kmemcpy(&data, raw + 4, sizeof(data)); if (events & ~(unsigned...
- `sys_linux_epoll_pwait` (function) `kernel/select.c:504` `long sys_linux_epoll_pwait(long a1, long a2, long a3, long a4,
                           long a5...` -- /** Docstring: epoll_wait(232): wait for ready events on an epoll fd. long sys_linux_epoll_wait(long a1, long a2...
- `sys_linux_ppoll` (function) `kernel/select.c:530` `long sys_linux_ppoll(long a1, long a2, long a3, long a4, long a5, long a6)` -- Docstring: ppoll(271): poll(2) with a timespec timeout and optional * temporary signal mask.

## kernel/serial.c
Depends on: `headers/sched.h`
- `reg_write` (function) `kernel/serial.c:22` `static void reg_write(int reg, unsigned char value)`
- `serial_init` (function) `kernel/serial.c:26` `void serial_init(void)`
- `serial_tx_ready` (function) `kernel/serial.c:36` `static int serial_tx_ready(void)`
- `serial_rx_ready` (function) `kernel/serial.c:38` `static int serial_rx_ready(void)` -- } void serial_init(void) { reg_write(1, 0x00); reg_write(3, 0x80); reg_write(0, 0x01); reg_write(1, 0x00)...
- `serial_irq_enable` (function) `kernel/serial.c:45` `void serial_irq_enable(void)` -- Docstring: Let received bytes raise IRQ4.
- `serial_putc` (function) `kernel/serial.c:49` `void serial_putc(char c)`
- `serial_e_count` (function) `kernel/serial.c:54` `unsigned long serial_e_count(void)`
- `serial_puts` (function) `kernel/serial.c:56` `void serial_puts(const char *s)`
- `serial_available` (function) `kernel/serial.c:58` `int serial_available(void)`
- `serial_getc` (function) `kernel/serial.c:60` `int serial_getc(void)`

## kernel/settings.c
Depends on: `headers/drivers/kbd.h`, `headers/minifs.h`, `headers/net/net_config.h`, `headers/pcspk.h`, `headers/rtc.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/vga_fb.h`, `headers/wm_layout.h`
- `get_resolution` (function) `kernel/settings.c:39` `static int get_resolution(void)`
- `set_resolution` (function) `kernel/settings.c:40` `static void set_resolution(int v)`
- `get_effects` (function) `kernel/settings.c:42` `static int get_effects(void)`
- `get_volume` (function) `kernel/settings.c:43` `static int get_volume(void)`
- `set_volume` (function) `kernel/settings.c:44` `static void set_volume(int v)`
- `get_clock` (function) `kernel/settings.c:45` `static int get_clock(void)`
- `set_clock` (function) `kernel/settings.c:46` `static void set_clock(int v)`
- `get_offset` (function) `kernel/settings.c:47` `static int get_offset(void)`
- `set_offset` (function) `kernel/settings.c:48` `static void set_offset(int v)`
- `get_speed` (function) `kernel/settings.c:49` `static int get_speed(void)`
- `set_speed` (function) `kernel/settings.c:50` `static void set_speed(int v)`
- `get_keyboard` (function) `kernel/settings.c:51` `static int get_keyboard(void)`
- `set_keyboard` (function) `kernel/settings.c:52` `static void set_keyboard(int v)`
- `set_layout` (function) `kernel/settings.c:53` `static void set_layout(int v)`
- `get_layout` (function) `kernel/settings.c:55` `static int get_layout(void)` -- static int get_effects(void) { return vga_fx_enabled(); } static int get_volume(void) { return...
- `get_seconds` (function) `kernel/settings.c:60` `static int get_seconds(void)`
- `set_seconds` (function) `kernel/settings.c:61` `static void set_seconds(int v)`
- `get_date` (function) `kernel/settings.c:62` `static int get_date(void)`
- `set_date` (function) `kernel/settings.c:63` `static void set_date(int v)`
- `get_left` (function) `kernel/settings.c:64` `static int get_left(void)`
- `set_left` (function) `kernel/settings.c:65` `static void set_left(int v)`
- `get_natural` (function) `kernel/settings.c:66` `static int get_natural(void)`
- `set_natural` (function) `kernel/settings.c:67` `static void set_natural(int v)`
- `get_terminal_size` (function) `kernel/settings.c:68` `static int get_terminal_size(void)`
- `set_terminal_size` (function) `kernel/settings.c:69` `static void set_terminal_size(int v)`
- `get_name_server` (function) `kernel/settings.c:77` `static int get_name_server(void)`
- `set_name_server` (function) `kernel/settings.c:79` `static void set_name_server(int v)` -- static void set_left(int v) { left_handed = v; } static int get_natural(void) { return natural_scroll; } static void...
- `settings_clock_chars` (function) `kernel/settings.c:113` `int settings_clock_chars(void)`
- `settings_clock_text` (function) `kernel/settings.c:118` `int settings_clock_text(char *out)`
- `settings_pointer_buttons` (function) `kernel/settings.c:137` `int settings_pointer_buttons(int buttons)`
- `settings_pointer_wheel` (function) `kernel/settings.c:143` `int settings_pointer_wheel(int ticks)`
- `settings_pointer_scale` (function) `kernel/settings.c:147` `int settings_pointer_scale(int axis, int delta)`
- `settings_describe` (function) `kernel/settings.c:154` `int settings_describe(int id, char *out)`
- `settings_get` (function) `kernel/settings.c:164` `int settings_get(int id, char *value)`
- `settings_set` (function) `kernel/settings.c:172` `int settings_set(const char *key, const char *value)`
- `settings_render` (function) `kernel/settings.c:186` `static unsigned settings_render(char *out)` -- int settings_set(const char *key, const char *value) { int id = set_find(key); int v = 0; if (id < 0) return -2; if...
- `settings_init` (function) `kernel/settings.c:198` `void settings_init(void)`
- `settings_poll` (function) `kernel/settings.c:228` `void settings_poll(int now)`

## kernel/shell.c
Depends on: `headers/acpi_hw.h`, `headers/drivers/ahci.h`, `headers/drivers/kbd.h`, `headers/drivers/nvme.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/virtio_net.h`, `headers/drivers/xhci.h`, `headers/editor.h`, `headers/ext4.h`, `headers/fat32.h`, `headers/httpd.h`, `headers/kernel/console_in.h`, `headers/ksignal.h`, `headers/minifetch.h`, `headers/minifs.h`, `headers/net.h`, `headers/net/net_config.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/pcspk.h`, `headers/percpu_rq.h`, `headers/proc_sec.h`, `headers/rtc.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/shell.h`, `headers/smp.h`, `headers/spawn.h`, `headers/startmenu.h`, `headers/tlb.h`, `headers/tty.h`, `headers/vga_fb.h`, `headers/wm_layout.h`, `headers/wm_notify.h`, `headers/zip.h`
- `shell_queue_launch` (function) `kernel/shell.c:99` `void shell_queue_launch(const char *cmd)` -- Queue a desktop-icon command to run after the current user program exits.
- `shell_readline_active` (function) `kernel/shell.c:127` `int shell_readline_active(void)`
- `shell_focus_park` (function) `kernel/shell.c:128` `void shell_focus_park(void)`
- `shell_focus_restore` (function) `kernel/shell.c:133` `void shell_focus_restore(void)`
- `shell_prompt` (function) `kernel/shell.c:160` `static void shell_prompt(void)`
- `shell_run_pipeline` (function) `kernel/shell.c:163` `static int shell_run_pipeline(char **argv, int argc, const char *redir_path, int redir_append, int redirected);`
- `shell_parse_vol` (function) `kernel/shell.c:170` `static int shell_parse_vol(const char *s, unsigned *out)` -- Strict decimal parse for the `vol` builtin: delegates the digit and overflow work to shell_parse_long and clamps the...
- `shell_readline_buf` (function) `kernel/shell.c:196` `void shell_readline_buf(char *buf, int size)` -- Read one line into buf (at most size-1 chars).
- `shell_name_base` (function) `kernel/shell.c:225` `static const char *shell_name_base(const char *path)` -- The component of a ramdisk path after the last '/', or the whole path when * there is no '/'.
- `shell_login_post` (function) `kernel/shell.c:241` `int shell_login_post(const cred_t *c)`
- `shell_session_begin` (function) `kernel/shell.c:248` `static void shell_session_begin(void)`
- `shell_session_end` (function) `kernel/shell.c:257` `static void shell_session_end(void)`
- `shell_complete_tier` (function) `kernel/shell.c:281` `static int shell_complete_tier(const char *nm)` -- Runnable tier of a file name for first-word TAB completion: 0=.elf, 1=.cvm, 2=.o, 3=anything else.
- `shell_complete_replace` (function) `kernel/shell.c:293` `static void shell_complete_replace(char *buf, int size, int *pos,
                               ...`
- `shell_complete_minifs_arg` (function) `kernel/shell.c:314` `static void shell_complete_minifs_arg(const char *word, unsigned long wlen,
                     ...` -- Complete an argument word from MiniFS (the ramdisk loop at the call site covers the ramdisk half).
- `shell_readline` (function) `kernel/shell.c:381` `static void shell_readline(void)`
- `shell_hist_show` (function) `kernel/shell.c:389` `static void shell_hist_show(char *buf, int size, int *pos, const char *text)` -- Redraw the edit line: erase what is shown, then write `text` into buf and onto the console, leaving the text cursor...
- `shell_line_repaint` (function) `kernel/shell.c:411` `static void shell_line_repaint(char *buf, int size, int pos)` -- Repaint the edit line after a cursor move or mid-line edit: erase the whole visible line, rewrite buf, then back the...
- `shell_line_insert` (function) `kernel/shell.c:424` `static void shell_line_insert(char *buf, int size, int *pos, char c)` -- Insert character c into buf at `pos`, shifting the tail right.
- `shell_line_backspace` (function) `kernel/shell.c:433` `static void shell_line_backspace(char *buf, int size, int *pos)` -- Insert character c into buf at `pos`, shifting the tail right.
- `shell_line_delete` (function) `kernel/shell.c:441` `static void shell_line_delete(char *buf, int size, int *pos)` -- kmemmove(buf + *pos + 1, buf + *pos, (unsigned long)(len - *pos + 1)); buf[*pos] = c; (*pos)++; } /* Delete the...
- `shell_line_kill_front` (function) `kernel/shell.c:448` `static void shell_line_kill_front(char *buf, int size, int *pos)` -- int len = (int)kstrlen(buf); if (*pos <= 0) return; kmemmove(buf + *pos - 1, buf + *pos, (unsigned long)(len - *pos...
- `shell_line_kill_tail` (function) `kernel/shell.c:455` `static void shell_line_kill_tail(char *buf, int size, int *pos)` -- static void shell_line_delete(char *buf, int size, int *pos) { int len = (int)kstrlen(buf); if (*pos >= len) return...
- `shell_line_kill_word` (function) `kernel/shell.c:460` `static void shell_line_kill_word(char *buf, int size, int *pos)` -- /* Delete from the cursor to the start of the line (Ctrl+U). static void shell_line_kill_front(char *buf, int size...
- `shell_hist_newest_match` (function) `kernel/shell.c:472` `static int shell_hist_newest_match(const char *prefix, unsigned long plen)` -- Most recent history entry starting with `prefix` (of length plen) that is strictly longer than the prefix, or -1...
- `line` (function) `kernel/shell.c:489` `* to the live line (handled by the caller resetting shell_hist_idx). */
static void shell_hist_na...`
- `shell_readline_hist` (function) `kernel/shell.c:534` `static void shell_readline_hist(char *buf, int size)` -- Shell prompt readline: like shell_readline_buf plus command history.
- `text` (function) `kernel/shell.c:637` `* swallowed the sequence as plain text ("5~" in the * line) and the history was unreachable from the * prompt. */...`
- `root` (function) `kernel/shell.c:708` `* MiniFS root (where the big ELFs live under bare names), * and only the highest-priority non-empty tier is kept. An...`
- `shell_parse` (function) `kernel/shell.c:874` `int shell_parse(char *line, char **argv, int max_args)` -- Docstring: Splits a line into words in place and returns how many.
- `desktop_unflag` (function) `kernel/shell.c:908` `static void desktop_unflag(const char *name);`
- `shell_run_init` (function) `kernel/shell.c:915` `static void shell_run_init(void)` -- Startup commands from etc/init: one shell command per line, `#` comments and blank lines skipped.
- `shell_run` (function) `kernel/shell.c:954` `void shell_run(void)`
- `shell_load` (function) `kernel/shell.c:1027` `static int shell_load(const char *fname, char *progname_out, void **entry_out)`
- `shell_cmd_set` (function) `kernel/shell.c:1091` `static void shell_cmd_set(int argc, char **argv)` -- entry = elf_load(data, data_size, 0); if (entry) { k_register_program(progname_out, (prog_entry_t)entry); kind = 1...
- `shell_cmd_poweroff` (function) `kernel/shell.c:1115` `static void shell_cmd_poweroff(void)` -- Docstring: `poweroff`: ACPI S5 from the parsed FADT and DSDT, then the * legacy QEMU PM port; never returns.
- `shell_cmd_reboot` (function) `kernel/shell.c:1123` `static void shell_cmd_reboot(void)` -- Docstring: `reboot`: FADT reset register, PCI reset port, keyboard * controller pulse, then a triple fault; never...
- `shell_run_dir_for` (function) `kernel/shell.c:1139` `static const ShellRunDir *shell_run_dir_for(const char *name)` -- The toolchain directory that owns `name`, chosen by suffix.
- `shell_file_is_real` (function) `kernel/shell.c:1157` `static int shell_file_is_real(const char *resolved)` -- Is `resolved` (already normalised against the cwd) a real ramdisk file?
- `shell_resolve_run` (function) `kernel/shell.c:1169` `static int shell_resolve_run(const char *name, char *out, unsigned cap)` -- Resolve `name` to a full ramdisk path suitable for running.
- `etrel_path_trusted` (function) `kernel/shell.c:1211` `static int etrel_path_trusted(const char *full)` -- ET_REL trust gate (boyscout fix for ring-0 .o without validation): relocatables execute as kernel extensions, so...
- `shell_run_elf_buf_path` (function) `kernel/shell.c:1251` `static int shell_run_elf_buf_path(const char *data, unsigned size, int argc,
                    ...` -- Run a raw ELF image (ET_REL, ET_EXEC or ET_DYN) already read into `data`. argv[0] is the program name the program sees.
- `shell_run_elf_file` (function) `kernel/shell.c:1285` `static int shell_run_elf_file(const char *full, int argc, char **argv)` -- Load the ramdisk file at `full` and run it as an ELF.
- `shell_run_elf_minifs` (function) `kernel/shell.c:1298` `static int shell_run_elf_minifs(const char *name, int argc, char **argv)` -- Load a Linux ELF from the MiniFS disk and run it (preserves the historical * `run` fallback when a name is not on...
- `shell_run_cvm` (function) `kernel/shell.c:1355` `static int shell_run_cvm(const char *full, int argc, char **argv)` -- Run a `.cvm` module at the resolved path `full`.
- `shell_run_file` (function) `kernel/shell.c:1409` `static int shell_run_file(const char *name, int argc, char **argv)` -- Run `name` as a ramdisk/MiniFS file: `.cvm` modules through the interpreter, ELF files by content through the...
- `window` (function) `kernel/shell.c:1446` `* window (proc_spawn_elf) and waits for all of them. The 100 Hz timer * preempts the BSP across the READY set, so...`
- `shell_read_elf_bytes` (function) `kernel/shell.c:1453` `int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size)` -- --- Multitask run (mrun): concurrent isolated ELFs ----  `mrun a.elf b.elf ...` loads each ET_EXEC/ET_DYN into its...
- `code` (function) `kernel/shell.c:1518` `* the last exit code (130 when interrupted). */
/* 1 when pid is alive and stopped (job control),...`
- `shell_wait_fg` (function) `kernel/shell.c:1529` `static int shell_wait_fg(int *pids, int n, int kill_on_int)`
- `shell_cmd_mrun` (function) `kernel/shell.c:1601` `static void shell_cmd_mrun(int argc, char **argv)`
- `shell_run_bg` (function) `kernel/shell.c:1650` `static void shell_run_bg(const char *name, int argc, char **argv)` -- `run <elf> &`: background a single isolated ELF (same spawn path as mrun).
- `this` (function) `kernel/shell.c:1681` `* boot into the tiled Wayland desktop: every NK app started after * this (paint, vedit, file, nuklear, doomedit...`
- `desktop_path` (function) `kernel/shell.c:1694` `static void desktop_path(const char *name, char *dst, unsigned cap)`
- `desktop_flag` (function) `kernel/shell.c:1703` `static void desktop_flag(const char *name)`
- `desktop_flag_on` (function) `kernel/shell.c:1713` `static int desktop_flag_on(const char *name)`
- `flows` (function) `kernel/shell.c:1727` `* and external flows (make wl) set it themselves. */
static void desktop_unflag(const char *name)`
- `desktop_srv_alive` (function) `kernel/shell.c:1735` `static int desktop_srv_alive(void)`
- `shell_cmd_desktop` (function) `kernel/shell.c:1751` `static void shell_cmd_desktop(int argc, char **argv)`
- `shell_run_any` (function) `kernel/shell.c:1816` `int shell_run_any(const char *name, int argc, char **argv)` -- Unified dispatcher used by `run` and by bare commands: a registered program wins, then the runnable-file resolver....
- `context` (function) `kernel/shell.c:1843` `* ISR context (which corrupts the running program's state) or * nesting a second foreground run inside the wait. */...`
- `gfx_parse_int` (function) `kernel/shell.c:1889` `static int gfx_parse_int(const char *s, int *out)` -- --- Graphics debugging (`gfx` builtin) ----  The serial console is the observability surface the BDD suite drives...
- `shell_cmd_gfx` (function) `kernel/shell.c:1906` `static void shell_cmd_gfx(int argc, char **argv)`
- `shell_cmd_wm` (function) `kernel/shell.c:2058` `static void shell_cmd_wm(int argc, char **argv)` -- `wm <op>` — window-manager operations, exposed as a shell builtin so the tiling-WM behaviour is observable and...
- `tree` (function) `kernel/shell.c:2220` `* tree (mmap-heavy jobs stay best-effort), legacy blocking `run` ignores
 * Ctrl+C (it never poll...`
- `shell_cmd_jobs` (function) `kernel/shell.c:2234` `static void shell_cmd_jobs(void)`
- `shell_has_child` (function) `kernel/shell.c:2263` `static int shell_has_child(int pid)` -- Live-child check for one pid: a slot that is neither FREE nor reparented still belongs to this shell.
- `shell_cmd_wait` (function) `kernel/shell.c:2273` `static void shell_cmd_wait(int argc, char **argv)`
- `shell_cmd_kill` (function) `kernel/shell.c:2308` `static void shell_cmd_kill(int argc, char **argv)`
- `shell_cmd_mem` (function) `kernel/shell.c:2331` `static void shell_cmd_mem(void)` -- `mem` — memory and disk pressure in one screenful: kernel heap use (dlmalloc), ramdisk use versus its cap, MiniFS...
- `VMA` (function) `kernel/shell.c:2364` `* plus the live VMA (mmap) tree. The walk is bounded (64-deep explicit
 * stack, 128 regions prin...`
- `to` (function) `kernel/shell.c:2438` `* actually trap to (brk/mmap/munmap/mprotect) and says so up front. */
static void shell_cmd_trac...`
- `shell_parse_u64` (function) `kernel/shell.c:2507` `static int shell_parse_u64(const char *s, unsigned long *out)` -- Strict unsigned parse for debugger/inspector operands: `0x`-prefixed hex or plain decimal, no signs, no trailing...
- `shell_parse_long` (function) `kernel/shell.c:2523` `int shell_parse_long(const char *s, long *out)` -- Strict signed decimal twin of shell_parse_u64: optional sign, at least one digit, whole string consumed, overflow...
- `shell_parse_pid` (function) `kernel/shell.c:2544` `int shell_parse_pid(const char *s, int min_pid, int *out)` -- Bounded pid parse shared by wait/kill/vmmap: one range check instead of three open-coded copies. min_pid is 1 for...
- `shell_cmd_gdb` (function) `kernel/shell.c:2559` `static void shell_cmd_gdb(int argc, char **argv)` -- `gdb <op>` -- in-OS inspector half of the debugger story.
- `shell_cmd_hash` (function) `kernel/shell.c:2602` `static void shell_cmd_hash(int argc, char **argv)` -- `hash <file>` — XXH64 (64-bit, seed 0) of a ramdisk/MiniFS file, streamed in bounded chunks so a large MiniFS file...
- `shell_resolve_arg` (function) `kernel/shell.c:2621` `static int shell_resolve_arg(const char *cmd, const char *arg,
                             const...` -- Docstring: Resolve `arg` against the cwd into `out` (`RAMDISK_FNAME_LEN` bytes); on failure print `<cmd>: <arg>...
- `shell_httpd_one` (function) `kernel/shell.c:2727` `static void shell_httpd_one(int child, const char *root)` -- Serve one accepted connection: read one request, map GET path onto the VFS mounts under root, stream head + body, close.
- `shell_httpd_serve` (function) `kernel/shell.c:2812` `static void shell_httpd_serve(unsigned short port, const char *root,
        int max_conn)` -- Accept loop: one connection at a time, Ctrl+C quits.
- `shell_cross_ls` (function) `kernel/shell.c:2979` `static void shell_cross_ls(const char *drv, const char *imgarg,
                           const ...` -- List one directory from a cross-filesystem VFS driver (fat:, ext4:) to the console: same "drv:/img:path" addressing...
- `shell_cross_cat` (function) `kernel/shell.c:3020` `static void shell_cross_cat(const char *drv, const char *imgarg,
                            cons...` -- Stream one file from a cross-filesystem VFS driver (fat:, ext4:) to the console: "drv:/img:path" per open (the...
- `shell_exec_builtin` (function) `kernel/shell.c:3062` `void shell_exec_builtin(int argc, char **argv)`
- `terminal` (function) `kernel/shell.c:3142` `* sequence clears serial consoles and is swallowed without * garbage by the framebuffer terminal (vedit pattern). */...`
- `driver` (function) `kernel/shell.c:3533` `* stream through the fat: VFS driver ("img:fatpath" per open,
     * registered at boot beside me...`
- `frame` (function) `kernel/shell.c:3991` `* not live in this frame (stack discipline, CLAUDE.md). */ struct ps_row *snap = (struct ps_row...`
- `stdout` (function) `kernel/shell.c:4368` `* the pipe exactly like stdout (`2>` is an alias of `>`). * Per-stage `exit code:` lines report to the console...`
- `shell_is_pipe_tok` (function) `kernel/shell.c:4380` `static int shell_is_pipe_tok(const char *a)`
- `shell_run_stage` (function) `kernel/shell.c:4419` `static char *shell_run_stage(char **sargv, int sargc,
        const char *input, unsigned long in...` -- Run one pipeline stage with stdin/out doors installed. input may be 0 (first stage reads the live console).


Next: [API_p11.md](API_p11.md)

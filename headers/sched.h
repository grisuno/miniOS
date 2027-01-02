#ifndef SCHED_H
#define SCHED_H

#include <stdint.h>
#include "spinlock.h"
#include "cred.h"
#include "vma.h"

/* Forward: full view lives in kernel.h (needs KFILE first); the PCB
 * only carries a pointer, so the incomplete type suffices here and
 * sched.h stays includable without kernel.h. */
typedef struct kfd_view kfd_view_t;
/* Signal state (kernel/signal.c, headers/ksignal.h): opaque here so the
 * PCB carries one pointer; the definition stays in the signal contract. */
struct sigstate;

/* ---- Process states ---- */
#define PROC_FREE       0
#define PROC_READY      1
#define PROC_RUNNING    2
#define PROC_BLOCKED    3
#define PROC_ZOMBIE     4
/* Transient: the owner CPU is between "decided to switch away" and
 * "context fully saved".  Never claimable: a steal here would resume a
 * stale context.  schedule() turns it into READY only after the save. */
#define PROC_SWITCHING  5
/* Job control: stopped by SIGSTOP/SIGTSTP (or a default stop signal),
 * resumed by SIGCONT. A stopped process is not runnable and not a
 * zombie; wait4(WUNTRACED) reports the stop. */
#define PROC_STOPPED    6

/* ---- Limits ---- */
#define MAX_PROCS       64
#define PROC_UMASK_DEFAULT 0022u
#define PROC_KSTACK_SZ  (16UL * 1024)
#define PROC_CWD_LEN    96

/* ---- SMP limits ---- */
#define MAX_CPUS        8
#define BOOT_CPU        0

/* ---- Per-process saved registers (offsets must match ctx_sw.S) ---- */
typedef struct {
    uint64_t rax, rbx, rcx, rdx;
    uint64_t rsi, rdi, rbp;
    uint64_t r8, r9, r10, r11;
    uint64_t r12, r13, r14, r15;
    uint64_t rip, rsp, rflags;
    uint64_t cr3;
} ctx_regs_t;
/* Byte offsets into ctx_regs_t for the pure-asm park capture
 * (sched_park_capture in arch/x86/ctx_sw.S, which cannot use C).
 * Proven by _Static_asserts in kernel/sched.c; never hand-sync. */
#define CTX_RBP_OFF    48
#define CTX_RIP_OFF    120
#define CTX_RSP_OFF    128
#define CTX_RFLAGS_OFF 136

/* ---- Process Control Block ---- */
typedef struct {
    ctx_regs_t  ctx;
    int         pid;
    int         state;
    int         parent_pid;
    int         exit_code;
    uint64_t    kstack;         /* top of kernel stack for this proc */
    uint64_t    brk;
    uint64_t    brk_limit;
    uint64_t    mmap_cur;
    int         clone_flags;
    int         wq_next;        /* next pid in a wait queue, WQ_NONE if none */
    int         exited;         /* do_exit ran: kstack/pt already freed */
    int         nice;           /* -20 (high prio) .. +19 (low prio), default 0 */
    unsigned long vruntime;     /* fair-share virtual runtime for sched_next */
    unsigned long rl_as_max;
    unsigned long rl_cpu_max;
    unsigned long rl_nofile_max;
    unsigned long cpu_ticks;
    int open_files;
    int cpu_kill_pending;
    char        name[32];
    /* Per-thread FPU/SSE image (Phase 0.1, ADR-0014): 512-byte fxsave
     * area, heap-allocated at proc_create so the 64-entry procs[] array
     * grows by 8 bytes/slot, not 512 (a 32 KB .bss growth would overflow
     * USER_LOAD_BASE, which sits ~1 KB past _kernel_end). The pointed-to
     * buffer is 16-byte aligned (dlmalloc MALLOC_ALIGNMENT), as fxsave
     * faults otherwise. 0 means no image yet: the switch asm skips
     * save/restore, so idle contexts and half-built procs never fault. */
    void       *fpu_save;
    /* Per-process mmap bookkeeping (multitask foundation): non-CLONE_VM
     * processes own a heap-backed vma_ctx_t (private pool); CLONE_VM
     * threads share their parent's pointer; the legacy window (pid 0
     * and every k_exec_user run) shares &vma_legacy. The brk/mmap-view
     * switch rebinds the global VMA view alongside g_brk. */
    vma_ctx_t  *vma;
    /* Per-process TLS base (multitask Wayland fix): every static glibc
     * binary sets FSBASE once via arch_prctl and then addresses its
     * thread descriptor through %fs on every malloc, errno and string
     * call. The switch asm used to leave the base behind, so a
     * process resumed with another layout's TLS base and jumped wild
     * on the first %fs-relative indirect call (paint.elf died at its
     * own .rodata while wlcomp lived, deterministically). The base
     * rides the context switch now, pid 0 included: k_exec_user runs
     * glibc programs in the shared window, and the old pid-0 restore
     * skip handed them the preemptor's base on every switch-back
     * (file.elf faulted in malloc with wlcomp up, deterministically);
     * 0 means unset (fresh spawn, the Linux-like default the program
     * overwrites itself). */
    uint64_t    fsbase;
    /* Per-process file-descriptor view (heap kfd_view_t, NULL means the
     * static root view): CLONE_FILES/CLONE_VM threads share the parent's
     * pointer with a refcount bump, fork/spawn children own a copy with
     * one KFILE ref per live entry, execve keeps it minus CLOEXEC fds.
     * A close in one process therefore never drops another's handle. */
    kfd_view_t *kfd;
    /* Linux thread group (docs/spec/smp-sched.md, Linux process ABI): a
     * process is its own group (tgid == pid); a CLONE_THREAD child joins
     * its creator's group, so getpid answers the leader for every thread. */
    int         tgid;
    /* CLONE_THREAD children are never waited for: the slot is reclaimed
     * by the next clone that needs one, or when the group leader is
     * reaped, never left as a zombie nobody collects. */
    int         autoreap;
    /* CLONE_CHILD_SETTID: user address the child stores its own tid at on
     * its first return to user mode (its own window, never the parent's
     * copy-on-write page). 0 = none. */
    uint64_t    set_child_tid;
    /* CLONE_CHILD_CLEARTID: user address zeroed and futex-woken when the
     * thread exits (pthread_join sleeps on it). 0 = none. */
    uint64_t    clear_child_tid;
    /* Unix credentials (docs/spec/users.md): one copy per slot, inherited
     * by fork/clone/exec and updated for the whole thread group under
     * sched_lock, so threads never hold divergent ids. */
    cred_t      cred;
    /* Creation mask for new files and directories (umask(2)); inherited
     * by fork/clone/exec, default 0022. */
    uint32_t    umask;
    /* Signal state (kernel/signal.c, headers/ksignal.h): pending and
     * blocked masks plus the action table, the latter shared by
     * CLONE_SIGHAND threads. Allocated on first use, copied on fork,
     * reset for handled signals on exec, released at reap. */
    struct sigstate *sigs;
    /* Job-control status for the parent's wait4: WAIT_KIND_STOPPED while
     * stopped (wait_sig is the stop signal), WAIT_KIND_CONTINUED after a
     * continue, cleared when reported. */
    int         wait_kind;
    int         wait_sig;
    /* Process group and session (POSIX job control): fork, clone and
     * spawn inherit both; setpgid moves a job into its own group and
     * setsid starts a new session. The console tty delivers ISIG
     * signals to the foreground group. */
    int         pgid;
    int         sid;
    /* 1 while asleep in wait4: a child of the thread group ending wakes
     * the slot, whichever thread forked it. */
    int         wait_child;
    /* What a parked slot waits for (NAP_*), 0 when it does not nap. */
    int         nap;
    /* Inside idle_rest: runnable, with nothing to do (IDLE_*, sched.c). */
    int         resting;
    /* Current working directory view, swapped with fs_cwd on task switch. */
    char        cwd[PROC_CWD_LEN];
    /* Accumulated CPU ticks of reaped children for getrusage(CHILDREN). */
    unsigned long child_cpu_ticks;
} proc_t;
/* Single source of truth for the PCB footprint (review fix for the
 * 0a92118 imulq drift): the syscall_entry trampoline in
 * arch/x86/syscall_entry.S cannot use C, so it multiplies pid by
 * PROC_T_SIZE and adds PROC_KSTACK_OFF. Both immediates derive from
 * headers/syscall_asm.h; the _Static_asserts in kernel.c and
 * kernel/sched.c prove header == struct. Adding a field changes the
 * macros' values automatically on rebuild -- no asm hunt. procs[] itself
 * is a static 64-entry .bss array (~38 KB at 600 B/entry), far below the
 * USER_LOAD_BASE budget enforced by `make check-size`. */
#define PROC_T_SIZE 600
void wake_child_waiters_locked(int parent);
/* Waiting without spinning (docs/spec/smp-sched.md, "Naps"): read the
 * sequence, test the condition, then nap on that sequence. An event posted
 * in between makes the nap return at once; every nap also ends at the next
 * timer tick, so a condition nobody posts is only noticed later. */
#define NAP_IO   1
#define NAP_TIME 2
unsigned io_event_seq(void);
void io_event_post(void);
void io_event_nap(unsigned seq);
/* Sleep to the next timer tick, whatever is posted meanwhile. */
void tick_nap(void);
/* One round of a loop that waits and must keep polling: let a ready process
 * run or, when every other one waits too, halt the processor to the next
 * interrupt. pending (may be null) is asked with interrupts off just before
 * halting; true skips the halt. Returns 1 when it halted. */
int idle_rest(int (*pending)(void));
/* Per-process fd-view lifecycle (owned by kernel/syscalls.c, where
 * fd_lock lives): share bumps the view ref for a thread, copy forks a
 * private view with one KFILE ref per live entry (0 on OOM), release
 * drops the view at reap, cloexec closes marked fds on execve. */
void kfd_view_share(proc_t *child);
int  kfd_view_copy(proc_t *child, proc_t *parent);
void kfd_view_release(proc_t *p);
/* Thread-group credentials: a transition is applied to every live slot
 * of the caller's group under sched_lock (0 or CRED_EPERM; the setfs*
 * operations report the previous id through old_id). The snapshot is
 * consistent for handlers that return several ids at once. */
int  cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c,
                      uint32_t *old_id);
int  cred_group_setgroups(uint32_t n, const uint32_t *list);
void cred_group_get(cred_t *out);
void kfd_view_cloexec(void);
kfd_view_t *kfd_view_root(void);
#define PROC_KSTACK_OFF 168
/* Offset of fpu_save inside proc_t: the ctx_sw.S save/restore paths
 * address it as imm(proc) without C, so it is named here beside
 * PROC_T_SIZE (same imulq-drift lesson: the _Static_asserts in
 * kernel/sched.c prove offset and size against the struct). */
#define PROC_FPU_OFF 296
/* TLS base offset inside proc_t (saved/restored by ctx_sw.S; the
 * pid field at 152 selects kernel contexts that keep live bases).
 * Only FSBASE rides the switch: the user GS slot is re-armed to the
 * kernel base by sched_rearm_kgs after every switch, and nothing in
 * the guest ABI consumes a persistent user GS, so storing it would
 * only risk landing a stale user value in the entry swapgs. */
#define PROC_PID_OFF 152
#define PROC_FSBASE_OFF 312
/* fxsave/fxrstor image footprint; MXCSR lives at byte 24 of it. */
#define FPU_SAVE_SZ 512
#define FPU_MXCSR_OFF 24
#define FPU_MXCSR_DEFAULT 0x1F80
/* Seccomp-basic: one bit per MiniOS syscall in the side table owned by
 * proc_sec.c (200..343, three 64-bit words). Linux-ABI numbers stay
 * unfiltered so a filter cannot break exit. */
#define SECCOMP_MIN 200
#define SECCOMP_MAX 343
#define SECCOMP_WORDS 3
/* Seccomp modes for SYS_SECCOMP (238): deny one syscall, allow one back,
 * or deny the whole filterable window except an explicit keep mask. */
#define SECCOMP_OP_DENY_ONE  1
#define SECCOMP_OP_ALLOW_ONE 2
#define SECCOMP_OP_DENY_ALL  3
/* Rlimit/cgroups-lite (SYS_RLIMIT, 240): per-process resource caps, all
 * 0 = unlimited (the default). Inherited across proc_create/clone/spawn.
 *   RLIM_AS    total user bytes (brk growth + mmap) beyond the load base
 *   RLIM_CPU   timer ticks of CPU time, then SIGKILL-equivalent (137)
 *   RLIM_NOFILE open-file count in the process's own fd view (enforced
 *     at open against that view, attributed to the opener) */
#define RLIM_OP_SET   1
#define RLIM_OP_GET   2
#define RLIM_AS       1
#define RLIM_CPU      2
#define RLIM_NOFILE   3
#define RLIM_EXIT_CPU 137
/* Nice range for SYS_NICE (239): clamped on set, default 0. */
#define NICE_MIN    (-20)
#define NICE_MAX    19
#define NICE_DEFAULT 0
/* Fair-share scheduling weights (sched_next_locked): the key that picks
 * the next READY task is vruntime + (nice + OFFSET) * MULT_KEY, and the
 * winner is charged BASE_QUANTUM + (nice + OFFSET) * MULT_CHARGE. Equal
 * nice degrades to round-robin via the rotating start. */
#define SCHED_BASE_QUANTUM    64u
#define SCHED_NICE_MULT_KEY   8u
#define SCHED_NICE_MULT_CHARGE 4u
#define SCHED_NICE_OFFSET     20

/* clone() flags */
#define CLONE_VM    0x00000100  /* share address space (same CR3) */
#define CLONE_FILES 0x00000400  /* share fd table */
/* Linux clone(2) flags beyond the MiniOS pair (docs/spec/smp-sched.md). */
#define LINUX_CLONE_SIGNAL_MASK    0x000000ffUL /* exit signal in the low byte */
#define LINUX_CLONE_VM             0x00000100UL
#define LINUX_CLONE_FS             0x00000200UL
#define LINUX_CLONE_FILES          0x00000400UL
#define LINUX_CLONE_SIGHAND        0x00000800UL
#define LINUX_CLONE_PIDFD          0x00001000UL
#define LINUX_CLONE_PTRACE         0x00002000UL
#define LINUX_CLONE_VFORK          0x00004000UL
#define LINUX_CLONE_PARENT         0x00008000UL
#define LINUX_CLONE_THREAD         0x00010000UL
#define LINUX_CLONE_NEWNS          0x00020000UL
#define LINUX_CLONE_SYSVSEM        0x00040000UL
#define LINUX_CLONE_SETTLS         0x00080000UL
#define LINUX_CLONE_PARENT_SETTID  0x00100000UL
#define LINUX_CLONE_CHILD_CLEARTID 0x00200000UL
#define LINUX_CLONE_DETACHED       0x00400000UL
#define LINUX_CLONE_UNTRACED       0x00800000UL
#define LINUX_CLONE_CHILD_SETTID   0x01000000UL
#define LINUX_CLONE_NEWNS_MASK     0x7e020000UL /* every CLONE_NEW* namespace bit */
#define LINUX_CLONE_IO             0x80000000UL
#define LINUX_SIGCHLD              17
/* Flags a thread-shaped clone may carry (glibc NPTL sends exactly these
 * plus CLONE_DETACHED on old ABIs); anything else is -EINVAL. */
#define LINUX_CLONE_THREAD_OK (LINUX_CLONE_VM | LINUX_CLONE_FS | LINUX_CLONE_FILES | \
    LINUX_CLONE_SIGHAND | LINUX_CLONE_THREAD | LINUX_CLONE_SYSVSEM | LINUX_CLONE_SETTLS | \
    LINUX_CLONE_PARENT_SETTID | LINUX_CLONE_CHILD_CLEARTID | LINUX_CLONE_CHILD_SETTID | \
    LINUX_CLONE_DETACHED | LINUX_CLONE_IO)
/* Flags a fork-shaped clone may carry besides the exit signal. */
#define LINUX_CLONE_FORK_OK (LINUX_CLONE_CHILD_SETTID | LINUX_CLONE_CHILD_CLEARTID | \
    LINUX_CLONE_PARENT_SETTID | LINUX_CLONE_IO)

/* The frame syscall_entry.S builds on the per-proc kernel stack, lowest
 * address first (SYSCALL_FRAME_WORDS in syscall_asm.h). It ends exactly at
 * the saved top (sc_top_save[pid]); a fork or clone child copies the user
 * registers from here so it resumes with the caller's full state. */
typedef struct {
    uint64_t rflags;            /* user r11 */
    uint64_t rip;               /* user rcx */
    uint64_t nr;
    uint64_t rdi, rsi, rdx, r10, r8, r9;
    uint64_t pid;
    uint64_t pcb_kstack;
    uint64_t r15, r14, r13, r12, rbp, rbx;
} syscall_frame_t;
/* The current pid's frame, or 0 outside a ring-3 syscall. */
const syscall_frame_t *syscall_frame_current(void);

/* ---- Per-CPU state ----
 *
 * One instance per logical processor.  The BSP (boot processor) is always
 * cpus[0]; APs (application processors) receive their index from the AP
 * counter during smp_ap_entry.  The first qword of each cpu_t is a
 * self-pointer so that this_cpu() can dereference it via gs:0 without
 * knowing the CPU index at compile time.
 *
 * Fields:
 *   cpu_id:           index into cpus[], 0 for BSP
 *   cur_pid:           PID of the running process on this CPU
 *   syscall_kstack:   kernel stack top exchanged on syscall entry
 *   kstack_top:       per-CPU interrupt stack top
 *   last_sched_tick:  sys_ticks value of last context switch (Phase 2)
 *   lapic_id:         APIC ID from hardware
 *   is_bsp:           1 for the boot processor, 0 for APs
 *   idle:             1 when CPU is in idle loop (Phase 2: idle thread)
 *   irq_depth:        interrupt nesting count for irqsave (Phase 3)
 *   idle_proc:        pointer to idle process (Phase 2)
 *   run_queue:        opaque pointer to per-CPU run queue (Phase 2)
 */
typedef struct cpu {
    struct cpu     *self;          /* gs:0 = self-pointer for this_cpu() */
    int             cpu_id;
    int             cur_pid;
    uint64_t        syscall_kstack;
    uint64_t        kstack_top;
    uint64_t        last_sched_tick;
    int             lapic_id;
    int             is_bsp;
    volatile int    idle;
    int             irq_depth;
    struct proc    *idle_proc;
    void           *run_queue;
    /* Syscall-entry scratch, one set per CPU (gs:72..gs:112).  The entry
     * trampoline has no free register and no stack before the swap, so
     * it parks n/rip/pid here; per-CPU (not global) so two CPUs never
     * share a slot, and always under cli so one CPU never interleaves
     * with itself.  See the syscall_entry comment in kernel.c. */
    uint64_t        sc_n;           /* gs:72 */
    uint64_t        sc_rip;         /* gs:80 */
    uint64_t        sc_pid;         /* gs:88 */
    uint64_t        sc_ret;         /* gs:96 */
    uint64_t        sc_pcb;         /* gs:104 */
    uint64_t        sc_tmp;         /* gs:112 */
} cpu_t;

extern cpu_t cpus[MAX_CPUS];
extern int   cpu_count;

/* this_cpu() returns the cpu_t of the executing processor.
 * The GS base is set to &cpus[cpu_id] during sched_init (BSP) and
 * smp_ap_entry (APs).  The first qword of cpu_t is a self-pointer
 * so that gs:0 yields the cpu_t address directly. */
static inline cpu_t *this_cpu(void) {
    return (cpu_t *)arch_percpu_self();
}

/* current_pid is a macro that resolves to the current CPU's PID.
 * This allows existing code to read/write current_pid without changes
 * while automatically becoming per-CPU when SMP is enabled.
 * Host unit tests (SYNC_HOST_CURRENT_PID) map it to a test global. */
#ifndef SYNC_HOST_CURRENT_PID
#define current_pid (this_cpu()->cur_pid)
#endif

/* ---- Limits ---- */
#define DESKTOP_TICK_INTERVAL 4

/* ---- Shared scheduler data (protected by sched_lock) ----
 *
 * Invariant: these structures are accessed by the BSP (boot processor)
 * and will be accessed by APs (application processors) when SMP
 * scheduling is enabled.  All modifications must hold sched_lock.
 *
 * Per-CPU data (no lock needed):
 *   - cpu_t cpus[]: each CPU reads only its own entry via this_cpu()
 *   - GS base: set to &cpus[cpu_id] for kernel execution
 *
 * Shared data (protected by sched_lock):
 *   - procs[]: the process table
 *   - proc_count: the high-water mark of PIDs
 *   - scheduler state in schedule(), do_exit(), do_waitpid()
 */
extern proc_t  procs[MAX_PROCS];
extern int     proc_count;
extern volatile uint64_t sys_ticks;
extern volatile int user_program_active;
/* A .cvm module runs synchronously in the shell's foreground frame: it owns
 * PS/2 like user_program_active does, but the timer ISR must not run the
 * desktop tick from inside the interpreter's graphics present path. */
extern volatile int cvm_foreground_active;
extern spinlock_t sched_lock;
extern volatile int sched_ready;

/* ---- SMP thread execution (roadmap Phase 2.2, first increment) ----
 *
 * APs (application processors) run CLONE_VM threads: same CR3 as their
 * parent, so no brk/mmap view switch and no TLB shootdown is needed.
 * Non-CLONE_VM processes stay on the BSP, which owns the shared
 * g_brk/user_mmap_cur globals (guarded by mm_lock against concurrent
 * brk/mmap syscalls from AP threads).
 *
 * Per-CPU idle contexts: an AP with no READY thread parks in
 * ap_idle_proc[cpu] (pid -1, never in procs[], never picked by scans)
 * instead of borrowing procs[0], which the BSP owns.  current_pid == -1
 * on a CPU means that CPU is idle.
 *
 * smp_dispatches[cpu] counts threads first dispatched on that CPU; the
 * `smp` shell builtin reports it, so parallel execution is observable
 * over the serial console without a framebuffer. */
extern proc_t ap_idle_proc[MAX_CPUS];
/* 1 when cpu's idle context is parked on the kernel page tables, never on
 * a process's (whose tables are freed when it dies). */
int sched_idle_on_kernel_cr3(int cpu);
extern volatile unsigned long smp_dispatches[MAX_CPUS];
extern volatile unsigned long smp_idle_polls[MAX_CPUS];
/* Per-CPU idle ticks at 100 Hz for the MINFO cpu selector (see the
 * sibling definition in kernel/sched.c). */
extern volatile unsigned long cpu_idle_ticks[MAX_CPUS];
/* Timer ticks that arrived with a GS base outside cpus[] (fail-safe
 * EOI, no scheduling action).  Zero in a healthy boot. */
extern volatile unsigned smp_dbg_bad_gs;

/* Per-CPU TSS selectors: slot 5 + 2*cpu in the runtime GDT (each TSS
 * descriptor occupies two 8-byte slots).  CPU 0 keeps selector 0x28,
 * exactly as before. */
#define TSS_SEL(cpu) ((uint16_t)((5 + 2 * (cpu)) * 8))

/* Exported IDTR for APs to load during SMP bring-up. */
typedef struct __attribute__((packed)) { uint16_t limit; uint64_t base; } idtr_t;
extern idtr_t bsp_idtr;

/* ---- Functions ---- */
void     sched_init(void);
void     kstack_report(void);
void     schedtop_report(void);
void     irqstat_report(void);
void     gdb_regs_report(int pid);
void     gdb_dump_report(unsigned long addr, unsigned long len);
extern volatile unsigned long isr_cnt_kbd;
extern volatile unsigned long isr_cnt_mouse;
extern volatile unsigned long isr_cnt_sb16;
void     tss_init_ap(int cpu);
void     smp_ap_idle_loop(void);
int      proc_create(const char *name, int parent_pid);
proc_t  *proc_get(int pid);
void     schedule(void);
int      sched_set_nice(int pid, int nice);
int      seccomp_deny_one(int pid, int n);
int      seccomp_allow_one(int pid, int n);
int      seccomp_deny_all(int pid);
int      seccomp_denied(int pid, int n);
unsigned long seccomp_mask_word(int pid, int word);
int      rlimit_cpu_exceeded(int pid);
void     rlimit_cpu_tick(int pid);
void     switch_to(proc_t *prev, proc_t *next);
void     switch_to_notrap(proc_t *prev, proc_t *next);
void     switch_save_only(proc_t *prev);
/* Pure-asm continuation capture (arch/x86/ctx_sw.S): parks the live
 * schedule() frame into cur->ctx (rip/rsp/rbp/rflags) with no compiler
 * builtins involved, so frame-pointer omission or ABI drift can never
 * park a wrong resume point. Called via `call`, hence (%rsp) is the
 * return address into schedule() by construction. */
void     sched_park_capture(proc_t *cur);
void     resume_iretq(void);
void     yield(void);
void     do_exit(int code);
long     do_clone(long flags, long newsp);
long     do_fork(void);
long     do_fork_ex(uint64_t set_tid, uint64_t clear_tid);
long     do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid,
                        unsigned long ctid, unsigned long tls);
void     do_group_exit(int code);
/* First thread of pid's process; a slot that is no thread answers itself. */
int      proc_group_of(int pid);
void     mm_view_claim_current(void);
int      do_kill_code(int pid, int code);
/* Signals (kernel/signal.c): lifecycle of the per-process state and the
 * delivery hook the syscall return path calls. */
struct sigstate *sigstate_fork(struct sigstate *parent);
struct sigstate *sigstate_share(struct sigstate *parent);
void     sigstate_release(struct sigstate *st);
void     sigstate_exec(struct sigstate *st);
int      signal_send(int pid, int sig);
int      signal_send_pgrp(int pgid, int sig);
int      signal_pending_current(void);
int      signal_blocked_set(uint64_t mask, uint64_t *oldmask);
/* The same question for a slot whose sched_lock the caller holds. */
int      signal_pending_locked(const proc_t *p);
void     signal_notify_locked(proc_t *parent, int sig);
void     signal_deliver_at_return(void);
long     sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6);
long     sys_linux_sigaltstack(long a1, long a2, long a3, long a4, long a5, long a6);
long     sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6);
long     sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6);
/* Signal a ring-3 fault reports through wait4 (SIGSEGV). */
#define USER_FAULT_SIGNAL 11
void     fork_child_settid(void);
/* execve argument bounds: at most 32 words, each at most 255 chars plus
 * NUL. Past either bound the call refuses with -E2BIG, never truncates. */
#define EXECVE_MAX_ARGS 32
#define EXECVE_MAX_ARG  256
/* ASLR jitter, fresh per exec (TSC + ticks + per-exec counter, never
 * zero for stack/brk so consecutive execs differ observably):
 * stack top slides 1..4096 bytes, brk start 1..256 pages past the
 * image, mmap cursor up to 255 pages down, ET_DYN base up to 47
 * 2 MB slots up. */
unsigned long aslr_stack_bytes(void);
unsigned long aslr_brk_pages(void);
unsigned long aslr_mmap_pages(void);
unsigned long aslr_dyn_base(void);
/* do_execve() - replace the caller's image with a fresh ET_EXEC/ET_DYN
 * program (kernel/sched.c). The caller keeps pid, parent, children,
 * kstack slot family, fd table and limits; everything else (window,
 * VMA, brk view, stack, FPU, FSBASE, name) is rebuilt. Returns only on
 * failure (negative errno); success enters ring 3 and never returns. */
long     do_execve(char *kpath, int kargc, char **kargv);
long     do_thread_spawn(unsigned long fn, unsigned long stack,
                         unsigned long arg);
int      do_waitpid(int pid);
int      do_waitpid_nb(int pid);
int      shell_reap_nb(int *pid_out, int *code_out);
int      shell_reap_one(int pid, int *code_out);
int      shell_nchildren(void);
#define WAITPID_NONE (-0x7FFF)
/* do_waitpid_linux: the caller has no matching child at all (-ECHILD). */
/* Job-control report kinds and the wait4 option bits that request them. */
#define LINUX_WNOHANG       1
#define WAITPID_EINTR       (-0x7FFD)
#define WAIT_KIND_NONE      0
#define WAIT_KIND_STOPPED   1
#define WAIT_KIND_CONTINUED 2
#define LINUX_WUNTRACED     2
#define LINUX_WCONTINUED    8
#define WAITPID_NOCHILD (-0x7FFE)
#define LINUX_WEXITED   4
#define LINUX_WNOWAIT   0x01000000
#define LINUX_WSTOPPED  2
#define LINUX_P_ALL     0
#define LINUX_P_PID     1
#define LINUX_P_PGID    2
#define LINUX_P_PIDFD   3
int do_waitpid_linux(int pid, int options, int *found, int *kind,
                     unsigned long *cpu_out);
int do_waitid_linux(int idtype, long id, int options, int *found, int *kind,
                    int *code, unsigned int *uid, unsigned long *cpu, int peek);
int      do_kill(int pid);
/* Process groups and sessions (POSIX job control): 0 means the caller
 * for the pid argument and "the target's own pid" for a new group. The
 * do_* helpers return the id or a negative errno; only the syscall
 * layer touches user pointers. */
int      do_getpgid(int pid);
int      do_setpgid(int pid, int pgid);
int      do_setsid(void);
int      do_getsid(int pid);
void     timer_tick(void);

/* ---- Per-process page tables ---- */
uint64_t pt_clone_user(uint64_t parent_cr3);
void     pt_free_user(uint64_t cr3);

/* ---- Multitask spawn (isolated ET_EXEC, preemptive on BSP) ----
 * Builds a non-CLONE_VM process with a fresh user window, loads the
 * ELF image into it and leaves it READY for the next tick. The
 * caller (shell mrun) reaps it with do_waitpid. Returns pid or -1.
 * Programs using mmap/VMA or expecting a shared fd table beyond
 * O_RDONLY stdin-style use are best-effort in this revision. */
int      proc_spawn_elf(const char *name, void *data, unsigned size,
                       int argc, char **argv);

#endif

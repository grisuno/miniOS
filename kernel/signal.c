/** Docstring: signal.c -- per-process signal state and Linux ABI delivery.
 *
 * Replaces the rt_sigaction/rt_sigprocmask stubs that recorded nothing:
 * a process can now install a handler, block signals, receive them
 * through kill/tgkill/SIGCHLD and run the handler on return to ring 3.
 * rt_sigreturn restores the interrupted context from the frame on the
 * user stack.
 *
 * Shape (Linux): the action table is shared by CLONE_SIGHAND threads,
 * while pending and blocked stay per thread. One heap sigstate_t per
 * process slot holds both, so proc_t grows by one pointer.
 *
 * Delivery happens on the syscall return path (signal_deliver_at_return
 * from ksyscall): a signal sent to a process blocked in a syscall is
 * delivered when that syscall returns. Interrupting a blocking syscall
 * with -EINTR and delivery on interrupt return are the next increment
 * (docs/spec/smp-sched.md).
 */

#include "kernel.h"
#include "sched.h"
#include "ksignal.h"
#include "sanitize.h"

typedef struct sig_shared {
    int      refcount;
    uint64_t handler[LINUX_NSIG + 1];
    uint64_t restorer[LINUX_NSIG + 1];
    uint64_t mask[LINUX_NSIG + 1];
    uint64_t flags[LINUX_NSIG + 1];
} sig_shared_t;

struct sigstate {
    uint64_t     pending;
    uint64_t     blocked;
    signal_altstack_t alt;
    sig_shared_t *shared;
};

#define SIGSTATE_EFAULT (-14)
#define SIGSTATE_EINVAL (-22)
#define SIGSTATE_ESRCH  (-3)
#define SIGSTATE_ENOMEM (-12)

static sig_shared_t *sig_shared_alloc(void) {
    sig_shared_t *sh = kmalloc(sizeof(*sh));
    if (!sh) return 0;
    kmemset(sh, 0, sizeof(*sh));
    sh->refcount = 1;
    return sh;
}

static struct sigstate *sigstate_alloc(void) {
    struct sigstate *st = kmalloc(sizeof(*st));
    if (!st) return 0;
    st->shared = sig_shared_alloc();
    if (!st->shared) {
        kfree(st);
        return 0;
    }
    st->pending = 0;
    st->blocked = 0;
    kmemset(&st->alt, 0, sizeof(st->alt));
    return st;
}

static void sig_shared_release(sig_shared_t *sh) {
    if (sh && --sh->refcount == 0) kfree(sh);
}

void sigstate_release(struct sigstate *st) {
    if (!st) return;
    sig_shared_release(st->shared);
    kfree(st);
}

/* Fork: pending, blocked and every action copied, no sharing. */
struct sigstate *sigstate_fork(struct sigstate *parent) {
    struct sigstate *st;
    if (!parent) return 0;
    st = kmalloc(sizeof(*st));
    if (!st) return 0;
    st->pending = parent->pending;
    st->blocked = parent->blocked;
    st->alt = parent->alt;
    st->shared = kmalloc(sizeof(*parent->shared));
    if (!st->shared) {
        kfree(st);
        return 0;
    }
    *st->shared = *parent->shared;
    st->shared->refcount = 1;
    return st;
}

/* CLONE_SIGHAND thread: the action table is shared, pending and
 * blocked start as the creator's copy and diverge per thread. */
struct sigstate *sigstate_share(struct sigstate *parent) {
    struct sigstate *st;
    if (!parent) return 0;
    st = kmalloc(sizeof(*st));
    if (!st) return 0;
    st->pending = parent->pending;
    st->blocked = parent->blocked;
    st->alt = parent->alt;
    st->shared = parent->shared;
    st->shared->refcount++;
    return st;
}

/* execve: handled dispositions reset to default, ignored ones stay
 * ignored; the blocked mask and pending set survive (POSIX/Linux). */
void sigstate_exec(struct sigstate *st) {
    int s;
    if (!st) return;
    for (s = 1; s <= LINUX_SIGNAL_MAX; s++) {
        if (st->shared->handler[s] == LINUX_SIG_IGN) continue;
        st->shared->handler[s] = LINUX_SIG_DFL;
        st->shared->restorer[s] = 0;
        st->shared->mask[s] = 0;
        st->shared->flags[s] = 0;
    }
}

/* Caller holds sched_lock. Allocates the slot's state on first use. */
static struct sigstate *sigstate_ensure_locked(proc_t *p) {
    if (!p) return 0;
    if (!p->sigs) p->sigs = sigstate_alloc();
    return p->sigs;
}

/* Post sig to a parent that is already locked: no allocation, so a
 * parent without signal state (the common shell) simply has the
 * default disposition, which for SIGCHLD is ignore. */
void signal_notify_locked(proc_t *parent, int sig) {
    if (!parent || !parent->sigs || !signal_valid(sig)) return;
    parent->sigs->pending |= signal_bit(sig);
    io_event_post();
}

/* Terminate the caller by sig through the normal exit path, so wait4
 * reports WTERMSIG. Never returns. */
static void signal_terminate_self(int sig) {
    do_group_exit(-sig);
    do_exit(-sig);
}

/* Stop the caller: publish the stop for wait4(WUNTRACED), tell the parent,
 * then sleep until SIGCONT makes the slot runnable again. SIGKILL while
 * stopped zombifies the slot, so the loop also ends on any state change. */
static void signal_stop_self(int sig) {
    proc_t *cur = proc_get(current_pid);
    irqflags_t sflags;
    if (!cur || current_pid <= 0) return;
    spin_lock_irqsave(&sched_lock, &sflags);
    cur->wait_kind = WAIT_KIND_STOPPED;
    cur->wait_sig = sig;
    if (cur->parent_pid >= 0) {
        proc_t *par = proc_get(cur->parent_pid);
        signal_notify_locked(par, LINUX_SIGCHLD);
        if (par && par->state == PROC_BLOCKED) par->state = PROC_READY;
        wake_child_waiters_locked(cur->parent_pid);
    }
    cur->state = PROC_STOPPED;
    spin_unlock_irqrestore(&sched_lock, sflags);
    for (;;) {
        int st;
        spin_lock(&sched_lock);
        st = cur->state;
        spin_unlock(&sched_lock);
        if (st != PROC_STOPPED) return;
        schedule();
    }
}

/* Send sig to pid. Returns 0, or a negative errno. A signal with a user
 * handler is queued and delivered on the target's next syscall return;
 * a default terminating signal ends the target now; ignored and
 * stop/continue defaults are no-ops (job control is a later slice). */
int signal_send(int pid, int sig) {
    proc_t *t;
    struct sigstate *st;
    uint64_t handler;
    int action, queued = 0;
    if (!signal_valid(sig)) return SIGSTATE_EINVAL;
    spin_lock(&sched_lock);
    t = proc_get(pid);
    if (pid <= 0 || !t || t->state == PROC_FREE || t->state == PROC_ZOMBIE) {
        spin_unlock(&sched_lock);
        return SIGSTATE_ESRCH;
    }
    if (sig == LINUX_SIGCONT && t->state == PROC_STOPPED) {
        t->state = PROC_READY;
        t->wait_kind = WAIT_KIND_CONTINUED;
        t->wait_sig = LINUX_SIGCONT;
        if (t->parent_pid >= 0) {
            proc_t *par = proc_get(t->parent_pid);
            signal_notify_locked(par, LINUX_SIGCHLD);
            if (par && par->state == PROC_BLOCKED) par->state = PROC_READY;
            wake_child_waiters_locked(t->parent_pid);
        }
    }
    st = t->sigs;
    handler = st ? st->shared->handler[sig] : LINUX_SIG_DFL;
    action = handler == LINUX_SIG_DFL ? signal_default_action(sig) : -1;
    if (sig != LINUX_SIGKILL && handler != LINUX_SIG_IGN
        && (action != SIGDEF_IGNORE || t->state == PROC_STOPPED)) {
        st = sigstate_ensure_locked(t);
        if (st) {
            st->pending |= signal_bit(sig);
            queued = 1;
            if (t->state == PROC_BLOCKED && t->wait_child) t->state = PROC_READY;
        } else {
            spin_unlock(&sched_lock);
            return SIGSTATE_ENOMEM;
        }
    }
    spin_unlock(&sched_lock);
    if (queued) {
        io_event_post();
        return 0;
    }
    if (sig == LINUX_SIGKILL || action == SIGDEF_TERM || action == SIGDEF_CORE)
        return do_kill_code(pid, -sig) == 0 ? 0 : SIGSTATE_ESRCH;
    return 0;
}

/* Send sig to every live member of process group pgid (kill(-pgid)).
 * Group 0 names the pid-0 shell's descendants; pid 0 itself runs kernel
 * code and is never signalable, so it is skipped. Members are collected
 * under sched_lock and signalled one by one, since signal_send takes the
 * lock itself. */
int signal_send_pgrp(int pgid, int sig) {
    int pids[MAX_PROCS];
    int n = 0, i, rc = SIGSTATE_ESRCH;
    if (sig != 0 && !signal_valid(sig)) return SIGSTATE_EINVAL;
    if (pgid < 0) return SIGSTATE_EINVAL;
    spin_lock(&sched_lock);
    for (i = 1; i < MAX_PROCS; i++)
        if (procs[i].state != PROC_FREE && procs[i].state != PROC_ZOMBIE
            && procs[i].pgid == pgid)
            pids[n++] = i;
    spin_unlock(&sched_lock);
    if (sig == 0) return n ? 0 : SIGSTATE_ESRCH;
    for (i = 0; i < n; i++)
        if (signal_send(pids[i], sig) == 0) rc = 0;
    return rc;
}

/* The signal a blocking syscall should return -EINTR for: the lowest
 * pending, unblocked one that will have an effect (a user handler, or a
 * default terminate/stop). A default-ignored pending signal (SIGCHLD) is
 * consumed at the syscall return without interrupting the wait. */
int signal_pending_locked(const proc_t *cur) {
    uint64_t handler;
    int sig;
    if (!cur || !cur->sigs) return 0;
    sig = signal_next_pending(cur->sigs->pending, cur->sigs->blocked);
    if (!sig) return 0;
    handler = cur->sigs->shared->handler[sig];
    if (handler == LINUX_SIG_IGN) return 0;
    if (handler == LINUX_SIG_DFL && signal_default_action(sig) == SIGDEF_IGNORE) return 0;
    return sig;
}

int signal_pending_current(void) {
    int sig;
    spin_lock(&sched_lock);
    sig = signal_pending_locked(proc_get(current_pid));
    spin_unlock(&sched_lock);
    return sig;
}

/** Docstring: True when the thread's parked ring-3 stack pointer is
 * inside its enabled alternate signal stack. */
static int signal_on_altstack(const proc_t *cur) {
    unsigned long sp;
    if (!cur || !cur->sigs || cur->sigs->alt.size == 0) return 0;
    sp = (unsigned long)cur->kstack;
    return sp >= cur->sigs->alt.sp &&
           sp < cur->sigs->alt.sp + cur->sigs->alt.size;
}

/** Docstring: sigaltstack(131): query or replace one thread's alternate
 * signal stack enforcing SS_DISABLE, size and SS_ONSTACK rules. */
long sys_linux_sigaltstack(long a1, long a2, long a3, long a4,
                           long a5, long a6) {
    signal_altstack_t in, out;
    struct sigstate *st;
    proc_t *cur;
    (void)a3; (void)a4; (void)a5; (void)a6;
    if (a1 && !user_range_ok((unsigned long)a1, LINUX_STACK_T_BYTES)) return -14;
    if (a2 && !user_range_ok((unsigned long)a2, LINUX_STACK_T_BYTES)) return -14;
    if (a1) kmemcpy(&in, (const void *)(unsigned long)a1, sizeof(in));
    spin_lock(&sched_lock);
    cur = proc_get(current_pid);
    if (!cur) { spin_unlock(&sched_lock); return -3; }
    st = cur->sigs;
    out.sp = st ? st->alt.sp : 0;
    out.size = st ? st->alt.size : 0;
    if (!st || st->alt.size == 0) out.flags = LINUX_SS_DISABLE;
    else if (signal_on_altstack(cur)) out.flags = LINUX_SS_ONSTACK;
    else out.flags = 0;
    if (a1) {
        if (in.flags & ~(LINUX_SS_DISABLE | LINUX_SS_AUTODISARM)) {
            spin_unlock(&sched_lock);
            return -22;
        }
        if (in.flags & LINUX_SS_AUTODISARM) {
            spin_unlock(&sched_lock);
            return -22;
        }
        st = sigstate_ensure_locked(cur);
        if (!st) { spin_unlock(&sched_lock); return -12; }
        if (signal_on_altstack(cur)) { spin_unlock(&sched_lock); return -1; }
        if (in.flags & LINUX_SS_DISABLE) {
            st->alt.sp = 0;
            st->alt.size = 0;
            st->alt.flags = LINUX_SS_DISABLE;
        } else {
            if (in.flags & LINUX_SS_ONSTACK) { spin_unlock(&sched_lock); return -22; }
            if (in.size < LINUX_MINSIGSTKSZ) { spin_unlock(&sched_lock); return -12; }
            if (!in.sp || !user_range_ok(in.sp, in.size)) {
                spin_unlock(&sched_lock);
                return -12;
            }
            st->alt.sp = in.sp;
            st->alt.size = in.size;
            st->alt.flags = 0;
        }
    }
    spin_unlock(&sched_lock);
    if (a2) kmemcpy((void *)(unsigned long)a2, &out, sizeof(out));
    return 0;
}

/* Build the Linux x86-64 signal frame below the parked user rsp and
 * redirect the returning syscall frame to the handler. Returns 0 when
 * the stack pointer leaves the mapped stack. */
static int signal_build_frame(syscall_frame_t *f, int sig, uint64_t handler,
                              uint64_t restorer, uint64_t oldmask,
                              uint64_t sa_flags) {
    proc_t *cur = proc_get(current_pid);
    unsigned long rsp, frame_top, base;
    int use_alt = 0;
    ksignal_frame_t *fr;
    ksignal_mcontext_t *mc;
    if (!cur) return 0;
    rsp = (unsigned long)cur->kstack;
    use_alt = (sa_flags & LINUX_SA_ONSTACK) && cur->sigs &&
              cur->sigs->alt.size > 0 && !signal_on_altstack(cur);
    frame_top = use_alt ? cur->sigs->alt.sp + cur->sigs->alt.size : rsp;
    if (frame_top < KSIGNAL_FRAME_BYTES + KSIGNAL_FRAME_SLACK + 16) return 0;
    /* The handler is entered by sysret, not call, so the frame leaves rsp
     * 8 mod 16: the System V ABI contract every C handler (glibc's too)
     * is compiled against. */
    base = ((frame_top - KSIGNAL_FRAME_BYTES - KSIGNAL_FRAME_SLACK) & ~15UL) - 8;
    if (!user_range_ok(base, KSIGNAL_FRAME_BYTES)) return 0;
    if (use_alt) {
        if (base < cur->sigs->alt.sp ||
            base + KSIGNAL_FRAME_BYTES > cur->sigs->alt.sp + cur->sigs->alt.size)
            return 0;
    } else {
        if (rsp < USER_LOAD_BASE + KSIGNAL_FRAME_BYTES + 16) return 0;
        if (rsp > USER_STACK_BASE && rsp <= USER_STACK_TOP
            && base < USER_STACK_BASE) return 0;
    }
    fr = (ksignal_frame_t *)base;
    kmemset(fr, 0, sizeof(*fr));
    fr->pretcode = restorer;
    mc = &fr->uc.uc_mcontext;
    mc->gregs[SIGREG_R8]  = f->r8;
    mc->gregs[SIGREG_R9]  = f->r9;
    mc->gregs[SIGREG_R10] = f->r10;
    mc->gregs[SIGREG_RDI] = f->rdi;
    mc->gregs[SIGREG_RSI] = f->rsi;
    mc->gregs[SIGREG_RBP] = f->rbp;
    mc->gregs[SIGREG_RBX] = f->rbx;
    mc->gregs[SIGREG_RDX] = f->rdx;
    mc->gregs[SIGREG_R12] = f->r12;
    mc->gregs[SIGREG_R13] = f->r13;
    mc->gregs[SIGREG_R14] = f->r14;
    mc->gregs[SIGREG_R15] = f->r15;
    mc->gregs[SIGREG_RSP] = rsp;
    mc->gregs[SIGREG_RIP] = f->rip;
    mc->gregs[SIGREG_EFL] = f->rflags;
    fr->uc.uc_sigmask = oldmask;
    if (use_alt) {
        fr->uc.uc_stack_ss_sp = cur->sigs->alt.sp;
        fr->uc.uc_stack_ss_size = cur->sigs->alt.size;
        fr->uc.uc_stack_ss_flags = 0;
    }
    fr->info.si_signo = sig;
    fr->info.si_code = LINUX_SI_USER;
    arch_fpu_save(fr->fpstate);
    mc->fpregs = (uint64_t)(unsigned long)fr->fpstate;
    /* The handler is entered on the frame itself: pretcode is its return
     * address, so the syscall exit must restore this rsp, not the
     * interrupted one. */
    cur->kstack = base;
    f->rip = handler;
    f->rdi = (uint64_t)sig;
    f->rsi = (uint64_t)(unsigned long)&fr->info;
    f->rdx = (uint64_t)(unsigned long)&fr->uc;
    (void)sa_flags;
    return 1;
}

/* Deliver one pending signal to the caller before it returns to ring 3.
 * Called from ksyscall; does nothing outside a ring-3 syscall or when
 * nothing is pending and unblocked. */
void signal_deliver_at_return(void) {
    syscall_frame_t *f = (syscall_frame_t *)syscall_frame_current();
    proc_t *cur;
    int sig = 0;
    uint64_t oldmask = 0, sa_mask = 0, handler = 0, restorer = 0, sa_flags = 0;
    if (!f) return;
    if (current_pid <= 0) return;
    cur = proc_get(current_pid);
    if (!cur || !cur->sigs) return;
    /* The parked rsp is the user stack only for a ring-3 entry; a ring-0
     * caller (ET_REL) must never have a frame built below its kernel
     * stack. */
    if (cur->kstack < USER_LOAD_BASE || cur->kstack >= USER_LOAD_END) return;
    spin_lock(&sched_lock);
    sig = signal_next_pending(cur->sigs->pending, cur->sigs->blocked);
    if (sig) {
        sig_shared_t *sh = cur->sigs->shared;
        cur->sigs->pending = signal_set_del(cur->sigs->pending, sig);
        oldmask = cur->sigs->blocked;
        handler = sh->handler[sig];
        restorer = sh->restorer[sig];
        sa_mask = sh->mask[sig];
        sa_flags = sh->flags[sig];
        if (handler != LINUX_SIG_DFL && handler != LINUX_SIG_IGN) {
            cur->sigs->blocked =
                signal_handler_mask(oldmask, sig, sa_mask, sa_flags);
            if (sa_flags & LINUX_SA_RESETHAND)
                sh->handler[sig] = LINUX_SIG_DFL;
        }
    }
    spin_unlock(&sched_lock);
    if (!sig) return;
    if (handler == LINUX_SIG_IGN) return;
    if (handler == LINUX_SIG_DFL) {
        int action = signal_default_action(sig);
        if (action == SIGDEF_TERM || action == SIGDEF_CORE)
            signal_terminate_self(sig);
        else if (action == SIGDEF_STOP)
            signal_stop_self(sig);
        return;
    }
    if (!signal_build_frame(f, sig, handler, restorer, oldmask, sa_flags))
        signal_terminate_self(LINUX_SIGSEGV);
}

/* rt_sigaction (13): install or read one disposition. sigsetsize must
 * be 8 (one 64-bit word). A user handler requires SA_RESTORER and a
 * restorer inside the user window: MiniOS has no vDSO trampoline. */
long sys_linux_sigaction(long a1, long a2, long a3, long a4,
                         long a5, long a6) {
    kernel_sigaction_t in, out;
    struct sigstate *st;
    proc_t *cur;
    int sig = (int)a1;
    (void)a5; (void)a6;
    if (a4 != LINUX_SIGSET_BYTES) return SIGSTATE_EINVAL;
    if (!signal_valid(sig)) return SIGSTATE_EINVAL;
    if (sig == LINUX_SIGKILL || sig == LINUX_SIGSTOP) return SIGSTATE_EINVAL;
    if (a2 && !user_range_ok((unsigned long)a2, sizeof(in))) return SIGSTATE_EFAULT;
    if (a3 && !user_range_ok((unsigned long)a3, sizeof(out))) return SIGSTATE_EFAULT;
    if (a2) {
        kmemcpy(&in, (void *)(unsigned long)a2, sizeof(in));
        if (in.handler != LINUX_SIG_DFL && in.handler != LINUX_SIG_IGN) {
            if (!user_range_ok(in.handler, 1)) return SIGSTATE_EFAULT;
            if (!(in.flags & LINUX_SA_RESTORER)) return SIGSTATE_EINVAL;
            if (!user_range_ok(in.restorer, 1)) return SIGSTATE_EFAULT;
        }
        in.mask = signal_set_normalize(in.mask);
    }
    spin_lock(&sched_lock);
    st = sigstate_ensure_locked(proc_get(current_pid));
    if (!st) {
        spin_unlock(&sched_lock);
        return SIGSTATE_ENOMEM;
    }
    cur = proc_get(current_pid);
    (void)cur;
    out.handler = st->shared->handler[sig];
    out.flags = st->shared->flags[sig];
    out.restorer = st->shared->restorer[sig];
    out.mask = st->shared->mask[sig];
    if (a2) {
        st->shared->handler[sig] = in.handler;
        st->shared->flags[sig] = in.flags;
        st->shared->restorer[sig] = in.restorer;
        st->shared->mask[sig] = in.mask;
    }
    spin_unlock(&sched_lock);
    if (a3) kmemcpy((void *)(unsigned long)a3, &out, sizeof(out));
    return 0;
}

/* rt_sigprocmask (14): how is BLOCK/UNBLOCK/SETMASK over the caller's
 * blocked set; KILL and STOP never block. sigsetsize must be 8. */
long sys_linux_sigprocmask(long a1, long a2, long a3, long a4,
                           long a5, long a6) {
    uint64_t in, old;
    struct sigstate *st;
    (void)a5; (void)a6;
    if (a4 != LINUX_SIGSET_BYTES) return SIGSTATE_EINVAL;
    if (a2 && a1 != LINUX_SIG_BLOCK && a1 != LINUX_SIG_UNBLOCK
        && a1 != LINUX_SIG_SETMASK) return SIGSTATE_EINVAL;
    if (a2 && !user_range_ok((unsigned long)a2, sizeof(in))) return SIGSTATE_EFAULT;
    if (a3 && !user_range_ok((unsigned long)a3, sizeof(old))) return SIGSTATE_EFAULT;
    if (a2) kmemcpy(&in, (void *)(unsigned long)a2, sizeof(in));
    spin_lock(&sched_lock);
    st = sigstate_ensure_locked(proc_get(current_pid));
    if (!st) {
        spin_unlock(&sched_lock);
        return SIGSTATE_ENOMEM;
    }
    old = st->blocked;
    if (a2) {
        in = signal_set_normalize(in);
        if (a1 == LINUX_SIG_BLOCK) st->blocked |= in;
        else if (a1 == LINUX_SIG_UNBLOCK) st->blocked &= ~in;
        else st->blocked = in;
        st->blocked = signal_set_normalize(st->blocked);
    }
    spin_unlock(&sched_lock);
    if (a3) kmemcpy((void *)(unsigned long)a3, &old, sizeof(old));
    return 0;
}

/** Docstring: Replace the caller's blocked signal mask atomically for
 * ppoll/epoll_pwait; returns the previous mask through oldmask. */
int signal_blocked_set(uint64_t mask, uint64_t *oldmask) {
    struct sigstate *st;
    proc_t *cur;
    uint64_t old;
    spin_lock(&sched_lock);
    cur = proc_get(current_pid);
    if (!cur) { spin_unlock(&sched_lock); return -3; }
    st = sigstate_ensure_locked(cur);
    if (!st) { spin_unlock(&sched_lock); return -12; }
    old = st->blocked;
    st->blocked = signal_set_normalize(mask);
    spin_unlock(&sched_lock);
    if (oldmask) *oldmask = old;
    return 0;
}

/* rt_sigreturn (15): the restorer calls it with rsp just past the
 * pretcode word, so the frame starts at rsp - 8. Restores the saved
 * registers, rflags, blocked mask and stack pointer; the saved rax is
 * this syscall's return value, so the asm exit puts it back in rax.
 * A frame with an unrunnable rip or rsp is a forced SIGSEGV, like
 * Linux. rcx and r11 are not restorable (the syscall ABI clobbers
 * them); the FPU image is restored from the frame's own fxsave slot
 * after validating MXCSR. */
long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6) {
    proc_t *cur = proc_get(current_pid);
    unsigned long usp, base;
    ksignal_frame_t *fr;
    uint64_t *g;
    syscall_frame_t *f;
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    if (!cur) return SIGSTATE_EINVAL;
    usp = (unsigned long)cur->kstack;
    if (usp < KSIGNAL_PRETCODE_BYTES) return SIGSTATE_EINVAL;
    base = usp - KSIGNAL_PRETCODE_BYTES;
    if (!user_range_ok(base, KSIGNAL_FRAME_BYTES)) return SIGSTATE_EINVAL;
    fr = (ksignal_frame_t *)base;
    g = fr->uc.uc_mcontext.gregs;
    if (!user_range_ok(g[SIGREG_RIP], 1)) {
        signal_terminate_self(LINUX_SIGSEGV);
        return 0;
    }
    if (!user_range_ok(g[SIGREG_RSP], 8)) {
        signal_terminate_self(LINUX_SIGSEGV);
        return 0;
    }
    f = (syscall_frame_t *)syscall_frame_current();
    if (!f) return SIGSTATE_EINVAL;
    f->rip = g[SIGREG_RIP];
    f->rflags = signal_rflags_restore(g[SIGREG_EFL]);
    f->rdi = g[SIGREG_RDI];
    f->rsi = g[SIGREG_RSI];
    f->rdx = g[SIGREG_RDX];
    f->r10 = g[SIGREG_R10];
    f->r8  = g[SIGREG_R8];
    f->r9  = g[SIGREG_R9];
    f->rbx = g[SIGREG_RBX];
    f->rbp = g[SIGREG_RBP];
    f->r12 = g[SIGREG_R12];
    f->r13 = g[SIGREG_R13];
    f->r14 = g[SIGREG_R14];
    f->r15 = g[SIGREG_R15];
    cur->kstack = g[SIGREG_RSP];
    if (cur->sigs)
        cur->sigs->blocked = signal_set_normalize(fr->uc.uc_sigmask);
    if (fr->uc.uc_mcontext.fpregs == (uint64_t)(unsigned long)fr->fpstate) {
        uint32_t mxcsr;
        kmemcpy(&mxcsr, fr->fpstate + KSIGNAL_FPSTATE_MXCSR_OFF, sizeof(mxcsr));
        if (mxcsr & ~KSIGNAL_MXCSR_VALID) {
            signal_terminate_self(LINUX_SIGSEGV);
            return 0;
        }
        arch_fpu_restore(fr->fpstate);
    }
    return (long)g[SIGREG_RAX];
}

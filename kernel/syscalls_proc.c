/* syscalls_proc.c - Process-management syscall handlers.
 *
 * First increment of the syscalls.c decomposition: the proc-leaf
 * handlers move here verbatim from kernel/syscalls.c.  Each handler
 * touches only scheduler state (current_pid, procs[], do_* /
 * seccomp_* / yield) plus the kernel-wide user_range_ok validator, so
 * this TU includes only kernel.h and sched.h.  The dispatch tables in
 * syscalls.c keep referencing these functions by their original names
 * (declared in syscalls_proc.h); no behaviour changes.
 */

#include "kernel.h"
#include "sched.h"
#include "sanitize.h"
#include "ksignal.h"
#include "proc_sec.h"
#include "pledge.h"
#include "syscalls_proc.h"

long sys_minios_clone(long flags, long newsp, long a3, long a4, long a5, long a6) {
    (void)a3; (void)a4; (void)a5; (void)a6;
    if (newsp && !user_range_ok((unsigned long)newsp, 8)) return EFAULT;
    return do_clone(flags, newsp);
}

long sys_minios_thread_spawn(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a4; (void)a5; (void)a6;
    unsigned long fn = (unsigned long)a1;
    unsigned long stack = (unsigned long)a2;
    if (!fn || !stack) return -1;
    if (!user_range_ok(fn, 1)) return EFAULT;
    if (!user_range_ok(stack - 8, 8)) return EFAULT;
    return do_thread_spawn(fn, stack, (unsigned long)a3);
}

/* Seccomp-basic (238): a1 = op (1 deny-one, 2 allow-one, 3 deny-all),
 * a2 = syscall number (ops 1-2). Applies to current_pid only; the
 * 200..343 MiniOS window is filterable, Linux numbers never are. */
long sys_minios_seccomp(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a3; (void)a4; (void)a5; (void)a6;
    int pid = current_pid;
    if (a1 == SECCOMP_OP_DENY_ONE) return seccomp_deny_one(pid, (int)a2);
    if (a1 == SECCOMP_OP_ALLOW_ONE) return seccomp_allow_one(pid, (int)a2);
    if (a1 == SECCOMP_OP_DENY_ALL) return seccomp_deny_all(pid);
    return -22;
}

/* Nice (239): a1 = new nice when a2 != 0, else query. Clamped NICE_MIN..NICE_MAX. */
long sys_minios_nice(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a3; (void)a4; (void)a5; (void)a6;
    int pid = current_pid;
    if (pid < 0 || pid >= MAX_PROCS || procs[pid].state == PROC_FREE) return -3;
    if (a2) {
        int n = (int)a1;
        if (n < NICE_MIN) n = NICE_MIN;
        if (n > NICE_MAX) n = NICE_MAX;
        procs[pid].nice = n;
    }
    return procs[pid].nice;
}

long sys_linux_yield(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    yield(); return 0;
}

/* getpid answers the thread group: a CLONE_THREAD member reports its
 * leader, a process its own pid. The pid-0 exec frame (a foreground `run`)
 * and threads it created keep answering 1, the value programs saw before
 * there were real pids. */
long sys_linux_getpid(long a1, long a2, long a3, long a4, long a5, long a6) {
    proc_t *p = proc_get(current_pid);
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    if (p && p->autoreap) return p->tgid > 0 ? p->tgid : 1;
    return current_pid > 0 ? current_pid : 1;
}

/* getppid (110): the parent process, 0 when that is the shell. */
long sys_linux_getppid(long a1, long a2, long a3, long a4, long a5, long a6) {
    proc_t *p = proc_get(current_pid);
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    if (p && p->autoreap) p = proc_get(p->tgid);
    return p && p->parent_pid > 0 ? p->parent_pid : 0;
}

/* Linux clone(2): (flags, newsp, parent_tid, child_tid, tls). */
long sys_linux_clone(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a6;
    return do_linux_clone((unsigned long)a1, (unsigned long)a2, (unsigned long)a3,
                          (unsigned long)a4, (unsigned long)a5);
}

long sys_linux_fork(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return do_fork();
}

long sys_linux_vfork(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return -38;
}

long sys_linux_execve(long a1, long a2, long a3, long a4, long a5, long a6) {
    const char *upath = (const char *)a1;
    const char *const *uargv = (const char *const *)a2;
    char resolved[RAMDISK_FNAME_LEN];
    char *kargv[EXECVE_MAX_ARGS + 1];
    char *strbuf = 0;
    int kargc = 0;
    long rc;
    (void)a3; (void)a4; (void)a5; (void)a6;
    /* a3 (envp) is ignored: setup_user_stack builds argc/argv only, so
     * every execve starts with an empty environment. Documented, not
     * silent: no caller-supplied pointer is dereferenced. */
    SANITIZE_STR(upath, RAMDISK_FNAME_LEN);
    /* /proc/self/exe re-runs the caller's own image (FreeDom re-execs
     * itself as a tab worker); docs/spec/kernel.md. */
    if (kstrcmp(upath, "/proc/self/exe") == 0) {
        const char *exe = proc_sec_exe(current_pid);
        if (!exe[0]) return -2;
        kstrncpy(resolved, exe, sizeof(resolved) - 1);
        resolved[sizeof(resolved) - 1] = 0;
    } else if (!fs_resolve(upath, resolved, sizeof(resolved))) {
        return -36;
    }
    rc = unveil_check(resolved, UNVEIL_X);
    if (rc) return rc;
    if (uargv) {
        if (!user_range_ok((unsigned long)uargv, sizeof(char *)))
            return EFAULT;
        strbuf = (char *)kmalloc(
            (unsigned long)EXECVE_MAX_ARGS * EXECVE_MAX_ARG);
        if (!strbuf) return -12;
        for (kargc = 0; kargc <= EXECVE_MAX_ARGS; kargc++) {
            const char *w;
            char *dst;
            unsigned long n;
            if (!user_range_ok((unsigned long)(uargv + kargc),
                               sizeof(char *))) {
                rc = EFAULT;
                goto execve_out;
            }
            w = uargv[kargc];
            if (!w) break;
            if (kargc >= EXECVE_MAX_ARGS) { rc = -7; goto execve_out; }
            /* Bounded per-byte copy: a racing sibling thread can only
             * change content inside the validated window, never push
             * the copy past strbuf (the NUL is guaranteed by
             * construction, overlong words refuse with -E2BIG). */
            dst = strbuf + (unsigned long)kargc * EXECVE_MAX_ARG;
            for (n = 0; n < EXECVE_MAX_ARG; n++) {
                if (!user_range_ok((unsigned long)(w + n), 1)) {
                    rc = EFAULT;
                    goto execve_out;
                }
                dst[n] = w[n];
                if (!w[n]) break;
            }
            if (n >= EXECVE_MAX_ARG) { rc = -7; goto execve_out; }
            kargv[kargc] = dst;
        }
        if (kargc > EXECVE_MAX_ARGS) { rc = -7; goto execve_out; }
    }
    kargv[kargc] = 0;
    /* Success never returns (ring-3 entry through user_trampoline);
     * failure frees strbuf below with the caller untouched. */
    rc = do_execve(resolved, kargc, kargv);
execve_out:
    if (strbuf) kfree(strbuf);
    return rc;
}

/* Shared by sys_linux_exit (60) and the exit_group fall-through (231).
 * pid 0 is the k_exec_user context (the shell running an ET_EXEC
 * program, or a SYS_SPAWN child): its exit must klongjmp back to the
 * shell.  proc_count is the wrong discriminator there: threads
 * registered by the program make it > 1 even though this context is
 * still the exec frame.  Every other pid (forked children, threads)
 * exits through the scheduler as a ZOMBIE for the parent to reap. */
long do_proc_exit(long code) {
    if (current_pid != 0) {
        do_exit((int)code);
        return 0;
    }
    exec_exit_code = code < 0 ? LINUX_SIGNAL_EXIT_BASE - (int)code : (int)code;
    klongjmp(&exec_return, 1);
    return 0;
}

long sys_linux_exit(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return do_proc_exit(a1 & LINUX_EXIT_STATUS_MASK);
}

/* Linux wait status words (docs/spec/smp-sched.md): a normal exit carries
 * its code in bits 8..15, a death by signal the signal number in bits
 * 0..6. MiniOS records a signal death as a negative exit code: -1 is the
 * historic kill (SIGKILL), -N is signal N (a seccomp kill is -SIGSYS). */
#define LINUX_WNOHANG        1
#define LINUX_SIGKILL        9
#define LINUX_STATUS_SHIFT   8
#define LINUX_STATUS_CODE    0xff
#define LINUX_ECHILD         (-10)
#define LINUX_EINVAL         (-22)
#define LINUX_ESRCH          (-3)

static int linux_wait_status(int code) {
    if (code < 0) {
        int sig = (code == -1) ? LINUX_SIGKILL : -code;
        if (sig <= 0 || sig > LINUX_SIGNAL_MAX) sig = LINUX_SIGKILL;
        return sig;
    }
    return (code & LINUX_STATUS_CODE) << LINUX_STATUS_SHIFT;
}

#define LINUX_RUSAGE_BYTES 144UL
#define LINUX_RUSAGE_WORDS (LINUX_RUSAGE_BYTES / sizeof(unsigned long))
#define LINUX_SIGINFO_BYTES 128UL
#define LINUX_TICK_HZ 100UL
#define LINUX_SIGCHLD_NR 17

/** Docstring: Fill one Linux x86-64 rusage buffer from CPU ticks at 100 Hz. */
static void rusage_fill(unsigned long *ru, unsigned long ticks) {
    unsigned i;
    for (i = 0; i < LINUX_RUSAGE_WORDS; i++) ru[i] = 0;
    ru[0] = ticks / LINUX_TICK_HZ;
    ru[1] = (ticks % LINUX_TICK_HZ) * (1000000UL / LINUX_TICK_HZ);
}

/* wait4(pid, status, options, rusage): returns the reaped child's pid and
 * stores the Linux status word; WNOHANG returns 0 while nothing has
 * exited; -ECHILD with no matching child. The optional rusage pointer gets
 * the reaped child's CPU time. */
long sys_linux_wait4(long a1, long a2, long a3, long a4, long a5, long a6) {
    int *status = (int *)a2;
    int options = (int)a3;
    int pid = (int)a1;
    int found = 0;
    int kind = WAIT_KIND_NONE;
    int code;
    unsigned long cpu = 0;
    (void)a5; (void)a6;
    if (a2 && !user_range_ok((unsigned long)a2, sizeof(int))) return EFAULT;
    if (a4 && !user_range_ok((unsigned long)a4, LINUX_RUSAGE_BYTES)) return EFAULT;
    if (options & ~(LINUX_WNOHANG | LINUX_WUNTRACED | LINUX_WCONTINUED))
        return LINUX_EINVAL;
    if (pid == 0 || pid < -1) pid = -1;
    code = do_waitpid_linux(pid, options, &found, &kind, &cpu);
    if (code == WAITPID_NOCHILD) return LINUX_ECHILD;
    if (code == WAITPID_NONE) return 0;
    if (code == WAITPID_EINTR) return -4;
    if (status) {
        if (kind == WAIT_KIND_STOPPED) *status = ((code & 0xff) << 8) | 0x7f;
        else if (kind == WAIT_KIND_CONTINUED) *status = 0xffff;
        else *status = linux_wait_status(code);
    }
    if (a4) {
        unsigned long ru[LINUX_RUSAGE_WORDS];
        rusage_fill(ru, kind == WAIT_KIND_NONE ? cpu : 0);
        kmemcpy((void *)(unsigned long)a4, ru, LINUX_RUSAGE_BYTES);
    }
    return found;
}

/** Docstring: getrusage(98): own or children CPU time from scheduler
 * tick accounting; unsupported metrics remain zero, never invented. */
long sys_linux_getrusage(long a1, long a2, long a3, long a4,
                         long a5, long a6) {
    unsigned long ru[LINUX_RUSAGE_WORDS];
    proc_t *p;
    unsigned long ticks = 0;
    (void)a3; (void)a4; (void)a5; (void)a6;
    if (a2 && !user_range_ok((unsigned long)a2, LINUX_RUSAGE_BYTES))
        return EFAULT;
    if ((int)a1 != 0 && (int)a1 != -1 && (int)a1 != 1) return LINUX_EINVAL;
    p = proc_get(current_pid);
    if (!p) return -3;
    if ((int)a1 == -1) ticks = p->child_cpu_ticks;
    else ticks = p->cpu_ticks;
    rusage_fill(ru, ticks);
    if (a2) kmemcpy((void *)(unsigned long)a2, ru, LINUX_RUSAGE_BYTES);
    return 0;
}

/** Docstring: waitid(247): extended wait reporting a siginfo_t, including
 * WNOWAIT peek and P_PGID/P_PIDFD selection. */
long sys_linux_waitid(long a1, long a2, long a3, long a4, long a5,
                      long a6) {
    int idtype = (int)a1;
    long id = a2;
    int options = (int)a4;
    int found = 0, kind = 0, code = 0;
    unsigned int uid = 0;
    unsigned long cpu = 0;
    unsigned char info[LINUX_SIGINFO_BYTES];
    unsigned long ru[LINUX_RUSAGE_WORDS];
    long rc;
    (void)a6;
    if (a3 && !user_range_ok((unsigned long)a3, LINUX_SIGINFO_BYTES))
        return EFAULT;
    if (a5 && !user_range_ok((unsigned long)a5, LINUX_RUSAGE_BYTES))
        return EFAULT;
    if (idtype != LINUX_P_ALL && idtype != LINUX_P_PID &&
        idtype != LINUX_P_PGID && idtype != LINUX_P_PIDFD) return LINUX_EINVAL;
    if (options & ~(LINUX_WNOHANG | LINUX_WSTOPPED | LINUX_WEXITED |
                    LINUX_WCONTINUED | LINUX_WNOWAIT)) return LINUX_EINVAL;
    if (!(options & (LINUX_WSTOPPED | LINUX_WEXITED | LINUX_WCONTINUED)))
        return LINUX_EINVAL;
    if (idtype == LINUX_P_PIDFD) {
        KFILE *f;
        if (id < 0) return -9;
        f = kfd_get((int)id);
        if (!f || !f->is_pidfd) {
            if (f) kfd_put(f);
            return -9;
        }
        id = f->pidfd_pid;
        kfd_put(f);
        idtype = LINUX_P_PID;
    } else if (idtype == LINUX_P_PID && id <= 0) {
        return LINUX_EINVAL;
    } else if (idtype == LINUX_P_PGID && id < 0) {
        return LINUX_EINVAL;
    }
    rc = do_waitid_linux(idtype, id, options, &found, &kind, &code, &uid,
                         &cpu, (options & LINUX_WNOWAIT) != 0);
    if (rc == WAITPID_NOCHILD) return LINUX_ECHILD;
    if (rc == WAITPID_EINTR) return -4;
    if (rc == WAITPID_NONE) return 0;
    if (rc < 0) return rc;
    kmemset(info, 0, sizeof(info));
    if (found > 0) {
        int si_code, status;
        if (kind == WAIT_KIND_STOPPED) {
            si_code = LINUX_CLD_STOPPED;
            status = code;
        } else if (kind == WAIT_KIND_CONTINUED) {
            si_code = LINUX_CLD_CONTINUED;
            status = code;
        } else if (code < 0) {
            si_code = LINUX_CLD_KILLED;
            status = (code == -1) ? LINUX_SIGKILL : -code;
        } else {
            si_code = LINUX_CLD_EXITED;
            status = code & 0xff;
        }
        ((int *)info)[0] = LINUX_SIGCHLD_NR;
        ((int *)info)[2] = si_code;
        ((int *)info)[4] = found;
        ((unsigned int *)info)[5] = uid;
        ((int *)info)[6] = status;
    }
    if (a3) kmemcpy((void *)(unsigned long)a3, info, LINUX_SIGINFO_BYTES);
    if (a5) {
        rusage_fill(ru, (found > 0 && kind == WAIT_KIND_NONE) ? cpu : 0);
        kmemcpy((void *)(unsigned long)a5, ru, LINUX_RUSAGE_BYTES);
    }
    return 0;
}

/* Signals whose default action terminates the process, for the legacy
 * pid-0 tgkill unwind path. Processes with a pid use signal_send's
 * default-action table (kernel/signal.c), which also covers real-time
 * signals and user handlers. */
int linux_signal_fatal(long sig) {
    static const long fatal[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
                                  14, 15, 24, 25, 26, 27, 29, 30, 31 };
    unsigned i;
    for (i = 0; i < sizeof(fatal) / sizeof(fatal[0]); i++)
        if (fatal[i] == sig) return 1;
    return 0;
}

/* kill(pid, sig): sig 0 only probes that pid exists; otherwise the
 * signal goes through signal_send, so a user handler is queued and
 * delivered on the target's next syscall return, a default terminating
 * signal ends it as killed by sig (wait4 reports WTERMSIG), and an
 * ignored default is a no-op. pid 0 signals the caller's own process
 * group and a negative pid the group -pid. */
long sys_linux_kill(long a1, long a2, long a3, long a4, long a5, long a6) {
    proc_t *t;
    (void)a3; (void)a4; (void)a5; (void)a6;
    if (a2 < 0 || a2 > LINUX_SIGNAL_MAX) return LINUX_EINVAL;
    if (a1 < 0) {
        int r = signal_send_pgrp((int)-a1, (int)a2);
        return r == 0 ? 0 : LINUX_ESRCH;
    }
    if (a1 == 0) {
        int g = do_getpgid(0);
        if (g < 0) return LINUX_ESRCH;
        return signal_send_pgrp(g, (int)a2) == 0 ? 0 : LINUX_ESRCH;
    }
    if (a1 >= MAX_PROCS) return LINUX_ESRCH;
    t = proc_get((int)a1);
    if (!t || t->state == PROC_FREE || t->state == PROC_ZOMBIE) return LINUX_ESRCH;
    if (a2 == 0) return 0;
    return signal_send((int)a1, (int)a2);
}

long sys_linux_setpgid(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a3; (void)a4; (void)a5; (void)a6;
    return do_setpgid((int)a1, (int)a2);
}

long sys_linux_getpgrp(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return do_getpgid(0);
}

long sys_linux_getpgid(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return do_getpgid((int)a1);
}

long sys_linux_setsid(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return do_setsid();
}

long sys_linux_getsid(long a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return do_getsid((int)a1);
}

long sys_linux_gettid(long a1, long a2, long a3, long a4, long a5, long a6) {
    /* Phase 0.4: the thread's own pid, not a constant 1. Every
     * thread_spawn/clone child owns a distinct pid and current_pid
     * resolves per-CPU via the GS base, so pthread_self layers on top. */
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return (long)current_pid;
}

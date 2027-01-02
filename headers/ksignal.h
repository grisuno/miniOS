#ifndef KSIGNAL_H
#define KSIGNAL_H

/** Docstring: ksignal.h -- Linux x86-64 signal ABI and pure helpers.
 *
 * Shared by the kernel (kernel/signal.c) and the host suite
 * (tests/test_signal.c, make test-signal). Nothing here touches kernel
 * state: the structures mirror what glibc and a raw-syscall program
 * expect across rt_sigaction and rt_sigreturn, and the inline helpers
 * are the set arithmetic the delivery path is built from.
 *
 * Frame layout (matches Linux arch/x86-64):
 *   [rsp-448 .. rsp) ksignal_frame_t, 16-aligned start
 *     +0    pretcode   user restorer (SA_RESTORER; the only trampoline
 *                      MiniOS accepts, there is no vDSO)
 *     +8    ucontext (304 bytes: flags, link, stack_t, mcontext, mask)
 *     +312  siginfo (128 bytes)
 * gregs[] follows glibc's mcontext order so a handler that inspects or
 * edits uc_mcontext sees the Linux indexes.
 */

#include <stdint.h>

#define LINUX_NSIG          64
#define LINUX_SIGNAL_MAX    64
#define LINUX_SIGSET_BYTES  8
#define LINUX_SS_ONSTACK    1
#define LINUX_SS_DISABLE    2
#define LINUX_SS_AUTODISARM (1u << 31)
#define LINUX_STACK_T_BYTES 24UL
#define LINUX_MINSIGSTKSZ   2048UL

#define LINUX_SIGHUP        1
#define LINUX_SIGINT        2
#define LINUX_SIGQUIT       3
#define LINUX_SIGILL        4
#define LINUX_SIGTRAP       5
#define LINUX_SIGABRT       6
#define LINUX_SIGBUS        7
#define LINUX_SIGFPE        8
#define LINUX_SIGKILL       9
#define LINUX_SIGUSR1       10
#define LINUX_SIGSEGV       11
#define LINUX_SIGUSR2       12
#define LINUX_SIGPIPE       13
#define LINUX_SIGALRM       14
#define LINUX_SIGTERM       15
#define LINUX_SIGCHLD       17
#define LINUX_SIGCONT       18
#define LINUX_SIGSTOP       19
#define LINUX_SIGTSTP       20
#define LINUX_SIGTTIN       21
#define LINUX_SIGTTOU       22
#define LINUX_SIGURG        23
#define LINUX_SIGWINCH      28
#define LINUX_SIGSYS        31
#define LINUX_SIGRTMIN      32

#define LINUX_SIG_DFL       0UL
#define LINUX_SIG_IGN       1UL

#define LINUX_SA_NOCLDSTOP  0x00000001UL
#define LINUX_SA_NOCLDWAIT  0x00000002UL
#define LINUX_SA_SIGINFO    0x00000004UL
#define LINUX_SA_RESTORER   0x04000000UL
#define LINUX_SA_ONSTACK    0x08000000UL
#define LINUX_SA_RESTART    0x10000000UL
#define LINUX_SA_NODEFER    0x40000000UL
#define LINUX_SA_RESETHAND  0x80000000UL

#define LINUX_SIG_BLOCK     0
#define LINUX_SIG_UNBLOCK   1
#define LINUX_SIG_SETMASK   2

/* Default-action classes (signal(7)). */
#define SIGDEF_TERM         0
#define SIGDEF_CORE         1
#define SIGDEF_IGNORE       2
#define SIGDEF_STOP         3
#define SIGDEF_CONT         4

/* siginfo si_code values the kernel produces. */
#define LINUX_SI_USER       0
#define LINUX_SI_KERNEL     0x80
#define LINUX_SI_TKILL      (-6)
#define LINUX_CLD_EXITED    1
#define LINUX_CLD_KILLED    2
#define LINUX_CLD_DUMPED    3
#define LINUX_CLD_STOPPED   5
#define LINUX_CLD_CONTINUED 6

/* rt_sigaction argument: the layout glibc translates to before the
 * syscall (uapi struct sigaction). The kernel requires sigsetsize 8. */
typedef struct {
    uint64_t handler;
    uint64_t flags;
    uint64_t restorer;
    uint64_t mask;
} kernel_sigaction_t;

typedef struct {
    uint64_t sp;
    int32_t  flags;
    uint32_t pad;
    uint64_t size;
} signal_altstack_t;

#define KERNEL_SIGACTION_BYTES 32

/* mcontext gregs indexes (glibc REG_* order). */
#define SIGREG_R8       0
#define SIGREG_R9       1
#define SIGREG_R10      2
#define SIGREG_R11      3
#define SIGREG_R12      4
#define SIGREG_R13      5
#define SIGREG_R14      6
#define SIGREG_R15      7
#define SIGREG_RDI      8
#define SIGREG_RSI      9
#define SIGREG_RBP      10
#define SIGREG_RBX      11
#define SIGREG_RDX      12
#define SIGREG_RAX      13
#define SIGREG_RCX      14
#define SIGREG_RSP      15
#define SIGREG_RIP      16
#define SIGREG_EFL      17
#define SIGREG_CSGSFS   18
#define SIGREG_ERR      19
#define SIGREG_TRAPNO   20
#define SIGREG_OLDMASK  21
#define SIGREG_CR2      22
#define SIGREG_NGREG    23

typedef struct {
    uint64_t gregs[SIGREG_NGREG];
    uint64_t fpregs;
    uint64_t reserved1[8];
} ksignal_mcontext_t;

typedef struct {
    uint64_t uc_flags;
    uint64_t uc_link;
    uint64_t uc_stack_ss_sp;
    uint32_t uc_stack_ss_flags;
    uint32_t uc_stack_pad;
    uint64_t uc_stack_ss_size;
    ksignal_mcontext_t uc_mcontext;
    uint64_t uc_sigmask;
} ksignal_ucontext_t;

#define KSIGNAL_UCONTEXT_BYTES 304
#define KSIGNAL_UC_SIGMASK_OFF 296

typedef struct {
    int32_t  si_signo;
    int32_t  si_errno;
    int32_t  si_code;
    int32_t  si_pad;
    uint64_t si_fields[14];
} ksignal_siginfo_t;

#define KSIGNAL_SIGINFO_BYTES 128
#define KSIGNAL_INFO_KILL_PID_OFF  16
#define KSIGNAL_INFO_KILL_UID_OFF  20
#define KSIGNAL_INFO_CHLD_STATUS_OFF 24
#define KSIGNAL_INFO_FAULT_ADDR_OFF 16

/* The FPU image is the legacy fxsave area (512 bytes, 16-aligned), placed
 * after the siginfo so every glibc-visible offset above is unchanged.
 * uc_mcontext.fpregs points at it; rt_sigreturn restores it when the
 * handler leaves that pointer alone. */
#define KSIGNAL_FPSTATE_BYTES    512
#define KSIGNAL_FPSTATE_MXCSR_OFF 24
#define KSIGNAL_MXCSR_VALID      0xFFFFu

typedef struct {
    uint64_t            pretcode;
    ksignal_ucontext_t  uc;
    ksignal_siginfo_t   info;
    uint8_t             fpstate[KSIGNAL_FPSTATE_BYTES];
} ksignal_frame_t;

#define KSIGNAL_FRAME_BYTES      952
#define KSIGNAL_FRAME_SLACK      8
#define KSIGNAL_PRETCODE_BYTES   8
#define KSIGNAL_UC_OFF           8
#define KSIGNAL_MCONTEXT_OFF     (KSIGNAL_UC_OFF + 40)
#define KSIGNAL_SIGMASK_OFF      (KSIGNAL_UC_OFF + KSIGNAL_UC_SIGMASK_OFF)
#define KSIGNAL_INFO_OFF         (KSIGNAL_UC_OFF + KSIGNAL_UCONTEXT_BYTES)
#define KSIGNAL_FPSTATE_OFF      (KSIGNAL_INFO_OFF + KSIGNAL_SIGINFO_BYTES)

/* User rflags bits a sigreturn may restore: arithmetic flags, DF and OF.
 * IF is forced on (ring 3 never runs with it off) and IOPL, NT, TF, VM,
 * RF, AC and the ID bit never come back from a user frame. */
#define KSIGNAL_RFLAGS_KEEP  0xCD5UL
#define KSIGNAL_RFLAGS_FORCE 0x202UL

static inline int signal_valid(int sig) {
    return sig >= 1 && sig <= LINUX_SIGNAL_MAX;
}

static inline uint64_t signal_bit(int sig) {
    return (uint64_t)1 << (unsigned)(sig - 1);
}

static inline int signal_set_member(uint64_t set, int sig) {
    return (int)((set >> (unsigned)(sig - 1)) & 1u);
}

static inline uint64_t signal_set_add(uint64_t set, int sig) {
    return set | signal_bit(sig);
}

static inline uint64_t signal_set_del(uint64_t set, int sig) {
    return set & ~signal_bit(sig);
}

/* A blocked set never keeps SIGKILL or SIGSTOP: both act regardless. */
static inline uint64_t signal_set_normalize(uint64_t set) {
    return set & ~(signal_bit(LINUX_SIGKILL) | signal_bit(LINUX_SIGSTOP));
}

/* Lowest pending signal not blocked, 0 when none is deliverable. */
static inline int signal_next_pending(uint64_t pending, uint64_t blocked) {
    uint64_t d = pending & ~signal_set_normalize(blocked);
    int sig = 1;
    if (!d) return 0;
    while (!(d & 1u)) {
        d >>= 1;
        sig++;
    }
    return sig;
}

/* Default action class of a signal with handler SIG_DFL. */
static inline int signal_default_action(int sig) {
    switch (sig) {
    case LINUX_SIGCHLD:
    case LINUX_SIGURG:
    case LINUX_SIGWINCH:
        return SIGDEF_IGNORE;
    case LINUX_SIGCONT:
        return SIGDEF_CONT;
    case LINUX_SIGSTOP:
    case LINUX_SIGTSTP:
    case LINUX_SIGTTIN:
    case LINUX_SIGTTOU:
        return SIGDEF_STOP;
    case LINUX_SIGQUIT:
    case LINUX_SIGILL:
    case LINUX_SIGTRAP:
    case LINUX_SIGABRT:
    case LINUX_SIGBUS:
    case LINUX_SIGFPE:
    case LINUX_SIGSEGV:
    case LINUX_SIGSYS:
        return SIGDEF_CORE;
    default:
        return SIGDEF_TERM;
    }
}

/* The blocked set a handler runs under: the process mask plus the
 * handler's own mask plus the delivered signal itself, unless
 * SA_NODEFER. Always normalized (KILL/STOP never block). */
static inline uint64_t signal_handler_mask(uint64_t blocked, int sig,
                                           uint64_t sa_mask,
                                           uint64_t sa_flags) {
    uint64_t m = blocked | sa_mask;
    if (!(sa_flags & LINUX_SA_NODEFER)) m |= signal_bit(sig);
    return signal_set_normalize(m);
}

/* rflags restored by sigreturn from a user frame. */
static inline uint64_t signal_rflags_restore(uint64_t saved) {
    return (saved & KSIGNAL_RFLAGS_KEEP) | KSIGNAL_RFLAGS_FORCE;
}

#endif

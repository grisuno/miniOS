/*
 * sigtest - Linux signal ABI from ring 3, proved against the real kernel.
 *
 * Built like forktest (gcc -static -no-pie -nostdlib, raw syscalls, no
 * libc). Installs a SIGUSR1 handler with SA_RESTORER (the only trampoline
 * MiniOS accepts: no vDSO), proves it runs after kill(self) and that the
 * restorer's rt_sigreturn resumes the interrupted code, proves a blocked
 * signal stays pending until unblocked, and proves the default action:
 * a forked child with no handler dies from SIGTERM and wait4 reports
 * WTERMSIG. Prints "signal: ok" and exits 0, or a diagnostic and
 * nonzero.
 */

static long sg_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6) {
    long ret;
    register long r10 __asm__("r10") = a4;
    register long r8 __asm__("r8") = a5;
    register long r9 __asm__("r9") = a6;
    __asm__ volatile("syscall"
                     : "=a"(ret)
                     : "a"(n), "D"(a1), "S"(a2), "d"(a3),
                       "r"(r10), "r"(r8), "r"(r9)
                     : "rcx", "r11", "memory");
    return ret;
}

#define SG_SYS_read     0
#define SG_SYS_write    1
#define SG_SYS_rt_sigaction  13
#define SG_SYS_rt_sigprocmask 14
#define SG_SYS_yield    24
#define SG_SYS_getpid   39
#define SG_SYS_fork     57
#define SG_SYS_exit     60
#define SG_SYS_wait4    61
#define SG_SYS_kill     62
#define SG_SIGUSR1      10
#define SG_SIGTERM      15
#define SG_SIGCONT      18
#define SG_SIGSTOP      19
#define SG_SIGKILL      9
#define SG_WUNTRACED    2
#define SG_WCONTINUED   8
#define SG_SIG_BLOCK    0
#define SG_SIG_UNBLOCK  1
#define SG_SA_RESTORER  0x04000000UL

struct sg_ksa {
    void          *handler;
    unsigned long  flags;
    void          *restorer;
    unsigned long  mask;
};

static volatile long sg_got;

static void sg_restorer(void) {
    __asm__ volatile("mov $15, %rax; syscall");
}

static void sg_handler(int sig) {
    sg_got = sig;
}

static unsigned long sg_strlen(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    return n;
}

static void sg_write(const char *s) {
    sg_syscall6(SG_SYS_write, 1, (long)s, (long)sg_strlen(s), 0, 0, 0);
}

static void sg_exit(long code) {
    sg_syscall6(SG_SYS_exit, code, 0, 0, 0, 0, 0);
    while (1) { }
}

void _start(void) {
    struct sg_ksa sa;
    unsigned long set;
    long pid, st, child, code;

    sa.handler = (void *)sg_handler;
    sa.flags = SG_SA_RESTORER;
    sa.restorer = (void *)sg_restorer;
    sa.mask = 0;
    if (sg_syscall6(SG_SYS_rt_sigaction, SG_SIGUSR1, (long)&sa, 0, 8, 0, 0) != 0) {
        sg_write("signal: sigaction failed\n");
        sg_exit(1);
    }

    pid = sg_syscall6(SG_SYS_getpid, 0, 0, 0, 0, 0, 0);
    sg_syscall6(SG_SYS_kill, pid, SG_SIGUSR1, 0, 0, 0, 0);
    if (sg_got != SG_SIGUSR1) {
        sg_write("signal: handler did not run\n");
        sg_exit(1);
    }
    sg_write("signal: handler ok\n");

    sg_got = 0;
    set = 1UL << (SG_SIGUSR1 - 1);
    sg_syscall6(SG_SYS_rt_sigprocmask, SG_SIG_BLOCK, (long)&set, 0, 8, 0, 0);
    sg_syscall6(SG_SYS_kill, pid, SG_SIGUSR1, 0, 0, 0, 0);
    if (sg_got != 0) {
        sg_write("signal: blocked signal ran\n");
        sg_exit(1);
    }
    sg_syscall6(SG_SYS_rt_sigprocmask, SG_SIG_UNBLOCK, (long)&set, 0, 8, 0, 0);
    if (sg_got != SG_SIGUSR1) {
        sg_write("signal: pending signal lost\n");
        sg_exit(1);
    }
    sg_write("signal: blocked ok\n");

    child = sg_syscall6(SG_SYS_fork, 0, 0, 0, 0, 0, 0);
    if (child == 0) {
        for (;;) sg_syscall6(SG_SYS_yield, 0, 0, 0, 0, 0, 0);
    }
    if (child < 0) {
        sg_write("signal: fork failed\n");
        sg_exit(1);
    }
    sg_syscall6(SG_SYS_yield, 0, 0, 0, 0, 0, 0);
    sg_syscall6(SG_SYS_kill, child, SG_SIGTERM, 0, 0, 0, 0);
    st = 0;
    code = sg_syscall6(SG_SYS_wait4, child, (long)&st, 0, 0, 0, 0);
    if (code != child || (st & 0x7f) != SG_SIGTERM) {
        sg_write("signal: default action wrong\n");
        sg_exit(1);
    }
    sg_write("signal: default ok\n");

    child = sg_syscall6(SG_SYS_fork, 0, 0, 0, 0, 0, 0);
    if (child == 0) {
        for (;;) sg_syscall6(SG_SYS_yield, 0, 0, 0, 0, 0, 0);
    }
    if (child < 0) {
        sg_write("signal: fork failed\n");
        sg_exit(1);
    }
    sg_syscall6(SG_SYS_yield, 0, 0, 0, 0, 0, 0);
    sg_syscall6(SG_SYS_kill, child, SG_SIGSTOP, 0, 0, 0, 0);
    st = 0;
    code = sg_syscall6(SG_SYS_wait4, child, (long)&st, SG_WUNTRACED, 0, 0, 0);
    if (code != child || (st & 0xff) != 0x7f || ((st >> 8) & 0xff) != SG_SIGSTOP) {
        sg_write("signal: stop not reported\n");
        sg_exit(1);
    }
    sg_syscall6(SG_SYS_kill, child, SG_SIGCONT, 0, 0, 0, 0);
    code = sg_syscall6(SG_SYS_wait4, child, (long)&st, SG_WCONTINUED, 0, 0, 0);
    if (code != child || st != 0xffff) {
        sg_write("signal: continue not reported\n");
        sg_exit(1);
    }
    sg_syscall6(SG_SYS_kill, child, SG_SIGKILL, 0, 0, 0, 0);
    sg_syscall6(SG_SYS_wait4, child, (long)&st, 0, 0, 0, 0);
    sg_write("signal: job ok\n");

    sg_write("signal: ok\n");
    sg_exit(0);
}

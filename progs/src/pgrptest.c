/*
 * pgrptest - process groups and sessions, proved from ring 3.
 *
 * The shell puts every foreground job in its own process group, so this
 * program starts as a group leader: getpgrp() equals getpid(), getpgid()
 * and getsid() agree, and setsid() must fail with -EPERM. A forked child
 * inherits the group but not the leadership, so its setsid() succeeds and
 * it leads a fresh session and group; the parent reaps it, then probes
 * its own group with kill(-pgrp, 0), a dead group with -ESRCH and rejects
 * a negative pgid with -EINVAL. Prints "pgrp: ok" and exits 0 on success,
 * a diagnostic and nonzero exit on any deviation.
 */

static long px_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6) {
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

#define SYS_write    1
#define SYS_getpid  39
#define SYS_fork    57
#define SYS_exit    60
#define SYS_wait4   61
#define SYS_kill    62
#define SYS_setpgid 109
#define SYS_getpgrp 111
#define SYS_setsid  112
#define SYS_getpgid 121
#define SYS_getsid  124

static unsigned long px_strlen(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    return n;
}

static void px_write(const char *s) {
    px_syscall6(SYS_write, 1, (long)s, (long)px_strlen(s), 0, 0, 0);
}

static void px_exit(long code) {
    px_syscall6(SYS_exit, code, 0, 0, 0, 0, 0);
    while (1) { }
}

void _start(void) {
    long me = px_syscall6(SYS_getpid, 0, 0, 0, 0, 0, 0);
    long pgrp = px_syscall6(SYS_getpgrp, 0, 0, 0, 0, 0, 0);
    long pid;
    if (pgrp != me || px_syscall6(SYS_getpgid, 0, 0, 0, 0, 0, 0) != me) {
        px_write("pgrp: foreground job is not its own group\n");
        px_exit(1);
    }
    if (px_syscall6(SYS_setsid, 0, 0, 0, 0, 0, 0) != -1) {
        px_write("pgrp: setsid from a group leader must fail\n");
        px_exit(2);
    }
    if (px_syscall6(SYS_setpgid, 0, -1, 0, 0, 0, 0) != -22) {
        px_write("pgrp: negative pgid must be EINVAL\n");
        px_exit(3);
    }
    if (px_syscall6(SYS_getpgid, 0x7fff, 0, 0, 0, 0, 0) != -3) {
        px_write("pgrp: unknown pid must be ESRCH\n");
        px_exit(4);
    }
    pid = px_syscall6(SYS_fork, 0, 0, 0, 0, 0, 0);
    if (pid < 0) {
        px_write("pgrp: fork refused\n");
        px_exit(5);
    }
    if (pid == 0) {
        long cme = px_syscall6(SYS_getpid, 0, 0, 0, 0, 0, 0);
        if (px_syscall6(SYS_getpgrp, 0, 0, 0, 0, 0, 0) != me) {
            px_write("pgrp: child lost the inherited group\n");
            px_exit(6);
        }
        if (px_syscall6(SYS_setsid, 0, 0, 0, 0, 0, 0) != cme) {
            px_write("pgrp: child setsid refused\n");
            px_exit(7);
        }
        if (px_syscall6(SYS_getsid, 0, 0, 0, 0, 0, 0) != cme) {
            px_write("pgrp: child getsid wrong\n");
            px_exit(11);
        }
        if (px_syscall6(SYS_getpgid, 0, 0, 0, 0, 0, 0) != cme) {
            px_write("pgrp: child getpgid wrong\n");
            px_exit(12);
        }
        px_exit(0);
    }
    {
        int status = -1;
        long w = px_syscall6(SYS_wait4, pid, (long)&status, 0, 0, 0, 0);
        if (w != pid || status != 0) {
            px_write("pgrp: child reported a pgrp error\n");
            px_exit(8);
        }
    }
    if (px_syscall6(SYS_kill, -pgrp, 0, 0, 0, 0, 0) != 0) {
        px_write("pgrp: kill(-pgrp, 0) must succeed for a live group\n");
        px_exit(9);
    }
    if (px_syscall6(SYS_kill, -0x7fff, 0, 0, 0, 0, 0) != -3) {
        px_write("pgrp: kill of a dead group must be ESRCH\n");
        px_exit(10);
    }
    px_write("pgrp: ok\n");
    px_exit(0);
}

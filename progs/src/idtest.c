/*
 * idtest - exec-time credential transitions from ring 3.
 *
 * Started as root it marks its own image set-user-ID/set-group-ID for
 * uid/gid 1000 and re-execs it; as a non-root it prints the credentials it
 * woke up with, proves setuid(0) cannot regain root, and proves a forked
 * child inherits the dropped identity. Raw syscalls, no libc, built like
 * sigtest; run it with mrun so fork/execve exist.
 */

static long id_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6) {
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

#define ID_SYS_write    1
#define ID_SYS_getpid   39
#define ID_SYS_fork     57
#define ID_SYS_execve   59
#define ID_SYS_exit     60
#define ID_SYS_wait4    61
#define ID_SYS_chmod    90
#define ID_SYS_chown    92
#define ID_SYS_getuid   102
#define ID_SYS_getgid   104
#define ID_SYS_setuid   105
#define ID_SYS_geteuid  107
#define ID_SYS_getegid  108
#define ID_SYS_setresuid 117

#define ID_TEST_ID 1000

static unsigned long id_strlen(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    return n;
}

static void id_write(const char *s) {
    id_syscall6(ID_SYS_write, 1, (long)s, (long)id_strlen(s), 0, 0, 0);
}

static void id_putnum(unsigned long v) {
    char b[24];
    int i = 24;
    if (v == 0) {
        id_write("0");
        return;
    }
    while (v && i > 0) {
        b[--i] = (char)('0' + (v % 10));
        v /= 10;
    }
    id_syscall6(ID_SYS_write, 1, (long)&b[i], (long)(24 - i), 0, 0, 0);
}

static void id_kv(const char *k, long v) {
    id_write(k);
    if (v < 0) {
        id_write("-");
        id_putnum((unsigned long)(-v));
    } else {
        id_putnum((unsigned long)v);
    }
    id_write(" ");
}

static void id_fail(const char *msg, long rc) {
    id_write("idtest: ");
    id_write(msg);
    id_kv("rc=", rc);
    id_write("\n");
    id_syscall6(ID_SYS_exit, 1, 0, 0, 0, 0, 0);
}

static void id_show(void) {
    long pid, st = 0, child;
    id_kv("idtest: uid=", id_syscall6(ID_SYS_getuid, 0, 0, 0, 0, 0, 0));
    id_kv("euid=", id_syscall6(ID_SYS_geteuid, 0, 0, 0, 0, 0, 0));
    id_kv("gid=", id_syscall6(ID_SYS_getgid, 0, 0, 0, 0, 0, 0));
    id_kv("egid=", id_syscall6(ID_SYS_getegid, 0, 0, 0, 0, 0, 0));
    id_write("\n");
    {
        long me = id_syscall6(ID_SYS_geteuid, 0, 0, 0, 0, 0, 0);
        id_kv("idtest: drop=",
              id_syscall6(ID_SYS_setresuid, me, me, me, 0, 0, 0));
    }
    id_kv("idtest: regain=", id_syscall6(ID_SYS_setuid, 0, 0, 0, 0, 0, 0));
    id_write("\n");
    pid = id_syscall6(ID_SYS_fork, 0, 0, 0, 0, 0, 0);
    if (pid == 0) {
        id_kv("idtest: child euid=", id_syscall6(ID_SYS_geteuid, 0, 0, 0, 0, 0, 0));
        id_write("\n");
        id_syscall6(ID_SYS_exit, 0, 0, 0, 0, 0, 0);
    }
    if (pid < 0) id_fail("fork", pid);
    child = id_syscall6(ID_SYS_wait4, pid, (long)&st, 0, 0, 0, 0);
    if (child != pid) id_fail("wait", child);
    id_write("idtest: ok\n");
    id_syscall6(ID_SYS_exit, 0, 0, 0, 0, 0, 0);
}

static const char *id_base(const char *p) {
    const char *b = p;
    while (*p) {
        if (*p == '/') b = p + 1;
        p++;
    }
    return b;
}

static void id_prep(const char *self) {
    long rc;
    const char *file = id_base(self);
    char *nargv[2];
    nargv[0] = (char *)self;
    nargv[1] = 0;
    rc = id_syscall6(ID_SYS_chown, (long)file, ID_TEST_ID, ID_TEST_ID, 0, 0, 0);
    if (rc != 0) id_fail("chown", rc);
    rc = id_syscall6(ID_SYS_chmod, (long)file, 06755, 0, 0, 0, 0);
    if (rc != 0) id_fail("chmod", rc);
    id_syscall6(ID_SYS_execve, (long)self, (long)nargv, 0, 0, 0, 0);
    id_fail("execve", -1);
}

void id_entry(long argc, char **argv) {
    (void)argc;
    if (!argv || !argv[0]) id_fail("no argv", -1);
    if (id_syscall6(ID_SYS_geteuid, 0, 0, 0, 0, 0, 0) == 0) id_prep(argv[0]);
    id_show();
}

__attribute__((naked)) void _start(void) {
    __asm__ volatile(
        "lea 8(%rsp), %rsi\n"
        "mov (%rsp), %rdi\n"
        "and $-16, %rsp\n"
        "call id_entry\n"
        "1: hlt\n"
        "jmp 1b\n");
}

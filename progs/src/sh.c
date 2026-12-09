/*
 * sh - a minimal ring-3 shell, the shell login hands the console to.
 *
 * One command per line: fork, execve the first word on the image, wait.
 * `exit` leaves the shell. It exists so an authenticated session has a
 * Unix shell to land in (docs/spec/users.md); the kernel shell stays the
 * root console. Raw syscalls, no libc, run with mrun.
 */

#include <stdint.h>

#include "minios_abi.h"

struct sh_note {
    uint32_t namesz;
    uint32_t descsz;
    uint32_t type;
    char     name[sizeof MINIOS_NOTE_NAME];
    uint32_t desc;
};

__attribute__((section(".note.minios.process"), used, aligned(4)))
static const struct sh_note sh_process_note = {
    sizeof MINIOS_NOTE_NAME, sizeof(uint32_t), MINIOS_NOTE_PROCESS, MINIOS_NOTE_NAME, 1u
};

static long sh_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6) {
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

#define SH_SYS_ioctl   16
#define SH_SYS_read    0
#define SH_SYS_write   1
#define SH_SYS_fork    57
#define SH_SYS_execve  59
#define SH_SYS_nanosleep 35
#define SH_SYS_exit    60
#define SH_SYS_wait4   61

#define SH_MAX_ARGS 16

static unsigned long sh_strlen(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    return n;
}

static void sh_write(const char *s) {
    sh_syscall6(SH_SYS_write, 1, (long)s, (long)sh_strlen(s), 0, 0, 0);
}

static int sh_streq(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

/* Canonical terminal mode: the kernel line discipline owns echo,
 * erase, kill and word erase (docs/spec/users.md). */
static void sh_line_mode(void) {
    unsigned char tio[36];
    unsigned v;
    if (sh_syscall6(SH_SYS_ioctl, 0, 0x5401 /* TCGETS */, (long)tio, 0, 0, 0) < 0) return;
    v = (unsigned)tio[12] | ((unsigned)tio[13] << 8) |
        ((unsigned)tio[14] << 16) | ((unsigned)tio[15] << 24);
    v |= 0x0001 | 0x0002 | 0x0008 | 0x0010 | 0x0020 | 0x0200; /* ISIG ICANON ECHO ECHOE ECHOK ECHOCTL */
    tio[12] = (unsigned char)v;
    tio[13] = (unsigned char)(v >> 8);
    tio[14] = (unsigned char)(v >> 16);
    tio[15] = (unsigned char)(v >> 24);
    sh_syscall6(SH_SYS_ioctl, 0, 0x5402 /* TCSETS */, (long)tio, 0, 0, 0);
}

static void sh_read_line(char *buf, unsigned cap) {
    unsigned n = 0;
    while (n + 1 < cap) {
        char c;
        long r;
        for (;;) {
            r = sh_syscall6(SH_SYS_read, 0, (long)&c, 1, 0, 0, 0);
            if (r > 0) break;
            if (r == 0) sh_syscall6(SH_SYS_exit, 0, 0, 0, 0, 0, 0);
            sh_syscall6(SH_SYS_nanosleep, 0, 0, 0, 0, 0, 0);
        }
        if (c == '\n') break;
        buf[n++] = c;
    }
    buf[n] = 0;
}

static int sh_tokenize(char *line, char **argv, int cap) {
    int n = 0;
    char *p = line;
    while (*p) {
        while (*p == ' ' || *p == '\t') p++;
        if (!*p) break;
        if (n + 1 >= cap) break;
        argv[n++] = p;
        while (*p && *p != ' ' && *p != '\t') p++;
        if (*p) *p++ = 0;
    }
    argv[n] = 0;
    return n;
}

void sh_entry(long argc, char **argv) {
    char line[256];
    char *args[SH_MAX_ARGS];
    (void)argc;
    (void)argv;
    sh_line_mode();
    for (;;) {
        int n;
        sh_write("$ ");
        sh_read_line(line, sizeof(line));
        n = sh_tokenize(line, args, SH_MAX_ARGS);
        if (n == 0) continue;
        if (sh_streq(args[0], "exit"))
            sh_syscall6(SH_SYS_exit, 0, 0, 0, 0, 0, 0);
        {
            long pid = sh_syscall6(SH_SYS_fork, 0, 0, 0, 0, 0, 0);
            if (pid == 0) {
                sh_syscall6(SH_SYS_execve, (long)args[0], (long)args, 0, 0, 0, 0);
                sh_write("sh: ");
                sh_write(args[0]);
                sh_write(": not found\n");
                sh_syscall6(SH_SYS_exit, 127, 0, 0, 0, 0, 0);
            }
            if (pid < 0) {
                sh_write("sh: fork failed\n");
                continue;
            }
            sh_syscall6(SH_SYS_wait4, pid, 0, 0, 0, 0, 0);
        }
    }
}


MINIOS_ENTRY(sh_entry)

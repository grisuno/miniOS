/*
 * getty - the console login prompt: read a user name and exec login.
 *
 * The serial console starts as root (docs/spec/users.md); getty is the
 * first step of handing it to an account. It never authenticates by
 * itself: the name travels to login as argv[1], and login owns the
 * password check, the group setup and the identity switch. Raw
 * syscalls, no libc, run with mrun.
 */

#include <stdint.h>

#include "minios_abi.h"

struct gt_note {
    uint32_t namesz;
    uint32_t descsz;
    uint32_t type;
    char     name[sizeof MINIOS_NOTE_NAME];
    uint32_t desc;
};

__attribute__((section(".note.minios.process"), used, aligned(4)))
static const struct gt_note gt_process_note = {
    sizeof MINIOS_NOTE_NAME, sizeof(uint32_t), MINIOS_NOTE_PROCESS, MINIOS_NOTE_NAME, 1u
};

static long gt_syscall6(long n, long a1, long a2, long a3, long a4, long a5, long a6) {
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

#define GT_SYS_ioctl   16
#define GT_SYS_read    0
#define GT_SYS_write   1
#define GT_SYS_execve  59
#define GT_SYS_nanosleep 35
#define GT_SYS_exit    60

static unsigned long gt_strlen(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    return n;
}

static void gt_write(const char *s) {
    gt_syscall6(GT_SYS_write, 1, (long)s, (long)gt_strlen(s), 0, 0, 0);
}

/* Canonical terminal mode: the kernel line discipline owns echo,
 * erase, kill and word erase (docs/spec/users.md). */
static void gt_line_mode(void) {
    unsigned char tio[36];
    unsigned v;
    if (gt_syscall6(GT_SYS_ioctl, 0, 0x5401 /* TCGETS */, (long)tio, 0, 0, 0) < 0) return;
    v = (unsigned)tio[12] | ((unsigned)tio[13] << 8) |
        ((unsigned)tio[14] << 16) | ((unsigned)tio[15] << 24);
    v |= 0x0001 | 0x0002 | 0x0008 | 0x0010 | 0x0020 | 0x0200; /* ISIG ICANON ECHO ECHOE ECHOK ECHOCTL */
    tio[12] = (unsigned char)v;
    tio[13] = (unsigned char)(v >> 8);
    tio[14] = (unsigned char)(v >> 16);
    tio[15] = (unsigned char)(v >> 24);
    gt_syscall6(GT_SYS_ioctl, 0, 0x5402 /* TCSETS */, (long)tio, 0, 0, 0);
}

static void gt_read_line(char *buf, unsigned cap) {
    unsigned n = 0;
    while (n + 1 < cap) {
        char c;
        long r;
        for (;;) {
            r = gt_syscall6(GT_SYS_read, 0, (long)&c, 1, 0, 0, 0);
            if (r > 0) break;
            if (r == 0) { buf[n] = 0; return; }
            gt_syscall6(GT_SYS_nanosleep, 0, 0, 0, 0, 0, 0);
        }
        if (c == '\n') break;
        buf[n++] = c;
    }
    buf[n] = 0;
}

void gt_entry(long argc, char **argv) {
    char user[64];
    char *nargv[3];
    (void)argc;
    (void)argv;
    gt_line_mode();
    gt_write("MiniOS login\nlogin: ");
    gt_read_line(user, sizeof(user));
    if (!user[0]) gt_syscall6(GT_SYS_exit, 0, 0, 0, 0, 0, 0);
    nargv[0] = "login";
    nargv[1] = user;
    nargv[2] = 0;
    gt_syscall6(GT_SYS_execve, (long)nargv[0], (long)nargv, 0, 0, 0, 0);
    gt_write("getty: exec login failed\n");
    gt_syscall6(GT_SYS_exit, 1, 0, 0, 0, 0, 0);
}

MINIOS_ENTRY(gt_entry)

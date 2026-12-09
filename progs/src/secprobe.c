#include "../minios_abi.h"

#define SP_SYS_read    0
#define SP_SYS_write   1
#define SP_SYS_open    2
#define SP_SYS_close   3
#define SP_SYS_fstat   5
#define SP_SYS_exit    60

static long sp_syscall6(long n, long a, long b, long c, long d, long e, long f) {
    register long r10 __asm__("r10") = d;
    register long r8  __asm__("r8")  = e;
    register long r9  __asm__("r9")  = f;
    long ret;
    __asm__ volatile("syscall"
                     : "=a"(ret)
                     : "a"(n), "D"(a), "S"(b), "d"(c), "r"(r10), "r"(r8), "r"(r9)
                     : "rcx", "r11", "memory");
    return ret;
}

static void sp_write(const char *s) {
    unsigned n = 0;
    while (s[n]) n++;
    sp_syscall6(SP_SYS_write, 1, (long)s, n, 0, 0, 0);
}

static void sp_num(long v) {
    char buf[24];
    int i = 23;
    unsigned long u = v < 0 ? (unsigned long)(-v) : (unsigned long)v;
    buf[i] = 0;
    do { buf[--i] = (char)('0' + u % 10); u /= 10; } while (u && i > 0);
    if (v < 0) buf[--i] = '-';
    sp_write(&buf[i]);
}

struct sp_note {
    unsigned int namesz;
    unsigned int descsz;
    unsigned int type;
    char     name[sizeof MINIOS_NOTE_NAME];
    unsigned int desc;
};

__attribute__((section(".note.minios.process"), used, aligned(4)))
static const struct sp_note sp_process_note = {
    sizeof MINIOS_NOTE_NAME, sizeof(unsigned int), MINIOS_NOTE_PROCESS, MINIOS_NOTE_NAME, 1u
};

void sp_entry(long argc, long argv) {
    (void)argc; (void)argv;
    unsigned long st[18];
    long fd = sp_syscall6(SP_SYS_open, (long)"etc/shadow", 0, 0, 0, 0, 0);
    sp_write("secprobe: open = ");
    sp_num(fd);
    if (fd >= 0) {
        sp_syscall6(SP_SYS_fstat, fd, (long)st, 0, 0, 0, 0);
        sp_write(" mode = ");
        sp_num((long)(((unsigned int *)st)[6] & 07777));
        sp_write(" uid = ");
        sp_num((long)((unsigned int *)st)[7]);
        sp_write(" size = ");
        sp_num((long)st[6]);
    }
    sp_write("\n");
    sp_syscall6(SP_SYS_exit, 0, 0, 0, 0, 0, 0);
}

MINIOS_ENTRY(sp_entry)

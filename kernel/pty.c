/** Docstring: kernel/pty.c -- pseudo-terminal pairs (/dev/ptmx, /dev/pts/N).
 *
 * The slave end reuses the console line discipline (tty.h) unchanged: canon
 * editing, ISIG characters and the termios round-trip are the same code the
 * console runs, so a program that behaves on the console behaves on a pty.
 * The master end is a byte channel with no discipline of its own; bytes it
 * writes enter the slave's input, and the slave's output (program writes
 * plus echo) queues in a pipe ring the master drains. The pair table is
 * heap-owned and allocated once at boot; each pair locks its ring and
 * discipline together so an SMP reader and writer never tear a line.
 */
#include "kernel.h"
#include "sched.h"
#include "pty.h"
#include "tty.h"
#include "pipe.h"

/** Docstring: One pair: the slave discipline, the output ring the master
 * reads, openness of each end and the foreground group ISIG signals go to.
 */
typedef struct pty_pair {
    int in_use;
    int master_open;
    int slave_open;
    unsigned short rows;
    unsigned short cols;
    int fg_pgrp;
    spinlock_t lock;
    tty_t tty;
    unsigned char outbuf[PTY_CAP];
    pipe_ring_t out;
} pty_pair_t;

/** Docstring: Pair table, heap-owned so .bss stays flat; null when the
 * allocation failed and every entry point fails closed. */
static pty_pair_t *ptys;

/** Docstring: The pair behind a pty handle, or null for any other file. */
static pty_pair_t *pty_pair_of(const struct kfile *f)
{
    if (f == 0 || !f->is_pty || f->pty_idx < 0 || f->pty_idx >= PTY_PAIRS ||
        ptys == 0)
        return 0;
    if (!ptys[f->pty_idx].in_use)
        return 0;
    return &ptys[f->pty_idx];
}

/* Echo sink: the tty discipline calls putc with the pair lock already held
 * by the feeder, so this thunk writes the ring directly and never retakes
 * the lock. One thunk per table slot because the callback carries no
 * context pointer (the console installs its own single sink the same way). */
static void pty_putc_idx(int idx, int c)
{
    unsigned char ch = (unsigned char)c;
    pipe_ring_write(&ptys[idx].out, &ch, 1u);
}
static void pty_putc0(int c) { pty_putc_idx(0, c); }
static void pty_putc1(int c) { pty_putc_idx(1, c); }
static void pty_putc2(int c) { pty_putc_idx(2, c); }
static void pty_putc3(int c) { pty_putc_idx(3, c); }
static void (*const pty_putcs[PTY_PAIRS])(int) = {
    pty_putc0, pty_putc1, pty_putc2, pty_putc3
};

/** Docstring: ISIG hook of a pty slave: the signal character goes to the
 * slave's foreground group, never to the reader's queue. */
static void pty_sig_pgrp(int pgid, int sig)
{
    if (pgid > 0)
        signal_send_pgrp(pgid, sig);
}

void pty_init(void)
{
    if (ptys != 0)
        return;
    ptys = (pty_pair_t *)kmalloc(PTY_PAIRS * sizeof(*ptys));
    if (ptys == 0) {
        kprintf("pty: no pair table (out of memory)\n");
        return;
    }
    kmemset(ptys, 0, PTY_PAIRS * sizeof(*ptys));
}

/** Docstring: One new KFILE for an end of pair p, or null on OOM. */
static KFILE *pty_kfile(pty_pair_t *p, int master)
{
    KFILE *f = (KFILE *)kmalloc(sizeof(KFILE));
    if (f == 0)
        return 0;
    kmemset(f, 0, sizeof(*f));
    f->minifs_ino = -1;
    f->is_pty = 1;
    f->pty_idx = (int)(p - ptys);
    f->pty_master = master;
    f->mode = 2;
    f->ref = 1;
    return f;
}

/** Docstring: Parse "/dev/pts/<d>" into its index; -1 when the name is not
 * exactly the prefix plus one decimal digit. */
static int pty_slave_index(const char *path)
{
    unsigned plen = (unsigned)kstrlen(PTY_PATH_SLAVE);
    if (path == 0 || kstrncmp(path, PTY_PATH_SLAVE, plen) != 0)
        return -1;
    if (path[plen] < '0' || path[plen] > '0' + PTY_INDEX_MAX || path[plen + 1] != 0)
        return -1;
    return path[plen] - '0';
}

int pty_kfopen(const char *path, struct kfile **out)
{
    KFILE *f;
    pty_pair_t *p;
    int i, idx;
    if (out == 0)
        return 0;
    *out = 0;
    if (path == 0)
        return 0;
    if (kstrcmp(path, PTY_PATH_MASTER) == 0) {
        if (ptys == 0) { kerrno = ENOMEM; return 1; }
        for (i = 0; i < PTY_PAIRS; i++)
            if (!ptys[i].in_use) break;
        if (i == PTY_PAIRS) { kerrno = EMFILE; return 1; }
        p = &ptys[i];
        /* kmemset zeroes the spinlock to its unlocked initial state. */
        kmemset(p, 0, sizeof(*p));
        p->rows = PTY_DEF_ROWS;
        p->cols = PTY_DEF_COLS;
        tty_init(&p->tty, pty_putcs[i]);
        p->tty.sig_pgrp = pty_sig_pgrp;
        pipe_ring_init(&p->out, p->outbuf, PTY_CAP);
        p->master_open = 1;
        p->in_use = 1;
        f = pty_kfile(p, 1);
        if (f == 0) {
            p->in_use = 0;
            kerrno = ENOMEM;
            return 1;
        }
        *out = f;
        return 1;
    }
    idx = pty_slave_index(path);
    if (idx < 0)
        return 0;
    if (ptys == 0 || !ptys[idx].in_use || !ptys[idx].master_open) {
        kerrno = ENOENT;
        return 1;
    }
    p = &ptys[idx];
    if (p->slave_open) {
        kerrno = EBUSY;
        return 1;
    }
    f = pty_kfile(p, 0);
    if (f == 0) {
        kerrno = ENOMEM;
        return 1;
    }
    p->slave_open = 1;
    *out = f;
    return 1;
}

int pty_is_pty(const struct kfile *f)
{
    return pty_pair_of(f) != 0;
}

int pty_is_master(const struct kfile *f)
{
    return pty_pair_of(f) != 0 && f->pty_master;
}

unsigned long pty_read(struct kfile *f, void *buf, unsigned long n)
{
    pty_pair_t *p = pty_pair_of(f);
    char *b = (char *)buf;
    if (p == 0 || n == 0)
        return 0;
    if (f->pty_master) {
        unsigned long i = 0;
        for (;;) {
            unsigned got;
            spin_lock(&p->lock);
            got = (unsigned)pipe_ring_read(&p->out, (unsigned char *)b + i,
                                           (unsigned)(n - i));
            spin_unlock(&p->lock);
            if (got != (unsigned)PIPE_EMPTY && got != 0u) {
                i += got;
                break;
            }
            if (!p->slave_open && p->out.count == 0)
                break;
            if (f->nonblock) {
                kerrno = EAGAIN;
                break;
            }
            yield();
        }
        return i;
    }
    {
        unsigned long i = 0;
        for (;;) {
            unsigned got;
            spin_lock(&p->lock);
            got = tty_take(&p->tty, b + i, (unsigned)(n - i));
            spin_unlock(&p->lock);
            i += got;
            if (i > 0)
                break;
            if (tty_eof(&p->tty) || !p->master_open)
                break;
            if (f->nonblock) {
                kerrno = EAGAIN;
                break;
            }
            yield();
        }
        return i;
    }
}

unsigned long pty_write(struct kfile *f, const void *buf, unsigned long n)
{
    pty_pair_t *p = pty_pair_of(f);
    const unsigned char *b = (const unsigned char *)buf;
    if (p == 0 || n == 0)
        return 0;
    if (f->pty_master) {
        unsigned long i;
        if (!p->slave_open) {
            kerrno = EPIPE;
            return 0;
        }
        for (i = 0; i < n; i++) {
            spin_lock(&p->lock);
            tty_feed(&p->tty, b[i]);
            spin_unlock(&p->lock);
        }
        return n;
    }
    {
        unsigned long wrote = 0;
        while (wrote < n) {
            unsigned got;
            spin_lock(&p->lock);
            if (!p->master_open) {
                spin_unlock(&p->lock);
                kerrno = EPIPE;
                return wrote;
            }
            got = (unsigned)pipe_ring_write(&p->out, b + wrote,
                                            (unsigned)(n - wrote));
            spin_unlock(&p->lock);
            wrote += got;
            if (wrote >= n)
                break;
            if (f->nonblock) {
                kerrno = EAGAIN;
                break;
            }
            yield();
        }
        return wrote;
    }
}

int pty_poll(struct kfile *f)
{
    pty_pair_t *p = pty_pair_of(f);
    int rev = 0;
    if (p == 0)
        return 0;
    spin_lock(&p->lock);
    if (f->pty_master) {
        if (p->out.count > 0 || !p->slave_open)
            rev |= 0x001;
        rev |= 0x004;
    } else {
        if (tty_ready(&p->tty) || tty_eof(&p->tty) || !p->master_open)
            rev |= 0x001;
        if (p->master_open && pipe_ring_space(&p->out) > 0)
            rev |= 0x004;
        if (!p->master_open)
            rev |= 0x010;
    }
    spin_unlock(&p->lock);
    return rev;
}

int pty_readable(const struct kfile *f)
{
    pty_pair_t *p = pty_pair_of(f);
    int n = 0;
    if (p == 0)
        return 0;
    spin_lock(&p->lock);
    n = f->pty_master ? (int)p->out.count : (int)tty_ready(&p->tty);
    spin_unlock(&p->lock);
    return n;
}

int pty_at_eof(const struct kfile *f)
{
    pty_pair_t *p = pty_pair_of(f);
    int eof = 1;
    if (p == 0)
        return 1;
    spin_lock(&p->lock);
    if (f->pty_master)
        eof = !p->slave_open && p->out.count == 0;
    else
        eof = tty_eof(&p->tty) || !p->master_open;
    spin_unlock(&p->lock);
    return eof;
}

/* glibc's tcgetattr/tcsetattr speak the termios2 variants first
 * (TCGETS2 and friends); the console path answers them too. The extra
 * bytes over the classic block (speeds, padding) are zeroed on get and
 * ignored on set. */
#define PTY_TCGETS   0x5401UL
#define PTY_TCSETS   0x5402UL
#define PTY_TCSETSW  0x5403UL
#define PTY_TCSETSF  0x5404UL
#define PTY_TCGETS2  0x802C542AUL
#define PTY_TCSETS2  0x402C542BUL
#define PTY_TCSETSW2 0x402C542CUL
#define PTY_TCSETSF2 0x402C542DUL
#define PTY_TERMIOS2_LEN 44

long pty_ioctl(struct kfile *f, unsigned long req, unsigned long arg)
{
    pty_pair_t *p = pty_pair_of(f);
    if (p == 0)
        return -25;
    if (req == PTY_TCGETS || req == PTY_TCGETS2) {
        if (!user_range_ok(arg, TTY_ATTRS_LEN))
            return -14;
        if (req == PTY_TCGETS2) {
            if (!user_range_ok(arg, PTY_TERMIOS2_LEN))
                return -14;
            kmemset((void *)arg, 0, PTY_TERMIOS2_LEN);
        }
        spin_lock(&p->lock);
        tty_get_attrs(&p->tty, (unsigned char *)arg);
        spin_unlock(&p->lock);
        return 0;
    }
    if (req == PTY_TCSETS || req == PTY_TCSETSW || req == PTY_TCSETSF ||
        req == PTY_TCSETS2 || req == PTY_TCSETSW2 || req == PTY_TCSETSF2) {
        if (!user_range_ok(arg, TTY_ATTRS_LEN))
            return -14;
        spin_lock(&p->lock);
        tty_set_attrs(&p->tty, (const unsigned char *)arg);
        if (req == PTY_TCSETSF || req == PTY_TCSETSF2)
            tty_reset_input(&p->tty);
        spin_unlock(&p->lock);
        return 0;
    }
    if (req == 0x5413UL) {
        unsigned short *ws = (unsigned short *)arg;
        if (!user_range_ok(arg, 8))
            return -14;
        ws[0] = p->rows;
        ws[1] = p->cols;
        ws[2] = 0;
        ws[3] = 0;
        return 0;
    }
    if (req == 0x5414UL) {
        const unsigned short *ws = (const unsigned short *)arg;
        if (!user_range_ok(arg, 8))
            return -14;
        p->rows = ws[0];
        p->cols = ws[1];
        return 0;
    }
    if (req == 0x540FUL || req == 0x5410UL) {
        if (!user_range_ok(arg, sizeof(int)))
            return -14;
        if (req == 0x540FUL)
            *(int *)arg = p->fg_pgrp;
        else
            p->fg_pgrp = *(const int *)arg;
        return 0;
    }
    if (req == 0x80045430UL && f->pty_master) {
        if (!user_range_ok(arg, sizeof(int)))
            return -14;
        *(int *)arg = f->pty_idx;
        return 0;
    }
    if (req == 0x40045431UL && f->pty_master) {
        if (!user_range_ok(arg, sizeof(int)))
            return -14;
        return 0;
    }
    return -25;
}

void pty_release(struct kfile *f)
{
    pty_pair_t *p = pty_pair_of(f);
    if (p == 0)
        return;
    spin_lock(&p->lock);
    if (f->pty_master) {
        p->master_open = 0;
        pipe_ring_close_reader(&p->out);
        p->tty.eof = 1;
    } else {
        p->slave_open = 0;
        pipe_ring_close_writer(&p->out);
    }
    if (!p->master_open && !p->slave_open)
        p->in_use = 0;
    spin_unlock(&p->lock);
}

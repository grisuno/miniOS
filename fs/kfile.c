#include "kernel.h"
#include "minifs.h"
#include "perm.h"
#include "pty.h"
#include "procfs.h"
#include "sched.h"

/* ================================================================
 *  KFILE — Buffered file I/O over ramdisk and MiniFS
 * ================================================================ */

static KFILE  console_in  = { .is_console = 1, .minifs_ino = -1 };
static KFILE  console_out = { .is_console = 1, .minifs_ino = -1 };
static KFILE  console_err = { .is_console = 1, .minifs_ino = -1 };
KFILE *kstdin  = &console_in;
KFILE *kstdout = &console_out;
KFILE *kstderr = &console_err;

KFILE *kfile_stdin(void)  { return kstdin; }
KFILE *kfile_stdout(void) { return kstdout; }
KFILE *kfile_stderr(void) { return kstderr; }

/** Docstring: The "errno" cell toolchain programs name extern. Written
 * on KFILE failures only, with the POSIX code for the cause; the
 * kernel itself never reads it. */
int kerrno = 0;

/* A KFILE field is a kernel pointer, so it always lives in the canonical
 * low half. A value outside it is the signature of heap corruption (a
 * wild write landed on a live or freed KFILE) or a freed-and-reused slot
 * still referenced by a stale fd. Dereferencing it faults with a #GP and
 * halts the machine with no recovery (the DOOM ABI-drift black screen),
 * so every public KFILE entry point refuses it loudly instead. */
static int kfile_bad_ptr(const void *p) {
    return p && (unsigned long)p >= 0x0000800000000000UL;
}
static int kfile_corrupt(const KFILE *f) {
    return kfile_bad_ptr((const void *)f->rf) || kfile_bad_ptr((const void *)f->vfs) ||
        (f->is_pipe && (kfile_bad_ptr((const void *)f->pring) ||
                         kfile_bad_ptr((const void *)f->pring_ref)));
}

/* A write lands on the ramdisk only when the parent directory entry
 * lives THERE (some ramdisk name carries that prefix). fs_dir_exists is
 * true when the directory lives on either filesystem, which misroutes
 * the second and later files under a MiniFS-only directory (e.g.
 * saves/): the first file falls through to MiniFS and creates the
 * directory there, and every later file then sees "parent exists" and
 * is captured by the volatile ramdisk, vanishing on reboot. */
static int ramdisk_dir_exists(const char *dir) {
    int i, n = ramdisk_count();
    unsigned long dl = kstrlen(dir);
    for (i = 0; i < n; i++)
        if (kstrncmp(ramdisk_file_name(i), dir, dl) == 0) return 1;
    return 0;
}

/* Big filesystem lock: every kf* body below (except the console
 * paths, which block in the console reader and must never hold a
 * spinlock) runs atomically against every other file user, ring-3 or
 * ring-0. MiniFS keeps all of its mutable state (bitmaps, inode
 * table, journal, directory blocks) in unlocked statics, so two
 * processes doing file IO at once tore each other's metadata: wrong
 * block lists, wrong sizes, wrong bytes. The lock is a leaf (never
 * nested, never held across yields) and only ever spans one call, so
 * ticks coalesce instead of deadlocking; heavy IO may delay a tick,
 * which is the documented cost of correctness here. */
spinlock_t fs_lock = SPINLOCK_INIT;

static inline void fs_take(irqflags_t *flags) {
    spin_lock_irqsave(&fs_lock, flags);
}

static inline void fs_drop(irqflags_t flags) {
    spin_unlock_irqrestore(&fs_lock, flags);
}

/** Docstring: Create a connected pipe pair sharing one ring. The read
 * end drains, the write end appends; the ring (and its refcount) dies
 * with the last closed end. Fail-closed: any allocation failure frees
 * what was taken and returns -1 with both outs zeroed. */
int kpipe_pair(KFILE **rend_out, KFILE **wend_out) {
    KFILE *r = 0, *w = 0;
    pipe_ring_t *ring = 0;
    unsigned char *buf = 0;
    int *ref = 0;
    if (!rend_out || !wend_out) return -1;
    *rend_out = 0;
    *wend_out = 0;
    buf = kmalloc(PIPE_CAP_DEFAULT);
    ring = (pipe_ring_t *)kmalloc(sizeof(pipe_ring_t));
    ref = (int *)kmalloc(sizeof(int));
    r = kmalloc(sizeof(KFILE));
    w = kmalloc(sizeof(KFILE));
    if (!buf || !ring || !ref || !r || !w) {
        if (buf) kfree(buf);
        if (ring) kfree(ring);
        if (ref) kfree(ref);
        if (r) kfree(r);
        if (w) kfree(w);
        return -1;
    }
    if (pipe_ring_init(ring, buf, PIPE_CAP_DEFAULT) != 0) {
        kfree(buf); kfree(ring); kfree(ref); kfree(r); kfree(w);
        return -1;
    }
    *ref = 2;
    kmemset(r, 0, sizeof(KFILE));
    kmemset(w, 0, sizeof(KFILE));
    r->is_pipe = 1; r->pipe_write = 0; r->pring = ring; r->pring_ref = ref; r->ref = 1;
    w->is_pipe = 1; w->pipe_write = 1; w->pring = ring; w->pring_ref = ref; w->ref = 1;
    r->minifs_ino = -1;
    w->minifs_ino = -1;
    *rend_out = r;
    *wend_out = w;
    return 0;
}

/** Docstring: True when a pipe read end is empty with the writer still
 * open (retry later, EAGAIN-style), false on EOF, on the write end, or
 * on any non-pipe file. Lets the syscall layer tell "empty" from EOF,
 * which kfread alone reports as 0 items in both cases. */
int kpipe_empty_wopen(KFILE *f) {
    irqflags_t flags;
    int r = 0;
    if (!f || !f->is_pipe || f->pipe_write || !f->pring) return 0;
    fs_take(&flags);
    r = (f->pring->count == 0u && f->pring->wopen) ? 1 : 0;
    fs_drop(flags);
    return r;
}

/** Docstring: Snapshot a pipe's ring under fs_lock (see kernel.h). */
int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen) {
    irqflags_t flags;
    if (!f || !f->is_pipe || !f->pring) return -1;
    fs_take(&flags);
    if (avail) *avail = pipe_ring_avail(f->pring);
    if (space) {
        unsigned sp = pipe_ring_space(f->pring);
        if (sp == 0u && f->pring->cap < PIPE_CAP_MAX) sp = PIPE_CAP_MAX - f->pring->cap;
        *space = sp;
    }
    if (wopen) *wopen = f->pring->wopen;
    if (ropen) *ropen = pipe_ring_ropen(f->pring);
    fs_drop(flags);
    return 0;
}

/** Docstring: New eventfd description with counter initval. NULL on OOM
 * or an initial value past KEVENT_MAX. */
KFILE *kevent_create(unsigned long long initval, int semaphore) {
    KFILE *f;
    if (initval > KEVENT_MAX) return 0;
    f = kmalloc(sizeof(KFILE));
    if (!f) return 0;
    kmemset(f, 0, sizeof(KFILE));
    f->is_eventfd = 1;
    f->efd_semaphore = semaphore ? 1 : 0;
    f->efd_count = initval;
    f->minifs_ino = -1;
    f->ref = 1;
    return f;
}

/** Docstring: Take the counter (or 1 in semaphore mode). -EAGAIN at 0. */
long kevent_read(KFILE *f, unsigned long long *out) {
    irqflags_t flags;
    long rc = -11;
    if (!f || !f->is_eventfd || !out) return -22;
    fs_take(&flags);
    if (f->efd_count != 0ULL) {
        if (f->efd_semaphore) {
            *out = 1ULL;
            f->efd_count--;
        } else {
            *out = f->efd_count;
            f->efd_count = 0ULL;
        }
        rc = 0;
    }
    fs_drop(flags);
    if (rc == 0) io_event_post();
    return rc;
}

/** Docstring: Add v to the counter. -EINVAL for all-ones, -EAGAIN when the
 * sum would pass KEVENT_MAX (the caller blocks or reports it). */
long kevent_write(KFILE *f, unsigned long long v) {
    irqflags_t flags;
    long rc = -11;
    if (!f || !f->is_eventfd) return -22;
    if (v == ~0ULL) return -22;
    fs_take(&flags);
    if (v <= KEVENT_MAX - f->efd_count) {
        f->efd_count += v;
        rc = 0;
    }
    fs_drop(flags);
    if (rc == 0) io_event_post();
    return rc;
}

/** Docstring: 1 when a read would not block. */
int kevent_readable(KFILE *f) {
    return f && f->is_eventfd && f->efd_count != 0ULL;
}

/** Docstring: 1 when a write of 1 would not block. */
int kevent_writable(KFILE *f) {
    return f && f->is_eventfd && f->efd_count < KEVENT_MAX;
}

/** Docstring: True when f is the write end of a pipe. */
int kpipe_is_write_end(KFILE *f) {
    return f && f->is_pipe && f->pipe_write;
}

/** Docstring: Grow a pipe ring buffer, linearizing wrapped bytes first.
 * Returns 0 on success, -1 past PIPE_CAP_MAX or on OOM. The ring keeps
 * its readable bytes in order; only the capacity changes. */
static int kpipe_grow(pipe_ring_t *ring) {
    unsigned newcap;
    unsigned char *nbuf;
    unsigned i;
    if (!ring || !ring->buf) return -1;
    if (ring->cap >= PIPE_CAP_MAX) return -1;
    newcap = ring->cap * 2u;
    if (newcap > PIPE_CAP_MAX) newcap = PIPE_CAP_MAX;
    nbuf = kmalloc(newcap);
    if (!nbuf) return -1;
    for (i = 0u; i < ring->count; i++) {
        nbuf[i] = ring->buf[ring->head];
        ring->head++;
        if (ring->head >= ring->cap) ring->head = 0u;
    }
    kfree(ring->buf);
    ring->buf = nbuf;
    ring->cap = newcap;
    ring->head = 0u;
    ring->tail = ring->count;
    return 0;
}

/* Directory open for getdents64 (kernel/syscalls.c 217): kfopen refuses
 * directories, so open(2) on one lands here. The handle stores the
 * resolved path (with the trailing slash the listing walks) and the
 * next-entry index; everything else is enumerated on demand. */
KFILE *kfopen_dir(const char *resolved) {
    KFILE *f;
    unsigned len;
    if (!resolved) { kerrno = ENOENT; return 0; }
    len = (unsigned)kstrlen(resolved);
    if (len == 0 || len + 2 > RAMDISK_FNAME_LEN) { kerrno = ENAMETOOLONG; return 0; }
    if (!fs_is_dir(resolved)) { kerrno = ENOTDIR; return 0; }
    f = kmalloc(sizeof(KFILE));
    if (!f) { kerrno = ENOMEM; return 0; }
    kmemset(f, 0, sizeof(KFILE));
    f->minifs_ino = -1;
    f->is_dir = 1;
    f->ref = 1;
    kmemcpy(f->dir_path, resolved, len + 1);
    if (f->dir_path[len - 1] != '/') {
        f->dir_path[len] = '/';
        f->dir_path[len + 1] = 0;
    }
    return f;
}

KFILE *kfopen(const char *path, const char *mode) {
    char resolved[RAMDISK_FNAME_LEN];
    int want_write;
    irqflags_t flags;
    KFILE *f = 0;
    if (!path || !mode || !mode[0]) { kerrno = EINVAL; return 0; }
    if (pty_kfopen(path, &f))
        return f;
    if (procfs_kfopen(path, mode[0] == 'r', &f))
        return f;
    if (kstrlen(path) >= RAMDISK_FNAME_LEN) { kerrno = ENAMETOOLONG; return 0; }
    if (!fs_resolve(path, resolved, sizeof(resolved))) { kerrno = ENOENT; return 0; }
    if (fs_is_dir(resolved)) { kerrno = EISDIR; return 0; }
    f = kmalloc(sizeof(KFILE));
    if (!f) { kerrno = ENOMEM; return 0; }
    kmemset(f, 0, sizeof(KFILE));
    f->minifs_ino = -1;
    want_write = (mode[0] == 'w' || mode[0] == 'a');

    fs_take(&flags);
    f->rf = ramdisk_open(resolved);
    if (!f->rf && want_write) {
        const char *slash = resolved + kstrlen(resolved);
        while (slash > resolved && slash[-1] != '/') slash--;
        int parent_ok = 1;
        if (slash != resolved && slash[-1] == '/') {
            char parent[RAMDISK_FNAME_LEN];
            unsigned plen = (unsigned)(slash - resolved);
            if (plen >= sizeof(parent)) plen = sizeof(parent) - 1;
            kmemcpy(parent, resolved, plen);
            /* plen already includes the trailing '/', so NUL-terminate
             * here: appending another '/' ("src//") would never match a
             * ramdisk prefix and silently reroute every pathed write. */
            parent[plen] = 0;
            if (!ramdisk_dir_exists(parent)) parent_ok = 0;
        }
        if (parent_ok) {
            f->rf = ramdisk_create(resolved, 0);
            if (!f->rf) { kfree(f); fs_drop(flags); kerrno = ENOSPC; return 0; }
        }
    }
    if (!f->rf && minifs_is_mounted()) {
        int ino = minifs_resolve_path(resolved);
        if (ino < 0 && kstrchr(resolved, '/')) {
            const char *base = resolved;
            const char *p;
            for (p = resolved; *p; p++)
                if (*p == '/') base = p + 1;
            ino = minifs_resolve_path(base);
        }
        if (want_write && ino < 0) {
            if (minifs_mkdir_p(resolved) == 0)
                ino = minifs_create(resolved, 0644);
        }
        if (ino >= 0) {
            MiniFSInode st;
            /* The open path every ring-3 process takes: enforce the
             * inode's permission bits against the caller's filesystem
             * ids before handing out a handle (the VFS mount path does
             * the same; this path bypasses it). */
            if (minifs_access_ino(ino, want_write ? PERM_W : PERM_R) < 0) {
                kfree(f); fs_drop(flags); kerrno = EACCES; return 0;
            }
            if (minifs_stat(ino, &st) >= 0) {
                f->minifs_ino = ino;
                f->minifs_size = st.size;
                if (want_write && mode[0] == 'w' && st.size > 0)
                    minifs_truncate(ino, 0);
            }
        }
    }
    if (!f->rf && f->minifs_ino < 0) { kfree(f); fs_drop(flags); kerrno = ENOENT; return 0; }
    f->mode = (mode[0] == 'w') ? 1 : ((mode[0] == 'a') ? 2 : 0);
    f->pos = 0;
    if (f->mode == 2) {
        if (f->rf) f->pos = f->rf->size;
        else if (f->minifs_ino >= 0) f->pos = f->minifs_size;
    }
    if (f->mode != 0 && (f->rf || f->minifs_ino >= 0)) {
        if (f->mode == 1 && f->rf && f->rf->size && !ramdisk_resize(f->rf, 0)) { kfree(f); fs_drop(flags); kerrno = EIO; return 0; }
        f->wbuf = kmalloc(4096);
        f->wcap = 4096;
        f->wsize = 0;
        f->wbase = f->pos;
        if (!f->wbuf) { kfree(f); fs_drop(flags); kerrno = ENOMEM; return 0; }
    }
    f->ref = 1;
    fs_drop(flags);
    return f;
}

/* True when `dst` can live on the ramdisk: no directory part, or its
 * parent prefix exists THERE (not merely on MiniFS, the kfopen rule). */
static int fs_rename_on_ramdisk(const char *dst) {
    const char *slash = dst + kstrlen(dst);
    while (slash > dst && slash[-1] != '/') slash--;
    if (slash == dst) return 1;
    {
        char parent[RAMDISK_FNAME_LEN];
        unsigned plen = (unsigned)(slash - dst);
        if (plen >= sizeof(parent)) return 0;
        kmemcpy(parent, dst, plen);
        parent[plen] = 0;
        return ramdisk_dir_exists(parent);
    }
}

/* True when `dst` can live on MiniFS: no directory part (root), or its
 * parent resolves there. */
static int fs_rename_on_minifs(const char *dst) {
    const char *slash = dst + kstrlen(dst);
    while (slash > dst && slash[-1] != '/') slash--;
    if (slash == dst) return 1;
    {
        char parent[RAMDISK_FNAME_LEN];
        unsigned plen = (unsigned)(slash - dst - 1);
        if (plen >= sizeof(parent)) return 0;
        kmemcpy(parent, dst, plen);
        parent[plen] = 0;
        return minifs_resolve_path(parent) >= 0;
    }
}

/** Docstring: Rename one entry within its own filesystem. Both paths are
 * already fs_resolve'd (RAMDISK_FNAME_LEN, never truncated). A missing
 * src is -2; a directory renamed into its own subtree is -22. Destination
 * replacement follows Linux: a regular file is replaced by a file, and an
 * empty directory by a directory (-20/-21 for a kind mismatch, -39 for a
 * non-empty directory). A ramdisk dst, or a MiniFS dst whose parent lives
 * only on the other filesystem, refuses with -17/-18: replacing the
 * embedded boot image or moving across filesystems would either shadow a
 * MiniFS directory with a volatile ramdisk entry (the kfopen misroute
 * class) or need a copy+delete the caller must ask for explicitly. Owns
 * fs_lock for the whole decision, so src and dst cannot change under it. */
int fs_rename(const char *oldr, const char *newr) {
    irqflags_t flags;
    int r;
    if (!oldr || !newr) return -2;
    if (kstrcmp(oldr, newr) == 0) return 0;
    fs_take(&flags);
    if (ramdisk_open(oldr)) {
        if (ramdisk_open(newr) ||
            (minifs_is_mounted() && minifs_resolve_path(newr) >= 0)) {
            fs_drop(flags);
            return -17;
        }
        if (!fs_rename_on_ramdisk(newr)) {
            fs_drop(flags);
            return -18;
        }
        r = ramdisk_rename(oldr, newr);
        fs_drop(flags);
        return r;
    }
    if (minifs_is_mounted() && minifs_resolve_path(oldr) >= 0) {
        if (fs_is_dir(oldr)) {
            unsigned ol = (unsigned)kstrlen(oldr);
            if (kstrncmp(newr, oldr, ol) == 0 && newr[ol] == '/') {
                fs_drop(flags);
                return -22;
            }
        }
        if (ramdisk_open(newr) ||
            (fs_is_dir(newr) &&
             !(minifs_is_mounted() && minifs_resolve_path(newr) >= 0))) {
            fs_drop(flags);
            return -17;
        }
        if (!fs_rename_on_minifs(newr)) {
            fs_drop(flags);
            return -18;
        }
        r = minifs_rename(oldr, newr);
        fs_drop(flags);
        return r;
    }
    fs_drop(flags);
    return -2;
}

/** Docstring: Read a whole small file from MiniFS, never from a ramdisk
 * file of the same name. Returns its length, -1 when it is missing, larger
 * than cap or unreadable. */
int kfile_load_persistent(const char *path, char *buf, unsigned cap) {
    MiniFSInode st;
    irqflags_t flags;
    int ino, n = -1;
    if (!minifs_is_mounted()) return -1;
    fs_take(&flags);
    ino = minifs_resolve_path(path);
    if (ino >= 0 && minifs_stat(ino, &st) >= 0 && st.size <= cap)
        n = st.size ? minifs_read(ino, buf, 0, st.size) : 0;
    fs_drop(flags);
    return n;
}

/** Docstring: Replace a small MiniFS file whole: the new text is written
 * beside it and renamed over it, so a power cut leaves the old file, the
 * new one, or the complete temporary. Returns 0, or -1 with the old file
 * untouched. */
int kfile_save_persistent(const char *path, const char *tmp, const char *buf, unsigned len) {
    irqflags_t flags;
    int ino, rc = -1;
    if (!minifs_is_mounted()) return -1;
    fs_take(&flags);
    ino = minifs_resolve_path(tmp);
    if (ino < 0 && minifs_mkdir_p(tmp) == 0) ino = minifs_create(tmp, 0644);
    if (ino >= 0 && minifs_truncate(ino, 0) >= 0 && minifs_write(ino, buf, 0, len) >= 0 &&
        minifs_rename(tmp, path) == 0) {
        minifs_sync();
        rc = 0;
    }
    fs_drop(flags);
    return rc;
}

int kfclose(KFILE *f) {
    int rc = 0;
    irqflags_t flags;
    if (!f) return 0;
    if (f->text) {
        kfree(f->text);
        kfree(f);
        return 0;
    }
    if (f->is_console) {
        if (f->wbuf) kfree(f->wbuf);
        kfree(f);
        return 0;
    }
    if (f->is_eventfd) {
        kfree(f);
        return 0;
    }
    if (f->is_epoll) {
        epoll_release(f->epoll);
        kfree(f);
        return 0;
    }
    if (f->is_pty) {
        pty_release(f);
        kfree(f);
        return 0;
    }
    if (f->is_pipe) {
        int drop = 0;
        fs_take(&flags);
        if (f->pipe_write && f->pring) pipe_ring_close_writer(f->pring);
        if (!f->pipe_write && f->pring) pipe_ring_close_reader(f->pring);
        if (f->pring_ref) {
            (*f->pring_ref)--;
            if (*f->pring_ref <= 0) drop = 1;
        } else drop = 1;
        if (drop) {
            if (f->pring) {
                if (f->pring->buf) kfree(f->pring->buf);
                kfree(f->pring);
            }
            if (f->pring_ref) kfree(f->pring_ref);
        }
        fs_drop(flags);
        io_event_post();
        kfree(f);
        return 0;
    }
    fs_take(&flags);
    if (f->mode != 0) {
        rc = kfflush(f);
        if (rc == 0 && f->minifs_ino >= 0 && minifs_is_mounted())
            minifs_sync();
    }
    if (f->wbuf) kfree(f->wbuf);
    kfree(f);
    fs_drop(flags);
    return rc;
}

int kfgetc(KFILE *f) {
    if (!f) return EOF;
    if (f->is_console) {
        int c = console_getc();
        if (c == '\r') c = '\n';
        return c;
    }
    if (f->text)
        return f->pos < f->text_len ? (int)(unsigned char)f->text[f->pos++] : EOF;
    if (f->is_pty) {
        unsigned char c = 0;
        return pty_read(f, &c, 1) == 1 ? (int)c : EOF;
    }
    if (f->is_pipe) {
        irqflags_t flags;
        unsigned char c;
        int n;
        if (!f->pring || kfile_corrupt(f)) return EOF;
        if (f->pipe_write) return EOF;
        fs_take(&flags);
        n = pipe_ring_read(f->pring, &c, 1u);
        fs_drop(flags);
        if (n == PIPE_EMPTY) return EOF;
        if (n <= 0) return EOF;
        io_event_post();
        return c;
    }
    if (f->minifs_ino >= 0) {
        irqflags_t flags;
        char c;
        int rc;
        fs_take(&flags);
        if (f->pos >= f->minifs_size) rc = EOF;
        else {
            minifs_read(f->minifs_ino, &c, f->pos, 1);
            f->pos++;
            rc = (unsigned char)c;
        }
        fs_drop(flags);
        return rc;
    }
    if (!f->rf || kfile_corrupt(f) || f->pos >= f->rf->size) return EOF;
    char c;
    ramdisk_read(f->rf, &c, f->pos, 1);
    f->pos++;
    return (unsigned char)c;
}

char *kfgets(char *buf, int size, KFILE *f) {
    int i = 0;
    if (!buf || size <= 0 || !f) return 0;
    while (i < size - 1) {
        int c = kfgetc(f);
        if (c == EOF) break;
        buf[i++] = (char)c;
        if (c == '\n') break;
    }
    if (i == 0) return 0;
    buf[i] = 0;
    return buf;
}

int kfungetc(int c, KFILE *f) {
    if (!f || c == EOF || f->pos == 0) return EOF;
    if (f->is_pipe) return EOF;
    f->pos--;
    return c;
}

unsigned long kfread(void *ptr, unsigned long size, unsigned long n, KFILE *f) {
    unsigned long total;
    unsigned long rc;
    irqflags_t flags;
    if (!f || !size || !n) return 0;
    if (n > 0 && size > 0xFFFFFFFFUL / n) return 0;
    total = size * n;
    if (f->is_console) {
        char *b = ptr; unsigned long got = 0;
        while (got < total) { int c = kfgetc(f); if (c == EOF) break; b[got++] = (char)c; }
        return got / size;
    }
    if (f->is_pty)
        return pty_read(f, ptr, total) / size;
    if (f->text) {
        if (total > f->text_len - f->pos) total = f->text_len - f->pos;
        kmemcpy(ptr, f->text + f->pos, total);
        f->pos += (unsigned)total;
        return total / size;
    }
    if (f->is_pipe) {
        /* Read end drains, write end reads nothing. Empty with the
         * writer open is EAGAIN-style (0 items, not EOF): the caller
         * yields and retries. Empty with the writer closed is EOF. */
        char *b = ptr;
        int n;
        if (!f->pring || kfile_corrupt(f)) { kerrno = EIO; return 0; }
        if (f->pipe_write) { kerrno = EBADF; return 0; }
        fs_take(&flags);
        n = pipe_ring_read(f->pring, (unsigned char *)b, (unsigned)total);
        fs_drop(flags);
        if (n == PIPE_EMPTY) return 0;
        if (n <= 0) return 0;
        io_event_post();
        return (unsigned long)n / size;
    }
    fs_take(&flags);
    if (f->mode != 0) kfflush(f);
    if (f->minifs_ino >= 0) {
        if (f->pos + total > f->minifs_size) total = f->minifs_size - f->pos;
        minifs_read(f->minifs_ino, ptr, f->pos, (unsigned)total);
        f->pos += total;
        rc = total / size;
    } else if (!f->rf || kfile_corrupt(f)) {
        kerrno = EIO;
        rc = 0;
    } else {
        if (f->pos + total > f->rf->size) total = f->rf->size - f->pos;
        ramdisk_read(f->rf, ptr, f->pos, (unsigned)total);
        f->pos += total;
        rc = total / size;
    }
    fs_drop(flags);
    return rc;
}

unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long n, KFILE *f) {
    if (!f) { kerrno = EBADF; return 0; }
    if (!size || !n) return 0;
    if (n > 0 && size > 0xFFFFFFFFUL / n) { kerrno = EINVAL; return 0; }
    if (!ptr) { kerrno = EINVAL; return 0; }
    unsigned long bytes = size * n;
    if (f->is_console) {
        const char *b = ptr; unsigned long i;
        for (i = 0; i < bytes; i++) vga_putc(b[i]);
        return n;
    }
    if (f->is_pty)
        return pty_write(f, ptr, bytes) / size;
    if (f->is_pipe) {
        /* Write end appends (growing to PIPE_CAP_MAX, partial past
         * it); read end writes nothing. Never blocks: a full ring
         * past the cap reports what fit, never a silent drop. */
        const unsigned char *b = ptr;
        unsigned wrote = 0u;
        if (!f->pring || kfile_corrupt(f)) return 0;
        if (!f->pipe_write) return 0;
        {
            irqflags_t flags;
            fs_take(&flags);
            while (wrote < bytes) {
                unsigned n = pipe_ring_write(f->pring, b + wrote,
                                             (unsigned)(bytes - wrote));
                wrote += n;
                if (wrote >= bytes) break;
                if (kpipe_grow(f->pring) != 0) break;
            }
            fs_drop(flags);
        }
        if (wrote) io_event_post();
        return wrote / size;
    }
    if (f->mode != 1 && f->mode != 2) { kerrno = EBADF; return 0; }
    if (bytes > RD_DATA_MAX || f->wsize > RD_DATA_MAX - bytes) { kerrno = EFBIG; return 0; }
    {
        irqflags_t flags;
        fs_take(&flags);
        if (!f->wbuf) {
            f->wbuf = kmalloc(4096);
            f->wcap = 4096;
            f->wsize = 0;
            if (!f->wbuf) { fs_drop(flags); kerrno = ENOMEM; return 0; }
        }
        if (f->wsize > 0 && f->pos != f->wbase + f->wsize) {
            if (kfflush(f) != 0) { fs_drop(flags); return 0; }
        }
        if (f->wsize == 0) f->wbase = f->pos;
        while (f->wsize + bytes > f->wcap) {
            unsigned oldcap = f->wcap;
            void *grown;
            if (f->wcap > RD_DATA_MAX / 2) { fs_drop(flags); kerrno = EFBIG; return 0; }
            f->wcap *= 2;
            grown = krealloc(f->wbuf, f->wcap);
            if (!grown) {
                f->wcap = oldcap;
                fs_drop(flags);
                kerrno = ENOMEM;
                return 0;
            }
            f->wbuf = grown;
        }
        kmemcpy(f->wbuf + f->wsize, ptr, bytes);
        f->wsize += bytes;
        f->pos += bytes;
        fs_drop(flags);
    }
    return n;
}

int kfseek(KFILE *f, long offset, int whence) {
    if (!f) { kerrno = EBADF; return -1; }
    if (f->is_pipe) { kerrno = ESPIPE; return -1; }
    if (kfile_corrupt(f)) {
        kprintf("kfile: corrupt handle (rf=%lx vfs=%lx) on seek - refusing\n",
                (unsigned long)f->rf, (unsigned long)f->vfs);
        kerrno = EIO;
        return -1;
    }
    unsigned filesize = f->text ? f->text_len : f->minifs_ino >= 0 ? f->minifs_size : (f->rf ? f->rf->size : 0);
    unsigned base;
    if (whence == 0) base = 0;
    else if (whence == 1) base = f->pos;
    else base = filesize;
    long newp = (long)base + offset;
    if (newp < 0) newp = 0;
    if ((unsigned long)newp > filesize) newp = (long)filesize;
    f->pos = (unsigned)newp;
    return 0;
}

long kftell(KFILE *f) {
    return f ? (long)f->pos : -1;
}

static int kfile_nonseekable(const KFILE *f) {
    return f->is_pipe || f->is_pty || f->is_eventfd || f->is_console || f->is_dir;
}

/** Docstring: Positional read without moving the file offset. Pipes,
 * ttys, eventfds, console and directories are ESPIPE/EISDIR; regular
 * files flush pending buffered writes first so the answer is coherent. */
long kfile_pread(KFILE *f, char *buf, long cnt, unsigned long long off) {
    irqflags_t flags;
    long rc;
    if (!f || !buf || cnt < 0) return -22;
    if (cnt == 0) return 0;
    if (f->is_dir) return -21;
    if (kfile_nonseekable(f)) return -29;
    if (f->text) {
        unsigned long n;
        if (f->is_dir) return -21;
        if (off >= f->text_len) return 0;
        n = f->text_len - (unsigned long)off;
        if (n > (unsigned long)cnt) n = (unsigned long)cnt;
        kmemcpy(buf, f->text + (unsigned long)off, n);
        return (long)n;
    }
    fs_take(&flags);
    if (f->mode != 0) kfflush(f);
    if (f->minifs_ino >= 0) {
        if (off >= f->minifs_size) rc = 0;
        else {
            unsigned long n = (unsigned long)(f->minifs_size - off);
            if (n > (unsigned long)cnt) n = (unsigned long)cnt;
            rc = minifs_read(f->minifs_ino, buf, (unsigned)off, (unsigned)n);
            if (rc < 0) { kerrno = EIO; rc = -5; }
        }
    } else if (f->rf && !kfile_corrupt(f)) {
        if (off >= f->rf->size) rc = 0;
        else {
            unsigned long n = (unsigned long)(f->rf->size - off);
            if (n > (unsigned long)cnt) n = (unsigned long)cnt;
            ramdisk_read(f->rf, buf, (unsigned)off, (unsigned)n);
            rc = (long)n;
        }
    } else if (f->vfs && f->vfs->ops && f->vfs->ops->read) {
        rc = f->vfs->ops->read(f->vfs->handle, buf, (unsigned long)off, (unsigned long)cnt);
        if (rc < 0) rc = -5;
    } else {
        rc = -9;
    }
    fs_drop(flags);
    return rc;
}

/** Docstring: Positional write without moving the file offset. Buffered
 * writes are flushed first, the backing store is extended when needed,
 * and the write-buffer base is re-anchored at the unchanged file offset. */
long kfile_pwrite(KFILE *f, const char *buf, long cnt, unsigned long long off) {
    irqflags_t flags;
    long rc;
    if (!f || !buf || cnt < 0) return -22;
    if (cnt == 0) return 0;
    if (f->is_dir || kfile_nonseekable(f)) return -29;
    if (f->mode == 0) return -9;
    if (off > RD_DATA_MAX || (unsigned long long)cnt > RD_DATA_MAX - off) return -27;
    fs_take(&flags);
    kfflush(f);
    if (f->minifs_ino >= 0) {
        if (minifs_write(f->minifs_ino, buf, (unsigned)off, (unsigned)cnt) < 0) rc = -5;
        else {
            unsigned long end = (unsigned long)(off + (unsigned long long)cnt);
            if (end > f->minifs_size) f->minifs_size = (unsigned)end;
            rc = cnt;
        }
    } else if (f->rf && !kfile_corrupt(f)) {
        unsigned long end = (unsigned long)(off + (unsigned long long)cnt);
        if (end > f->rf->size && !ramdisk_resize(f->rf, (unsigned)end)) rc = -27;
        else if (ramdisk_write(f->rf, buf, (unsigned)off, (unsigned)cnt) != cnt) rc = -5;
        else rc = cnt;
    } else if (f->vfs && f->vfs->ops && f->vfs->ops->write) {
        rc = f->vfs->ops->write(f->vfs->handle, buf, (unsigned long)off, (unsigned long)cnt);
        if (rc < 0) rc = -5;
    } else {
        rc = -9;
    }
    f->wbase = f->pos;
    f->wsize = 0;
    fs_drop(flags);
    return rc;
}

/** Docstring: Truncate or extend one open regular description. Pending
 * buffered writes are flushed first; the file offset is left alone. */
long kfile_truncate(KFILE *f, unsigned long long size) {
    irqflags_t flags;
    long rc = 0;
    if (!f || size > RD_DATA_MAX) return -22;
    if (f->is_dir) return -21;
    if (kfile_nonseekable(f)) return -29;
    if (f->mode == 0) return -9;
    fs_take(&flags);
    kfflush(f);
    if (f->minifs_ino >= 0) {
        if (minifs_truncate(f->minifs_ino, (unsigned)size) < 0) rc = -5;
        else f->minifs_size = (unsigned)size;
    } else if (f->rf && !kfile_corrupt(f)) {
        if (!ramdisk_resize(f->rf, (unsigned)size)) rc = -27;
    } else if (f->vfs && f->vfs->ops && f->vfs->ops->truncate) {
        if (f->vfs->ops->truncate(f->vfs->handle, (unsigned long)size) < 0) rc = -5;
    } else {
        rc = -9;
    }
    f->wbase = f->pos;
    f->wsize = 0;
    fs_drop(flags);
    return rc;
}

int kfflush(KFILE *f) {
    if (!f) { kerrno = EBADF; return -1; }
    if (f->mode == 0) return 0;
    if (f->minifs_ino >= 0) {
        if (f->wbuf && f->wsize > 0) {
            unsigned base = f->wbase;
            if (minifs_write(f->minifs_ino, f->wbuf, base, f->wsize) < 0) {
                kerrno = EIO;
                return -1;
            }
            if (base + f->wsize > f->minifs_size)
                f->minifs_size = base + f->wsize;
            f->wbase = base + f->wsize;
            f->wsize = 0;
        }
        return 0;
    }
    if (!f->rf || kfile_corrupt(f)) { kerrno = EIO; return -1; }
    if (f->wbuf && f->wsize > 0) {
        unsigned base = f->wbase;
        if (!ramdisk_resize(f->rf, base + f->wsize)) { kerrno = EIO; return -1; }
        ramdisk_write(f->rf, f->wbuf, base, f->wsize);
        f->wbase = base + f->wsize;
        f->wsize = 0;
    }
    return 0;
}

int kfputs(const char *s, KFILE *f) {
    if (!f || !s) return 0;
    unsigned long len = kstrlen(s);
    return (int)kfwrite(s, 1, len, f);
}

int kfputc(int c, KFILE *f) {
    unsigned char ch = (unsigned char)c;
    return (int)kfwrite(&ch, 1, 1, f);
}

void krewind(KFILE *f) { if (f) kfseek(f, 0, 0); }

/* getdents64 (217). Directory enumeration for readdir(3)/os.scandir:
 * the fd must be a directory handle from open(2) on a directory, the
 * listing is the MiniFS directory followed by the ramdisk children of
 * the same path (the DIR_LIST order), and the handle's dir_off makes
 * calls resumable: an entry that does not fit stays for the next call
 * instead of being dropped. Records are Linux struct linux_dirent64
 * (d_ino, d_off, d_reclen, d_type, NUL-terminated name). "." and ".."
 * are not synthesized, which readdir consumers skip and CPython's
 * scandir filters anyway. */
#define LINUX_DT_DIR 4
#define LINUX_DT_REG 8
#define GETDENTS64_NAME_OFF 19
#define GETDENTS64_ALIGN 7

static unsigned long getdents64_put(char *out, unsigned long used,
                                    unsigned long ino, const char *name,
                                    int isdir) {
    unsigned nlen = (unsigned)kstrlen(name);
    unsigned rlen = (GETDENTS64_NAME_OFF + nlen + 1 + GETDENTS64_ALIGN) &
                    ~(unsigned)GETDENTS64_ALIGN;
    unsigned char *p = (unsigned char *)out + used;
    unsigned k;
    kmemcpy(p, &ino, sizeof(ino));
    {
        long off = (long)(used + rlen);
        kmemcpy(p + 8, &off, sizeof(off));
    }
    {
        unsigned short reclen = (unsigned short)rlen;
        kmemcpy(p + 16, &reclen, sizeof(reclen));
    }
    p[18] = isdir ? LINUX_DT_DIR : LINUX_DT_REG;
    kmemcpy(p + GETDENTS64_NAME_OFF, name, nlen);
    p[GETDENTS64_NAME_OFF + nlen] = 0;
    for (k = GETDENTS64_NAME_OFF + nlen + 1; k < rlen; k++) p[k] = 0;
    return rlen;
}

long kfile_getdents64(KFILE *f, char *out, unsigned long cap) {
    char namebuf[MINIFS_MAX_FILENAME + 1];
    unsigned long used = 0;
    irqflags_t flags;
    int ino = -1, nm = 0;
    spin_lock_irqsave(&fs_lock, &flags);
    if (minifs_is_mounted()) {
        ino = minifs_resolve_path(f->dir_path);
        if (ino >= 0) {
            MiniFSDirEntry de;
            while (minifs_dir_read(ino, nm, &de, namebuf) == 0) nm++;
        }
    }
    while (ino >= 0 && f->dir_off < (unsigned)nm) {
        MiniFSDirEntry de;
        MiniFSInode st;
        unsigned rlen;
        if (minifs_dir_read(ino, (int)f->dir_off, &de, namebuf) != 0) break;
        rlen = (GETDENTS64_NAME_OFF + (unsigned)kstrlen(namebuf) + 1 +
                GETDENTS64_ALIGN) & ~(unsigned)GETDENTS64_ALIGN;
        if (used + rlen > cap) break;
        kmemset(&st, 0, sizeof(st));
        minifs_stat(de.inode, &st);
        used += getdents64_put(out, used, (unsigned long)de.inode, namebuf,
                               (st.mode & MINIFS_S_IFDIR) == MINIFS_S_IFDIR);
        f->dir_off++;
    }
    if (f->dir_off >= (unsigned)nm) {
        unsigned base = f->dir_off - (unsigned)nm;
        unsigned listed = 0;
        unsigned plen = (unsigned)kstrlen(f->dir_path);
        RDFile *files[RAMDISK_MAX_FILES];
        int n = ramdisk_list(files, RAMDISK_MAX_FILES);
        int k;
        for (k = 0; k < n; k++) {
            const char *rn = files[k]->name;
            const char *rel;
            const char *slash;
            unsigned comp_len, rlen;
            int j, dup = 0;
            if (plen && kstrncmp(rn, f->dir_path, plen) != 0) continue;
            rel = rn + plen;
            if (!rel[0]) continue;
            slash = kstrchr(rel, '/');
            comp_len = slash ? (unsigned)(slash - rel) + 1 : (unsigned)kstrlen(rel);
            if (comp_len == 0 || comp_len >= RAMDISK_FNAME_LEN) continue;
            for (j = 0; j < k; j++) {
                const char *ar;
                const char *as;
                unsigned ac;
                if (plen && kstrncmp(files[j]->name, f->dir_path, plen) != 0) continue;
                ar = files[j]->name + plen;
                as = kstrchr(ar, '/');
                ac = as ? (unsigned)(as - ar) + 1 : (unsigned)kstrlen(ar);
                if (ac == comp_len && kstrncmp(ar, rel, comp_len) == 0) {
                    dup = 1;
                    break;
                }
            }
            if (dup) continue;
            if (listed++ < base) continue;
            rlen = (GETDENTS64_NAME_OFF + comp_len + 1 + GETDENTS64_ALIGN) &
                   ~(unsigned)GETDENTS64_ALIGN;
            if (used + rlen > cap) break;
            {
                char comp[RAMDISK_FNAME_LEN];
                int isdir = rel[comp_len - 1] == '/';
                unsigned clen = isdir ? comp_len - 1 : comp_len;
                kmemcpy(comp, rel, clen);
                comp[clen] = 0;
                used += getdents64_put(out, used, 2UL, comp, isdir);
            }
            f->dir_off++;
        }
    }
    spin_unlock_irqrestore(&fs_lock, flags);
    return (long)used;
}

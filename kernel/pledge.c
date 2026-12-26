/** Docstring: pledge.c -- promises and unveiled paths (headers/pledge.h,
 * docs/spec/philosophy.md).
 *
 * The state of a process sits at the slot of its thread group's first thread.
 * A set of unveiled paths is never changed in place: unveil builds a new one
 * and swaps it in, so fork shares sets by reference and a reader under the lock
 * always sees a whole one.
 */
#include "kernel.h"
#include "sched.h"
#include "sanitize.h"
#include "syscalls_proc.h"
#include "pledge.h"

#define P_STDIO     (1u << 0)
#define P_RPATH     (1u << 1)
#define P_WPATH     (1u << 2)
#define P_CPATH     (1u << 3)
#define P_FATTR     (1u << 4)
#define P_CHOWN     (1u << 5)
#define P_INET      (1u << 6)
#define P_UNIX      (1u << 7)
#define P_DNS       (1u << 8)
#define P_PROC      (1u << 9)
#define P_EXEC      (1u << 10)
#define P_TTY       (1u << 11)
#define P_ID        (1u << 12)
#define P_PROT_EXEC (1u << 13)
#define P_VIDEO     (1u << 14)
#define P_AUDIO     (1u << 15)
#define P_UNVEIL    (1u << 16)
#define P_ERROR     (1u << 17)
#define PLEDGE_ALWAYS (1u << 31)

#include "pledge_calls.h"

#define ERR_PERM   (-1)
#define ERR_NOENT  (-2)
#define ERR_2BIG   (-7)
#define ERR_NOMEM  (-12)
#define ERR_ACCES  (-13)
#define ERR_INVAL  (-22)
#define ERR_NAMETOOLONG (-36)
#define ERR_NOSYS  (-38)

/* Recorded like every death by signal: negative, SIGABRT. */
#define PLEDGE_KILL_EXIT (-6)

#define OPEN_WRITE 0x3L
#define OPEN_CREATE 0x40L
#define PROTECT_EXEC 0x4L
#define CLONE_THREAD_FLAG 0x10000L
#define DOMAIN_UNIX 1
/* Terminal requests that change something: TCSETS..TCSETSF, TIOCSPGRP,
 * TIOCSTI, TIOCSWINSZ and the TCSETS2 family. */
#define IOCTL_TCSETS 0x5402UL
#define IOCTL_TCSETSF 0x5404UL
#define IOCTL_TIOCSPGRP 0x5410UL
#define IOCTL_TIOCSTI 0x5412UL
#define IOCTL_TIOCSWINSZ 0x5414UL
#define IOCTL_TCSETS2 0x402C542BUL
#define IOCTL_TCSETSF2 0x402C542DUL

static const struct {
    const char *word;
    unsigned    bit;
} promise_words[] = {
    { "stdio", P_STDIO }, { "rpath", P_RPATH }, { "wpath", P_WPATH }, { "cpath", P_CPATH },
    { "fattr", P_FATTR }, { "chown", P_CHOWN }, { "inet", P_INET }, { "unix", P_UNIX },
    { "dns", P_DNS }, { "proc", P_PROC }, { "exec", P_EXEC }, { "tty", P_TTY }, { "id", P_ID },
    { "prot_exec", P_PROT_EXEC }, { "video", P_VIDEO }, { "audio", P_AUDIO },
    { "unveil", P_UNVEIL }, { "error", P_ERROR },
};
#define PROMISE_WORDS ((int)(sizeof(promise_words) / sizeof(promise_words[0])))

typedef struct {
    int ref;
    int count;
    struct {
        unsigned allow;
        char     path[RAMDISK_FNAME_LEN];
    } entry[UNVEIL_MAX];
} unveil_set_t;

typedef struct {
    int           pledged, exec_pledged;
    unsigned      promises, exec_promises;
    int           veiled;   /* unveil was called: only the set exists */
    int           closed;   /* no further unveil */
    unveil_set_t *set;
} pledge_state_t;

static pledge_state_t states[MAX_PROCS];
/* Leaf lock of states and of the sets' reference counts. */
static spinlock_t pledge_lock = SPINLOCK_INIT;

/** Docstring: The number getpid answers: the foreground program is 1. */
static int visible_pid(int pid) {
    return pid > 0 ? pid : 1;
}

/** Docstring: 1 when pid names a slot of the process table. */
static int pid_ok(int pid) {
    return pid >= 0 && pid < MAX_PROCS;
}

/** Docstring: Drop one reference; the set to free, 0 while others use it. */
static unveil_set_t *set_drop_locked(unveil_set_t *set) {
    return set && --set->ref == 0 ? set : 0;
}

/** Docstring: Replace a slot's state by a copy of from (0 for a clean one). */
static void state_store(int pid, const pledge_state_t *from) {
    irqflags_t flags;
    unveil_set_t *old;
    spin_lock_irqsave(&pledge_lock, &flags);
    old = states[pid].set;
    if (from) {
        states[pid] = *from;
        if (states[pid].set) states[pid].set->ref++;
    } else {
        kmemset(&states[pid], 0, sizeof(states[pid]));
    }
    old = set_drop_locked(old);
    spin_unlock_irqrestore(&pledge_lock, flags);
    kfree(old);
}

void pledge_inherit(int child, int parent) {
    if (!pid_ok(child)) return;
    parent = pid_ok(parent) ? proc_group_of(parent) : -1;
    state_store(child, pid_ok(parent) ? &states[parent] : 0);
}

void pledge_release(int pid) {
    if (pid_ok(pid)) state_store(pid, 0);
}

void pledge_exec(int pid) {
    pledge_state_t *s;
    if (!pid_ok(pid)) return;
    s = &states[pid];
    if (!s->exec_pledged) {
        state_store(pid, 0);
        return;
    }
    s->pledged = 1;
    s->promises = s->exec_promises;
    if (!(s->promises & P_UNVEIL)) s->closed = 1;
}

static const pledge_call_t *call_find(long n) {
    unsigned i;
    for (i = 0; i < sizeof(pledge_calls) / sizeof(pledge_calls[0]); i++)
        if (pledge_calls[i].nr == n) return &pledge_calls[i];
    return 0;
}

static int terminal_change(unsigned long request) {
    return (request >= IOCTL_TCSETS && request <= IOCTL_TCSETSF) || request == IOCTL_TIOCSPGRP ||
           request == IOCTL_TIOCSTI || request == IOCTL_TIOCSWINSZ ||
           (request >= IOCTL_TCSETS2 && request <= IOCTL_TCSETSF2);
}

/** Docstring: Promises an open needs, all of them. */
static unsigned open_needs(long flags) {
    unsigned need = 0;
    if ((flags & OPEN_WRITE) != 1) need |= P_RPATH;
    if (flags & OPEN_WRITE) need |= P_WPATH;
    if (flags & OPEN_CREATE) need |= P_CPATH;
    return need;
}

/** Docstring: What the call still lacks, 0 when it may run. PLEDGE_ALWAYS
 * stands for a call no promise covers. */
static unsigned call_lacks(const pledge_call_t *c, unsigned have, long a1, long a2, long a3) {
    const int me = proc_group_of(current_pid);
    unsigned need = 0;
    if (!c) return PLEDGE_ALWAYS;
    if (c->any & PLEDGE_ALWAYS) return 0;
    if (c->nr == NR_OPEN) need = open_needs(a2);
    else if (c->nr == NR_OPENAT) need = open_needs(a3);
    else if ((c->nr == NR_MMAP || c->nr == NR_MPROTECT) && (a3 & PROTECT_EXEC)) need = P_STDIO | P_PROT_EXEC;
    else if (c->nr == NR_IOCTL && terminal_change((unsigned long)a2)) need = P_STDIO | P_TTY;
    else if (c->nr == NR_SOCKET) need = a1 == DOMAIN_UNIX ? P_UNIX : P_INET;
    else if (c->nr == NR_CLONE && (a1 & CLONE_THREAD_FLAG)) need = P_STDIO;
    else if (c->nr == NATIVE(MINIOS_SYS_SPAWN)) need = P_PROC | P_EXEC | (a2 ? P_WPATH | P_CPATH : 0);
    else if ((c->nr == NR_KILL || c->nr == NR_TGKILL) && a1 == visible_pid(me)) need = P_STDIO;
    else if (c->nr == NR_TKILL && a1 == visible_pid(current_pid)) need = P_STDIO;
    if (need) return need & ~have;
    return (c->any & have) ? 0 : c->any;
}

/** Docstring: Tell the console what was missing: the first promise that would
 * have helped. */
static void report(const pledge_call_t *c, long n, unsigned lacks) {
    const char *word = "none";
    int i;
    for (i = 0; i < PROMISE_WORDS; i++)
        if (lacks & promise_words[i].bit) {
            word = promise_words[i].word;
            break;
        }
    kprintf("pledge: pid %d (%s): %s (%ld) needs \"%s\"\n", current_pid, procs[current_pid].name,
            c ? c->name : "system call", n, word);
}

int pledge_check(long n, long a1, long a2, long a3, long *ret) {
    const pledge_state_t *s;
    const pledge_call_t *c;
    unsigned lacks;
    if (!pid_ok(current_pid)) return 0;
    s = &states[proc_group_of(current_pid)];
    if (!s->pledged) return 0;
    c = call_find(n);
    lacks = call_lacks(c, s->promises, a1, a2, a3);
    if (!lacks) return 0;
    *ret = ERR_NOSYS;
    if (s->promises & P_ERROR) return 1;
    report(c, n, lacks);
    do_group_exit(PLEDGE_KILL_EXIT);
    do_proc_exit(PLEDGE_KILL_EXIT);
    return 1;
}

/** Docstring: Resolved names carry a leading slash or not, depending on where
 * they come from. */
static const char *bare(const char *path) {
    while (*path == '/') path++;
    return path;
}

/** Docstring: Length of prefix when path is it or lies below it, else -1. */
static int below(const char *path, const char *prefix) {
    int n = 0;
    while (prefix[n]) {
        if (path[n] != prefix[n]) return -1;
        n++;
    }
    return n == 0 || path[n] == 0 || path[n] == '/' ? n : -1;
}

int pledge_active(void) {
    const pledge_state_t *s;
    if (!pid_ok(current_pid)) return 0;
    s = &states[proc_group_of(current_pid)];
    return s->pledged || s->veiled || s->exec_pledged;
}

long unveil_check(const char *resolved, unsigned want) {
    const pledge_state_t *s;
    irqflags_t flags;
    int i, best = -1;
    unsigned allow = 0;
    if (!pid_ok(current_pid)) return 0;
    s = &states[proc_group_of(current_pid)];
    if (!s->veiled) return 0;
    resolved = bare(resolved);
    spin_lock_irqsave(&pledge_lock, &flags);
    for (i = 0; s->set && i < s->set->count; i++) {
        int n = below(resolved, s->set->entry[i].path);
        if (n > best) {
            best = n;
            allow = s->set->entry[i].allow;
        }
    }
    spin_unlock_irqrestore(&pledge_lock, flags);
    if (best < 0) return ERR_NOENT;
    return (want & ~allow) ? ERR_ACCES : 0;
}

/** Docstring: Parse a program's promise string into *out. */
static long promises_parse(long user, unsigned *out) {
    char text[PLEDGE_STRING_MAX];
    char *p = text;
    unsigned bits = 0;
    unsigned long i;
    SANITIZE_STR(user, PLEDGE_STRING_MAX);
    for (i = 0; i + 1 < sizeof(text) && ((const char *)user)[i]; i++) text[i] = ((const char *)user)[i];
    text[i] = 0;
    while (*p) {
        char *word = p;
        int k;
        while (*p && *p != ' ') p++;
        if (*p) *p++ = 0;
        if (!*word) continue;
        for (k = 0; k < PROMISE_WORDS && kstrcmp(word, promise_words[k].word) != 0; k++) {}
        if (k == PROMISE_WORDS) return ERR_INVAL;
        bits |= promise_words[k].bit;
    }
    *out = bits;
    return 0;
}

long sys_pledge(long promises, long execpromises) {
    pledge_state_t *s = &states[proc_group_of(current_pid)];
    unsigned now = 0, later = 0;
    irqflags_t flags;
    long rc = 0;
    if (promises && (rc = promises_parse(promises, &now)) != 0) return rc;
    if (execpromises && (rc = promises_parse(execpromises, &later)) != 0) return rc;
    spin_lock_irqsave(&pledge_lock, &flags);
    if ((promises && s->pledged && (now & ~s->promises)) ||
        (execpromises && s->exec_pledged && (later & ~s->exec_promises))) {
        rc = ERR_PERM;
    } else {
        if (promises) {
            s->pledged = 1;
            s->promises = now;
            if (!(now & P_UNVEIL)) s->closed = 1;
        }
        if (execpromises) {
            s->exec_pledged = 1;
            s->exec_promises = later;
        }
    }
    spin_unlock_irqrestore(&pledge_lock, flags);
    return rc;
}

static long permissions_parse(long user, unsigned *out) {
    const char *p = (const char *)user;
    unsigned bits = 0, i;
    char c;
    SANITIZE_STR(user, PLEDGE_STRING_MAX);
    for (i = 0; i < PLEDGE_STRING_MAX && (c = p[i]) != 0; i++) {
        if (c == 'r') bits |= UNVEIL_R;
        else if (c == 'w') bits |= UNVEIL_W;
        else if (c == 'x') bits |= UNVEIL_X;
        else if (c == 'c') bits |= UNVEIL_C;
        else return ERR_INVAL;
    }
    *out = bits;
    return 0;
}

/** Docstring: Add or narrow one path in a private copy of the set. */
static long set_edit(unveil_set_t *set, const char *path, unsigned allow) {
    int i;
    for (i = 0; i < set->count && kstrcmp(set->entry[i].path, path) != 0; i++) {}
    if (i < set->count && (allow & ~set->entry[i].allow)) return ERR_PERM;
    if (i == UNVEIL_MAX) return ERR_2BIG;
    if (i == set->count) {
        kstrcpy(set->entry[i].path, path);
        set->count++;
    }
    set->entry[i].allow = allow;
    return 0;
}

long sys_unveil(long upath, long permissions) {
    pledge_state_t *s = &states[proc_group_of(current_pid)];
    char resolved[RAMDISK_FNAME_LEN];
    unveil_set_t *fresh, *old;
    irqflags_t flags;
    unsigned allow = 0, n;
    char *path;
    long rc;
    if (s->closed) return ERR_PERM;
    if (!upath && !permissions) {
        s->closed = 1;
        s->veiled = 1;
        return 0;
    }
    if (!upath || !permissions) return ERR_INVAL;
    SANITIZE_STR(upath, RAMDISK_FNAME_LEN);
    rc = permissions_parse(permissions, &allow);
    if (rc) return rc;
    if (!fs_resolve((const char *)upath, resolved, sizeof(resolved))) return ERR_NAMETOOLONG;
    path = resolved;
    while (*path == '/') path++;
    for (n = (unsigned)kstrlen(path); n && path[n - 1] == '/'; n--) path[n - 1] = 0;
    fresh = kmalloc(sizeof(*fresh));
    if (!fresh) return ERR_NOMEM;
    fresh->count = 0;
    spin_lock_irqsave(&pledge_lock, &flags);
    old = s->set;
    if (old) kmemcpy(fresh, old, sizeof(*fresh));
    fresh->ref = 1;
    rc = s->closed ? ERR_PERM : set_edit(fresh, path, allow);
    if (rc == 0) {
        s->set = fresh;
        s->veiled = 1;
        old = set_drop_locked(old);
    } else {
        old = fresh;
    }
    spin_unlock_irqrestore(&pledge_lock, flags);
    kfree(old);
    return rc;
}

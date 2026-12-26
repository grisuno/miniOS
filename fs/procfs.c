/** Docstring: procfs.c -- the /proc files Linux programs read about
 * themselves and the machine. Contract in docs/spec/kernel.md ("/proc").
 *
 * Every file is a function that writes its text into a bounded buffer. The
 * text is complete when the open returns, so a read never sees two states of
 * the kernel mixed.
 */
#include "kernel.h"
#include "sched.h"
#include "proc_sec.h"
#include "procfs.h"

#define PROCFS_ROOT        "/proc/"
#define PROCFS_SELF        "self/"
#define PROCFS_FILE_MAX    (64U * 1024U)
#define PROCFS_PAGE        4096UL
#define PROCFS_KB          1024UL
#define PROCFS_USEC        1000000UL
#define PROCFS_USEC_CENTI  10000UL
#define PROCFS_DECIMAL     10

typedef struct {
    char    *buf;
    unsigned cap;
    int      pid;
} proc_text_t;

typedef unsigned (*proc_writer_t)(const proc_text_t *t);

typedef struct {
    const char   *name;
    proc_writer_t write;
    int           own_only; /* 1 = refused for another process */
} proc_entry_t;

/** Docstring: What the per-process files report, copied under sched_lock. */
typedef struct {
    char          name[sizeof(((proc_t *)0)->name)];
    char          state;
    int           ppid, pgid, sid, threads, nice;
    unsigned      uid, gid;
    unsigned long ticks, vm_bytes;
} proc_facts_t;

static char state_letter(int state) {
    switch (state) {
    case PROC_ZOMBIE:  return 'Z';
    case PROC_STOPPED: return 'T';
    case PROC_BLOCKED: return 'S';
    default:           return 'R';
    }
}

static void facts_of(int pid, proc_facts_t *out) {
    irqflags_t flags;
    int i;
    kmemset(out, 0, sizeof(*out));
    spin_lock_irqsave(&sched_lock, &flags);
    const proc_t *p = &procs[pid];
    kmemcpy(out->name, p->name, sizeof(out->name) - 1);
    out->state = state_letter(p->state);
    out->ppid = p->parent_pid > 0 ? p->parent_pid : 0;
    out->pgid = p->pgid;
    out->sid = p->sid;
    out->nice = p->nice;
    out->uid = p->cred.uid;
    out->gid = p->cred.gid;
    out->ticks = p->cpu_ticks;
    out->vm_bytes = p->brk > USER_LOAD_BASE ? p->brk - USER_LOAD_BASE : 0;
    out->threads = 1;
    for (i = 1; i < MAX_PROCS; i++)
        if (procs[i].state != PROC_FREE && procs[i].autoreap && procs[i].tgid == pid) out->threads++;
    spin_unlock_irqrestore(&sched_lock, flags);
}

static unsigned write_cmdline(const proc_text_t *t) {
    return proc_sec_args(t->pid, t->buf, t->cap);
}

static unsigned write_comm(const proc_text_t *t) {
    proc_facts_t f;
    facts_of(t->pid, &f);
    return (unsigned)ksnprintf(t->buf, t->cap, "%s\n", f.name);
}

/** Docstring: The 52 fields of proc(5); those MiniOS has no value for are 0. */
static unsigned write_stat(const proc_text_t *t) {
    proc_facts_t f;
    unsigned n;
    int i;
    enum { FIELDS_AFTER_RSS = 28 };
    facts_of(t->pid, &f);
    n = (unsigned)ksnprintf(t->buf, t->cap, "%d (%s) %c %d %d %d 0 -1 0 0 0 0 0 %lu 0 0 0 %d %d %d 0 0 %lu %lu",
                            t->pid, f.name, f.state, f.ppid, f.pgid, f.sid, f.ticks,
                            20 + f.nice, f.nice, f.threads, f.vm_bytes, f.vm_bytes / PROCFS_PAGE);
    for (i = 0; i < FIELDS_AFTER_RSS; i++)
        n += (unsigned)ksnprintf(t->buf + n, t->cap - n, " 0");
    n += (unsigned)ksnprintf(t->buf + n, t->cap - n, "\n");
    return n;
}

static unsigned write_statm(const proc_text_t *t) {
    proc_facts_t f;
    unsigned long pages;
    facts_of(t->pid, &f);
    pages = f.vm_bytes / PROCFS_PAGE;
    return (unsigned)ksnprintf(t->buf, t->cap, "%lu %lu 0 0 0 %lu 0\n", pages, pages, pages);
}

static unsigned write_status(const proc_text_t *t) {
    proc_facts_t f;
    facts_of(t->pid, &f);
    return (unsigned)ksnprintf(t->buf, t->cap,
        "Name:\t%s\nState:\t%c\nTgid:\t%d\nPid:\t%d\nPPid:\t%d\n"
        "Uid:\t%u\t%u\t%u\t%u\nGid:\t%u\t%u\t%u\t%u\n"
        "VmSize:\t%lu kB\nVmRSS:\t%lu kB\nThreads:\t%d\n",
        f.name, f.state, t->pid, t->pid, f.ppid, f.uid, f.uid, f.uid, f.uid,
        f.gid, f.gid, f.gid, f.gid, f.vm_bytes / PROCFS_KB, f.vm_bytes / PROCFS_KB, f.threads);
}

static unsigned write_maps(const proc_text_t *t) {
    return arch_proc_maps(t->buf, t->cap);
}

static unsigned write_meminfo(const proc_text_t *t) {
    unsigned long used = 0, free_b = 0, arena = 0;
    dlmalloc_usage(&used, &free_b, &arena);
    return (unsigned)ksnprintf(t->buf, t->cap,
        "MemTotal:       %lu kB\nMemFree:        %lu kB\nMemAvailable:   %lu kB\n"
        "Buffers:        0 kB\nCached:         0 kB\nSwapTotal:      0 kB\nSwapFree:       0 kB\n",
        (used + free_b) / PROCFS_KB, free_b / PROCFS_KB, free_b / PROCFS_KB);
}

static unsigned write_cpuinfo(const proc_text_t *t) {
    unsigned n = 0;
    int i;
    for (i = 0; i < cpu_count; i++)
        n += (unsigned)ksnprintf(t->buf + n, t->cap - n, "processor\t: %d\n%s\n", i,
#if defined(__x86_64__)
            "vendor_id\t: MiniOS\nmodel name\t: x86_64\nflags\t\t: fpu tsc cx8 cmov mmx fxsr sse sse2 syscall nx lm\n"
#else
            "model name\t: MiniOS\n"
#endif
        );
    return n;
}

static unsigned write_uptime(const proc_text_t *t) {
    unsigned long us = ktime_us();
    return (unsigned)ksnprintf(t->buf, t->cap, "%lu.%02lu 0.00\n", us / PROCFS_USEC,
                               us % PROCFS_USEC / PROCFS_USEC_CENTI);
}

static unsigned write_loadavg(const proc_text_t *t) {
    int i, live = 0, ready = 0;
    for (i = 0; i < MAX_PROCS; i++) {
        if (procs[i].state == PROC_FREE) continue;
        live++;
        if (procs[i].state == PROC_READY || procs[i].state == PROC_RUNNING) ready++;
    }
    return (unsigned)ksnprintf(t->buf, t->cap, "0.00 0.00 0.00 %d/%d %d\n", ready, live, current_pid);
}

static unsigned write_version(const proc_text_t *t) {
    return (unsigned)ksnprintf(t->buf, t->cap, "MiniOS version 1 (minios) #1 MiniOS\n");
}

static unsigned write_filesystems(const proc_text_t *t) {
    return (unsigned)ksnprintf(t->buf, t->cap, "\tminifs\n\text4\n\tvfat\nnodev\tproc\n");
}

static const proc_entry_t process_files[] = {
    { "cmdline", write_cmdline, 0 }, { "comm", write_comm, 0 },
    { "stat", write_stat, 0 },       { "statm", write_statm, 0 },
    { "status", write_status, 0 },   { "maps", write_maps, 1 },
};

static const proc_entry_t machine_files[] = {
    { "meminfo", write_meminfo, 0 }, { "cpuinfo", write_cpuinfo, 0 },
    { "uptime", write_uptime, 0 },   { "loadavg", write_loadavg, 0 },
    { "version", write_version, 0 }, { "filesystems", write_filesystems, 0 },
};

static const proc_entry_t *entry_find(const proc_entry_t *list, unsigned count, const char *name) {
    unsigned i;
    for (i = 0; i < count; i++)
        if (kstrcmp(list[i].name, name) == 0) return &list[i];
    return 0;
}

/** Docstring: The process the caller belongs to. */
static int own_process(void) {
    return procs[current_pid].autoreap ? procs[current_pid].tgid : current_pid;
}

/** Docstring: Read a "<pid>/" prefix; the rest of the name, or 0. */
static const char *parse_pid(const char *s, int *pid) {
    int v = 0;
    if (*s < '0' || *s > '9') return 0;
    while (*s >= '0' && *s <= '9') {
        v = v * PROCFS_DECIMAL + (*s++ - '0');
        if (v >= MAX_PROCS) return 0;
    }
    if (*s != '/' || procs[v].state == PROC_FREE || procs[v].autoreap) return 0;
    *pid = v;
    return s + 1;
}

static const proc_entry_t *lookup(const char *name, int *pid) {
    const char *rest;
    *pid = own_process();
    if (kstrncmp(name, PROCFS_SELF, sizeof(PROCFS_SELF) - 1) == 0)
        rest = name + sizeof(PROCFS_SELF) - 1;
    else
        rest = parse_pid(name, pid);
    if (rest) return entry_find(process_files, sizeof(process_files) / sizeof(process_files[0]), rest);
    return entry_find(machine_files, sizeof(machine_files) / sizeof(machine_files[0]), name);
}

/** Docstring: Build the text of e; 0 with kerrno set when out of memory. */
static KFILE *snapshot(const proc_entry_t *e, int pid) {
    proc_text_t t = { 0, PROCFS_FILE_MAX, pid };
    KFILE *f = kmalloc(sizeof(*f));
    char *fit;
    t.buf = f ? kmalloc(t.cap) : 0;
    if (!t.buf) {
        kfree(f);
        kerrno = ENOMEM;
        return 0;
    }
    kmemset(f, 0, sizeof(*f));
    f->minifs_ino = -1;
    f->ref = 1;
    f->text_len = e->write(&t);
    fit = krealloc(t.buf, f->text_len + 1U);
    f->text = fit ? fit : t.buf;
    return f;
}

int procfs_kfopen(const char *path, int reading, KFILE **out) {
    const proc_entry_t *e;
    int pid;
    if (kstrncmp(path, PROCFS_ROOT, sizeof(PROCFS_ROOT) - 1) != 0) return 0;
    *out = 0;
    e = lookup(path + sizeof(PROCFS_ROOT) - 1, &pid);
    if (!e) kerrno = ENOENT;
    else if (!reading || (e->own_only && pid != own_process())) kerrno = EACCES;
    else *out = snapshot(e, pid);
    return 1;
}

/** Docstring: exec_image.c -- program windows shared between processes.
 * Contract in headers/exec_image.h and docs/spec/performance.md.
 *
 * A kept window is a whole address space right after the loader filled it.
 * No process ever runs in it, so its bytes stay what the verified file held;
 * a process gets a fork of it. It is found by inode and content version, so
 * a rewritten program is loaded again, and it lives exactly as long as some
 * process runs from it: an idle system holds none.
 *
 * Only fixed-address static programs are kept. A position-independent one
 * would run every process at the base its first one drew.
 */
#include "kernel.h"
#include "minifs.h"
#include "perm.h"
#include "sched.h"
#include "spawn.h"
#include "exec_image.h"

#define EXEC_IMAGES     8
#define EXEC_IMAGE_NONE (-1)
#define ERR_NOENT       (-2)
#define ERR_NOEXEC      (-8)
#define ERR_NOMEM       (-12)
#define ELF_IDENT_BYTES 4U

typedef struct {
    int           ino;
    unsigned      version;
    int           users;
    uint64_t      window;
    void         *entry;
    unsigned long end;
} kept_t;

static kept_t      kept[EXEC_IMAGES];
/* Slot + 1 of the window each process was forked from; 0 = none. */
static unsigned char kept_of[MAX_PROCS];
/* Guards both tables. Taken under sched_lock at reap, never the reverse. */
static spinlock_t  kept_lock = SPINLOCK_INIT;

static int program_ino(const char *path) {
    if (ramdisk_open(path) || !minifs_is_mounted()) return EXEC_IMAGE_NONE;
    return minifs_resolve_path(path);
}

/** Docstring: Slot holding this content, or -1. Caller holds kept_lock. */
static int kept_find(int ino, unsigned version) {
    int i;
    for (i = 0; ino >= 0 && i < EXEC_IMAGES; i++)
        if (kept[i].window && kept[i].ino == ino && kept[i].version == version) return i;
    return EXEC_IMAGE_NONE;
}

/** Docstring: Drop one user; the window to free, 0 while others remain.
 * Caller holds kept_lock. */
static uint64_t kept_put(int slot) {
    uint64_t window = kept[slot].window;
    if (--kept[slot].users > 0) return 0;
    kept[slot].window = 0;
    return window;
}

static void slot_release(int slot) {
    irqflags_t flags;
    uint64_t dead;
    if (slot < 0) return;
    spin_lock_irqsave(&kept_lock, &flags);
    dead = kept_put(slot);
    spin_unlock_irqrestore(&kept_lock, flags);
    if (dead) pt_free_user(dead);
}

int exec_image_open(const char *path, exec_image_t *img) {
    irqflags_t flags;
    kmemset(img, 0, sizeof(*img));
    img->slot = EXEC_IMAGE_NONE;
    img->ino = program_ino(path);
    if (img->ino >= 0) {
        if (minifs_access_ino(img->ino, PERM_X) < 0) return ERR_NOENT;
        img->version = minifs_content_version(img->ino);
        spin_lock_irqsave(&kept_lock, &flags);
        img->slot = kept_find(img->ino, img->version);
        if (img->slot >= 0) kept[img->slot].users++;
        spin_unlock_irqrestore(&kept_lock, flags);
        if (img->slot >= 0) return 0;
    }
    img->data = spawn_load_image(path, &img->size);
    if (!img->data) return ERR_NOENT;
    if (img->size >= sizeof(Elf64_Ehdr) && kmemcmp(img->data, "\177ELF", ELF_IDENT_BYTES) == 0 &&
        ((const Elf64_Ehdr *)img->data)->e_type != ET_REL)
        return 0;
    kfree(img->data);
    img->data = 0;
    return ERR_NOEXEC;
}

/** Docstring: Keep the freshly loaded window and continue in a fork of it.
 * Without a slot or memory the process simply owns what it loaded. */
static void keep(exec_image_t *img) {
    irqflags_t flags;
    unsigned long end = img->ino >= 0 ? elf_static_end(img->data) : 0;
    uint64_t own;
    int i;
    if (!end || minifs_content_version(img->ino) != img->version) return;
    own = cow_fork_window(img->window);
    if (!own) return;
    spin_lock_irqsave(&kept_lock, &flags);
    for (i = 0; i < EXEC_IMAGES && kept[i].window; i++) {}
    if (i < EXEC_IMAGES) {
        kept[i].ino = img->ino;
        kept[i].version = img->version;
        kept[i].users = 1;
        kept[i].window = img->window;
        kept[i].entry = img->entry;
        kept[i].end = end;
        img->slot = i;
    }
    spin_unlock_irqrestore(&kept_lock, flags);
    if (img->slot < 0) pt_free_user(img->window);
    img->window = own;
}

int exec_image_map(exec_image_t *img) {
    if (img->slot >= 0) {
        const kept_t *k = &kept[img->slot];
        img->window = cow_fork_window(k->window);
        if (!img->window) return ERR_NOMEM;
        img->entry = k->entry;
        img->brk = exec_initial_brk(k->end);
        return img->brk ? 0 : ERR_NOEXEC;
    }
    img->window = pt_clone_user_empty();
    if (!img->window) return ERR_NOMEM;
    img->entry = load_exec_elf_into(img->data, img->size, img->window, &img->brk, &img->base);
    if (!img->entry) return ERR_NOEXEC;
    keep(img);
    return 0;
}

void exec_image_close(exec_image_t *img, int keep_window) {
    kfree(img->data);
    img->data = 0;
    if (keep_window) return;
    if (img->window) pt_free_user(img->window);
    img->window = 0;
    slot_release(img->slot);
    img->slot = EXEC_IMAGE_NONE;
}

void exec_image_release(int pid) {
    int slot = kept_of[pid] - 1;
    kept_of[pid] = 0;
    slot_release(slot);
}

void exec_image_bind(int pid, const exec_image_t *img) {
    exec_image_release(pid);
    kept_of[pid] = (unsigned char)(img->slot + 1);
}

void exec_image_inherit(int child, int parent) {
    irqflags_t flags;
    exec_image_release(child);
    spin_lock_irqsave(&kept_lock, &flags);
    kept_of[child] = kept_of[parent];
    if (kept_of[child]) kept[kept_of[child] - 1].users++;
    spin_unlock_irqrestore(&kept_lock, flags);
}

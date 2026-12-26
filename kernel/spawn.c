#include "kernel.h"
#include "sched.h"
#include "vma.h"
#include "spawn.h"
#include "arena.h"
#include "minifs.h"
#include "perm.h"
#include "vga_fb.h"
#include "arch/x86/msr.h"

/** Docstring: Save the caller shared-window view into ctx. */
int spawn_backup(spawn_ctx_t *ctx)
{
    int i;
    ctx->brk = g_brk;
    ctx->brk_lim = g_brk_limit;
    ctx->mmap_cur = user_mmap_cur;
    ctx->fsbase = rdmsr(MSR_FSBASE);
    ctx->gsbase = rdmsr(MSR_GSBASE);
    ctx->p0_kstack = procs[0].kstack;
    ctx->pool_copy = 0;
    if (vma_pool_n > 0) {
        ctx->pool_copy = (vma_node_t *)kmalloc((unsigned)vma_pool_n *
                                               sizeof(vma_node_t));
        if (!ctx->pool_copy) return 0;
        for (i = 0; i < vma_pool_n; i++)
            ctx->pool_copy[i] = vma_pool[i];
    }
    ctx->live_root = vma_live_root;
    ctx->free_root = vma_free_root;
    ctx->pool_n = vma_pool_n;
    ctx->spare = vma_spare;
    for (i = 0; i < KFD_MAX; i++)
        ctx->kfd[i] = kfd_get(i);
    return 1;
}

/** Docstring: Restore a view previously saved by spawn_backup. */
void spawn_restore(spawn_ctx_t *ctx)
{
    int i;
    g_brk = ctx->brk;
    g_brk_limit = ctx->brk_lim;
    user_mmap_cur = ctx->mmap_cur;
    procs[0].kstack = ctx->p0_kstack;
    if (ctx->pool_copy) {
        for (i = 0; i < ctx->pool_n; i++)
            vma_pool[i] = ctx->pool_copy[i];
        kfree(ctx->pool_copy);
        ctx->pool_copy = 0;
    }
    vma_pool_n = ctx->pool_n;
    vma_spare = ctx->spare;
    vma_live_root = ctx->live_root;
    vma_free_root = ctx->free_root;
    mm_view_claim_current();
    wrmsr(MSR_FSBASE, ctx->fsbase);
    wrmsr(MSR_GSBASE, ctx->gsbase);
    {
        irqflags_t flags_irq;
        KFILE *drop[KFD_MAX];
        int ndrop = 0;
        kfd_view_t *v = kfd_view_root();
        if (current_pid >= 1 && current_pid < MAX_PROCS
            && procs[current_pid].state != PROC_FREE
            && procs[current_pid].kfd)
            v = procs[current_pid].kfd;
        spin_lock_irqsave(&fd_lock, &flags_irq);
        for (i = 0; i < KFD_MAX; i++) {
            KFILE *old = v->f[i];
            v->f[i] = ctx->kfd[i];
            ctx->kfd[i] = 0;
            if (old) {
                old->ref--;
                if (old->ref <= 0 && ndrop < KFD_MAX)
                    drop[ndrop++] = old;
            }
        }
        spin_unlock_irqrestore(&fd_lock, flags_irq);
        for (i = 0; i < ndrop; i++)
            kfclose(drop[i]);
    }
}

/** Docstring: Release a copy produced by spawn_copy_argv. The copy is one
 * arena block holding the pointer vector plus every word, so one kfree
 * releases the whole scope; argc only sizes the legacy contract. */
void spawn_free_argv(char **kargv, int argc)
{
    (void)argc;
    if (!kargv) return;
    kfree(kargv);
}

/** Docstring: Copy user argv into kernel memory, zero terminated. One
 * kmalloc serves the pointer vector plus every word through a bump
 * arena, so a Ctrl+R / Ctrl+L spawn costs a single heap block and frees
 * it with a single kfree instead of argc+1 round trips that fragment
 * the heap and leak one word per missed free. Fail-closed with 0. */
char **spawn_copy_argv(int argc, const char **uargv)
{
    char **kargv;
    arena_t a;
    unsigned long total;
    unsigned long vec;
    int i;
    if (argc <= 0 || !uargv) return 0;
    vec = arena_bytes_for((size_t)argc + 1, sizeof(char *));
    if (vec == 0) return 0;
    total = vec;
    for (i = 0; i < argc; i++) {
        unsigned long slen;
        if (!uargv[i]) break;
        slen = (unsigned long)kstrlen(uargv[i]) + 1;
        if (slen == 0 || total > (unsigned long)-1 - slen) return 0;
        total += slen;
    }
    kargv = (char **)kmalloc(total);
    if (!kargv) return 0;
    arena_init(&a, kargv, (size_t)total);
    if (!arena_alloc(&a, vec, sizeof(char *))) {
        kfree(kargv);
        return 0;
    }
    for (i = 0; i <= argc; i++) kargv[i] = 0;
    for (i = 0; i < argc; i++) {
        unsigned long slen;
        char *dst;
        if (!uargv[i]) break;
        slen = (unsigned long)kstrlen(uargv[i]) + 1;
        dst = (char *)arena_alloc(&a, (size_t)slen, 1);
        if (!dst) {
            kfree(kargv);
            return 0;
        }
        kmemcpy(dst, uargv[i], slen);
        kargv[i] = dst;
    }
    kargv[argc] = 0;
    return kargv;
}

/** Docstring: Validate user argv words against the user window. */
int spawn_validate_argv(int argc, const char **uargv)
{
    int i;
    if (argc <= 0 || !uargv) return 1;
    if (!user_range_ok((unsigned long)uargv,
                       (unsigned long)(argc + 1) * sizeof(char *)))
        return 0;
    for (i = 0; i < argc; i++) {
        unsigned long s;
        if (!uargv[i]) break;
        s = (unsigned long)uargv[i];
        if (s < USER_LOAD_BASE || s >= USER_LOAD_END) return 0;
        if (!user_str_ok(s, USER_LOAD_END - s)) return 0;
    }
    return 1;
}

/** Docstring: Snapshot a resolved path into a kernel buffer. */
unsigned char *spawn_load_image(const char *resolved, unsigned *size_out)
{
    RDFile *f = ramdisk_open(resolved);
    unsigned char *data = 0;
    unsigned data_size = 0;
    *size_out = 0;
    if (f) {
        data_size = f->size ? f->size : 1;
        data = (unsigned char *)kmalloc(data_size);
        if (!data) return 0;
        ramdisk_read(f, data, 0, f->size);
    } else if (minifs_is_mounted()) {
        int ino = minifs_resolve_path(resolved);
        if (ino < 0) {
            const char *base = resolved;
            const char *p;
            for (p = resolved; *p; p++)
                if (*p == '/') base = p + 1;
            ino = minifs_resolve_path(base);
        }
        if (ino >= 0) {
            MiniFSInode mi;
            if (minifs_access_ino(ino, PERM_X) < 0) return 0;
            if (minifs_stat(ino, &mi) >= 0 && mi.size > 0) {
                data_size = mi.size;
                data = (unsigned char *)kmalloc(data_size);
                if (data && minifs_read(ino, data, 0, data_size) != (int)data_size) {
                    kprintf("exec: short read of %s\n", resolved);
                    kfree(data);
                    data = 0;
                }
            }
        }
    }
    if (!data) return 0;
    *size_out = data_size;
    return data;
}

/** Docstring: Owner and mode of an executable image. MiniFS reports the
 * recorded uid/gid/mode (the setid bits live there); a ramdisk-packed
 * image has no owner record and answers root 0755. Returns 1 when the
 * stat answered and 0 when the path carries no owner information. */
int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid,
                      uint32_t *mode)
{
    *uid = 0;
    *gid = 0;
    *mode = 0755;
    if (ramdisk_open(resolved)) return 0;
    if (minifs_is_mounted()) {
        int ino = minifs_resolve_path(resolved);
        if (ino < 0) {
            const char *base = resolved;
            const char *p;
            for (p = resolved; *p; p++)
                if (*p == '/') base = p + 1;
            ino = minifs_resolve_path(base);
        }
        if (ino >= 0) {
            MiniFSInode mi;
            if (minifs_stat(ino, &mi) >= 0) {
                *uid = mi.uid;
                *gid = mi.gid;
                *mode = mi.mode;
                return 1;
            }
        }
    }
    return 0;
}

/** Docstring: Run one ET_REL child through the ring-0 loader. */
static int spawn_run_rel(const char *resolved, const char *redirect,
                         unsigned char *data, unsigned data_size,
                         int argc, char **kargv, const char **uargv_fallback)
{
    const char *rp = resolved;
    prog_entry_t entry;
    void *base = 0;
    int did_redirect = 0;
    int rc;
    if (rp[0] == '/') rp++;
    if (kstrncmp(rp, ETREL_TRUSTED_DIR, ETREL_TRUSTED_LEN) != 0) {
        kprintf("SPAWN: refusing untrusted ET_REL");
        return EFAULT;
    }
    entry = elf_load((void *)data, data_size, &base);
    if (redirect && redirect[0]) did_redirect = redirect_begin();
    rc = EFAULT;
    if (entry)
        rc = k_run_rel(entry, argc, kargv ? kargv : (char **)uargv_fallback);
    kfree(base);
    if (did_redirect && redirect_commit(redirect, 0) != 0)
        kprintf("SPAWN: redirect to %s failed, output dropped", redirect);
    return rc;
}

/** Docstring: Run one ET_EXEC child in an isolated window. */
static int spawn_run_exec(const char *resolved, const char *redirect,
                           unsigned char *data, unsigned data_size,
                           int argc, char **kargv, const char **uargv_fallback)
{
    int did_redirect = 0;
    int pid;
    int rc = EFAULT;
    if (redirect && redirect[0]) did_redirect = redirect_begin();
    pid = proc_spawn_elf(resolved, data, data_size, argc,
                         kargv ? kargv : (char **)uargv_fallback);
    if (pid > 0) {
        /* Interruptible wait: the old blocking do_waitpid left a ring-3
         * SPAWN parent (file browser, vedit IDE) unkillable when its
         * child waited on stdin or looped forever (Ctrl+R on hello.py
         * with input() hung the machine with no way out). Poll with
         * do_waitpid_nb and yield like the shell foreground wait does:
         * Ctrl+C kills the child (exit 130) and the title-bar X is
         * honoured through wm_close_pending the same way. */
        for (;;) {
            rc = do_waitpid_nb(pid);
            if (rc != WAITPID_NONE) break;
            vga_fb_wait_tick();
            if (wm_close_pending()) {
                wm_clear_close();
                do_kill(pid);
                do_waitpid(pid);
                rc = 130;
                break;
            }
            if (console_peek() == 0x03) {
                console_getc();
                kprintf("^C\n");
                do_kill(pid);
                do_waitpid(pid);
                rc = 130;
                break;
            }
            (void)idle_rest(console_input_pending);
        }
    }
    if (did_redirect && redirect_commit(redirect, 0) != 0)
        kprintf("SPAWN: redirect to %s failed, output dropped", redirect);
    return rc;
}

/** Docstring: Run a loaded image by ELF type, return child status. */
int spawn_execute(const char *resolved, const char *redirect,
                  unsigned char *data, unsigned data_size,
                  int argc, char **kargv, const char **uargv_fallback)
{
    Elf64_Half etype = ((const Elf64_Ehdr *)data)->e_type;
    if (etype == ET_REL)
        return spawn_run_rel(resolved, redirect, data, data_size,
                             argc, kargv, uargv_fallback);
    if (etype == ET_EXEC || etype == ET_DYN)
        return spawn_run_exec(resolved, redirect, data, data_size,
                              argc, kargv, uargv_fallback);
    return EFAULT;
}

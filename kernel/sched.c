/*
 * sched.c  --  Process scheduler, IDT, TSS, PIC, PIT
 */
#include "kernel.h"
#include "settings.h"
#include "sched.h"
#include "spawn.h"
#include "pcache.h"
#include "smp.h"
#include "sync.h"
#include "futex.h"
#include "percpu_rq.h"
#include "rcu.h"
#include "proc_sec.h"
#include "pledge.h"
#include "procfs.h"
#include "exec_image.h"
#include "ksignal.h"
#include "bootdefs.h"
#include "vga_fb.h"
#include "sb16.h"
#include "pcm2.h"
#include "pcspk.h"
#include "tick.h"
#include "arch/x86/hal_io.h"
#include "arch/x86/msr.h"
#include "drivers/mouse.h"
#include "drivers/xhci.h"
#include "tlb.h"

/** Docstring: Audio tick adapter, forwards the bus dispatch to sb16_poll. */
static void sched_tick_audio(void *ctx) {
    (void)ctx;
    sb16_poll();
}

/** Docstring: Desktop tick adapter, forwards the bus dispatch to the compositor tick. */
static void sched_tick_desktop(void *ctx) {
    (void)ctx;
    vga_fb_mouse_tick();
}

/** Docstring: USB tick adapter. The xHCI event ring is polled by decision
 * rather than interrupt-driven, so this is the polling trigger: it drains
 * the ring and nothing else. Transfers are never issued here: an interrupt
 * endpoint with nothing to say answers NAK instead of an event, and waiting
 * for one with the tick held takes the machine with it. HID polling lives in
 * the console input spin, where a missing report is just silence. */
static void sched_tick_usb(void *ctx) {
    (void)ctx;
    xhc_poll();
}

/* The user-window and syscall-stack constants come from kernel.h, which
 * derives them from progs/minios_abi.h (the single source of truth for the
 * kernel-ABI memory layout). Do not copy a bare address here: the historical
 * MY_USER_STACK_TOP (0x07400000) went stale when the window grew and would
 * have stacked a scheduled process in the middle of the heap. */
#define MY_SYS_KSTK_TOP   SYS_KSTK_TOP
#define MY_USER_STACK_TOP USER_STACK_TOP
#define MY_USER_LOAD_BASE USER_LOAD_BASE

proc_t procs[MAX_PROCS];
int    proc_count;
cpu_t  cpus[MAX_CPUS];
int    cpu_count = 1;
volatile uint64_t sys_ticks;
volatile int user_program_active;
volatile int cvm_foreground_active;
volatile int sched_ready;
spinlock_t sched_lock = SPINLOCK_INIT;

extern void user_trampoline(void);
extern void fork_trampoline(void);
/* Per-pid kernel-stack tops the syscall entry saves (syscall_entry.S). */
extern unsigned long sc_top_save[];
static int alloc_pid_locked(void);
static void kill_group_threads_locked(int tgid, int except);

/* New slots inherit the parent's process group and session like fork
 * does; a parentless slot (the pid-0 shell) leads its own session.
 * Every creation path calls this right after setting parent_pid. */
static void proc_inherit_ids(proc_t *child, const proc_t *parent) {
    if (parent) {
        child->pgid = parent->pgid;
        child->sid = parent->sid;
    } else {
        child->pgid = child->pid;
        child->sid = child->pid;
    }
}
extern void exec_enter(unsigned long frame);

static inline unsigned long read_cr3(void) {
    unsigned long v;
    __asm__ volatile("mov %%cr3, %0" : "=r"(v));
    return v;
}

/* Layout contract with arch/x86/syscall_entry.S, which locates the
 * current proc's kernel stack top as procs + pid * PROC_T_SIZE +
 * PROC_KSTACK_OFF (it cannot use C here). The asm derives both
 * immediates from headers/syscall_asm.h, so this assert is the single
 * check: if it fires, the struct changed and the macros in sched.h
 * (plus their syscall_asm.h mirrors) must be updated to match. */
_Static_assert(__builtin_offsetof(ctx_regs_t, rbp) == CTX_RBP_OFF, "ctx rbp off");
_Static_assert(__builtin_offsetof(ctx_regs_t, rip) == CTX_RIP_OFF, "ctx rip off");
_Static_assert(__builtin_offsetof(ctx_regs_t, rsp) == CTX_RSP_OFF, "ctx rsp off");
_Static_assert(__builtin_offsetof(ctx_regs_t, rflags) == CTX_RFLAGS_OFF, "ctx rflags off");
_Static_assert(__builtin_offsetof(proc_t, ctx) == 0, "proc ctx off");
_Static_assert(__builtin_offsetof(proc_t, kstack) == PROC_KSTACK_OFF, "proc kstack off");
_Static_assert(__builtin_offsetof(proc_t, fpu_save) == PROC_FPU_OFF, "proc fpu off");
_Static_assert(__builtin_offsetof(proc_t, pid) == PROC_PID_OFF, "proc pid off");
_Static_assert(__builtin_offsetof(proc_t, fsbase) == PROC_FSBASE_OFF, "proc fsbase off");
_Static_assert(sizeof(proc_t) == PROC_T_SIZE, "proc size");
_Static_assert(PROC_CWD_LEN == RAMDISK_FNAME_LEN, "proc cwd len");
/* The AP stub loads the GDT with the SMP limit; it must cover one TSS
 * descriptor (two slots) per CPU past the 5 stage-2 entries. */
_Static_assert((5 + 2 * MAX_CPUS) * 8 == GDT64_SMP_BYTES, "GDT SMP size");

/* ---- TSS (one per CPU) ----
 *
 * Every CPU that runs ring-3 code needs a private TSS: a timer tick that
 * preempts ring 3 switches to TSS.rsp0, so two CPUs sharing one TSS would
 * run their ISRs on the same stack.  The runtime GDT grows from 7 entries
 * (5 from stage 2 + 1 TSS descriptor of 2 slots) to 5 + 2*MAX_CPUS
 * entries; CPU 0 keeps selector 0x28 exactly as before.  The GDT lives at
 * 0x8000 with 4 KB reserved up to stage 2 at 0x9000, so 21 entries
 * (168 bytes) fit with room to spare. */
typedef struct __attribute__((packed)) {
    uint32_t res0;
    uint64_t rsp0, rsp1, rsp2;
    uint64_t res1;
    uint64_t ist1, ist2, ist3, ist4, ist5, ist6, ist7;
    uint64_t res2;
    uint16_t res3;
    uint16_t iopb;
} tss_t;
static tss_t the_tss[MAX_CPUS] __attribute__((aligned(16)));
/* Private ring-3 preempt stacks, one per CPU (8 KB each). */
static char tss_kstack[MAX_CPUS][8192] __attribute__((aligned(16)));
/* Private NMI stacks (TSS.ist1), one per CPU: the TLB shootdown NMI may
 * land in the syscall entry window, still on the user stack. */
#define NMI_IST_STACK_SZ 1024
#define NMI_VECTOR       2
#define NMI_IST_SLOT     1
static char nmi_ist_stack[MAX_CPUS][NMI_IST_STACK_SZ] __attribute__((aligned(16)));
/* Per-CPU idle stacks: a park into the idle context re-enters
 * smp_ap_idle_loop here (idle_proc ctx.rsp points at the top). */
static char ap_idle_stack[MAX_CPUS][4096] __attribute__((aligned(16)));
proc_t ap_idle_proc[MAX_CPUS];
volatile unsigned long smp_dispatches[MAX_CPUS];
volatile unsigned long smp_idle_polls[MAX_CPUS];
/* Per-CPU idle ticks at 100 Hz: isr_dispatch bumps the current CPU's
 * slot whenever the tick arrives with current_pid == -1 (the per-CPU
 * idle context). Sibling of smp_idle_polls, which counts idle-loop
 * passes instead of time; the MINFO cpu selector reports the sum so
 * ring 3 can compute busy percent between two reads. Increment-only,
 * read without a lock like the other ISR counters. */
volatile unsigned long cpu_idle_ticks[MAX_CPUS];
static volatile int ser_e_reported;

/* ---- IDT ---- */
typedef struct __attribute__((packed)) {
    uint16_t off_lo; uint16_t sel; uint8_t ist; uint8_t type_attr;
    uint16_t off_mid; uint32_t off_hi; uint32_t zero;
} idt_entry_t;
static idt_entry_t idt[256] __attribute__((aligned(16)));

/* Exported IDTR for APs to load during SMP bring-up.  Filled by idt_init(). */
idtr_t bsp_idtr;

extern void *isr_stub_table[];

/* ---- Kernel stack pool ---- */
#define KSTACK_SZ      (16*1024)
static char kstack_pool[MAX_PROCS][KSTACK_SZ] __attribute__((aligned(16)));
static int kstack_used[MAX_PROCS];  /* 0 = free, 1 = in use */

/* ---- Kernel-stack canary + high-water diagnostic ----
 * A slot is painted with KSTACK_PAINT at claim time with a KSTACK_CANARY
 * word at its very bottom. kstack_report() scans for the deepest
 * clobbered word: the high-water mark shows how close a stack came to
 * overflowing, and a dead canary proves an overflow already happened
 * (a stack that overruns writes into its neighbour's slot, the classic
 * "address touched by someone else" corruption). Paint cost is at
 * allocation rate only, never in the ISR path; the report is fail-closed
 * (a dead canary prints OVERFLOW, never a forged number). */
#define KSTACK_PAINT   0xA5A5A5A5A5A5A5A5ULL
#define KSTACK_CANARY  0x4B535441434B3735ULL

static void kstack_paint(uint64_t top, unsigned long size) {
    unsigned long long *p = (unsigned long long *)(top - size);
    unsigned long n = size / 8;
    unsigned long i;
    for (i = 1; i < n; i++) p[i] = (unsigned long long)KSTACK_PAINT;
    p[0] = (unsigned long long)KSTACK_CANARY;
}

/* 0 = intact (used_out = high-water bytes), -1 = canary dead. */
static int kstack_usage(uint64_t top, unsigned long size,
                        unsigned long *used_out) {
    unsigned long long *p = (unsigned long long *)(top - size);
    unsigned long n = size / 8;
    unsigned long i;
    if (p[0] != (unsigned long long)KSTACK_CANARY) {
        *used_out = size;
        return -1;
    }
    for (i = 1; i < n; i++)
        if (p[i] != (unsigned long long)KSTACK_PAINT) break;
    *used_out = (i >= n) ? 0 : (unsigned long)(top - (uint64_t)&p[i]);
    return 0;
}

/* pid of a live process still standing on the stack slot ending at top
 * (its kernel stack, or the stack its open syscall entered on), -1 when
 * none: a slot is free only when nobody can resume on it. */
/* 1 when v is the end of a kstack_pool slot (a kernel stack top). */
static int kstack_is_slot_end(uint64_t v) {
    unsigned long off;
    if (v <= (uint64_t)(unsigned long)kstack_pool) return 0;
    off = (unsigned long)((char *)v - (char *)kstack_pool);
    return off % KSTACK_SZ == 0 && off / KSTACK_SZ <= MAX_PROCS;
}

/* The stack slot process j stands on: PCB.kstack between syscalls, the
 * entry's saved top while a syscall is open (the entry parked the user
 * rsp in PCB.kstack). 0 when j has no stack (a slot being created). */
static uint64_t kstack_of(int j) {
    uint64_t k = procs[j].kstack;
    if (k == 0) return 0;
    if (kstack_is_slot_end(k)) return k;
    return (uint64_t)sc_top_save[j];
}

static int kstack_owner(uint64_t top) {
    int j;
    for (j = 0; j < MAX_PROCS; j++) {
        if (procs[j].state == PROC_FREE) continue;
        if (kstack_of(j) == top) return j;
    }
    return -1;
}

/* Serial-only stack census for the exception dump: every pool slot in
 * use, its owner and high-water mark, and "CANARY DEAD" when its bottom
 * word was overwritten (an overflow into the slot below). A kernel stack
 * overflow corrupts the neighbouring slot's saved frames, which surface
 * later as another process returning to user space with garbage
 * registers; this names the overflowing slot at the moment it matters. */
static void kstack_scan_serial(void) {
    static const char digits[] = "0123456789abcdef";
    int i;
    serial_puts("  kslots:");
    for (i = 0; i < MAX_PROCS; i++) {
        uint64_t top = (uint64_t)&kstack_pool[i][KSTACK_SZ];
        unsigned long used = 0;
        char h[8];
        int k, pid = -1, j;
        if (!kstack_used[i]) continue;
        for (j = 0; j < MAX_PROCS; j++)
            if (procs[j].state != PROC_FREE && kstack_of(j) == top) { pid = j; break; }
        serial_puts(" [");
        h[0] = digits[(i / 10) % 10]; h[1] = digits[i % 10]; h[2] = 0;
        serial_puts(h);
        serial_puts(" pid ");
        if (pid < 0) serial_puts("-");
        else { h[0] = digits[(pid / 10) % 10]; h[1] = digits[pid % 10]; h[2] = 0; serial_puts(h); }
        if (kstack_usage(top, KSTACK_SZ, &used) != 0) {
            serial_puts(" CANARY DEAD]");
            continue;
        }
        serial_puts(" used ");
        for (k = 4; k >= 0; k--) { h[k] = digits[used % 10]; used /= 10; }
        h[5] = 0;
        serial_puts(h);
        serial_puts("]");
    }
    serial_puts("\n");
}

static uint64_t alloc_kstack(void) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        uint64_t top = (uint64_t)&kstack_pool[i][KSTACK_SZ];
        int owner;
        if (kstack_used[i]) continue;
        owner = kstack_owner(top);
        if (owner >= 0) {
            kstack_used[i] = 1;
            kprintf("kstack: slot %d freed while pid %d still uses it; kept reserved\n",
                    i, owner);
            continue;
        }
        kstack_used[i] = 1;
        kstack_paint(top, KSTACK_SZ);
        return top;
    }
    return 0;
}

/* top is the END of its slot (&kstack_pool[i][KSTACK_SZ], what
 * alloc_kstack hands out), so the slot index is one less than the
 * quotient. The old (top - pool) / KSTACK_SZ freed slot i+1 instead of i:
 * every reap leaked its own stack and released a neighbour that could
 * still be live (two procs on one kernel stack). Anything that is not
 * exactly a slot end is ignored, never freed. */
static int free_kstack(uint64_t top) {
    unsigned long off;
    int idx;
    if (!top) return 0;
    if (top <= (uint64_t)(unsigned long)kstack_pool) return 0;
    off = (unsigned long)((char *)top - (char *)kstack_pool);
    if (off % KSTACK_SZ != 0) return 0;
    idx = (int)(off / KSTACK_SZ) - 1;
    if (idx < 0 || idx >= MAX_PROCS) return 0;
    kstack_used[idx] = 0;
    return 1;
}

/* ---- Per-thread FPU/SSE state (Phase 0.1, ADR-0014) ----
 * The switch asm (ctx_sw.S) saves GPRs only; without an FPU image two
 * float-heavy threads corrupt each other's XMM/x87 registers on every
 * preempt. Each proc owns a 512-byte fxsave area (heap, 16-aligned by
 * the dlmalloc contract, so fxsave never #GPs on alignment).
 * A fresh image is explicit zeros plus the default MXCSR (0x1F80, all
 * exceptions masked): fxsave-capturing the live registers at create
 * time would inherit whoever ran last, and an all-zero MXCSR would
 * unmask every exception for the new thread. */
static inline void fpu_save_to(void *area) {
    __asm__ volatile("fxsave (%0)" :: "r"(area) : "memory");
}

static inline void fpu_restore_from(void *area) {
    __asm__ volatile("fxrstor (%0)" :: "r"(area) : "memory");
}

static void *fpu_alloc_clean(void) {
    unsigned char *a = (unsigned char *)kmalloc(FPU_SAVE_SZ);
    unsigned i;
    if (!a) return 0;
    for (i = 0; i < FPU_SAVE_SZ; i++) a[i] = 0;
    /* Architectural default state (what fninit establishes): x87
     * control 0x037F (extended precision, all exceptions masked),
     * MXCSR 0x1F80, and an empty register stack. In the fxsave image
     * the tag byte has one bit per register, set when it is in use, so
     * empty is the zero already there. 0xFF marks all eight full: a
     * real processor then answers the first long double load with NaN
     * (stack overflow), which plain emulation does not check. */
    a[0] = 0x7F; a[1] = 0x03;
    a[FPU_MXCSR_OFF] = (unsigned char)(FPU_MXCSR_DEFAULT & 0xFF);
    a[FPU_MXCSR_OFF + 1] = (unsigned char)((FPU_MXCSR_DEFAULT >> 8) & 0xFF);
    return a;
}

static void fpu_free_proc(proc_t *p) {
    if (p->fpu_save) { kfree(p->fpu_save); p->fpu_save = 0; }
}

/* Per-process VMA contexts (vma.h contract; defined here so vma.c stays
 * host-testable). A private pool is VMA_MAX nodes from the kernel heap. */
vma_ctx_t *vma_ctx_alloc(void) {
    vma_ctx_t *c = (vma_ctx_t *)kmalloc(sizeof(vma_ctx_t));
    vma_node_t *pool;
    if (!c) return 0;
    pool = (vma_node_t *)kmalloc((unsigned long)VMA_MAX * sizeof(vma_node_t));
    if (!pool) { kfree(c); return 0; }
    vma_ctx_init(c, pool);
    return c;
}

void vma_ctx_free(vma_ctx_t *c) {
    if (!c || c == &vma_legacy) return;
    if (c->pool && c->pool != vma_pool) kfree(c->pool);
    kfree(c);
}

/* Deep-copy a VMA context for fork: the child owns its nodes, so
 * parent and child mmap/munmap never corrupt each other the way a
 * shared pointer would. Node links are pool-relative in the source
 * and rebased onto the fresh pool; anything unrebasable fails the
 * copy (fail closed, fork refuses) instead of forging pointers. */
/* Name the link a fork could not rebase: a node pointer outside the
 * source pool means the tree was mutated through another view. */
static void vma_copy_report(const char *field, int idx, const void *ptr,
        const vma_ctx_t *src) {
    kprintf("vma: fork copy refused, %s of node %d = %p outside pool %p+%d (nil %p)\n",
            field, idx, ptr, (const void *)src->pool, VMA_MAX, (const void *)&src->nil);
}

static vma_ctx_t *vma_ctx_copy(vma_ctx_t *src) {
    vma_ctx_t *dst;
    int i;
    if (!src || src == &vma_legacy) return 0;
    vma_ctx_save(src);
    dst = vma_ctx_alloc();
    if (!dst) return 0;
    for (i = 0; i < src->pool_n && i < VMA_MAX; i++)
        dst->pool[i] = src->pool[i];
    dst->pool_n = src->pool_n;
    dst->nil = src->nil;
    dst->nil.left = dst->nil.right = dst->nil.parent = &dst->nil;
    for (i = 0; i < dst->pool_n; i++) {
        vma_node_t *sn = &src->pool[i];
        vma_node_t *dn = &dst->pool[i];
        if (sn->left == &src->nil) dn->left = &dst->nil;
        else if (sn->left >= src->pool && sn->left < src->pool + VMA_MAX)
            dn->left = &dst->pool[sn->left - src->pool];
        else { vma_copy_report("left", i, sn->left, src); vma_ctx_free(dst); return 0; }
        if (sn->right == &src->nil) dn->right = &dst->nil;
        else if (sn->right >= src->pool && sn->right < src->pool + VMA_MAX)
            dn->right = &dst->pool[sn->right - src->pool];
        else { vma_copy_report("right", i, sn->right, src); vma_ctx_free(dst); return 0; }
        if (sn->parent == &src->nil) dn->parent = &dst->nil;
        else if (sn->parent >= src->pool && sn->parent < src->pool + VMA_MAX)
            dn->parent = &dst->pool[sn->parent - src->pool];
        else { vma_copy_report("parent", i, sn->parent, src); vma_ctx_free(dst); return 0; }
    }
    if (src->live == &src->nil) dst->live = &dst->nil;
    else if (src->live >= src->pool && src->live < src->pool + VMA_MAX)
        dst->live = &dst->pool[src->live - src->pool];
    else { vma_copy_report("live root", -1, src->live, src); vma_ctx_free(dst); return 0; }
    if (src->free == &src->nil) dst->free = &dst->nil;
    else if (src->free >= src->pool && src->free < src->pool + VMA_MAX)
        dst->free = &dst->pool[src->free - src->pool];
    else { vma_copy_report("free root", -1, src->free, src); vma_ctx_free(dst); return 0; }
    if (!src->mru) dst->mru = 0;
    else if (src->mru >= src->pool && src->mru < src->pool + VMA_MAX)
        dst->mru = &dst->pool[src->mru - src->pool];
    else { vma_copy_report("mru", -1, src->mru, src); vma_ctx_free(dst); return 0; }
    dst->mru_base = src->mru_base;
    if (!src->spare) dst->spare = 0;
    else if (src->spare >= src->pool && src->spare < src->pool + VMA_MAX)
        dst->spare = &dst->pool[src->spare - src->pool];
    else { vma_copy_report("spare", -1, src->spare, src); vma_ctx_free(dst); return 0; }
    {
        vma_node_t *stack[64];
        int sp = 0;
        vma_node_t *x = dst->live;
        while (x != &dst->nil || sp > 0) {
            while (x != &dst->nil) {
                if (sp < 64) stack[sp++] = x;
                x = x->left;
            }
            x = stack[--sp];
            if (x->f_file && x->f_ino >= 0) {
                unsigned long va;
                unsigned long end = x->base + x->len;
                if (end >= x->base) {
                    for (va = x->base; va < end; va += 0x1000) {
                        unsigned idx =
                            (unsigned)((x->f_off + (va - x->base)) /
                                0x1000UL);
                        unsigned long phys =
                            mm_file_page_phys(0, va);
                        if (phys) pcache_ref_if(x->f_ino, idx, phys);
                    }
                }
            }
            x = x->right;
        }
    }
    return dst;
}

static int vma_owned(proc_t *p) {
    return p && p->vma && p->vma != &vma_legacy &&
           !(p->clone_flags & CLONE_VM);
}

/* Rebind the global VMA view alongside the brk/mmap view. Callers already
 * hold sched_lock (+mm_lock at the swap sites); the bind itself is a few
 * stores. Shared (VM/legacy) contexts make this a semantic no-op. */
static void vma_save_proc(proc_t *p) {
    if (p && p->vma) vma_ctx_save(p->vma);
}

static void vma_load_proc(proc_t *p) {
    if (p && p->vma) vma_ctx_bind(p->vma);
}

/* The address-space owner whose view the globals currently hold; set
 * by mm_view_enter, cleared when that slot is reaped. */
static proc_t *mm_view_holder;

/* The process whose brk/mmap/VMA view an address space lives in: p itself
 * unless p is a CLONE_VM thread, then the non-CLONE_VM process sharing its
 * VMA context (the context is the address space's identity; a pid-0 run's
 * page tables are not recorded in procs[0], so CR3 cannot tell). Threads
 * of the legacy window belong to pid 0. A thread whose owner is gone
 * shares the held view when it is its own, else keeps its copies. */
static proc_t *mm_owner(proc_t *p) {
    int i;
    if (!p || !(p->clone_flags & CLONE_VM)) return p;
    if (p->vma == &vma_legacy && procs[0].vma == &vma_legacy) return &procs[0];
    for (i = 0; i < MAX_PROCS; i++) {
        proc_t *q = &procs[i];
        if (q == p || q->state == PROC_FREE) continue;
        if (q->clone_flags & CLONE_VM) continue;
        if (q->vma && q->vma == p->vma) return q;
    }
    if (mm_view_holder && mm_view_holder->vma == p->vma) return mm_view_holder;
    return p;
}

/* Make the globals describe nxt's address space before nxt runs, from any
 * entry path (a switch, the timer, or the idle loop claiming after the
 * running process died, where there is no outgoing process to name). A
 * task of the address space already held keeps the view; any other saves
 * it into its holder and loads the new owner's, so a thread scheduled
 * after an unrelated process, or a parent resumed from idle after its
 * child died, never allocates from someone else's view. Callers hold
 * sched_lock and mm_lock. */
static void mm_view_enter(proc_t *nxt) {
    proc_t *no = mm_owner(nxt);
    proc_t *ho = mm_view_holder;
    if (!no || no == ho) return;
    if (ho && ho->state != PROC_FREE) {
        ho->brk = g_brk;
        ho->brk_limit = g_brk_limit;
        ho->mmap_cur = user_mmap_cur;
        kmemcpy(ho->cwd, fs_cwd, PROC_CWD_LEN);
        vma_save_proc(ho);
    }
    g_brk = no->brk;
    g_brk_limit = no->brk_limit;
    user_mmap_cur = no->mmap_cur;
    kmemcpy(fs_cwd, no->cwd, PROC_CWD_LEN);
    vma_load_proc(no);
    mm_view_holder = no;
}

/** Docstring: Flush the live fs_cwd into the address-space owner before
 * creating a child, since cwd edits happen in the global view between
 * context switches. Caller holds sched_lock. */
static void cwd_sync_current_locked(void) {
    proc_t *cur;
    proc_t *own;
    if (current_pid < 0 || current_pid >= MAX_PROCS) return;
    cur = &procs[current_pid];
    if (cur->state == PROC_FREE) return;
    own = mm_owner(cur);
    if (own) kmemcpy(own->cwd, fs_cwd, PROC_CWD_LEN);
}

/* The running process installed a fresh view itself (execve, spawn
 * restore): it is the holder from now on. */
void mm_view_claim_current(void) {
    mm_view_holder = mm_owner(proc_get(current_pid));
}

/* Serial-observable stack health: per-proc high-water marks plus the
 * legacy 32 KB syscall stack, ending in `kstack: ok` or
 * `kstack: OVERFLOW`. The shell `kstack` builtin calls this. */
void kstack_report(void) {
    int i, bad = 0;
    unsigned leg_sz = (unsigned)(SYS_KSTK_TOP - SYS_KSTK_BASE);
    for (i = 0; i < MAX_PROCS; i++) {
        unsigned long used = 0;
        unsigned size;
        int rc;
        uint64_t top;
        if (procs[i].state == PROC_FREE) continue;
        top = procs[i].kstack;
        if (top >= SYS_KSTK_BASE && top <= SYS_KSTK_TOP) {
            size = leg_sz;
        } else if (top >= (uint64_t)kstack_pool &&
                   top <= (uint64_t)&kstack_pool[MAX_PROCS][0]) {
            size = KSTACK_SZ;
        } else {
            kprintf("  pid=%d (%s) stack foreign top=0x%lx\n",
                    i, procs[i].name, (unsigned long)top);
            continue;
        }
        rc = kstack_usage(top, size, &used);
        if (rc != 0) bad = 1;
        kprintf("  pid=%d (%s) used=%lu/%u%s\n", i, procs[i].name, used,
                size, rc != 0 ? " OVERFLOW" : "");
    }
    {
        unsigned long used = 0;
        int rc = kstack_usage(SYS_KSTK_TOP, leg_sz, &used);
        if (rc != 0) bad = 1;
        kprintf("  legacy used=%lu/%u%s\n", used, leg_sz,
                rc != 0 ? " OVERFLOW" : "");
    }
    kprintf("kstack: %s\n", bad ? "OVERFLOW" : "ok");
}

/* `schedtop` -- one screenful of scheduler state: uptime from the 100 Hz
 * tick, per-CPU current pid, then one row per live proc (thread group,
 * thread/process flag, state, nice, virtual runtime, consumed ticks).
 * Threads are CLONE_VM procs sharing an address space: the T/P column
 * names them, and tgid is the lowest pid sharing the same VMA view
 * (the group leader), so `thdemo`'s ten threads read as one group with
 * ten per-thread tick counters. Snapshot under sched_lock, print
 * after release so console I/O never runs with the scheduler held. */
void schedtop_report(void) {
    struct stop_row { int pid; int tgid; int is_thr; int ppid; int state; int nice;
        unsigned long vruntime; unsigned long ticks; char name[32]; };
    /* Heap snapshot, never stack: 64 rows are 4 KB and this diagnostic
     * must not eat a quarter of a 16 KB slot (see the stack discipline
     * contract in CLAUDE.md). Fail-closed on OOM. */
    struct stop_row *snap = (struct stop_row *)kmalloc(sizeof(struct stop_row) * MAX_PROCS);
    int cpu_cur[MAX_CPUS];
    int n = 0, i, c;
    unsigned long up;
    if (!snap) { kprintf("schedtop: out of memory\n"); return; }
    kmemset(snap, 0, sizeof(struct stop_row) * MAX_PROCS);
    spin_lock(&sched_lock);
    up = (unsigned long)(sys_ticks / 100);
    for (c = 0; c < cpu_count && c < MAX_CPUS; c++)
        cpu_cur[c] = cpus[c].cur_pid;
    for (i = 0; i < MAX_PROCS && n < MAX_PROCS; i++) {
        int k, j;
        if (procs[i].state == PROC_FREE) continue;
        snap[n].pid = procs[i].pid;
        snap[n].tgid = procs[i].pid;
        snap[n].is_thr = (procs[i].clone_flags & CLONE_VM) ? 1 : 0;
        /* Thread-group leader: lowest live pid sharing this VMA view.
         * A process is its own group; threads collapse onto the
         * leader, so per-thread ticks stay attributable per group. */
        for (j = 0; j < MAX_PROCS; j++) {
            if (procs[j].state == PROC_FREE) continue;
            if (procs[j].vma != procs[i].vma) continue;
            if (procs[j].pid < snap[n].tgid) snap[n].tgid = procs[j].pid;
        }
        snap[n].ppid = procs[i].parent_pid;
        snap[n].state = procs[i].state;
        snap[n].nice = procs[i].nice;
        snap[n].vruntime = procs[i].vruntime;
        snap[n].ticks = procs[i].cpu_ticks;
        for (k = 0; k < 31 && procs[i].name[k]; k++)
            snap[n].name[k] = procs[i].name[k];
        snap[n].name[k] = 0;
        n++;
    }
    spin_unlock(&sched_lock);
    kprintf("schedtop: up %lus ticks %lu cpus %d\n",
            up, (unsigned long)sys_ticks, cpu_count);
    for (c = 0; c < cpu_count && c < MAX_CPUS; c++)
        kprintf("  cpu%d cur=%d dispatched=%lu polls=%lu\n",
                c, cpu_cur[c], smp_dispatches[c], smp_idle_polls[c]);
    kprintf("  pid  tgid T/P ppid state nice vruntime ticks name\n");
    for (i = 0; i < n; i++) {
        const char *st = "?";
        if (snap[i].state == PROC_READY) st = "ready";
        else if (snap[i].state == PROC_RUNNING) st = "run";
        else if (snap[i].state == PROC_BLOCKED) st = "wait";
        else if (snap[i].state == PROC_ZOMBIE) st = "done";
        else if (snap[i].state == PROC_SWITCHING) st = "spawn";
        kprintf("  %-4d %-4d %s  %-4d %-5s %-4d %-8lu %-5lu %s\n",
                snap[i].pid, snap[i].tgid, snap[i].is_thr ? "T" : "P",
                snap[i].ppid, st, snap[i].nice,
                snap[i].vruntime, snap[i].ticks, snap[i].name);
    }
    if (!n) kprintf("  (no processes)\n");
    kfree(snap);
}

/* `irqstat` -- interrupt arrivals per source. Timer ticks come from
 * sys_ticks (PIT 100 Hz on the BSP, broadcast as IPIs to APs); kbd/mouse/
 * sb16 are counted at the top of their isr_dispatch arms. NIC and audio
 * queue health ride along from net/sb16 counters so one screen answers
 * "is the hardware talking and is the guest keeping up". */
void irqstat_report(void) {
    unsigned int txf = 0, rxf = 0;
    sb16_counters_t sc;
    extern void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);
    extern unsigned int net_rx_dropped;
    net_counters(&txf, &rxf);
    sb16_counters(&sc);
    kprintf("irqstat: timer=%lu kbd=%lu mouse=%lu sb16=%lu bad_gs=%u\n",
            (unsigned long)sys_ticks,
            isr_cnt_kbd, isr_cnt_mouse, isr_cnt_sb16, smp_dbg_bad_gs);
    kprintf("irqstat: net tx=%u rx=%u drop=%u sb16 sub=%lu drop=%lu gfx=%lu\n",
            txf, rxf, net_rx_dropped, sc.submits, sc.drops,
            gfx_frames_composited);
}

/* In-OS debugger helpers for `gdb <op>`. This is NOT a remote stub: the
 * serial console is the shell's, so an RSP server here would fight the
 * prompt for every byte. Full register-level debugging stays on the QEMU
 * gdb stub (`make gdb`, then `target remote :1234` from the host). These
 * helpers are the serial-observable half: process contexts, stacks and a
 * bounded memory hexdump, all fail-closed on bad pids/addresses. */
void gdb_regs_report(int pid) {
    proc_t *p;
    if (pid < 0 || pid >= MAX_PROCS || procs[pid].state == PROC_FREE) {
        kprintf("gdb: pid %d: no such process (see ps)\n", pid);
        return;
    }
    p = &procs[pid];
    if (pid == current_pid) {
        /* The running context has no parked frame: its registers ARE the
         * live stack. Sample what the ISA lets us read without a trap
         * (rsp, rflags, rip-as-return-address, cr3) and say so. GPRs are
         * clobbered by this very call path, so printing them would be a
         * forged number; they are only truthful for preempted pids. */
        unsigned long rsp, rfl, cr3;
        unsigned long rip = (unsigned long)__builtin_return_address(0);
        __asm__ volatile("mov %%rsp, %0" : "=r"(rsp));
        __asm__ volatile("pushfq; pop %0" : "=r"(rfl));
        __asm__ volatile("mov %%cr3, %0" : "=r"(cr3));
        kprintf("gdb: pid=%d (%s) state=%d LIVE (sampled now)\n",
                p->pid, p->name, p->state);
        kprintf("gdb: rip=0x%lx rsp=0x%lx rflags=0x%lx cr3=0x%lx kstack=0x%lx\n",
                rip, rsp, rfl, cr3, (unsigned long)p->kstack);
        kprintf("gdb: gprs not shown: live gprs are clobbered by this call\n");
        return;
    }
    kprintf("gdb: pid=%d (%s) state=%d cr3=0x%lx\n",
            p->pid, p->name, p->state, (unsigned long)p->ctx.cr3);
    kprintf("gdb: rip=0x%lx rsp=0x%lx rflags=0x%lx rax=0x%lx rbx=0x%lx\n",
            (unsigned long)p->ctx.rip, (unsigned long)p->ctx.rsp,
            (unsigned long)p->ctx.rflags, (unsigned long)p->ctx.rax,
            (unsigned long)p->ctx.rbx);
    kprintf("gdb: rcx=0x%lx rdx=0x%lx rsi=0x%lx rdi=0x%lx rbp=0x%lx\n",
            (unsigned long)p->ctx.rcx, (unsigned long)p->ctx.rdx,
            (unsigned long)p->ctx.rsi, (unsigned long)p->ctx.rdi,
            (unsigned long)p->ctx.rbp);
    kprintf("gdb: r8=0x%lx r9=0x%lx r10=0x%lx r11=0x%lx r12=0x%lx\n",
            (unsigned long)p->ctx.r8, (unsigned long)p->ctx.r9,
            (unsigned long)p->ctx.r10, (unsigned long)p->ctx.r11,
            (unsigned long)p->ctx.r12);
    kprintf("gdb: r13=0x%lx r14=0x%lx r15=0x%lx kstack=0x%lx\n",
            (unsigned long)p->ctx.r13, (unsigned long)p->ctx.r14,
            (unsigned long)p->ctx.r15, (unsigned long)p->kstack);
}

void gdb_dump_report(unsigned long addr, unsigned long len) {
    unsigned long i, j;
    const unsigned char *p;
    if (len == 0 || len > 256) {
        kprintf("gdb: dump length 1..256 (got %lu)\n", len);
        return;
    }
    p = (const unsigned char *)addr;
    for (i = 0; i < len; i += 16) {
        kprintf("gdb: 0x%lx:", addr + i);
        for (j = 0; j < 16 && i + j < len; j++)
            kprintf(" %02x", p[i + j]);
        kprintf("\n");
    }
}

/* Kernel page tables every idle context runs on, captured in sched_init.
 * A park into the idle context must never keep the outgoing thread's CR3:
 * when that thread's process dies its tables are freed and reused, and a
 * CPU idling on them fetched kernel code through garbage until it
 * double-faulted and the machine reset (an AP after a FreeDom crash, the
 * next launch rebooted with no panic screen). */
static uint64_t sched_idle_cr3;

/* 1 when cpu's idle context runs on the kernel tables (the `smp` builtin
 * reports it as idle_cr3=kernel|stale). */
int sched_idle_on_kernel_cr3(int cpu) {
    if (cpu < 0 || cpu >= MAX_CPUS) return 0;
    return ap_idle_proc[cpu].ctx.cr3 == sched_idle_cr3;
}

/* ---- Trap frame (must match isr_stubs.S) ---- */
typedef struct {
    uint64_t rax, rbx, rcx, rdx, rsi, rdi, rbp;
    uint64_t r8, r9, r10, r11, r12, r13, r14, r15;
    uint64_t rip, cs, rflags, rsp, ss;
    uint64_t vector, errcode;
} trap_frame_t;

/* Parked trap frames for preempted ring-3 contexts, one slot per pid.
 * The ISR copies the preempted frame here (never onto a live stack: the
 * TSS stack is reused by the next tick and a thread's own kstack may be
 * mid-syscall), points ctx at the copy and resumes it later through
 * resume_iretq + iretq.  Dedicated slots mean parking can never clobber
 * live kernel state. */
static trap_frame_t isr_park[MAX_PROCS];

/* ---- IDT init ---- */
static void idt_set(int vec, void (*h)(void)) {
    uint64_t a = (uint64_t)h;
    idt[vec].off_lo = a & 0xFFFF;
    idt[vec].sel = GDT64_CODE_SEL;
    idt[vec].ist = 0;
    idt[vec].type_attr = 0x8E;
    idt[vec].off_mid = (a >> 16) & 0xFFFF;
    idt[vec].off_hi = (a >> 32) & 0xFFFFFFFF;
    idt[vec].zero = 0;
}

static void idt_init(void) {
    kmemset(idt, 0, sizeof(idt));
    int i;
    for (i = 0; i < 256; i++)
        if (isr_stub_table[i])
            idt_set(i, (void(*)(void))isr_stub_table[i]);
    /* NMI is the TLB shootdown (kernel/mm/tlb.c): its own gate, its own
     * IST stack, never the trap-frame path. */
    idt_set(NMI_VECTOR, tlb_nmi_entry);
    idt[NMI_VECTOR].ist = NMI_IST_SLOT;
    bsp_idtr.limit = sizeof(idt) - 1;
    bsp_idtr.base = (uint64_t)&idt;
    __asm__ volatile("lidt %0" :: "m"(bsp_idtr));
}

/* ---- PIC ---- */
static void pic_init(void) {
    /* Drain the i8042 output buffer before touching the masks.  SeaBIOS
     * probes the PS/2 mouse before our boot sector runs, and the command
     * ACKs it left behind (0xFA bytes) would otherwise enter the IRQ12
     * 4-byte phase machine below: two strays shift every later packet by
     * two, sticking the buttons (a left press reads back as bit 1) and
     * warping motion, permanently.  0xFA has bit 3 set, so the phase-0
     * guard cannot reject it; only a flush at init keeps the framing. */
    {
        int i;
        for (i = 0; i < 256; i++) {
            unsigned char st;
            st = hal_inb(HAL_PS2_STATUS);
            if (!(st & HAL_PS2_OBF_FULL)) break;
            unsigned char d;
            d = hal_inb(HAL_PS2_DATA);
            (void)d;
        }
    }
    hal_outb(HAL_PIC1_CMD, 0x11); hal_outb(HAL_PIC2_CMD, 0x11);
    hal_outb(HAL_PIC1_DATA, 0x20); hal_outb(HAL_PIC2_DATA, 0x28);
    hal_outb(HAL_PIC1_DATA, 0x04); hal_outb(HAL_PIC2_DATA, 0x02);
    hal_outb(HAL_PIC1_DATA, 0x01); hal_outb(HAL_PIC2_DATA, 0x01);
    /* Master: unmask IRQ0 (timer) + IRQ1 (keyboard) + IRQ2 (cascade) +
     * IRQ4 (COM1 receive, only to end a halt) +
     * IRQ5 (Sound Blaster 16 DMA done).  In the mask register a bit set
     * means masked, so 0xC8 masks only IRQ3, IRQ6 and IRQ7.  Masking IRQ5
     * here starves the SB16 completion interrupt and leaves audio on the
     * timer watchdog alone (audible as jitter); keep it unmasked. */
    hal_outb(HAL_PIC1_DATA, 0xC8);
    /* Slave: unmask IRQ12 (mouse) only. 0xEF = ~bit4. */
    hal_outb(HAL_PIC2_DATA, 0xEF);
}

/* ---- PIT channel 0: 100 Hz ---- */
static void pit_init(void) {
    hal_outb(HAL_PIT_CMD, 0x34);
    int d = 1193182 / 100;
    hal_outb(HAL_PIT_CH0, d & 0xFF);
    hal_outb(HAL_PIT_CH0, (d >> 8) & 0xFF);
}

static void pic_eoi(int irq) {
    hal_pic_eoi(irq);
}

/* ---- TSS + GDT expansion (one descriptor per CPU) ---- */
static uint8_t tss_gdtr_buf[10] __attribute__((aligned(2)));

static void tss_write_desc(int cpu) {
    uint64_t base = (uint64_t)&the_tss[cpu];
    uint32_t limit = sizeof(the_tss[cpu]) - 1;
    uint8_t *gdt = (uint8_t *)GDT64_ADDR;

    /* TSS descriptor at GDT slot 5 + 2*cpu (16 bytes, two slots).
     * Access 0x89: Present=1, DPL=0, S=0, Type=9 (available 64-bit TSS).
     * Flags 0x00: all reserved bits zero for TSS. */
    uint64_t lo = (uint64_t)(limit & 0xFFFF)
        | (((uint64_t)(base & 0xFFFFFF)) << 16)
        | (0x89ULL << 40)
        | (((uint64_t)(limit >> 16)) << 48);
    uint64_t hi = (uint64_t)(base >> 32);
    *(uint64_t *)(gdt + (5 + 2 * cpu) * 8) = lo;
    *(uint64_t *)(gdt + (5 + 2 * cpu) * 8 + 8) = hi;
}

static void tss_init(void) {
    int cpu;
    for (cpu = 0; cpu < MAX_CPUS; cpu++) {
        kmemset(&the_tss[cpu], 0, sizeof(the_tss[cpu]));
        the_tss[cpu].rsp0 = (uint64_t)&tss_kstack[cpu][8192];
        the_tss[cpu].ist1 = (uint64_t)&nmi_ist_stack[cpu][NMI_IST_STACK_SZ];
        the_tss[cpu].iopb = sizeof(the_tss[cpu]);
        tss_write_desc(cpu);
    }

    /* Pack GDTR manually: limit(16 LE) + base(64 LE) */
    uint16_t gdtr_lim = (5 + 2 * MAX_CPUS) * 8 - 1;
    uint64_t gdtr_base = GDT64_ADDR;
    tss_gdtr_buf[0] = gdtr_lim & 0xFF;
    tss_gdtr_buf[1] = (gdtr_lim >> 8) & 0xFF;
    tss_gdtr_buf[2] = gdtr_base & 0xFF;
    tss_gdtr_buf[3] = (gdtr_base >> 8) & 0xFF;
    tss_gdtr_buf[4] = (gdtr_base >> 16) & 0xFF;
    tss_gdtr_buf[5] = (gdtr_base >> 24) & 0xFF;
    tss_gdtr_buf[6] = (gdtr_base >> 32) & 0xFF;
    tss_gdtr_buf[7] = (gdtr_base >> 40) & 0xFF;
    tss_gdtr_buf[8] = (gdtr_base >> 48) & 0xFF;
    tss_gdtr_buf[9] = (gdtr_base >> 56) & 0xFF;

    __asm__ volatile("lgdt (%0)" : : "r"(tss_gdtr_buf) : "memory");
    __asm__ volatile("ltr %%ax" :: "a"((uint16_t)0x28) : "memory");
}

/* Load this AP's task register.  The BSP wrote every descriptor in
 * tss_init before the APs were woken, so the AP only points its TR at
 * its own slot; its ring-3 preempts then land on its private rsp0
 * stack instead of the BSP's. */
void tss_init_ap(int cpu) {
    uint16_t sel = TSS_SEL(cpu);
    __asm__ volatile("ltr %%ax" :: "a"(sel) : "memory");
}

/* ---- C dispatch from isr_common ---- */

/* Guards the shared g_brk/g_brk_limit/user_mmap_cur view and the VMA
 * trees against concurrent brk/mmap/munmap syscalls from threads on
 * different CPUs.  Defined in kernel/syscalls.c; always taken INSIDE
 * sched_lock (lock order: sched_lock -> mm_lock), never alone in the
 * scheduler paths. */
extern spinlock_t mm_lock;

/* Re-arm this CPU's SYSCALL swap target before entering next.
 * KGS must equal &cpus[cpu] whenever ring-3 code runs: a syscall entry
 * swaps GS with KGS, so a stale KGS hands the entry the wrong GS and
 * the cur_pid math reads garbage.  KGS goes stale whenever a GS=0
 * context (anything entered via k_exec_user) is inside a syscall
 * (entry swapped 0 in), and a context switch in that window would
 * otherwise propagate the stale value to the incoming thread. */
static inline void sched_rearm_kgs(void) {
    wrmsr(MSR_KERNEL_GS_BASE, (unsigned long)this_cpu());
}

/* Park a preempted context: the whole trap frame is copied to the
 * pid's dedicated slot and resumed later via resume_iretq + iretq.
 * This is uniform for ring 3 AND ring 0 preempts: resuming with a
 * plain iretq is correct for an interrupted ring-0 context too (the
 * kernel is compiled -mno-red-zone, and the 64-bit interrupt frame
 * always carries rsp/ss).  The older ring-0 path saved the ISR's own
 * return address as the resume point ("continue the ISR"), which
 * required the stranded ISR frame to stay intact on the interrupted
 * stack — under SMP, two CPUs can preempt the same thread at different
 * stack depths and a later resume lands on a clobbered frame. */
static void sched_save_preempt(proc_t *cur, trap_frame_t *frame,
                               int from_user) {
    (void)from_user;
    trap_frame_t *dst = &isr_park[cur->pid];
    kmemcpy(dst, frame, sizeof(trap_frame_t));
    /* The preempted thread's live FPU registers die with this ISR frame
     * unless they are parked now: the switch_to_notrap below restores
     * but never saves, and resume_iretq only pops GPRs. The same holds
     * for FSBASE (per-proc TLS): a thread preempted after arch_prctl
     * would otherwise resume with whatever base the next thread left
     * behind. GSBASE is deliberately untouched (live kernel per-CPU). */
    if (cur->fpu_save) fpu_save_to(cur->fpu_save);
    cur->fsbase = rdmsr(MSR_FSBASE);
    cur->ctx.rip = (uint64_t)resume_iretq;
    cur->ctx.rsp = (uint64_t)dst;
}

/* Fair-share scan with sched_lock HELD.  Returns a claimed (PROC_RUNNING)
 * pid or -1.  The filter restricts the pick: SCHED_PICK_VM is what APs run
 * (same CR3, no brk/mmap view switch, no TLB work), SCHED_PICK_ISOLATED is
 * what the BSP tick runs while an AP is idle, leaving the VM threads to it.
 * The two are opposites: the tick once asked for VM threads there, so on
 * any machine with an idle second CPU a background process never ran.
 * Boyscout fix for static round-robin starvation: every READY candidate is
 * compared by vruntime (plus nice bias), the minimum wins, and the winner
 * is charged one quantum weighted by its nice. A CPU-bound nice-0 task can
 * no longer starve an interactive nice--10 task; equal nice degrades to
 * round-robin order via the rotating start. */
static int sched_next_locked(int start, int filter) {
    int best = -1;
    unsigned long best_key = 0;
    int t;
    for (t = 0; t < MAX_PROCS; t++) {
        int cand = (start + 1 + t) % MAX_PROCS;
        unsigned long key;
        if (procs[cand].state != PROC_READY) continue;
        if (!sched_pick_allows(filter, (procs[cand].clone_flags & CLONE_VM) != 0)) continue;
        key = procs[cand].vruntime + (unsigned long)(procs[cand].nice + SCHED_NICE_OFFSET) * SCHED_NICE_MULT_KEY;
        if (best < 0 || key < best_key) { best = cand; best_key = key; }
    }
    if (best < 0) return -1;
    procs[best].state = PROC_RUNNING;
    procs[best].vruntime += SCHED_BASE_QUANTUM + (unsigned long)(procs[best].nice + SCHED_NICE_OFFSET) * SCHED_NICE_MULT_CHARGE;
    return best;
}
/* Set scheduling niceness for pid (-20..19, clamped). Returns 0 or -1. */
int sched_set_nice(int pid, int nice) {
    if (pid < 0 || pid >= MAX_PROCS) return -1;
    if (procs[pid].state == PROC_FREE) return -1;
    if (nice < NICE_MIN) nice = NICE_MIN;
    if (nice > NICE_MAX) nice = NICE_MAX;
    procs[pid].nice = nice;
    return 0;
}
/* Claim one READY thread for this CPU's idle loop (the AP only claims
 * CLONE_VM threads): marks it RUNNING under lock and installs it as the
 * CPU's current pid.  Returns the pid, or -1 when nothing is ready. */
static int smp_try_claim_hint(int pid, int vm_only) {
    irqflags_t flags;
    int claimed = -1;
    if (pid <= 0 || pid >= MAX_PROCS)
        return -1;
    spin_lock_irqsave(&sched_lock, &flags);
    if (procs[pid].state == PROC_READY &&
        (!vm_only || (procs[pid].clone_flags & CLONE_VM))) {
        procs[pid].state = PROC_RUNNING;
        this_cpu()->cur_pid = pid;
        claimed = pid;
    }
    spin_unlock_irqrestore(&sched_lock, flags);
    return claimed;
}

static int smp_claim_thread_v(int vm_only) {
    int me = this_cpu()->cpu_id;
    int tries;
    int pid;
    int from = -1;
    irqflags_t flags;
    if (vm_only) {
        for (tries = 0; tries < RQ_VALIDATE_ATTEMPTS; tries++) {
            pid = rq_pop_local(me);
            if (pid == WQ_NONE_HINT)
                break;
            if (smp_try_claim_hint(pid, 1) >= 0)
                return pid;
        }
        pid = rq_steal_once(me, &from);
        if (pid != WQ_NONE_HINT && smp_try_claim_hint(pid, 1) >= 0)
            return pid;
        rq_note_poll(me);
        if (!rq_should_rescan(me))
            return -1;
    }
    spin_lock_irqsave(&sched_lock, &flags);
    int next = sched_next_locked(this_cpu()->cur_pid, vm_only ? SCHED_PICK_VM : SCHED_PICK_ANY);
    if (next >= 0) {
        if (!vm_only) {
            irqflags_t mflags;
            spin_lock_irqsave(&mm_lock, &mflags);
            mm_view_enter(&procs[next]);
            spin_unlock_irqrestore(&mm_lock, mflags);
        }
        this_cpu()->cur_pid = next;
    }
    spin_unlock_irqrestore(&sched_lock, flags);
    return next;
}

/* AP idle loop: hlt until a CLONE_VM thread is ready, run it, repeat.
 * Entered once from smp_ap_entry on the AP stub stack; the first
 * switch_to out of here saves these registers into ap_idle_proc[cpu],
 * so every return to idle resumes this loop.
 *
 * Interrupts stay OFF from the claim through the switch: a LAPIC tick
 * landing in between would park this half-switched state over the
 * incoming thread's ctx.  Threads enter with their own rflags (IF=1);
 * a resume back to idle restores IF=0, so sti runs after every
 * switch_to return.  The hlt itself needs IF=1 to wake. */
void smp_ap_idle_loop(void) {
    /* The BSP's idle claims everything (it is the fallback runner when
     * every other context is parked); an AP claims only CLONE_VM
     * threads, which share their parent's address space and so need no
     * brk/mmap view switch and no TLB work. */
    int cpu = this_cpu()->cpu_id;
    int vm_only = !this_cpu()->is_bsp;
    for (;;) {
        arch_irq_disable();
        __sync_fetch_and_add(&smp_idle_polls[cpu], 1);
        int pid = smp_claim_thread_v(vm_only);
        if (pid < 0) {
            __asm__ volatile("sti; hlt; cli");
            continue;
        }
        proc_t *next = proc_get(pid);
        if (!next) {
            __asm__ volatile("sti");
            continue;
        }
        __sync_fetch_and_add(&smp_dispatches[cpu], 1);
        sched_rearm_kgs();
        switch_to(&ap_idle_proc[cpu], next);
        __asm__ volatile("sti");
    }
}

/* AP timer preemption: time-slice the AP's current CLONE_VM thread with
 * the next READY one.  An idle AP (cur_pid -1) needs nothing: its idle
 * loop polls.  The park/unclaim discipline is the same as the BSP tick:
 * park the trap frame (complete ctx), publish READY, claim the next,
 * switch NOTRAP (load-only) so a stealing CPU always resumes a valid
 * context.  A non-VM proc can never run here by construction; if one is
 * ever observed, leave it alone (fail safe, never migrate it). */
static void sched_ap_preempt(trap_frame_t *frame) {
    proc_t *cur = proc_get(current_pid);
    if (!cur || cur->state != PROC_RUNNING) {
        /* A kill turned the running thread into a zombie under us: drop
         * it and park in the idle context instead of resuming a corpse. */
        if (cur && cur->state == PROC_ZOMBIE) {
            int me = this_cpu()->cpu_id;
            irqflags_t zflags;
            spin_lock_irqsave(&sched_lock, &zflags);
            current_pid = -1;
            spin_unlock_irqrestore(&sched_lock, zflags);
            sched_rearm_kgs();
            ap_idle_proc[me].ctx.rip = (uint64_t)smp_ap_idle_loop;
            ap_idle_proc[me].ctx.rsp =
                (uint64_t)&ap_idle_stack[me][sizeof(ap_idle_stack[0])];
            ap_idle_proc[me].ctx.cr3 = sched_idle_cr3;
            switch_to_notrap(cur, &ap_idle_proc[me]);
        }
        return;
    }
    if (!(cur->clone_flags & CLONE_VM)) return;
    rlimit_cpu_tick(current_pid);
    sched_save_preempt(cur, frame, 0);
    irqflags_t flags;
    spin_lock_irqsave(&sched_lock, &flags);
    cur->state = PROC_READY;
    /* RLIMIT_CPU: AP threads are always pid > 0, so the kill lands here
     * directly (same zombie discipline as the BSP path). */
    if (rlimit_cpu_exceeded(current_pid)) {
        proc_t *par;
        cur->exit_code = RLIM_EXIT_CPU;
        cur->state = PROC_ZOMBIE;
        cur->exited = 1;
        cur->cpu_kill_pending = 0;
        if (cur->parent_pid >= 0) {
            par = proc_get(cur->parent_pid);
            if (par && par->state == PROC_BLOCKED)
                par->state = PROC_READY;
        }
    }
    int next = sched_next_locked(current_pid, SCHED_PICK_VM);
    if (next < 0 || next == current_pid) {
        if (cur->state == PROC_ZOMBIE) {
            int me = this_cpu()->cpu_id;
            current_pid = -1;
            spin_unlock_irqrestore(&sched_lock, flags);
            sched_rearm_kgs();
            ap_idle_proc[me].ctx.rip = (uint64_t)smp_ap_idle_loop;
            ap_idle_proc[me].ctx.rsp =
                (uint64_t)&ap_idle_stack[me][sizeof(ap_idle_stack[0])];
            ap_idle_proc[me].ctx.cr3 = sched_idle_cr3;
            switch_to_notrap(cur, &ap_idle_proc[me]);
            return;
        }
        cur->state = PROC_RUNNING;
        spin_unlock_irqrestore(&sched_lock, flags);
        return;
    }
    current_pid = next;
    proc_t *nxt = proc_get(next);
    spin_unlock_irqrestore(&sched_lock, flags);
    if (!nxt) return;
    sched_rearm_kgs();
    switch_to_notrap(cur, nxt);
}

/* True when some AP is idle.  The BSP tick uses this to leave freshly
 * parked CLONE_VM threads unclaimed: the idle AP's next poll (IPI
 * wake) picks them up, which keeps thread execution biased to the APs
 * instead of the BSP winning every claim race. */
static int smp_any_ap_idle(void) {
    int c;
    for (c = 1; c < cpu_count && c < MAX_CPUS; c++)
        if (cpus[c].cur_pid < 0) return 1;
    return 0;
}

/* Counts timer ticks that arrived with an unusable GS base (a ring-0
 * context running with a user/stale GS, so this_cpu() points outside
 * cpus[]).  Reported by the `smp` builtin; nonzero means a GS-lifecycle
 * window fired (see cpu_or_null). */
volatile unsigned smp_dbg_bad_gs;
/* Observability counters for `irqstat`: per-source ISR arrivals. The
 * timer slot reuses sys_ticks (100 Hz PIT + BSP IPI broadcast); kbd and
 * mouse count IRQ1/IRQ12 deliveries, sb16 counts IRQ5 completions.
 * Increment-only, read without a lock (single-word, torn reads impossible
 * on x86 for aligned words; worst case the shell prints a value one tick
 * stale, never a corrupt one). */
volatile unsigned long isr_cnt_kbd;
volatile unsigned long isr_cnt_mouse;
volatile unsigned long isr_cnt_sb16;

/* RLIMIT_CPU accounting: called once per timer tick for the running
 * proc on each CPU. Sets cpu_kill_pending when the cap is reached; the
 * actual kill happens at the next scheduling edge (preempt path for
 * pid > 0, syscall-dispatch check for pid 0), never mid-ISR. */
void rlimit_cpu_tick(int pid) {
    proc_t *p;
    if (pid < 0 || pid >= MAX_PROCS) return;
    p = &procs[pid];
    if (p->state != PROC_RUNNING && p->state != PROC_READY) return;
    p->cpu_ticks++;
    if (p->rl_cpu_max && p->cpu_ticks >= p->rl_cpu_max)
        p->cpu_kill_pending = 1;
}

int rlimit_cpu_exceeded(int pid) {
    if (pid < 0 || pid >= MAX_PROCS) return 0;
    if (procs[pid].state == PROC_FREE) return 0;
    return procs[pid].cpu_kill_pending;
}

/* Validate the GS-derived per-CPU pointer before trusting it.  A ring-0
 * context running with a user (or otherwise stale) GS base makes
 * this_cpu() read garbage — typically the IVT at linear 0, which is
 * mapped, so the read itself succeeds and the first field dereference
 * faults with #GP instead of failing safe.  Returns NULL unless the
 * pointer falls inside cpus[]. */
static cpu_t *cpu_or_null(void) {
    unsigned long v;
    __asm__ volatile("mov %%gs:0, %0" : "=r"(v));
    if (v < (unsigned long)&cpus[0] ||
        v >= (unsigned long)&cpus[MAX_CPUS])
        return 0;
    return (cpu_t *)v;
}

static void end_naps(int kinds);

void isr_dispatch(int vector, trap_frame_t *frame) {
    if (vector == 32) {
        cpu_t *cpu = cpu_or_null();
        /* The BSP alone keeps time: it forwards each tick to the APs, and
         * counting it again there made the clock run once per processor
         * (docs/spec/smp-sched.md, "One clock"). */
        if (!cpu || cpu->is_bsp) __sync_fetch_and_add(&sys_ticks, 1);
        if (!cpu) {
            /* Fail safe, never fail silent: EOI both controllers
             * best-effort (a PIC EOI with nothing pending is harmless;
             * the LAPIC window exists whenever SMP came up, which is
             * exactly when cpu_count > 1) and take no scheduling
             * action.  The tick is still counted above, so time does
             * not stall. */
            hal_outb(HAL_PIC1_CMD, HAL_PIC_EOI);
            if (cpu_count > 1)
                hal_lapic_eoi();
            __sync_fetch_and_add(&smp_dbg_bad_gs, 1);
            return;
        }
        /* Idle time for the MINFO cpu selector: a tick that finds no
         * process on this CPU (the per-CPU idle context) counts one
         * idle tick here. Atomic like the sys_ticks bump above; the
         * reader sums all slots, so a torn read only skews one frame. */
        if (current_pid < 0)
            __sync_fetch_and_add(&cpu_idle_ticks[cpu->cpu_id], 1);
        if (cpu->is_bsp) {
            pic_eoi(0);
            end_naps(NAP_IO | NAP_TIME);
            tick_run_usb();
            tick_run_audio();
            rcu_note_tick(cpu->cpu_id);
            rcu_poll();
            /* Share the tick with the APs: their per-CPU LAPIC timers
             * are not a dependable wakeup for a halted AP in QEMU, so
             * the BSP broadcasts a fixed IPI (vector 32) every tick.
             * Each AP's ISR EOIs its own LAPIC; the same vector drives
             * thread preemption and idle-loop wakeups there. */
            if (cpu_count > 1) { __sync_fetch_and_add(&smp_dbg_sent, 1); smp_ipi_broadcast(32); }
        } else {
            /* AP: LAPIC EOI (LAPIC_EOI_OFF 0x0B0, named in smp.c)
             * instead of PIC EOI; also count it for the `smp` builtin. */
            hal_lapic_eoi();
            __sync_fetch_and_add(&smp_dbg_ipis, 1);
            rcu_note_tick(cpu->cpu_id);
        }
        if (cpu->is_bsp && proc_count > 1) {
            proc_t *cur = proc_get(current_pid);
            /* A kill turned the running context into a zombie under us:
             * abandon it to the idle context instead of resuming a
             * corpse (mirrors the AP path and the schedule() idle
             * path). The reaper frees it via do_waitpid. */
            if (cur && cur->state == PROC_ZOMBIE) {
                int me = cpu->cpu_id;
                sched_save_preempt(cur, frame, 0);
                current_pid = -1;
                sched_rearm_kgs();
                ap_idle_proc[me].ctx.rip = (uint64_t)smp_ap_idle_loop;
                ap_idle_proc[me].ctx.rsp =
                    (uint64_t)&ap_idle_stack[me][sizeof(ap_idle_stack[0])];
                ap_idle_proc[me].ctx.cr3 = sched_idle_cr3;
                switch_to_notrap(cur, &ap_idle_proc[me]);
            } else if (cur && cur->state == PROC_RUNNING) {
                rlimit_cpu_tick(current_pid);
                /* A preempt from ring 3 parks the whole trap frame in the
                 * pid's dedicated slot and resumes it later through
                 * resume_iretq + iretq: returning through switch_to's ret
                 * would keep executing user code at CPL 0, the shared ISR
                 * stack the frame sits on is clobbered by the next tick,
                 * and switch_to_notrap skips the save that would bury the
                 * parked state under the ISR's own registers.  A preempt
                 * from ring 0 (inside a syscall) keeps the old raw save,
                 * which resumes correctly with a plain ret. */
                int from_user = ((frame->cs & 3) == 3);
                sched_save_preempt(cur, frame, from_user);
                irqflags_t sflags, mflags;
                spin_lock_irqsave(&sched_lock, &sflags);
                cur->state = PROC_READY;
                /* RLIMIT_CPU: a capped thread past its ticks dies here
                 * (pid 0 is the exec frame and can only die at a syscall
                 * edge, so it keeps its pending flag for the dispatcher).
                 * ZOMBIEs are never requeued: sched_next_locked only
                 * claims READY. */
                if (current_pid > 0 && rlimit_cpu_exceeded(current_pid)) {
                    proc_t *par;
                    cur->exit_code = RLIM_EXIT_CPU;
                    cur->state = PROC_ZOMBIE;
                    cur->exited = 1;
                    cur->cpu_kill_pending = 0;
                    if (cur->parent_pid >= 0) {
                        par = proc_get(cur->parent_pid);
                        if (par && par->state == PROC_BLOCKED)
                            par->state = PROC_READY;
                    }
                }
                /* VM threads: when an AP is idle, leave them unclaimed
                 * so the AP's poll picks them up (threads run on the
                 * APs; the claim race otherwise always goes to the
                 * BSP's tick ISR). */
                int next = sched_next_locked(current_pid,
                                             smp_any_ap_idle() ? SCHED_PICK_ISOLATED
                                                               : SCHED_PICK_ANY);
                if (next >= 0 && next != current_pid) {
                    proc_t *nxt = proc_get(next);
                    /* Save per-process brk/mmap from outgoing, load into incoming.
                     * CLONE_VM threads share one address space with their
                     * parent, so the globals stay untouched: switching the
                     * view per thread would let two allocators hand out the
                     * same bytes.  The swap runs under mm_lock (inside
                     * sched_lock) so a concurrent brk/mmap syscall on an
                     * AP cannot interleave it. */
                    spin_lock_irqsave(&mm_lock, &mflags);
                    mm_view_enter(nxt);
                    current_pid = next;
                    nxt->state = PROC_RUNNING;
                    spin_unlock_irqrestore(&mm_lock, mflags);
                    spin_unlock_irqrestore(&sched_lock, sflags);
                    /* Re-arm the swap slot before abandoning this frame:
                     * a from_user switch skips the ISR exit swapgs, and a
                     * ring-0 switch may land in a KGS window left by the
                     * outgoing syscall (see sched_rearm_kgs).  Without
                     * this the next entry swapgs puts garbage under GS
                     * and the pid math faults. */
                    sched_rearm_kgs();
                    /* NOTRAP only (see sched_ap_preempt): cur's ctx is
                     * complete from the park; the save phase would let
                     * a stealing CPU resume it into the dead ISR tail. */
                    switch_to_notrap(cur, nxt);
                } else if (cur->state == PROC_ZOMBIE) {
                    /* Killed with nobody else to run: park this CPU in
                     * its idle context instead of resuming the corpse
                     * (mirrors the schedule() idle path). */
                    int me = cpu->cpu_id;
                    current_pid = -1;
                    spin_unlock_irqrestore(&sched_lock, sflags);
                    sched_rearm_kgs();
                    ap_idle_proc[me].ctx.rip = (uint64_t)smp_ap_idle_loop;
                    ap_idle_proc[me].ctx.rsp =
                        (uint64_t)&ap_idle_stack[me][sizeof(ap_idle_stack[0])];
                    ap_idle_proc[me].ctx.cr3 = sched_idle_cr3;
                    switch_to_notrap(cur, &ap_idle_proc[me]);
                } else {
                    cur->state = PROC_RUNNING;
                    spin_unlock_irqrestore(&sched_lock, sflags);
                }
            }
        } else if (!cpu->is_bsp && proc_count > 1) {
            /* APs time-slice CLONE_VM threads; the BSP owns everything
             * else (devices, mouse tick, non-VM processes). */
            sched_ap_preempt(frame);
        }
        /* The desktop tick is independent of preemption: chained as an
         * else-if it never ran while threads existed (proc_count > 1
         * always took the preempt branch), freezing the cursor for whole
         * threaded workloads. Preemption keeps priority; the 25 Hz tick
         * follows behind it. APs never reach it (BSP-only above). */
        if (cpu->is_bsp && tick_desktop_due(sys_ticks, DESKTOP_TICK_INTERVAL)) {
            if (user_program_active) tick_run_desktop();
        }
        return;
    }
    if (vector == 33) { __sync_fetch_and_add(&isr_cnt_kbd, 1); pic_eoi(1); return; }
    if (vector == 44) { /* IRQ12: PS/2 mouse */
        __sync_fetch_and_add(&isr_cnt_mouse, 1);
        static int mouse_phase;
        static unsigned char mouse_packet[HAL_MOUSE_PACKET_LEN];
        unsigned char status;
        status = hal_inb(HAL_PS2_STATUS);
        if (!(status & HAL_PS2_MOUSE_OBF)) { pic_eoi(12); return; }
        unsigned char data;
        data = hal_inb(HAL_PS2_DATA);
        if (mouse_phase == 0) {
            /* A stray init reply (reset ACK 0xFA, self-test 0xAA) left in the
             * output buffer also carries the sync bit, so sync alone cannot
             * frame packets: accepting one shifts every later byte by one and
             * the first motion after boot warps (+16 px, Y off by -2*dx).
             * Both strays carry overflow bits, which a real packet sets only
             * when its counters wrapped; dropping such a packet is harmless
             * (the next one re-syncs the buttons) while accepting a stray
             * corrupts the framing permanently. */
            if ((data & HAL_MOUSE_SYNC_BIT) && !(data & HAL_MOUSE_OVF_BITS)) {
                mouse_packet[0] = data;
                mouse_phase = 1;
            }
        } else if (mouse_phase == 1) {
            mouse_packet[1] = data;
            mouse_phase = 2;
        } else if (mouse_phase == 2) {
            mouse_packet[2] = data;
            mouse_phase = 3;
        } else {
            /* Byte 4: Intellimouse wheel data */
            mouse_packet[3] = data;
            mouse_phase = 0;
            mouse_state.buttons = settings_pointer_buttons(mouse_packet[0] & HAL_MOUSE_BUTTON_MASK);
            int dx = (int)(signed char)mouse_packet[1];
            int dy = (int)(signed char)mouse_packet[2];
            mouse_state.x += settings_pointer_scale(0, dx);
            mouse_state.y -= settings_pointer_scale(1, dy);
            int wheel = (int)(signed char)(mouse_packet[3] << 4) >> 4;
            mouse_state.wheel += settings_pointer_wheel(wheel);
            mouse_state.present = 1;
        }
        pic_eoi(12);
        return;
    }
    if (vector == 37) { /* IRQ5: Sound Blaster 16 DMA buffer complete */
        __sync_fetch_and_add(&isr_cnt_sb16, 1);
        if (pcm2_active()) pcm2_irq();
        else sb16_irq();
        pic_eoi(5);
        return;
    }
    if (vector >= 32 && vector < 48) { pic_eoi(vector - 32); return; }
    if (vector < 32) {
        /* CoW first: a write fault on a shared-RO page resumes after
         * cow_resolve privatizes it, before any forensics print or
         * kill. The resolve runs with interrupts fenced off: a ring-3
         * fault inherits IF=1, and a 100 Hz tick preempting the
         * alloc/copy would deschedule the holder mid-resolve and
         * deadlock the next faulter on cow_lock, silently. Anything
         * unresolvable falls through to the existing dump/recover/
         * kill path byte-for-byte. */
        if (vector == 14 && (frame->errcode & 2)) {
            unsigned long fault_addr = 0;
            unsigned long cur_cr3 = 0;
            unsigned long irqflags = 0;
            int resolved;
            __asm__ volatile("mov %%cr2, %0" : "=r"(fault_addr));
            __asm__ volatile("mov %%cr3, %0" : "=r"(cur_cr3));
            irqflags = spin_save_irq();
            resolved = cow_resolve(cur_cr3, fault_addr);
            if (resolved != 0)
                resolved = mm_file_break(cur_cr3, fault_addr);
            spin_restore_irq(irqflags);
            if (resolved == 0) return;
        }
        if (vector == 14 && !(frame->errcode & 1)) {
            unsigned long fault_addr = 0;
            unsigned long cur_cr3 = 0;
            unsigned long irqflags = 0;
            int resolved;
            __asm__ volatile("mov %%cr2, %0" : "=r"(fault_addr));
            __asm__ volatile("mov %%cr3, %0" : "=r"(cur_cr3));
            irqflags = spin_save_irq();
            resolved = mm_anon_fault(cur_cr3, fault_addr,
                    (frame->errcode & 2) != 0);
            if (resolved != 0)
                resolved = mm_file_fault(cur_cr3, fault_addr);
            spin_restore_irq(irqflags);
            if (resolved == 0) return;
        }
        /* Serial-only dump: the exception handler must not fault.  The
         * normal kprintf path renders through the framebuffer terminal,
         * and a corrupted page table that caused the fault can also
         * fault the FB write, killing the handler before it prints. */
        unsigned long fault_addr = 0;
        if (vector == 14)
            __asm__ volatile("mov %%cr2, %0" : "=r"(fault_addr));
        {
            char h[17];
            static const char digits[] = "0123456789abcdef";
            serial_puts("EXCEPTION ");
            for (int i = 0; i < 16; i++) h[i] = '0';
            h[16] = 0;
            unsigned long v = (unsigned long)frame->vector;
            for (int i = 15; i >= 8; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
            serial_puts(h + 8);
            serial_puts(" err=");
            v = (unsigned long)frame->errcode;
            for (int i = 15; i >= 8; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
            serial_puts(h + 8);
            serial_puts(" rip=");
            v = (unsigned long)frame->rip;
            for (int i = 15; i >= 0; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
            serial_puts(h);
            serial_puts(" rsp=");
            v = (unsigned long)frame->rsp;
            for (int i = 15; i >= 0; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
            serial_puts(h);
            serial_puts(" cr2=");
            v = fault_addr;
            for (int i = 15; i >= 0; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
            serial_puts(h);
            serial_puts(" pid=");
            v = (unsigned long)current_pid;
            for (int i = 15; i >= 8; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
            serial_puts(h + 8);
            if (current_pid >= 0 && current_pid < MAX_PROCS) {
                int ni = 0;
                serial_puts(" ");
                while (ni < 31 && procs[current_pid].name[ni] != 0) {
                    char ch[2];
                    ch[0] = procs[current_pid].name[ni];
                    ch[1] = 0;
                    serial_puts(ch);
                    ni++;
                }
            }
            serial_puts("\n");
        }
        /* Dump the PTE of the faulting address (walk CR3): a user fault
         * with a garbage PTE means the page tables were corrupted by a
         * wild kernel write, and the PTE value identifies the writer.
         * Runs for #PF on its cr2 and for #UD/#GP on the faulting rip:
         * a #UD on valid-looking code with a PTE pointing outside the
         * heap names a wrong-phys mapping outright. */
        {
            unsigned long pte_addr = fault_addr;
            if (vector != 14 && (frame->cs & 3) == 3
                && frame->rip >= 0x400000 && frame->rip < 0xC000000)
                pte_addr = frame->rip;
            else if (vector != 14) pte_addr = 0;
            if (pte_addr >= 0x400000 && pte_addr < 0xC000000) {
                fault_addr = pte_addr;
            }
        }
        if ((vector == 14 || vector == 6 || vector == 13) && fault_addr >= 0x400000 && fault_addr < 0xC000000) {
            unsigned long cr3v, pml4e = 0, pdpe = 0, pde = 0, pte = 0;
            unsigned long *tab;
            __asm__ volatile("mov %%cr3, %0" : "=r"(cr3v));
            tab = (unsigned long *)(cr3v & ~0xFFFUL);
            pml4e = tab[(fault_addr >> 39) & 511];
            if ((pml4e & 1) && (pml4e & ~0xFFFUL) < 0x40000000UL) {
                tab = (unsigned long *)(pml4e & ~0xFFFUL);
                pdpe = tab[(fault_addr >> 30) & 511];
            }
            if ((pdpe & 1) && (pdpe & ~0xFFFUL) < 0x40000000UL) {
                tab = (unsigned long *)(pdpe & ~0xFFFUL);
                pde = tab[(fault_addr >> 21) & 511];
            }
            if (!(pde & 0x80) && (pde & 1) && (pde & ~0xFFFUL) < 0x40000000UL) {
                tab = (unsigned long *)(pde & ~0xFFFUL);
                pte = tab[(fault_addr >> 12) & 511];
            }
            char h[17];
            static const char digits[] = "0123456789abcdef";
            serial_puts("  pte walk: cr3=");
            unsigned long vals[5]; vals[0]=cr3v; vals[1]=pml4e; vals[2]=pdpe; vals[3]=pde; vals[4]=pte;
            static const char *names[5] = { " cr3=", " pml4e=", " pdpe=", " pde=", " pte=" };
            for (int k = 0; k < 5; k++) {
                serial_puts(names[k]);
                unsigned long v = vals[k];
                for (int i = 15; i >= 0; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
                serial_puts(h);
            }
            serial_puts("\n");
        }
        /* CPU identity and GPRs, serial-only: this_cpu() dereferences
         * GS, which may itself be the corruption (it cascades). */
        {
            char h[17];
            static const char digits[] = "0123456789abcdef";
            static const char *label[] = {
                "  gs=", " kgs=", " fs=", " rax=", " rbx=", " rcx=",
                " rdx=", " rsi=", " rdi=", " rbp=", " r8=", " r9=",
                " r10=", " r11=", " r12=", " r13=", " r14=",
                " r15=" };
            unsigned long vals[] = {
                rdmsr(MSR_GSBASE), rdmsr(MSR_KERNEL_GS_BASE),
                rdmsr(MSR_FSBASE),
                frame->rax, frame->rbx, frame->rcx, frame->rdx,
                frame->rsi, frame->rdi, frame->rbp, frame->r8,
                frame->r9, frame->r10, frame->r11, frame->r12,
                frame->r13, frame->r14, frame->r15 };
            for (int k = 0; k < 18; k++) {
                serial_puts(label[k]);
                unsigned long v = vals[k];
                for (int i = 15; i >= 0; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
                h[16] = 0;
                serial_puts(h);
            }
            serial_puts("\n");
        }
        /* Ring-0 heap fault diagnosis: dump 16 bytes at the faulting
         * rip plus 4 words at rsp when both lie in the kernel heap.
         * Best effort only: a #GP (unlike #PF) means the page is
         * present, so its 2 MB executable heap page is readable, and
         * rsp points at the live trap frame. A wild value outside the
         * heap prints nothing instead of nesting a fault. */
        {
            unsigned long rip = frame->rip;
            unsigned long rsp = frame->rsp;
            if (rip >= (unsigned long)HEAP_BASE &&
                rip + 16 < (unsigned long)HEAP_BASE + (unsigned long)HEAP_SIZE &&
                rsp >= (unsigned long)HEAP_BASE &&
                rsp + 32 < (unsigned long)HEAP_BASE + (unsigned long)HEAP_SIZE) {
                char h[17];
                static const char digits[] = "0123456789abcdef";
                unsigned char *pb = (unsigned char *)rip;
                unsigned long *pw = (unsigned long *)rsp;
                int k;
                serial_puts("  heapcode:");
                for (k = 0; k < 16; k++) {
                    unsigned long v = pb[k];
                    h[0] = digits[(v >> 4) & 0xF];
                    h[1] = digits[v & 0xF];
                    h[2] = 0;
                    serial_puts(" ");
                    serial_puts(h);
                }
                serial_puts("\n  heapstack:");
                for (k = 0; k < 4; k++) {
                    unsigned long v = pw[k];
                    for (int i = 15; i >= 0; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
                    h[16] = 0;
                    serial_puts(" ");
                    serial_puts(h);
                }
                serial_puts("\n");
            }
        }
        /* Ring-3 wild-jump diagnosis: dump 8 words at the user stack so
         * a jump outside the user window (RIP in kernel/low memory)
         * still leaves an addr2line-able call chain. The whole user
         * window is eagerly mapped, so any rsp inside it reads fault
         * free; anything else skips the dump instead of nesting. */
        {
            char h[17];
            static const char digits[] = "0123456789abcdef";
            unsigned long cr3v = 0;
            int k;
            __asm__ volatile("mov %%cr3, %0" : "=r"(cr3v));
            serial_puts("  cr3=");
            for (k = 15; k >= 0; k--) { h[k] = digits[cr3v & 0xF]; cr3v >>= 4; }
            h[16] = 0;
            serial_puts(h);
            serial_puts("\n");
        }
        {
            char h[17];
            static const char digits[] = "0123456789abcdef";
            unsigned long rsp = frame->rsp;
            int n = 0, k;
            serial_puts("  ustack:");
            if ((frame->cs & 3) == 3 && rsp >= USER_LOAD_BASE &&
                rsp + 64 < USER_LOAD_END) {
                unsigned long *sp = (unsigned long *)rsp;
                for (k = 0; k < 8; k++) {
                    unsigned long v = sp[k];
                    serial_puts(" ");
                    for (int i = 15; i >= 0; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
                    h[16] = 0;
                    serial_puts(h);
                    n++;
                }
            }
            if (!n)
                serial_puts(" <unreadable>");
            serial_puts("\n");
        }
        /* Fault-code forensics: 16 bytes at the faulting rip (user
         * window only, present by definition except on #PF where the
         * page may be absent) plus CR0/CR4, so a #UD on valid-looking
         * code names corrupt text vs a control-register surprise. */
        {
            char h[17];
            static const char digits[] = "0123456789abcdef";
            unsigned long rip = frame->rip;
            unsigned long cr0v = 0, cr4v = 0;
            int k;
            __asm__ volatile("mov %%cr0, %0" : "=r"(cr0v));
            __asm__ volatile("mov %%cr4, %0" : "=r"(cr4v));
            serial_puts("  ucode:");
            if ((frame->cs & 3) == 3 && rip >= USER_LOAD_BASE &&
                rip + 16 < USER_LOAD_END && frame->vector != 14) {
                unsigned char *pb = (unsigned char *)rip;
                for (k = 0; k < 16; k++) {
                    unsigned long v = pb[k];
                    h[0] = digits[(v >> 4) & 0xF];
                    h[1] = digits[v & 0xF];
                    h[2] = 0;
                    serial_puts(" ");
                    serial_puts(h);
                }
            } else {
                serial_puts(" <unreadable>");
            }
            serial_puts(" cr0=");
            for (k = 15; k >= 0; k--) { h[15 - k] = digits[(cr0v >> (k * 4)) & 0xF]; }
            h[16] = 0;
            serial_puts(h);
            serial_puts(" cr4=");
            for (k = 15; k >= 0; k--) { h[15 - k] = digits[(cr4v >> (k * 4)) & 0xF]; }
            serial_puts(h);
            serial_puts("\n");
        }
        /* Post-mortem process table: pid, state, kernel stack top and
         * name for every live slot, so a fault names who else was
         * around (a waiter, a zombie nobody reaps, a puzzling slot).
         * Reads procs[] only; the faulting CPU is already parked. */
        {
            char h[17];
            static const char digits[] = "0123456789abcdef";
            int i;
            serial_puts("  ps:");
            for (i = 0; i < MAX_PROCS; i++) {
                int ni;
                unsigned long v;
                if (procs[i].state == PROC_FREE)
                    continue;
                serial_puts(" ");
                v = (unsigned long)procs[i].pid;
                for (ni = 15; ni >= 8; ni--) { h[ni] = digits[v & 0xF]; v >>= 4; }
                serial_puts(h + 8);
                serial_puts("/");
                v = (unsigned long)procs[i].state;
                for (ni = 15; ni >= 8; ni--) { h[ni] = digits[v & 0xF]; v >>= 4; }
                serial_puts(h + 8);
                serial_puts("/");
                v = (unsigned long)procs[i].kstack;
                for (ni = 15; ni >= 0; ni--) { h[ni] = digits[v & 0xF]; v >>= 4; }
                h[16] = 0;
                serial_puts(h);
                serial_puts(" ");
                ni = 0;
                serial_puts("[");
                while (ni < 12 && procs[i].name[ni] != 0) {
                    char ch[2];
                    ch[0] = procs[i].name[ni];
                    ch[1] = 0;
                    serial_puts(ch);
                    ni++;
                }
                serial_puts("]");
            }
            serial_puts("\n");
        }
        /* Timer-vector integrity: a wild IDT entry turns every tick
         * into a wild fetch, which reads exactly like a smashed
         * return. Recompose vector 32 (PIT) from its descriptor and
         * print it: anything but the installed stub names IDT
         * corruption outright. */
        {
            char h[17];
            static const char digits[] = "0123456789abcdef";
            unsigned long v =
                (unsigned long)idt[32].off_lo
                | ((unsigned long)idt[32].off_mid << 16)
                | ((unsigned long)idt[32].off_hi << 32);
            int k;
            serial_puts("  idt32=");
            for (k = 15; k >= 0; k--) { h[k] = digits[v & 0xF]; v >>= 4; }
            h[16] = 0;
            serial_puts(h);
            serial_puts("\n");
        }
        /* Ring-0 wild-jump diagnosis: same dump for a kernel rsp in
         * the kernel image, heap or pool slots. A smashed return
         * address (tiny rip like 0x13 with rsp on a kstack) names
         * the overflower through addr2line. Reads below the kernel
         * link base are skipped instead of nesting. */
        {
            char h[17];
            static const char digits[] = "0123456789abcdef";
            unsigned long rsp = frame->rsp;
            int n = 0, k;
            serial_puts("  kstack:");
            if ((frame->cs & 3) == 0 && rsp >= 0x100000UL) {
                unsigned long *sp = (unsigned long *)rsp;
                for (k = 0; k < 8; k++) {
                    unsigned long v = sp[k];
                    serial_puts(" ");
                    for (int i = 15; i >= 0; i--) { h[i] = digits[v & 0xF]; v >>= 4; }
                    h[16] = 0;
                    serial_puts(h);
                    n++;
                }
            }
            if (!n)
                serial_puts(" <unreadable>");
            serial_puts("\n");
        }
        kstack_scan_serial();
        if (current_pid >= 0) sc_record_dump(current_pid);
        /* If a ring-3 user fault lands in the user window, recover:
         * pid 0 is the k_exec_user frame and longjmps back to the shell
         * with EFAULT.  A CLONE_VM thread (or any non-0 pid) must NOT
         * take that path: k_user_fault_return loads GS=&cpus[0] and
         * longjmps the shell's jmp_buf, which on an AP would make this
         * CPU believe it is the BSP (wrong per-CPU identity, two CPUs
         * running the shell context) — the thread dies through the
         * scheduler instead and its parent reaps it with waitpid. */
        if ((frame->cs & 3) == 3 &&
            frame->rip >= 0x400000 && frame->rip < 0x0C000000) {
            if (current_pid == 0) {
                serial_puts("  [recovering: ring-3 user fault, returning EFAULT]\n");
                k_user_fault_return();
                __builtin_unreachable();
            }
            serial_puts("  [thread faulted: killing]\n");
            do_group_exit(-USER_FAULT_SIGNAL);
            do_exit(-USER_FAULT_SIGNAL);
            __builtin_unreachable();
        }
        /* A ring-3 fault outside the user window (a jump through a null
         * or wild pointer) is still the process's fault, never the
         * kernel's: the kernel state is intact, so the process dies with
         * SIGSEGV and the machine keeps running. */
        if ((frame->cs & 3) == 3) {
            if (current_pid == 0) {
                serial_puts("  [recovering: ring-3 wild jump, returning EFAULT]\n");
                k_user_fault_return();
                __builtin_unreachable();
            }
            serial_puts("  [wild jump: killing]\n");
            do_group_exit(-USER_FAULT_SIGNAL);
            do_exit(-USER_FAULT_SIGNAL);
            __builtin_unreachable();
        }
        serial_puts("  [no recovery]\n");
        panic_screen((unsigned long)frame->vector,
                (unsigned long)frame->errcode,
                (unsigned long)frame->rip, (unsigned long)frame->rsp,
                (unsigned long)frame->rbp, 1);
        for(;;) __asm__("hlt");
    }
}

/* ---- Process management ---- */

proc_t *proc_get(int pid) {
    if (pid < 0 || pid >= MAX_PROCS) return 0;
    if (procs[pid].state == PROC_FREE) return 0;
    return &procs[pid];
}

int proc_create(const char *name, int parent_pid) {
    spin_lock(&sched_lock);
    cwd_sync_current_locked();
    int pid;
    for (pid = 1; pid < MAX_PROCS; pid++)
        if (procs[pid].state == PROC_FREE) break;
    if (pid >= MAX_PROCS) { spin_unlock(&sched_lock); return -1; }

    proc_t *p = &procs[pid];
    kmemset(p, 0, sizeof(proc_t));
    p->nice = 0;
    p->vruntime = 0;
    p->rl_as_max = 0;
    p->rl_cpu_max = 0;
    p->rl_nofile_max = 0;
    p->cpu_ticks = 0;
    p->cpu_kill_pending = 0;
    p->pid = pid;
    /* Build unpublished: a READY slot is claimable by another CPU mid-
     * build (a slow step like the 192 KB VMA pool alloc widens that
     * window to a full tick). PROC_SWITCHING is never claimable; the
     * slot goes READY only below, fully built. */
    p->state = PROC_SWITCHING;
    p->parent_pid = parent_pid;
    p->clone_flags = 0;
    kstrncpy(p->name, name, sizeof(p->name) - 1);

    /* Inherit brk/mmap defaults and credentials from parent */
    proc_t *parent = proc_get(parent_pid);
    if (parent) {
        p->brk = parent->brk;
        p->brk_limit = parent->brk_limit;
        p->mmap_cur = parent->mmap_cur;
        p->cred = parent->cred;
        p->umask = parent->umask;
        kmemcpy(p->cwd, parent->cwd, PROC_CWD_LEN);
        proc_inherit_ids(p, parent);
    } else {
        p->brk = 0;
        p->brk_limit = USER_HEAP_CEIL;
        p->mmap_cur = USER_HEAP_CEIL;
        cred_root(&p->cred);
        p->umask = PROC_UMASK_DEFAULT;
        p->cwd[0] = 0;
        proc_inherit_ids(p, 0);
    }

    uint64_t kstack_top = alloc_kstack();
    if (!kstack_top) { spin_unlock(&sched_lock); return -1; }
    p->kstack = kstack_top;
    p->fpu_save = fpu_alloc_clean();
    if (!p->fpu_save) {
        free_kstack(kstack_top);
        p->kstack = 0;
        p->state = PROC_FREE;
        spin_unlock(&sched_lock);
        return -1;
    }
    p->vma = vma_ctx_alloc();
    if (!p->vma) {
        fpu_free_proc(p);
        free_kstack(kstack_top);
        p->kstack = 0;
        p->state = PROC_FREE;
        spin_unlock(&sched_lock);
        return -1;
    }
    /* Isolated child: a private fd view copied from the named parent
     * (root when parentless), so its closes never touch the parent. */
    if (!kfd_view_copy(p, parent)) {
        vma_ctx_free(p->vma);
        p->vma = 0;
        fpu_free_proc(p);
        free_kstack(kstack_top);
        p->kstack = 0;
        p->state = PROC_FREE;
        spin_unlock(&sched_lock);
        return -1;
    }

    /* Build iretq frame at the top of the kernel stack */
    unsigned long *frame = (unsigned long *)(kstack_top - 40);
    frame[0] = (unsigned long)MY_USER_LOAD_BASE;
    frame[1] = (unsigned long)(GDT64_USER_CODE_SEL | 3);
    frame[2] = 0x200;
    frame[3] = MY_USER_STACK_TOP - 8;
    frame[4] = (unsigned long)(GDT64_USER_DATA_SEL | 3);

    p->ctx.rip = (uint64_t)user_trampoline;
    p->ctx.rsp = (uint64_t)frame;
    /* Give the new process its own page tables so it is isolated from
     * the parent and from other processes.  pt_clone_user copies the
     * kernel identity mapping and creates fresh user-window PTEs. */
    uint64_t new_cr3 = pt_clone_user(read_cr3());
    p->ctx.cr3 = new_cr3 ? new_cr3 : read_cr3();
    p->ctx.rflags = 0x200;

    if (proc_count <= pid) proc_count = pid + 1;
    p->state = PROC_READY;
    spin_unlock(&sched_lock);
    return pid;
}

int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c,
                     uint32_t *old_id) {
    unsigned long flags;
    cred_t next;
    int rc;
    int i;
    int tgid;
    spin_lock_irqsave(&sched_lock, &flags);
    tgid = procs[current_pid].tgid;
    next = procs[current_pid].cred;
    rc = cred_apply(&next, op, a, b, c, old_id);
    if (rc == 0)
        for (i = 0; i < MAX_PROCS; i++)
            if (procs[i].state != PROC_FREE && procs[i].tgid == tgid)
                procs[i].cred = next;
    spin_unlock_irqrestore(&sched_lock, flags);
    return rc;
}

int cred_group_setgroups(uint32_t n, const uint32_t *list) {
    unsigned long flags;
    cred_t next;
    int rc;
    int i;
    int tgid;
    spin_lock_irqsave(&sched_lock, &flags);
    tgid = procs[current_pid].tgid;
    next = procs[current_pid].cred;
    rc = cred_setgroups(&next, n, list);
    if (rc == 0)
        for (i = 0; i < MAX_PROCS; i++)
            if (procs[i].state != PROC_FREE && procs[i].tgid == tgid)
                procs[i].cred = next;
    spin_unlock_irqrestore(&sched_lock, flags);
    return rc;
}

void cred_group_get(cred_t *out) {
    unsigned long flags;
    spin_lock_irqsave(&sched_lock, &flags);
    *out = procs[current_pid].cred;
    spin_unlock_irqrestore(&sched_lock, flags);
}

/* proc_spawn_elf(name, data, size, argc, argv) - multitask spawn.
 *
 * A non-CLONE_VM process with a FRESH user window (pt_clone_user_empty):
 * its pages are heap-owned, so two spawned ELFs never alias each other
 * the way the legacy shared-window loader does. The image loads via
 * load_exec_elf_into, the stack is built under the child's CR3, and
 * the process starts at the ELF entry through user_trampoline + iretq
 * with IF=1. The BSP time-slices it with the existing preempt path
 * (brk view save/restore included); APs never claim it (vm_only).
 * Exit flows through do_proc_exit -> do_exit -> ZOMBIE, reaped by
 * do_waitpid which frees the isolated tables. Fail closed (-1) with
 * nothing published: OOM at any step releases what was claimed. */
/* Spawn body: runs with the timer held off by the wrapper below, so
 * page-table construction, heap allocation and the READY publish are
 * one atomic section against the 100 Hz preempt. A spawn that
 * interleaves with a running process's brk/mmap/page-table syscalls
 * otherwise shares every allocator and table writer with no fencing
 * except per-call locks, and the newcomer is the one that pays (wild
 * #UD/#PF in early init, a different page each boot). The window is
 * RAM-speed only (file PIO stays outside in the caller); ticks
 * coalesce across it, which is the documented cost of correctness,
 * same trade as the fs_lock leaf. Never blocks: no schedule, yield,
 * wait or sleep on any path below. */
static int proc_spawn_elf_inner(const char *name, void *data, unsigned size,
                   int argc, char **argv) {
    unsigned long saved_cr3;
    unsigned long va;
    uint64_t new_cr3;
    unsigned long *sp = 0;
    void *entry;
    unsigned long brk = 0;
    unsigned long imgbase = 0;
    int pid;
    proc_t *child;
    uint64_t kstack_top;
    irqflags_t sflags;
    if (!name || !data || size < 4) return -1;
    if (argc < 0 || argc > 64) return -1;
    new_cr3 = pt_clone_user_empty();
    if (!new_cr3) { kprintf("mrun: no page tables\n"); return -1; }
    entry = load_exec_elf_into(data, size, new_cr3, &brk, &imgbase);
    if (!entry) { pt_free_user(new_cr3); return -1; }
    for (va = USER_STACK_BASE; va < USER_STACK_TOP; va += 0x1000)
        if (mm_user_ensure_page(new_cr3, va)) {
            kprintf("mrun: no stack page\n");
            pt_free_user(new_cr3);
            return -1;
        }
    __asm__ volatile("mov %%cr3, %0" : "=r"(saved_cr3));
    irqflags_t sflags_inner = spin_save_irq();
    __asm__ volatile("mov %0, %%cr3" :: "r"((unsigned long)new_cr3) : "memory");
    /* ASLR: the stack top slides down 1..4096 bytes, so argv addresses
     * differ every spawn. Pages stay ensured for the full range; the
     * unused top is a guard gap, never trusted. */
    sp = setup_user_stack((char *)USER_STACK_BASE,
                          USER_STACK_SIZE - aslr_stack_bytes(),
                          argc, argv);
    __asm__ volatile("mov %0, %%cr3" :: "r"(saved_cr3) : "memory");
    spin_restore_irq(sflags_inner);
    if (!sp) { kprintf("mrun: bad stack\n"); pt_free_user(new_cr3); return -1; }
    spin_lock_irqsave(&sched_lock, &sflags);
    for (pid = 1; pid < MAX_PROCS; pid++)
        if (procs[pid].state == PROC_FREE) break;
    if (pid >= MAX_PROCS) {
        spin_unlock_irqrestore(&sched_lock, sflags);
        pt_free_user(new_cr3);
        return -1;
    }
    child = &procs[pid];
    kmemset(child, 0, sizeof(proc_t));
    child->pid = pid;
    child->state = PROC_SWITCHING;
    /* The true caller, not pid 0: waitpid_scan matches parent_pid ==
     * current_pid and do_exit wakes a BLOCKED parent, so a child
     * spawned from an isolated program (vedit building through
     * SYS_SPAWN, an interpreter running ET_EXEC tools) must name that
     * program or the parent blocks in do_waitpid forever while the
     * child is reaped by nobody. Shell spawns keep parent 0 exactly
     * as before, so jobs/wait/kill are untouched. */
    child->parent_pid = current_pid;
    /* Same inheritance rule as fork/clone: a spawned image starts with
     * the caller's identity, never the zeroed (root) default - a login
     * session spawning a program must not hand it root. */
    child->cred = procs[current_pid].cred;
    child->umask = procs[current_pid].umask;
    proc_inherit_ids(child, proc_get(current_pid));
    /* Shell jobs (spawned from pid 0) start in their own group at
     * creation, before the child can run: assigning it later races a
     * short program that exits first. Pipelines are merged into the
     * first member's group by the shell before it waits. */
    if (current_pid == 0) child->pgid = child->pid;
    child->clone_flags = 0;
    child->brk = brk;
    child->brk_limit = USER_HEAP_CEIL;
    if (DOOM_BACKBUF_ADDR < child->brk_limit)
        child->brk_limit = DOOM_BACKBUF_ADDR;
    child->mmap_cur = USER_HEAP_CEIL;
    if (DOOM_BACKBUF_ADDR < child->mmap_cur)
        child->mmap_cur = DOOM_BACKBUF_ADDR;
    /* ASLR: the anonymous-map cursor starts below the ceiling by a
     * random slide, clamped so it never crosses brk_limit. */
    {
        unsigned long mp = aslr_mmap_pages() * 0x1000UL;
        if (child->mmap_cur > child->brk_limit + mp)
            child->mmap_cur -= mp;
    }
    kstrncpy(child->name, name, sizeof(child->name) - 1);
    /* A spawned image starts with what its creator pledged for an exec, with its own resolved path for
     * /proc/self/exe (docs/spec/kernel.md). */
    proc_sec_release(pid);
    pledge_inherit(pid, current_pid);
    pledge_exec(pid);
    exec_image_release(pid);
    {
        char exe[RAMDISK_FNAME_LEN];
        if (fs_resolve(name, exe, sizeof(exe))) proc_sec_set_exe(pid, exe);
        proc_sec_set_args(pid, argc, argv);
    }
    kstack_top = alloc_kstack();
    if (!kstack_top) {
        spin_unlock_irqrestore(&sched_lock, sflags);
        pt_free_user(new_cr3);
        return -1;
    }
    child->kstack = kstack_top;
    child->fpu_save = fpu_alloc_clean();
    if (!child->fpu_save) {
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        pt_free_user(new_cr3);
        return -1;
    }
    child->vma = vma_ctx_alloc();
    if (!child->vma) {
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        pt_free_user(new_cr3);
        return -1;
    }
    /* The pipeline overrides live in the spawner's view (fd 0/1 pipe
     * doors installed before the spawn), so the child inherits them
     * by copying that view, then runs isolated from later closes. */
    if (!kfd_view_copy(child, proc_get(current_pid))) {
        vma_ctx_free(child->vma);
        child->vma = 0;
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        pt_free_user(new_cr3);
        return -1;
    }
    /* Dynamic binding after the child's VMA exists (the loader only
     * copies; libraries map here, same bases as every other window).
     * Static images return at once, so this is free for them. */
    if (ldso_bind_into(data, size, imgbase, new_cr3, child->vma)) {
        vma_ctx_free(child->vma);
        child->vma = 0;
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        pt_free_user(new_cr3);
        return -1;
    }
    {
        unsigned long *frame = (unsigned long *)(kstack_top - 40);
        frame[0] = (unsigned long)entry;
        frame[1] = (unsigned long)(GDT64_USER_CODE_SEL | 3);
        frame[2] = 0x202;
        frame[3] = (unsigned long)sp;
        frame[4] = (unsigned long)(GDT64_USER_DATA_SEL | 3);
    }
    child->ctx.rip = (uint64_t)user_trampoline;
    child->ctx.rsp = child->kstack - 40;
    child->ctx.cr3 = new_cr3;
    child->ctx.rflags = 0x202;
    if (proc_count <= pid) proc_count = pid + 1;
    child->state = PROC_READY;
    spin_unlock_irqrestore(&sched_lock, sflags);
    return pid;
}

/* Atomic spawn wrapper: the whole construction (page tables, image
 * copy, stack, publish) runs with the timer held off, so a running
 * process's syscalls can never interleave the newcomer's heap and
 * table writes. See the inner note for why the newcomer paid.
 * Flags saved/restored (not bare cli/sti) so a caller that entered
 * with IF=0 keeps it; scheduler-structure protection inside is
 * spin_lock_irqsave on sched_lock/mm_lock, the CR3 windows save
 * theirs locally. */
int proc_spawn_elf(const char *name, void *data, unsigned size,
                   int argc, char **argv) {
    int rc;
    irqflags_t wflags = spin_save_irq();
    rc = proc_spawn_elf_inner(name, data, size, argc, argv);
    spin_restore_irq(wflags);
    return rc;
}

/* Capture "schedule() has returned" as the resume context: rip = the
 * CALLER's return address, rsp = the CALLER's stack, IF = 1.  On the
 * next claim the thread RETURNS from schedule() into its own caller
 * (yield / sleep_on / do_waitpid / do_exit) instead of replaying
 * schedule()'s tail on a foreign CPU — the tail's unlock and
 * current_pid writes must never run twice.
 *
 * Frame walk done right: the capture lives in pure asm
 * (sched_park_capture in arch/x86/ctx_sw.S), entered with `call` and
 * no prologue, so %rbp is schedule()'s frame and 8(%rbp) its return
 * address by construction — no compiler builtins involved. The parked
 * rip is the return into schedule()'s CALLER (yield / do_waitpid /
 * do_exit), never into schedule()'s own tail: a resume into the tail
 * would run the publish/unlock/switch sequence twice (this exact bug
 * shipped once as `movq (%rsp), %rax` in the asm capture and hung
 * every voluntary switch), while a resume into the caller simply
 * continues it. The older revisions failed twice here: a noinline
 * helper reading (%%rbp) on entry (gcc omits the frame of such a
 * leaf, so the walk started one frame too deep and parked the
 * CALLER's return address, e.g. the address after `call do_waitpid`
 * in sys_linux_wait4), and the __builtin_frame/return_address inline
 * form (correct only while the compiler keeps the frame and ABI shape
 * it was written against; GCC also lowers its return_address to
 * *(rbp+8), i.e. return-to-caller, which is the semantic this capture
 * preserves). A thread resumed without an intervening timer preempt
 * (which would have re-parked it correctly via resume_iretq) then
 * continued AFTER its own syscall helper — skipping the reap in
 * do_waitpid and returning the parked rip as the syscall result.
 * Threads that were preempted first behaved, which is why heavy
 * workloads (thdemo) passed while a single spawn/block/resume
 * tripped it deterministically.
 * switch_save_only has just captured the live callee-saved GPRs, which
 * the caller needs; rip/rsp/rbp/rflags are overridden, because a resume
 * that keeps schedule()'s own rbp runs the caller's frame accesses
 * (locals, leave/ret) on the wrong frame. */
__attribute__((always_inline))
static inline void sched_park_as_returned(proc_t *cur) {
    sched_park_capture(cur);
}

/* Posted events so far, and what each napping slot saw before it tested
 * its condition. */
static volatile unsigned io_seq;
static unsigned nap_seq[MAX_PROCS];

unsigned io_event_seq(void) {
    return __atomic_load_n(&io_seq, __ATOMIC_ACQUIRE);
}

/* Make napping slots runnable. Takes no lock, so any path may post: a slot
 * shows PROC_BLOCKED with a nap only once its context is saved. */
static void end_naps(int kinds) {
    int i;
    for (i = 1; i < MAX_PROCS; i++)
        if (procs[i].state == PROC_BLOCKED && (procs[i].nap & kinds))
            (void)__sync_bool_compare_and_swap(&procs[i].state, PROC_BLOCKED, PROC_READY);
}

void io_event_post(void) {
    __atomic_add_fetch(&io_seq, 1U, __ATOMIC_SEQ_CST);
    end_naps(NAP_IO);
}

/* Publish a slot whose context is complete: runnable after a plain yield,
 * asleep for a nap. Seeing the sequence move after publishing covers a post
 * whose scan ran just before. */
static void publish_parked(proc_t *p) {
    if (!p->nap) {
        p->state = PROC_READY;
        return;
    }
    __atomic_store_n(&p->state, PROC_BLOCKED, __ATOMIC_SEQ_CST);
    if (p->nap == NAP_IO && __atomic_load_n(&io_seq, __ATOMIC_SEQ_CST) != nap_seq[p->pid])
        (void)__sync_bool_compare_and_swap(&p->state, PROC_BLOCKED, PROC_READY);
}

/* pid 0 is the shell and the foreground frame: the desktop is painted from
 * its loops, so it rests a round at a time instead of leaving the run queue. */
/* What pid 0 saw posted before it tested its condition. */
static unsigned frame_seq;
static int frame_posted(void) {
    return io_event_seq() != frame_seq;
}

static void nap(int kind, unsigned seq) {
    proc_t *cur = proc_get(current_pid);
    if (!cur || cur->pid == 0) {
        frame_seq = seq;
        (void)idle_rest(kind == NAP_IO ? frame_posted : 0);
        return;
    }
    arch_irq_disable();
    nap_seq[cur->pid] = seq;
    cur->nap = kind;
    cur->state = PROC_SWITCHING;
    schedule();
    cur->nap = 0;
}

void io_event_nap(unsigned seq) {
    nap(NAP_IO, seq);
}

void tick_nap(void) {
    nap(NAP_TIME, 0);
}

/* proc_t.resting: set while inside idle_rest, and left behind by a halt. */
#define IDLE_RESTS  1
#define IDLE_HALTED 2

/* 1 when a process other than the caller has work: ready and not itself in
 * idle_rest. A hint, read without the lock. */
static int others_ready(void) {
    int i;
    for (i = 0; i < MAX_PROCS; i++)
        if (i != current_pid && procs[i].state == PROC_READY && !(procs[i].resting & IDLE_RESTS)) return 1;
    return 0;
}

/* Several processes may rest at once, each waiting for something of its own,
 * so the round after a halt yields: every one gets to look at what the
 * interrupt brought. */
int idle_rest(int (*pending)(void)) {
    proc_t *cur = proc_get(current_pid);
    int halted = 0;
    if (!cur || !sched_ready) {
        arch_cpu_relax();
        return 0;
    }
    if (cur->resting == IDLE_HALTED || others_ready()) {
        cur->resting = IDLE_RESTS;
        yield();
        cur->resting = 0;
    } else {
        cur->resting = IDLE_RESTS;
        arch_irq_disable();
        halted = !pending || !pending();
        if (halted) arch_irq_enable_halt();
        else arch_irq_enable();
        cur->resting = halted ? IDLE_HALTED : 0;
    }
    return halted;
}

void schedule(void) {
    /* Callee-saved discipline (ADR-0014, enforced by -ffixed-rbx/r12-r15
     * on this TU in the Makefile): the voluntary switch below saves the
     * live registers, which are schedule()'s, not the caller's. With the
     * five callee-saved registers reserved, the compiler cannot put
     * schedule() locals in them, so the caller's set rides through every
     * switch untouched; rbp rides in ctx.rbp via the park. Removing a
     * -ffixed flag silently reopens the hang where do_waitpid resumed
     * with schedule()'s r13d as its pid and matched nothing forever. */
    cpu_t *me = this_cpu();
    int vm_only = !me->is_bsp;
    spin_lock(&sched_lock);
    int next = sched_next_locked(current_pid, vm_only ? SCHED_PICK_VM : SCHED_PICK_ANY);
    if (next < 0) {
        /* No work: park into this CPU's idle context.  The idle loop
         * claims again on the next tick/wake (the BSP idle claims
         * everything, an AP only CLONE_VM threads), so a woken waiter is
         * always picked up.  current_pid -1 marks the CPU idle. */
        proc_t *cur = proc_get(current_pid);
        if (!cur) {
            current_pid = -1;
            spin_unlock(&sched_lock);
            return;
        }
        /* A plain yield with nobody else to run keeps the CPU: parking it
         * cost an AP thread the wait for the next tick, or for the next
         * full scan, on every sched_yield. A blocked or dead context
         * still parks. */
        if (cur->state == PROC_SWITCHING && !cur->nap) {
            cur->state = PROC_RUNNING;
            spin_unlock(&sched_lock);
            return;
        }
        int cpu = me->cpu_id;
        /* Publish only with a complete context: save under the lock
         * (a BLOCKED or ZOMBIE thread keeps its state, and no one claims
         * it until a wake), then set the resume point and publish. */
        switch_save_only(cur);
        sched_park_as_returned(cur);
        if (cur->state == PROC_SWITCHING) publish_parked(cur);
        current_pid = -1;
        spin_unlock_keep_irq(&sched_lock);
        sched_rearm_kgs();
        /* The idle context is stateless: re-entry at the loop top, on
         * its private per-CPU stack.  A park that preserved the live
         * frame would resume it on whichever stack the loop happened
         * to be running (the 2 KB AP stub stack early on), where the
         * 100 Hz IPI ISRs clobber the saved frame between parks. */
        ap_idle_proc[cpu].ctx.rip = (uint64_t)smp_ap_idle_loop;
        ap_idle_proc[cpu].ctx.rsp =
            (uint64_t)&ap_idle_stack[cpu][sizeof(ap_idle_stack[0])];
        ap_idle_proc[cpu].ctx.cr3 = sched_idle_cr3;
        switch_to_notrap(cur, &ap_idle_proc[cpu]);
        return;
    }
    if (next == current_pid) {
        proc_t *k = proc_get(current_pid);
        if (k && k->state == PROC_SWITCHING) k->state = PROC_RUNNING;
        spin_unlock(&sched_lock);
        return;
    }
    proc_t *cur = proc_get(current_pid);
    proc_t *nxt = proc_get(next);
    if (!cur || !nxt) {
        if (cur && cur->state == PROC_SWITCHING) cur->state = PROC_RUNNING;
        spin_unlock(&sched_lock);
        return;
    }
    /* Save per-process brk/mmap state.  An AP only ever switches
     * between CLONE_VM threads (same address space), so it never
     * touches the shared view; the BSP swaps under mm_lock so an AP
     * brk/mmap syscall cannot interleave it. */
    irqflags_t mflags;
    spin_lock_irqsave(&mm_lock, &mflags);
    mm_view_enter(nxt);
    current_pid = next;
    spin_unlock_irqrestore(&mm_lock, mflags);
    /* Capture the continuation while the thread is still PROC_SWITCHING
     * (never claimable), publish it as READY only once the ctx is
     * complete, then switch load-only: whichever CPU claims the thread
     * later resumes a valid context. */
    switch_save_only(cur);
    sched_park_as_returned(cur);
    if (cur->state == PROC_SWITCHING) publish_parked(cur);
    spin_unlock_keep_irq(&sched_lock);
    sched_rearm_kgs();
    switch_to_notrap(cur, nxt);
}

void yield(void) {
    proc_t *cur = proc_get(current_pid);
    if (cur) {
        /* IF must stay off from the state transition through the save:
         * between READY (claimable) and the completed ctx save, another
         * CPU's claim would resume a stale context.  PROC_SWITCHING
         * makes the thread unclaimable; schedule() publishes it READY
         * only after the save.  schedule() re-enables on every path
         * that returns (and the resumed thread returns with IF=1). */
        arch_irq_disable();
        cur->state = PROC_SWITCHING;
        schedule();
    }
}

void do_exit(int code) {
    proc_t *self = proc_get(current_pid);
    /* Linux exit order: a CLONE_CHILD_CLEARTID thread zeroes its tid word
     * and wakes one waiter there (pthread_join) while its window is still
     * the live one, and every process drops its descriptors now, not at
     * reap, so a reader blocked on a pipe sees EOF as soon as the last
     * writer exits. Both run before sched_lock: futex_wake and kfclose
     * take their own leaf locks. */
    if (self && self->clear_child_tid &&
        user_range_ok((unsigned long)self->clear_child_tid, sizeof(int)) &&
        user_page_present(read_cr3(), (unsigned long)self->clear_child_tid)) {
        *(volatile int *)(unsigned long)self->clear_child_tid = 0;
        futex_wake((unsigned long)self->clear_child_tid, 1);
        self->clear_child_tid = 0;
    }
    if (self) kfd_view_release(self);
    pcspk_release(current_pid);
    spin_lock(&sched_lock);
    proc_t *cur = proc_get(current_pid);
    if (!cur) { spin_unlock(&sched_lock); return; }
    cur->exit_code = code;
    /* Charge CPU (exit-time, like Linux): a CLONE_THREAD child adds to its
     * group leader, a process child to its parent's RUSAGE_CHILDREN. */
    if (cur->autoreap) {
        if (cur->tgid >= 0 && cur->tgid < MAX_PROCS && cur->tgid != current_pid) {
            proc_t *lead = &procs[cur->tgid];
            if (lead->state != PROC_FREE)
                lead->cpu_ticks += cur->cpu_ticks;
        }
    } else if (cur->parent_pid >= 0 && cur->parent_pid < MAX_PROCS &&
               cur->parent_pid != current_pid) {
        proc_t *par = &procs[cur->parent_pid];
        if (par->state != PROC_FREE)
            par->child_cpu_ticks += cur->cpu_ticks;
    }
    /* The kernel stack CANNOT be freed here: under SMP the zombie still
     * runs its exit tail (schedule's save/switch) on it, and a concurrent
     * proc_create would hand the same stack to a live thread.  The stack
     * and the page tables are freed by the reaper (do_waitpid) after the
     * zombie has switched away; procs[].exited no longer means "stack
     * freed" (it is kept for the historical waitpid check, which then
     * frees everything exactly once). */
    cur->state = PROC_ZOMBIE;
    cur->exited = 1;
    if (cur->parent_pid >= 0) {
        proc_t *parent = proc_get(cur->parent_pid);
        signal_notify_locked(parent, LINUX_SIGCHLD);
        if (parent && parent->state == PROC_BLOCKED)
            parent->state = PROC_READY;
        wake_child_waiters_locked(cur->parent_pid);
    }
    /* A dead leader stays unreaped until its last thread is gone
     * (waitpid_scan), so a thread's exit is also news for the parent
     * waiting on that leader. */
    if (cur->autoreap) {
        proc_t *lead = proc_get(cur->tgid);
        if (lead && lead->state == PROC_ZOMBIE && lead->parent_pid >= 0) {
            proc_t *lp = proc_get(lead->parent_pid);
            signal_notify_locked(lp, LINUX_SIGCHLD);
            if (lp && lp->state == PROC_BLOCKED) lp->state = PROC_READY;
            wake_child_waiters_locked(lead->parent_pid);
        }
    }
    spin_unlock(&sched_lock);
    schedule();
}

/* do_thread_spawn(fn, stack, arg) - create a 1:1 kernel thread that shares
 * the caller's address space (CLONE_VM).  Unlike do_clone, whose child
 * frame is ambiguous, this one starts cleanly at fn(arg) on the given
 * stack:
 *
 *   child RIP = fn, child RSP = stack, child RDI = arg (SysV first arg),
 *   entered through the same user_trampoline + iretq path as proc_create.
 *
 * The caller (pthread-like user code) owns the stack: it must be allocated
 * before the call (8 KB each per the roadmap) with its TOP passed here,
 * and must stay alive until the thread is joined.  fn and stack must lie
 * in the user window (checked by the syscall wrapper).  The thread shares
 * CR3, the fd view and (by the schedule() CLONE_VM rule) the live
 * brk/mmap view with its parent; the parent joins it with do_waitpid,
 * which reaps the exit code without freeing the shared page tables.
 * Returns the child PID, or -1 when no slot or stack is usable. */
long do_thread_spawn(unsigned long fn, unsigned long stack,
                     unsigned long arg) {
    proc_t *cur = proc_get(current_pid);
    if (!cur) return -1;
    if (!fn || !stack) return -1;

    spin_lock(&sched_lock);
    cwd_sync_current_locked();
    int pid;
    for (pid = 1; pid < MAX_PROCS; pid++)
        if (procs[pid].state == PROC_FREE) break;
    if (pid >= MAX_PROCS) { spin_unlock(&sched_lock); return -1; }

    proc_t *child = &procs[pid];
    kmemset(child, 0, sizeof(proc_t));
    child->pid = pid;
    child->state = PROC_SWITCHING;
    child->parent_pid = current_pid;
    proc_inherit_ids(child, cur);
    child->clone_flags = CLONE_VM;
    child->wq_next = WQ_NONE;
    child->sigs = sigstate_share(cur->sigs);
    if (cur->sigs && !child->sigs) {
        child->state = PROC_FREE;
        spin_unlock(&sched_lock);
        return -1;
    }
    child->rl_as_max = cur->rl_as_max;
    child->rl_cpu_max = cur->rl_cpu_max;
    child->rl_nofile_max = cur->rl_nofile_max;
    child->cpu_ticks = 0;
    child->cpu_kill_pending = 0;
    kmemcpy(child->cwd, cur->cwd, PROC_CWD_LEN);
    kstrncpy(child->name, cur->name, sizeof(child->name) - 1);

    uint64_t kstack_top = alloc_kstack();
    if (!kstack_top) { spin_unlock(&sched_lock); return -1; }
    child->kstack = kstack_top;
    /* A spawned thread starts at fn(arg) with integer registers only;
     * its FPU starts from the clean default, never the spawner's live
     * registers (float args would need XMM inheritance, which the
     * arg-passing contract does not carry: fn takes one integer arg). */
    child->fpu_save = fpu_alloc_clean();
    if (!child->fpu_save) {
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock(&sched_lock);
        return -1;
    }

    /* Share the address space; inherit the current brk/mmap view.  The
     * live view stays in the globals while threads run (schedule() skips
     * save/load for CLONE_VM), so these copies are only the starting
     * point a future per-mm design would replace. */
    child->ctx.cr3 = cur->ctx.cr3;
    child->brk = cur->brk;
    child->brk_limit = cur->brk_limit;
    child->mmap_cur = cur->mmap_cur;
    child->vma = cur->vma ? cur->vma : &vma_legacy;
    /* Threads share the address space and the fd view (CLONE_VM rule);
     * the view refcount, not the entries, records the new owner. */
    kfd_view_share(child);
    proc_sec_inherit(child->pid, current_pid);

    /* iretq frame [rip, cs, rflags, rsp, ss]: start at fn(arg). */
    unsigned long *frame = (unsigned long *)(kstack_top - 40);
    frame[0] = fn;
    frame[1] = (unsigned long)(GDT64_USER_CODE_SEL | 3);
    frame[2] = 0x202;
    frame[3] = stack;
    frame[4] = (unsigned long)(GDT64_USER_DATA_SEL | 3);

    child->ctx.rip = (uint64_t)user_trampoline;
    child->ctx.rsp = (uint64_t)frame;
    child->ctx.rflags = 0x200;
    child->ctx.rdi = arg;
    child->ctx.rax = 0;

    if (proc_count <= pid) proc_count = pid + 1;
    child->state = PROC_READY;
    {
        int home = this_cpu()->cpu_id;
        spin_unlock(&sched_lock);
        rq_enqueue(home, pid);
        return pid;
    }
}

/* do_clone(flags, newsp) - create a thread or process.
 * CLONE_VM: share address space (same CR3).
 * CLONE_FILES: share fd view (refcount bump, entries shared).
 * Without either flag the child is isolated: fresh window plus a
 * private fd-view copy. Returns child PID to parent, 0 to child. */
long do_clone(long flags, long newsp) {
    int cflags = (int)flags;
    proc_t *cur = proc_get(current_pid);
    if (!cur) return -1;

    spin_lock(&sched_lock);
    cwd_sync_current_locked();
    int pid;
    for (pid = 1; pid < MAX_PROCS; pid++)
        if (procs[pid].state == PROC_FREE) break;
    if (pid >= MAX_PROCS) { spin_unlock(&sched_lock); return -1; }

    proc_t *child = &procs[pid];
    kmemset(child, 0, sizeof(proc_t));
    child->pid = pid;
    child->state = PROC_SWITCHING;
    child->parent_pid = current_pid;
    proc_inherit_ids(child, cur);
    child->clone_flags = cflags;
    kmemcpy(child->cwd, cur->cwd, PROC_CWD_LEN);
    child->rl_as_max = cur->rl_as_max;
    child->rl_cpu_max = cur->rl_cpu_max;
    child->rl_nofile_max = cur->rl_nofile_max;
    child->cpu_ticks = 0;
    child->cpu_kill_pending = 0;
    kstrncpy(child->name, cur->name, sizeof(child->name) - 1);

    uint64_t kstack_top = alloc_kstack();
    if (!kstack_top) { spin_unlock(&sched_lock); return -1; }
    child->kstack = kstack_top;
    /* Fresh FPU default like thread_spawn: a clone child resumes at its
     * own entry with clean float state, never the parent's live regs. */
    child->fpu_save = fpu_alloc_clean();
    if (!child->fpu_save) {
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock(&sched_lock);
        return -1;
    }

    if (cflags & CLONE_VM) {
        child->ctx.cr3 = cur->ctx.cr3;
        child->vma = cur->vma ? cur->vma : &vma_legacy;
    } else {
        uint64_t new_cr3 = pt_clone_user(read_cr3());
        child->ctx.cr3 = new_cr3 ? new_cr3 : read_cr3();
        child->vma = vma_ctx_alloc();
        if (!child->vma) {
            if (new_cr3) pt_free_user(new_cr3);
            fpu_free_proc(child);
            free_kstack(kstack_top);
            child->kstack = 0;
            child->state = PROC_FREE;
            spin_unlock(&sched_lock);
            return -1;
        }
    }
    proc_sec_inherit(child->pid, current_pid);
    if (cflags & CLONE_FILES)
        kfd_view_share(child);
    else if (!kfd_view_copy(child, cur)) {
        if (!(cflags & CLONE_VM)) {
            if (child->ctx.cr3 != cur->ctx.cr3)
                pt_free_user(child->ctx.cr3);
            if (child->vma && child->vma != cur->vma
                && child->vma != &vma_legacy)
                vma_ctx_free(child->vma);
            child->vma = 0;
        }
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock(&sched_lock);
        return -12;
    }
    child->sigs = (cflags & LINUX_CLONE_SIGHAND) ? sigstate_share(cur->sigs)
                                                  : sigstate_fork(cur->sigs);
    if (cur->sigs && !child->sigs) {
        kfd_view_release(child);
        if (!(cflags & CLONE_VM)) {
            if (child->ctx.cr3 != cur->ctx.cr3)
                pt_free_user(child->ctx.cr3);
            if (child->vma && child->vma != cur->vma
                && child->vma != &vma_legacy)
                vma_ctx_free(child->vma);
            child->vma = 0;
        }
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock(&sched_lock);
        return -12;
    }

    child->brk = cur->brk;
    child->brk_limit = cur->brk_limit;
    child->mmap_cur = cur->mmap_cur;

    unsigned long *frame = (unsigned long *)(kstack_top - 40);
    frame[0] = (unsigned long)(newsp ? newsp : cur->ctx.rsp);
    frame[1] = (unsigned long)(GDT64_USER_CODE_SEL | 3);
    frame[2] = 0x202;
    frame[3] = (unsigned long)(newsp ? newsp : cur->ctx.rsp);
    frame[4] = (unsigned long)(GDT64_USER_DATA_SEL | 3);

    child->ctx.rip = (uint64_t)user_trampoline;
    child->ctx.rsp = (uint64_t)frame;
    child->ctx.rflags = 0x200;
    child->ctx.rax = 0;

    if (proc_count <= pid) proc_count = pid + 1;
    child->state = PROC_READY;
    {
        int home = this_cpu()->cpu_id;
        int vm_child = (cflags & CLONE_VM) ? 1 : 0;
        spin_unlock(&sched_lock);
        if (vm_child)
            rq_enqueue(home, pid);
        return pid;
    }
}

/* do_fork() - true fork with copy-on-write pages.
 *
 * The child gets a fresh user window sharing the parent's present
 * data pages read-only (cow_fork_window); the first write in either
 * window privatizes through the #PF resolve path. VMA bookkeeping is
 * deep-copied so later mmap/munmap never cross. The child resumes at
 * the parent's trapped syscall return (sc_rip from the entry asm,
 * user rsp parked in the PCB by the entry xchg) with rax forced 0;
 * the parent returns the child pid normally through sysretq.
 *
 * Scope, fail-closed: isolated non-CLONE_VM processes only. The
 * legacy pid-0 shared window cannot be RO-marked without faulting
 * the shell itself (use mrun first), and a CLONE_VM thread forking
 * would duplicate shared state (use do_clone). Both refuse with
 * -ENOSYS, never a half-built child. OOM at any step releases what
 * was claimed and refuses. Runs cli like proc_spawn_elf_inner: table
 * construction plus READY publish are atomic against the preempt. */
/* The calling pid's syscall frame (docs/spec/smp-sched.md, Linux process
 * ABI): it ends at the kernel-stack top the entry saved, which must be a
 * real stack slot end, and is only trusted when its user rip lies in the
 * user window (a ring-3 syscall). */
const syscall_frame_t *syscall_frame_current(void) {
    int pid = current_pid;
    unsigned long top;
    const syscall_frame_t *f;
    if (pid < 0 || pid >= MAX_PROCS) return 0;
    top = sc_top_save[pid];
    if (!kstack_is_slot_end(top)) return 0;
    f = (const syscall_frame_t *)(top - sizeof(syscall_frame_t));
    if (f->rip < USER_LOAD_BASE || f->rip >= USER_LOAD_END) return 0;
    return f;
}

/* Every register Linux preserves across a syscall, copied into a child's
 * PCB so it resumes after the syscall exactly like the caller. */
static void ctx_from_frame(ctx_regs_t *c, const syscall_frame_t *f) {
    c->rbx = f->rbx;
    c->rbp = f->rbp;
    c->r12 = f->r12;
    c->r13 = f->r13;
    c->r14 = f->r14;
    c->r15 = f->r15;
    c->rdi = f->rdi;
    c->rsi = f->rsi;
    c->rdx = f->rdx;
    c->r10 = f->r10;
    c->r8 = f->r8;
    c->r9 = f->r9;
}

/* First code a fork or clone child runs (fork_trampoline, its own window
 * live): store its tid at the CLONE_CHILD_SETTID address. A copy-on-write
 * page privatizes through the #PF path, never touching the parent's. */
void fork_child_settid(void) {
    proc_t *p = proc_get(current_pid);
    if (!p || !p->set_child_tid) return;
    if (user_range_ok((unsigned long)p->set_child_tid, sizeof(int)) &&
        user_page_present(read_cr3(), (unsigned long)p->set_child_tid))
        *(volatile int *)(unsigned long)p->set_child_tid = current_pid;
    p->set_child_tid = 0;
}

long do_fork(void) {
    return do_fork_ex(0, 0);
}

/* A fork that fails names the resource that ran out (failure paths
 * report): -ENOMEM alone cannot tell a heap leak from a full stack pool. */
static void fork_report(const char *what) {
    unsigned long used = 0, free_b = 0, arena = 0;
    dlmalloc_usage(&used, &free_b, &arena);
    kprintf("fork: %s exhausted (pid %d, heap used=%luK free=%luK)\n",
            what, current_pid, used / 1024, free_b / 1024);
}

/* Thread group a slot belongs to: the leader's pid for a CLONE_THREAD
 * member, the slot itself otherwise. Children are recorded under it. */
static int proc_group(const proc_t *p) {
    return p->autoreap ? p->tgid : p->pid;
}

int proc_group_of(int pid) {
    const proc_t *p = proc_get(pid);
    const int group = p ? proc_group(p) : pid;
    return group >= 0 && group < MAX_PROCS ? group : pid;
}

/* 1 when child belongs to the caller's process: recorded under its thread
 * group, or created by this very thread (SYS_THREAD_SPAWN joins). */
static int child_of_current(const proc_t *child) {
    const proc_t *cur = proc_get(current_pid);
    if (child->parent_pid == current_pid) return 1;
    return cur && cur->autoreap && child->parent_pid == proc_group(cur);
}

/* Wake the threads of a process sleeping in wait4: a child may be waited
 * for by any of them. Caller holds sched_lock. */
void wake_child_waiters_locked(int parent) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        proc_t *p = &procs[i];
        if (p->state != PROC_BLOCKED || !p->wait_child) continue;
        if (i == parent || (p->autoreap && p->tgid == parent)) p->state = PROC_READY;
    }
}

/* Give a fork child its parent's break, map cursor and VMA tree. The
 * running address space lives in the globals (mm_view_enter); the PCB
 * fields are what it was when it last left the CPU, and a thread's PCB
 * never held it at all. child->vma is 0 when memory ran out. */
static void fork_copy_mm(proc_t *child, proc_t *cur) {
    proc_t *owner = mm_owner(cur);
    irqflags_t mflags;
    spin_lock_irqsave(&mm_lock, &mflags);
    if (owner == mm_view_holder) {
        child->brk = g_brk;
        child->brk_limit = g_brk_limit;
        child->mmap_cur = user_mmap_cur;
    } else {
        child->brk = owner->brk;
        child->brk_limit = owner->brk_limit;
        child->mmap_cur = owner->mmap_cur;
    }
    child->vma = vma_ctx_copy(cur->vma);
    spin_unlock_irqrestore(&mm_lock, mflags);
}

/* One line per region of the caller's address space, lowest address first
 * within each group: the image with its break, the mappings, the stack. */
unsigned arch_proc_maps(char *buf, unsigned cap) {
    vma_node_t *stack[VMA_WALK_DEPTH];
    vma_node_t *x;
    irqflags_t mflags;
    unsigned n = 0;
    int sp = 0;
    if (cap < PROC_MAPS_LINE * 2U) return 0;
    spin_lock_irqsave(&mm_lock, &mflags);
    n += (unsigned)ksnprintf(buf, cap, "%lx-%lx rwxp 00000000 00:00 0 %s\n",
                             (unsigned long)USER_LOAD_BASE, g_brk, "[heap]");
    x = vma_live_root;
    while ((x != VMA_NIL || sp > 0) && cap - n > PROC_MAPS_LINE * 2U) {
        while (x != VMA_NIL && sp < VMA_WALK_DEPTH) {
            stack[sp++] = x;
            x = x->left;
        }
        x = stack[--sp];
        n += (unsigned)ksnprintf(buf + n, cap - n, "%lx-%lx rw-p %lx 00:00 0\n",
                                 x->base, x->base + x->len, x->f_file ? x->f_off : 0UL);
        x = x->right;
    }
    spin_unlock_irqrestore(&mm_lock, mflags);
    n += (unsigned)ksnprintf(buf + n, cap - n, "%lx-%lx rw-p 00000000 00:00 0 [stack]\n",
                             (unsigned long)USER_STACK_BASE, (unsigned long)USER_STACK_TOP);
    return n;
}

long do_fork_ex(uint64_t set_tid, uint64_t clear_tid) {
    proc_t *cur = proc_get(current_pid);
    proc_t *child;
    uint64_t new_cr3;
    uint64_t kstack_top;
    irqflags_t sflags;
    int pid;
    unsigned long urip;
    unsigned long ursp;
    if (!cur) return -38;
    if (current_pid == 0) return -38;
    if ((cur->clone_flags & CLONE_VM) && cur->vma == &vma_legacy) return -38;
    if (!cur->ctx.cr3) return -38;
    irqflags_t fflags = spin_save_irq();
    new_cr3 = cow_fork_window(cur->ctx.cr3);
    if (!new_cr3) { spin_restore_irq(fflags); fork_report("page tables"); return -12; }
    /* The parent's data pages just became read-only CoW shares. A sibling
     * thread on another CPU kept its writable translation and wrote straight
     * into frames the child now shares (the forked FreeDom renderer read the
     * parent's later pointers as garbage), so its TLB is shot down before
     * the child exists. */
    tlb_shootdown(cur->ctx.cr3);
    urip = (unsigned long)this_cpu()->sc_rip;
    ursp = (unsigned long)cur->kstack;
    if (urip < USER_LOAD_BASE || urip >= USER_LOAD_END ||
        ursp < USER_LOAD_BASE || ursp >= USER_LOAD_END) {
        cow_release_window(new_cr3);
        pt_free_user(new_cr3);
        spin_restore_irq(fflags);
        return -38;
    }
    spin_lock_irqsave(&sched_lock, &sflags);
    pid = alloc_pid_locked();
    if (pid < 0) {
        spin_unlock_irqrestore(&sched_lock, sflags);
        cow_release_window(new_cr3);
        pt_free_user(new_cr3);
        spin_restore_irq(fflags);
        return -11;
    }
    child = &procs[pid];
    kmemset(child, 0, sizeof(proc_t));
    child->pid = pid;
    child->state = PROC_SWITCHING;
    child->parent_pid = proc_group(cur);
    proc_inherit_ids(child, cur);
    child->clone_flags = 0;
    child->rl_as_max = cur->rl_as_max;
    child->rl_cpu_max = cur->rl_cpu_max;
    child->rl_nofile_max = cur->rl_nofile_max;
    child->cpu_ticks = 0;
    child->cpu_kill_pending = 0;
    kstrncpy(child->name, cur->name, sizeof(child->name) - 1);
    child->cred = cur->cred;
    child->umask = cur->umask;
    /* Live bases, not PCB shadows: the running parent's FSBASE lives
     * in the MSR (the PCB field refreshes on switch-out) and its FPU
     * regs live in the CPU (the PCB image refreshes on switch-out).
     * The child resumes user code directly, never through glibc init,
     * so it inherits both exactly: %fs-relative TLS and pending
     * float state survive the fork bit-identical. */
    child->fsbase = rdmsr(MSR_FSBASE);
    kstack_top = alloc_kstack();
    if (!kstack_top) {
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        cow_release_window(new_cr3);
        pt_free_user(new_cr3);
        spin_restore_irq(fflags);
        fork_report("kernel stacks");
        return -12;
    }
    child->kstack = kstack_top;
    child->fpu_save = fpu_alloc_clean();
    if (!child->fpu_save) {
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        cow_release_window(new_cr3);
        pt_free_user(new_cr3);
        spin_restore_irq(fflags);
        fork_report("fpu state");
        return -12;
    }
    __asm__ volatile("fxsave (%0)" :: "r"(child->fpu_save) : "memory");
    fork_copy_mm(child, cur);
    if (!child->vma) {
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        cow_release_window(new_cr3);
        pt_free_user(new_cr3);
        spin_restore_irq(fflags);
        fork_report("vma context");
        return -12;
    }
    proc_sec_inherit(pid, current_pid);
    exec_image_inherit(pid, proc_group(cur));
    /* Fork copies the fd view like the VMA context: the child closes
     * without touching the parent's handles and vice versa. */
    if (!kfd_view_copy(child, cur)) {
        vma_ctx_free(child->vma);
        child->vma = 0;
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        cow_release_window(new_cr3);
        pt_free_user(new_cr3);
        spin_restore_irq(fflags);
        fork_report("descriptor view");
        return -12;
    }
    child->sigs = sigstate_fork(cur->sigs);
    if (cur->sigs && !child->sigs) {
        kfd_view_release(child);
        vma_ctx_free(child->vma);
        child->vma = 0;
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        cow_release_window(new_cr3);
        pt_free_user(new_cr3);
        spin_restore_irq(fflags);
        fork_report("signal state");
        return -12;
    }
    {
        unsigned long *frame = (unsigned long *)(kstack_top - 40);
        frame[0] = urip;
        frame[1] = (unsigned long)(GDT64_USER_CODE_SEL | 3);
        frame[2] = 0x202;
        frame[3] = ursp;
        frame[4] = (unsigned long)(GDT64_USER_DATA_SEL | 3);
    }
    child->ctx.rip = (uint64_t)fork_trampoline;
    child->ctx.rsp = child->kstack - 40;
    child->ctx.cr3 = new_cr3;
    child->ctx.rflags = 0x202;
    child->ctx.rax = 0;
    {
        const syscall_frame_t *sf = syscall_frame_current();
        if (sf) ctx_from_frame(&child->ctx, sf);
    }
    child->tgid = pid;
    child->set_child_tid = set_tid;
    child->clear_child_tid = clear_tid;
    if (proc_count <= pid) proc_count = pid + 1;
    child->state = PROC_READY;
    spin_unlock_irqrestore(&sched_lock, sflags);
    spin_restore_irq(fflags);
    return pid;
}

/* NPTL thread (clone with CLONE_VM|CLONE_SIGHAND|CLONE_THREAD): same
 * window and fd view, resumes after the syscall on newsp with the caller's
 * registers, FSBASE = tls, joins the caller's thread group and is reaped
 * automatically. *parent_tid is written before the child is published. */
static long do_clone_thread(unsigned long flags, unsigned long newsp,
                            unsigned long ptid, unsigned long ctid,
                            unsigned long tls) {
    proc_t *cur = proc_get(current_pid);
    const syscall_frame_t *sf = syscall_frame_current();
    proc_t *child;
    irqflags_t sflags;
    uint64_t kstack_top;
    int pid, home;
    if (!cur || !sf) return -38;
    if (newsp < USER_LOAD_BASE || newsp > USER_LOAD_END) return -22;
    if ((flags & LINUX_CLONE_SETTLS) && (tls < USER_LOAD_BASE || tls >= USER_LOAD_END))
        return -22;
    if ((flags & LINUX_CLONE_PARENT_SETTID) && !user_range_ok(ptid, sizeof(int)))
        return -14;
    if ((flags & (LINUX_CLONE_CHILD_SETTID | LINUX_CLONE_CHILD_CLEARTID)) &&
        !user_range_ok(ctid, sizeof(int)))
        return -14;
    spin_lock_irqsave(&sched_lock, &sflags);
    cwd_sync_current_locked();
    pid = alloc_pid_locked();
    if (pid < 0) { spin_unlock_irqrestore(&sched_lock, sflags); return -11; }
    child = &procs[pid];
    kmemset(child, 0, sizeof(proc_t));
    child->pid = pid;
    child->state = PROC_SWITCHING;
    child->parent_pid = current_pid;
    proc_inherit_ids(child, cur);
    child->clone_flags = CLONE_VM | CLONE_FILES;
    child->tgid = cur->autoreap ? cur->tgid : current_pid;
    child->autoreap = 1;
    child->rl_as_max = cur->rl_as_max;
    child->rl_cpu_max = cur->rl_cpu_max;
    child->rl_nofile_max = cur->rl_nofile_max;
    child->cred = cur->cred;
    child->umask = cur->umask;
    kmemcpy(child->cwd, cur->cwd, PROC_CWD_LEN);
    kstrncpy(child->name, cur->name, sizeof(child->name) - 1);
    kstack_top = alloc_kstack();
    if (!kstack_top) {
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        return -12;
    }
    child->kstack = kstack_top;
    child->fpu_save = fpu_alloc_clean();
    if (!child->fpu_save) {
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        return -12;
    }
    child->ctx.cr3 = read_cr3();
    child->vma = cur->vma ? cur->vma : &vma_legacy;
    kfd_view_share(child);
    child->sigs = sigstate_share(cur->sigs);
    if (cur->sigs && !child->sigs) {
        kfd_view_release(child);
        fpu_free_proc(child);
        free_kstack(kstack_top);
        child->kstack = 0;
        child->state = PROC_FREE;
        spin_unlock_irqrestore(&sched_lock, sflags);
        return -12;
    }
    proc_sec_inherit(child->pid, current_pid);
    child->brk = cur->brk;
    child->brk_limit = cur->brk_limit;
    child->mmap_cur = cur->mmap_cur;
    child->fsbase = (flags & LINUX_CLONE_SETTLS) ? (uint64_t)tls : rdmsr(MSR_FSBASE);
    if (flags & LINUX_CLONE_CHILD_SETTID) child->set_child_tid = ctid;
    if (flags & LINUX_CLONE_CHILD_CLEARTID) child->clear_child_tid = ctid;
    {
        unsigned long *frame = (unsigned long *)(kstack_top - 40);
        frame[0] = (unsigned long)sf->rip;
        frame[1] = (unsigned long)(GDT64_USER_CODE_SEL | 3);
        frame[2] = 0x202;
        frame[3] = newsp;
        frame[4] = (unsigned long)(GDT64_USER_DATA_SEL | 3);
    }
    child->ctx.rip = (uint64_t)fork_trampoline;
    child->ctx.rsp = kstack_top - 40;
    child->ctx.rflags = 0x202;
    child->ctx.rax = 0;
    ctx_from_frame(&child->ctx, sf);
    if (proc_count <= pid) proc_count = pid + 1;
    spin_unlock_irqrestore(&sched_lock, sflags);
    if (flags & LINUX_CLONE_PARENT_SETTID) *(volatile int *)ptid = pid;
    spin_lock_irqsave(&sched_lock, &sflags);
    child->state = PROC_READY;
    home = this_cpu()->cpu_id;
    spin_unlock_irqrestore(&sched_lock, sflags);
    rq_enqueue(home, pid);
    return pid;
}

/* Linux clone(2) (56), the two shapes glibc issues (docs/spec/smp-sched.md):
 * fork (no CLONE_VM, exit signal 0 or SIGCHLD, no new stack) and NPTL
 * threads. Any other combination is -EINVAL before anything is built. */
long do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid,
                    unsigned long ctid, unsigned long tls) {
    unsigned long sig = flags & LINUX_CLONE_SIGNAL_MASK;
    unsigned long rest = flags & ~LINUX_CLONE_SIGNAL_MASK;
    long pid;
    if (rest & LINUX_CLONE_VM) {
        unsigned long need = LINUX_CLONE_VM | LINUX_CLONE_SIGHAND |
                             LINUX_CLONE_THREAD | LINUX_CLONE_FILES;
        if ((rest & need) != need) return -22;
        if (rest & ~LINUX_CLONE_THREAD_OK) return -22;
        if (sig != 0) return -22;
        return do_clone_thread(rest, newsp, ptid, ctid, tls);
    }
    if (rest & ~LINUX_CLONE_FORK_OK) return -22;
    if (sig != 0 && sig != LINUX_SIGCHLD) return -22;
    if (newsp != 0) return -22;
    if ((rest & LINUX_CLONE_PARENT_SETTID) && !user_range_ok(ptid, sizeof(int)))
        return -14;
    if ((rest & (LINUX_CLONE_CHILD_SETTID | LINUX_CLONE_CHILD_CLEARTID)) &&
        !user_range_ok(ctid, sizeof(int)))
        return -14;
    pid = do_fork_ex((rest & LINUX_CLONE_CHILD_SETTID) ? ctid : 0,
                     (rest & LINUX_CLONE_CHILD_CLEARTID) ? ctid : 0);
    if (pid > 0 && (rest & LINUX_CLONE_PARENT_SETTID)) *(volatile int *)ptid = (int)pid;
    return pid;
}

/* Zombify every live CLONE_THREAD member of a group except one pid. Caller
 * holds sched_lock; the slots are reclaimed by the auto-reap sweep. */
static void kill_group_threads_locked(int tgid, int except) {
    int i;
    for (i = 1; i < MAX_PROCS; i++) {
        proc_t *t = &procs[i];
        if (i == except || !t->autoreap || t->tgid != tgid) continue;
        if (t->state == PROC_FREE || t->state == PROC_ZOMBIE) continue;
        t->exit_code = -1;
        t->state = PROC_ZOMBIE;
        t->exited = 1;
    }
}

/* exit_group (231): every other thread of the caller's group dies before
 * the caller exits, so no thread keeps running in a window being freed. */
/* Linux exit_group(2) and fatal-signal semantics, minus the caller's own
 * exit (the caller follows with do_exit or do_proc_exit): every other
 * thread of the group dies, and when the caller is a worker thread the
 * leader dies too with code, so its parent's wait reports the group's
 * fate instead of waiting on a leader that would never end. A foreground
 * leader (pid 0) is the shell context and cannot be zombified; its
 * workers die and the leader keeps running, as before. */
void do_group_exit(int code) {
    irqflags_t sflags;
    proc_t *self = proc_get(current_pid);
    int tg = (self && self->autoreap) ? self->tgid : current_pid;
    spin_lock_irqsave(&sched_lock, &sflags);
    kill_group_threads_locked(tg, current_pid);
    if (tg != current_pid && tg > 0) {
        proc_t *lead = proc_get(tg);
        if (lead && lead->state != PROC_FREE && lead->state != PROC_ZOMBIE) {
            lead->exit_code = code;
            lead->state = PROC_ZOMBIE;
            lead->exited = 1;
            if (lead->parent_pid >= 0) {
                proc_t *par = proc_get(lead->parent_pid);
                signal_notify_locked(par, LINUX_SIGCHLD);
                if (par && par->state == PROC_BLOCKED) par->state = PROC_READY;
                wake_child_waiters_locked(lead->parent_pid);
            }
        }
    }
    spin_unlock_irqrestore(&sched_lock, sflags);
}

/* ASLR entropy: TSC low bits mixed with the 100 Hz tick count and a
 * per-exec counter, avalanche-multiplied. Consecutive execs always
 * advance the counter and the TSC, so back-to-back slides differ with
 * probability 1 - 1/range per dimension; across boots the TSC seeds
 * it. Never zero for stack/brk: a zero slide is unobservable, and the
 * aslr BDD verdict plus the aslr-no-entropy mutant pin that property. */
static unsigned long aslr_counter = 0;
static unsigned long aslr_mix(unsigned long salt) {
    unsigned lo, hi;
    unsigned long t;
    __asm__ volatile("rdtsc" : "=a"(lo), "=d"(hi));
    aslr_counter += 0x9E3779B9UL + salt;
    t = (((unsigned long)hi << 32) | lo) ^ (unsigned long)sys_ticks;
    return t ^ (aslr_counter * 0xBF58476D1CE4E5FUL);
}

unsigned long aslr_stack_bytes(void) { return 1 + aslr_mix(1) % 4096; }
unsigned long aslr_brk_pages(void) { return 1 + aslr_mix(2) % 256; }
unsigned long aslr_mmap_pages(void) { return aslr_mix(3) % 256; }
unsigned long aslr_dyn_base(void) {
    return (aslr_mix(4) % 48) * 0x200000UL;
}

/* do_execve() - replace the caller's ET_EXEC/ET_DYN image in place.
 *
 * The caller keeps its pid, parent, children, fd table and limits; the
 * window, VMA context, brk/mmap view, user stack, FPU image, FSBASE and
 * name are rebuilt around the new program. File content loads before
 * cli (disk PIO must never run with the timer held off); everything
 * from the fresh-window build through the iretq runs atomic like
 * proc_spawn_elf_inner, then the new program is entered directly on a
 * fresh kstack through user_trampoline. Success never returns.
 *
 * Scope, fail-closed: the caller must be an isolated non-CLONE_VM
 * ring-3 proc (pid 0 has no own window; a thread calling execve
 * would keep CLONE_VM on a private window, which the view switch
 * does not serve, so it refuses with -ENOSYS). Sibling threads die
 * with the old image like Linux: at adopt, every CLONE_VM sharer of
 * the old window becomes a zombie for its parent. ET_REL refuses
 * with -ENOEXEC (ring-0 extensions load only through SPAWN's trust
 * gate). OOM at any pre-adopt step releases what was claimed and
 * returns -12 with the caller byte-identical. CLOEXEC fds close at
 * adopt (armed by Linux O_CLOEXEC on open); the rest survive like
 * fork. envp is not carried: setup_user_stack
 * builds argc/argv only, so every execve starts with an empty
 * environment. */
long do_execve(char *kpath, int kargc, char **kargv) {
    proc_t *cur = proc_get(current_pid);
    exec_image_t img;
    long rc;
    uint64_t new_cr3 = 0;
    uint64_t old_cr3 = 0;
    uint64_t fresh_top = 0;
    void *new_fpu = 0;
    vma_ctx_t *new_vma = 0;
    unsigned long saved_cr3 = 0;
    unsigned long va;
    unsigned long *sp = 0;
    irqflags_t sflags, mflags;
    uint32_t img_uid = 0, img_gid = 0, img_mode = 0;
    int img_owned = 0;
    int i;
    if (!cur) return -38;
    if (current_pid == 0) return -38;
    if (cur->clone_flags & CLONE_VM) return -38;
    if (!cur->ctx.cr3) return -38;
    if (!kpath) return -14;
    if (kargc < 0 || kargc > EXECVE_MAX_ARGS) return -7;
    rc = exec_image_open(kpath, &img);
    if (rc) return rc;
    img_owned = spawn_image_owner(kpath, &img_uid, &img_gid, &img_mode);
    /* Success path never restores: exec_enter iretqs with IF=1. Every
     * early exit restores the saved flags instead of a bare sti. */
    irqflags_t eflags = spin_save_irq();
    rc = exec_image_map(&img);
    if (rc) goto refuse;
    new_cr3 = img.window;
    rc = -12;
    for (va = USER_STACK_BASE; va < USER_STACK_TOP; va += 0x1000)
        if (mm_user_ensure_page(new_cr3, va)) goto refuse;
    __asm__ volatile("mov %%cr3, %0" : "=r"(saved_cr3));
    __asm__ volatile("mov %0, %%cr3" :: "r"((unsigned long)new_cr3) : "memory");
    sp = setup_user_stack((char *)USER_STACK_BASE,
                          USER_STACK_SIZE - aslr_stack_bytes(),
                          kargc, kargv);
    __asm__ volatile("mov %0, %%cr3" :: "r"(saved_cr3) : "memory");
    if (!sp) goto refuse;
    fresh_top = alloc_kstack();
    if (!fresh_top) goto refuse;
    new_fpu = fpu_alloc_clean();
    if (!new_fpu) goto refuse;
    new_vma = vma_ctx_alloc();
    if (!new_vma) goto refuse;
    /* Dynamic binding while the old window still runs (clean unwind:
     * static images return at once). The image bytes leave after. */
    if (img.data && ldso_bind_into(img.data, img.size, img.base, new_cr3, new_vma)) {
        rc = -8;
        goto refuse;
    }
    exec_image_close(&img, 1);
    old_cr3 = cur->ctx.cr3;
    spin_lock_irqsave(&sched_lock, &sflags);
    /* Linux semantics: sibling threads die with the old image. Any
     * CLONE_VM proc still sharing the old window becomes a zombie
     * for its parent instead of being freed under (spawns racing
     * this lock either published first and die here, or run after
     * and share the new window, which is correct). */
    for (i = 0; i < MAX_PROCS; i++) {
        if (i != current_pid && procs[i].state != PROC_FREE &&
            procs[i].state != PROC_ZOMBIE &&
            (procs[i].clone_flags & CLONE_VM) &&
            procs[i].ctx.cr3 == old_cr3) {
            procs[i].exit_code = -1;
            procs[i].state = PROC_ZOMBIE;
            procs[i].exited = 1;
            if (procs[i].parent_pid >= 0) {
                proc_t *par = proc_get(procs[i].parent_pid);
                if (par && par != cur && par->state == PROC_BLOCKED)
                    par->state = PROC_READY;
            }
        }
    }
    spin_lock_irqsave(&mm_lock, &mflags);
    if (vma_owned(cur)) {
        vma_ctx_save(cur->vma);
        vma_ctx_free(cur->vma);
    }
    cur->vma = new_vma;
    vma_load_proc(cur);
    cur->brk = img.brk;
    cur->brk_limit = USER_HEAP_CEIL;
    if (DOOM_BACKBUF_ADDR < cur->brk_limit)
        cur->brk_limit = DOOM_BACKBUF_ADDR;
    cur->mmap_cur = USER_HEAP_CEIL;
    if (DOOM_BACKBUF_ADDR < cur->mmap_cur)
        cur->mmap_cur = DOOM_BACKBUF_ADDR;
    {
        unsigned long mp = aslr_mmap_pages() * 0x1000UL;
        if (cur->mmap_cur > cur->brk_limit + mp)
            cur->mmap_cur -= mp;
    }
    g_brk = cur->brk;
    g_brk_limit = cur->brk_limit;
    user_mmap_cur = cur->mmap_cur;
    mm_view_claim_current();
    kstrncpy(cur->name, kpath, sizeof(cur->name) - 1);
    cur->name[sizeof(cur->name) - 1] = 0;
    proc_sec_exec(current_pid);
    exec_image_bind(current_pid, &img);
    proc_sec_set_exe(current_pid, kpath);
    proc_sec_set_args(current_pid, kargc, kargv);
    cred_exec(&cur->cred, img_uid, img_gid,
              img_owned && (img_mode & 04000), img_owned && (img_mode & 02000));
    /* Linux drops both tid words on exec: they point into the old image,
     * and writing them later would land in the new one. */
    cur->set_child_tid = 0;
    cur->clear_child_tid = 0;
    cur->ctx.cr3 = new_cr3;
    cur->fsbase = 0;
    fpu_free_proc(cur);
    cur->fpu_save = new_fpu;
    {
        unsigned long *frame = (unsigned long *)(fresh_top - 40);
        frame[0] = (unsigned long)img.entry;
        frame[1] = (unsigned long)(GDT64_USER_CODE_SEL | 3);
        frame[2] = 0x202;
        frame[3] = (unsigned long)sp;
        frame[4] = (unsigned long)(GDT64_USER_DATA_SEL | 3);
    }
    cur->ctx.rip = (uint64_t)user_trampoline;
    cur->ctx.rsp = fresh_top - 40;
    cur->ctx.rflags = 0x202;
    /* The image is replaced but the pid (and its view) survives: fds
     * marked O_CLOEXEC close here, the rest carry over like fork. */
    kfd_view_cloexec();
    spin_unlock_irqrestore(&mm_lock, mflags);
    spin_unlock_irqrestore(&sched_lock, sflags);
    __asm__ volatile("mov %0, %%cr3" :: "r"((unsigned long)new_cr3) : "memory");
    cow_release_window(old_cr3);
    pt_free_user(old_cr3);
    free_kstack(cur->kstack);
    cur->kstack = fresh_top;
    /* Ring-3 entry state mirrors a fresh spawn: KGS re-armed so the next
     * entry swapgs finds this CPU, FSBASE zeroed (the new libc sets its
     * own TLS), clean FPU live, GPRs zeroed like the kmemset spawn PCB
     * (glibc _start reads argc/argv off the stack only, rdx must be 0
     * or it registers garbage as rtld_fini). iretq restores IF=1. */
    sched_rearm_kgs();
    wrmsr(MSR_FSBASE, 0);
    fpu_restore_from(new_fpu);
    sigstate_exec(cur->sigs);
    exec_enter(fresh_top - 40);
    __builtin_unreachable();
refuse:
    if (new_vma) vma_ctx_free(new_vma);
    kfree(new_fpu);
    if (fresh_top) free_kstack(fresh_top);
    exec_image_close(&img, 0);
    spin_restore_irq(eflags);
    return rc;
}

/* Reap one zombie child of current_pid matching pid (-1 = any). Returns
 * the exit code, or WAITPID_NONE when no zombie matches yet. Resources
 * free exactly once here (never in do_exit: the zombie still runs its
 * exit tail on its stack under SMP). */
/* Free one zombie slot: file-backed mappings, window, VMA context, fd
 * view, kernel stack and FPU image. Caller holds sched_lock and has
 * checked the slot is a zombie nobody runs on. */
static void proc_reap_slot_locked(int i) {
    if (mm_view_holder == &procs[i]) mm_view_holder = 0;
    if (vma_owned(&procs[i]) && procs[i].vma) {
        vma_node_t *stack[64];
        int sp = 0;
        vma_node_t *x = procs[i].vma->live;
        while (x != &procs[i].vma->nil || sp > 0) {
            while (x != &procs[i].vma->nil) {
                if (sp < 64) stack[sp++] = x;
                x = x->left;
            }
            x = stack[--sp];
            if (x->f_file && x->f_ino >= 0) {
                unsigned long end = x->base + x->len;
                if (end >= x->base)
                    mm_file_range_release(procs[i].ctx.cr3,
                        x->base, x->len, x->f_ino, x->f_off, 0);
            }
            x = x->right;
        }
    }
    if (procs[i].ctx.cr3
        && !(procs[i].clone_flags & CLONE_VM))
        pt_free_user(procs[i].ctx.cr3);
    if (vma_owned(&procs[i])) vma_ctx_free(procs[i].vma);
    procs[i].vma = 0;
    kfd_view_release(&procs[i]);
    if (procs[i].sigs) {
        sigstate_release(procs[i].sigs);
        procs[i].sigs = 0;
    }
    proc_sec_release(i);
    exec_image_release(i);
    /* A proc that died inside a syscall (exit, exit_group) still has its
     * user rsp parked in PCB.kstack by the entry xchg; the stack top the
     * entry saved for it is the slot end to free. */
    if (!free_kstack(procs[i].kstack))
        free_kstack((uint64_t)sc_top_save[i]);
    procs[i].kstack = 0;
    fpu_free_proc(&procs[i]);
    futex_forget(i);
    procs[i].state = PROC_FREE;
}

/* A zombie may still be finishing its exit tail (schedule()'s save and
 * switch) on its own kernel stack on some CPU; its slot is reclaimable
 * only once no CPU runs it any more. */
static int proc_running_anywhere(int pid) {
    int c;
    for (c = 0; c < MAX_CPUS; c++)
        if (cpus[c].cur_pid == pid) return 1;
    return 0;
}

/* Reclaim every auto-reaped (CLONE_THREAD) zombie, or only those of one
 * thread group when tgid >= 0. Caller holds sched_lock. */
static void reap_autoreap_locked(int tgid) {
    int i;
    for (i = 1; i < MAX_PROCS; i++) {
        if (procs[i].state != PROC_ZOMBIE || !procs[i].autoreap) continue;
        if (tgid >= 0 && procs[i].tgid != tgid) continue;
        if (proc_running_anywhere(i)) continue;
        proc_reap_slot_locked(i);
    }
}

/* First free pid slot after reclaiming finished threads, or -1. Caller
 * holds sched_lock. */
static int alloc_pid_locked(void) {
    int pid;
    reap_autoreap_locked(-1);
    for (pid = 1; pid < MAX_PROCS; pid++)
        if (procs[pid].state == PROC_FREE) return pid;
    return -1;
}

/* 1 while a thread of group tgid has not finished exiting: still alive,
 * or a zombie some CPU is still running on. Its leader's page tables and
 * VMA context are the thread's too, so the leader is not reapable yet
 * (Linux likewise reports a group only once every thread is gone). */
static int group_threads_live_locked(int tgid) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        proc_t *t = &procs[i];
        if (i == tgid || !t->autoreap || t->tgid != tgid) continue;
        if (t->state == PROC_FREE) continue;
        if (t->state != PROC_ZOMBIE || proc_running_anywhere(i)) return 1;
    }
    return 0;
}

static int waitpid_scan(int pid, int *found) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        if (procs[i].state != PROC_FREE
            && !procs[i].autoreap
            && child_of_current(&procs[i])
            && procs[i].state == PROC_ZOMBIE
            && !proc_running_anywhere(i)
            && !group_threads_live_locked(procs[i].pid)
            && (pid == -1 || pid == procs[i].pid)) {
            int code = procs[i].exit_code;
            int leader = procs[i].pid;
            if (found) *found = procs[i].pid;
            reap_autoreap_locked(leader);
            proc_reap_slot_locked(i);
            return code;
        }
    }
    return WAITPID_NONE;
}

/* Mark the caller asleep in wait4. Done under the sched_lock of the scan
 * that found nothing: a child ending right after it finds the sleeper. */
static void child_wait_sleep_locked(proc_t *cur) {
    cur->wait_child = 1;
    cur->state = PROC_BLOCKED;
}

int do_waitpid(int pid) {
    proc_t *cur = proc_get(current_pid);
    if (!cur) return -1;
    for (;;) {
        int rc;
        spin_lock(&sched_lock);
        rc = waitpid_scan(pid, 0);
        if (rc == WAITPID_NONE) child_wait_sleep_locked(cur);
        spin_unlock(&sched_lock);
        if (rc != WAITPID_NONE) return rc;
        schedule();
        cur->wait_child = 0;
    }
}

/* 1 when the caller has a waitable child matching pid (-1 = any): one that
 * is not an auto-reaped thread, in any state but free. Caller holds
 * sched_lock. */
static int waitpid_has_child(int pid) {
    int i;
    for (i = 1; i < MAX_PROCS; i++) {
        if (procs[i].state == PROC_FREE || procs[i].autoreap) continue;
        if (!child_of_current(&procs[i])) continue;
        if (pid == -1 || pid == procs[i].pid) return 1;
    }
    return 0;
}

/* Linux wait4 core (docs/spec/smp-sched.md): reap one matching child and
 * report its pid through *found and its raw exit code as the result;
 * WAITPID_NOCHILD when there is nothing to wait for, WAITPID_NONE when
 * nohang and nothing has exited yet. */
/* wait4 core with job-control reports: a zombie is reaped (kind NONE, the
 * raw exit code returned), a stopped child is reported once when WUNTRACED
 * is set (kind STOPPED, the stop signal returned), a continued one when
 * WCONTINUED is set (kind CONTINUED). Caller holds sched_lock. */
static int waitpid_scan_event(int pid, int options, int *found, int *kind,
                              unsigned long *cpu_out) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        proc_t *p = &procs[i];
        if (p->state == PROC_FREE || p->autoreap) continue;
        if (!child_of_current(p)) continue;
        if (pid != -1 && pid != p->pid) continue;
        if (p->state == PROC_ZOMBIE && !proc_running_anywhere(i)
            && !group_threads_live_locked(p->pid)) {
            int code = p->exit_code;
            if (found) *found = p->pid;
            if (kind) *kind = WAIT_KIND_NONE;
            if (cpu_out) *cpu_out = p->cpu_ticks;
            reap_autoreap_locked(p->pid);
            proc_reap_slot_locked(i);
            return code;
        }
        if ((options & LINUX_WUNTRACED) && p->state == PROC_STOPPED
            && p->wait_kind == WAIT_KIND_STOPPED) {
            int sig = p->wait_sig;
            if (found) *found = p->pid;
            if (kind) *kind = WAIT_KIND_STOPPED;
            p->wait_kind = WAIT_KIND_NONE;
            return sig;
        }
        if ((options & LINUX_WCONTINUED) && p->wait_kind == WAIT_KIND_CONTINUED) {
            if (found) *found = p->pid;
            if (kind) *kind = WAIT_KIND_CONTINUED;
            p->wait_kind = WAIT_KIND_NONE;
            return LINUX_SIGCONT;
        }
    }
    return WAITPID_NONE;
}

int do_waitpid_linux(int pid, int options, int *found, int *kind,
                     unsigned long *cpu_out) {
    proc_t *cur = proc_get(current_pid);
    if (!cur) return WAITPID_NOCHILD;
    if (cpu_out) *cpu_out = 0;
    for (;;) {
        int rc;
        spin_lock(&sched_lock);
        rc = waitpid_scan_event(pid, options, found, kind, cpu_out);
        if (rc == WAITPID_NONE && !waitpid_has_child(pid)) rc = WAITPID_NOCHILD;
        if (rc == WAITPID_NONE && !(options & LINUX_WNOHANG)) {
            if (signal_pending_locked(cur)) rc = WAITPID_EINTR;
            else child_wait_sleep_locked(cur);
        }
        spin_unlock(&sched_lock);
        if (rc != WAITPID_NONE || (options & LINUX_WNOHANG)) return rc;
        schedule();
        cur->wait_child = 0;
    }
}

/** Docstring: Whether a child matches waitid's idtype/id filter. */
static int waitid_match(const proc_t *p, int idtype, long id) {
    proc_t *cur = proc_get(current_pid);
    if (!cur) return 0;
    if (idtype == LINUX_P_ALL) return 1;
    if (idtype == LINUX_P_PID) return p->pid == (int)id;
    if (idtype == LINUX_P_PGID) {
        int pg = id == 0 ? cur->pgid : (int)id;
        return p->pgid == pg;
    }
    return 0;
}

/** Docstring: Scan children for waitid under sched_lock; returns 1 when
 * one matched, filling pid/kind/code/uid/cpu; peek leaves it waitable. */
static int waitid_scan_locked(int idtype, long id, int options, int *found,
                              int *kind, int *code_out, unsigned int *uid_out,
                              unsigned long *cpu_out, int peek) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        proc_t *p = &procs[i];
        if (p->state == PROC_FREE || p->autoreap) continue;
        if (!child_of_current(p)) continue;
        if (!waitid_match(p, idtype, id)) continue;
        if (p->state == PROC_ZOMBIE && !proc_running_anywhere(i)
            && !group_threads_live_locked(p->pid)) {
            if (!(options & LINUX_WEXITED)) continue;
            if (found) *found = p->pid;
            if (kind) *kind = WAIT_KIND_NONE;
            if (code_out) *code_out = p->exit_code;
            if (uid_out) *uid_out = p->cred.uid;
            if (cpu_out) *cpu_out = p->cpu_ticks;
            if (!peek) {
                reap_autoreap_locked(p->pid);
                proc_reap_slot_locked(i);
            }
            return 1;
        }
        if ((options & LINUX_WSTOPPED) && p->state == PROC_STOPPED &&
            p->wait_kind == WAIT_KIND_STOPPED) {
            if (found) *found = p->pid;
            if (kind) *kind = WAIT_KIND_STOPPED;
            if (code_out) *code_out = p->wait_sig;
            if (uid_out) *uid_out = p->cred.uid;
            if (cpu_out) *cpu_out = p->cpu_ticks;
            if (!peek) p->wait_kind = WAIT_KIND_NONE;
            return 1;
        }
        if ((options & LINUX_WCONTINUED) &&
            p->wait_kind == WAIT_KIND_CONTINUED) {
            if (found) *found = p->pid;
            if (kind) *kind = WAIT_KIND_CONTINUED;
            if (code_out) *code_out = LINUX_SIGCONT;
            if (uid_out) *uid_out = p->cred.uid;
            if (cpu_out) *cpu_out = p->cpu_ticks;
            if (!peek) p->wait_kind = WAIT_KIND_NONE;
            return 1;
        }
    }
    return 0;
}

static int waitid_has_child(int idtype, long id) {
    int i;
    for (i = 0; i < MAX_PROCS; i++) {
        if (procs[i].state == PROC_FREE || procs[i].autoreap) continue;
        if (!child_of_current(&procs[i])) continue;
        if (waitid_match(&procs[i], idtype, id)) return 1;
    }
    return 0;
}

int do_waitid_linux(int idtype, long id, int options, int *found, int *kind,
                    int *code, unsigned int *uid, unsigned long *cpu, int peek) {
    proc_t *cur = proc_get(current_pid);
    if (!cur) return WAITPID_NOCHILD;
    if (found) *found = 0;
    if (cpu) *cpu = 0;
    for (;;) {
        int matched;
        int rc = WAITPID_NONE;
        spin_lock(&sched_lock);
        matched = waitid_scan_locked(idtype, id, options, found, kind, code,
                                     uid, cpu, peek);
        if (matched) rc = 0;
        else if (!waitid_has_child(idtype, id)) rc = WAITPID_NOCHILD;
        else if (!(options & LINUX_WNOHANG)) {
            if (signal_pending_locked(cur)) rc = WAITPID_EINTR;
            else child_wait_sleep_locked(cur);
        }
        spin_unlock(&sched_lock);
        if (rc != WAITPID_NONE || (options & LINUX_WNOHANG)) return rc;
        schedule();
        cur->wait_child = 0;
    }
}

/* Reap one zombie child for `jobs`/auto-reap messages: returns 1 with
 * pid+code, or 0 when none is ready. Never blocks. */
int shell_reap_nb(int *pid_out, int *code_out) {
    int code, pid = -1;
    if (!proc_get(current_pid)) return 0;
    spin_lock(&sched_lock);
    code = waitpid_scan(-1, &pid);
    spin_unlock(&sched_lock);
    if (code == WAITPID_NONE) return 0;
    if (pid_out) *pid_out = pid;
    if (code_out) *code_out = code;
    return 1;
}

/* Reap one specific zombie child (foreground wait). Returns 1 with the
 * code, or 0 when that pid is not a reaped zombie right now. */
int shell_reap_one(int pid, int *code_out) {
    int code, found = -1;
    if (!proc_get(current_pid)) return 0;
    spin_lock(&sched_lock);
    code = waitpid_scan(pid, &found);
    spin_unlock(&sched_lock);
    if (code == WAITPID_NONE) return 0;
    if (code_out) *code_out = code;
    return 1;
}

/* Live non-free children of the caller (shell job table size). */
int shell_nchildren(void) {
    int n = 0, i, me = current_pid;
    spin_lock(&sched_lock);
    for (i = 0; i < MAX_PROCS; i++)
        if (procs[i].state != PROC_FREE && procs[i].parent_pid == me)
            n++;
    spin_unlock(&sched_lock);
    return n;
}

/* Non-blocking reap (WNOHANG semantics): returns the exit code, or
 * WAITPID_NONE when no zombie child matches right now (a real exit code
 * is never that value, so a killed job reporting -1 is still reaped). */
int do_waitpid_nb(int pid) {
    int rc;
    if (!proc_get(current_pid)) return WAITPID_NONE;
    spin_lock(&sched_lock);
    rc = waitpid_scan(pid, 0);
    spin_unlock(&sched_lock);
    return rc;
}

/* True kill: the TARGET becomes a zombie for its parent to reap (its
 * stack/tables free in do_waitpid, never here). Killing self keeps the
 * old do_exit path. A zombie on an AP is abandoned by the AP preempt
 * path, so a kill never leaves a corpse running. */
int do_kill(int pid) {
    return do_kill_code(pid, -1);
}

/* End pid with exit code (negative: killed by signal -code, as wait4
 * reports it). Killing the caller is a group exit. */
int do_kill_code(int pid, int code) {
    proc_t *tgt;
    if (pid == current_pid) {
        do_group_exit(code);
        do_exit(code);
        return 0;
    }
    spin_lock(&sched_lock);
    tgt = proc_get(pid);
    if (!tgt || pid <= 0) { spin_unlock(&sched_lock); return -1; }
    if (tgt->state == PROC_FREE || tgt->state == PROC_ZOMBIE) {
        spin_unlock(&sched_lock);
        return -1;
    }
    tgt->exit_code = code;
    tgt->state = PROC_ZOMBIE;
    tgt->exited = 1;
    if (!tgt->autoreap) kill_group_threads_locked(pid, pid);
    if (tgt->parent_pid >= 0) {
        proc_t *par = proc_get(tgt->parent_pid);
        signal_notify_locked(par, LINUX_SIGCHLD);
        if (par && par->state == PROC_BLOCKED)
            par->state = PROC_READY;
        wake_child_waiters_locked(tgt->parent_pid);
    }
    spin_unlock(&sched_lock);
    return 0;
}

/* Process group and session helpers (docs/spec/users.md): the syscall
 * layer passes raw Linux arguments here, so 0 means the caller for pid
 * and the target's own pid for a new group. Errors are negative errno
 * values, ready to return to ring 3. */
int do_getpgid(int pid) {
    proc_t *p;
    int pg;
    if (pid == 0) pid = current_pid;
    if (pid < 0) return -EINVAL;
    spin_lock(&sched_lock);
    p = proc_get(pid);
    if (!p || p->state == PROC_FREE) {
        spin_unlock(&sched_lock);
        return -ESRCH;
    }
    pg = p->pgid;
    spin_unlock(&sched_lock);
    return pg;
}

int do_getsid(int pid) {
    proc_t *p;
    int sid;
    if (pid == 0) pid = current_pid;
    if (pid < 0) return -EINVAL;
    spin_lock(&sched_lock);
    p = proc_get(pid);
    if (!p || p->state == PROC_FREE) {
        spin_unlock(&sched_lock);
        return -ESRCH;
    }
    sid = p->sid;
    spin_unlock(&sched_lock);
    return sid;
}

int do_setpgid(int pid, int pgid) {
    proc_t *t, *caller;
    int i, found;
    if (pid == 0) pid = current_pid;
    if (pid < 0 || pgid < 0) return -EINVAL;
    spin_lock(&sched_lock);
    t = proc_get(pid);
    if (!t || t->state == PROC_FREE || t->state == PROC_ZOMBIE) {
        spin_unlock(&sched_lock);
        return -ESRCH;
    }
    caller = proc_get(current_pid);
    if (!caller || t->sid != caller->sid || t->sid == t->pid
        || (pid != current_pid && !child_of_current(t))) {
        spin_unlock(&sched_lock);
        return -EPERM;
    }
    if (pgid == 0) pgid = pid;
    found = pgid == pid;
    for (i = 1; !found && i < MAX_PROCS; i++)
        if (procs[i].state != PROC_FREE && procs[i].pgid == pgid
            && procs[i].sid == t->sid)
            found = 1;
    if (!found) {
        spin_unlock(&sched_lock);
        return -EPERM;
    }
    t->pgid = pgid;
    spin_unlock(&sched_lock);
    return 0;
}

int do_setsid(void) {
    proc_t *cur;
    int id;
    spin_lock(&sched_lock);
    cur = proc_get(current_pid);
    if (!cur || cur->pgid == cur->pid) {
        spin_unlock(&sched_lock);
        return -EPERM;
    }
    cur->sid = cur->pid;
    cur->pgid = cur->pid;
    id = cur->pid;
    spin_unlock(&sched_lock);
    return id;
}

void timer_tick(void) { __sync_fetch_and_add(&sys_ticks, 1); }

/* PS/2 mouse device verbs live in drivers/mouse.c (drivers/mouse.h). */


void sched_init(void) {
    int c;
    kmemset(procs, 0, sizeof(procs));
    kmemset(cpus, 0, sizeof(cpus));
    kmemset(ap_idle_proc, 0, sizeof(ap_idle_proc));
    proc_count = 1;
    procs[0].pgid = 0;
    procs[0].sid = 0;

    /* Paint the legacy 32 KB syscall stack before anything can run on
     * it (SPAWN/exec point proc 0 here transiently); the pool slots
     * paint at alloc. kstack_report() reads both. */
    kstack_paint(SYS_KSTK_TOP, SYS_KSTK_TOP - SYS_KSTK_BASE);

    /* Per-CPU idle contexts: pid -1 marks them as never-pickable; a
     * state other than PROC_READY keeps every scan away.  The AP fills
     * in its own entry in smp_ap_entry before its first dispatch.
     * cr3 must be the kernel tables on every CPU: switch_to loads
     * next->ctx.cr3 unconditionally, so a zero would wipe the page
     * tables the first time schedule() parks a finished process.
     * rip/rsp point at a private idle stack so a park into a virgin
     * idle context re-enters the idle loop instead of jumping to 0. */
    {
        unsigned long cr3 = read_cr3();
        sched_idle_cr3 = cr3;
        for (c = 0; c < MAX_CPUS; c++) {
            ap_idle_proc[c].pid = -1;
            ap_idle_proc[c].state = PROC_BLOCKED;
            ap_idle_proc[c].parent_pid = -1;
            ap_idle_proc[c].ctx.cr3 = cr3;
            ap_idle_proc[c].ctx.rip = (uint64_t)smp_ap_idle_loop;
            ap_idle_proc[c].ctx.rsp =
                (uint64_t)&ap_idle_stack[c][sizeof(ap_idle_stack[0])];
            ap_idle_proc[c].ctx.rflags = 0x202;
        }
    }

    /* Initialize BSP (cpu 0) per-CPU state */
    cpus[0].self = &cpus[0];
    cpus[0].cpu_id = BOOT_CPU;
    cpus[0].cur_pid = 0;
    cpus[0].is_bsp = 1;
    cpus[0].lapic_id = 0;
    cpus[0].syscall_kstack = SYS_KSTK_TOP;

    /* Set GS base so this_cpu() works from the BSP */
    wrmsr(MSR_GSBASE, (unsigned long)&cpus[0]);
    /* Seed the SYSCALL swap target (k_exec_user re-arms it per run;
     * the APs seed their own in smp_ap_entry). */
    wrmsr(MSR_KERNEL_GS_BASE, (unsigned long)&cpus[0]);

    procs[0].pid = 0;
    procs[0].state = PROC_RUNNING;
    procs[0].parent_pid = -1;
    procs[0].umask = PROC_UMASK_DEFAULT;
    kstrcpy(procs[0].name, "kernel");
    procs[0].ctx.cr3 = read_cr3();
    /* Every live proc owns a kernel stack for syscall entry (see
     * syscall_entry); k_exec_user temporarily points this one at a
     * deeper stack for the run. */
    procs[0].kstack = alloc_kstack();
    /* The boot proc preempts like any other once threads exist; without
     * an image its live FPU registers would be dropped by the preempt
     * park (the save path skips a null area). */
    procs[0].fpu_save = fpu_alloc_clean();
    /* The legacy single-window VMA view: pid 0 and every k_exec_user run
     * share it, so the historical path behaves exactly as before. */
    vma_ctx_init(&vma_legacy, 0);
    vma_ctx_bind(&vma_legacy);
    mm_view_holder = &procs[0];
    procs[0].vma = &vma_legacy;

    /* IDT and TSS FIRST: pic_init unmasks IRQ0/1/12, and the PIT starts
     * firing the moment pit_init runs — an IRQ delivered with the IDT
     * still zeroed (kmemset happens inside idt_init) faults through a
     * null gate.  Handlers for 32/33/44 are safe pre-mouse-init. */
    idt_init();
    tss_init();
    futex_init();
    rq_init();
    rcu_init();
    tick_reset();
    tick_register_audio(sched_tick_audio, 0);
    /* MINFO sleep queue plus its per-tick waker: without the waker a
     * timed sleep would never end, so init takes the registration
     * result and sel 6 fails closed when it is missing. */
    minfo_sleep_init(tick_register_audio(minfo_tick_wake, 0) == 0);
    tick_register_desktop(sched_tick_desktop, 0);
    tick_register_usb(sched_tick_usb, 0);
    pic_init();
    pit_init();
    serial_irq_enable();
    mouse_hw_init();
    __asm__ volatile("sti");
    sched_ready = 1;
}

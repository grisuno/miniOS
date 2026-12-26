#include "kernel.h"
#include "sched.h"
#include "bootdefs.h"

/* ================================================================
 *  Memory allocator
 *
 *  Thin wrappers over dlmalloc 2.8.6 (third_party/dlmalloc), a
 *  private mspace rooted at the fixed kernel heap.  The space is
 *  built with HAVE_MORECORE=0 and HAVE_MMAP=0, so it can never
 *  grow past HEAP_SIZE; an exhausted heap returns 0.
 * ================================================================ */

unsigned long kheap_size;

/* Build the heap over [HEAP_BASE, HEAP_BASE + kheap_size): the layout
 * maximum, never past the installed RAM (a smaller machine must not be
 * handed memory that does not exist). */
void kallocator_init(void) {
    unsigned long top = arch_ram_top();
    kheap_size = HEAP_SIZE;
    if (top > HEAP_BASE && top - HEAP_BASE < kheap_size)
        kheap_size = (top - HEAP_BASE) & ~(KMALLOC_PAGE - 1UL);
    dlmalloc_init(kheap_size);
}

/* Fault-injection hook for stress testing (boyscout gap #10): when
 * kmalloc_fail_after >= 0, the next allocations fail deterministically.
 * Host and BDD suites drive OOM paths through it; production leaves it at -1. */
long kmalloc_fail_after = -1;

/* Heap exhaustion is reported on the serial line where it happens (the
 * failure paths report rule): a caller turning NULL into -ENOMEM, a fork
 * refusal or a killed process otherwise hides that the 192 MB heap ran
 * out. Serial only (safe from fault context); every KMALLOC_REPORT_EVERY
 * failures after the first to keep a storm readable. */
#define KMALLOC_REPORT_EVERY 64UL
static unsigned long kmalloc_failures;

static void kmalloc_report_failure(unsigned long size) {
    static const char digits[] = "0123456789";
    char num[24];
    int n = 0;
    unsigned long v = size;
    kmalloc_failures++;
    if (kmalloc_failures != 1 && kmalloc_failures % KMALLOC_REPORT_EVERY != 0) return;
    do { num[n++] = digits[v % 10]; v /= 10; } while (v && n < 23);
    serial_puts("kheap: allocation of ");
    while (n > 0) { char c[2]; c[0] = num[--n]; c[1] = 0; serial_puts(c); }
    serial_puts(" bytes failed (kernel heap exhausted)\n");
}

#ifdef KHEAP_GUARD
/* Debug build of the heap (docs/spec/testing.md, "Heap guard"): every block
 * carries its size and owner in front and marks at both ends, and a freed block
 * waits in quarantine, filled with a pattern, before its memory is used again.
 * A write outside a block or after its release is reported on the serial line
 * with who owned it. */
#define GUARD_HEAD   0x4B48454150484541UL
#define GUARD_TAIL   0x4B48454150544149UL
#define GUARD_FREED  0xDDDDDDDDDDDDDDDDUL
#define GUARD_PAD    64UL
#define GUARD_SLOTS  2048
#define GUARD_BYTES  (24UL << 20)

typedef struct {
    unsigned long chunk, slot, size, owner, page, magic;
} guard_head_t;

static struct {
    unsigned long raw, base, size, owner, freer;
} guard_ring[GUARD_SLOTS];
static unsigned guard_first, guard_count;
/* Live blocks, for kheap_guard_scan; a block past the table goes unwatched. */
#define GUARD_LIVE 65536
static unsigned long *guard_live;
static unsigned guard_live_top;
static unsigned long guard_held;
static spinlock_t guard_lock = SPINLOCK_INIT;

static void guard_report(const char *what, unsigned long at, unsigned long base, unsigned long size,
                         unsigned long owner, unsigned long freer) {
    char line[200];
    ksprintf(line, "KHEAP_GUARD: %s: at %lx value %lx, block %lx size %lu owner %lx freed by %lx pid %d\n", what,
             at, *(unsigned long *)(at & ~7UL), base, size, owner, freer, current_pid);
    serial_puts(line);
}

/* The mark behind a block, which may start at any byte. */
static void guard_tail_write(unsigned long at) {
    unsigned i;
    for (i = 0; i < 16; i++) ((volatile unsigned char *)at)[i] = (unsigned char)(GUARD_TAIL >> ((i & 7) * 8));
}

static int guard_tail_ok(unsigned long at) {
    unsigned i;
    for (i = 0; i < 16; i++)
        if (((volatile unsigned char *)at)[i] != (unsigned char)(GUARD_TAIL >> ((i & 7) * 8))) return 0;
    return 1;
}

#define CHUNK_SIZE(raw) (((unsigned long *)(raw))[-1] & ~7UL)

/* Look over every live block. Called after each system call, it names the
 * first call that left one damaged. */
void kheap_guard_scan(long call) {
    static int found;
    irqflags_t flags;
    unsigned i;
    if (found || !guard_live) return;
    spin_lock_irqsave(&guard_lock, &flags);
    for (i = 0; i < guard_live_top && !found; i++) {
        const unsigned long base = guard_live[i];
        const guard_head_t *h = (const guard_head_t *)(base - sizeof(*h));
        if (!base) continue;
        if (h->magic != GUARD_HEAD) found = 1;
        else if (!guard_tail_ok(base + h->size)) found = 2;
        else if (CHUNK_SIZE(base - (h->page ? KMALLOC_PAGE : GUARD_PAD)) != h->chunk) found = 3;
        if (found) guard_report(found == 1 ? "head lost" : found == 2 ? "tail lost" : "chunk header lost",
                                found == 1 ? base - 8 : found == 2 ? base + h->size
                                : base - (h->page ? KMALLOC_PAGE : GUARD_PAD) - 8,
                                base, h->size, h->owner, (unsigned long)call);
    }
    spin_unlock_irqrestore(&guard_lock, flags);
}

static void guard_live_add(guard_head_t *h, unsigned long base) {
    irqflags_t flags;
    static unsigned hint;
    unsigned n;
    spin_lock_irqsave(&guard_lock, &flags);
    if (!guard_live) guard_live = dlmalloc_calloc(GUARD_LIVE, sizeof(*guard_live));
    h->slot = GUARD_LIVE;
    for (n = 0; guard_live && n < GUARD_LIVE; n++, hint++) {
        unsigned i = hint % GUARD_LIVE;
        if (guard_live[i]) continue;
        guard_live[i] = base;
        h->slot = i;
        if (i >= guard_live_top) guard_live_top = i + 1;
        break;
    }
    spin_unlock_irqrestore(&guard_lock, flags);
}

static void *guard_new(unsigned long size, int page, unsigned long owner) {
    unsigned long raw, base;
    guard_head_t *h;
    if (page) {
        raw = (unsigned long)dlmalloc_memalign(KMALLOC_PAGE, 2 * KMALLOC_PAGE + GUARD_PAD);
        base = raw + KMALLOC_PAGE;
    } else {
        raw = (unsigned long)dlmalloc_malloc(size + 2 * GUARD_PAD);
        base = raw + GUARD_PAD;
    }
    if (!raw) return 0;
    h = (guard_head_t *)(base - sizeof(*h));
    h->size = size;
    h->owner = owner;
    h->page = (unsigned long)page;
    h->magic = GUARD_HEAD;
    h->chunk = CHUNK_SIZE(raw);
    guard_tail_write(base + size);
    guard_live_add(h, base);
    return (void *)base;
}

/* Hand the oldest quarantined block back to the allocator, after a look at
 * whether its pattern is whole. */
static unsigned long guard_evict_locked(void) {
    unsigned i = guard_first;
    unsigned long w, raw = guard_ring[i].raw, base = guard_ring[i].base;
    for (w = 0; w + 8 <= guard_ring[i].size; w += 8)
        if (*(unsigned long *)(base + w) != GUARD_FREED) {
            guard_report("written after free", base + w, base, guard_ring[i].size, guard_ring[i].owner,
                         guard_ring[i].freer);
            break;
        }
    guard_held -= guard_ring[i].size;
    guard_first = (guard_first + 1) % GUARD_SLOTS;
    guard_count--;
    return raw;
}

static void guard_drop(void *ptr, unsigned long freer) {
    unsigned long base = (unsigned long)ptr, w, out[4];
    guard_head_t *h = (guard_head_t *)(base - sizeof(*h));
    irqflags_t flags;
    unsigned i, n = 0;
    if (h->magic != GUARD_HEAD) {
        guard_report("bad or second free", base - 8, base, h->size, h->owner, freer);
        return;
    }
    if (!guard_tail_ok(base + h->size))
        guard_report("written past the end", base + h->size, base, h->size, h->owner, freer);
    if (h->slot < GUARD_LIVE) guard_live[h->slot] = 0;
    h->magic = GUARD_FREED;
    for (w = 0; w + 8 <= h->size; w += 8) *(unsigned long *)(base + w) = GUARD_FREED;
    spin_lock_irqsave(&guard_lock, &flags);
    while (guard_count && n < 4 && (guard_count == GUARD_SLOTS || guard_held + h->size > GUARD_BYTES))
        out[n++] = guard_evict_locked();
    if (guard_count < GUARD_SLOTS) {
        i = (guard_first + guard_count) % GUARD_SLOTS;
        guard_ring[i].raw = base - (h->page ? KMALLOC_PAGE : GUARD_PAD);
        guard_ring[i].base = base;
        guard_ring[i].size = h->size;
        guard_ring[i].owner = h->owner;
        guard_ring[i].freer = freer;
        guard_count++;
        guard_held += h->size;
    }
    spin_unlock_irqrestore(&guard_lock, flags);
    for (i = 0; i < n; i++) dlmalloc_free((void *)out[i]);
}

#define heap_new(size)  guard_new((size), 0, (unsigned long)__builtin_return_address(0))
#define heap_new_page() guard_new(KMALLOC_PAGE, 1, (unsigned long)__builtin_return_address(0))
#define heap_drop(ptr)  guard_drop((ptr), (unsigned long)__builtin_return_address(0))
#else
#define heap_new(size)  dlmalloc_malloc(size)
#define heap_new_page() dlmalloc_memalign(KMALLOC_PAGE, KMALLOC_PAGE)
#define heap_drop(ptr)  dlmalloc_free(ptr)
#endif

void *kmalloc(unsigned long size) {
    void *p;
    if (size == 0) return 0;
    if (kmalloc_fail_after == 0) return 0;
    if (kmalloc_fail_after > 0) kmalloc_fail_after--;
    p = heap_new(size);
    if (!p) kmalloc_report_failure(size);
    return p;
}

/* One page-aligned heap page (the page-table and user-page allocator's
 * backing). memalign keeps the cost at one page plus a chunk header,
 * where over-allocating to align cost two pages per page and halved the
 * user memory the heap could back. Same fault injection and reporting as
 * kmalloc. */
void *kmalloc_page(void) {
    void *p;
    if (kmalloc_fail_after == 0) return 0;
    if (kmalloc_fail_after > 0) kmalloc_fail_after--;
    p = heap_new_page();
    if (!p) kmalloc_report_failure(KMALLOC_PAGE);
    return p;
}

void kfree(void *ptr) {
    unsigned long p;
    if (!ptr) return;
    /* Fail loud with attribution instead of a cryptic #GP inside
     * dlmalloc: a pointer outside the heap is never a valid free, and
     * the caller address identifies the culprit at the next crash
     * instead of leaving a poisoned-pointer mystery. */
    p = (unsigned long)ptr;
    if (p < (unsigned long)HEAP_BASE ||
        p >= (unsigned long)HEAP_BASE + (unsigned long)HEAP_SIZE) {
        unsigned long rsp_now = arch_stack_pointer();
        panic_screen(13, p,
                (unsigned long)__builtin_return_address(0),
                rsp_now,
                (unsigned long)__builtin_frame_address(0), 1);
        for (;;) arch_halt();
    }
    heap_drop(ptr);
}

void *kcalloc(unsigned long nmemb, unsigned long size) {
#ifdef KHEAP_GUARD
    void *p;
    if (size && nmemb > ~0UL / size) return 0;
    p = nmemb != 0 && size != 0 ? heap_new(nmemb * size) : 0;
    if (p) kmemset(p, 0, nmemb * size);
    return p;
#else
    return dlmalloc_calloc(nmemb, size);
#endif
}

void *krealloc(void *ptr, unsigned long size) {
    if (!ptr) return kmalloc(size);
    if (size == 0) { kfree(ptr); return 0; }
#ifdef KHEAP_GUARD
    {
        unsigned long old = ((guard_head_t *)((unsigned long)ptr - sizeof(guard_head_t)))->size;
        void *p = heap_new(size);
        if (p) {
            kmemcpy(p, ptr, old < size ? old : size);
            heap_drop(ptr);
        }
        return p;
    }
#else
    return dlmalloc_realloc(ptr, size);
#endif
}

/** Docstring: Aligned allocation with a recoverable raw pointer.
 *
 * Reserves size bytes at the requested power-of-two alignment and stores
 * the original kmalloc pointer in the word below the aligned base, so
 * kfree_aligned releases exactly what the allocator returned. Fail-closed
 * on zero size, non-power-of-two alignment and size arithmetic overflow. */
void *kmalloc_aligned(unsigned long size, unsigned long align) {
    unsigned long total;
    unsigned long raw;
    unsigned long aligned;
    if (size == 0 || align == 0 || (align & (align - 1)) != 0) return 0;
    if (size > (unsigned long)-1 - align - sizeof(void *)) return 0;
    total = size + align + sizeof(void *);
    raw = (unsigned long)kmalloc(total);
    if (!raw) return 0;
    aligned = (raw + sizeof(void *) + align - 1) & ~(align - 1);
    *(unsigned long *)(aligned - sizeof(void *)) = raw;
    return (void *)aligned;
}

/** Docstring: Release a kmalloc_aligned block. A null pointer is a no-op;
 * a pointer outside the heap halts through kfree, never silently. */
void kfree_aligned(void *ptr) {
    unsigned long raw;
    if (!ptr) return;
    raw = *(unsigned long *)((unsigned long)ptr - sizeof(void *));
    kfree((void *)raw);
}

/* dlmalloc_impl.c — kernel-side implementation of the dlmalloc allocator.
 *
 * Compiles Doug Lea's malloc (2.8.6) into the kernel image as a private
 * mspace rooted at the fixed kernel heap, so kmalloc/kfree/realloc/calloc
 * get a battle-tested, fragmentation-aware allocator. The mspace API is used
 * (MSPACES + ONLY_MSPACES) so no global malloc/free symbols are emitted that
 * could shadow the kernel's own libc stubs, and create_mspace_with_base roots
 * the space directly over the existing [HEAP_BASE, HEAP_BASE+HEAP_SIZE)
 * region. HAVE_MORECORE and HAVE_MMAP are both disabled, so the space can
 * never grow beyond the fixed heap: an exhausted heap returns 0 exactly like
 * the first-fit allocator it replaces, never a wild expansion.
 *
 * malloc.c is a pristine upstream copy (MIT-0); none of it is edited, every
 * knob is applied through the macros below.
 */
#include "kernel.h"
#include <stddef.h>

#define MSPACES 1
#define ONLY_MSPACES 1
#define HAVE_MORECORE 0
#define HAVE_MMAP 0
/* Upstream's own lock stays off: it is a plain spin that leaves interrupts
 * alone, so a caller that allocates with them off (under fs_lock, or in an
 * interrupt) would wait forever for a holder it had interrupted. heap_lock below
 * covers every entry instead. */
#define USE_LOCKS 0
#define MALLOC_ALIGNMENT ((size_t)16U)
#define LACKS_STDLIB_H
#define LACKS_STRING_H
#define LACKS_UNISTD_H
#define LACKS_SYS_PARAM_H
#define LACKS_SYS_MMAN_H
#define LACKS_ERRNO_H
#define LACKS_SCHED_H
#define LACKS_FCNTL_H
#define LACKS_STRINGS_H
#define LACKS_TIME_H

/* No malloc_stats(): it pulls in stdio (fprintf/stderr) the kernel does not
 * carry. The seed used for the internal magic comes from a fixed nonzero
 * constant instead of time(0) (the kernel has no RTC dependency here; the
 * value only needs to be nonzero for the integrity footers). */
#define NO_MALLOC_STATS 1
#define time(x) 0
#define DEFAULT_GRANULARITY ((size_t)4096U)

/* Fail closed: an exhausted heap returns 0 (the caller gets a NULL and
 * reports), never a set errno the kernel has no concept of. */
#define MALLOC_FAILURE_ACTION
/* Internal-corruption path: hang the machine rather than silently proceed. */
#define ABORT for(;;)
#define memcpy(a, b, n)  kmemcpy(a, b, n)
#define memmove(a, b, n) kmemmove(a, b, n)
#define memset(a, c, n)  kmemset(a, c, n)

#include "malloc.c"

#include "spinlock.h"

/* Kernel adapter: keep the mspace handle in one place. kallocator_init calls
 * dlmalloc_init to build the space over the kernel heap; every kmalloc/kfree
 * call below is an mspace_* call under heap_lock. An allocator that two
 * processes, a processor and another, or an interrupt can enter at once tears
 * its free lists apart. The sections are pure heap arithmetic; copies and
 * clears of block contents happen outside the lock. */
static mspace kheap_mspace = 0;
static spinlock_t heap_lock = SPINLOCK_INIT;

void dlmalloc_init(unsigned long size) {
    kheap_mspace = create_mspace_with_base((void *)HEAP_BASE, (size_t)size, 0);
}

void *dlmalloc_malloc(unsigned long size) {
    irqflags_t flags;
    void *p;
    if (!kheap_mspace) return 0;
    spin_lock_irqsave(&heap_lock, &flags);
    p = mspace_malloc(kheap_mspace, (size_t)size);
    spin_unlock_irqrestore(&heap_lock, flags);
    return p;
}

void *dlmalloc_memalign(unsigned long align, unsigned long size) {
    irqflags_t flags;
    void *p;
    if (!kheap_mspace) return 0;
    spin_lock_irqsave(&heap_lock, &flags);
    p = mspace_memalign(kheap_mspace, (size_t)align, (size_t)size);
    spin_unlock_irqrestore(&heap_lock, flags);
    return p;
}

void dlmalloc_free(void *ptr) {
    irqflags_t flags;
    if (!kheap_mspace) return;
    spin_lock_irqsave(&heap_lock, &flags);
    mspace_free(kheap_mspace, ptr);
    spin_unlock_irqrestore(&heap_lock, flags);
}

void *dlmalloc_calloc(unsigned long nmemb, unsigned long size) {
    void *p;
    if (size != 0 && nmemb > ~0UL / size) return 0;
    p = dlmalloc_malloc(nmemb * size);
    if (p) kmemset(p, 0, nmemb * size);
    return p;
}

void *dlmalloc_realloc(void *ptr, unsigned long size) {
    irqflags_t flags;
    unsigned long old;
    void *p;
    if (!kheap_mspace) return 0;
    if (!ptr) return dlmalloc_malloc(size);
    spin_lock_irqsave(&heap_lock, &flags);
    p = mspace_realloc_in_place(kheap_mspace, ptr, (size_t)size);
    spin_unlock_irqrestore(&heap_lock, flags);
    if (p) return p;
    old = (unsigned long)mspace_usable_size(ptr);
    p = dlmalloc_malloc(size);
    if (!p) return 0;
    kmemcpy(p, ptr, old < size ? old : size);
    dlmalloc_free(ptr);
    return p;
}

/** Docstring: Heap usage snapshot for the mem builtin. */
void dlmalloc_usage(unsigned long *used, unsigned long *free_b, unsigned long *arena) {
#if !NO_MALLINFO
    struct mallinfo mi;
    irqflags_t flags;
    if (!kheap_mspace) return;
    spin_lock_irqsave(&heap_lock, &flags);
    mi = mspace_mallinfo(kheap_mspace);
    spin_unlock_irqrestore(&heap_lock, flags);
    if (used != 0) *used = (unsigned long)mi.uordblks;
    if (free_b != 0) *free_b = (unsigned long)mi.fordblks;
    if (arena != 0) *arena = (unsigned long)mi.arena;
#else
    (void)used; (void)free_b; (void)arena;
#endif
}

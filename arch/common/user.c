/** Docstring: Address space, ELF loader and faults of programs on the
 * device-tree ports.
 *
 * The kernel keeps its identity map; programs live in two windows of it that
 * hold no device or memory: the low one (where static Linux executables are
 * linked) holds the image and the heap, the high one mappings and the stack.
 * Pages are allocated on first touch. A page is never writable and executable
 * at once, and kernel memory carries no program permission at all.
 */
#include "kernel.h"
#include "sched.h"
#include "sanitize.h"
#include "randmix.h"
#include "tty.h"
#include "vga_fb.h"
#include "drivers/kbd.h"
#include "arch/machine.h"
#include "arch/common/user.h"

#define TABLE_ENTRIES 512
#define GB (1UL << 30)
#define MB2 (2UL << 20)

#define LOW_START PORT_LOW_START
#define LOW_END 0x8000000UL
/** Docstring: Load base of position-independent executables. */
#define PIE_BASE 0x1000000UL
#define HIGH_GB PORT_HIGH_GB
/** Docstring: Window drawing buffers, at the addresses the ABI gives them. */
#define SURFACE_START MINIOS_DOOM_BACKBUF_ADDR
#define SURFACE_END (MINIOS_GFX_XRGB_ADDR + MINIOS_GFX_XRGB_MAX_BYTES)
#define HIGH_START (HIGH_GB * GB)
#define HIGH_END (HIGH_START + GB)
#define STACK_BYTES (8UL << 20)
#define STACK_TOP (HIGH_END - UPAGE)
/** Docstring: Unmapped space below the stack. */
#define STACK_GUARD (1UL << 20)

/** Docstring: In a range's protection: it holds bytes of a file, which are not
 * zero when touched again. */
#define UPROT_FILE 8u

#define PT_LOAD 1
#define PT_INTERP 3
#define PF_X 1u
#define PF_W 2u
#define PF_R 4u
#define ARGV_BYTES_MAX 65536UL
#define ARGV_COUNT_MAX 1024
#define AUX_PAIRS 15

#define E_NOMEM (-12)
#define E_ACCES (-13)
#define E_INVAL (-22)

/** Docstring: ELF64 program header. */
typedef struct {
    unsigned p_type, p_flags;
    unsigned long p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_align;
} Elf64_Phdr;

/** Docstring: 1 when the low table's 2 MB slot at va belongs to programs. */
static int low_slot(unsigned long va) {
    return (va + MB2 > LOW_START && va < LOW_END) || (va >= SURFACE_START && va < SURFACE_END);
}

/** Docstring: A mapped range. The table is unordered; ranges never overlap. */
typedef struct {
    unsigned long start, end;
    unsigned prot;
} uregion_t;
#define REGIONS_MAX 512

/** Docstring: Everything that makes one program's address space. The tables
 * come first: each needs a page of its own. l1 is the whole translation; the
 * kernel's part of it is the same in every space. */
struct uspace {
    unsigned long l1[TABLE_ENTRIES];
    unsigned long l2_low[TABLE_ENTRIES];
    unsigned long l2_high[TABLE_ENTRIES];
    uregion_t regions[REGIONS_MAX];
    int nregions;
    unsigned long brk_start, brk_end;
    /** Docstring: Most writable memory the program may map, 0 for no limit. */
    unsigned long data_max;
    /** Docstring: Tasks that use the space; not counted for the shell's. */
    int refs;
    struct {
        unsigned long entry, phdr;
        unsigned phnum;
        int loaded;
    } image;
} __attribute__((aligned(4096)));

/** Docstring: Space of programs the shell runs in the foreground. */
static uspace_t shell_space;
/** Docstring: The space the processor translates with now. */
static uspace_t *us = &shell_space;

/** Docstring: Point the program windows of a translation at an empty space. */
static void space_tables(uspace_t *sp, unsigned long *l1) {
    unsigned long i;
    for (i = 0; i < TABLE_ENTRIES; i++) {
        unsigned long pa = i * MB2;
        sp->l2_low[i] = low_slot(pa) ? 0 : pte_kernel_device(pa);
    }
    l1[0] = pte_table(sp->l2_low);
    l1[HIGH_GB] = pte_table(sp->l2_high);
}

void port_user_tables(unsigned long *l1) {
    space_tables(&shell_space, l1);
    kmemcpy(shell_space.l1, l1, sizeof(shell_space.l1));
}

uspace_t *port_space_shell(void) {
    return &shell_space;
}

uspace_t *port_space_new(void) {
    uspace_t *sp = kmalloc_aligned(sizeof(*sp), UPAGE);
    if (!sp) return 0;
    kmemset(sp, 0, sizeof(*sp));
    kmemcpy(sp->l1, shell_space.l1, sizeof(sp->l1));
    space_tables(sp, sp->l1);
    sp->refs = 1;
    return sp;
}

uspace_t *port_space_share(uspace_t *sp) {
    sp->refs++;
    return sp;
}

uspace_t *port_space_current(void) {
    return us;
}

/** Docstring: Spaces carry no hardware tag, so a change drops every cached
 * translation. Kernel addresses mean the same before and after. */
void port_space_use(uspace_t *sp) {
    if (sp == us) return;
    us = sp;
    port_translate_with(sp->l1);
}

static int in_window(unsigned long start, unsigned long end) {
    if (end < start) return 0;
    return (start >= LOW_START && end <= LOW_END) || (start >= HIGH_START && end <= HIGH_END) ||
           (start >= SURFACE_START && end <= SURFACE_END);
}

/** Docstring: Slot of the page descriptor for va, or 0. */
static unsigned long *pte_of(unsigned long va, int create) {
    unsigned long *l2 = va >= HIGH_START ? us->l2_high : us->l2_low;
    unsigned long idx = (va % GB) / MB2;
    unsigned long *l3;
    if (!(l2[idx] & PTE_VALID)) {
        if (!create) return 0;
        l3 = kmalloc_aligned(UPAGE, UPAGE);
        if (!l3) return 0;
        kmemset(l3, 0, UPAGE);
        port_pte_sync();
        l2[idx] = pte_table(l3);
    }
    l3 = (unsigned long *)pte_address(l2[idx]);
    return &l3[(va / UPAGE) % TABLE_ENTRIES];
}

static unsigned long page_entry(unsigned long pa, unsigned prot) {
    return pte_user_page(pa, (prot & UPROT_READ) != 0, (prot & UPROT_WRITE) != 0, (prot & UPROT_EXEC) != 0);
}

static uregion_t *region_at(unsigned long va) {
    int i;
    for (i = 0; i < us->nregions; i++)
        if (va >= us->regions[i].start && va < us->regions[i].end) return &us->regions[i];
    return 0;
}

/** Docstring: Give va a page if its range allows one. Returns the kernel
 * address of the page, or 0. */
static unsigned char *page_at(unsigned long va, unsigned prot) {
    unsigned long *pte = pte_of(va, 1);
    void *page;
    if (!pte) return 0;
    if (*pte & PTE_VALID) return (unsigned char *)pte_address(*pte);
    page = kmalloc_aligned(UPAGE, UPAGE);
    if (!page) return 0;
    kmemset(page, 0, UPAGE);
    *pte = page_entry((unsigned long)page, prot);
    port_pte_sync();
    return page;
}

static void page_drop(unsigned long va) {
    unsigned long *pte = pte_of(va, 0);
    unsigned long old;
    if (!pte || !(*pte & PTE_VALID)) return;
    old = *pte;
    *pte = 0;
    port_tlb_flush_page(va);
    if (!(old & PTE_BORROWED)) kfree_aligned((void *)pte_address(old));
}

static int region_add(unsigned long start, unsigned long end, unsigned prot) {
    if (us->nregions >= REGIONS_MAX) return 0;
    us->regions[us->nregions].start = start;
    us->regions[us->nregions].end = end;
    us->regions[us->nregions].prot = prot;
    us->nregions++;
    return 1;
}

/** Docstring: Cut the ranges at both ends of [start, end), so that every
 * range is inside or outside it. Returns 0 when the table is full. */
static int regions_split(unsigned long start, unsigned long end) {
    unsigned long cut[2];
    int k;
    cut[0] = start;
    cut[1] = end;
    for (k = 0; k < 2; k++) {
        uregion_t *r = region_at(cut[k]);
        if (!r || r->start == cut[k]) continue;
        if (!region_add(cut[k], r->end, r->prot)) return 0;
        r->end = cut[k];
    }
    return 1;
}

/** Docstring: 1 when more writable bytes stay within RLIMIT_DATA. */
static int data_allowed(unsigned long more) {
    unsigned long total = more;
    int i;
    if (!us->data_max) return 1;
    for (i = 0; i < us->nregions; i++)
        if ((us->regions[i].prot & UPROT_WRITE) && us->regions[i].start < SURFACE_START)
            total += us->regions[i].end - us->regions[i].start;
        else if ((us->regions[i].prot & UPROT_WRITE) && us->regions[i].start >= HIGH_START)
            total += us->regions[i].end - us->regions[i].start;
    return total <= us->data_max;
}

void port_user_data_max(unsigned long bytes) {
    us->data_max = bytes;
}

static int range_free(unsigned long start, unsigned long end) {
    int i;
    for (i = 0; i < us->nregions; i++)
        if (start < us->regions[i].end && us->regions[i].start < end) return 0;
    return 1;
}

long port_user_unmap(unsigned long addr, unsigned long len) {
    unsigned long end, va;
    int i;
    if ((addr % UPAGE) || !len || len > GB) return E_INVAL;
    end = addr + UPAGE_UP(len);
    if (!in_window(addr, end)) return E_INVAL;
    if (!regions_split(addr, end)) return E_NOMEM;
    for (i = 0; i < us->nregions;) {
        if (us->regions[i].start >= addr && us->regions[i].end <= end) {
            for (va = us->regions[i].start; va < us->regions[i].end; va += UPAGE) page_drop(va);
            us->regions[i] = us->regions[--us->nregions];
        } else i++;
    }
    return 0;
}

long port_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed) {
    if (!len || len > GB) return E_INVAL;
    if ((prot & UPROT_WRITE) && (prot & UPROT_EXEC)) return E_ACCES;
    len = UPAGE_UP(len);
    if (fixed) {
        long rc = port_user_unmap(addr, len);
        if (rc) return rc;
    } else {
        int i;
        addr = HIGH_START;
        for (i = 0; i < us->nregions; i++) {
            if (addr < us->regions[i].end && us->regions[i].start < addr + len) {
                addr = us->regions[i].end;
                i = -1;
            }
            if (addr + len > STACK_TOP - STACK_BYTES - STACK_GUARD) return E_NOMEM;
        }
    }
    if ((prot & UPROT_WRITE) && !data_allowed(len)) return E_NOMEM;
    if (!region_add(addr, addr + len, prot)) return E_NOMEM;
    return (long)addr;
}

long port_user_protect(unsigned long addr, unsigned long len, unsigned prot) {
    unsigned long end, va;
    int i;
    if ((addr % UPAGE) || len > GB) return E_INVAL;
    if (!len) return 0;
    if ((prot & UPROT_WRITE) && (prot & UPROT_EXEC)) return E_ACCES;
    end = addr + UPAGE_UP(len);
    for (va = addr; va < end; va += UPAGE)
        if (!region_at(va)) return E_NOMEM;
    if (!regions_split(addr, end)) return E_NOMEM;
    for (i = 0; i < us->nregions; i++)
        if (us->regions[i].start >= addr && us->regions[i].end <= end)
            us->regions[i].prot = prot | (us->regions[i].prot & UPROT_FILE);
    for (va = addr; va < end; va += UPAGE) {
        unsigned long *pte = pte_of(va, 0);
        if (!pte || !(*pte & PTE_VALID)) continue;
        if (*pte & PTE_BORROWED) continue;
        *pte = page_entry(pte_address(*pte), prot);
        port_tlb_flush_page(va);
    }
    port_code_sync();
    return 0;
}

void port_user_mark_file(unsigned long addr) {
    uregion_t *r = region_at(addr);
    if (r) r->prot |= UPROT_FILE;
}

/** Docstring: MADV_DONTNEED: anonymous pages are zero again when next touched.
 * Pages with a file's or the program's own bytes stay as they are. */
long port_user_discard(unsigned long addr, unsigned long len) {
    unsigned long va, end = addr + UPAGE_UP(len);
    if ((addr % UPAGE) || len > GB) return E_INVAL;
    for (va = addr; va < end; va += UPAGE) {
        const uregion_t *r = region_at(va);
        if (!r) return E_NOMEM;
        if (va >= HIGH_START && !(r->prot & UPROT_FILE)) page_drop(va);
    }
    return 0;
}

long port_user_brk(unsigned long end) {
    unsigned long from = UPAGE_UP(us->brk_end), to = UPAGE_UP(end);
    if (end < us->brk_start || end > LOW_END) return (long)us->brk_end;
    if (to > from) {
        uregion_t *heap = from > us->brk_start ? region_at(from - 1) : 0;
        if (!range_free(from, to) || !data_allowed(to - from)) return (long)us->brk_end;
        if (heap && heap->end == from && heap->prot == (UPROT_READ | UPROT_WRITE)) heap->end = to;
        else if (!region_add(from, to, UPROT_READ | UPROT_WRITE)) return (long)us->brk_end;
    } else if (to < from && port_user_unmap(to, from - to)) return (long)us->brk_end;
    us->brk_end = end;
    return (long)end;
}

int port_user_poke(unsigned long va, const void *src, unsigned long len) {
    const unsigned char *s = src;
    while (len) {
        unsigned long off = va % UPAGE, n = UPAGE - off;
        uregion_t *r = region_at(va);
        unsigned char *page = r ? page_at(va - off, r->prot) : 0;
        if (!page) return 0;
        if (n > len) n = len;
        kmemcpy(page + off, s, n);
        if (r->prot & UPROT_EXEC) port_code_clean(page, UPAGE);
        va += n;
        s += n;
        len -= n;
    }
    port_code_sync();
    return 1;
}

/** Docstring: Validate a range handed to the kernel and give it pages, so the
 * kernel's own reads cannot fault. For writes see port_user_writable. */
int user_range_ok(unsigned long p, unsigned long len) {
    unsigned long va;
    if (!us->image.loaded || p + len < p || !in_window(p, p + len)) return 0;
    for (va = p & ~(UPAGE - 1UL); va < p + len; va += UPAGE) {
        uregion_t *r = region_at(va);
        if (!r || !(r->prot & UPROT_READ) || !page_at(va, r->prot)) return 0;
    }
    return 1;
}

int port_user_writable(unsigned long p, unsigned long len) {
    unsigned long va;
    for (va = p & ~(UPAGE - 1UL); va < p + len; va += UPAGE) {
        const uregion_t *r = region_at(va);
        if (!r || !(r->prot & UPROT_WRITE)) return 0;
    }
    return 1;
}

int user_str_ok(unsigned long p, unsigned long maxlen) {
    unsigned long i;
    for (i = 0; i < maxlen; i++) {
        if ((i == 0 || (p + i) % UPAGE == 0) && !user_range_ok(p + i, 1)) return 0;
        if (!*(const char *)(p + i)) return 1;
    }
    return 0;
}

/** Docstring: Return every page and table; the windows are empty again. */
static void space_free(void) {
    unsigned long i;
    while (us->nregions > 0)
        if (port_user_unmap(us->regions[0].start, us->regions[0].end - us->regions[0].start)) break;
    us->nregions = 0;
    us->data_max = 0;
    for (i = 0; i < TABLE_ENTRIES; i++) {
        int low = low_slot(i * MB2);
        if (low && us->l2_low[i]) kfree_aligned((void *)pte_address(us->l2_low[i]));
        if (low) us->l2_low[i] = 0;
        if (us->l2_high[i]) kfree_aligned((void *)pte_address(us->l2_high[i]));
        us->l2_high[i] = 0;
    }
    port_tlb_flush_all();
    us->image.loaded = 0;
}

/** Docstring: Copy the pages one last-level table maps. The screen's stay the
 * screen's. Returns 0 without memory. */
static int copy_pages(unsigned long *to, const unsigned long *from) {
    unsigned long i;
    for (i = 0; i < TABLE_ENTRIES; i++) {
        unsigned char *page;
        if (!(from[i] & PTE_VALID)) continue;
        if (from[i] & PTE_BORROWED) {
            to[i] = from[i];
            continue;
        }
        page = kmalloc_aligned(UPAGE, UPAGE);
        if (!page) return 0;
        kmemcpy(page, (const void *)pte_address(from[i]), UPAGE);
        if (pte_executable(from[i])) port_code_clean(page, UPAGE);
        to[i] = pte_move(from[i], page);
    }
    return 1;
}

static int copy_tables(unsigned long *to, const unsigned long *from, int low) {
    unsigned long i;
    for (i = 0; i < TABLE_ENTRIES; i++) {
        unsigned long *table;
        if ((low && !low_slot(i * MB2)) || !(from[i] & PTE_VALID)) continue;
        table = kmalloc_aligned(UPAGE, UPAGE);
        if (!table) return 0;
        kmemset(table, 0, UPAGE);
        to[i] = pte_table(table);
        if (!copy_pages(table, (const unsigned long *)pte_address(from[i]))) return 0;
    }
    return 1;
}

uspace_t *port_space_fork(void) {
    uspace_t *sp = port_space_new();
    if (!sp) return 0;
    kmemcpy(sp->regions, us->regions, sizeof(sp->regions));
    sp->nregions = us->nregions;
    sp->brk_start = us->brk_start;
    sp->brk_end = us->brk_end;
    sp->data_max = us->data_max;
    sp->image = us->image;
    if (!copy_tables(sp->l2_low, us->l2_low, 1) || !copy_tables(sp->l2_high, us->l2_high, 0)) {
        port_space_delete(sp);
        return 0;
    }
    port_code_sync();
    return sp;
}

void port_space_empty_shell(void) {
    uspace_t *keep = us;
    port_space_use(&shell_space);
    space_free();
    port_space_use(keep);
}

void port_space_delete(uspace_t *sp) {
    uspace_t *keep = us == sp ? &shell_space : us;
    if (!sp || sp == &shell_space || --sp->refs > 0) return;
    port_space_use(sp);
    space_free();
    port_space_use(keep);
    kfree_aligned(sp);
}

static void *load_refuse(const char *why) {
    kprintf("exec: %s\n", why);
    space_free();
    return 0;
}

/** Docstring: Map one PT_LOAD segment. Segments with different permissions
 * must not share a page. */
static int load_segment(const unsigned char *data, unsigned size, const Elf64_Phdr *ph,
                        unsigned long bias) {
    unsigned long start = ph->p_vaddr + bias, from, to;
    unsigned prot = 0;
    if (ph->p_memsz == 0) return 1;
    if (ph->p_filesz > ph->p_memsz || ph->p_offset > size || ph->p_filesz > size - ph->p_offset) return 0;
    if (ph->p_memsz > LOW_END || start < LOW_START || start + ph->p_memsz > LOW_END) return 0;
    if (ph->p_flags & PF_R) prot |= UPROT_READ;
    if (ph->p_flags & PF_W) prot |= UPROT_WRITE;
    if (ph->p_flags & PF_X) prot |= UPROT_EXEC;
    if ((prot & UPROT_WRITE) && (prot & UPROT_EXEC)) return 0;
    from = start & ~(UPAGE - 1UL);
    to = UPAGE_UP(start + ph->p_memsz);
    if (!range_free(from, to) || !region_add(from, to, prot)) return 0;
    if (to > us->brk_start) us->brk_start = to;
    return ph->p_filesz == 0 || port_user_poke(start, data + ph->p_offset, ph->p_filesz);
}

/** Docstring: Drawing buffers at their ABI addresses, and the screen between
 * them for reading. Returns 0 when a table is full. */
static int map_surfaces(void) {
    unsigned long bytes = UPAGE_UP((unsigned long)fb_pitch * (unsigned long)fb_height), off;
    if (!fb_phys_base || bytes > MINIOS_NK_BACKBUF_ADDR - MINIOS_FB_ADDR) bytes = 0;
    if (!region_add(SURFACE_START, MINIOS_FB_ADDR, UPROT_READ | UPROT_WRITE)) return 0;
    if (!region_add(MINIOS_NK_BACKBUF_ADDR, SURFACE_END, UPROT_READ | UPROT_WRITE)) return 0;
    if (bytes && !region_add(MINIOS_FB_ADDR, MINIOS_FB_ADDR + bytes, UPROT_READ)) return 0;
    for (off = 0; off < bytes; off += UPAGE) {
        unsigned long *pte = pte_of(MINIOS_FB_ADDR + off, 1);
        if (!pte) return 0;
        *pte = page_entry(fb_phys_base + off, UPROT_READ) | PTE_BORROWED;
    }
    port_pte_sync();
    return 1;
}

void *load_exec_elf(void *data, unsigned size) {
    const unsigned char *bytes = data;
    const Elf64_Ehdr *e = data;
    unsigned long bias;
    unsigned i;
    if (!data || size < sizeof(*e)) return 0;
    space_free();
    if (e->e_machine != PORT_EM_MACHINE) {
        kprintf("exec: this program is for another processor (ELF machine %d); this is " ARCH_NAME "\n",
                (int)e->e_machine);
        return 0;
    }
    if (e->e_phentsize != sizeof(Elf64_Phdr) || e->e_phoff > size ||
        e->e_phnum > (size - e->e_phoff) / sizeof(Elf64_Phdr) || (e->e_phoff & 7UL))
        return load_refuse("damaged program header table");
    bias = e->e_type == ET_DYN ? PIE_BASE : 0;
    us->brk_start = 0;
    us->image.phdr = 0;
    for (i = 0; i < e->e_phnum; i++) {
        const Elf64_Phdr *ph = (const Elf64_Phdr *)(bytes + e->e_phoff) + i;
        if (ph->p_type == PT_INTERP) return load_refuse("dynamically linked programs are not supported");
        if (ph->p_type != PT_LOAD) continue;
        if (!load_segment(bytes, size, ph, bias)) return load_refuse("a segment does not fit or is damaged");
        if (e->e_phoff >= ph->p_offset &&
            e->e_phoff + (unsigned long)e->e_phnum * sizeof(Elf64_Phdr) <= ph->p_offset + ph->p_filesz)
            us->image.phdr = ph->p_vaddr + bias + (e->e_phoff - ph->p_offset);
    }
    us->image.entry = e->e_entry + bias;
    if (!region_at(us->image.entry) || !(region_at(us->image.entry)->prot & UPROT_EXEC))
        return load_refuse("the entry point is not in executable memory");
    if (!region_add(STACK_TOP - STACK_BYTES, STACK_TOP, UPROT_READ | UPROT_WRITE) ||
        !map_surfaces())
        return load_refuse("too many segments");
    us->brk_end = us->brk_start;
    us->image.phnum = e->e_phnum;
    us->image.loaded = 1;
    gfx_xrgb_bytes = MINIOS_GFX_XRGB_MAX_BYTES;
    return (void *)us->image.entry;
}

/** Docstring: Push a string; returns its address in the program, 0 when the
 * argument area is full. */
static unsigned long push_string(unsigned long *sp, const char *s) {
    unsigned long n = kstrlen(s) + 1UL;
    if (STACK_TOP - *sp + n > ARGV_BYTES_MAX) return 0;
    *sp -= n;
    return port_user_poke(*sp, s, n) ? *sp : 0;
}

/** Docstring: Linux process entry stack: argc, argv, environment, auxiliary
 * vector. Returns the stack pointer, 0 when the arguments do not fit. */
static unsigned long build_stack(int argc, char **argv, int nenv, const char *const *env) {
    unsigned long sp = STACK_TOP, seed[2], random, name, words;
    unsigned long *v;
    int i, n = 0, ok;
    if (argc < 1 || argc > ARGV_COUNT_MAX || nenv > ARGV_COUNT_MAX) return 0;
    words = 1UL + (unsigned long)argc + 1UL + (unsigned long)nenv + 1UL + AUX_PAIRS * 2UL;
    v = kmalloc(words * sizeof(*v));
    if (!v) return 0;
    if (!port_entropy(seed, sizeof(seed))) {
        seed[0] = randmix64(arch_cycle_counter());
        seed[1] = randmix64(seed[0] ^ (unsigned long)sys_ticks);
    }
    sp -= sizeof(seed);
    random = sp;
    ok = port_user_poke(sp, seed, sizeof(seed));
    v[n++] = (unsigned long)argc;
    for (i = 0; i < argc; i++) ok &= (v[n++] = push_string(&sp, argv[i])) != 0;
    v[n++] = 0;
    for (i = 0; i < nenv; i++) ok &= (v[n++] = push_string(&sp, env[i])) != 0;
    v[n++] = 0;
    name = v[1];
    {
        const unsigned long aux[AUX_PAIRS][2] = {
            { 3, us->image.phdr }, { 4, sizeof(Elf64_Phdr) }, { 5, us->image.phnum }, { 6, UPAGE },
            { 7, 0 }, { 8, 0 }, { 9, us->image.entry }, { 11, procs[current_pid].cred.euid }, { 12, procs[current_pid].cred.euid },
            { 16, PORT_HWCAP }, { 17, 100 }, { 23, 0 }, { 25, random }, { 31, name }, { 0, 0 } };
        for (i = 0; i < AUX_PAIRS; i++) {
            v[n++] = aux[i][0];
            v[n++] = aux[i][1];
        }
    }
    sp = (sp - words * sizeof(*v)) & ~15UL;
    ok = ok && port_user_poke(sp, v, words * sizeof(*v));
    kfree(v);
    return ok ? sp : 0;
}

unsigned long port_user_stack(int argc, char **argv, char **envp) {
    static const char *const first_env[] = { "PATH=/bin", "HOME=/", "TERM=linux", "USER=user" };
    int nenv = 0;
    unsigned long sp;
    if (envp)
        while (envp[nenv]) nenv++;
    sp = envp ? build_stack(argc, argv, nenv, (const char *const *)envp)
              : build_stack(argc, argv, (int)(sizeof(first_env) / sizeof(first_env[0])), first_env);
    if (!sp) {
        kprintf("exec: arguments too long or out of memory\n");
        space_free();
    }
    return sp;
}

int k_exec_user(void *entry, int argc, char **argv) {
    unsigned long sp;
    void (*old_signal)(int, int) = console_tty.sig_pgrp;
    long code;
    if (!us->image.loaded || (unsigned long)entry != us->image.entry) {
        kprintf("exec: the program is not loaded\n");
        return -1;
    }
    sp = port_user_stack(argc, argv, 0);
    if (!sp) return -1;
    port_syscall_start(1);
    port_program_begin(argv[0]);
    console_tty.sig_pgrp = port_terminal_signal;
    user_program_active = 1;
    code = port_user_enter(us->image.entry, sp);
    code = port_program_end((int)code);
    user_program_active = 0;
    console_tty.sig_pgrp = old_signal;
    port_syscall_finish(1);
    space_free();
    arch_irq_enable();
    return (int)code;
}

int port_user_owns(unsigned long va) {
    return us->image.loaded && in_window(va, va + 1UL);
}

void port_user_fault(const port_frame_t *f, unsigned long cause, unsigned long addr, int code) {
    kprintf("\nprogram stopped: class 0x%lx pc 0x%lx address 0x%lx\n", cause, f->pc, addr);
    port_user_exit(code);
}

void port_user_call(port_frame_t *f) {
    arch_irq_enable();
    PORT_ARGS(f)[0] = (unsigned long)port_syscall(f);
    port_desktop_turn();
    arch_irq_disable();
}

void port_user_touch(port_frame_t *f, unsigned long cause, unsigned long addr, unsigned need) {
    uregion_t *r = region_at(addr);
    unsigned long *pte = r ? pte_of(addr, 0) : 0;
    int present = pte && (*pte & PTE_VALID);
    if (!r || !(r->prot & need) || present) port_user_fault(f, cause, addr, UEXIT_FAULT);
    if (!page_at(addr & ~(UPAGE - 1UL), r->prot)) port_user_fault(f, cause, addr, UEXIT_NO_MEMORY);
}

/** Docstring: Interrupt from a program. Ctrl+C is noticed here when the program
 * computes without calling the kernel; a graphics program gets it as a key.
 * This is also where a program that never waits gives the others their turn. */
void port_user_irq(port_frame_t *f) {
    port_irq(f);
    yield();
    port_check_interrupt();
}

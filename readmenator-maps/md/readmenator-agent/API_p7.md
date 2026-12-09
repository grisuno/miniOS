# API (page 7 of 22)
Previous: [API_p6.md](API_p6.md)

## kernel/editor.c
Depends on: `headers/editor.h`, `headers/shell.h`
- `edit_alloc` (function) `kernel/editor.c:38` `static EditBuf *edit_alloc(const char *fname)`
- `edit_free` (function) `kernel/editor.c:55` `static void edit_free(EditBuf *e)`
- `edit_load` (function) `kernel/editor.c:61` `static int edit_load(EditBuf *e)`
- `edit_save` (function) `kernel/editor.c:99` `static int edit_save(EditBuf *e)`
- `edit_print` (function) `kernel/editor.c:113` `static void edit_print(EditBuf *e, int idx)`
- `edit_list` (function) `kernel/editor.c:123` `static void edit_list(EditBuf *e, int start, int end)` -- List a (possibly empty) range [start, end], both 1-based inclusive.
- `edit_set_line` (function) `kernel/editor.c:135` `static int edit_set_line(EditBuf *e, int idx, const char *text)`
- `edit_insert` (function) `kernel/editor.c:144` `static int edit_insert(EditBuf *e, int idx, const char *text)`
- `edit_delete` (function) `kernel/editor.c:154` `static int edit_delete(EditBuf *e, int idx)`
- `edit_line_cstr` (function) `kernel/editor.c:166` `static void edit_line_cstr(EditLine *l, char *out)` -- Copy a line into a NUL-terminated scratch buffer (lines are otherwise * stored length-prefixed without a terminator).
- `edit_search` (function) `kernel/editor.c:171` `static void edit_search(EditBuf *e, const char *needle)`
- `edit_status` (function) `kernel/editor.c:188` `static void edit_status(EditBuf *e)`
- `edit_usage` (function) `kernel/editor.c:196` `static void edit_usage(void)`
- `edit_refuse_save` (function) `kernel/editor.c:207` `static int edit_refuse_save(EditBuf *e)` -- A buffer that did not hold the whole file must never be written back: * saving it would drop the part that was never...
- `edit_arg_line` (function) `kernel/editor.c:213` `static int edit_arg_line(int argc, char **argv, EditBuf *e, int *out)`
- `edit_loop` (function) `kernel/editor.c:224` `static void edit_loop(EditBuf *e)`
- `shell_cmd_edit` (function) `kernel/editor.c:329` `void shell_cmd_edit(int argc, char **argv)`

## kernel/exec.c
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/msr.h`, `headers/drivers/kbd.h`, `headers/proc_sec.h`, `headers/sched.h`, `headers/vga_fb.h`
- `vga_mode_set` (function) `kernel/exec.c:61` `void vga_mode_set(int on)`
- `vga_mode_is_active` (function) `kernel/exec.c:62` `int  vga_mode_is_active(void)`
- `vga_gfx_ran_set` (function) `kernel/exec.c:63` `void vga_gfx_ran_set(int on)`
- `k_user_fault_return` (function) `kernel/exec.c:66` `void k_user_fault_return(void)` -- VGA mode tracking: set/cleared by k_exec_user and k_run_rel when a * graphics program owns the display. static int...
- `setup_user_stack` (function) `kernel/exec.c:83` `unsigned long *setup_user_stack(char *sbase, unsigned long ssize,
                               ...`
- `k_run_rel` (function) `kernel/exec.c:233` `int k_run_rel(prog_entry_t entry, int argc, char **argv)`
- `kexit` (function) `kernel/exec.c:284` `void kexit(int code)`

## kernel/futex.c
Depends on: `headers/futex.h`, `headers/sync.h`
- `futex_hash` (function) `kernel/futex.c:23` `static unsigned long futex_hash(unsigned long uaddr)`
- `futex_bucket` (function) `kernel/futex.c:31` `static futex_bucket_t *futex_bucket(unsigned long uaddr)`
- `futex_init` (function) `kernel/futex.c:36` `void futex_init(void)` -- static unsigned long futex_hash(unsigned long uaddr) { unsigned long word = uaddr >> 2; word ^= word >> 16; word *=...
- `futex_unlink_locked` (function) `kernel/futex.c:50` `static void futex_unlink_locked(futex_bucket_t *b, int pid)` -- Unlink pid from bucket b's queue (bucket lock held).
- `futex_forget` (function) `kernel/futex.c:76` `void futex_forget(int pid)` -- Docstring: Drop pid from the futex queues (see futex.h).
- `futex_linux_cmd` (function) `kernel/futex.c:128` `int futex_linux_cmd(long op)` -- futex_table.awaited[cur->pid] = uaddr; if (b->head == WQ_NONE) { b->head = cur->pid; b->tail = cur->pid; } else {...
- `futex_timeout_remaining_us` (function) `kernel/futex.c:139` `long futex_timeout_remaining_us(int cmd, long sec, long nsec, unsigned long now_us)` -- } /** Docstring: Decode a Linux futex(2) op to WAIT/WAKE. int futex_linux_cmd(long op) { long cmd; if (op < 0)...
- `futex_wake` (function) `kernel/futex.c:158` `long futex_wake(unsigned long uaddr, int n)` -- Docstring: Wake up to n sleepers waiting on uaddr.

## kernel/klog.c
- `klog_set_level` (function) `kernel/klog.c:29` `void klog_set_level(log_level_t level)`
- `klog_set_subsys_level` (function) `kernel/klog.c:33` `void klog_set_subsys_level(log_subsystem_t subsys, log_level_t level)`
- `klog_disable` (function) `kernel/klog.c:38` `void klog_disable(void)`
- `klog_enable` (function) `kernel/klog.c:39` `void klog_enable(void)`
- `klog` (function) `kernel/klog.c:41` `void klog(log_level_t level, log_subsystem_t subsys,
          const char *fmt, ...)`
- `klog_hexdump` (function) `kernel/klog.c:119` `void klog_hexdump(log_level_t level, log_subsystem_t subsys,
                  const void *data, ...`

## kernel/ldso_parse.c
Depends on: `headers/ldso.h`
Imported by: `tests/test_ldso.c`
- `ldso_rd16` (function) `kernel/ldso_parse.c:18` `static unsigned ldso_rd16(const unsigned char *p)`
- `ldso_rd32` (function) `kernel/ldso_parse.c:22` `static unsigned long ldso_rd32(const unsigned char *p)`
- `ldso_rd64` (function) `kernel/ldso_parse.c:27` `static unsigned long long ldso_rd64(const unsigned char *p)`
- `ldso_slice` (function) `kernel/ldso_parse.c:32` `static int ldso_slice(const unsigned char *file, unsigned long long fsize,
        unsigned long ...`
- `ldso_valid_ehdr` (function) `kernel/ldso_parse.c:40` `static int ldso_valid_ehdr(const unsigned char *file,
        unsigned long long fsize)`
- `ldso_vaddr_to_offset` (function) `kernel/ldso_parse.c:54` `int ldso_vaddr_to_offset(const unsigned char *file,
        unsigned long long fsize, unsigned lo...`
- `ldso_segments` (function) `kernel/ldso_parse.c:86` `int ldso_segments(const unsigned char *file, unsigned long long fsize,
        LdsoSeg *segs, uns...`
- `ldso_find_dynamic` (function) `kernel/ldso_parse.c:120` `int ldso_find_dynamic(const unsigned char *file, unsigned long long fsize,
        unsigned long ...`
- `ldso_scan_dynamic` (function) `kernel/ldso_parse.c:150` `int ldso_scan_dynamic(const unsigned char *file, unsigned long long fsize,
        unsigned long ...`
- `ldso_sym_count` (function) `kernel/ldso_parse.c:213` `int ldso_sym_count(const unsigned char *file, unsigned long long fsize,
        unsigned long lon...`
- `ldso_copy_str` (function) `kernel/ldso_parse.c:227` `int ldso_copy_str(const unsigned char *file, unsigned long long fsize,
        unsigned long long...`
- `ldso_name_eq` (function) `kernel/ldso_parse.c:250` `static int ldso_name_eq(const unsigned char *tab, unsigned long long strsz,
        unsigned long...`
- `ldso_sym_lookup` (function) `kernel/ldso_parse.c:263` `int ldso_sym_lookup(const unsigned char *file, unsigned long long fsize,
        unsigned long lo...`
- `ldso_rela_count` (function) `kernel/ldso_parse.c:296` `int ldso_rela_count(const LdsoDynInfo *info, unsigned *nrela)`
- `ldso_read_rela` (function) `kernel/ldso_parse.c:309` `int ldso_read_rela(const unsigned char *file, unsigned long long fsize,
        unsigned long lon...`
- `ldso_basename` (function) `kernel/ldso_parse.c:331` `void ldso_basename(char *out, const char *src)`

## kernel/loader.c
Depends on: `headers/ldso.h`, `headers/minifs.h`, `headers/pcache.h`, `headers/sched.h`, `headers/sign.h`, `headers/vga_fb.h`
- `elf_name_copy` (function) `kernel/loader.c:114` `static void elf_name_copy(char *out, unsigned out_cap, const char *tab,
                         ...`
- `elf_load_fail` (function) `kernel/loader.c:128` `static void elf_load_fail(void *base, void **sec_addrs, const char *why)`
- `elf_load` (function) `kernel/loader.c:136` `void *elf_load(void *data, unsigned size, void **base_out)`
- `inodes` (function) `kernel/loader.c:381` `* Pseudo inodes (LDSO_INO_BASE + slot) keep registry pages apart from * MiniFS inodes in the shared cache. No unload...`
- `ldso_pseudo_stat` (function) `kernel/loader.c:402` `int ldso_pseudo_stat(int ino, unsigned long *size_out)`
- `ldso_pseudo_read` (function) `kernel/loader.c:416` `int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len)`
- `ldso_read_file` (function) `kernel/loader.c:441` `static int ldso_read_file(const char *name, unsigned char **out,
        unsigned *size_out)` -- Read a whole library file by DT_NEEDED name: exact path first, then the basename, ramdisk before MiniFS (the shell's...
- `ldso_ensure_slot` (function) `kernel/loader.c:483` `static int ldso_ensure_slot(const char *needed, int *slot_out)` -- Resolve a DT_NEEDED name to a registry slot, loading and reserving on first use.
- `consistent` (function) `kernel/loader.c:579` `* consistent (the next exec forgets them, a dying window frees them),
 * and only reports. */
sta...`
- `images` (function) `kernel/loader.c:790` `* Static images (no dynamic section, or none needed) return 0 at * once, so the legacy paths never observe a...`
- `ldso_bind_into` (function) `kernel/loader.c:794` `int ldso_bind_into(void *data, unsigned size, unsigned long base,
        unsigned long cr3, vma_...` -- Bind one executable image with DT_NEEDED libraries: map every library into the target window, then resolve each...
- `apply_exec_relocs` (function) `kernel/loader.c:984` `static void apply_exec_relocs(void *data, unsigned size, unsigned long base,
                    ...`
- `elf_note_pad` (function) `kernel/loader.c:1072` `static unsigned long elf_note_pad(unsigned long n)` -- case R_X86_64_GLOB_DAT: case R_X86_64_JUMP_SLOT: PP = S; break; } } } } #define SHT_NOTE    7 #define SIGN_NOTE_NAME...
- `elf_sign_note_span` (function) `kernel/loader.c:1083` `static int elf_sign_note_span(const unsigned char *img, unsigned long off,
                      ...` -- Docstring: Pull the signature descriptor out of one PT_NOTE span.
- `elf_sign_note_find` (function) `kernel/loader.c:1108` `static int elf_sign_note_find(const unsigned char *img, unsigned size,
                          ...` -- Docstring: Find a signature note across the PT_NOTE segments. * Reports 1 with the first descriptor found, else 0.
- `elf_sign_section_find` (function) `kernel/loader.c:1132` `static int elf_sign_section_find(const unsigned char *img, unsigned size,
                       ...` -- Docstring: Find a signature note in the SHT_NOTE section table.
- `elf_sign_u64` (function) `kernel/loader.c:1172` `static void elf_sign_u64(ed_sha *c, unsigned long v)` -- elf_note_pad(SIGN_DESC_BYTES)) continue; elf_name_copy(secname, sizeof(secname), shstrtab, shstr->sh_size...
- `elf_sign_u32` (function) `kernel/loader.c:1181` `static void elf_sign_u32(ed_sha *c, unsigned v)` -- } return 0; } /** Docstring: Feed one little-endian u64 into the image digest. static void elf_sign_u64(ed_sha *c...
- `load_exec_elf` (function) `kernel/loader.c:1262` `void *load_exec_elf(void *data, unsigned size)`
- `process` (function) `kernel/loader.c:1288` `* atomic section: a 100 Hz tick between two segments would switch * CR3 into another process (copies landing in its...`
- `base_out` (function) `kernel/loader.c:1395` `* the link base via base_out (0 when the caller runs static images
 * only: the dynamic binder ne...`
- `elf_wants_process` (function) `kernel/loader.c:1432` `int elf_wants_process(const void *data, unsigned size)` -- Does an ET_EXEC/ET_DYN image ask to run as a process (minios_abi.h, process note)?
- `load_exec_elf_into` (function) `kernel/loader.c:1456` `void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3,
                         u...`
- `time` (function) `kernel/loader.c:1520` `* time (with the failing offset);`

## kernel/lz4_kernel.c
Depends on: `headers/lz4_kernel.h`
- `LZ4_read32` (function) `kernel/lz4_kernel.c:7` `static inline unsigned int LZ4_read32(const unsigned char *p)`
- `LZ4_read16` (function) `kernel/lz4_kernel.c:14` `static inline unsigned int LZ4_read16(const unsigned char *p)`
- `LZ4_write16` (function) `kernel/lz4_kernel.c:21` `static inline void LZ4_write16(unsigned char *dst, unsigned short v)`
- `LZ4_hash` (function) `kernel/lz4_kernel.c:26` `static unsigned int LZ4_hash(const unsigned char *p)`
- `LZ4_compressBound` (function) `kernel/lz4_kernel.c:33` `int LZ4_compressBound(int inputSize)`
- `LZ4_compress_default` (function) `kernel/lz4_kernel.c:40` `int LZ4_compress_default(const char *src, char *dst, int srcSize, int dstCapacity)`
- `slots` (function) `kernel/lz4_kernel.c:43` `* runs from file writes on 16 KB proc slots (stack discipline, * CLAUDE.md). OOM returns 0 and the caller stores...`
- `LZ4_decompress_safe` (function) `kernel/lz4_kernel.c:176` `int LZ4_decompress_safe(const char *src, char *dst, int compressedSize, int dstCapacity)`

## kernel/minifetch.c
Depends on: `headers/minifetch.h`, `headers/minifs.h`, `headers/net.h`, `headers/rtc.h`, `headers/sched.h`, `headers/vga_fb.h`
- `minifetch_row` (function) `kernel/minifetch.c:57` `static void minifetch_row(const unsigned char *img, int w, int h, int row,
                      ...` -- "       DOOM  ready.           ", "                              ", "                              ", "...
- `minifetch_logo` (function) `kernel/minifetch.c:81` `static void minifetch_logo(char rows[16][33])` -- const unsigned char *p1 = img + ((y1 * w) + sx) * 4; unsigned lum; if (p0[3] < 128 && p1[3] < 128) { out[x] = ' '...
- `minifetch_specs` (function) `kernel/minifetch.c:101` `static int minifetch_specs(char lines[20][96])` -- stbi_image_free(img); for (r = 0; r < mf_cfg.logo_rows; r++) { for (i = 0; i < mf_cfg.logo_cols; i++) rows[r][i] =...
- `shell_cmd_minifetch` (function) `kernel/minifetch.c:156` `void shell_cmd_minifetch(void)` -- ksprintf(lines[n++], "Display: %dx%dx%d", fb_width, fb_height, fb_bpp); ksprintf(lines[n++], "Net...
- `frame` (function) `kernel/minifetch.c:159` `* frame (stack discipline, CLAUDE.md). Fail-closed on OOM. */ char (*specs)[96] = (char (*)[96])kmalloc(20 * 96);`

## kernel/mm.c
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/sched.h`
- `kheap_ram_top` (function) `kernel/mm.c:19` `static unsigned long kheap_ram_top(void)` -- RAM top from the CMOS extended-memory count (the identity map covers the first gigabyte; nothing else reports the...
- `kallocator_init` (function) `kernel/mm.c:32` `void kallocator_init(void)` -- Build the heap over [HEAP_BASE, HEAP_BASE + kheap_size): the layout maximum, never past the installed RAM (a smaller...
- `kmalloc_report_failure` (function) `kernel/mm.c:53` `static void kmalloc_report_failure(unsigned long size)`
- `kmalloc` (function) `kernel/mm.c:66` `void *kmalloc(unsigned long size)`
- `kmalloc_page` (function) `kernel/mm.c:81` `void *kmalloc_page(void)` -- One page-aligned heap page (the page-table and user-page allocator's backing). memalign keeps the cost at one page...
- `kfree` (function) `kernel/mm.c:90` `void kfree(void *ptr)`
- `kcalloc` (function) `kernel/mm.c:111` `void *kcalloc(unsigned long nmemb, unsigned long size)`
- `krealloc` (function) `kernel/mm.c:115` `void *krealloc(void *ptr, unsigned long size)`
- `kmalloc_aligned` (function) `kernel/mm.c:127` `void *kmalloc_aligned(unsigned long size, unsigned long align)` -- Docstring: Aligned allocation with a recoverable raw pointer.
- `kfree_aligned` (function) `kernel/mm.c:143` `void kfree_aligned(void *ptr)` -- Docstring: Release a kmalloc_aligned block.

## kernel/mm/cow.c
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/sched.h`, `headers/tlb.h`, `headers/vga_fb.h`
- `alternative` (function) `kernel/mm/cow.c:20` `* window is one instruction wide and the alternative (no CoW) is * documented, so the trade stands. */ #include...`
- `cow_slot` (function) `kernel/mm/cow.c:68` `static unsigned long cow_slot(unsigned long phys)`
- `cow_find` (function) `kernel/mm/cow.c:73` `static int cow_find(unsigned long phys)` -- unsigned long phys; int ref; } cow_entry_t; static cow_entry_t *cow_tab; static unsigned long cow_live; static...
- `cow_remove` (function) `kernel/mm/cow.c:85` `static void cow_remove(int idx)` -- Retire entry idx: a tombstone keeps later probe chains intact; an empty * table drops every tombstone at once.
- `cow_table_ensure` (function) `kernel/mm/cow.c:98` `static void cow_table_ensure(void)` -- Create the table on first use, outside cow_lock (allocation).
- `cow_rehash` (function) `kernel/mm/cow.c:110` `static void cow_rehash(void)` -- Reinsert the live entries in place when tombstones lengthen the probe chains: lift each live entry out and insert it...
- `cow_page_shared` (function) `kernel/mm/cow.c:132` `int cow_page_shared(unsigned long phys)` -- Docstring: True when phys is still shared copy-on-write. mprotect consults this before setting a writable bit...
- `cow_copy_demand` (function) `kernel/mm/cow.c:166` `static void cow_copy_demand(unsigned long pcr3, unsigned long ccr3)` -- Copy the parent's demand-paging reservations (non-present PTEs carrying PTE_DEMAND) into the child: a reserved...
- `cow_track` (function) `kernel/mm/cow.c:191` `static int cow_track(unsigned long phys)`
- `private` (function) `kernel/mm/cow.c:217` `* for every present page in a private (non-graphics) slot. Shared * graphics slots are never CoW: the compositor...`
- `cow_walk` (function) `kernel/mm/cow.c:221` `static void cow_walk(unsigned long cr3, cow_walk_fn fn)`
- `cow_fork_one` (function) `kernel/mm/cow.c:255` `static void cow_fork_one(unsigned long pcr3, unsigned long va,
        volatile unsigned long *ppte)`
- `CPU` (function) `kernel/mm/cow.c:287` `* address space down on every other CPU (tlb_shootdown in do_fork_ex). */
unsigned long cow_fork_...`
- `cow_resolve` (function) `kernel/mm/cow.c:356` `int cow_resolve(unsigned long cr3, unsigned long va)` -- Docstring: Resolve a write fault on a CoW page: last sharer gets a permission upgrade, otherwise the faulting window...
- `cow_release_window` (function) `kernel/mm/cow.c:421` `void cow_release_window(unsigned long cr3)` -- Docstring: Drop one window's CoW shares before its pages are freed: multi-shared pages are unmapped here (phys...
- `cow_shared` (function) `kernel/mm/cow.c:464` `int cow_shared(void)` -- idx = cow_find(phys); if (idx < 0) continue; if (cow_tab[idx].ref > 1) { cow_tab[idx].ref--; pt[k] = 0; } else {...

## kernel/mm/paging.c
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/msr.h`, `headers/ldso.h`, `headers/minifs.h`, `headers/pcache.h`, `headers/tlb.h`, `headers/vga_fb.h`
- `mm_page_aligned_alloc` (function) `kernel/mm/paging.c:32` `static unsigned char *mm_page_aligned_alloc(unsigned size,
                                      ...` -- Page-align a kmalloc'd region.
- `mm_setup_protections` (function) `kernel/mm/paging.c:41` `void mm_setup_protections(void)`
- `kmm_ensure_pt` (function) `kernel/mm/paging.c:221` `static volatile unsigned long *kmm_ensure_pt(unsigned long phys)` -- Docstring: Return the 4 KB page table backing a 2 MB identity slot, splitting the boot leaf if needed.
- `coherent` (function) `kernel/mm/paging.c:245` `* for memory a device reads and writes by DMA: a controller that is not cache
 * coherent (and an...`
- `mm_user_pte_update` (function) `kernel/mm/paging.c:376` `void mm_user_pte_update(unsigned long vaddr, int exec, unsigned long cr3)`
- `mm_user_set_exec` (function) `kernel/mm/paging.c:396` `void mm_user_set_exec(unsigned long start, unsigned long end, unsigned long cr3)`
- `pt_owned_index` (function) `kernel/mm/paging.c:414` `static int pt_owned_index(unsigned long phys, unsigned long *byte, unsigned *bit)`
- `pt_page_owned` (function) `kernel/mm/paging.c:425` `int pt_page_owned(unsigned long phys)` -- #define PT_OWNED_BYTES (HEAP_SIZE / 0x1000UL / 8UL) static unsigned char *pt_owned; static int...
- `pt_page_alloc` (function) `kernel/mm/paging.c:432` `void *pt_page_alloc(void)`
- `pt_page_free` (function) `kernel/mm/paging.c:451` `void pt_page_free(void *ptr)`
- `pt_clone_user` (function) `kernel/mm/paging.c:460` `uint64_t pt_clone_user(uint64_t parent_cr3)`
- `mt_shared_slot` (function) `kernel/mm/paging.c:589` `static int mt_shared_slot(unsigned long pd_idx)` -- The legacy path identity-maps the user window (VA == PA), so every CR3 built by pt_clone_user aliases the same...
- `pt_clone_user_empty` (function) `kernel/mm/paging.c:608` `unsigned long pt_clone_user_empty(void)` -- Fresh user window: kernel mappings copied, every user PT zeroed, graphics slots re-shared from the boot tables.
- `mm_user_ensure_page` (function) `kernel/mm/paging.c:665` `int mm_user_ensure_page(unsigned long cr3, unsigned long va)` -- Ensure one 4 KB user page at va inside cr3 exists (heap-owned). * Returns 0 on success, -1 on OOM or when va leaves...
- `honest` (function) `kernel/mm/paging.c:695` `* and invlpg keeps the local TLB honest (cross-CPU shootdown rides
 * the documented T5 follow-up...`
- `mm_demand_pte` (function) `kernel/mm/paging.c:744` `unsigned long mm_demand_pte(unsigned long prot)` -- Docstring: PTE walker shared by the fault, fork and teardown * paths (forward declaration; documented at the...
- `mm_anon_frame` (function) `kernel/mm/paging.c:755` `static int mm_anon_frame(unsigned long phys)` -- Heap-owned anonymous frame: the only kind an unmap may free (the shared pid-0 window and graphics slots map fixed...
- `mm_anon_fault` (function) `kernel/mm/paging.c:819` `int mm_anon_fault(unsigned long cr3, unsigned long va, int write)` -- Resolve a fault on a reservation: map a zeroed page with the reserved protection.
- `mm_file_page_phys` (function) `kernel/mm/paging.c:901` `unsigned long mm_file_page_phys(unsigned long cr3, unsigned long va)` -- Docstring: Read the mapped phys for va in cr3, 0 when the PTE is absent or non-present.
- `mm_file_pte` (function) `kernel/mm/paging.c:920` `static volatile unsigned long *mm_file_pte(unsigned long cr3,
        unsigned long va)` -- Docstring: Locate the PTE for va in cr3 without allocating.
- `tables` (function) `kernel/mm/paging.c:1050` `* tables (munmap/mremap in caller context, under their mm_lock);`
- `explicitly` (function) `kernel/mm/paging.c:1051` `* teardown passes the dying window explicitly (zombie-exclusive, no * lock needed). unmap == 0 drops refs only...`
- `PTE` (function) `kernel/mm/paging.c:1055` `* PTE (a cache page stays cached, but no stale writer may reach it).
 * Never allocates. */
void ...`
- `mm_file_break` (function) `kernel/mm/paging.c:1110` `int mm_file_break(unsigned long cr3, unsigned long va)` -- Docstring: Break a write fault on a cache-shared file page into a private copy (fail-closed).
- `mm_copy_user_page` (function) `kernel/mm/paging.c:1189` `int mm_copy_user_page(unsigned long dst_cr3, unsigned long src_cr3, unsigned long va)` -- Copy one present user page from src_cr3 to the same VA in dst_cr3, allocating the destination page.
- `pt_free_user` (function) `kernel/mm/paging.c:1267` `void pt_free_user(uint64_t cr3)`

## kernel/mm/swap.c
Depends on: `headers/ide.h`, `headers/lz4_kernel.h`
- `unwired` (function) `kernel/mm/swap.c:7` `* * Currently unwired (the isolated-window spawn path superseded the * swap-out design);`
- `swap_ensure` (function) `kernel/mm/swap.c:28` `static int swap_ensure(void)` -- #include "ide.h" #include "lz4_kernel.h" #define SWAP_CHUNK_RAW     65536 #define SWAP_CHUNK_CMP     (SWAP_CHUNK_RAW...
- `swap_lba` (function) `kernel/mm/swap.c:41` `static unsigned long swap_lba(void)`
- `swap_out` (function) `kernel/mm/swap.c:47` `int swap_out(unsigned long window_sz)`
- `swap_in` (function) `kernel/mm/swap.c:97` `int swap_in(void)`

## kernel/mm/tlb.c
Depends on: `headers/sched.h`, `headers/smp.h`, `headers/spinlock.h`, `headers/tlb.h`
- `tlb_others_on` (function) `kernel/mm/tlb.c:36` `static int tlb_others_on(unsigned long cr3)` -- 1 when another online CPU is running address space cr3 right now.
- `tlb_shootdown` (function) `kernel/mm/tlb.c:49` `void tlb_shootdown(unsigned long cr3)`
- `tlb_shootdown_count` (function) `kernel/mm/tlb.c:71` `unsigned long tlb_shootdown_count(void)`
- `tlb_shootdown_timeouts` (function) `kernel/mm/tlb.c:75` `unsigned long tlb_shootdown_timeouts(void)`

## kernel/panic.c
Depends on: `headers/panic.h`, `headers/sched.h`, `headers/vga_fb.h`
- `panic_hex` (function) `kernel/panic.c:23` `static void panic_hex(unsigned long v, int digits)`
- `panic_fb_puts` (function) `kernel/panic.c:30` `static void panic_fb_puts(const char *s)`
- `panic_fb_hex` (function) `kernel/panic.c:61` `static void panic_fb_hex(unsigned long v, int digits)`
- `panic_screen` (function) `kernel/panic.c:98` `void panic_screen(unsigned long vector, unsigned long err,
        unsigned long rip, unsigned lo...` -- Docstring: Paint the panic screen for an unrecoverable fault and halt when asked. vector/err/rip/rsp come from the...

## kernel/percpu_rq.c
Depends on: `headers/percpu_rq.h`
- `rq_cpu_valid` (function) `kernel/percpu_rq.c:14` `static int rq_cpu_valid(int cpu)`
- `rq_init` (function) `kernel/percpu_rq.c:19` `void rq_init(void)` -- topology and on spinlock.h for the ring locks, which keeps it host-testable (tests/test_percpu_rq.c, make...
- `rq_enqueue` (function) `kernel/percpu_rq.c:41` `void rq_enqueue(int cpu, int pid)` -- Docstring: Record pid as READY work for cpu.
- `rq_pop_local` (function) `kernel/percpu_rq.c:61` `int rq_pop_local(int cpu)` -- return; spin_lock_irqsave(&rqueues[cpu].lock, &flags); if (rqueues[cpu].count >= RQ_DEPTH) { rqueues[cpu].drops++...
- `rq_steal_once` (function) `kernel/percpu_rq.c:89` `int rq_steal_once(int self_cpu, int *from_cpu)` -- Docstring: Non-blocking steal of one hint from another CPU's ring.
- `rq_empty` (function) `kernel/percpu_rq.c:115` `int rq_empty(int cpu)` -- pid = rqueues[c].ring[rqueues[c].head]; rqueues[c].ring[rqueues[c].head] = WQ_NONE_HINT; rqueues[c].head =...
- `rq_note_poll` (function) `kernel/percpu_rq.c:127` `void rq_note_poll(int cpu)` -- /** Docstring: True when cpu holds no hint.
- `rq_should_rescan` (function) `kernel/percpu_rq.c:137` `int rq_should_rescan(int cpu)` -- return empty; } /** Docstring: Count an unsuccessful claim poll for the rescan schedule. void rq_note_poll(int cpu)...
- `rq_stats` (function) `kernel/percpu_rq.c:152` `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals,
              unsigned long *d...` -- irqflags_t flags; int due = 0; if (!rq_cpu_valid(cpu)) return 1; spin_lock_irqsave(&rqueues[cpu].lock, &flags); if...

## kernel/perm.c
Depends on: `headers/perm.h`
- `in_list` (function) `kernel/perm.c:10` `static int in_list(uint32_t gid, const uint32_t *groups, uint32_t n)`
- `perm_check_groups` (function) `kernel/perm.c:17` `int perm_check_groups(unsigned short mode, uint32_t file_uid,
                      uint32_t file...`
- `perm_check` (function) `kernel/perm.c:33` `int perm_check(unsigned short mode, uint32_t file_uid, uint32_t file_gid,
               uint32_t...`

## kernel/printf.c
- `putc_buf` (function) `kernel/printf.c:7` `static void putc_buf(char c, void *ctx, int *written)`
- `putc_file` (function) `kernel/printf.c:13` `static void putc_file(char c, void *ctx, int *written)`
- `putc_str` (function) `kernel/printf.c:19` `static void putc_str(char c, void *ctx, int *written)`
- `emit_num` (function) `kernel/printf.c:26` `static void emit_num(void (*emit)(char, void *, int *), void *ctx, int *written,
                ...`
- `kformat` (function) `kernel/printf.c:44` `static void kformat(void (*emit)(char, void *, int *), void *ctx,
                    int *writte...`
- `kfprintf` (function) `kernel/printf.c:157` `int kfprintf(KFILE *f, const char *fmt, ...)`
- `ksprintf` (function) `kernel/printf.c:166` `int ksprintf(char *buf, const char *fmt, ...)`
- `putc_snbuf` (function) `kernel/printf.c:178` `static void putc_snbuf(char c, void *ctx, int *written)`
- `ksnprintf` (function) `kernel/printf.c:184` `int ksnprintf(char *buf, unsigned long size, const char *fmt, ...)`

## kernel/proc_sec.c
Depends on: `headers/proc_sec.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/seccomp_bpf.h`, `headers/syscalls_proc.h`
- `pid_ok` (function) `kernel/proc_sec.c:74` `static int pid_ok(int pid)`
- `chain_put` (function) `kernel/proc_sec.c:78` `static void chain_put(sec_filter_t *f)`
- `proc_sec_inherit` (function) `kernel/proc_sec.c:87` `void proc_sec_inherit(int child, int parent)`
- `proc_sec_release` (function) `kernel/proc_sec.c:101` `void proc_sec_release(int pid)`
- `proc_sec_exec` (function) `kernel/proc_sec.c:115` `void proc_sec_exec(int pid)` -- execve keeps the filters and no_new_privs (Linux) and makes the fresh * image dumpable again.
- `proc_sec_set_exe` (function) `kernel/proc_sec.c:119` `void proc_sec_set_exe(int pid, const char *resolved)`
- `proc_sec_exe` (function) `kernel/proc_sec.c:125` `const char *proc_sec_exe(int pid)`
- `sec_kill` (function) `kernel/proc_sec.c:130` `static void sec_kill(long n, int whole_group)` -- if (pid_ok(pid)) sec_undumpable[pid] = 0; } void proc_sec_set_exe(int pid, const char *resolved) { if (!pid_ok(pid)...
- `proc_sec_filter` (function) `kernel/proc_sec.c:136` `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret)`
- `sec_install` (function) `kernel/proc_sec.c:191` `static long sec_install(const sbpf_insn *prog, unsigned len, int strict)` -- Validate and push one program onto the caller's chain. strict skips the * no_new_privs requirement, as Linux strict...
- `sec_install_user` (function) `kernel/proc_sec.c:224` `static long sec_install_user(long ufprog)` -- return ERR_EINVAL; } kfree(scratch); node->ref = 1; node->len = len; node->depth = depth; node->prev = head...
- `proc_sec_prctl` (function) `kernel/proc_sec.c:235` `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5)`
- `proc_sec_seccomp` (function) `kernel/proc_sec.c:290` `long proc_sec_seccomp(long op, long flags, long uargs)`

## kernel/rcu.c
Depends on: `headers/rcu.h`
- `rcu_me` (function) `kernel/rcu.c:13` `static cpu_t *rcu_me(void)`
- `rcu_me` (function) `kernel/rcu.c:17` `static cpu_t *rcu_me(void)` -- else
- `rcu_cpu_valid` (function) `kernel/rcu.c:40` `static int rcu_cpu_valid(int cpu)`
- `rcu_init` (function) `kernel/rcu.c:45` `void rcu_init(void)` -- unsigned long qs[MAX_CPUS]; unsigned long depth[MAX_CPUS]; rcu_slot_t pending[RCU_CB_MAX]; int pending_count...
- `rcu_read_lock` (function) `kernel/rcu.c:63` `void rcu_read_lock(void)` -- for (i = 0; i < MAX_CPUS; i++) { rcu_state.qs[i] = 0; rcu_state.depth[i] = 0; } for (i = 0; i < RCU_CB_MAX; i++) {...
- `rcu_read_unlock` (function) `kernel/rcu.c:75` `void rcu_read_unlock(void)` -- /** Docstring: Enter a read section on the current CPU.
- `rcu_deref` (function) `kernel/rcu.c:88` `void *rcu_deref(void *volatile *pp)` -- /** Docstring: Leave a read section.
- `rcu_publish` (function) `kernel/rcu.c:94` `void rcu_publish(void *volatile *pp, void *v)` -- return; spin_lock_irqsave(&rcu_state.lock, &flags); if (rcu_state.depth[cpu] > 0) rcu_state.depth[cpu]...
- `rcu_note_tick` (function) `kernel/rcu.c:126` `void rcu_note_tick(int cpu)` -- if (rcu_state.pending_count >= RCU_CB_MAX) { r = RCU_ERR_FULL; } else { rcu_slot_t *s =...
- `rcu_note_idle` (function) `kernel/rcu.c:137` `void rcu_note_idle(int cpu)` -- } /** Docstring: Record a quiescent state for cpu at the current epoch. void rcu_note_tick(int cpu) { irqflags_t...
- `rcu_poll` (function) `kernel/rcu.c:152` `void rcu_poll(void)` -- Docstring: Advance the epoch and run due callbacks.
- `expires` (function) `kernel/rcu.c:193` `* expires (ticks stalled, never a hang). No completion assert is
 * possible here by design: a re...`

## kernel/redirect.c
- `shell_report_exit` (function) `kernel/redirect.c:11` `void shell_report_exit(int code)`
- `shell_report` (function) `kernel/redirect.c:17` `void shell_report(const char *what, const char *detail)`
- `shell_take_redirect` (function) `kernel/redirect.c:25` `int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode)`

## kernel/sched.c
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/hal_io.h`, `headers/arch/x86/msr.h`, `headers/drivers/mouse.h`, `headers/drivers/xhci.h`, `headers/futex.h`, `headers/ksignal.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/percpu_rq.h`, `headers/proc_sec.h`, `headers/rcu.h`, `headers/sb16.h`, `headers/sched.h`, `headers/smp.h`, `headers/spawn.h`, `headers/sync.h`, `headers/tick.h`, `headers/tlb.h`, `headers/vga_fb.h`
- `sched_tick_audio` (function) `kernel/sched.c:27` `static void sched_tick_audio(void *ctx)` -- #include "proc_sec.h" #include "ksignal.h" #include "bootdefs.h" #include "vga_fb.h" #include "sb16.h" #include...
- `sched_tick_desktop` (function) `kernel/sched.c:33` `static void sched_tick_desktop(void *ctx)` -- #include "tick.h" #include "arch/x86/hal_io.h" #include "arch/x86/msr.h" #include "drivers/mouse.h" #include...
- `sched_tick_usb` (function) `kernel/sched.c:44` `static void sched_tick_usb(void *ctx)` -- Docstring: USB tick adapter.
- `user_trampoline` (function) `kernel/sched.c:67` `extern void user_trampoline(void);`
- `fork_trampoline` (function) `kernel/sched.c:68` `extern void fork_trampoline(void);`
- `proc_inherit_ids` (function) `kernel/sched.c:77` `static void proc_inherit_ids(proc_t *child, const proc_t *parent)` -- New slots inherit the parent's process group and session like fork does; a parentless slot (the pid-0 shell) leads...
- `exec_enter` (function) `kernel/sched.c:86` `extern void exec_enter(unsigned long frame);`
- `read_cr3` (function) `kernel/sched.c:88` `static inline unsigned long read_cr3(void)`
- `PROC_KSTACK_OFF` (function) `kernel/sched.c:96` `* PROC_KSTACK_OFF (it cannot use C here). The asm derives both * immediates from headers/syscall_asm.h, so this...`
- `descriptor` (function) `kernel/sched.c:111` `* descriptor (two slots) per CPU past the 5 stage-2 entries. */ _Static_assert((5 + 2 * MAX_CPUS) * 8 ==...`
- `here` (function) `kernel/sched.c:142` `* smp_ap_idle_loop here (idle_proc ctx.rsp points at the top). */ static char ap_idle_stack[MAX_CPUS][4096]...`
- `kstack_paint` (function) `kernel/sched.c:185` `static void kstack_paint(uint64_t top, unsigned long size)`
- `kstack_usage` (function) `kernel/sched.c:194` `static int kstack_usage(uint64_t top, unsigned long size,
                        unsigned long *...` -- allocation rate only, never in the ISR path; the report is fail-closed * (a dead canary prints OVERFLOW, never a...
- `kstack_is_slot_end` (function) `kernel/sched.c:213` `static int kstack_is_slot_end(uint64_t v)` -- pid of a live process still standing on the stack slot ending at top (its kernel stack, or the stack its open...
- `kstack_of` (function) `kernel/sched.c:223` `static uint64_t kstack_of(int j)` -- The stack slot process j stands on: PCB.kstack between syscalls, the entry's saved top while a syscall is open (the...
- `kstack_owner` (function) `kernel/sched.c:230` `static int kstack_owner(uint64_t top)`
- `kstack_scan_serial` (function) `kernel/sched.c:245` `static void kstack_scan_serial(void)` -- Serial-only stack census for the exception dump: every pool slot in use, its owner and high-water mark, and "CANARY...
- `alloc_kstack` (function) `kernel/sched.c:276` `static uint64_t alloc_kstack(void)`
- `live` (function) `kernel/sched.c:300` `* every reap leaked its own stack and released a neighbour that could
 * still be live (two procs...`
- `MXCSR` (function) `kernel/sched.c:320` `* A fresh image is explicit zeros plus the default MXCSR (0x1F80, all
 * exceptions masked): fxsa...`
- `fpu_restore_from` (function) `kernel/sched.c:328` `static inline void fpu_restore_from(void *area)`
- `fpu_alloc_clean` (function) `kernel/sched.c:332` `static void *fpu_alloc_clean(void)`
- `fpu_free_proc` (function) `kernel/sched.c:350` `static void fpu_free_proc(proc_t *p)`
- `vma_ctx_alloc` (function) `kernel/sched.c:356` `vma_ctx_t *vma_ctx_alloc(void)` -- Per-process VMA contexts (vma.h contract; defined here so vma.c stays * host-testable).
- `vma_ctx_free` (function) `kernel/sched.c:366` `void vma_ctx_free(vma_ctx_t *c)`
- `copy` (function) `kernel/sched.c:376` `* copy (fail closed, fork refuses) instead of forging pointers. */
/* Name the link a fork could ...`
- `vma_ctx_copy` (function) `kernel/sched.c:385` `static vma_ctx_t *vma_ctx_copy(vma_ctx_t *src)`
- `vma_owned` (function) `kernel/sched.c:460` `static int vma_owned(proc_t *p)`
- `sched_lock` (function) `kernel/sched.c:466` `* hold sched_lock (+mm_lock at the swap sites);`
- `vma_save_proc` (function) `kernel/sched.c:468` `static void vma_save_proc(proc_t *p)` -- Rebind the global VMA view alongside the brk/mmap view.
- `vma_load_proc` (function) `kernel/sched.c:472` `static void vma_load_proc(proc_t *p)`
- `mm_owner` (function) `kernel/sched.c:486` `static proc_t *mm_owner(proc_t *p)` -- The process whose brk/mmap/VMA view an address space lives in: p itself unless p is a CLONE_VM thread, then the...
- `mm_view_enter` (function) `kernel/sched.c:508` `static void mm_view_enter(proc_t *nxt)` -- Make the globals describe nxt's address space before nxt runs, from any entry path (a switch, the timer, or the idle...
- `mm_view_claim_current` (function) `kernel/sched.c:527` `void mm_view_claim_current(void)` -- The running process installed a fresh view itself (execve, spawn * restore): it is the holder from now on.
- `kstack_report` (function) `kernel/sched.c:534` `void kstack_report(void)` -- Serial-observable stack health: per-proc high-water marks plus the legacy 32 KB syscall stack, ending in `kstack...
- `schedtop_report` (function) `kernel/sched.c:577` `void schedtop_report(void)` -- `schedtop` -- one screenful of scheduler state: uptime from the 100 Hz tick, per-CPU current pid, then one row per...
- `slot` (function) `kernel/sched.c:581` `* must not eat a quarter of a 16 KB slot (see the stack discipline * contract in CLAUDE.md). Fail-closed on OOM. */...`
- `sys_ticks` (function) `kernel/sched.c:641` `* sys_ticks (PIT 100 Hz on the BSP, broadcast as IPIs to APs);`
- `irqstat_report` (function) `kernel/sched.c:645` `void irqstat_report(void)` -- `irqstat` -- interrupt arrivals per source.
- `rtl_counters` (function) `kernel/sched.c:648` `extern void rtl_counters(unsigned int *tx_frames, unsigned int *rx_frames);`
- `rtl_present` (function) `kernel/sched.c:650` `extern int rtl_present(void);`
- `stub` (function) `kernel/sched.c:664` `* gdb stub (`make gdb`, then `target remote :1234` from the host). These
 * helpers are the seria...`
- `gdb_dump_report` (function) `kernel/sched.c:711` `void gdb_dump_report(unsigned long addr, unsigned long len)`
- `sched_idle_on_kernel_cr3` (function) `kernel/sched.c:737` `int sched_idle_on_kernel_cr3(int cpu)` -- 1 when cpu's idle context runs on the kernel tables (the `smp` builtin * reports it as idle_cr3=kernel|stale).
- `idt_set` (function) `kernel/sched.c:759` `static void idt_set(int vec, void (*h)(void))` -- Parked trap frames for preempted ring-3 contexts, one slot per pid.
- `idt_init` (function) `kernel/sched.c:770` `static void idt_init(void)`
- `pic_init` (function) `kernel/sched.c:786` `static void pic_init(void)` -- NMI is the TLB shootdown (kernel/mm/tlb.c): its own gate, its own * IST stack, never the trap-frame path....
- `IRQ4` (function) `kernel/sched.c:810` `* IRQ4 (COM1, UART IER stays 0 so it never fires) + * IRQ5 (Sound Blaster 16 DMA done). In the mask register a bit...`
- `pit_init` (function) `kernel/sched.c:821` `static void pit_init(void)` -- Master: unmask IRQ0 (timer) + IRQ1 (keyboard) + IRQ2 (cascade) + IRQ4 (COM1, UART IER stays 0 so it never fires) +...
- `pic_eoi` (function) `kernel/sched.c:828` `static void pic_eoi(int irq)`
- `tss_write_desc` (function) `kernel/sched.c:835` `static void tss_write_desc(int cpu)`
- `tss_init` (function) `kernel/sched.c:852` `static void tss_init(void)`
- `tss_init_ap` (function) `kernel/sched.c:884` `void tss_init_ap(int cpu)` -- Load this AP's task register.
- `context` (function) `kernel/sched.c:902` `* context (anything entered via k_exec_user) is inside a syscall
 * (entry swapped 0 in), and a c...`
- `point` (function) `kernel/sched.c:915` `* return address as the resume point ("continue the ISR"), which
 * required the stranded ISR fra...`
- `FSBASE` (function) `kernel/sched.c:927` `* for FSBASE (per-proc TLS): a thread preempted after arch_prctl * would otherwise resume with whatever base the...`
- `sched_next_locked` (function) `kernel/sched.c:944` `static int sched_next_locked(int start, int vm_only)` -- Fair-share scan with sched_lock HELD.
- `sched_set_nice` (function) `kernel/sched.c:962` `int sched_set_nice(int pid, int nice)` -- for (t = 0; t < MAX_PROCS; t++) { int cand = (start + 1 + t) % MAX_PROCS; unsigned long key; if (procs[cand].state...
- `seccomp_deny_one` (function) `kernel/sched.c:971` `int seccomp_deny_one(int pid, int n)` -- procs[best].state = PROC_RUNNING; procs[best].vruntime += SCHED_BASE_QUANTUM + (unsigned long)(procs[best].nice +...
- `seccomp_allow_one` (function) `kernel/sched.c:978` `int seccomp_allow_one(int pid, int n)`
- `seccomp_denied` (function) `kernel/sched.c:985` `int seccomp_denied(int pid, int n)`
- `smp_try_claim_hint` (function) `kernel/sched.c:994` `static int smp_try_claim_hint(int pid, int vm_only)` -- Claim one READY thread for this CPU's idle loop (the AP only claims CLONE_VM threads): marks it RUNNING under lock...
- `smp_claim_thread_v` (function) `kernel/sched.c:1010` `static int smp_claim_thread_v(int vm_only)`
- `smp_ap_idle_loop` (function) `kernel/sched.c:1056` `void smp_ap_idle_loop(void)` -- AP idle loop: hlt until a CLONE_VM thread is ready, run it, repeat.
- `sched_ap_preempt` (function) `kernel/sched.c:1090` `static void sched_ap_preempt(trap_frame_t *frame)` -- AP timer preemption: time-slice the AP's current CLONE_VM thread with the next READY one.
- `smp_any_ap_idle` (function) `kernel/sched.c:1160` `static int smp_any_ap_idle(void)` -- True when some AP is idle.
- `rlimit_cpu_exceeded` (function) `kernel/sched.c:1196` `int rlimit_cpu_exceeded(int pid)`
- `isr_dispatch` (function) `kernel/sched.c:1217` `void isr_dispatch(int vector, trap_frame_t *frame)`
- `syscall` (function) `kernel/sched.c:1334` `* outgoing syscall (see sched_rearm_kgs). Without * this the next entry swapgs puts garbage under GS * and the pid...`
- `BSP` (function) `kernel/sched.c:1794` `* CPU believe it is the BSP (wrong per-CPU identity, two CPUs
         * running the shell contex...`
- `proc_get` (function) `kernel/sched.c:1835` `proc_t *proc_get(int pid)`
- `proc_create` (function) `kernel/sched.c:1841` `int proc_create(const char *name, int parent_pid)`
- `cred_group_apply` (function) `kernel/sched.c:1942` `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c,
                     uint3...`
- `cred_group_setgroups` (function) `kernel/sched.c:1961` `int cred_group_setgroups(uint32_t n, const uint32_t *list)`
- `cred_group_get` (function) `kernel/sched.c:1979` `void cred_group_get(cred_t *out)`
- `proc_spawn_elf_inner` (function) `kernel/sched.c:2009` `static int proc_spawn_elf_inner(const char *name, void *data, unsigned size,
                   i...` -- Spawn body: runs with the timer held off by the wrapper below, so page-table construction, heap allocation and the...
- `proc_spawn_elf` (function) `kernel/sched.c:2180` `int proc_spawn_elf(const char *name, void *data, unsigned size,
                   int argc, char...` -- Atomic spawn wrapper: the whole construction (page tables, image copy, stack, publish) runs with the timer held off...
- `schedule` (function) `kernel/sched.c:2222` `* that keeps schedule()'s own rbp runs the caller's frame accesses
 * (locals, leave/ret) on the ...`
- `schedule` (function) `kernel/sched.c:2229` `void schedule(void)`
- `PROC_SWITCHING` (function) `kernel/sched.c:2255` `* while the thread is still PROC_SWITCHING (never claimable), * then set the resume point and publish. A...`
- `yield` (function) `kernel/sched.c:2310` `void yield(void)`
- `returns` (function) `kernel/sched.c:2318` `* that returns (and the resumed thread returns with IF=1). */ __asm__ volatile("cli");`
- `do_exit` (function) `kernel/sched.c:2325` `void do_exit(int code)`
- `do_thread_spawn` (function) `kernel/sched.c:2391` `long do_thread_spawn(unsigned long fn, unsigned long stack,
                     unsigned long arg)` -- frame is ambiguous, this one starts cleanly at fn(arg) on the given stack:  child RIP = fn, child RSP = stack, child...
- `registers` (function) `kernel/sched.c:2429` `* registers (float args would need XMM inheritance, which the * arg-passing contract does not carry: fn takes one...`
- `itself` (function) `kernel/sched.c:2618` `* the shell itself (use mrun first), and a CLONE_VM thread forking
 * would duplicate shared stat...`
- `ctx_from_frame` (function) `kernel/sched.c:2641` `static void ctx_from_frame(ctx_regs_t *c, const syscall_frame_t *f)` -- Every register Linux preserves across a syscall, copied into a child's * PCB so it resumes after the syscall exactly...
- `fork_child_settid` (function) `kernel/sched.c:2659` `void fork_child_settid(void)` -- First code a fork or clone child runs (fork_trampoline, its own window live): store its tid at the...
- `do_fork` (function) `kernel/sched.c:2668` `long do_fork(void)`
- `fork_report` (function) `kernel/sched.c:2674` `static void fork_report(const char *what)` -- A fork that fails names the resource that ran out (failure paths * report): -ENOMEM alone cannot tell a heap leak...
- `do_fork_ex` (function) `kernel/sched.c:2681` `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid)`
- `shares` (function) `kernel/sched.c:2699` `* thread on another CPU kept its writable translation and wrote straight * into frames the child now shares (the...`
- `MSR` (function) `kernel/sched.c:2740` `* in the MSR (the PCB field refreshes on switch-out) and its FPU * regs live in the CPU (the PCB image refreshes on...`
- `do_clone_thread` (function) `kernel/sched.c:2847` `static long do_clone_thread(unsigned long flags, unsigned long newsp,
                           ...` -- NPTL thread (clone with CLONE_VM|CLONE_SIGHAND|CLONE_THREAD): same window and fd view, resumes after the syscall on...
- `kill_group_threads_locked` (function) `kernel/sched.c:2974` `static void kill_group_threads_locked(int tgid, int except)` -- Zombify every live CLONE_THREAD member of a group except one pid.
- `do_group_exit` (function) `kernel/sched.c:2995` `void do_group_exit(int code)` -- Linux exit_group(2) and fatal-signal semantics, minus the caller's own exit (the caller follows with do_exit or...
- `aslr_mix` (function) `kernel/sched.c:3024` `static unsigned long aslr_mix(unsigned long salt)`
- `aslr_stack_bytes` (function) `kernel/sched.c:3033` `unsigned long aslr_stack_bytes(void)`
- `aslr_brk_pages` (function) `kernel/sched.c:3034` `unsigned long aslr_brk_pages(void)`
- `aslr_mmap_pages` (function) `kernel/sched.c:3035` `unsigned long aslr_mmap_pages(void)`
- `aslr_dyn_base` (function) `kernel/sched.c:3036` `unsigned long aslr_dyn_base(void)`
- `cli` (function) `kernel/sched.c:3045` `* cli (disk PIO must never run with the timer held off);`
- `adopt` (function) `kernel/sched.c:3059` `* adopt (armed by Linux O_CLOEXEC on open);`
- `do_execve` (function) `kernel/sched.c:3063` `long do_execve(char *kpath, int kargc, char **kargv)` -- Scope, fail-closed: the caller must be an isolated non-CLONE_VM ring-3 proc (pid 0 has no own window; a thread...
- `proc_running_anywhere` (function) `kernel/sched.c:3306` `static int proc_running_anywhere(int pid)` -- A zombie may still be finishing its exit tail (schedule()'s save and switch) on its own kernel stack on some CPU...
- `reap_autoreap_locked` (function) `kernel/sched.c:3315` `static void reap_autoreap_locked(int tgid)` -- Reclaim every auto-reaped (CLONE_THREAD) zombie, or only those of one * thread group when tgid >= 0.
- `alloc_pid_locked` (function) `kernel/sched.c:3327` `static int alloc_pid_locked(void)` -- First free pid slot after reclaiming finished threads, or -1.
- `group_threads_live_locked` (function) `kernel/sched.c:3339` `static int group_threads_live_locked(int tgid)` -- 1 while a thread of group tgid has not finished exiting: still alive, or a zombie some CPU is still running on.
- `waitpid_scan` (function) `kernel/sched.c:3350` `static int waitpid_scan(int pid, int *found)`
- `do_waitpid` (function) `kernel/sched.c:3371` `int do_waitpid(int pid)`
- `waitpid_has_child` (function) `kernel/sched.c:3388` `static int waitpid_has_child(int pid)` -- 1 when the caller has a waitable child matching pid (-1 = any): one that is not an auto-reaped thread, in any state...
- `do_waitpid_linux` (function) `kernel/sched.c:3440` `int do_waitpid_linux(int pid, int options, int *found, int *kind)`
- `shell_reap_nb` (function) `kernel/sched.c:3459` `int shell_reap_nb(int *pid_out, int *code_out)` -- Reap one zombie child for `jobs`/auto-reap messages: returns 1 with * pid+code, or 0 when none is ready.
- `shell_reap_one` (function) `kernel/sched.c:3473` `int shell_reap_one(int pid, int *code_out)` -- Reap one specific zombie child (foreground wait).
- `shell_nchildren` (function) `kernel/sched.c:3485` `int shell_nchildren(void)` -- Reap one specific zombie child (foreground wait).
- `do_kill` (function) `kernel/sched.c:3511` `int do_kill(int pid)` -- True kill: the TARGET becomes a zombie for its parent to reap (its stack/tables free in do_waitpid, never here).
- `do_kill_code` (function) `kernel/sched.c:3517` `int do_kill_code(int pid, int code)` -- End pid with exit code (negative: killed by signal -code, as wait4 * reports it).
- `do_getpgid` (function) `kernel/sched.c:3549` `int do_getpgid(int pid)` -- Process group and session helpers (docs/spec/users.md): the syscall layer passes raw Linux arguments here, so 0...
- `do_getsid` (function) `kernel/sched.c:3565` `int do_getsid(int pid)`
- `do_setpgid` (function) `kernel/sched.c:3581` `int do_setpgid(int pid, int pgid)`
- `do_setsid` (function) `kernel/sched.c:3613` `int do_setsid(void)`
- `timer_tick` (function) `kernel/sched.c:3629` `void timer_tick(void)`
- `sched_init` (function) `kernel/sched.c:3634` `void sched_init(void)`
- `it` (function) `kernel/sched.c:3644` `* it (SPAWN/exec point proc 0 here transiently);`
- `park` (function) `kernel/sched.c:3697` `* an image its live FPU registers would be dropped by the preempt * park (the save path skips a null area). */...`
- `zeroed` (function) `kernel/sched.c:3708` `* still zeroed (kmemset happens inside idt_init) faults through a * null gate. Handlers for 32/33/44 are safe...`

## kernel/scrollback.c
- `vga_scroll` (function) `kernel/scrollback.c:4` `* Captured lazily from vga_scroll();`
- `sb_init` (function) `kernel/scrollback.c:17` `void sb_init(void)`
- `sb_capture_row0` (function) `kernel/scrollback.c:23` `void sb_capture_row0(void)`
- `sb_reset` (function) `kernel/scrollback.c:34` `void sb_reset(void)`
- `sb_get_count` (function) `kernel/scrollback.c:38` `int sb_get_count(void)`
- `sb_get_head` (function) `kernel/scrollback.c:39` `int sb_get_head(void)`
- `sb_get_char` (function) `kernel/scrollback.c:41` `char sb_get_char(int row, int col)`

## kernel/seccomp_bpf.c
Depends on: `headers/seccomp_bpf.h`
- `sbpf_opcode_ok` (function) `kernel/seccomp_bpf.c:17` `static int sbpf_opcode_ok(const sbpf_insn *in)` -- Freestanding: no libc, no kernel state; the same object links into the kernel and into the host test.  #include...
- `sbpf_check` (function) `kernel/seccomp_bpf.c:69` `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch)`
- `sbpf_load_word` (function) `kernel/seccomp_bpf.c:114` `static unsigned int sbpf_load_word(const sbpf_data *d, unsigned off)` -- scratch[pc + 1u + in->k] &= (unsigned short)memvalid; } else { scratch[pc + 1u + in->jt] &= (unsigned...
- `sbpf_run` (function) `kernel/seccomp_bpf.c:120` `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d)`
- `sbpf_action_rank` (function) `kernel/seccomp_bpf.c:194` `int sbpf_action_rank(unsigned int action)`

## kernel/serial.c
Depends on: `headers/sched.h`
- `serial_init` (function) `kernel/serial.c:20` `void serial_init(void)`
- `serial_tx_ready` (function) `kernel/serial.c:30` `static int serial_tx_ready(void)`
- `serial_rx_ready` (function) `kernel/serial.c:31` `static int serial_rx_ready(void)`
- `serial_putc` (function) `kernel/serial.c:33` `void serial_putc(char c)`
- `serial_e_count` (function) `kernel/serial.c:38` `unsigned long serial_e_count(void)`
- `serial_puts` (function) `kernel/serial.c:40` `void serial_puts(const char *s)`
- `serial_available` (function) `kernel/serial.c:42` `int serial_available(void)`
- `serial_getc` (function) `kernel/serial.c:44` `int serial_getc(void)`


Next: [API_p8.md](API_p8.md)

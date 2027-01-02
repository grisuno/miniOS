# Subsystem: kernel (page 2 of 6)
Previous: [KB_kernel.md](KB_kernel.md)

## kernel/ldso_parse.c
- Doc: Docstring: kernel/ldso_parse.c -- pure dynamic-table parsing (T8 ld.so).
- Layer: utility
- Language: c
- Symbols:
  - `ldso_rd16` (function, line 18) `static unsigned ldso_rd16(const unsigned char *p)`
  - `ldso_rd32` (function, line 22) `static unsigned long ldso_rd32(const unsigned char *p)`
  - `ldso_rd64` (function, line 27) `static unsigned long long ldso_rd64(const unsigned char *p)`
  - `ldso_slice` (function, line 32) `static int ldso_slice(const unsigned char *file, unsigned long long fsize,
        unsigned long ...`
  - `ldso_valid_ehdr` (function, line 40) `static int ldso_valid_ehdr(const unsigned char *file,
        unsigned long long fsize)`
  - `ldso_vaddr_to_offset` (function, line 54) `int ldso_vaddr_to_offset(const unsigned char *file,
        unsigned long long fsize, unsigned lo...`
  - `ldso_segments` (function, line 86) `int ldso_segments(const unsigned char *file, unsigned long long fsize,
        LdsoSeg *segs, uns...`
  - `ldso_find_dynamic` (function, line 120) `int ldso_find_dynamic(const unsigned char *file, unsigned long long fsize,
        unsigned long ...`
  - `ldso_scan_dynamic` (function, line 150) `int ldso_scan_dynamic(const unsigned char *file, unsigned long long fsize,
        unsigned long ...`
  - `ldso_sym_count` (function, line 213) `int ldso_sym_count(const unsigned char *file, unsigned long long fsize,
        unsigned long lon...`
  - `ldso_copy_str` (function, line 227) `int ldso_copy_str(const unsigned char *file, unsigned long long fsize,
        unsigned long long...`
  - `ldso_name_eq` (function, line 250) `static int ldso_name_eq(const unsigned char *tab, unsigned long long strsz,
        unsigned long...`
  - `ldso_sym_lookup` (function, line 263) `int ldso_sym_lookup(const unsigned char *file, unsigned long long fsize,
        unsigned long lo...`
  - `ldso_rela_count` (function, line 296) `int ldso_rela_count(const LdsoDynInfo *info, unsigned *nrela)`
  - `ldso_read_rela` (function, line 309) `int ldso_read_rela(const unsigned char *file, unsigned long long fsize,
        unsigned long lon...`
  - `ldso_basename` (function, line 331) `void ldso_basename(char *out, const char *src)`
  - `LDSO_EHSIZE` (macro, line 13) `#define LDSO_EHSIZE`
  - `LDSO_PHENTSZ` (macro, line 14) `#define LDSO_PHENTSZ`
  - `LDSO_DYN_ENT` (macro, line 15) `#define LDSO_DYN_ENT`
  - `LDSO_HASH_HDR` (macro, line 16) `#define LDSO_HASH_HDR`
- Depends on: `headers/ldso.h`
- Imported by: `tests/test_ldso.c`

## kernel/loader.c
- Doc: ldso_read_file: Read a whole library file by DT_NEEDED name: exact path first, then the...
- Layer: utility
- Language: c
- Symbols:
  - `exec_range` (struct, line 106)
  - `Elf64_Shdr` (struct, line 23)
  - `Elf64_Sym` (struct, line 36)
  - `Elf64_Rela` (struct, line 45)
  - `Elf64_Phdr` (struct, line 51)
  - `LdsoLibEnt` (struct, line 390)
  - `elf_name_copy` (function, line 116) `static void elf_name_copy(char *out, unsigned out_cap, const char *tab,
                         ...`
  - `elf_load_fail` (function, line 130) `static void elf_load_fail(void *base, void **sec_addrs, const char *why)`
  - `elf_load` (function, line 138) `void *elf_load(void *data, unsigned size, void **base_out)`
  - `ldso_pseudo_stat` (function, line 404) `int ldso_pseudo_stat(int ino, unsigned long *size_out)`
  - `ldso_pseudo_read` (function, line 418) `int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len)`
  - `ldso_read_file` (function, line 443) `static int ldso_read_file(const char *name, unsigned char **out,
        unsigned *size_out)`
  - `ldso_ensure_slot` (function, line 485) `static int ldso_ensure_slot(const char *needed, int *slot_out)`
  - `consistent` (function, line 581) `* consistent (the next exec forgets them, a dying window frees them),
 * and only reports. */
sta...`
  - `ldso_bind_into` (function, line 796) `int ldso_bind_into(void *data, unsigned size, unsigned long base,
        unsigned long cr3, vma_...`
  - `apply_exec_relocs` (function, line 986) `static void apply_exec_relocs(void *data, unsigned size, unsigned long base,
                    ...`
  - `elf_note_pad` (function, line 1074) `static unsigned long elf_note_pad(unsigned long n)`
  - `elf_sign_note_span` (function, line 1085) `static int elf_sign_note_span(const unsigned char *img, unsigned long off,
                      ...`
  - `elf_sign_note_find` (function, line 1110) `static int elf_sign_note_find(const unsigned char *img, unsigned size,
                          ...`
  - `elf_sign_section_find` (function, line 1134) `static int elf_sign_section_find(const unsigned char *img, unsigned size,
                       ...`
  - `elf_sign_u64` (function, line 1174) `static void elf_sign_u64(ed_sha *c, unsigned long v)`
  - `elf_sign_u32` (function, line 1183) `static void elf_sign_u32(ed_sha *c, unsigned v)`
  - `load_exec_elf` (function, line 1264) `void *load_exec_elf(void *data, unsigned size)`
  - `base_out` (function, line 1397) `* the link base via base_out (0 when the caller runs static images
 * only: the dynamic binder ne...`
  - `elf_wants_process` (function, line 1434) `int elf_wants_process(const void *data, unsigned size)`
  - `elf_static_end` (function, line 1460) `unsigned long elf_static_end(const void *data)`
  - `exec_initial_brk` (function, line 1476) `unsigned long exec_initial_brk(unsigned long end)`
  - `load_exec_elf_into` (function, line 1485) `void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3,
                         u...`
  - `inodes` (function, line 383) `* Pseudo inodes (LDSO_INO_BASE + slot) keep registry pages apart from * MiniFS inodes in the shared cache. No unload...`
  - `images` (function, line 792) `* Static images (no dynamic section, or none needed) return 0 at * once, so the legacy paths never observe a...`
  - `process` (function, line 1290) `* atomic section: a 100 Hz tick between two segments would switch * CR3 into another process (copies landing in its...`
  - `ELF64_R_SYM` (macro, line 62) `#define ELF64_R_SYM(i)`
  - `ELF64_R_TYPE` (macro, line 63) `#define ELF64_R_TYPE(i)`
  - `SHN_UNDEF` (macro, line 64) `#define SHN_UNDEF`
  - `ETREL_IMAGE_MAX` (macro, line 71) `#define ETREL_IMAGE_MAX`
  - `SHT_SYMTAB` (macro, line 73) `#define SHT_SYMTAB`
  - `SHT_STRTAB` (macro, line 74) `#define SHT_STRTAB`
  - `SHT_RELA` (macro, line 75) `#define SHT_RELA`
  - `SHT_PROGBITS` (macro, line 76) `#define SHT_PROGBITS`
  - `SHT_NOBITS` (macro, line 77) `#define SHT_NOBITS`
  - `SHF_ALLOC` (macro, line 78) `#define SHF_ALLOC`
  - `SHF_EXECINSTR` (macro, line 79) `#define SHF_EXECINSTR`
  - `EM_X86_64` (macro, line 81) `#define EM_X86_64`
  - `PT_LOAD` (macro, line 82) `#define PT_LOAD`
  - `PT_DYNAMIC` (macro, line 83) `#define PT_DYNAMIC`
  - `PT_INTERP` (macro, line 84) `#define PT_INTERP`
  - `PT_NOTE` (macro, line 85) `#define PT_NOTE`
  - `ELF_NOTE_HDR` (macro, line 89) `#define ELF_NOTE_HDR`
  - `ELF_NOTE_ALIGN` (macro, line 90) `#define ELF_NOTE_ALIGN`
  - `R_X86_64_64` (macro, line 92) `#define R_X86_64_64`
  - `R_X86_64_PC32` (macro, line 93) `#define R_X86_64_PC32`
  - `R_X86_64_PLT32` (macro, line 94) `#define R_X86_64_PLT32`
  - `R_X86_64_GLOB_DAT` (macro, line 95) `#define R_X86_64_GLOB_DAT`
  - `R_X86_64_JUMP_SLOT` (macro, line 96) `#define R_X86_64_JUMP_SLOT`
  - `R_X86_64_RELATIVE` (macro, line 97) `#define R_X86_64_RELATIVE`
  - `R_X86_64_32` (macro, line 98) `#define R_X86_64_32`
  - `R_X86_64_32S` (macro, line 99) `#define R_X86_64_32S`
  - `R_X86_64_IRELATIVE` (macro, line 100) `#define R_X86_64_IRELATIVE`
  - `PF_X` (macro, line 102) `#define PF_X`
  - `ELF_MAX_SEGMENTS` (macro, line 103) `#define ELF_MAX_SEGMENTS`
  - `ELF_NAME_MAX` (macro, line 104) `#define ELF_NAME_MAX`
  - `SHT_NOTE` (macro, line 1069) `#define SHT_NOTE`
  - `SIGN_NOTE_NAME` (macro, line 1071) `#define SIGN_NOTE_NAME`
- Depends on: `headers/ldso.h`, `headers/minifs.h`, `headers/pcache.h`, `headers/sched.h`, `headers/sign.h`, `headers/vga_fb.h`

## kernel/lz4_kernel.c
- Layer: utility
- Language: c
- Symbols:
  - `LZ4_read32` (function, line 7) `static inline unsigned int LZ4_read32(const unsigned char *p)`
  - `LZ4_read16` (function, line 14) `static inline unsigned int LZ4_read16(const unsigned char *p)`
  - `LZ4_write16` (function, line 21) `static inline void LZ4_write16(unsigned char *dst, unsigned short v)`
  - `LZ4_hash` (function, line 26) `static unsigned int LZ4_hash(const unsigned char *p)`
  - `LZ4_compressBound` (function, line 33) `int LZ4_compressBound(int inputSize)`
  - `LZ4_compress_default` (function, line 40) `int LZ4_compress_default(const char *src, char *dst, int srcSize, int dstCapacity)`
  - `LZ4_decompress_safe` (function, line 176) `int LZ4_decompress_safe(const char *src, char *dst, int compressedSize, int dstCapacity)`
  - `slots` (function, line 43) `* runs from file writes on 16 KB proc slots (stack discipline, * CLAUDE.md). OOM returns 0 and the caller stores...`
  - `HASH_BITS` (macro, line 4) `#define HASH_BITS`
  - `HASH_SIZE` (macro, line 5) `#define HASH_SIZE`
- Depends on: `headers/lz4_kernel.h`

## kernel/minifetch.c
- Doc: Docstring: kernel/minifetch.c -- neofetch-style system screen.
- Layer: utility
- Language: c
- Symbols:
  - `minifetch_cfg` (struct, line 21)
  - `minifetch_row` (function, line 57) `static void minifetch_row(const unsigned char *img, int w, int h, int row,
                      ...`
  - `minifetch_logo` (function, line 81) `static void minifetch_logo(char rows[16][33])`
  - `minifetch_specs` (function, line 101) `static int minifetch_specs(char lines[20][96])`
  - `shell_cmd_minifetch` (function, line 156) `void shell_cmd_minifetch(void)`
  - `frame` (function, line 159) `* frame (stack discipline, CLAUDE.md). Fail-closed on OOM. */ char (*specs)[96] = (char (*)[96])kmalloc(20 * 96);`
- Depends on: `headers/minifetch.h`, `headers/minifs.h`, `headers/net.h`, `headers/rtc.h`, `headers/sched.h`, `headers/vga_fb.h`

## kernel/mm.c
- Doc: kallocator_init: Build the heap over [HEAP_BASE, HEAP_BASE + kheap_size): the layout maximum...
- Layer: utility
- Language: c
- Symbols:
  - `guard_head_t` (struct, line 66)
  - `kallocator_init` (function, line 19) `void kallocator_init(void)`
  - `kmalloc_report_failure` (function, line 40) `static void kmalloc_report_failure(unsigned long size)`
  - `guard_report` (function, line 81) `static void guard_report(const char *what, unsigned long at, unsigned long base, unsigned long si...`
  - `guard_tail_write` (function, line 90) `static void guard_tail_write(unsigned long at)`
  - `guard_tail_ok` (function, line 95) `static int guard_tail_ok(unsigned long at)`
  - `kheap_guard_scan` (function, line 106) `void kheap_guard_scan(long call)`
  - `guard_live_add` (function, line 127) `static void guard_live_add(guard_head_t *h, unsigned long base)`
  - `guard_new` (function, line 145) `static void *guard_new(unsigned long size, int page, unsigned long owner)`
  - `guard_evict_locked` (function, line 169) `static unsigned long guard_evict_locked(void)`
  - `guard_drop` (function, line 184) `static void guard_drop(void *ptr, unsigned long freer)`
  - `kmalloc` (function, line 224) `void *kmalloc(unsigned long size)`
  - `kmalloc_page` (function, line 239) `void *kmalloc_page(void)`
  - `kfree` (function, line 248) `void kfree(void *ptr)`
  - `kcalloc` (function, line 268) `void *kcalloc(unsigned long nmemb, unsigned long size)`
  - `krealloc` (function, line 280) `void *krealloc(void *ptr, unsigned long size)`
  - `kmalloc_aligned` (function, line 304) `void *kmalloc_aligned(unsigned long size, unsigned long align)`
  - `kfree_aligned` (function, line 320) `void kfree_aligned(void *ptr)`
  - `KMALLOC_REPORT_EVERY` (macro, line 37) `#define KMALLOC_REPORT_EVERY`
  - `GUARD_HEAD` (macro, line 59) `#define GUARD_HEAD`
  - `GUARD_TAIL` (macro, line 60) `#define GUARD_TAIL`
  - `GUARD_FREED` (macro, line 61) `#define GUARD_FREED`
  - `GUARD_PAD` (macro, line 62) `#define GUARD_PAD`
  - `GUARD_SLOTS` (macro, line 63) `#define GUARD_SLOTS`
  - `GUARD_BYTES` (macro, line 64) `#define GUARD_BYTES`
  - `GUARD_LIVE` (macro, line 75) `#define GUARD_LIVE`
  - `CHUNK_SIZE` (macro, line 102) `#define CHUNK_SIZE(raw)`
  - `heap_new` (macro, line 215) `#define heap_new(size)`
  - `heap_new_page` (macro, line 216) `#define heap_new_page()`
  - `heap_drop` (macro, line 217) `#define heap_drop(ptr)`
  - `heap_new` (macro, line 219) `#define heap_new(size)`
  - `heap_new_page` (macro, line 220) `#define heap_new_page()`
  - `heap_drop` (macro, line 221) `#define heap_drop(ptr)`
- Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/sched.h`

## kernel/panic.c
- Doc: Docstring: kernel/panic.c -- Kernel panic screen.
- Layer: utility
- Language: c
- Symbols:
  - `panic_hex` (function, line 23) `static void panic_hex(unsigned long v, int digits)`
  - `panic_fb_puts` (function, line 30) `static void panic_fb_puts(const char *s)`
  - `panic_fb_hex` (function, line 61) `static void panic_fb_hex(unsigned long v, int digits)`
  - `panic_screen` (function, line 98) `void panic_screen(unsigned long vector, unsigned long err,
        unsigned long rip, unsigned lo...`
- Depends on: `headers/panic.h`, `headers/sched.h`, `headers/vga_fb.h`

## kernel/percpu_rq.c
- Doc: Docstring: kernel/percpu_rq.c -- Per-CPU runqueue hints and stealing.
- Layer: utility
- Language: c
- Symbols:
  - `rq_cpu_valid` (function, line 14) `static int rq_cpu_valid(int cpu)`
  - `rq_init` (function, line 19) `void rq_init(void)`
  - `rq_enqueue` (function, line 41) `void rq_enqueue(int cpu, int pid)`
  - `rq_pop_local` (function, line 61) `int rq_pop_local(int cpu)`
  - `rq_steal_once` (function, line 89) `int rq_steal_once(int self_cpu, int *from_cpu)`
  - `rq_empty` (function, line 115) `int rq_empty(int cpu)`
  - `rq_note_poll` (function, line 127) `void rq_note_poll(int cpu)`
  - `rq_should_rescan` (function, line 137) `int rq_should_rescan(int cpu)`
  - `rq_stats` (function, line 152) `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals,
              unsigned long *d...`
- Depends on: `headers/percpu_rq.h`

## kernel/perm.c
- Doc: Docstring: perm.c -- Unix permission decision shared by the VFS and the
- Layer: utility
- Language: c
- Symbols:
  - `in_list` (function, line 10) `static int in_list(uint32_t gid, const uint32_t *groups, uint32_t n)`
  - `perm_check_groups` (function, line 17) `int perm_check_groups(unsigned short mode, uint32_t file_uid,
                      uint32_t file...`
  - `perm_check` (function, line 33) `int perm_check(unsigned short mode, uint32_t file_uid, uint32_t file_gid,
               uint32_t...`
- Depends on: `headers/perm.h`

## kernel/pledge.c
- Doc: Docstring: pledge.c -- promises and unveiled paths (headers/pledge.h,
- Layer: utility
- Language: c
- Symbols:
  - `pledge_state_t` (struct, line 85)
  - `visible_pid` (function, line 98) `static int visible_pid(int pid)`
  - `pid_ok` (function, line 103) `static int pid_ok(int pid)`
  - `set_drop_locked` (function, line 108) `static unveil_set_t *set_drop_locked(unveil_set_t *set)`
  - `state_store` (function, line 113) `static void state_store(int pid, const pledge_state_t *from)`
  - `pledge_inherit` (function, line 129) `void pledge_inherit(int child, int parent)`
  - `pledge_release` (function, line 135) `void pledge_release(int pid)`
  - `pledge_exec` (function, line 139) `void pledge_exec(int pid)`
  - `call_find` (function, line 152) `static const pledge_call_t *call_find(long n)`
  - `terminal_change` (function, line 159) `static int terminal_change(unsigned long request)`
  - `open_needs` (function, line 166) `static unsigned open_needs(long flags)`
  - `call_lacks` (function, line 176) `static unsigned call_lacks(const pledge_call_t *c, unsigned have, long a1, long a2, long a3)`
  - `report` (function, line 196) `static void report(const pledge_call_t *c, long n, unsigned lacks)`
  - `pledge_check` (function, line 208) `int pledge_check(long n, long a1, long a2, long a3, long *ret)`
  - `bare` (function, line 228) `static const char *bare(const char *path)`
  - `below` (function, line 234) `static int below(const char *path, const char *prefix)`
  - `pledge_active` (function, line 243) `int pledge_active(void)`
  - `unveil_check` (function, line 250) `long unveil_check(const char *resolved, unsigned want)`
  - `promises_parse` (function, line 273) `static long promises_parse(long user, unsigned *out)`
  - `sys_pledge` (function, line 295) `long sys_pledge(long promises, long execpromises)`
  - `permissions_parse` (function, line 321) `static long permissions_parse(long user, unsigned *out)`
  - `set_edit` (function, line 338) `static long set_edit(unveil_set_t *set, const char *path, unsigned allow)`
  - `sys_unveil` (function, line 351) `long sys_unveil(long upath, long permissions)`
  - `P_STDIO` (macro, line 15) `#define P_STDIO`
  - `P_RPATH` (macro, line 16) `#define P_RPATH`
  - `P_WPATH` (macro, line 17) `#define P_WPATH`
  - `P_CPATH` (macro, line 18) `#define P_CPATH`
  - `P_FATTR` (macro, line 19) `#define P_FATTR`
  - `P_CHOWN` (macro, line 20) `#define P_CHOWN`
  - `P_INET` (macro, line 21) `#define P_INET`
  - `P_UNIX` (macro, line 22) `#define P_UNIX`
  - `P_DNS` (macro, line 23) `#define P_DNS`
  - `P_PROC` (macro, line 24) `#define P_PROC`
  - `P_EXEC` (macro, line 25) `#define P_EXEC`
  - `P_TTY` (macro, line 26) `#define P_TTY`
  - `P_ID` (macro, line 27) `#define P_ID`
  - `P_PROT_EXEC` (macro, line 28) `#define P_PROT_EXEC`
  - `P_VIDEO` (macro, line 29) `#define P_VIDEO`
  - `P_AUDIO` (macro, line 30) `#define P_AUDIO`
  - `P_UNVEIL` (macro, line 31) `#define P_UNVEIL`
  - `P_ERROR` (macro, line 32) `#define P_ERROR`
  - `PLEDGE_ALWAYS` (macro, line 33) `#define PLEDGE_ALWAYS`
  - `ERR_PERM` (macro, line 37) `#define ERR_PERM`
  - `ERR_NOENT` (macro, line 38) `#define ERR_NOENT`
  - `ERR_2BIG` (macro, line 39) `#define ERR_2BIG`
  - `ERR_NOMEM` (macro, line 40) `#define ERR_NOMEM`
  - `ERR_ACCES` (macro, line 41) `#define ERR_ACCES`
  - `ERR_INVAL` (macro, line 42) `#define ERR_INVAL`
  - `ERR_NAMETOOLONG` (macro, line 43) `#define ERR_NAMETOOLONG`
  - `ERR_NOSYS` (macro, line 44) `#define ERR_NOSYS`
  - `PLEDGE_KILL_EXIT` (macro, line 47) `#define PLEDGE_KILL_EXIT`
  - `OPEN_WRITE` (macro, line 49) `#define OPEN_WRITE`
  - `OPEN_CREATE` (macro, line 50) `#define OPEN_CREATE`
  - `PROTECT_EXEC` (macro, line 51) `#define PROTECT_EXEC`
  - `CLONE_THREAD_FLAG` (macro, line 52) `#define CLONE_THREAD_FLAG`
  - `DOMAIN_UNIX` (macro, line 53) `#define DOMAIN_UNIX`
  - `IOCTL_TCSETS` (macro, line 56) `#define IOCTL_TCSETS`
  - `IOCTL_TCSETSF` (macro, line 57) `#define IOCTL_TCSETSF`
  - `IOCTL_TIOCSPGRP` (macro, line 58) `#define IOCTL_TIOCSPGRP`
  - `IOCTL_TIOCSTI` (macro, line 59) `#define IOCTL_TIOCSTI`
  - `IOCTL_TIOCSWINSZ` (macro, line 60) `#define IOCTL_TIOCSWINSZ`
  - `IOCTL_TCSETS2` (macro, line 61) `#define IOCTL_TCSETS2`
  - `IOCTL_TCSETSF2` (macro, line 62) `#define IOCTL_TCSETSF2`
  - `PROMISE_WORDS` (macro, line 74) `#define PROMISE_WORDS`
- Depends on: `headers/pledge.h`, `headers/pledge_calls.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/syscalls_proc.h`

## kernel/printf.c
- Layer: utility
- Language: c
- Symbols:
  - `snctx` (struct, line 181)
  - `putc_buf` (function, line 7) `static void putc_buf(char c, void *ctx, int *written)`
  - `putc_file` (function, line 13) `static void putc_file(char c, void *ctx, int *written)`
  - `putc_str` (function, line 19) `static void putc_str(char c, void *ctx, int *written)`
  - `emit_num` (function, line 26) `static void emit_num(void (*emit)(char, void *, int *), void *ctx, int *written,
                ...`
  - `kformat` (function, line 44) `static void kformat(void (*emit)(char, void *, int *), void *ctx,
                    int *writte...`
  - `kfprintf` (function, line 161) `int kfprintf(KFILE *f, const char *fmt, ...)`
  - `ksprintf` (function, line 170) `int ksprintf(char *buf, const char *fmt, ...)`
  - `putc_snbuf` (function, line 182) `static void putc_snbuf(char c, void *ctx, int *written)`
  - `ksnprintf` (function, line 188) `int ksnprintf(char *buf, unsigned long size, const char *fmt, ...)`

## kernel/proc_sec.c
- Doc: Docstring: proc_sec.c -- per-process security state: the Linux seccomp
- Layer: utility
- Language: c
- Symbols:
  - `sec_filter` (struct, line 63)
  - `sec_args_t` (struct, line 80)
  - `ref` (type_alias, line 62) `typedef struct sec_filter { int ref;`
  - `pid_ok` (function, line 102) `static int pid_ok(int pid)`
  - `chain_put` (function, line 106) `static void chain_put(sec_filter_t *f)`
  - `args_replace` (function, line 116) `static void args_replace(int pid, sec_args_t *fresh)`
  - `args_share` (function, line 127) `static void args_share(int child, int parent)`
  - `proc_sec_set_args` (function, line 135) `void proc_sec_set_args(int pid, int argc, char *const *argv)`
  - `proc_sec_args` (function, line 157) `unsigned proc_sec_args(int pid, char *out, unsigned cap)`
  - `proc_sec_inherit` (function, line 170) `void proc_sec_inherit(int child, int parent)`
  - `proc_sec_release` (function, line 187) `void proc_sec_release(int pid)`
  - `proc_sec_exec` (function, line 204) `void proc_sec_exec(int pid)`
  - `proc_sec_set_exe` (function, line 210) `void proc_sec_set_exe(int pid, const char *resolved)`
  - `proc_sec_exe` (function, line 216) `const char *proc_sec_exe(int pid)`
  - `sec_bit` (function, line 221) `static int sec_bit(int n, int *word, unsigned long long *bit)`
  - `seccomp_deny_one` (function, line 228) `int seccomp_deny_one(int pid, int n)`
  - `seccomp_allow_one` (function, line 237) `int seccomp_allow_one(int pid, int n)`
  - `seccomp_deny_all` (function, line 246) `int seccomp_deny_all(int pid)`
  - `seccomp_denied` (function, line 252) `int seccomp_denied(int pid, int n)`
  - `seccomp_mask_word` (function, line 260) `unsigned long seccomp_mask_word(int pid, int word)`
  - `sec_kill` (function, line 266) `static void sec_kill(long n, int whole_group)`
  - `proc_sec_filter` (function, line 272) `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret)`
  - `sec_install` (function, line 327) `static long sec_install(const sbpf_insn *prog, unsigned len, int strict)`
  - `sec_install_user` (function, line 360) `static long sec_install_user(long ufprog)`
  - `proc_sec_prctl` (function, line 371) `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5)`
  - `proc_sec_seccomp` (function, line 426) `long proc_sec_seccomp(long op, long flags, long uargs)`
  - `LINUX_PR_GET_DUMPABLE` (macro, line 19) `#define LINUX_PR_GET_DUMPABLE`
  - `LINUX_PR_SET_DUMPABLE` (macro, line 20) `#define LINUX_PR_SET_DUMPABLE`
  - `LINUX_PR_SET_NAME` (macro, line 21) `#define LINUX_PR_SET_NAME`
  - `LINUX_PR_GET_NAME` (macro, line 22) `#define LINUX_PR_GET_NAME`
  - `LINUX_PR_GET_SECCOMP` (macro, line 23) `#define LINUX_PR_GET_SECCOMP`
  - `LINUX_PR_SET_SECCOMP` (macro, line 24) `#define LINUX_PR_SET_SECCOMP`
  - `LINUX_PR_SET_NO_NEW_PRIVS` (macro, line 25) `#define LINUX_PR_SET_NO_NEW_PRIVS`
  - `LINUX_PR_GET_NO_NEW_PRIVS` (macro, line 26) `#define LINUX_PR_GET_NO_NEW_PRIVS`
  - `LINUX_SECCOMP_MODE_DISABLED` (macro, line 27) `#define LINUX_SECCOMP_MODE_DISABLED`
  - `LINUX_SECCOMP_MODE_STRICT` (macro, line 28) `#define LINUX_SECCOMP_MODE_STRICT`
  - `LINUX_SECCOMP_MODE_FILTER` (macro, line 29) `#define LINUX_SECCOMP_MODE_FILTER`
  - `LINUX_SECCOMP_SET_MODE_STRICT` (macro, line 30) `#define LINUX_SECCOMP_SET_MODE_STRICT`
  - `LINUX_SECCOMP_SET_MODE_FILTER` (macro, line 31) `#define LINUX_SECCOMP_SET_MODE_FILTER`
  - `LINUX_SECCOMP_GET_ACTION_AVAIL` (macro, line 32) `#define LINUX_SECCOMP_GET_ACTION_AVAIL`
  - `SEC_AUDIT_ARCH` (macro, line 36) `#define SEC_AUDIT_ARCH`
  - `SEC_AUDIT_ARCH` (macro, line 38) `#define SEC_AUDIT_ARCH`
  - `LINUX_NR_READ` (macro, line 40) `#define LINUX_NR_READ`
  - `LINUX_NR_WRITE` (macro, line 41) `#define LINUX_NR_WRITE`
  - `LINUX_NR_RT_SIGRETURN` (macro, line 42) `#define LINUX_NR_RT_SIGRETURN`
  - `LINUX_NR_EXIT` (macro, line 43) `#define LINUX_NR_EXIT`
  - `SEC_AUDIT_ARCH` (macro, line 45) `#define SEC_AUDIT_ARCH`
  - `LINUX_NR_READ` (macro, line 46) `#define LINUX_NR_READ`
  - `LINUX_NR_WRITE` (macro, line 47) `#define LINUX_NR_WRITE`
  - `LINUX_NR_RT_SIGRETURN` (macro, line 48) `#define LINUX_NR_RT_SIGRETURN`
  - `LINUX_NR_EXIT` (macro, line 49) `#define LINUX_NR_EXIT`
  - `LINUX_ERRNO_MAX` (macro, line 51) `#define LINUX_ERRNO_MAX`
  - `LINUX_TASK_COMM_LEN` (macro, line 52) `#define LINUX_TASK_COMM_LEN`
  - `SOCK_FPROG_SIZE` (macro, line 54) `#define SOCK_FPROG_SIZE`
  - `SOCK_FPROG_FILTER_OFF` (macro, line 55) `#define SOCK_FPROG_FILTER_OFF`
  - `ERR_ENOMEM` (macro, line 57) `#define ERR_ENOMEM`
  - `ERR_EACCES` (macro, line 58) `#define ERR_EACCES`
  - `ERR_EINVAL` (macro, line 59) `#define ERR_EINVAL`
  - `ERR_ENOSYS` (macro, line 60) `#define ERR_ENOSYS`
  - `ERR_EOPNOTSUPP` (macro, line 61) `#define ERR_EOPNOTSUPP`
  - `SEC_STRICT_LEN` (macro, line 100) `#define SEC_STRICT_LEN`
- Depends on: `headers/pledge.h`, `headers/proc_sec.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/seccomp_bpf.h`, `headers/syscalls_proc.h`

## kernel/pty.c
- Doc: Docstring: kernel/pty.c -- pseudo-terminal pairs (/dev/ptmx, /dev/pts/N).
- Layer: utility
- Language: c
- Symbols:
  - `pty_pair` (struct, line 21)
  - `in_use` (type_alias, line 21) `typedef struct pty_pair { int in_use;`
  - `pty_pair_of` (function, line 39) `static pty_pair_t *pty_pair_of(const struct kfile *f)`
  - `pointer` (function, line 52) `* context pointer (the console installs its own single sink the same way). */
static void pty_put...`
  - `pty_putc0` (function, line 58) `static void pty_putc0(int c)`
  - `pty_putc1` (function, line 59) `static void pty_putc1(int c)`
  - `pty_putc2` (function, line 60) `static void pty_putc2(int c)`
  - `pty_putc3` (function, line 61) `static void pty_putc3(int c)`
  - `pty_sig_pgrp` (function, line 68) `static void pty_sig_pgrp(int pgid, int sig)`
  - `pty_init` (function, line 74) `void pty_init(void)`
  - `pty_kfile` (function, line 87) `static KFILE *pty_kfile(pty_pair_t *p, int master)`
  - `pty_slave_index` (function, line 104) `static int pty_slave_index(const char *path)`
  - `pty_kfopen` (function, line 114) `int pty_kfopen(const char *path, struct kfile **out)`
  - `pty_is_pty` (function, line 170) `int pty_is_pty(const struct kfile *f)`
  - `pty_is_master` (function, line 175) `int pty_is_master(const struct kfile *f)`
  - `pty_read` (function, line 180) `unsigned long pty_read(struct kfile *f, void *buf, unsigned long n)`
  - `pty_write` (function, line 230) `unsigned long pty_write(struct kfile *f, const void *buf, unsigned long n)`
  - `pty_poll` (function, line 275) `int pty_poll(struct kfile *f)`
  - `pty_readable` (function, line 298) `int pty_readable(const struct kfile *f)`
  - `pty_at_eof` (function, line 310) `int pty_at_eof(const struct kfile *f)`
  - `pty_release` (function, line 409) `void pty_release(struct kfile *f)`
  - `PTY_TCGETS` (macro, line 329) `#define PTY_TCGETS`
  - `PTY_TCSETS` (macro, line 330) `#define PTY_TCSETS`
  - `PTY_TCSETSW` (macro, line 331) `#define PTY_TCSETSW`
  - `PTY_TCSETSF` (macro, line 332) `#define PTY_TCSETSF`
  - `PTY_TCGETS2` (macro, line 333) `#define PTY_TCGETS2`
  - `PTY_TCSETS2` (macro, line 334) `#define PTY_TCSETS2`
  - `PTY_TCSETSW2` (macro, line 335) `#define PTY_TCSETSW2`
  - `PTY_TCSETSF2` (macro, line 336) `#define PTY_TCSETSF2`
  - `PTY_TERMIOS2_LEN` (macro, line 337) `#define PTY_TERMIOS2_LEN`
- Depends on: `headers/pipe.h`, `headers/pty.h`, `headers/sched.h`, `headers/tty.h`

## kernel/rcu.c
- Doc: Docstring: kernel/rcu.c -- Epoch grace periods over scheduler ticks.
- Layer: utility
- Language: c
- Symbols:
  - `rcu_slot_t` (struct, line 22)
  - `rcu_state_t` (struct, line 28)
  - `rcu_me` (function, line 13) `static cpu_t *rcu_me(void)`
  - `rcu_me` (function, line 17) `static cpu_t *rcu_me(void)`
  - `rcu_cpu_valid` (function, line 40) `static int rcu_cpu_valid(int cpu)`
  - `rcu_init` (function, line 45) `void rcu_init(void)`
  - `rcu_read_lock` (function, line 63) `void rcu_read_lock(void)`
  - `rcu_read_unlock` (function, line 75) `void rcu_read_unlock(void)`
  - `rcu_deref` (function, line 88) `void *rcu_deref(void *volatile *pp)`
  - `rcu_publish` (function, line 94) `void rcu_publish(void *volatile *pp, void *v)`
  - `rcu_note_tick` (function, line 126) `void rcu_note_tick(int cpu)`
  - `rcu_note_idle` (function, line 137) `void rcu_note_idle(int cpu)`
  - `rcu_poll` (function, line 152) `void rcu_poll(void)`
  - `expires` (function, line 193) `* expires (ticks stalled, never a hang). No completion assert is
 * possible here by design: a re...`
- Depends on: `headers/rcu.h`

## kernel/redirect.c
- Layer: utility
- Language: c
- Symbols:
  - `shell_report_exit` (function, line 11) `void shell_report_exit(int code)`
  - `shell_report_crash` (function, line 20) `void shell_report_crash(const char *name)`
  - `shell_report` (function, line 27) `void shell_report(const char *what, const char *detail)`
  - `shell_take_redirect` (function, line 35) `int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode)`
  - `SHELL_CODE_MEMORY_FAULT` (macro, line 18) `#define SHELL_CODE_MEMORY_FAULT`


Next: [KB_kernel_p3.md](KB_kernel_p3.md)

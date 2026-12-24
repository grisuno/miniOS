# Subsystem: kernel (page 2 of 5)
Previous: [KB_kernel.md](KB_kernel.md)

## kernel/loader.c
- Doc: ldso_read_file: Read a whole library file by DT_NEEDED name: exact path first, then the...
- Layer: utility
- Language: c
- Symbols:
  - `exec_range` (struct, line 104)
  - `Elf64_Shdr` (struct, line 23)
  - `Elf64_Sym` (struct, line 36)
  - `Elf64_Rela` (struct, line 45)
  - `Elf64_Phdr` (struct, line 51)
  - `LdsoLibEnt` (struct, line 388)
  - `elf_name_copy` (function, line 114) `static void elf_name_copy(char *out, unsigned out_cap, const char *tab,
                         ...`
  - `elf_load_fail` (function, line 128) `static void elf_load_fail(void *base, void **sec_addrs, const char *why)`
  - `elf_load` (function, line 136) `void *elf_load(void *data, unsigned size, void **base_out)`
  - `ldso_pseudo_stat` (function, line 402) `int ldso_pseudo_stat(int ino, unsigned long *size_out)`
  - `ldso_pseudo_read` (function, line 416) `int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len)`
  - `ldso_read_file` (function, line 441) `static int ldso_read_file(const char *name, unsigned char **out,
        unsigned *size_out)`
  - `ldso_ensure_slot` (function, line 483) `static int ldso_ensure_slot(const char *needed, int *slot_out)`
  - `consistent` (function, line 579) `* consistent (the next exec forgets them, a dying window frees them),
 * and only reports. */
sta...`
  - `ldso_bind_into` (function, line 794) `int ldso_bind_into(void *data, unsigned size, unsigned long base,
        unsigned long cr3, vma_...`
  - `apply_exec_relocs` (function, line 984) `static void apply_exec_relocs(void *data, unsigned size, unsigned long base,
                    ...`
  - `elf_note_pad` (function, line 1072) `static unsigned long elf_note_pad(unsigned long n)`
  - `elf_sign_note_span` (function, line 1083) `static int elf_sign_note_span(const unsigned char *img, unsigned long off,
                      ...`
  - `elf_sign_note_find` (function, line 1108) `static int elf_sign_note_find(const unsigned char *img, unsigned size,
                          ...`
  - `elf_sign_section_find` (function, line 1132) `static int elf_sign_section_find(const unsigned char *img, unsigned size,
                       ...`
  - `elf_sign_u64` (function, line 1172) `static void elf_sign_u64(ed_sha *c, unsigned long v)`
  - `elf_sign_u32` (function, line 1181) `static void elf_sign_u32(ed_sha *c, unsigned v)`
  - `load_exec_elf` (function, line 1262) `void *load_exec_elf(void *data, unsigned size)`
  - `base_out` (function, line 1395) `* the link base via base_out (0 when the caller runs static images
 * only: the dynamic binder ne...`
  - `elf_wants_process` (function, line 1432) `int elf_wants_process(const void *data, unsigned size)`
  - `load_exec_elf_into` (function, line 1456) `void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3,
                         u...`
  - `inodes` (function, line 381) `* Pseudo inodes (LDSO_INO_BASE + slot) keep registry pages apart from * MiniFS inodes in the shared cache. No unload...`
  - `images` (function, line 790) `* Static images (no dynamic section, or none needed) return 0 at * once, so the legacy paths never observe a...`
  - `process` (function, line 1288) `* atomic section: a 100 Hz tick between two segments would switch * CR3 into another process (copies landing in its...`
  - `time` (function, line 1520) `* time (with the failing offset);`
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
  - `PT_NOTE` (macro, line 83) `#define PT_NOTE`
  - `ELF_NOTE_HDR` (macro, line 87) `#define ELF_NOTE_HDR`
  - `ELF_NOTE_ALIGN` (macro, line 88) `#define ELF_NOTE_ALIGN`
  - `R_X86_64_64` (macro, line 90) `#define R_X86_64_64`
  - `R_X86_64_PC32` (macro, line 91) `#define R_X86_64_PC32`
  - `R_X86_64_PLT32` (macro, line 92) `#define R_X86_64_PLT32`
  - `R_X86_64_GLOB_DAT` (macro, line 93) `#define R_X86_64_GLOB_DAT`
  - `R_X86_64_JUMP_SLOT` (macro, line 94) `#define R_X86_64_JUMP_SLOT`
  - `R_X86_64_RELATIVE` (macro, line 95) `#define R_X86_64_RELATIVE`
  - `R_X86_64_32` (macro, line 96) `#define R_X86_64_32`
  - `R_X86_64_32S` (macro, line 97) `#define R_X86_64_32S`
  - `R_X86_64_IRELATIVE` (macro, line 98) `#define R_X86_64_IRELATIVE`
  - `PF_X` (macro, line 100) `#define PF_X`
  - `ELF_MAX_SEGMENTS` (macro, line 101) `#define ELF_MAX_SEGMENTS`
  - `ELF_NAME_MAX` (macro, line 102) `#define ELF_NAME_MAX`
  - `SHT_NOTE` (macro, line 1067) `#define SHT_NOTE`
  - `SIGN_NOTE_NAME` (macro, line 1069) `#define SIGN_NOTE_NAME`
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
  - `kallocator_init` (function, line 19) `void kallocator_init(void)`
  - `kmalloc_report_failure` (function, line 40) `static void kmalloc_report_failure(unsigned long size)`
  - `kmalloc` (function, line 53) `void *kmalloc(unsigned long size)`
  - `kmalloc_page` (function, line 68) `void *kmalloc_page(void)`
  - `kfree` (function, line 77) `void kfree(void *ptr)`
  - `kcalloc` (function, line 97) `void *kcalloc(unsigned long nmemb, unsigned long size)`
  - `krealloc` (function, line 101) `void *krealloc(void *ptr, unsigned long size)`
  - `kmalloc_aligned` (function, line 113) `void *kmalloc_aligned(unsigned long size, unsigned long align)`
  - `kfree_aligned` (function, line 129) `void kfree_aligned(void *ptr)`
  - `KMALLOC_REPORT_EVERY` (macro, line 37) `#define KMALLOC_REPORT_EVERY`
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
  - `sec_filter` (struct, line 58)
  - `ref` (type_alias, line 57) `typedef struct sec_filter { int ref;`
  - `pid_ok` (function, line 84) `static int pid_ok(int pid)`
  - `chain_put` (function, line 88) `static void chain_put(sec_filter_t *f)`
  - `proc_sec_inherit` (function, line 97) `void proc_sec_inherit(int child, int parent)`
  - `proc_sec_release` (function, line 111) `void proc_sec_release(int pid)`
  - `proc_sec_exec` (function, line 125) `void proc_sec_exec(int pid)`
  - `proc_sec_set_exe` (function, line 129) `void proc_sec_set_exe(int pid, const char *resolved)`
  - `proc_sec_exe` (function, line 135) `const char *proc_sec_exe(int pid)`
  - `sec_kill` (function, line 140) `static void sec_kill(long n, int whole_group)`
  - `proc_sec_filter` (function, line 146) `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret)`
  - `sec_install` (function, line 201) `static long sec_install(const sbpf_insn *prog, unsigned len, int strict)`
  - `sec_install_user` (function, line 234) `static long sec_install_user(long ufprog)`
  - `proc_sec_prctl` (function, line 245) `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5)`
  - `proc_sec_seccomp` (function, line 300) `long proc_sec_seccomp(long op, long flags, long uargs)`
  - `LINUX_PR_GET_DUMPABLE` (macro, line 18) `#define LINUX_PR_GET_DUMPABLE`
  - `LINUX_PR_SET_DUMPABLE` (macro, line 19) `#define LINUX_PR_SET_DUMPABLE`
  - `LINUX_PR_SET_NAME` (macro, line 20) `#define LINUX_PR_SET_NAME`
  - `LINUX_PR_GET_NAME` (macro, line 21) `#define LINUX_PR_GET_NAME`
  - `LINUX_PR_GET_SECCOMP` (macro, line 22) `#define LINUX_PR_GET_SECCOMP`
  - `LINUX_PR_SET_SECCOMP` (macro, line 23) `#define LINUX_PR_SET_SECCOMP`
  - `LINUX_PR_SET_NO_NEW_PRIVS` (macro, line 24) `#define LINUX_PR_SET_NO_NEW_PRIVS`
  - `LINUX_PR_GET_NO_NEW_PRIVS` (macro, line 25) `#define LINUX_PR_GET_NO_NEW_PRIVS`
  - `LINUX_SECCOMP_MODE_DISABLED` (macro, line 26) `#define LINUX_SECCOMP_MODE_DISABLED`
  - `LINUX_SECCOMP_MODE_STRICT` (macro, line 27) `#define LINUX_SECCOMP_MODE_STRICT`
  - `LINUX_SECCOMP_MODE_FILTER` (macro, line 28) `#define LINUX_SECCOMP_MODE_FILTER`
  - `LINUX_SECCOMP_SET_MODE_STRICT` (macro, line 29) `#define LINUX_SECCOMP_SET_MODE_STRICT`
  - `LINUX_SECCOMP_SET_MODE_FILTER` (macro, line 30) `#define LINUX_SECCOMP_SET_MODE_FILTER`
  - `LINUX_SECCOMP_GET_ACTION_AVAIL` (macro, line 31) `#define LINUX_SECCOMP_GET_ACTION_AVAIL`
  - `SEC_AUDIT_ARCH` (macro, line 34) `#define SEC_AUDIT_ARCH`
  - `LINUX_NR_READ` (macro, line 35) `#define LINUX_NR_READ`
  - `LINUX_NR_WRITE` (macro, line 36) `#define LINUX_NR_WRITE`
  - `LINUX_NR_RT_SIGRETURN` (macro, line 37) `#define LINUX_NR_RT_SIGRETURN`
  - `LINUX_NR_EXIT` (macro, line 38) `#define LINUX_NR_EXIT`
  - `SEC_AUDIT_ARCH` (macro, line 40) `#define SEC_AUDIT_ARCH`
  - `LINUX_NR_READ` (macro, line 41) `#define LINUX_NR_READ`
  - `LINUX_NR_WRITE` (macro, line 42) `#define LINUX_NR_WRITE`
  - `LINUX_NR_RT_SIGRETURN` (macro, line 43) `#define LINUX_NR_RT_SIGRETURN`
  - `LINUX_NR_EXIT` (macro, line 44) `#define LINUX_NR_EXIT`
  - `LINUX_ERRNO_MAX` (macro, line 46) `#define LINUX_ERRNO_MAX`
  - `LINUX_TASK_COMM_LEN` (macro, line 47) `#define LINUX_TASK_COMM_LEN`
  - `SOCK_FPROG_SIZE` (macro, line 49) `#define SOCK_FPROG_SIZE`
  - `SOCK_FPROG_FILTER_OFF` (macro, line 50) `#define SOCK_FPROG_FILTER_OFF`
  - `ERR_ENOMEM` (macro, line 52) `#define ERR_ENOMEM`
  - `ERR_EACCES` (macro, line 53) `#define ERR_EACCES`
  - `ERR_EINVAL` (macro, line 54) `#define ERR_EINVAL`
  - `ERR_ENOSYS` (macro, line 55) `#define ERR_ENOSYS`
  - `ERR_EOPNOTSUPP` (macro, line 56) `#define ERR_EOPNOTSUPP`
  - `SEC_STRICT_LEN` (macro, line 82) `#define SEC_STRICT_LEN`
- Depends on: `headers/proc_sec.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/seccomp_bpf.h`, `headers/syscalls_proc.h`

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

## kernel/sched.c
- Doc: trap_frame_t: 1 when cpu's idle context runs on the kernel tables (the `smp` builtin * reports...
- Layer: utility
- Language: c
- Symbols:
  - `stop_row` (struct, line 579)
  - `trap_frame_t` (struct, line 743)
  - `res0` (type_alias, line 124) `typedef struct __attribute__((packed)) { uint32_t res0;`
  - `off_lo` (type_alias, line 158) `typedef struct __attribute__((packed)) { uint16_t off_lo;`
  - `sched_tick_audio` (function, line 28) `static void sched_tick_audio(void *ctx)`
  - `sched_tick_desktop` (function, line 34) `static void sched_tick_desktop(void *ctx)`
  - `sched_tick_usb` (function, line 45) `static void sched_tick_usb(void *ctx)`
  - `proc_inherit_ids` (function, line 78) `static void proc_inherit_ids(proc_t *child, const proc_t *parent)`
  - `read_cr3` (function, line 89) `static inline unsigned long read_cr3(void)`
  - `__attribute__` (function, line 124) `typedef struct __attribute__((packed))`
  - `__attribute__` (function, line 158) `typedef struct __attribute__((packed))`
  - `kstack_paint` (function, line 186) `static void kstack_paint(uint64_t top, unsigned long size)`
  - `kstack_usage` (function, line 195) `static int kstack_usage(uint64_t top, unsigned long size,
                        unsigned long *...`
  - `kstack_is_slot_end` (function, line 214) `static int kstack_is_slot_end(uint64_t v)`
  - `kstack_of` (function, line 224) `static uint64_t kstack_of(int j)`
  - `kstack_owner` (function, line 231) `static int kstack_owner(uint64_t top)`
  - `kstack_scan_serial` (function, line 246) `static void kstack_scan_serial(void)`
  - `alloc_kstack` (function, line 277) `static uint64_t alloc_kstack(void)`
  - `live` (function, line 301) `* every reap leaked its own stack and released a neighbour that could
 * still be live (two procs...`
  - `MXCSR` (function, line 321) `* A fresh image is explicit zeros plus the default MXCSR (0x1F80, all
 * exceptions masked): fxsa...`
  - `fpu_restore_from` (function, line 329) `static inline void fpu_restore_from(void *area)`
  - `fpu_alloc_clean` (function, line 333) `static void *fpu_alloc_clean(void)`
  - `fpu_free_proc` (function, line 351) `static void fpu_free_proc(proc_t *p)`
  - `vma_ctx_alloc` (function, line 357) `vma_ctx_t *vma_ctx_alloc(void)`
  - `vma_ctx_free` (function, line 367) `void vma_ctx_free(vma_ctx_t *c)`
  - `copy` (function, line 377) `* copy (fail closed, fork refuses) instead of forging pointers. */
/* Name the link a fork could ...`
  - `vma_ctx_copy` (function, line 386) `static vma_ctx_t *vma_ctx_copy(vma_ctx_t *src)`
  - `vma_owned` (function, line 461) `static int vma_owned(proc_t *p)`
  - `vma_save_proc` (function, line 469) `static void vma_save_proc(proc_t *p)`
  - `vma_load_proc` (function, line 473) `static void vma_load_proc(proc_t *p)`
  - `mm_owner` (function, line 487) `static proc_t *mm_owner(proc_t *p)`
  - `mm_view_enter` (function, line 509) `static void mm_view_enter(proc_t *nxt)`
  - `mm_view_claim_current` (function, line 528) `void mm_view_claim_current(void)`
  - `kstack_report` (function, line 535) `void kstack_report(void)`
  - `schedtop_report` (function, line 578) `void schedtop_report(void)`
  - `irqstat_report` (function, line 646) `void irqstat_report(void)`
  - `stub` (function, line 664) `* gdb stub (`make gdb`, then `target remote :1234` from the host). These
 * helpers are the seria...`
  - `gdb_dump_report` (function, line 711) `void gdb_dump_report(unsigned long addr, unsigned long len)`
  - `sched_idle_on_kernel_cr3` (function, line 737) `int sched_idle_on_kernel_cr3(int cpu)`
  - `idt_set` (function, line 759) `static void idt_set(int vec, void (*h)(void))`
  - `idt_init` (function, line 770) `static void idt_init(void)`
  - `pic_init` (function, line 786) `static void pic_init(void)`
  - `pit_init` (function, line 821) `static void pit_init(void)`
  - `pic_eoi` (function, line 828) `static void pic_eoi(int irq)`
  - `tss_write_desc` (function, line 835) `static void tss_write_desc(int cpu)`
  - `tss_init` (function, line 852) `static void tss_init(void)`
  - `tss_init_ap` (function, line 884) `void tss_init_ap(int cpu)`
  - `context` (function, line 902) `* context (anything entered via k_exec_user) is inside a syscall
 * (entry swapped 0 in), and a c...`
  - `point` (function, line 915) `* return address as the resume point ("continue the ISR"), which
 * required the stranded ISR fra...`
  - `sched_next_locked` (function, line 947) `static int sched_next_locked(int start, int filter)`
  - `sched_set_nice` (function, line 965) `int sched_set_nice(int pid, int nice)`
  - `seccomp_deny_one` (function, line 974) `int seccomp_deny_one(int pid, int n)`
  - `seccomp_allow_one` (function, line 981) `int seccomp_allow_one(int pid, int n)`
  - `seccomp_denied` (function, line 988) `int seccomp_denied(int pid, int n)`
  - `smp_try_claim_hint` (function, line 997) `static int smp_try_claim_hint(int pid, int vm_only)`
  - `smp_claim_thread_v` (function, line 1013) `static int smp_claim_thread_v(int vm_only)`
  - `smp_ap_idle_loop` (function, line 1059) `void smp_ap_idle_loop(void)`
  - `sched_ap_preempt` (function, line 1093) `static void sched_ap_preempt(trap_frame_t *frame)`
  - `smp_any_ap_idle` (function, line 1163) `static int smp_any_ap_idle(void)`
  - `rlimit_cpu_exceeded` (function, line 1199) `int rlimit_cpu_exceeded(int pid)`
  - `isr_dispatch` (function, line 1220) `void isr_dispatch(int vector, trap_frame_t *frame)`
  - `BSP` (function, line 1799) `* CPU believe it is the BSP (wrong per-CPU identity, two CPUs
         * running the shell contex...`
  - `proc_get` (function, line 1840) `proc_t *proc_get(int pid)`
  - `proc_create` (function, line 1846) `int proc_create(const char *name, int parent_pid)`
  - `cred_group_apply` (function, line 1947) `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c,
                     uint3...`
  - `cred_group_setgroups` (function, line 1966) `int cred_group_setgroups(uint32_t n, const uint32_t *list)`
  - `cred_group_get` (function, line 1984) `void cred_group_get(cred_t *out)`
  - `proc_spawn_elf_inner` (function, line 2014) `static int proc_spawn_elf_inner(const char *name, void *data, unsigned size,
                   i...`
  - `proc_spawn_elf` (function, line 2185) `int proc_spawn_elf(const char *name, void *data, unsigned size,
                   int argc, char...`
  - `schedule` (function, line 2227) `* that keeps schedule()'s own rbp runs the caller's frame accesses
 * (locals, leave/ret) on the ...`
  - `schedule` (function, line 2234) `void schedule(void)`
  - `yield` (function, line 2322) `void yield(void)`
  - `do_exit` (function, line 2337) `void do_exit(int code)`
  - `do_thread_spawn` (function, line 2403) `long do_thread_spawn(unsigned long fn, unsigned long stack,
                     unsigned long arg)`
  - `itself` (function, line 2630) `* the shell itself (use mrun first), and a CLONE_VM thread forking
 * would duplicate shared stat...`
  - `ctx_from_frame` (function, line 2653) `static void ctx_from_frame(ctx_regs_t *c, const syscall_frame_t *f)`
  - `fork_child_settid` (function, line 2671) `void fork_child_settid(void)`
  - `do_fork` (function, line 2680) `long do_fork(void)`
  - `fork_report` (function, line 2686) `static void fork_report(const char *what)`
  - `do_fork_ex` (function, line 2693) `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid)`
  - `do_clone_thread` (function, line 2859) `static long do_clone_thread(unsigned long flags, unsigned long newsp,
                           ...`
  - `kill_group_threads_locked` (function, line 2986) `static void kill_group_threads_locked(int tgid, int except)`
  - `do_group_exit` (function, line 3007) `void do_group_exit(int code)`
  - `aslr_mix` (function, line 3036) `static unsigned long aslr_mix(unsigned long salt)`
  - `aslr_stack_bytes` (function, line 3045) `unsigned long aslr_stack_bytes(void)`
  - `aslr_brk_pages` (function, line 3046) `unsigned long aslr_brk_pages(void)`
  - `aslr_mmap_pages` (function, line 3047) `unsigned long aslr_mmap_pages(void)`
  - `aslr_dyn_base` (function, line 3048) `unsigned long aslr_dyn_base(void)`
  - `do_execve` (function, line 3075) `long do_execve(char *kpath, int kargc, char **kargv)`
  - `proc_running_anywhere` (function, line 3318) `static int proc_running_anywhere(int pid)`
  - `reap_autoreap_locked` (function, line 3327) `static void reap_autoreap_locked(int tgid)`
  - `alloc_pid_locked` (function, line 3339) `static int alloc_pid_locked(void)`
  - `group_threads_live_locked` (function, line 3351) `static int group_threads_live_locked(int tgid)`
  - `waitpid_scan` (function, line 3362) `static int waitpid_scan(int pid, int *found)`
  - `do_waitpid` (function, line 3383) `int do_waitpid(int pid)`
  - `waitpid_has_child` (function, line 3400) `static int waitpid_has_child(int pid)`
  - `do_waitpid_linux` (function, line 3452) `int do_waitpid_linux(int pid, int options, int *found, int *kind)`
  - `shell_reap_nb` (function, line 3471) `int shell_reap_nb(int *pid_out, int *code_out)`
  - `shell_reap_one` (function, line 3485) `int shell_reap_one(int pid, int *code_out)`
  - `shell_nchildren` (function, line 3497) `int shell_nchildren(void)`
  - `do_kill` (function, line 3523) `int do_kill(int pid)`
  - `do_kill_code` (function, line 3529) `int do_kill_code(int pid, int code)`
  - `do_getpgid` (function, line 3561) `int do_getpgid(int pid)`
  - `do_getsid` (function, line 3577) `int do_getsid(int pid)`
  - `do_setpgid` (function, line 3593) `int do_setpgid(int pid, int pgid)`
  - `do_setsid` (function, line 3625) `int do_setsid(void)`
  - `timer_tick` (function, line 3641) `void timer_tick(void)`
  - `sched_init` (function, line 3646) `void sched_init(void)`
  - `user_trampoline` (function, line 68) `extern void user_trampoline(void);`
  - `fork_trampoline` (function, line 69) `extern void fork_trampoline(void);`
  - `exec_enter` (function, line 87) `extern void exec_enter(unsigned long frame);`
  - `PROC_KSTACK_OFF` (function, line 97) `* PROC_KSTACK_OFF (it cannot use C here). The asm derives both * immediates from headers/syscall_asm.h, so this...`
  - `descriptor` (function, line 112) `* descriptor (two slots) per CPU past the 5 stage-2 entries. */ _Static_assert((5 + 2 * MAX_CPUS) * 8 ==...`
  - `here` (function, line 143) `* smp_ap_idle_loop here (idle_proc ctx.rsp points at the top). */ static char ap_idle_stack[MAX_CPUS][4096]...`
  - `sched_lock` (function, line 467) `* hold sched_lock (+mm_lock at the swap sites);`
  - `slot` (function, line 582) `* must not eat a quarter of a 16 KB slot (see the stack discipline * contract in CLAUDE.md). Fail-closed on OOM. */...`
  - `sys_ticks` (function, line 642) `* sys_ticks (PIT 100 Hz on the BSP, broadcast as IPIs to APs);`
  - `net_counters` (function, line 649) `extern void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);`
  - `IRQ4` (function, line 810) `* IRQ4 (COM1, UART IER stays 0 so it never fires) + * IRQ5 (Sound Blaster 16 DMA done). In the mask register a bit...`
  - `FSBASE` (function, line 927) `* for FSBASE (per-proc TLS): a thread preempted after arch_prctl * would otherwise resume with whatever base the...`
  - `syscall` (function, line 1339) `* outgoing syscall (see sched_rearm_kgs). Without * this the next entry swapgs puts garbage under GS * and the pid...`
  - `returns` (function, line 2330) `* that returns (and the resumed thread returns with IF=1). */ __asm__ volatile("cli");`
  - `registers` (function, line 2441) `* registers (float args would need XMM inheritance, which the * arg-passing contract does not carry: fn takes one...`
  - `shares` (function, line 2711) `* thread on another CPU kept its writable translation and wrote straight * into frames the child now shares (the...`
  - `MSR` (function, line 2752) `* in the MSR (the PCB field refreshes on switch-out) and its FPU * regs live in the CPU (the PCB image refreshes on...`
  - `cli` (function, line 3057) `* cli (disk PIO must never run with the timer held off);`
  - `adopt` (function, line 3071) `* adopt (armed by Linux O_CLOEXEC on open);`
  - `it` (function, line 3656) `* it (SPAWN/exec point proc 0 here transiently);`
  - `park` (function, line 3709) `* an image its live FPU registers would be dropped by the preempt * park (the save path skips a null area). */...`
  - `zeroed` (function, line 3720) `* still zeroed (kmemset happens inside idt_init) faults through a * null gate. Handlers for 32/33/44 are safe...`
  - `sc_top_save` (variable, line 71) `extern unsigned long sc_top_save[];`
  - `isr_stub_table` (variable, line 167) `extern void *isr_stub_table[];`
  - `net_rx_dropped` (variable, line 650) `extern unsigned int net_rx_dropped;`
  - `mm_lock` (variable, line 896) `extern spinlock_t mm_lock;`
  - `MY_SYS_KSTK_TOP` (macro, line 55) `#define MY_SYS_KSTK_TOP`
  - `MY_USER_STACK_TOP` (macro, line 56) `#define MY_USER_STACK_TOP`
  - `MY_USER_LOAD_BASE` (macro, line 57) `#define MY_USER_LOAD_BASE`
  - `NMI_IST_STACK_SZ` (macro, line 138) `#define NMI_IST_STACK_SZ`
  - `NMI_VECTOR` (macro, line 139) `#define NMI_VECTOR`
  - `NMI_IST_SLOT` (macro, line 140) `#define NMI_IST_SLOT`
  - `KSTACK_SZ` (macro, line 170) `#define KSTACK_SZ`
  - `KSTACK_PAINT` (macro, line 183) `#define KSTACK_PAINT`
  - `KSTACK_CANARY` (macro, line 184) `#define KSTACK_CANARY`
- Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/hal_io.h`, `headers/arch/x86/msr.h`, `headers/drivers/mouse.h`, `headers/drivers/xhci.h`, `headers/futex.h`, `headers/ksignal.h`, `headers/pcache.h`, `headers/pcm2.h`, `headers/percpu_rq.h`, `headers/proc_sec.h`, `headers/rcu.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/smp.h`, `headers/spawn.h`, `headers/sync.h`, `headers/tick.h`, `headers/tlb.h`, `headers/vga_fb.h`

## kernel/scrollback.c
- Doc: Console scrollback ring buffer.
- Layer: utility
- Language: c
- Symbols:
  - `sb_init` (function, line 17) `void sb_init(void)`
  - `sb_capture_row0` (function, line 23) `void sb_capture_row0(void)`
  - `sb_reset` (function, line 34) `void sb_reset(void)`
  - `sb_get_count` (function, line 38) `int sb_get_count(void)`
  - `sb_get_head` (function, line 39) `int sb_get_head(void)`
  - `sb_get_char` (function, line 41) `char sb_get_char(int row, int col)`
  - `vga_scroll` (function, line 4) `* Captured lazily from vga_scroll();`
  - `SCROLLBACK_ROWS` (macro, line 12) `#define SCROLLBACK_ROWS`


Next: [KB_kernel_p3.md](KB_kernel_p3.md)

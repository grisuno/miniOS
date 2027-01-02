# API (page 4 of 27)
Previous: [API_p3.md](API_p3.md)

## fs/pcache.c
Depends on: `headers/pcache.h`
Imported by: `tests/test_pcache.c`
- `pcache_init` (function) `fs/pcache.c:42` `void pcache_init(void)`
- `pcache_lookup` (function) `fs/pcache.c:54` `int pcache_lookup(int ino, unsigned index)`
- `pcache_get` (function) `fs/pcache.c:71` `int pcache_get(int ino, unsigned index, int *is_new)`
- `pcache_publish` (function) `fs/pcache.c:128` `int pcache_publish(int ino, unsigned index, const unsigned char *data)` -- Docstring: Publish a privately filled page into the cache atomically.
- `pcache_put` (function) `fs/pcache.c:179` `void pcache_put(int slot)`
- `pcache_ref` (function) `fs/pcache.c:192` `int pcache_ref(int ino, unsigned index)` -- Docstring: Take one more ref on a cached page without allocating.
- `pcache_unmap` (function) `fs/pcache.c:216` `void pcache_unmap(int ino, unsigned index)` -- Docstring: Drop the ref a mapping holds on one cached page.
- `pcache_slot_phys` (function) `fs/pcache.c:222` `static unsigned long pcache_slot_phys(int slot)` -- Docstring: Drop the ref a mapping holds on one cached page.
- `match` (function) `fs/pcache.c:230` `* a phys match (owned, ref dropped unless already zero), 0
 * otherwise. */
int pcache_put_if(int...`
- `pcache_ref_if` (function) `fs/pcache.c:255` `int pcache_ref_if(int ino, unsigned index, unsigned long phys)` -- Docstring: Take one more ref only when the cached page is the exact phys the caller shares.
- `pcache_owns_phys` (function) `fs/pcache.c:277` `int pcache_owns_phys(unsigned long phys)` -- Docstring: True when phys is a cache pool page.
- `pcache_data` (function) `fs/pcache.c:285` `unsigned char *pcache_data(int slot)`
- `pcache_mark_dirty` (function) `fs/pcache.c:291` `void pcache_mark_dirty(int slot)`
- `pcache_invalidate_ino` (function) `fs/pcache.c:299` `void pcache_invalidate_ino(int ino)`
- `pcache_stats` (function) `fs/pcache.c:314` `void pcache_stats(unsigned long *pages_out, unsigned long *hits_out,
        unsigned long *miss_...`

## fs/procfs.c
Depends on: `headers/proc_sec.h`, `headers/procfs.h`, `headers/sched.h`
- `state_letter` (function) `fs/procfs.c:45` `static char state_letter(int state)`
- `facts_of` (function) `fs/procfs.c:54` `static void facts_of(int pid, proc_facts_t *out)`
- `write_cmdline` (function) `fs/procfs.c:76` `static unsigned write_cmdline(const proc_text_t *t)`
- `write_comm` (function) `fs/procfs.c:80` `static unsigned write_comm(const proc_text_t *t)`
- `write_stat` (function) `fs/procfs.c:87` `static unsigned write_stat(const proc_text_t *t)` -- spin_unlock_irqrestore(&sched_lock, flags); } static unsigned write_cmdline(const proc_text_t *t) { return...
- `write_statm` (function) `fs/procfs.c:102` `static unsigned write_statm(const proc_text_t *t)`
- `write_status` (function) `fs/procfs.c:110` `static unsigned write_status(const proc_text_t *t)`
- `write_maps` (function) `fs/procfs.c:121` `static unsigned write_maps(const proc_text_t *t)`
- `write_meminfo` (function) `fs/procfs.c:125` `static unsigned write_meminfo(const proc_text_t *t)`
- `write_cpuinfo` (function) `fs/procfs.c:134` `static unsigned write_cpuinfo(const proc_text_t *t)`
- `write_uptime` (function) `fs/procfs.c:148` `static unsigned write_uptime(const proc_text_t *t)`
- `write_loadavg` (function) `fs/procfs.c:154` `static unsigned write_loadavg(const proc_text_t *t)`
- `write_version` (function) `fs/procfs.c:164` `static unsigned write_version(const proc_text_t *t)`
- `write_filesystems` (function) `fs/procfs.c:168` `static unsigned write_filesystems(const proc_text_t *t)`
- `entry_find` (function) `fs/procfs.c:184` `static const proc_entry_t *entry_find(const proc_entry_t *list, unsigned count, const char *name)`
- `own_process` (function) `fs/procfs.c:192` `static int own_process(void)` -- static const proc_entry_t machine_files[] = { { "meminfo", write_meminfo, 0 }, { "cpuinfo", write_cpuinfo, 0 }, {...
- `parse_pid` (function) `fs/procfs.c:197` `static const char *parse_pid(const char *s, int *pid)` -- static const proc_entry_t *entry_find(const proc_entry_t *list, unsigned count, const char *name) { unsigned i; for...
- `lookup` (function) `fs/procfs.c:209` `static const proc_entry_t *lookup(const char *name, int *pid)`
- `snapshot` (function) `fs/procfs.c:221` `static KFILE *snapshot(const proc_entry_t *e, int pid)` -- } static const proc_entry_t *lookup(const char *name, int *pid) { const char *rest; pid = own_process(); if...
- `procfs_kfopen` (function) `fs/procfs.c:240` `int procfs_kfopen(const char *path, int reading, KFILE **out)`

## fs/ramdisk.c
- `ramdisk_reserve` (function) `fs/ramdisk.c:37` `static int ramdisk_reserve(unsigned long want)`
- `ramdisk_setup_from` (function) `fs/ramdisk.c:55` `void ramdisk_setup_from(void *data, unsigned size)`
- `ramdisk_init` (function) `fs/ramdisk.c:128` `void ramdisk_init(void)`
- `ramdisk_open` (function) `fs/ramdisk.c:145` `RDFile *ramdisk_open(const char *name)`
- `ramdisk_read` (function) `fs/ramdisk.c:155` `int ramdisk_read(RDFile *f, void *buf, unsigned offset, unsigned len)`
- `ramdisk_write` (function) `fs/ramdisk.c:163` `int ramdisk_write(RDFile *f, const void *buf, unsigned offset, unsigned len)`
- `ramdisk_create` (function) `fs/ramdisk.c:171` `RDFile *ramdisk_create(const char *name, unsigned size)`
- `ramdisk_resize` (function) `fs/ramdisk.c:185` `int ramdisk_resize(RDFile *f, unsigned newsize)`
- `ramdisk_list` (function) `fs/ramdisk.c:222` `int ramdisk_list(RDFile **out, int max)`
- `ramdisk_count` (function) `fs/ramdisk.c:230` `int ramdisk_count(void)`
- `ramdisk_usage` (function) `fs/ramdisk.c:236` `void ramdisk_usage(unsigned *used, unsigned *cap, unsigned *max)` -- int ramdisk_list(RDFile **out, int max) { if (!rd) return 0; int n = (int)rd->count < max ?
- `ramdisk_file_name` (function) `fs/ramdisk.c:242` `const char *ramdisk_file_name(int idx)`
- `ramdisk_delete` (function) `fs/ramdisk.c:247` `int ramdisk_delete(RDFile *f)`
- `ramdisk_rename` (function) `fs/ramdisk.c:269` `int ramdisk_rename(const char *oldname, const char *newname)`

## fs/vfs.c
Depends on: `headers/ext4.h`, `headers/fat32.h`, `headers/minifs.h`, `headers/perm.h`
Imported by: `progs/src/lxsys.c`
- `vfs_init` (function) `fs/vfs.c:23` `void vfs_init(void)`
- `vfs_register` (function) `fs/vfs.c:28` `int vfs_register(const char *prefix, const vfs_ops_t *ops, const char *driver)`
- `vfs_unregister` (function) `fs/vfs.c:63` `int vfs_unregister(const char *prefix)`
- `vfs_open` (function) `fs/vfs.c:107` `int vfs_open(const char *path, int mode, vfs_file_t *f)`
- `taken` (function) `fs/vfs.c:161` `* refcount is taken (ops tables are static, never freed), so a
 * listing can never pin an unmoun...`
- `ramdisk_vfs_open` (function) `fs/vfs.c:213` `static int ramdisk_vfs_open(const char *path, int mode, void **handle)`
- `ramdisk_vfs_read` (function) `fs/vfs.c:239` `static int ramdisk_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len)`
- `ramdisk_vfs_write` (function) `fs/vfs.c:248` `static int ramdisk_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len)`
- `ramdisk_vfs_close` (function) `fs/vfs.c:256` `static int ramdisk_vfs_close(void *handle)`
- `ramdisk_vfs_fstat` (function) `fs/vfs.c:262` `static int ramdisk_vfs_fstat(void *handle, unsigned long *size_out)`
- `ramdisk_vfs_truncate` (function) `fs/vfs.c:269` `static int ramdisk_vfs_truncate(void *handle, unsigned long size)`
- `ramdisk_vfs_readdir` (function) `fs/vfs.c:279` `static int ramdisk_vfs_readdir(const char *path, vfs_dirent_t *ents,
        int cap)` -- Docstring: List ramdisk leaves under dir ("" or "/" is root).
- `minifs_vfs_open` (function) `fs/vfs.c:352` `static int minifs_vfs_open(const char *path, int mode, void **handle)`
- `minifs_vfs_read` (function) `fs/vfs.c:381` `static int minifs_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len)`
- `minifs_vfs_write` (function) `fs/vfs.c:390` `static int minifs_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len)`
- `minifs_vfs_close` (function) `fs/vfs.c:398` `static int minifs_vfs_close(void *handle)`
- `minifs_vfs_fstat` (function) `fs/vfs.c:404` `static int minifs_vfs_fstat(void *handle, unsigned long *size_out)`
- `minifs_vfs_truncate` (function) `fs/vfs.c:411` `static int minifs_vfs_truncate(void *handle, unsigned long size)`
- `mem_lookup` (function) `fs/vfs.c:472` `static int mem_lookup(const char *path)`
- `mem_open` (function) `fs/vfs.c:480` `static int mem_open(const char *path, int mode, void **handle)`
- `mem_slot` (function) `fs/vfs.c:500` `static int mem_slot(void *handle)`
- `mem_read` (function) `fs/vfs.c:507` `static int mem_read(void *handle, void *buf, unsigned long pos, unsigned long len)`
- `mem_write` (function) `fs/vfs.c:517` `static int mem_write(void *handle, const void *buf, unsigned long pos, unsigned long len)`
- `mem_close` (function) `fs/vfs.c:528` `static int mem_close(void *handle)`
- `mem_fstat` (function) `fs/vfs.c:532` `static int mem_fstat(void *handle, unsigned long *size_out)`
- `mem_truncate` (function) `fs/vfs.c:539` `static int mem_truncate(void *handle, unsigned long size)`
- `mem_readdir` (function) `fs/vfs.c:550` `static int mem_readdir(const char *path, vfs_dirent_t *ents, int cap)` -- Docstring: List the flat mem: namespace (root only, files only). * Anything below root refuses: there are no...
- `fs_resolve` (function) `fs/vfs.c:582` `int fs_resolve(const char *path, char *out, unsigned cap)`
- `fs_dir_exists` (function) `fs/vfs.c:615` `int fs_dir_exists(const char *dir)`
- `fs_is_dir` (function) `fs/vfs.c:640` `int fs_is_dir(const char *resolved)`
- `minifs_mkdir_p` (function) `fs/vfs.c:653` `int minifs_mkdir_p(const char *resolved)`
- `vfs_register_builtins` (function) `fs/vfs.c:676` `void vfs_register_builtins(void)`
- `open` (function) `fs/vfs.c:690` `* open (loopback image file plus in-image path), so one registration
 * serves every image. */
in...`
- `vfs_read` (function) `fs/vfs.c:711` `int vfs_read(vfs_file_t *f, void *buf, unsigned long len)`
- `vfs_write` (function) `fs/vfs.c:720` `int vfs_write(vfs_file_t *f, const void *buf, unsigned long len)`
- `vfs_close` (function) `fs/vfs.c:736` `int vfs_close(vfs_file_t *f)`
- `vfs_owner` (function) `fs/vfs.c:754` `int vfs_owner(vfs_file_t *f, unsigned *uid, unsigned *gid)`
- `vfs_fstat` (function) `fs/vfs.c:763` `int vfs_fstat(vfs_file_t *f, unsigned long *size_out)`

## fs/zip.c
- `root` (function) `fs/zip.c:8` `* names are hostile data: each is normalized to forward slashes and rejected * when it escapes the extraction root...`
- `mz_zip_writer_mem_ptr` (function) `fs/zip.c:18` `void *mz_zip_writer_mem_ptr(mz_zip_archive *pZip);`
- `mz_zip_writer_mem_size` (function) `fs/zip.c:19` `size_t mz_zip_writer_mem_size(mz_zip_archive *pZip);`
- `zip_read_whole` (function) `fs/zip.c:25` `static unsigned char *zip_read_whole(const char *path, unsigned long *size)` -- Read a whole file (ramdisk first, MiniFS fallback) into a fresh kernel buffer, growing until the read stops making...
- `marker` (function) `fs/zip.c:50` `* marker (trailing '/') is preserved by the caller, not here. */
static int zip_sanitize_name(con...`
- `zip_build_path` (function) `fs/zip.c:79` `static int zip_build_path(const char *destdir, const char *name, char *out)` -- Build the combined extraction path: destdir (already resolved, may be "") joined with the sanitized entry name.
- `zip_ensure_dir_tree` (function) `fs/zip.c:95` `static int zip_ensure_dir_tree(const char *dir)` -- Create every directory component of `dir` (a resolved, slash-separated name with no trailing '/'), including `dir`...
- `zip_do_entry` (function) `fs/zip.c:117` `static int zip_do_entry(mz_zip_archive *zip, mz_uint idx, const char *destdir)` -- Extract one archive entry under destdir.
- `shell_cmd_unzip` (function) `fs/zip.c:176` `void shell_cmd_unzip(int argc, char **argv)` -- if (!data) return 0; if (n != usize) { mz_free(data); return 0; } f = kfopen(resolved, "w"); if (!f) {...
- `shell_cmd_zip` (function) `fs/zip.c:254` `void shell_cmd_zip(int argc, char **argv)` -- zip <out.zip> <file...> — store each file (under its sanitized name) into * a new archive.

## headers/abi.h
Imported by: `kernel.c`, `kernel/abi.c`, `tests/test_abi.c`
- `abi_verify` (function) `headers/abi.h:25` `int abi_verify(const char *text, long version, unsigned long checksum);`
- `abi_check_manifest` (function) `headers/abi.h:28` `int abi_check_manifest(void);` -- ifndef ABI_HOST_TEST

## headers/acpi.h
Imported by: `headers/acpi_hw.h`, `kernel/acpi.c`, `kernel/acpi_hw.c`, `tests/test_acpi.c`
- `acpi_checksum` (function) `headers/acpi.h:135` `uint8_t acpi_checksum(const void *p, uint32_t len);` -- Docstring: Sum of `len` bytes modulo 256; a valid ACPI structure sums * to zero.
- `acpi_rsdp_valid` (function) `headers/acpi.h:140` `int acpi_rsdp_valid(const void *p, uint32_t avail);` -- Docstring: Validate an RSDP at `p` (`avail` readable bytes): signature, the v1 checksum, and for revision >= 2 the...
- `acpi_rsdp_scan` (function) `headers/acpi.h:144` `long acpi_rsdp_scan(const void *buf, uint32_t len);` -- Docstring: Scan `buf` on ACPI_RSDP_ALIGN boundaries for a valid RSDP. * Returns the byte offset, or -1 when none is...
- `stream` (function) `headers/acpi.h:147` `* byte stream (the DSDT body). Accepts the NameOp form with or without the * root prefix, PkgLength encodings of one...`
- `acpi_pm1_sleep_value` (function) `headers/acpi.h:156` `uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ);` -- Docstring: PM1 control value that requests sleep type `typ`: `cur` with SLP_TYP replaced and SLP_EN clear.
- `otherwise` (function) `headers/acpi.h:160` `* 0 otherwise (out->valid stays 0). Individual bad tables are rejected and * counted without failing the parse. */...`

## headers/acpi_hw.h
Depends on: `headers/acpi.h`
Imported by: `kernel.c`, `kernel/acpi_hw.c`, `kernel/shell.c`, `smp.c`
- `acpi_init` (function) `headers/acpi_hw.h:19` `int acpi_init(void);`
- `acpi_platform` (function) `headers/acpi_hw.h:20` `const acpi_info_t *acpi_platform(void);`
- `acpi_poweroff` (function) `headers/acpi_hw.h:21` `int acpi_poweroff(void);`
- `acpi_reset` (function) `headers/acpi_hw.h:22` `int acpi_reset(void);`
- `acpi_report` (function) `headers/acpi_hw.h:23` `void acpi_report(void);`
- `platform_poweroff` (function) `headers/acpi_hw.h:24` `void platform_poweroff(void) __attribute__((noreturn));`
- `platform_reboot` (function) `headers/acpi_hw.h:25` `void platform_reboot(void) __attribute__((noreturn));`

## headers/arch/arm64/cpu_ops.h
Imported by: `headers/arch/cpu_ops.h`
- `arch_cpu_relax` (function) `headers/arch/arm64/cpu_ops.h:10` `static inline void arch_cpu_relax(void)` -- Docstring: AArch64 CPU primitives behind architecture-neutral names.
- `arch_wait` (function) `headers/arch/arm64/cpu_ops.h:16` `void arch_wait(void);` -- Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here, so this is...
- `arch_irq_save` (function) `headers/arch/arm64/cpu_ops.h:19` `static inline unsigned long arch_irq_save(void)` -- Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here, so this is...
- `arch_irq_restore` (function) `headers/arch/arm64/cpu_ops.h:26` `static inline void arch_irq_restore(unsigned long flags)` -- Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here, so this is...
- `arch_irq_disable` (function) `headers/arch/arm64/cpu_ops.h:31` `static inline void arch_irq_disable(void)` -- /** Docstring: Return DAIF and mask IRQs. static inline unsigned long arch_irq_save(void) { unsigned long flags...
- `arch_irq_enable` (function) `headers/arch/arm64/cpu_ops.h:36` `static inline void arch_irq_enable(void)` -- return flags; } /** Docstring: Restore DAIF from a saved value. static inline void arch_irq_restore(unsigned long...
- `arch_percpu_self` (function) `headers/arch/arm64/cpu_ops.h:41` `static inline unsigned long arch_percpu_self(void)` -- __asm__ volatile("msr daif, %0" : : "r"(flags) : "memory"); } /** Docstring: Disable interrupts on this CPU. static...
- `arch_cycle_counter` (function) `headers/arch/arm64/cpu_ops.h:48` `static inline unsigned long arch_cycle_counter(void)` -- /** Docstring: Enable interrupts on this CPU. static inline void arch_irq_enable(void) { __asm__ volatile("msr...
- `arch_halt` (function) `headers/arch/arm64/cpu_ops.h:55` `static inline void arch_halt(void)` -- static inline unsigned long arch_percpu_self(void) { unsigned long val; __asm__ volatile("mrs %0, tpidr_el1"...
- `arch_stack_pointer` (function) `headers/arch/arm64/cpu_ops.h:60` `static inline unsigned long arch_stack_pointer(void)` -- /** Docstring: Read the free-running counter of the generic timer. static inline unsigned long...
- `arch_program_counter` (function) `headers/arch/arm64/cpu_ops.h:67` `static inline unsigned long arch_program_counter(void)` -- /** Docstring: Stop this CPU until the next interrupt. static inline void arch_halt(void) { __asm__ volatile("wfi"...
- `arch_cpu_nop` (function) `headers/arch/arm64/cpu_ops.h:74` `static inline void arch_cpu_nop(void)` -- static inline unsigned long arch_stack_pointer(void) { unsigned long sp; __asm__ volatile("mov %0, sp" : "=r"(sp))...

## headers/arch/arm64/hal_io.h
Depends on: `headers/arch/common/no_ports.h`, `headers/arch/mmio.h`, `headers/drivers/ps2_regs.h`
Imported by: `headers/arch/hal_io.h`
- `hal_mmio_wmb` (function) `headers/arch/arm64/hal_io.h:10` `static inline void hal_mmio_wmb(void)` -- /** Docstring: AArch64 device access: register loads and stores plus barriers. #ifndef ARCH_ARM64_HAL_IO_H #define...
- `hal_mmio_rmb` (function) `headers/arch/arm64/hal_io.h:15` `static inline void hal_mmio_rmb(void)` -- /** Docstring: AArch64 device access: register loads and stores plus barriers. #ifndef ARCH_ARM64_HAL_IO_H #define...
- `hal_mmio_mb` (function) `headers/arch/arm64/hal_io.h:20` `static inline void hal_mmio_mb(void)` -- #include "arch/mmio.h" #include "arch/common/no_ports.h" /** Docstring: Orders prior stores before later stores...

## headers/arch/arm64/machine.h
Depends on: `headers/arch/arm64/regs.h`
Imported by: `headers/arch/machine.h`
- `port_user_regs_get` (function) `headers/arch/arm64/machine.h:32` `static inline void port_user_regs_get(const port_frame_t *f, unsigned long *sp, unsigned long *tls)` -- /** Docstring: Registers saved by the vectors (start.S SAVE_FRAME). typedef struct { unsigned long x[31]; unsigned...
- `port_user_regs_start` (function) `headers/arch/arm64/machine.h:38` `static inline void port_user_regs_start(port_frame_t *f, unsigned long entry, unsigned long sp)` -- } port_frame_t; /** Docstring: Arguments of a system call, and the place of its number. #define PORT_ARGS(f)...
- `pte_address` (function) `headers/arch/arm64/machine.h:58` `static inline unsigned long pte_address(unsigned long pte)`
- `pte_table` (function) `headers/arch/arm64/machine.h:63` `static inline unsigned long pte_table(const void *table)` -- Docstring: Software bit: the page is the screen's, not the program's.
- `pte_move` (function) `headers/arch/arm64/machine.h:68` `static inline unsigned long pte_move(unsigned long pte, const void *page)` -- never freed with the program and never writable. #define PTE_BORROWED (1UL << 55) #define PTE_NORMAL...
- `pte_executable` (function) `headers/arch/arm64/machine.h:72` `static inline int pte_executable(unsigned long pte)`
- `pte_user_page` (function) `headers/arch/arm64/machine.h:77` `static inline unsigned long pte_user_page(unsigned long pa, int read, int write, int exec)` -- static inline unsigned long pte_table(const void *table) { return (unsigned long)table | PTE_TABLE_BITS; } /**...
- `pte_kernel_device` (function) `headers/arch/arm64/machine.h:86` `static inline unsigned long pte_kernel_device(unsigned long pa)` -- static inline int pte_executable(unsigned long pte) { return !(pte & PTE_UXN); } /** Docstring: Program page...
- `pte_kernel_data` (function) `headers/arch/arm64/machine.h:89` `static inline unsigned long pte_kernel_data(unsigned long pa)`
- `pte_kernel_code` (function) `headers/arch/arm64/machine.h:92` `static inline unsigned long pte_kernel_code(unsigned long pa)`
- `port_pte_sync` (function) `headers/arch/arm64/machine.h:97` `static inline void port_pte_sync(void)` -- } /** Docstring: Kernel blocks of any size a table level offers. static inline unsigned long...
- `port_tlb_flush_page` (function) `headers/arch/arm64/machine.h:101` `static inline void port_tlb_flush_page(unsigned long va)`
- `port_tlb_flush_all` (function) `headers/arch/arm64/machine.h:105` `static inline void port_tlb_flush_all(void)`
- `port_translate_with` (function) `headers/arch/arm64/machine.h:111` `static inline void port_translate_with(const unsigned long *l1)` -- Docstring: Translate with another table.
- `port_code_clean` (function) `headers/arch/arm64/machine.h:118` `static inline void port_code_clean(const unsigned char *page, unsigned long bytes)` -- Docstring: Make written instructions visible: clean each page, then once * port_code_sync.
- `port_code_sync` (function) `headers/arch/arm64/machine.h:122` `static inline void port_code_sync(void)`
- `port_percpu_set` (function) `headers/arch/arm64/machine.h:127` `static inline void port_percpu_set(const void *self)` -- Docstring: Make written instructions visible: clean each page, then once * port_code_sync. static inline void...
- `port_cpu_random_present` (function) `headers/arch/arm64/machine.h:134` `static inline int port_cpu_random_present(void)`
- `port_cpu_random` (function) `headers/arch/arm64/machine.h:143` `static inline int port_cpu_random(unsigned long *out)` -- Docstring: One word from the processor's generator.
- `port_own_call` (function) `headers/arch/arm64/machine.h:151` `static inline int port_own_call(long nr, long *result)` -- Docstring: One word from the processor's generator.

## headers/arch/arm64/platform.h
Depends on: `headers/arch/common/platform.h`
Imported by: `headers/arch/platform.h`
- `arch_copy_bytes` (function) `headers/arch/arm64/platform.h:13` `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` -- Docstring: Copy n bytes between areas that do not overlap, 16 at a time when both are aligned: the display memory...

## headers/arch/common/no_ports.h
Imported by: `headers/arch/arm64/hal_io.h`, `headers/arch/riscv64/hal_io.h`
- `hal_outb` (function) `headers/arch/common/no_ports.h:10` `static inline void hal_outb(unsigned short port, unsigned char val)`
- `hal_inb` (function) `headers/arch/common/no_ports.h:15` `static inline unsigned char hal_inb(unsigned short port)`

## headers/arch/common/platform.h
Imported by: `headers/arch/arm64/platform.h`, `headers/arch/riscv64/platform.h`
- `arch_ram_top` (function) `headers/arch/common/platform.h:21` `unsigned long arch_ram_top(void);` -- #ifndef ARCH_COMMON_PLATFORM_H #define ARCH_COMMON_PLATFORM_H #define ARCH_TEXT_CELLS (80 * 25) /** Docstring...
- `arch_text_cursor_move` (function) `headers/arch/common/platform.h:23` `static inline void arch_text_cursor_move(unsigned short pos)`
- `arch_text_cursor_show` (function) `headers/arch/common/platform.h:27` `static inline void arch_text_cursor_show(int on)`
- `arch_palette_read` (function) `headers/arch/common/platform.h:32` `static inline void arch_palette_read(unsigned char pal[768])` -- #define ARCH_HEAP_BASE ((unsigned long)port_heap_start) /** Docstring: End of the RAM bank the kernel runs in...
- `arch_palette_write` (function) `headers/arch/common/platform.h:38` `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)` -- (void)pos; } static inline void arch_text_cursor_show(int on) { (void)on; } /** Docstring: No indexed display mode...
- `arch_fill_quads` (function) `headers/arch/common/platform.h:46` `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)` -- Docstring: Store q copies of a 64-bit pattern; returns the end.

## headers/arch/mmio.h
Imported by: `headers/arch/arm64/hal_io.h`, `headers/arch/riscv64/hal_io.h`, `headers/arch/x86/hal_io.h`
- `hal_mmio_read32` (function) `headers/arch/mmio.h:10` `static inline unsigned hal_mmio_read32(const volatile unsigned *addr)` -- Docstring: Device register load and store, the same on every architecture.
- `hal_mmio_write32` (function) `headers/arch/mmio.h:15` `static inline void hal_mmio_write32(volatile unsigned *addr, unsigned val)` -- Docstring: Device register load and store, the same on every architecture.
- `hal_mmio_read64` (function) `headers/arch/mmio.h:20` `static inline unsigned long long hal_mmio_read64(const volatile unsigned long long *addr)` -- #ifndef ARCH_MMIO_H #define ARCH_MMIO_H /** Docstring: Read a 32-bit device register. static inline unsigned...
- `hal_mmio_write64` (function) `headers/arch/mmio.h:25` `static inline void hal_mmio_write64(volatile unsigned long long *addr,
                          ...` -- return *addr; } /** Docstring: Write a 32-bit device register. static inline void hal_mmio_write32(volatile unsigned...
- `hal_mmio_read16` (function) `headers/arch/mmio.h:31` `static inline unsigned short hal_mmio_read16(const volatile unsigned short *addr)` -- } /** Docstring: Read a 64-bit device register. static inline unsigned long long hal_mmio_read64(const volatile...
- `hal_mmio_write16` (function) `headers/arch/mmio.h:36` `static inline void hal_mmio_write16(volatile unsigned short *addr,
                              ...` -- } /** Docstring: Write a 64-bit device register. static inline void hal_mmio_write64(volatile unsigned long long...
- `hal_mmio_read8` (function) `headers/arch/mmio.h:42` `static inline unsigned char hal_mmio_read8(const volatile unsigned char *addr)` -- } /** Docstring: Read a 16-bit device register. static inline unsigned short hal_mmio_read16(const volatile unsigned...
- `hal_mmio_write8` (function) `headers/arch/mmio.h:47` `static inline void hal_mmio_write8(volatile unsigned char *addr,
                                ...` -- } /** Docstring: Write a 16-bit device register. static inline void hal_mmio_write16(volatile unsigned short *addr...

## headers/arch/riscv64/cpu_ops.h
Imported by: `headers/arch/cpu_ops.h`
- `arch_cpu_relax` (function) `headers/arch/riscv64/cpu_ops.h:13` `static inline void arch_cpu_relax(void)` -- Docstring: Hint that the caller is in a spin-wait loop: the pause * instruction, a fence that does nothing on...
- `arch_wait` (function) `headers/arch/riscv64/cpu_ops.h:19` `void arch_wait(void);` -- Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here, so this is...
- `arch_irq_save` (function) `headers/arch/riscv64/cpu_ops.h:22` `static inline unsigned long arch_irq_save(void)` -- Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here, so this is...
- `arch_irq_restore` (function) `headers/arch/riscv64/cpu_ops.h:29` `static inline void arch_irq_restore(unsigned long flags)` -- Docstring: One round of a loop that waits for input or a device; the kernel * is not preempted here, so this is...
- `arch_irq_disable` (function) `headers/arch/riscv64/cpu_ops.h:35` `static inline void arch_irq_disable(void)` -- /** Docstring: Return the interrupt mask and disable interrupts. static inline unsigned long arch_irq_save(void) {...
- `arch_irq_enable` (function) `headers/arch/riscv64/cpu_ops.h:40` `static inline void arch_irq_enable(void)` -- } /** Docstring: Restore the mask arch_irq_save returned. static inline void arch_irq_restore(unsigned long flags) {...
- `arch_percpu_self` (function) `headers/arch/riscv64/cpu_ops.h:45` `static inline unsigned long arch_percpu_self(void)` -- else __asm__ volatile("csrci sstatus, 2" ::: "memory"); } /** Docstring: Disable interrupts on this CPU. static...
- `arch_cycle_counter` (function) `headers/arch/riscv64/cpu_ops.h:52` `static inline unsigned long arch_cycle_counter(void)` -- /** Docstring: Enable interrupts on this CPU. static inline void arch_irq_enable(void) { __asm__ volatile("csrsi...
- `arch_halt` (function) `headers/arch/riscv64/cpu_ops.h:59` `static inline void arch_halt(void)` -- static inline unsigned long arch_percpu_self(void) { unsigned long val; __asm__ volatile("mv %0, tp" : "=r"(val))...
- `arch_stack_pointer` (function) `headers/arch/riscv64/cpu_ops.h:64` `static inline unsigned long arch_stack_pointer(void)` -- /** Docstring: Read the free-running time register. static inline unsigned long arch_cycle_counter(void) { unsigned...
- `arch_program_counter` (function) `headers/arch/riscv64/cpu_ops.h:71` `static inline unsigned long arch_program_counter(void)` -- /** Docstring: Stop this CPU until the next interrupt. static inline void arch_halt(void) { __asm__ volatile("wfi"...
- `arch_cpu_nop` (function) `headers/arch/riscv64/cpu_ops.h:78` `static inline void arch_cpu_nop(void)` -- static inline unsigned long arch_stack_pointer(void) { unsigned long sp; __asm__ volatile("mv %0, sp" : "=r"(sp))...

## headers/arch/riscv64/hal_io.h
Depends on: `headers/arch/common/no_ports.h`, `headers/arch/mmio.h`, `headers/drivers/ps2_regs.h`
Imported by: `headers/arch/hal_io.h`
- `hal_mmio_wmb` (function) `headers/arch/riscv64/hal_io.h:11` `static inline void hal_mmio_wmb(void)` -- Docstring: RISC-V device access: register loads and stores plus fences that * order memory and device accesses....
- `hal_mmio_rmb` (function) `headers/arch/riscv64/hal_io.h:16` `static inline void hal_mmio_rmb(void)` -- order memory and device accesses. #ifndef ARCH_RISCV64_HAL_IO_H #define ARCH_RISCV64_HAL_IO_H #include...
- `hal_mmio_mb` (function) `headers/arch/riscv64/hal_io.h:21` `static inline void hal_mmio_mb(void)` -- #include "arch/mmio.h" #include "arch/common/no_ports.h" /** Docstring: Orders prior stores before later stores...

## headers/arch/riscv64/machine.h
Depends on: `headers/arch/riscv64/regs.h`
Imported by: `headers/arch/machine.h`
- `port_user_regs_get` (function) `headers/arch/riscv64/machine.h:41` `static inline void port_user_regs_get(const port_frame_t *f, unsigned long *sp, unsigned long *tls)` -- Docstring: Arguments of a system call (a0) and the place of its number * (a7). #define PORT_ARGS(f) (&(f)->x[10])...
- `port_user_regs_start` (function) `headers/arch/riscv64/machine.h:47` `static inline void port_user_regs_start(port_frame_t *f, unsigned long entry, unsigned long sp)` -- (a7). #define PORT_ARGS(f) (&(f)->x[10]) #define PORT_NR_ARG 7 #define PORT_RETURN_ADDRESS(f) ((f)->x[1]) #define...
- `pte_address` (function) `headers/arch/riscv64/machine.h:68` `static inline unsigned long pte_address(unsigned long pte)`
- `pte_frame` (function) `headers/arch/riscv64/machine.h:72` `static inline unsigned long pte_frame(unsigned long pa)`
- `pte_table` (function) `headers/arch/riscv64/machine.h:77` `static inline unsigned long pte_table(const void *table)` -- never freed with the program and never writable. #define PTE_BORROWED 0x100UL #define PTE_FLAG_BITS 0x3FFUL #define...
- `pte_move` (function) `headers/arch/riscv64/machine.h:82` `static inline unsigned long pte_move(unsigned long pte, const void *page)` -- static inline unsigned long pte_address(unsigned long pte) { return (pte & PTE_FRAME_BITS) << 2; } static inline...
- `pte_executable` (function) `headers/arch/riscv64/machine.h:86` `static inline int pte_executable(unsigned long pte)`
- `pte_user_page` (function) `headers/arch/riscv64/machine.h:93` `static inline unsigned long pte_user_page(unsigned long pa, int read, int write, int exec)` -- Docstring: Program page; without any permission only the kernel reads it.
- `pte_kernel_data` (function) `headers/arch/riscv64/machine.h:104` `static inline unsigned long pte_kernel_data(unsigned long pa)` -- Docstring: Kernel blocks of any size a table level offers.
- `pte_kernel_device` (function) `headers/arch/riscv64/machine.h:107` `static inline unsigned long pte_kernel_device(unsigned long pa)`
- `pte_kernel_code` (function) `headers/arch/riscv64/machine.h:110` `static inline unsigned long pte_kernel_code(unsigned long pa)`
- `port_tlb_flush_page` (function) `headers/arch/riscv64/machine.h:114` `static inline void port_tlb_flush_page(unsigned long va)`
- `port_tlb_flush_all` (function) `headers/arch/riscv64/machine.h:118` `static inline void port_tlb_flush_all(void)`
- `port_pte_sync` (function) `headers/arch/riscv64/machine.h:124` `static inline void port_pte_sync(void)` -- Docstring: Entries went from nothing to something.
- `port_translate_with` (function) `headers/arch/riscv64/machine.h:130` `static inline void port_translate_with(const unsigned long *l1)` -- Docstring: Translate with another table.
- `port_code_clean` (function) `headers/arch/riscv64/machine.h:137` `static inline void port_code_clean(const unsigned char *page, unsigned long bytes)` -- Docstring: Make written instructions visible: clean each page, then once * port_code_sync. fence.i does both here.
- `port_code_sync` (function) `headers/arch/riscv64/machine.h:141` `static inline void port_code_sync(void)`
- `port_percpu_set` (function) `headers/arch/riscv64/machine.h:146` `static inline void port_percpu_set(const void *self)` -- Docstring: Make written instructions visible: clean each page, then once * port_code_sync. fence.i does both here....
- `port_cpu_random_present` (function) `headers/arch/riscv64/machine.h:152` `static inline int port_cpu_random_present(void)` -- Docstring: The entropy register belongs to the firmware unless it says * otherwise, so randomness comes from a...
- `port_cpu_random` (function) `headers/arch/riscv64/machine.h:155` `static inline int port_cpu_random(unsigned long *out)`
- `port_own_call` (function) `headers/arch/riscv64/machine.h:162` `static inline int port_own_call(long nr, long *result)` -- Docstring: The entropy register belongs to the firmware unless it says * otherwise, so randomness comes from a...

## headers/arch/riscv64/platform.h
Depends on: `headers/arch/common/platform.h`
Imported by: `headers/arch/platform.h`
- `arch_copy_bytes` (function) `headers/arch/riscv64/platform.h:12` `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` -- Docstring: Copy n bytes between areas that do not overlap, 32 at a time * when both are aligned: the kernel is built...

## headers/arch/x86/boot/bootdefs.h
Imported by: `arch/x86/ap_entry.S`, `arch/x86/boot/stage1.S`, `arch/x86/boot/stage2.S`, `boot/uefi_stub.c`, `drivers/pcm2.c`, `headers/arch/x86/cpu_setup.h`, `headers/arch/x86/platform.h`, `kernel.c`, `kernel/acpi_hw.c`, `kernel/exec.c`, `kernel/mm.c`, `kernel/mm/cow.c`, `kernel/mm/paging.c`, `kernel/sched.c`, `kernel/syscalls.c`, `kernel/vga_fb.c`, `smp.c`
- `address` (function) `headers/arch/x86/boot/bootdefs.h:228` `* address (below 1 MB so a real-mode SIPI can reach it) and executed by every * AP. It reuses the page tables and...`

## headers/arch/x86/boot/uefi_tramp.h
Imported by: `boot/uefi_stub.c`
- `processor_ok` (function) `headers/arch/x86/boot/uefi_tramp.h:70` `static int processor_ok(void)` -- Docstring: 1 when the processor has the 64-bit mode the kernel needs.

## headers/arch/x86/cpu_ops.h
Imported by: `headers/arch/cpu_ops.h`
- `header` (function) `headers/arch/x86/cpu_ops.h:5` `* this header (tools/check_arch_coupling.py). A port supplies
 * headers/arch/<arch>/cpu_ops.h wi...`
- `arch_wait` (function) `headers/arch/x86/cpu_ops.h:22` `static inline void arch_wait(void)` -- Docstring: One round of a loop that waits for input or a device.
- `arch_irq_save` (function) `headers/arch/x86/cpu_ops.h:27` `static inline unsigned long arch_irq_save(void)` -- Docstring: One round of a loop that waits for input or a device.
- `arch_irq_restore` (function) `headers/arch/x86/cpu_ops.h:34` `static inline void arch_irq_restore(unsigned long flags)` -- Docstring: One round of a loop that waits for input or a device.
- `arch_irq_disable` (function) `headers/arch/x86/cpu_ops.h:39` `static inline void arch_irq_disable(void)` -- /** Docstring: Return RFLAGS and disable interrupts. static inline unsigned long arch_irq_save(void) { unsigned long...
- `arch_irq_enable` (function) `headers/arch/x86/cpu_ops.h:44` `static inline void arch_irq_enable(void)` -- return flags; } /** Docstring: Restore RFLAGS, including the interrupt flag, from a saved value. static inline void...
- `arch_irq_enable_halt` (function) `headers/arch/x86/cpu_ops.h:50` `static inline void arch_irq_enable_halt(void)` -- Docstring: Enable interrupts and halt to the next one, with no gap between * the two where an interrupt could be missed.
- `arch_percpu_self` (function) `headers/arch/x86/cpu_ops.h:56` `static inline unsigned long arch_percpu_self(void)` -- Docstring: Read the per-CPU base word: the first qword at the GS base, * which the scheduler sets to a self-pointer...
- `arch_cycle_counter` (function) `headers/arch/x86/cpu_ops.h:63` `static inline unsigned long arch_cycle_counter(void)` -- Docstring: Read the per-CPU base word: the first qword at the GS base, * which the scheduler sets to a self-pointer...
- `arch_halt` (function) `headers/arch/x86/cpu_ops.h:70` `static inline void arch_halt(void)` -- static inline unsigned long arch_percpu_self(void) { unsigned long val; __asm__ volatile("mov %%gs:0, %0"...
- `arch_stack_pointer` (function) `headers/arch/x86/cpu_ops.h:75` `static inline unsigned long arch_stack_pointer(void)` -- /** Docstring: Read the free-running cycle counter (the TSC). static inline unsigned long arch_cycle_counter(void) {...
- `arch_fpu_save` (function) `headers/arch/x86/cpu_ops.h:82` `static inline void arch_fpu_save(void *area)` -- /** Docstring: Stop this CPU until the next interrupt. static inline void arch_halt(void) { __asm__ volatile("hlt")...
- `arch_fpu_restore` (function) `headers/arch/x86/cpu_ops.h:87` `static inline void arch_fpu_restore(const void *area)` -- /** Docstring: Return the current stack pointer. static inline unsigned long arch_stack_pointer(void) { unsigned...
- `arch_program_counter` (function) `headers/arch/x86/cpu_ops.h:92` `static inline unsigned long arch_program_counter(void)` -- return sp; } /** Docstring: Save the FPU/SSE state into a 512-byte, 16-byte aligned area. static inline void...
- `arch_cpu_nop` (function) `headers/arch/x86/cpu_ops.h:99` `static inline void arch_cpu_nop(void)` -- /** Docstring: Restore the FPU/SSE state from an area written by arch_fpu_save. static inline void...

## headers/arch/x86/cpu_setup.h
Depends on: `headers/arch/x86/boot/bootdefs.h`
Imported by: `kernel.c`, `smp.c`
- `cpu_enable_write_combining` (function) `headers/arch/x86/cpu_setup.h:31` `static inline void cpu_enable_write_combining(void)` -- Docstring: Make page flag PWT mean write combining.
- `cpu_enable_caches` (function) `headers/arch/x86/cpu_setup.h:43` `static inline void cpu_enable_caches(void)` -- Turn caching on (CR0.CD and CR0.NW clear), then write back and * invalidate so no line filled under the reset policy...

## headers/arch/x86/hal_io.h
Depends on: `headers/arch/mmio.h`, `headers/drivers/ps2_regs.h`
Imported by: `drivers/ide.c`, `drivers/mouse.c`, `headers/arch/hal_io.h`, `kernel/sched.c`, `kernel/syscalls.c`, `tests/test_hal_io.c`
- `hal_inl` (function) `headers/arch/x86/hal_io.h:58` `static inline unsigned hal_inl(unsigned short port)` -- A device region must be mapped uncached (see kmm_map_uncached): a write-back mapping lets a register read be...
- `hal_mmio_wmb` (function) `headers/arch/x86/hal_io.h:65` `static inline void hal_mmio_wmb(void)` -- /** Docstring: 32-bit port write (PCI config window, bus-master IDE). static inline void hal_outl(unsigned short...
- `hal_mmio_rmb` (function) `headers/arch/x86/hal_io.h:70` `static inline void hal_mmio_rmb(void)` -- /** Docstring: 32-bit port read. static inline unsigned hal_inl(unsigned short port) { unsigned val; __asm__...
- `hal_mmio_mb` (function) `headers/arch/x86/hal_io.h:75` `static inline void hal_mmio_mb(void)` -- return val; } /** Docstring: Write memory barrier, orders prior stores before later stores. static inline void...
- `hal_outb` (function) `headers/arch/x86/hal_io.h:93` `static inline void hal_outb(unsigned short port, unsigned char val)` -- #ifdef HAL_IO_HOST_TEST /** Docstring: Stub log for host tests, counts port writes. extern unsigned...
- `hal_inb` (function) `headers/arch/x86/hal_io.h:100` `static inline unsigned char hal_inb(unsigned short port)` -- extern unsigned hal_io_stub_last_val; /** Docstring: Stub log for host tests, counts LAPIC EOI calls. extern...
- `hal_outw` (function) `headers/arch/x86/hal_io.h:106` `static inline void hal_outw(unsigned short port, unsigned short val)` -- /** Docstring: Stub port byte write, records port and value. static inline void hal_outb(unsigned short port...
- `hal_inw` (function) `headers/arch/x86/hal_io.h:113` `static inline unsigned short hal_inw(unsigned short port)` -- /** Docstring: Stub port byte read, returns the canned value. static inline unsigned char hal_inb(unsigned short...
- `hal_lapic_eoi` (function) `headers/arch/x86/hal_io.h:119` `static inline void hal_lapic_eoi(void)` -- /** Docstring: Stub port word write, records port and low byte. static inline void hal_outw(unsigned short port...
- `hal_pic_eoi` (function) `headers/arch/x86/hal_io.h:124` `static inline void hal_pic_eoi(int irq)` -- } /** Docstring: Stub port word read, returns the canned value. static inline unsigned short hal_inw(unsigned short...
- `hal_outb` (function) `headers/arch/x86/hal_io.h:134` `static inline void hal_outb(unsigned short port, unsigned char val)` -- hal_io_stub_lapic_eois++; } /** Docstring: Stub PIC EOI for an IRQ line. static inline void hal_pic_eoi(int irq) {...
- `hal_inb` (function) `headers/arch/x86/hal_io.h:139` `static inline unsigned char hal_inb(unsigned short port)` -- if (irq >= 8) { hal_outb(HAL_PIC2_CMD, HAL_PIC_EOI); } hal_outb(HAL_PIC1_CMD, HAL_PIC_EOI); } #else /** Docstring...
- `hal_outw` (function) `headers/arch/x86/hal_io.h:146` `static inline void hal_outw(unsigned short port, unsigned short val)` -- /** Docstring: Emit a port byte write. static inline void hal_outb(unsigned short port, unsigned char val) { __asm__...
- `hal_inw` (function) `headers/arch/x86/hal_io.h:151` `static inline unsigned short hal_inw(unsigned short port)` -- /** Docstring: Emit a port byte read. static inline unsigned char hal_inb(unsigned short port) { unsigned char r...
- `hal_lapic_eoi` (function) `headers/arch/x86/hal_io.h:158` `static inline void hal_lapic_eoi(void)` -- /** Docstring: Emit a port word write. static inline void hal_outw(unsigned short port, unsigned short val) {...
- `hal_pic_eoi` (function) `headers/arch/x86/hal_io.h:163` `static inline void hal_pic_eoi(int irq)` -- /** Docstring: Emit a port word read. static inline unsigned short hal_inw(unsigned short port) { unsigned short r...

## headers/arch/x86/mmu_ops.h
Imported by: `kernel/mm/cow.c`, `kernel/mm/paging.c`
- `arch_mmu_root` (function) `headers/arch/x86/mmu_ops.h:14` `static inline unsigned long arch_mmu_root(void)` -- Docstring: x86 MMU primitives behind architecture-neutral names.
- `arch_mmu_set_root` (function) `headers/arch/x86/mmu_ops.h:21` `static inline void arch_mmu_set_root(unsigned long root)` -- one translation, flush every non-global translation, and fence memory.  #ifndef ARCH_X86_MMU_OPS_H #define...
- `arch_tlb_flush_page` (function) `headers/arch/x86/mmu_ops.h:26` `static inline void arch_tlb_flush_page(unsigned long va)` -- /** Docstring: Return the physical address of the active page-table root. static inline unsigned long...
- `arch_tlb_flush_all` (function) `headers/arch/x86/mmu_ops.h:31` `static inline void arch_tlb_flush_all(void)` -- return root; } /** Docstring: Install a page-table root; the write also flushes the TLB. static inline void...
- `arch_mem_fence` (function) `headers/arch/x86/mmu_ops.h:36` `static inline void arch_mem_fence(void)` -- __asm__ volatile("mov %0, %%cr3" :: "r"(root) : "memory"); } /** Docstring: Flush the translation of the page...

## headers/arch/x86/msr.h
Imported by: `kernel.c`, `kernel/exec.c`, `kernel/mm/paging.c`, `kernel/sched.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `smp.c`
- `wrmsr` (function) `headers/arch/x86/msr.h:8` `static inline void wrmsr(unsigned msr, unsigned long val)`
- `rdmsr` (function) `headers/arch/x86/msr.h:13` `static inline unsigned long rdmsr(unsigned msr)`

## headers/arch/x86/platform.h
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/port_io.h`
Imported by: `headers/arch/platform.h`
- `arch_text_cursor_move` (function) `headers/arch/x86/platform.h:32` `static inline void arch_text_cursor_move(unsigned short pos)` -- #define ARCH_HEAP_BASE MINIOS_HEAP_BASE #define VGA_CRTC_INDEX 0x3D4 #define VGA_CRTC_DATA 0x3D5 #define...
- `arch_text_cursor_show` (function) `headers/arch/x86/platform.h:40` `static inline void arch_text_cursor_show(int on)` -- #define VGA_DAC_READ_INDEX 0x3C7 #define VGA_DAC_WRITE_INDEX 0x3C8 #define VGA_DAC_DATA 0x3C9 #define VGA_DAC_BYTES...
- `arch_palette_read` (function) `headers/arch/x86/platform.h:49` `static inline void arch_palette_read(unsigned char pal[VGA_DAC_BYTES])` -- outb(VGA_CRTC_INDEX, VGA_CRTC_CURSOR_HI); outb(VGA_CRTC_DATA, (unsigned char)(pos >> 8)); } /** Docstring: Show or...
- `arch_palette_write` (function) `headers/arch/x86/platform.h:57` `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)` -- Docstring: Load count DAC entries from first on; 8-bit RGB triples are * reduced to the six bits the DAC holds.
- `arch_ram_top` (function) `headers/arch/x86/platform.h:66` `static inline unsigned long arch_ram_top(void)` -- Docstring: End of installed RAM from the CMOS extended-memory count (the identity map covers the first gigabyte).
- `arch_copy_bytes` (function) `headers/arch/x86/platform.h:79` `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` -- Docstring: Copy n bytes between areas that do not overlap: quadwords first, an eighth of the iterations, which is...
- `arch_fill_quads` (function) `headers/arch/x86/platform.h:87` `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)` -- Docstring: Copy n bytes between areas that do not overlap: quadwords first, an eighth of the iterations, which is...

## headers/arch/x86/port_io.h
Imported by: `headers/arch/port_io.h`, `headers/arch/x86/platform.h`
- `ktime_ms` (function) `headers/arch/x86/port_io.h:13` `unsigned long ktime_ms(void);` -- Forward: PIT-calibrated wall clock (defined in kernel/time.c); valid * once pit_init has run.
- `outb` (function) `headers/arch/x86/port_io.h:14` `static inline void outb(unsigned short port, unsigned char val)`
- `inb` (function) `headers/arch/x86/port_io.h:17` `static inline unsigned char inb(unsigned short port)`
- `outw` (function) `headers/arch/x86/port_io.h:22` `static inline void outw(unsigned short port, unsigned short val)`
- `inw` (function) `headers/arch/x86/port_io.h:25` `static inline unsigned short inw(unsigned short port)`
- `insw` (function) `headers/arch/x86/port_io.h:35` `static inline void insw(unsigned short port, unsigned short *buf,
                        unsigne...` -- String port I/O: one instruction moves `count` words between the port and the buffer.
- `outsw` (function) `headers/arch/x86/port_io.h:42` `static inline void outsw(unsigned short port, const unsigned short *buf,
                        ...`
- `waits` (function) `headers/arch/x86/port_io.h:52` `* and mouse_hw_init issues dozens of waits (measured 5 s of boot).  This
 * polls the port once p...`

## headers/arena.h
Imported by: `kernel/spawn.c`, `tests/test_arena.c`
- `kmalloc` (function) `headers/arena.h:3` `* * A bump arena serves one kmalloc (kernel) or malloc (ring-3) with pointer * bumps instead of N allocator round...`
- `kfree` (function) `headers/arena.h:25` `* kfree(back);`
- `arena_init` (function) `headers/arena.h:48` `static inline void arena_init(arena_t *a, void *block, size_t size)` -- #include <stddef.h> /** Docstring: default borrow alignment when the caller passes align 0. #define...
- `arena_align_up` (function) `headers/arena.h:62` `static inline size_t arena_align_up(size_t n, size_t align)` -- static inline void arena_init(arena_t *a, void *block, size_t size) { if (!a) return; if (!block || size == 0) {...
- `arena_bytes_for` (function) `headers/arena.h:74` `static inline size_t arena_bytes_for(size_t count, size_t elem_size)` -- /** Docstring: round n up to align, 0 on overflow or non-power-of-two align. static inline size_t...
- `arena_alloc` (function) `headers/arena.h:81` `static inline void *arena_alloc(arena_t *a, size_t size, size_t align)` -- mask = align - 1; if (n > (size_t)-1 - mask) return 0; up = (n + mask) & ~mask; return up; } /** Docstring: overflow...
- `arena_used` (function) `headers/arena.h:95` `static inline size_t arena_used(const arena_t *a)` -- static inline void *arena_alloc(arena_t *a, size_t size, size_t align) { size_t off; size_t up; if (!a || !a->base...
- `arena_free_bytes` (function) `headers/arena.h:101` `static inline size_t arena_free_bytes(const arena_t *a)` -- if (up == 0 && off != 0) return 0; if (up > (size_t)(a->end - a->base)) return 0; if (size > (size_t)(a->end...
- `arena_reset` (function) `headers/arena.h:107` `static inline void arena_reset(arena_t *a)` -- /** Docstring: bytes borrowed so far, 0 for a null or empty arena. static inline size_t arena_used(const arena_t *a)...
- `arena_checkpoint` (function) `headers/arena.h:113` `static inline size_t arena_checkpoint(const arena_t *a)` -- /** Docstring: bytes still borrowable, 0 for a null or empty arena. static inline size_t arena_free_bytes(const...
- `arena_rewind` (function) `headers/arena.h:119` `static inline int arena_rewind(arena_t *a, size_t checkpoint)` -- /** Docstring: rewind the scope to empty without releasing the backing block. static inline void arena_reset(arena_t...
- `arena_contains` (function) `headers/arena.h:128` `static inline int arena_contains(const arena_t *a, const void *ptr)` -- if (!a || !a->base) return 0; return (size_t)(a->cur - a->base); } /** Docstring: rewind to a checkpoint, -1 when...

## headers/audio.h
Imported by: `progs/pokemon/platform_minios.c`
- `audio_init` (function) `headers/audio.h:21` `int audio_init(void);` -- PC speaker (square wave, syscalls 209/210/214) - Sound Blaster 16 (8-bit mono PCM DMA, syscalls 221/222/224) - SB16...
- `audio_tone` (function) `headers/audio.h:24` `void audio_tone(unsigned freq);` -- Ring-3 programs use these wrappers instead of calling raw syscalls.
- `audio_pcm_open` (function) `headers/audio.h:27` `int audio_pcm_open(unsigned rate, unsigned channels, unsigned format);` -- #define AUDIO_RATE_DEFAULT  22050 #define AUDIO_CHANNELS_MONO 1 #define AUDIO_FORMAT_U8     0 #define...
- `audio_pcm_submit` (function) `headers/audio.h:28` `int audio_pcm_submit(const void *buf, unsigned len);`
- `audio_pcm_pump` (function) `headers/audio.h:29` `void audio_pcm_pump(void);`
- `audio_pcm_close` (function) `headers/audio.h:30` `void audio_pcm_close(void);`
- `audio_set_volume` (function) `headers/audio.h:33` `void audio_set_volume(unsigned volume);` -- /* Initialize the audio subsystem.
- `audio_get_volume` (function) `headers/audio.h:34` `unsigned audio_get_volume(void);`
- `audio_sb16_present` (function) `headers/audio.h:37` `int audio_sb16_present(void);` -- /* Tone mode: play a square wave at `freq` Hz.
- `audio_stream_open` (function) `headers/audio.h:40` `int audio_stream_open(void);` -- /* PCM streaming mode (SB16). int  audio_pcm_open(unsigned rate, unsigned channels, unsigned format); int...
- `audio_stream_close` (function) `headers/audio.h:41` `void audio_stream_close(int id);`
- `audio_stream_submit` (function) `headers/audio.h:42` `int audio_stream_submit(int id, const void *buf, unsigned len);`
- `audio_stream_volume` (function) `headers/audio.h:43` `void audio_stream_volume(int id, unsigned char vol);`

## headers/batch.h
Imported by: `kernel/batch.c`, `kernel/syscalls.c`, `tests/test_batch.c`
- `batch_exec` (function) `headers/batch.h:62` `long batch_exec(const batch_op_t *ops, long *results, int count, int *completed, batch_handler_t dispatch);`

## headers/block.h
Imported by: `arch/common/main.c`, `drivers/block.c`, `fs/ext4.c`, `fs/fat32.c`, `fs/fsimg.c`, `fs/minifs.c`, `kernel.c`, `kernel/mm/swap.c`, `kernel/syscalls.c`
- `block_init` (function) `headers/block.h:12` `void block_init(void);` -- Block device abstraction for MiniFS. * Maps 4096-byte logical blocks to 512-byte IDE sectors. #define BLOCK_SIZE...
- `block_set_base` (function) `headers/block.h:15` `void block_set_base(unsigned int lba_base);` -- Block device abstraction for MiniFS. * Maps 4096-byte logical blocks to 512-byte IDE sectors. #define BLOCK_SIZE...
- `block_read` (function) `headers/block.h:18` `int block_read(unsigned int block_num, void *buf);` -- Block device abstraction for MiniFS. * Maps 4096-byte logical blocks to 512-byte IDE sectors. #define BLOCK_SIZE...
- `block_write` (function) `headers/block.h:19` `int block_write(unsigned int block_num, const void *buf);`
- `block_read_multi` (function) `headers/block.h:23` `int block_read_multi(unsigned int block_num, unsigned int count, void *buf);` -- Read/write multiple contiguous blocks. * Returns 0 on success.
- `block_write_multi` (function) `headers/block.h:24` `int block_write_multi(unsigned int block_num, unsigned int count, const void *buf);`
- `block_flush` (function) `headers/block.h:27` `void block_flush(void);` -- Read/write multiple contiguous blocks. * Returns 0 on success. int block_read_multi(unsigned int block_num, unsigned...
- `block_total` (function) `headers/block.h:30` `unsigned int block_total(void);` -- Read/write multiple contiguous blocks. * Returns 0 on success. int block_read_multi(unsigned int block_num, unsigned...
- `block_read_sectors` (function) `headers/block.h:37` `int block_read_sectors(unsigned lba, unsigned count, void *buf);` -- Docstring: Backend-aware sector I/O on absolute LBAs, bypassing the block cache and the MiniFS base offset.
- `block_write_sectors` (function) `headers/block.h:38` `int block_write_sectors(unsigned lba, unsigned count, const void *buf);`
- `block_disk_sectors` (function) `headers/block.h:41` `unsigned long block_disk_sectors(void);` -- Docstring: Backend-aware sector I/O on absolute LBAs, bypassing the block cache and the MiniFS base offset.

## headers/cred.h
Imported by: `headers/sched.h`, `headers/shell.h`, `kernel/cred.c`, `tests/test_cred.c`
- `cred_root` (function) `headers/cred.h:44` `void cred_root(cred_t *c);`
- `cred_is_root` (function) `headers/cred.h:45` `int cred_is_root(const cred_t *c);`
- `cred_setuid` (function) `headers/cred.h:46` `int cred_setuid(cred_t *c, uint32_t uid);`
- `cred_setgid` (function) `headers/cred.h:47` `int cred_setgid(cred_t *c, uint32_t gid);`
- `cred_setreuid` (function) `headers/cred.h:48` `int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid);`
- `cred_setregid` (function) `headers/cred.h:49` `int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid);`
- `cred_setresuid` (function) `headers/cred.h:50` `int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid);`
- `cred_setresgid` (function) `headers/cred.h:51` `int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid);`
- `cred_setfsuid` (function) `headers/cred.h:52` `uint32_t cred_setfsuid(cred_t *c, uint32_t uid);`
- `cred_setfsgid` (function) `headers/cred.h:53` `uint32_t cred_setfsgid(cred_t *c, uint32_t gid);`
- `cred_setgroups` (function) `headers/cred.h:54` `int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list);`
- `cred_in_group` (function) `headers/cred.h:55` `int cred_in_group(const cred_t *c, uint32_t gid);`
- `cred_apply` (function) `headers/cred.h:56` `int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d, uint32_t *old_id);`
- `cred_exec` (function) `headers/cred.h:58` `void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid, int setuid_bit, int setgid_bit);`

## headers/desktop_shortcuts.h
Imported by: `kernel/vga_fb.c`
- `desktop_shortcuts_load` (function) `headers/desktop_shortcuts.h:83` `void desktop_shortcuts_load(void);` -- Load shortcuts from etc/shortcuts, decode icons, compute layout. * Called once from vga_fb_draw_desktop on first draw.
- `desktop_shortcuts_draw` (function) `headers/desktop_shortcuts.h:86` `void desktop_shortcuts_draw(void);` -- Load shortcuts from etc/shortcuts, decode icons, compute layout. * Called once from vga_fb_draw_desktop on first...
- `desktop_shortcuts_hit_test` (function) `headers/desktop_shortcuts.h:90` `const char *desktop_shortcuts_hit_test(int mx, int my);` -- Handle a left-click at (mx, my).

## headers/dhcp_msg.h
Imported by: `net/net.c`, `net/net_config.c`, `tests/test_dhcp.c`
- `dhcp_get32` (function) `headers/dhcp_msg.h:50` `static inline unsigned int dhcp_get32(const unsigned char *p)`
- `dhcp_put32` (function) `headers/dhcp_msg.h:54` `static inline void dhcp_put32(unsigned char *p, unsigned int v)`
- `dhcp_host_ok` (function) `headers/dhcp_msg.h:62` `static inline int dhcp_host_ok(const unsigned char ip[4])` -- } dhcp_reply_t; static inline unsigned int dhcp_get32(const unsigned char *p) { return ((unsigned int)p[0] << 24) |...
- `dhcp_mask_ok` (function) `headers/dhcp_msg.h:67` `static inline int dhcp_mask_ok(const unsigned char mask[4])` -- static inline void dhcp_put32(unsigned char *p, unsigned int v) { p[0] = (unsigned char)(v >> 24); p[1] = (unsigned...
- `dhcp_same_net` (function) `headers/dhcp_msg.h:72` `static inline int dhcp_same_net(const unsigned char a[4], const unsigned char b[4], const unsigne...`
- `dhcp_build` (function) `headers/dhcp_msg.h:79` `static inline void dhcp_build(unsigned char out[DHCP_REQUEST_LEN], int type, unsigned int xid,
  ...` -- Docstring: Write a DISCOVER or REQUEST of DHCP_REQUEST_LEN bytes. want and server may be null.
- `dhcp_parse` (function) `headers/dhcp_msg.h:115` `static inline int dhcp_parse(const unsigned char *p, unsigned len, unsigned int xid,
            ...` -- Docstring: Read a reply to transaction xid of machine mac.

## headers/driver.h
Imported by: `arch/common/devices.c`, `drivers/ahci.c`, `drivers/block.c`, `drivers/driver.c`, `drivers/ide.c`, `drivers/nvme.c`, `drivers/pcspk.c`, `drivers/sb16.c`, `drivers/usbblk.c`, `drivers/virtio_blk.c`, `kernel/syscalls.c`, `tests/test_driver.c`, `tests/test_usbblk.c`
- `device_register` (function) `headers/driver.h:56` `int device_register(device_t *dev);`
- `device_find` (function) `headers/driver.h:57` `device_t *device_find(const char *name);`
- `device_find_by_type` (function) `headers/driver.h:58` `device_t *device_find_by_type(int type);`
- `device_count` (function) `headers/driver.h:59` `int device_count(void);`
- `device_reset` (function) `headers/driver.h:60` `void device_reset(void);`

## headers/drivers/ahci.h
Imported by: `arch/common/absent.c`, `drivers/ahci.c`, `drivers/block.c`, `kernel.c`, `kernel/shell.c`
- `ahci_init` (function) `headers/drivers/ahci.h:16` `int ahci_init(void);` -- Docstring: Probe PCI for an AHCI function and bring up the first ATA disk.
- `ahci_present` (function) `headers/drivers/ahci.h:19` `int ahci_present(void);` -- Docstring: Probe PCI for an AHCI function and bring up the first ATA disk.
- `ahci_version` (function) `headers/drivers/ahci.h:22` `unsigned ahci_version(void);` -- Docstring: Probe PCI for an AHCI function and bring up the first ATA disk.
- `ahci_port` (function) `headers/drivers/ahci.h:25` `int ahci_port(void);` -- Docstring: Probe PCI for an AHCI function and bring up the first ATA disk.
- `ahci_ports_implemented` (function) `headers/drivers/ahci.h:28` `unsigned ahci_ports_implemented(void);` -- disk.
- `ahci_note` (function) `headers/drivers/ahci.h:31` `const char *ahci_note(void);` -- /** Docstring: True once ahci_init brought a disk up. int ahci_present(void); /** Docstring: HBA version register...
- `ahci_sectors` (function) `headers/drivers/ahci.h:34` `unsigned long ahci_sectors(void);` -- /** Docstring: HBA version register (major in bits 31:16, minor 15:0). unsigned ahci_version(void); /** Docstring...
- `ahci_read_sectors` (function) `headers/drivers/ahci.h:40` `int ahci_read_sectors(unsigned lba, unsigned count, void *buf);` -- Docstring: Read count sectors starting at lba into buf.
- `ahci_write_sectors` (function) `headers/drivers/ahci.h:45` `int ahci_write_sectors(unsigned lba, unsigned count, const void *buf);` -- Docstring: Write count sectors starting at lba from buf, followed by FLUSH CACHE EXT so the data survives a power cut.
- `ahci_register_device` (function) `headers/drivers/ahci.h:48` `void ahci_register_device(void);` -- Docstring: Write count sectors starting at lba from buf, followed by FLUSH CACHE EXT so the data survives a power cut.

## headers/drivers/bochs_vbe.h
Imported by: `arch/common/absent.c`, `arch/x86/bochs_vbe.c`, `kernel/vga_fb.c`
- `bochs_vbe_present` (function) `headers/drivers/bochs_vbe.h:6` `int bochs_vbe_present(void);` -- /** Docstring: bochs_vbe.h - DISPI mode setting (QEMU, Bochs, VirtualBox). #ifndef BOCHS_VBE_H #define BOCHS_VBE_H...
- `bochs_vbe_set` (function) `headers/drivers/bochs_vbe.h:9` `int bochs_vbe_set(int w, int h, int *pitch);` -- Docstring: Switch to w x h at 32 bits.

## headers/drivers/intel_nic.h
Imported by: `drivers/intel_nic.c`, `net/net.c`
- `intel_nic_init` (function) `headers/drivers/intel_nic.h:11` `int intel_nic_init(void);` -- Docstring: Find a supported card and bring one queue each way up.
- `intel_nic_send` (function) `headers/drivers/intel_nic.h:14` `int intel_nic_send(const unsigned char *frame, unsigned len);` -- Docstring: Send one frame, padded to the Ethernet minimum.
- `intel_nic_poll` (function) `headers/drivers/intel_nic.h:15` `void intel_nic_poll(void);`
- `intel_nic_get_mac` (function) `headers/drivers/intel_nic.h:16` `void intel_nic_get_mac(unsigned char out[6]);`
- `intel_nic_counters` (function) `headers/drivers/intel_nic.h:17` `void intel_nic_counters(unsigned int *tx_frames, unsigned int *rx_frames);`
- `intel_nic_link_up` (function) `headers/drivers/intel_nic.h:19` `int intel_nic_link_up(void);` -- Docstring: Send one frame, padded to the Ethernet minimum.
- `intel_nic_describe` (function) `headers/drivers/intel_nic.h:21` `void intel_nic_describe(void);` -- Docstring: Send one frame, padded to the Ethernet minimum.


Next: [API_p5.md](API_p5.md)

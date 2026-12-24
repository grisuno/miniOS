# API (page 4 of 25)
Previous: [API_p3.md](API_p3.md)

## fs/vfs.c
Depends on: `headers/ext4.h`, `headers/fat32.h`, `headers/minifs.h`, `headers/perm.h`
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
Depends on: `headers/arch/mmio.h`, `headers/drivers/ps2_regs.h`
Imported by: `headers/arch/hal_io.h`
- `hal_mmio_wmb` (function) `headers/arch/arm64/hal_io.h:14` `static inline void hal_mmio_wmb(void)` -- Docstring: AArch64 device access: register loads and stores plus barriers.
- `hal_mmio_rmb` (function) `headers/arch/arm64/hal_io.h:19` `static inline void hal_mmio_rmb(void)` -- zero, which every status register reads as "nothing pending".  #ifndef ARCH_ARM64_HAL_IO_H #define...
- `hal_mmio_mb` (function) `headers/arch/arm64/hal_io.h:24` `static inline void hal_mmio_mb(void)` -- #include "drivers/ps2_regs.h" #include "arch/mmio.h" /** Docstring: Orders prior stores before later stores, memory...
- `hal_outb` (function) `headers/arch/arm64/hal_io.h:28` `static inline void hal_outb(unsigned short port, unsigned char val)`
- `hal_inb` (function) `headers/arch/arm64/hal_io.h:33` `static inline unsigned char hal_inb(unsigned short port)`

## headers/arch/arm64/platform.h
Imported by: `headers/arch/platform.h`
- `arch_ram_top` (function) `headers/arch/arm64/platform.h:24` `unsigned long arch_ram_top(void);` -- /** Docstring: Name reported by minifetch and uname. #define ARCH_NAME "arm64" #define ARCH_TEXT_CELLS (80 * 25) /**...
- `arch_text_cursor_move` (function) `headers/arch/arm64/platform.h:26` `static inline void arch_text_cursor_move(unsigned short pos)`
- `arch_text_cursor_show` (function) `headers/arch/arm64/platform.h:30` `static inline void arch_text_cursor_show(int on)`
- `arch_palette_read` (function) `headers/arch/arm64/platform.h:35` `static inline void arch_palette_read(unsigned char pal[768])` -- #define ARCH_HEAP_BASE ((unsigned long)arm64_heap_start) /** Docstring: End of the RAM bank the kernel runs in...
- `arch_palette_write` (function) `headers/arch/arm64/platform.h:41` `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)` -- (void)pos; } static inline void arch_text_cursor_show(int on) { (void)on; } /** Docstring: No indexed display mode...
- `arch_copy_bytes` (function) `headers/arch/arm64/platform.h:50` `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` -- Docstring: Copy n bytes between areas that do not overlap, 16 at a time when both are aligned: the display memory...
- `arch_fill_quads` (function) `headers/arch/arm64/platform.h:73` `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)` -- Docstring: Store q copies of a 64-bit pattern; returns the end.

## headers/arch/mmio.h
Imported by: `headers/arch/arm64/hal_io.h`, `headers/arch/x86/hal_io.h`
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
- `arch_percpu_self` (function) `headers/arch/x86/cpu_ops.h:50` `static inline unsigned long arch_percpu_self(void)` -- Docstring: Read the per-CPU base word: the first qword at the GS base, * which the scheduler sets to a self-pointer...
- `arch_cycle_counter` (function) `headers/arch/x86/cpu_ops.h:57` `static inline unsigned long arch_cycle_counter(void)` -- Docstring: Read the per-CPU base word: the first qword at the GS base, * which the scheduler sets to a self-pointer...
- `arch_halt` (function) `headers/arch/x86/cpu_ops.h:64` `static inline void arch_halt(void)` -- static inline unsigned long arch_percpu_self(void) { unsigned long val; __asm__ volatile("mov %%gs:0, %0"...
- `arch_stack_pointer` (function) `headers/arch/x86/cpu_ops.h:69` `static inline unsigned long arch_stack_pointer(void)` -- /** Docstring: Read the free-running cycle counter (the TSC). static inline unsigned long arch_cycle_counter(void) {...
- `arch_fpu_save` (function) `headers/arch/x86/cpu_ops.h:76` `static inline void arch_fpu_save(void *area)` -- /** Docstring: Stop this CPU until the next interrupt. static inline void arch_halt(void) { __asm__ volatile("hlt")...
- `arch_fpu_restore` (function) `headers/arch/x86/cpu_ops.h:81` `static inline void arch_fpu_restore(const void *area)` -- /** Docstring: Return the current stack pointer. static inline unsigned long arch_stack_pointer(void) { unsigned...
- `arch_program_counter` (function) `headers/arch/x86/cpu_ops.h:86` `static inline unsigned long arch_program_counter(void)` -- return sp; } /** Docstring: Save the FPU/SSE state into a 512-byte, 16-byte aligned area. static inline void...
- `arch_cpu_nop` (function) `headers/arch/x86/cpu_ops.h:93` `static inline void arch_cpu_nop(void)` -- /** Docstring: Restore the FPU/SSE state from an area written by arch_fpu_save. static inline void...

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
Imported by: `arch/arm64/main.c`, `drivers/block.c`, `fs/ext4.c`, `fs/fat32.c`, `fs/fsimg.c`, `fs/minifs.c`, `kernel.c`, `kernel/mm/swap.c`, `kernel/syscalls.c`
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
Imported by: `arch/arm64/devices.c`, `drivers/ahci.c`, `drivers/block.c`, `drivers/driver.c`, `drivers/ide.c`, `drivers/nvme.c`, `drivers/pcspk.c`, `drivers/sb16.c`, `drivers/usbblk.c`, `drivers/virtio_blk.c`, `kernel/syscalls.c`, `tests/test_driver.c`, `tests/test_usbblk.c`
- `device_register` (function) `headers/driver.h:56` `int device_register(device_t *dev);`
- `device_find` (function) `headers/driver.h:57` `device_t *device_find(const char *name);`
- `device_find_by_type` (function) `headers/driver.h:58` `device_t *device_find_by_type(int type);`
- `device_count` (function) `headers/driver.h:59` `int device_count(void);`
- `device_reset` (function) `headers/driver.h:60` `void device_reset(void);`

## headers/drivers/ahci.h
Imported by: `arch/arm64/absent.c`, `drivers/ahci.c`, `drivers/block.c`, `kernel.c`, `kernel/shell.c`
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
Imported by: `arch/arm64/absent.c`, `arch/x86/bochs_vbe.c`, `kernel/vga_fb.c`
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

## headers/drivers/kbd.h
Imported by: `arch/arm64/devices.c`, `arch/arm64/task.c`, `arch/arm64/user.c`, `drivers/kbd.c`, `drivers/usbhid.c`, `kernel/console_in.c`, `kernel/exec.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `kernel/vga_fb.c`
- `kbd_available` (function) `headers/drivers/kbd.h:9` `int kbd_available(void);`
- `kbd_read` (function) `headers/drivers/kbd.h:10` `int kbd_read(void);`
- `kbd_feed_scancode` (function) `headers/drivers/kbd.h:11` `int kbd_feed_scancode(unsigned char sc);`
- `kbd_reset_for_shell` (function) `headers/drivers/kbd.h:12` `void kbd_reset_for_shell(void);`
- `kbd_get_layout` (function) `headers/drivers/kbd.h:15` `int kbd_get_layout(void);` -- Keyboard layout: US qwerty (default) or Spanish (Spain) qwerty.
- `kbd_set_layout` (function) `headers/drivers/kbd.h:16` `void kbd_set_layout(int layout);`
- `kbd_toggle_layout` (function) `headers/drivers/kbd.h:17` `void kbd_toggle_layout(void);`
- `kbd_q_empty` (function) `headers/drivers/kbd.h:27` `int kbd_q_empty(void);` -- Printable test for console input: ASCII 32..126 plus Latin-1 160..255 (the ES layout emits single-byte Latin-1 for ñ...
- `kbd_q_pop` (function) `headers/drivers/kbd.h:28` `int kbd_q_pop(void);`
- `kbd_q_push` (function) `headers/drivers/kbd.h:29` `void kbd_q_push(unsigned char c);`
- `kbd_drop_counts` (function) `headers/drivers/kbd.h:32` `void kbd_drop_counts(unsigned long *cooked, unsigned long *raw);` -- Printable test for console input: ASCII 32..126 plus Latin-1 160..255 (the ES layout emits single-byte Latin-1 for ñ...
- `kbd_raw_mode_get` (function) `headers/drivers/kbd.h:35` `int kbd_raw_mode_get(void);` -- DEL (127) and the C1 controls (128..159) are never input. static inline int kbd_is_printable(int c) { return (c >=...
- `kbd_raw_mode_set` (function) `headers/drivers/kbd.h:36` `void kbd_raw_mode_set(int on);`
- `kbd_raw_empty` (function) `headers/drivers/kbd.h:37` `int kbd_raw_empty(void);`
- `kbd_raw_pop` (function) `headers/drivers/kbd.h:38` `int kbd_raw_pop(void);`
- `kbd_raw_push_byte` (function) `headers/drivers/kbd.h:39` `void kbd_raw_push_byte(unsigned char c);`
- `kbd_e0_get` (function) `headers/drivers/kbd.h:40` `int kbd_e0_get(void);`
- `kbd_e0_set` (function) `headers/drivers/kbd.h:41` `void kbd_e0_set(int v);`
- `kbd_flush_all` (function) `headers/drivers/kbd.h:42` `void kbd_flush_all(void);`
- `kbd_raw_flush` (function) `headers/drivers/kbd.h:43` `void kbd_raw_flush(void);`
- `kbd_sys_raw_filter` (function) `headers/drivers/kbd.h:50` `int kbd_sys_raw_filter(unsigned char sc);` -- Raw-path WM filter for the SYS_KBD direct-port read (DOOM/Quake/Nuklear read scancodes one byte per syscall...

## headers/drivers/modifiers.h
Imported by: `drivers/kbd.c`, `drivers/usbhid.c`, `headers/wm_events.h`, `tests/test_modifiers.c`
- `modifiers_init` (function) `headers/drivers/modifiers.h:37` `static inline void modifiers_init(modifier_state_t *st)` -- int ctrl_r; int alt_l; int alt_r; int super_l; int super_r; } modifier_keys_t; #define MOD_SHIFT (1 << 0) #define...
- `modifiers_update` (function) `headers/drivers/modifiers.h:54` `static inline int modifiers_update(const modifier_keys_t *keys,
                                 ...` -- Docstring: Track one make or break code, 1 when consumed.
- `modifiers_match` (function) `headers/drivers/modifiers.h:92` `static inline int modifiers_match(const modifier_state_t *st, int mask)` -- return 1; } if (code == keys->alt_r) { st->altgr = pressed; return 1; } if (code == keys->super_l || code ==...

## headers/drivers/mouse.h
Imported by: `drivers/mouse.c`, `kernel/sched.c`
- `mouse_hw_init` (function) `headers/drivers/mouse.h:11` `void mouse_hw_init(void);` -- Docstring: mouse.h -- boundary of the PS/2 mouse device driver (drivers/mouse.c).
- `mouse_disable` (function) `headers/drivers/mouse.h:14` `void mouse_disable(void);` -- Docstring: mouse.h -- boundary of the PS/2 mouse device driver (drivers/mouse.c).
- `mouse_enable` (function) `headers/drivers/mouse.h:17` `void mouse_enable(void);` -- Docstring: mouse.h -- boundary of the PS/2 mouse device driver (drivers/mouse.c).

## headers/drivers/nvme.h
Imported by: `arch/arm64/absent.c`, `drivers/block.c`, `drivers/nvme.c`, `kernel/shell.c`
- `nvme_init` (function) `headers/drivers/nvme.h:4` `int nvme_init(void);`
- `nvme_present` (function) `headers/drivers/nvme.h:5` `int nvme_present(void);`
- `nvme_version` (function) `headers/drivers/nvme.h:6` `unsigned nvme_version(void);`
- `nvme_note` (function) `headers/drivers/nvme.h:7` `const char *nvme_note(void);`
- `nvme_sectors` (function) `headers/drivers/nvme.h:8` `unsigned long nvme_sectors(void);`
- `nvme_read_sectors` (function) `headers/drivers/nvme.h:11` `int nvme_read_sectors(unsigned lba, unsigned count, void *buf);` -- Docstring: Any count is accepted and split into device commands.
- `nvme_write_sectors` (function) `headers/drivers/nvme.h:14` `int nvme_write_sectors(unsigned lba, unsigned count, const void *buf);` -- Docstring: Same contract; ends with FLUSH so the data survives a power * cut.
- `nvme_register_device` (function) `headers/drivers/nvme.h:16` `void nvme_register_device(void);` -- Docstring: Same contract; ends with FLUSH so the data survives a power * cut. int nvme_write_sectors(unsigned lba...

## headers/drivers/pci.h
Imported by: `drivers/ahci.c`, `drivers/ide.c`, `drivers/intel_nic.c`, `drivers/nvme.c`, `drivers/virtio_blk.c`, `drivers/virtio_net.c`, `drivers/xhci.c`, `net/rtl8139.c`, `tests/test_pci.c`
- `pci_cfg_read` (function) `headers/drivers/pci.h:80` `static inline unsigned pci_cfg_read(unsigned bus, unsigned dev,
        unsigned func, unsigned r...` -- Docstring: Read one config dword.
- `pci_cfg_write` (function) `headers/drivers/pci.h:90` `static inline void pci_cfg_write(unsigned bus, unsigned dev,
        unsigned func, unsigned reg,...` -- Docstring: Read one config dword.
- `pci_cfg_read8` (function) `headers/drivers/pci.h:100` `static inline unsigned char pci_cfg_read8(unsigned bus, unsigned dev,
        unsigned func, unsi...` -- Docstring: Read a config byte.
- `pci_cfg_write8` (function) `headers/drivers/pci.h:109` `static inline void pci_cfg_write8(unsigned bus, unsigned dev,
        unsigned func, unsigned reg...` -- Docstring: Read a config byte.
- `pci_present` (function) `headers/drivers/pci.h:122` `static inline int pci_present(unsigned bus, unsigned dev, unsigned func,
        void (*outl)(uns...` -- Docstring: True when a function is populated.
- `xHCI` (function) `headers/drivers/pci.h:134` `* base class: an xHCI (0x0C/0x03/0x30) would look for class 0x03, and a PCI
 * bridge (0x06/0x04)...`
- `pci_is_multifunction` (function) `headers/drivers/pci.h:156` `static inline int pci_is_multifunction(unsigned bus, unsigned dev,
        void (*outl)(unsigned ...` -- Docstring: True when a function advertises more than one function in its slot, so the walk must visit every function...
- `pci_find` (function) `headers/drivers/pci.h:170` `static inline int pci_find(unsigned vendor, unsigned device,
        unsigned (*inl)(unsigned sho...` -- Docstring: Find a device by vendor/device ID on bus 0.
- `number` (function) `headers/drivers/pci.h:186` `* bus number (a bridge on any function, since PCIe root ports are functions
 * of one multifuncti...`
- `pci_find_class` (function) `headers/drivers/pci.h:255` `static inline int pci_find_class(pci_bdf_t *out,
        unsigned cls, unsigned subclass, unsigne...` -- PCI_REG_BRIDGE_SECONDARY, outl, inl); if (sec != 0u && sec < PCI_MAX_BUS && !(seen[sec >> 6] & (1ULL << (sec &...
- `pci_bar_count` (function) `headers/drivers/pci.h:263` `static inline unsigned pci_bar_count(unsigned bus, unsigned dev, unsigned func,
        void (*ou...` -- if (!progress) break; } return 0; } /** Docstring: The first match of pci_find_class_nth. static inline int...
- `pci_bar_is_io` (function) `headers/drivers/pci.h:278` `static inline int pci_bar_is_io(unsigned bus, unsigned dev, unsigned func,
        unsigned bar,
...` -- void (*outl)(unsigned short, unsigned), unsigned (*inl)(unsigned short)) { unsigned n = 0; while (n <...
- `pci_bar_is_64bit` (function) `headers/drivers/pci.h:289` `static inline int pci_bar_is_64bit(unsigned bus, unsigned dev, unsigned func,
        unsigned ba...` -- Docstring: True when a BAR is a 64-bit memory BAR, so its high dword is * the next BAR slot and must be programmed...
- `pci_bar_ctz32` (function) `headers/drivers/pci.h:299` `static inline unsigned pci_bar_ctz32(unsigned val)` -- Docstring: True when a BAR is a 64-bit memory BAR, so its high dword is * the next BAR slot and must be programmed...
- `pci_bar_size_from_mask` (function) `headers/drivers/pci.h:330` `static inline unsigned long long pci_bar_size_from_mask(unsigned long long mask)` -- A BAR that fits below 4 GB has its unimplemented lines in the low half and an all-ones high half.
- `pci_bar_size` (function) `headers/drivers/pci.h:361` `static inline unsigned long long pci_bar_size(unsigned bus, unsigned dev,
        unsigned func, ...` -- The mask is what proves the region is big enough; a size is never assumed from a spec table because a wrong answer...
- `pci_bar_relocate` (function) `headers/drivers/pci.h:397` `static inline int pci_bar_relocate(unsigned bus, unsigned dev, unsigned func,
        unsigned ba...` -- Docstring: Program a memory BAR with a physical base address.
- `pci_bar_base` (function) `headers/drivers/pci.h:421` `static inline unsigned long long pci_bar_base(unsigned bus, unsigned dev,
        unsigned func, ...` -- Docstring: Physical base a memory BAR is programmed with, read back from the device.
- `pci_bar_restore` (function) `headers/drivers/pci.h:439` `static inline void pci_bar_restore(unsigned bus, unsigned dev,
        unsigned func, unsigned ba...` -- Docstring: Restore a BAR pair to previously saved raw values.

## headers/drivers/usbblk.h
Imported by: `arch/arm64/absent.c`, `drivers/block.c`, `drivers/usbblk.c`, `kernel.c`, `kernel/shell.c`, `tests/test_usbblk.c`
- `ubk_init` (function) `headers/drivers/usbblk.h:21` `int ubk_init(void);` -- Docstring: Bring up mass storage on every enumerated device.
- `ubk_present` (function) `headers/drivers/usbblk.h:24` `int ubk_present(void);` -- Docstring: Bring up mass storage on every enumerated device.
- `ubk_sectors` (function) `headers/drivers/usbblk.h:27` `unsigned long ubk_sectors(void);` -- Docstring: Bring up mass storage on every enumerated device.
- `ubk_read_sectors` (function) `headers/drivers/usbblk.h:32` `int ubk_read_sectors(unsigned long lba, unsigned count, void *buf);` -- Docstring: Read or write whole 512-byte sectors.
- `ubk_write_sectors` (function) `headers/drivers/usbblk.h:33` `int ubk_write_sectors(unsigned long lba, unsigned count, const void *buf);`
- `ubk_counters` (function) `headers/drivers/usbblk.h:46` `void ubk_counters(ubk_counters_t *out);` -- Docstring: Counters, so a disk that is absent is distinguishable from a * driver that is broken. typedef struct {...
- `ubk_build_cbw` (function) `headers/drivers/usbblk.h:52` `void ubk_build_cbw(unsigned char *out, unsigned tag, unsigned long lba, unsigned blocks, int read, int data_len);` -- Docstring: Build a Command Block Wrapper into out, which must have room for UBK_CBW_LEN bytes.
- `ubk_check_csw` (function) `headers/drivers/usbblk.h:60` `int ubk_check_csw(const unsigned char *csw, unsigned tag, unsigned expect_len);` -- Docstring: Check a Command Status Wrapper.

## headers/drivers/usbhid.h
Imported by: `arch/arm64/absent.c`, `drivers/usbhid.c`, `kernel.c`, `kernel/console_in.c`, `kernel/shell.c`, `tests/test_usbhid.c`
- `usbhid_init` (function) `headers/drivers/usbhid.h:60` `int usbhid_init(void);` -- Docstring: Bring up HID on every enumerated device and report what was found.
- `usbhid_poll_keyboard` (function) `headers/drivers/usbhid.h:64` `int usbhid_poll_keyboard(void);` -- Docstring: Service the interrupt endpoint of a claimed keyboard.
- `usbhid_poll_mouse` (function) `headers/drivers/usbhid.h:68` `int usbhid_poll_mouse(void);` -- Docstring: Service the interrupt endpoint of a claimed mouse.
- `usbhid_poll` (function) `headers/drivers/usbhid.h:71` `int usbhid_poll(void);` -- Docstring: Service the interrupt endpoint of a claimed mouse.
- `usbhid_keyboard_present` (function) `headers/drivers/usbhid.h:76` `int usbhid_keyboard_present(void);` -- Docstring: True when a USB keyboard is driving the input path, so the keyboard driver can skip the PS/2 port instead...
- `usbhid_mouse_present` (function) `headers/drivers/usbhid.h:79` `int usbhid_mouse_present(void);` -- Docstring: True when a USB keyboard is driving the input path, so the keyboard driver can skip the PS/2 port instead...
- `usbhid_press_kbd_report` (function) `headers/drivers/usbhid.h:84` `int usbhid_press_kbd_report(const unsigned char report[HID_KBD_REPORT_LEN]);` -- Docstring: Feed a boot keyboard report through the differ, for the host test and the in-OS self test.
- `usbhid_kbd_scancodes` (function) `headers/drivers/usbhid.h:94` `int usbhid_kbd_scancodes(const unsigned char prev[HID_KBD_REPORT_LEN], const unsigned char cur[HID_KBD_REPORT_LEN]...` -- Docstring: Set-1 scancode stream for one keyboard report transition.
- `usbhid_mouse_decode` (function) `headers/drivers/usbhid.h:102` `void usbhid_mouse_decode(const unsigned char prev[HID_MOUSE_REPORT_LEN], const unsigned char...` -- Docstring: Decode one boot mouse report transition into screen-space motion, buttons and wheel.
- `usbhid_counters` (function) `headers/drivers/usbhid.h:116` `void usbhid_counters(usbhid_counters_t *out);` -- Docstring: Counters, so a device that is absent is distinguishable from a * driver that is broken. typedef struct {...
- `usbhid_set1_from_usage` (function) `headers/drivers/usbhid.h:127` `int usbhid_set1_from_usage(unsigned usage, unsigned char *sc, int *e0);` -- Docstring: Translate a HID usage code to its PS/2 set-1 make code and whether it needs the 0xE0 prefix.

## headers/drivers/virtio_blk.h
Imported by: `arch/arm64/devices.c`, `drivers/block.c`, `drivers/virtio_blk.c`, `kernel.c`, `kernel/shell.c`
- `vblk_init` (function) `headers/drivers/virtio_blk.h:11` `int vblk_init(void);`
- `vblk_present` (function) `headers/drivers/virtio_blk.h:12` `int vblk_present(void);`
- `vblk_sectors` (function) `headers/drivers/virtio_blk.h:13` `unsigned long vblk_sectors(void);`
- `vblk_read_sectors` (function) `headers/drivers/virtio_blk.h:14` `int vblk_read_sectors(unsigned lba, unsigned count, void *buf);`
- `vblk_write_sectors` (function) `headers/drivers/virtio_blk.h:15` `int vblk_write_sectors(unsigned lba, unsigned count, const void *buf);`
- `vblk_register_device` (function) `headers/drivers/virtio_blk.h:18` `void vblk_register_device(void);` -- sector contract: probe once, then read/write 512-byte sectors by LBA.

## headers/drivers/virtio_mmio.h
Imported by: `arch/arm64/devices.c`, `arch/arm64/net_mmio.c`, `drivers/virtio_mmio.c`
- `vmmio_open` (function) `headers/drivers/virtio_mmio.h:47` `int vmmio_open(vmmio_t *v, unsigned long base, unsigned device_id, unsigned want, unsigned num);` -- Docstring: Reset the device behind base and claim it when its type is device_id, accepting the offered subset of the...
- `vmmio_queue` (function) `headers/drivers/virtio_mmio.h:50` `int vmmio_queue(vmmio_t *v, unsigned index, unsigned num);` -- Docstring: Reset the device behind base and claim it when its type is device_id, accepting the offered subset of the...
- `vmmio_start` (function) `headers/drivers/virtio_mmio.h:53` `void vmmio_start(const vmmio_t *v);` -- Docstring: Reset the device behind base and claim it when its type is device_id, accepting the offered subset of the...
- `vmmio_submit` (function) `headers/drivers/virtio_mmio.h:56` `void vmmio_submit(vmmio_t *v, unsigned short head);` -- Docstring: Reset the device behind base and claim it when its type is device_id, accepting the offered subset of the...
- `vmmio_take` (function) `headers/drivers/virtio_mmio.h:59` `int vmmio_take(vmmio_t *v, unsigned *head, unsigned *len);` -- Sets up queue 0 with up to num entries.
- `vmmio_config32` (function) `headers/drivers/virtio_mmio.h:62` `unsigned vmmio_config32(const vmmio_t *v, unsigned off);` -- /** Docstring: Give v (a copy of an opened device) queue index.

## headers/drivers/virtio_net.h
Imported by: `arch/arm64/net_mmio.c`, `drivers/virtio_net.c`, `kernel/shell.c`, `net/net.c`
- `vnet_init` (function) `headers/drivers/virtio_net.h:16` `int vnet_init(void);` -- Docstring: Probe PCI for a virtio-net device and bring both queues up.
- `vnet_present` (function) `headers/drivers/virtio_net.h:19` `int vnet_present(void);` -- Docstring: Probe PCI for a virtio-net device and bring both queues up.
- `failure` (function) `headers/drivers/virtio_net.h:22` `* 0 on failure (no device, oversize, or TX deadline expiry). Pads * short frames to 60 bytes like the rtl8139 path....`
- `vnet_poll` (function) `headers/drivers/virtio_net.h:28` `void vnet_poll(void);` -- Docstring: Drain completed RX buffers into net_rx_handle_frame, * reposting every descriptor.
- `vnet_get_mac` (function) `headers/drivers/virtio_net.h:31` `void vnet_get_mac(unsigned char out[6]);` -- Docstring: Drain completed RX buffers into net_rx_handle_frame, * reposting every descriptor.
- `vnet_iobase` (function) `headers/drivers/virtio_net.h:34` `unsigned short vnet_iobase(void);` -- Docstring: Drain completed RX buffers into net_rx_handle_frame, * reposting every descriptor.
- `vnet_counters` (function) `headers/drivers/virtio_net.h:37` `void vnet_counters(unsigned int *tx_frames, unsigned int *rx_frames);` -- Docstring: Drain completed RX buffers into net_rx_handle_frame, * reposting every descriptor.
- `vnet_link_up` (function) `headers/drivers/virtio_net.h:40` `int vnet_link_up(void);` -- Docstring: Drain completed RX buffers into net_rx_handle_frame, * reposting every descriptor.


Next: [API_p5.md](API_p5.md)

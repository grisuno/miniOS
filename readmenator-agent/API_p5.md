# API (page 5 of 25)
Previous: [API_p4.md](API_p4.md)

## headers/drivers/xhci.h
Imported by: `arch/arm64/absent.c`, `drivers/usbblk.c`, `drivers/usbhid.c`, `drivers/xhci.c`, `kernel.c`, `kernel/console_in.c`, `kernel/sched.c`, `kernel/shell.c`, `tests/test_xhci.c`
- `xhc_init` (function) `headers/drivers/xhci.h:140` `int xhc_init(void);` -- Docstring: Bring up the first xHCI controller found.
- `xhc_poll` (function) `headers/drivers/xhci.h:146` `int xhc_poll(void);` -- Docstring: Service the event ring.
- `xhc_port_count` (function) `headers/drivers/xhci.h:150` `int xhc_port_count(void);` -- Docstring: Number of root ports the controller reports, bounded by * XHC_MAX_PORTS.
- `xhc_port_state` (function) `headers/drivers/xhci.h:154` `int xhc_port_state(int port, xhc_port_t *out);` -- Docstring: Read a root port's live state.
- `xhc_port_reset` (function) `headers/drivers/xhci.h:159` `int xhc_port_reset(int port);` -- Docstring: Reset a port and wait for the device on it to be addressable.
- `xhc_enumerate` (function) `headers/drivers/xhci.h:165` `int xhc_enumerate(int port);` -- Docstring: Reset, address, describe and register the device on a port.
- `xhc_enumerate_all` (function) `headers/drivers/xhci.h:169` `int xhc_enumerate_all(void);` -- Docstring: Enumerate every port that has something attached.
- `xhc_device_count` (function) `headers/drivers/xhci.h:172` `int xhc_device_count(void);` -- Docstring: Enumerate every port that has something attached.
- `xhc_device_info` (function) `headers/drivers/xhci.h:175` `int xhc_device_info(int index, xhc_dev_t *out);` -- Docstring: Enumerate every port that has something attached.
- `xhc_open_interface` (function) `headers/drivers/xhci.h:186` `int xhc_open_interface(int index, unsigned cls, unsigned sub, unsigned proto, xhc_iface_t *out);` -- Docstring: Find an interface of an enumerated device by class triple and copy out its endpoints.
- `xhc_control` (function) `headers/drivers/xhci.h:193` `int xhc_control(int index, const unsigned char setup[8], void *data, unsigned len, int host_to_device);` -- Docstring: Issue a control transfer on the control endpoint of a device. setup is the eight setup bytes, already...
- `xhc_configure_endpoint` (function) `headers/drivers/xhci.h:200` `int xhc_configure_endpoint(int index, int ep_index, int ep_addr, int ep_type, int max_packet, int mult, int...` -- Docstring: Configure one non-control endpoint and give it a transfer ring. ep_index is the endpoint context index...
- `xhc_transfer` (function) `headers/drivers/xhci.h:211` `int xhc_transfer(int index, int ep_index, void *buf, unsigned len, int *got);` -- Docstring: Move data on a configured endpoint and wait for its transfer event. len must be exactly what the...
- `xhc_reset_endpoint` (function) `headers/drivers/xhci.h:216` `int xhc_reset_endpoint(int index, int ep_index);` -- Docstring: Stop, reset and re-point one endpoint's transfer ring after a stall or a timeout, so Bulk-Only recovery...
- `xhc_transfer_async` (function) `headers/drivers/xhci.h:220` `int xhc_transfer_async(int index, int ep_index, void *buf, unsigned len);` -- Docstring: Post one endpoint transfer without waiting.
- `xhc_poll_token_limit` (function) `headers/drivers/xhci.h:225` `int xhc_poll_token_limit(int token, unsigned budget_ms);` -- Docstring: Non-blocking completion check: 1 on success, -1 on a failed completion, -2 past the transfer budget, 0...
- `xhc_poll_token` (function) `headers/drivers/xhci.h:226` `int xhc_poll_token(int token);`
- `xhc_counters` (function) `headers/drivers/xhci.h:229` `void xhc_counters(xhc_counters_t *out);` -- Docstring: Non-blocking completion check: 1 on success, -1 on a failed completion, -2 past the transfer budget, 0...
- `xhc_probe_note` (function) `headers/drivers/xhci.h:234` `const char *xhc_probe_note(void);` -- Docstring: Why the last xhc_init failed, or NULL when it succeeded.
- `xhc_info` (function) `headers/drivers/xhci.h:238` `int xhc_info(unsigned *version, unsigned *slots, unsigned *ports, unsigned *caplength);` -- Docstring: Controller version and capability-derived limits for the usb * builtin.

## headers/editor.h
Depends on: `headers/kernel.h`
Imported by: `kernel/editor.c`, `kernel/shell.c`
- `shell_cmd_edit` (function) `headers/editor.h:15` `void shell_cmd_edit(int argc, char **argv);`

## headers/ext4.h
Imported by: `fs/ext4.c`, `fs/vfs.c`, `kernel/shell.c`, `tests/test_ext4.c`
- `ext4_list` (function) `headers/ext4.h:37` `int ext4_list(const char *imgpath, const char *dirpath, char names[][EXT4_NAME_MAX + 1], int *isdir, int cap);` -- List one directory: names (dirs with trailing '/') up to cap. * Returns the entry count, or -1 when the image, path...
- `ext4_vfs_open` (function) `headers/ext4.h:42` `int ext4_vfs_open(const char *path, int mode, void **handle);` -- VFS verbs: open "imgpath:extpath" (first ':' splits), read, close, * fstat.
- `ext4_vfs_read` (function) `headers/ext4.h:43` `int ext4_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len);`
- `ext4_vfs_write` (function) `headers/ext4.h:45` `int ext4_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len);`
- `ext4_vfs_close` (function) `headers/ext4.h:47` `int ext4_vfs_close(void *handle);`
- `ext4_vfs_fstat` (function) `headers/ext4.h:48` `int ext4_vfs_fstat(void *handle, unsigned long *size_out);`
- `ext4_vfs_owner` (function) `headers/ext4.h:49` `int ext4_vfs_owner(void *handle, unsigned *uid, unsigned *gid);`
- `ext4_vfs_truncate` (function) `headers/ext4.h:50` `int ext4_vfs_truncate(void *handle, unsigned long size);`
- `first` (function) `headers/ext4.h:53` `* MBR 0x83 entry first (proven by a superblock read), then a magic * scan over 2048-aligned LBAs for superfloppy...`

## headers/fat32.h
Imported by: `fs/fat32.c`, `fs/vfs.c`, `kernel/shell.c`, `tests/test_fat32.c`
- `file` (function) `headers/fat32.h:6` `* * A FAT32 disk image stored as a regular file (built on the host with * mkfs.vfat, packed into minifs.bin) is...`
- `fat32_list` (function) `headers/fat32.h:45` `int fat32_list(const char *imgpath, const char *dirpath, char names[][FAT32_NAME_MAX], int *isdir, int cap);` -- List one directory: names (dirs with trailing '/') up to cap. * Returns the entry count, or -1 when the image, path...
- `fat_dev_base` (function) `headers/fat32.h:54` `long fat_dev_base(void);` -- Locate the first FAT32 partition on the primary IDE master: a real MBR FAT32 entry first (real hardware with a...
- `fat32_vfs_open` (function) `headers/fat32.h:58` `int fat32_vfs_open(const char *path, int mode, void **handle);` -- VFS verbs: open "imgpath:fatpath" (first ':' splits), read, close, * fstat.
- `fat32_vfs_read` (function) `headers/fat32.h:59` `int fat32_vfs_read(void *handle, void *buf, unsigned long pos, unsigned long len);`
- `fat32_vfs_write` (function) `headers/fat32.h:61` `int fat32_vfs_write(void *handle, const void *buf, unsigned long pos, unsigned long len);`
- `fat32_vfs_close` (function) `headers/fat32.h:63` `int fat32_vfs_close(void *handle);`
- `fat32_vfs_fstat` (function) `headers/fat32.h:64` `int fat32_vfs_fstat(void *handle, unsigned long *size_out);`
- `fat32_vfs_truncate` (function) `headers/fat32.h:65` `int fat32_vfs_truncate(void *handle, unsigned long size);`

## headers/fdt.h
Imported by: `arch/arm64/devices.c`, `arch/arm64/main.c`, `arch/arm64/net_mmio.c`, `arch/arm64/platform.c`, `drivers/fdt.c`, `tests/test_fdt.c`
- `dependencies` (function) `headers/fdt.h:7` `* dependencies (host test: make test-fdt). */ #ifndef FDT_H #define FDT_H /** Docstring: Largest blob accepted. */...`
- `fdt_find_compatible` (function) `headers/fdt.h:22` `int fdt_find_compatible(const void *blob, const char *compatible, unsigned nth, unsigned reg_index, unsigned long...` -- Docstring: Region reg_index of the nth node whose "compatible" list holds the given string.
- `fdt_find_memory` (function) `headers/fdt.h:26` `int fdt_find_memory(const void *blob, unsigned reg_index, unsigned long *base, unsigned long *size);` -- Docstring: Region reg_index of the nth node whose "compatible" list holds the given string.
- `fdt_bootargs` (function) `headers/fdt.h:31` `unsigned fdt_bootargs(const void *blob, char *out, unsigned cap);` -- Docstring: Copy /chosen/bootargs, always terminated.

## headers/fsimg.h
Imported by: `fs/ext4.c`, `fs/fat32.c`, `fs/fsimg.c`, `tests/test_ext4.c`, `tests/test_fat32.c`
- `fsimg_open_file` (function) `headers/fsimg.h:23` `int fsimg_open_file(const char *resolved, fsimg_t *img);` -- Open a resolved path as a loopback image.
- `fsimg_open_dev` (function) `headers/fsimg.h:27` `int fsimg_open_dev(unsigned long base_lba, unsigned long nsec, fsimg_t *img);` -- Open an absolute disk region [base_lba, base_lba + nsec) as an * image.
- `fsimg_read` (function) `headers/fsimg.h:32` `int fsimg_read(const fsimg_t *img, unsigned long off, void *buf, unsigned long len);` -- Read len bytes at off into buf.
- `fsimg_split` (function) `headers/fsimg.h:40` `int fsimg_split(const char *path, char *left, unsigned llen, char *right, unsigned rlen);` -- Split "left:right" at the first ':' (image names never carry one).

## headers/futex.h
Depends on: `headers/sched.h`, `headers/spinlock.h`, `headers/sync.h`
Imported by: `arch/arm64/clone.c`, `kernel/futex.c`, `kernel/sched.c`, `kernel/syscalls.c`, `tests/test_futex.c`
- `futex_init` (function) `headers/futex.h:86` `void futex_init(void);`
- `futex_wait` (function) `headers/futex.h:87` `long futex_wait(unsigned long uaddr, int val);`
- `futex_wake` (function) `headers/futex.h:88` `long futex_wake(unsigned long uaddr, int n);`
- `futex_forget` (function) `headers/futex.h:91` `void futex_forget(int pid);` -- Unlink pid from whatever futex queue still holds it and clear its * recorded address; a no-op for a pid that is not...
- `FUTEX_CLOCK_REALTIME` (function) `headers/futex.h:96` `* FUTEX_CLOCK_REALTIME (it only selects the clock of a BITSET deadline). * Returns -1 for anything unserved...`
- `futex_linux_cmd` (function) `headers/futex.h:100` `int futex_linux_cmd(long op);` -- Decode a Linux futex(2) op to LINUX_FUTEX_WAIT/WAKE/WAIT_BITSET/ WAKE_BITSET, masking FUTEX_PRIVATE_FLAG...
- `futex_timeout_remaining_us` (function) `headers/futex.h:107` `long futex_timeout_remaining_us(int cmd, long sec, long nsec, unsigned long now_us);` -- Microseconds left before a futex timeout: relative for WAIT, absolute (against now_us on the op's clock) for...

## headers/httpd.h
Imported by: `kernel/shell.c`, `tests/test_httpd.c`
- `httpd_ctype` (function) `headers/httpd.h:28` `static inline const char *httpd_ctype(const char *path)` -- Docstring: Content type by file suffix.
- `httpd_header` (function) `headers/httpd.h:121` `static inline int httpd_header(int code, const char *reason,
        const char *ctype, unsigned ...` -- Docstring: Emit a response head into out.

## headers/ide.h
Imported by: `arch/arm64/absent.c`, `drivers/block.c`, `drivers/ide.c`, `fs/minifs.c`, `kernel.c`, `kernel/mm/swap.c`, `kernel/syscalls.c`
- `ide_init` (function) `headers/ide.h:49` `void ide_init(void);` -- #define IDE_CMD_FLUSH       0xE7    /* FLUSH CACHE /* Drive/Head register bits #define IDE_DRIVE_LBA       0x40...
- `ide_read_sectors` (function) `headers/ide.h:53` `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf);` -- Read/write sectors using 28-bit LBA. * Returns 0 on success, -1 on error.
- `ide_write_sectors` (function) `headers/ide.h:54` `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf);`
- `ide_read_sector` (function) `headers/ide.h:57` `int ide_read_sector(unsigned int lba, void *buf);` -- Read/write sectors using 28-bit LBA. * Returns 0 on success, -1 on error. int ide_read_sectors(unsigned int lba...
- `ide_write_sector` (function) `headers/ide.h:58` `int ide_write_sector(unsigned int lba, const void *buf);`
- `ide_total_sectors` (function) `headers/ide.h:61` `unsigned int ide_total_sectors(void);` -- Read/write sectors using 28-bit LBA. * Returns 0 on success, -1 on error. int ide_read_sectors(unsigned int lba...
- `ide_present` (function) `headers/ide.h:64` `int ide_present(void);` -- Read/write sectors using 28-bit LBA. * Returns 0 on success, -1 on error. int ide_read_sectors(unsigned int lba...
- `ide_register_device` (function) `headers/ide.h:68` `void ide_register_device(void);` -- Publish the Strategy ops table to the device registry (driver.h). * Called from ide_init; re-registration is a no-op...

## headers/kernel.h
Depends on: `headers/arch/platform.h`, `headers/arch/port_io.h`, `headers/ldso.h`, `headers/pipe.h`, `headers/spinlock.h`, `headers/vma.h`, `progs/minios_abi.h`
Imported by: `headers/editor.h`, `headers/shell.h`, `headers/spawn.h`, `headers/tls_port.h`
- `vga_clear` (function) `headers/kernel.h:29` `void vga_clear(void);`
- `vga_putc` (function) `headers/kernel.h:30` `void vga_putc(char c);`
- `vga_puts` (function) `headers/kernel.h:31` `void vga_puts(const char *s);`
- `vga_scroll` (function) `headers/kernel.h:32` `void vga_scroll(void);`
- `vga_set_cursor` (function) `headers/kernel.h:33` `void vga_set_cursor(int x, int y);`
- `vga_newline` (function) `headers/kernel.h:34` `void vga_newline(void);`
- `vga_cursor_enable` (function) `headers/kernel.h:35` `void vga_cursor_enable(int on);`
- `console_flush` (function) `headers/kernel.h:52` `void console_flush(int now);` -- Docstring: One whole message on the console. console_lock keeps single bytes intact; a turn keeps a kprintf or a...
- `console_turn_begin` (function) `headers/kernel.h:53` `void console_turn_begin(console_turn_t *turn);`
- `console_turn_end` (function) `headers/kernel.h:54` `void console_turn_end(const console_turn_t *turn);`
- `vga_get_x` (function) `headers/kernel.h:57` `int vga_get_x(void);` -- bytes intact; a turn keeps a kprintf or a program's write together when several CPUs or a program and the kernel...
- `vga_get_y` (function) `headers/kernel.h:58` `int vga_get_y(void);`
- `vga_set_xy` (function) `headers/kernel.h:59` `void vga_set_xy(int x, int y);`
- `vga_get_color` (function) `headers/kernel.h:60` `char vga_get_color(void);`
- `minfo_sleep_init` (function) `headers/kernel.h:65` `void minfo_sleep_init(int tick_ok);` -- MINFO sleep support (kernel/syscalls.c): timed park for ring-3 monitors. sched_init passes the tick-registration...
- `minfo_tick_wake` (function) `headers/kernel.h:66` `void minfo_tick_wake(void *ctx);`
- `sb_init` (function) `headers/kernel.h:69` `void sb_init(void);` -- MINFO sleep support (kernel/syscalls.c): timed park for ring-3 monitors. sched_init passes the tick-registration...
- `sb_capture_row0` (function) `headers/kernel.h:70` `void sb_capture_row0(void);`
- `sb_reset` (function) `headers/kernel.h:71` `void sb_reset(void);`
- `sb_get_count` (function) `headers/kernel.h:72` `int sb_get_count(void);`
- `sb_get_head` (function) `headers/kernel.h:73` `int sb_get_head(void);`
- `sb_get_char` (function) `headers/kernel.h:74` `char sb_get_char(int row, int col);`
- `serial_init` (function) `headers/kernel.h:77` `void serial_init(void);` -- monitors. sched_init passes the tick-registration result; without a * registered waker sel 6 fails closed instead of...
- `serial_putc` (function) `headers/kernel.h:78` `void serial_putc(char c);`
- `serial_puts` (function) `headers/kernel.h:79` `void serial_puts(const char *s);`
- `sc_record_dump` (function) `headers/kernel.h:80` `void sc_record_dump(int pid);`
- `serial_e_count` (function) `headers/kernel.h:81` `unsigned long serial_e_count(void);`
- `serial_available` (function) `headers/kernel.h:83` `int serial_available(void);` -- void sb_init(void); void sb_capture_row0(void); void sb_reset(void); int  sb_get_count(void); int...
- `serial_getc` (function) `headers/kernel.h:84` `int serial_getc(void);`
- `kbd_read` (function) `headers/kernel.h:122` `int kbd_read(void);`
- `kbd_available` (function) `headers/kernel.h:123` `int kbd_available(void);`
- `kbd_reset_for_shell` (function) `headers/kernel.h:124` `void kbd_reset_for_shell(void);`
- `kmalloc` (function) `headers/kernel.h:162` `void *kmalloc(unsigned long size);`
- `kfree` (function) `headers/kernel.h:164` `void kfree(void *ptr);`
- `kcalloc` (function) `headers/kernel.h:165` `void *kcalloc(unsigned long nmemb, unsigned long size);`
- `krealloc` (function) `headers/kernel.h:166` `void *krealloc(void *ptr, unsigned long size);`
- `kallocator_init` (function) `headers/kernel.h:167` `void kallocator_init(void);`
- `kmalloc_aligned` (function) `headers/kernel.h:168` `void *kmalloc_aligned(unsigned long size, unsigned long align);`
- `kmalloc_page` (function) `headers/kernel.h:170` `void *kmalloc_page(void);` -- define KMALLOC_PAGE 0x1000UL
- `kfree_aligned` (function) `headers/kernel.h:171` `void kfree_aligned(void *ptr);`
- `dlmalloc_init` (function) `headers/kernel.h:175` `void dlmalloc_init(unsigned long size);` -- dlmalloc backend (third_party/dlmalloc): an mspace rooted over the fixed * kernel heap.
- `dlmalloc_malloc` (function) `headers/kernel.h:179` `void *dlmalloc_malloc(unsigned long size);`
- `dlmalloc_memalign` (function) `headers/kernel.h:180` `void *dlmalloc_memalign(unsigned long align, unsigned long size);`
- `dlmalloc_free` (function) `headers/kernel.h:181` `void dlmalloc_free(void *ptr);`
- `dlmalloc_calloc` (function) `headers/kernel.h:182` `void *dlmalloc_calloc(unsigned long nmemb, unsigned long size);`
- `dlmalloc_realloc` (function) `headers/kernel.h:183` `void *dlmalloc_realloc(void *ptr, unsigned long size);`
- `dlmalloc_usage` (function) `headers/kernel.h:185` `void dlmalloc_usage(unsigned long *used, unsigned long *free_b, unsigned long *arena);` -- Bytes of kernel heap actually in use as the dlmalloc space: HEAP_SIZE * clamped to the RAM installed above...
- `ramdisk_init` (function) `headers/kernel.h:236` `void ramdisk_init(void);`
- `ramdisk_open` (function) `headers/kernel.h:237` `RDFile *ramdisk_open(const char *name);`
- `ramdisk_read` (function) `headers/kernel.h:238` `int ramdisk_read(RDFile *f, void *buf, unsigned offset, unsigned len);`
- `ramdisk_write` (function) `headers/kernel.h:239` `int ramdisk_write(RDFile *f, const void *buf, unsigned offset, unsigned len);`
- `ramdisk_create` (function) `headers/kernel.h:240` `RDFile *ramdisk_create(const char *name, unsigned size);`
- `ramdisk_resize` (function) `headers/kernel.h:241` `int ramdisk_resize(RDFile *f, unsigned newsize);`
- `ramdisk_delete` (function) `headers/kernel.h:242` `int ramdisk_delete(RDFile *f);`
- `RAMDISK_FNAME_LEN` (function) `headers/kernel.h:244` `* RAMDISK_FNAME_LEN (fs_resolve guarantees it);`
- `ramdisk_rename` (function) `headers/kernel.h:246` `int ramdisk_rename(const char *oldname, const char *newname);` -- Docstring: In-place rename of one ramdisk entry.
- `ramdisk_list` (function) `headers/kernel.h:247` `int ramdisk_list(RDFile **out, int max);`
- `ramdisk_setup_from` (function) `headers/kernel.h:248` `void ramdisk_setup_from(void *data, unsigned size);`
- `ramdisk_count` (function) `headers/kernel.h:249` `int ramdisk_count(void);`
- `ramdisk_file_name` (function) `headers/kernel.h:250` `const char *ramdisk_file_name(int idx);`
- `ramdisk_usage` (function) `headers/kernel.h:252` `void ramdisk_usage(unsigned *used, unsigned *cap, unsigned *max);` -- Docstring: In-place rename of one ramdisk entry.
- `fs_resolve` (function) `headers/kernel.h:260` `int fs_resolve(const char *path, char *out, unsigned cap);` -- Path resolution choke point shared by the shell builtins and the zip builtins. fs_resolve resolves a path against...
- `fs_dir_exists` (function) `headers/kernel.h:261` `int fs_dir_exists(const char *dir);`
- `fs_is_dir` (function) `headers/kernel.h:262` `int fs_is_dir(const char *resolved);`
- `vfs_register` (function) `headers/kernel.h:367` `int vfs_register(const char *prefix, const vfs_ops_t *ops, const char *driver);`
- `vfs_unregister` (function) `headers/kernel.h:368` `int vfs_unregister(const char *prefix);`
- `vfs_list` (function) `headers/kernel.h:372` `int vfs_list(char prefixes[][VFS_PREFIX_LEN], char drivers[][VFS_DRIVER_LEN], int refs[], int cap);` -- define VFS_MAX_MOUNTS 8 define VFS_PREFIX_LEN 32 define VFS_DRIVER_LEN 16
- `vfs_mount_driver` (function) `headers/kernel.h:374` `int vfs_mount_driver(const char *prefix, const char *driver);`
- `vfs_open` (function) `headers/kernel.h:375` `int vfs_open(const char *path, int mode, vfs_file_t *f);`
- `vfs_read` (function) `headers/kernel.h:376` `int vfs_read(vfs_file_t *f, void *buf, unsigned long len);`
- `vfs_write` (function) `headers/kernel.h:377` `int vfs_write(vfs_file_t *f, const void *buf, unsigned long len);`
- `vfs_close` (function) `headers/kernel.h:378` `int vfs_close(vfs_file_t *f);`
- `vfs_fstat` (function) `headers/kernel.h:379` `int vfs_fstat(vfs_file_t *f, unsigned long *size_out);`
- `vfs_owner` (function) `headers/kernel.h:380` `int vfs_owner(vfs_file_t *f, unsigned *uid, unsigned *gid);`
- `vfs_readdir` (function) `headers/kernel.h:381` `int vfs_readdir(const char *path, vfs_dirent_t *ents, int cap);`
- `vfs_init` (function) `headers/kernel.h:382` `void vfs_init(void);`
- `vfs_register_builtins` (function) `headers/kernel.h:383` `void vfs_register_builtins(void);`
- `minifs_mkdir_p` (function) `headers/kernel.h:384` `int minifs_mkdir_p(const char *resolved);`
- `kfopen` (function) `headers/kernel.h:449` `KFILE *kfopen(const char *path, const char *mode);`
- `kfopen_dir` (function) `headers/kernel.h:453` `KFILE *kfopen_dir(const char *resolved);` -- Directory handle for getdents64: kfopen refuses directories (EISDIR), so open(2) on a directory takes this path...
- `kfile_getdents64` (function) `headers/kernel.h:457` `long kfile_getdents64(KFILE *f, char *out, unsigned long cap);` -- Docstring: Fill out with Linux linux_dirent64 records from a directory handle, resuming where the last call stopped.
- `kfile_load_persistent` (function) `headers/kernel.h:458` `int kfile_load_persistent(const char *path, char *buf, unsigned cap);`
- `kfile_save_persistent` (function) `headers/kernel.h:459` `int kfile_save_persistent(const char *path, const char *tmp, const char *buf, unsigned len);`
- `kfclose` (function) `headers/kernel.h:460` `int kfclose(KFILE *f);`
- `today` (function) `headers/kernel.h:465` `* cell is correct today (single shared ET_REL window, no miniGCC * threads);`
- `fs_rename` (function) `headers/kernel.h:494` `int fs_rename(const char *oldr, const char *newr);` -- Rename one file within its filesystem; see fs/kfile.c for the contract: * 0 ok, -2 missing src, -21 directory, -17...
- `kfgetc` (function) `headers/kernel.h:495` `int kfgetc(KFILE *f);`
- `kfgets` (function) `headers/kernel.h:496` `char *kfgets(char *buf, int size, KFILE *f);`
- `kfungetc` (function) `headers/kernel.h:497` `int kfungetc(int c, KFILE *f);`
- `kfread` (function) `headers/kernel.h:498` `unsigned long kfread(void *ptr, unsigned long size, unsigned long nmemb, KFILE *f);`
- `kfwrite` (function) `headers/kernel.h:499` `unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long nmemb, KFILE *f);`
- `kfseek` (function) `headers/kernel.h:500` `int kfseek(KFILE *f, long offset, int whence);`
- `kftell` (function) `headers/kernel.h:501` `long kftell(KFILE *f);`
- `kfputs` (function) `headers/kernel.h:502` `int kfputs(const char *s, KFILE *f);`
- `kfputc` (function) `headers/kernel.h:503` `int kfputc(int c, KFILE *f);`
- `kfflush` (function) `headers/kernel.h:504` `int kfflush(KFILE *f);`
- `krewind` (function) `headers/kernel.h:505` `void krewind(KFILE *f);`
- `kfile_stdin` (function) `headers/kernel.h:510` `KFILE *kfile_stdin(void);`
- `kfile_stdout` (function) `headers/kernel.h:511` `KFILE *kfile_stdout(void);`
- `kfile_stderr` (function) `headers/kernel.h:512` `KFILE *kfile_stderr(void);`
- `kstrlen` (function) `headers/kernel.h:515` `unsigned long kstrlen(const char *s);` -- long   kftell(KFILE *f); int    kfputs(const char *s, KFILE *f); int    kfputc(int c, KFILE *f); int...
- `kstrcpy` (function) `headers/kernel.h:516` `char *kstrcpy(char *dst, const char *src);`
- `kstrncpy` (function) `headers/kernel.h:517` `char *kstrncpy(char *dst, const char *src, unsigned long n);`
- `kstrncat` (function) `headers/kernel.h:518` `char *kstrncat(char *dst, const char *src, unsigned long n);`
- `kstrcmp` (function) `headers/kernel.h:519` `int kstrcmp(const char *a, const char *b);`
- `kstrncmp` (function) `headers/kernel.h:520` `int kstrncmp(const char *a, const char *b, unsigned long n);`
- `kstrchr` (function) `headers/kernel.h:521` `char *kstrchr(const char *s, int c);`
- `kstrstr` (function) `headers/kernel.h:522` `char *kstrstr(const char *hay, const char *ndl);`
- `kmemcpy` (function) `headers/kernel.h:523` `void *kmemcpy(void *dst, const void *src, unsigned long n);`
- `kmemset` (function) `headers/kernel.h:524` `void *kmemset(void *dst, int c, unsigned long n);`
- `kmemcmp` (function) `headers/kernel.h:525` `int kmemcmp(const void *a, const void *b, unsigned long n);`
- `kmemmove` (function) `headers/kernel.h:526` `void *kmemmove(void *dst, const void *src, unsigned long n);`
- `katol` (function) `headers/kernel.h:527` `long katol(const char *s);`
- `kprintf` (function) `headers/kernel.h:530` `int kprintf(const char *fmt, ...);` -- char *kstrcpy(char *dst, const char *src); char *kstrncpy(char *dst, const char *src, unsigned long n); char...
- `kfprintf` (function) `headers/kernel.h:531` `int kfprintf(KFILE *f, const char *fmt, ...);`
- `ksprintf` (function) `headers/kernel.h:532` `int ksprintf(char *buf, const char *fmt, ...);`
- `ksnprintf` (function) `headers/kernel.h:533` `int ksnprintf(char *buf, unsigned long size, const char *fmt, ...);`
- `klog` (function) `headers/kernel.h:548` `void klog(log_level_t level, log_subsystem_t subsys, const char *fmt, ...);`
- `klog_hexdump` (function) `headers/kernel.h:550` `void klog_hexdump(log_level_t level, log_subsystem_t subsys, const void *data, unsigned long len, const char *label);`
- `klog_set_level` (function) `headers/kernel.h:552` `void klog_set_level(log_level_t level);`
- `klog_set_subsys_level` (function) `headers/kernel.h:553` `void klog_set_subsys_level(log_subsystem_t subsys, log_level_t level);`
- `klog_disable` (function) `headers/kernel.h:554` `void klog_disable(void);`
- `klog_enable` (function) `headers/kernel.h:555` `void klog_enable(void);`
- `shell_init` (function) `headers/kernel.h:558` `void shell_init(void);` -- LOG_SUBSYS_SHELL, LOG_SUBSYS_BOOT, LOG_SUBSYS_GENERAL, LOG_SUBSYS_COUNT } log_subsystem_t; void klog(log_level_t...
- `shell_run` (function) `headers/kernel.h:559` `void shell_run(void);`
- `console_getc` (function) `headers/kernel.h:560` `int console_getc(void);`
- `console_tty_read` (function) `headers/kernel.h:561` `long console_tty_read(char *buf, unsigned cnt);`
- `console_peek` (function) `headers/kernel.h:562` `int console_peek(void);`
- `redirect_suspend` (function) `headers/kernel.h:563` `int redirect_suspend(void);`
- `redirect_resume` (function) `headers/kernel.h:564` `void redirect_resume(int was);`
- `redirect_begin` (function) `headers/kernel.h:565` `int redirect_begin(void);`
- `redirect_commit` (function) `headers/kernel.h:566` `int redirect_commit(const char *path, int append_mode);`
- `redirect_take` (function) `headers/kernel.h:567` `char *redirect_take(unsigned long *len_out);`
- `redirect_pending` (function) `headers/kernel.h:568` `unsigned long redirect_pending(void);`
- `redirect_take_into` (function) `headers/kernel.h:569` `unsigned long redirect_take_into(char *dst, unsigned long cap, unsigned long *len_out);`
- `redirect_discard` (function) `headers/kernel.h:571` `void redirect_discard(void);`
- `redirect_active` (function) `headers/kernel.h:572` `int redirect_active(void);`
- `console_stdin_push` (function) `headers/kernel.h:573` `int console_stdin_push(const char *data, unsigned long len);`
- `console_stdin_clear` (function) `headers/kernel.h:574` `void console_stdin_clear(void);`
- `console_stdin_active` (function) `headers/kernel.h:575` `int console_stdin_active(void);`
- `panic_screen` (function) `headers/kernel.h:578` `void panic_screen(unsigned long vector, unsigned long err, unsigned long rip, unsigned long rsp, unsigned long rbp...` -- void redirect_resume(int was); int  redirect_begin(void); int  redirect_commit(const char *path, int append_mode)...
- `clip_set` (function) `headers/kernel.h:582` `int clip_set(const char *data, unsigned long len);` -- unsigned long redirect_pending(void); unsigned long redirect_take_into(char *dst, unsigned long cap, unsigned long...
- `clip_get` (function) `headers/kernel.h:583` `int clip_get(char *out, unsigned long cap);`
- `clip_clear` (function) `headers/kernel.h:584` `void clip_clear(void);`
- `clip_len_get` (function) `headers/kernel.h:585` `int clip_len_get(void);`
- `shell_take_redirect` (function) `headers/kernel.h:586` `int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode);`
- `shell_run_any` (function) `headers/kernel.h:587` `int shell_run_any(const char *name, int argc, char **argv);`
- `shell_read_elf_bytes` (function) `headers/kernel.h:588` `int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size);`
- `shell_exec_builtin` (function) `headers/kernel.h:589` `void shell_exec_builtin(int argc, char **argv);`
- `shell_report_exit` (function) `headers/kernel.h:590` `void shell_report_exit(int code);`
- `shell_report_crash` (function) `headers/kernel.h:591` `void shell_report_crash(const char *name);`
- `shell_report` (function) `headers/kernel.h:592` `void shell_report(const char *what, const char *detail);`
- `kprog_slot` (function) `headers/kernel.h:617` `KProg *kprog_slot(const char *name);`
- `kprog_lookup` (function) `headers/kernel.h:618` `KProg *kprog_lookup(const char *name);`
- `ksym_resolve` (function) `headers/kernel.h:619` `void *ksym_resolve(const char *name);`
- `k_spawn` (function) `headers/kernel.h:620` `int k_spawn(const char *name, int argc, char **argv);`
- `k_register_program` (function) `headers/kernel.h:621` `void k_register_program(const char *name, prog_entry_t entry);`
- `k_register_process` (function) `headers/kernel.h:622` `void k_register_process(const char *name, void *proc_entry);`
- `k_register_symbol` (function) `headers/kernel.h:623` `void k_register_symbol(const char *name, void *addr);`
- `register_libc_symbols` (function) `headers/kernel.h:627` `void register_libc_symbols(void);` -- Libc name table for ET_REL programs (kernel/console.c).
- `k_exec_user` (function) `headers/kernel.h:630` `int k_exec_user(void *entry, int argc, char **argv);` -- Libc name table for ET_REL programs (kernel/console.c).
- `k_run_rel` (function) `headers/kernel.h:631` `int k_run_rel(prog_entry_t entry, int argc, char **argv);`
- `kexit` (function) `headers/kernel.h:632` `void kexit(int code);`
- `k_run_on_stack` (function) `headers/kernel.h:635` `int k_run_on_stack(void *stack_top, prog_entry_t entry, int argc, char **argv);` -- ET_REL stack switch (arch/x86/ctx_sw.S): runs entry(argc, argv) on * the 64 KB stack ending at stack_top.
- `ksetjmp` (function) `headers/kernel.h:640` `int ksetjmp(void *buf) __attribute__((returns_twice));`
- `klongjmp` (function) `headers/kernel.h:641` `void klongjmp(void *buf, int val) __attribute__((noreturn));`
- `setup_user_stack` (function) `headers/kernel.h:644` `unsigned long *setup_user_stack(char *sbase, unsigned long ssize, int argc, char **argv);`
- `vga_mode_set` (function) `headers/kernel.h:646` `void vga_mode_set(int on);`
- `vga_mode_is_active` (function) `headers/kernel.h:647` `int vga_mode_is_active(void);`
- `vga_gfx_ran_set` (function) `headers/kernel.h:648` `void vga_gfx_ran_set(int on);`
- `desktop_launch` (function) `headers/kernel.h:651` `void desktop_launch(const char *cmd);`
- `shell_queue_launch` (function) `headers/kernel.h:652` `void shell_queue_launch(const char *cmd);`
- `vga_fb_focus_next` (function) `headers/kernel.h:655` `void vga_fb_focus_next(void);` -- void klongjmp(void *buf, int val) __attribute__((noreturn)); extern kjmpbuf exec_return; extern int...
- `vga_fb_focus_id` (function) `headers/kernel.h:656` `int vga_fb_focus_id(int id);`
- `vga_fb_focus_get` (function) `headers/kernel.h:657` `int vga_fb_focus_get(void);`
- `vga_fb_nterms_get` (function) `headers/kernel.h:658` `int vga_fb_nterms_get(void);`
- `vga_fb_term_split` (function) `headers/kernel.h:659` `int vga_fb_term_split(void);`
- `vga_fb_term_close_focused` (function) `headers/kernel.h:660` `int vga_fb_term_close_focused(void);`
- `vga_fb_tile_all` (function) `headers/kernel.h:661` `void vga_fb_tile_all(void);`
- `vga_fb_list_windows` (function) `headers/kernel.h:662` `void vga_fb_list_windows(void);`
- `vga_fb_park_line` (function) `headers/kernel.h:663` `void vga_fb_park_line(const char *b, int p);`
- `vga_fb_unpark_line` (function) `headers/kernel.h:664` `int vga_fb_unpark_line(char *b, int *p);`
- `vga_fb_set_gfx_program` (function) `headers/kernel.h:665` `void vga_fb_set_gfx_program(const char *name);`
- `vga_fb_act_empty` (function) `headers/kernel.h:666` `int vga_fb_act_empty(void);`
- `vga_fb_prompt_live` (function) `headers/kernel.h:667` `int vga_fb_prompt_live(void);`
- `vga_fb_note_prompt` (function) `headers/kernel.h:668` `void vga_fb_note_prompt(void);`
- `vga_fb_clear_prompt` (function) `headers/kernel.h:669` `void vga_fb_clear_prompt(void);`
- `vga_fb_prompted` (function) `headers/kernel.h:670` `int vga_fb_prompted(void);`
- `shell_readline_active` (function) `headers/kernel.h:674` `int shell_readline_active(void);` -- Shell side of window focus: park/restore the half-typed input line so it * travels with its window.
- `shell_focus_park` (function) `headers/kernel.h:675` `void shell_focus_park(void);`
- `shell_focus_restore` (function) `headers/kernel.h:676` `void shell_focus_restore(void);`
- `user_range_ok` (function) `headers/kernel.h:681` `int user_range_ok(unsigned long p, unsigned long len);` -- Shell side of window focus: park/restore the half-typed input line so it * travels with its window.
- `user_str_ok` (function) `headers/kernel.h:682` `int user_str_ok(unsigned long p, unsigned long maxlen);`
- `mm_setup_protections` (function) `headers/kernel.h:685` `void mm_setup_protections(void);` -- Shell side of window focus: park/restore the half-typed input line so it * travels with its window.
- `pt_page_alloc` (function) `headers/kernel.h:686` `void *pt_page_alloc(void);`
- `pt_page_free` (function) `headers/kernel.h:687` `void pt_page_free(void *ptr);`
- `mm_user_pte_update` (function) `headers/kernel.h:688` `void mm_user_pte_update(unsigned long vaddr, int exec, unsigned long cr3);`
- `mm_user_set_exec` (function) `headers/kernel.h:689` `void mm_user_set_exec(unsigned long start, unsigned long end, unsigned long cr3);`
- `swap_out` (function) `headers/kernel.h:692` `int swap_out(unsigned long window_sz);` -- extern volatile int shell_fg_active; /*
- `swap_in` (function) `headers/kernel.h:693` `int swap_in(void);`
- `elf_load` (function) `headers/kernel.h:739` `void *elf_load(void *data, unsigned size, void **base_out);`
- `load_exec_elf` (function) `headers/kernel.h:740` `void *load_exec_elf(void *data, unsigned size);` -- Heap/mmap ceiling: the shared-library region starts here with the graphics tail above it, so brk growth and the mmap...
- `elf_wants_process` (function) `headers/kernel.h:741` `int elf_wants_process(const void *data, unsigned size);` -- Heap/mmap ceiling: the shared-library region starts here with the graphics tail above it, so brk growth and the mmap...
- `load_exec_elf_into` (function) `headers/kernel.h:742` `void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3, unsigned long *brk_out, unsigned long *base_out);` -- Heap/mmap ceiling: the shared-library region starts here with the graphics tail above it, so brk growth and the mmap...
- `ldso_bind_into` (function) `headers/kernel.h:751` `int ldso_bind_into(void *data, unsigned size, unsigned long base, unsigned long cr3, vma_ctx_t *vma);` -- Minimal dynamic linker (T8 ld.so, kernel/loader.c). bind_into maps the DT_NEEDED libraries of an already-copied...
- `ldso_pseudo_stat` (function) `headers/kernel.h:753` `int ldso_pseudo_stat(int ino, unsigned long *size_out);`
- `ldso_pseudo_read` (function) `headers/kernel.h:754` `int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len);`
- `pt_clone_user_empty` (function) `headers/kernel.h:755` `unsigned long pt_clone_user_empty(void);`
- `mm_user_ensure_page` (function) `headers/kernel.h:756` `int mm_user_ensure_page(unsigned long cr3, unsigned long va);`
- `mm_user_map_page` (function) `headers/kernel.h:757` `int mm_user_map_page(unsigned long cr3, unsigned long va, unsigned long phys, int write, int exec);`
- `mm_file_fault` (function) `headers/kernel.h:759` `int mm_file_fault(unsigned long cr3, unsigned long va);`
- `mm_file_break` (function) `headers/kernel.h:760` `int mm_file_break(unsigned long cr3, unsigned long va);`
- `mm_file_page_phys` (function) `headers/kernel.h:761` `unsigned long mm_file_page_phys(unsigned long cr3, unsigned long va);`
- `mm_file_range_release` (function) `headers/kernel.h:762` `void mm_file_range_release(unsigned long cr3, unsigned long base, unsigned long len, int ino, unsigned long off, int...`
- `mm_demand_pte` (function) `headers/kernel.h:778` `unsigned long mm_demand_pte(unsigned long prot);` -- Anonymous demand paging (docs/spec/kernel.md): a reserved page is a non-present PTE carrying PTE_DEMAND and the...
- `mm_anon_reserve` (function) `headers/kernel.h:779` `int mm_anon_reserve(unsigned long cr3, unsigned long base, unsigned long len, unsigned long prot);`
- `mm_anon_fault` (function) `headers/kernel.h:781` `int mm_anon_fault(unsigned long cr3, unsigned long va, int write);`
- `pt_page_owned` (function) `headers/kernel.h:782` `int pt_page_owned(unsigned long phys);`
- `mm_anon_release` (function) `headers/kernel.h:783` `void mm_anon_release(unsigned long cr3, unsigned long base, unsigned long len);`
- `cow_drop_ref` (function) `headers/kernel.h:784` `int cow_drop_ref(unsigned long phys);`
- `refused` (function) `headers/kernel.h:790` `* refused (see kernel/mm/paging.c for the fail-closed list). */ unsigned long kmm_map_device(unsigned long phys...`
- `kmm_make_uncached` (function) `headers/kernel.h:792` `int kmm_make_uncached(unsigned long phys, unsigned long len);`
- `mm_copy_user_page` (function) `headers/kernel.h:793` `int mm_copy_user_page(unsigned long dst_cr3, unsigned long src_cr3, unsigned long va);`
- `fault` (function) `headers/kernel.h:797` `* fixes one write fault (0 = resume), cow_release_window drops a * dying window's shares ahead of pt_free_user. */...`
- `cow_resolve` (function) `headers/kernel.h:800` `int cow_resolve(unsigned long cr3, unsigned long va);`
- `user_page_present` (function) `headers/kernel.h:801` `int user_page_present(unsigned long cr3, unsigned long va);`
- `cow_release_window` (function) `headers/kernel.h:802` `void cow_release_window(unsigned long cr3);`
- `cow_shared` (function) `headers/kernel.h:803` `int cow_shared(void);`
- `cow_page_shared` (function) `headers/kernel.h:804` `int cow_page_shared(unsigned long phys);`
- `syscall_init` (function) `headers/kernel.h:807` `void syscall_init(void);` -- Copy-on-write fork (kernel/mm/cow.c): share on fork, privatize on first write. cow_fork_window builds the child...
- `ksyscall` (function) `headers/kernel.h:811` `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);`
- `syscall_trace_enabled` (function) `headers/kernel.h:812` `long syscall_trace_enabled(void);`
- `syscall_trace_set` (function) `headers/kernel.h:813` `void syscall_trace_set(int on);`
- `syscall_trace_verbose_enabled` (function) `headers/kernel.h:814` `long syscall_trace_verbose_enabled(void);`
- `syscall_trace_verbose_set` (function) `headers/kernel.h:815` `void syscall_trace_verbose_set(int on);`
- `syscall_trace_shown` (function) `headers/kernel.h:816` `unsigned long syscall_trace_shown(void);`
- `syscall_name` (function) `headers/kernel.h:817` `const char *syscall_name(long n);`
- `kfd_get` (function) `headers/kernel.h:838` `KFILE *kfd_get(int fd);`
- `kfd_put` (function) `headers/kernel.h:839` `void kfd_put(KFILE *f);`
- `kfd_override` (function) `headers/kernel.h:840` `KFILE *kfd_override(int fd, KFILE *f);`
- `kpipe_pair` (function) `headers/kernel.h:841` `int kpipe_pair(KFILE **rend_out, KFILE **wend_out);`
- `kpipe_empty_wopen` (function) `headers/kernel.h:842` `int kpipe_empty_wopen(KFILE *f);`
- `kpipe_is_write_end` (function) `headers/kernel.h:843` `int kpipe_is_write_end(KFILE *f);`
- `kpipe_state` (function) `headers/kernel.h:846` `int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen);` -- Pipe snapshot for poll and the blocking syscall layer: bytes waiting, * free space, writer open, reader open. -1 on...
- `kfd_poll_revents` (function) `headers/kernel.h:849` `int kfd_poll_revents(int fd);` -- poll(2) readiness bits of a non-socket descriptor (kernel/syscalls.c): * pipes, eventfds, files and the console...
- `kfile_user_read` (function) `headers/kernel.h:852` `long kfile_user_read(KFILE *f, char *buf, long cnt);` -- Docstring: kernel/kfd_io.c: Linux read, write and poll on an open * description.
- `kfile_user_write` (function) `headers/kernel.h:853` `long kfile_user_write(KFILE *f, const char *buf, long cnt);`
- `kfile_revents` (function) `headers/kernel.h:854` `int kfile_revents(KFILE *f);`
- `kevent_create` (function) `headers/kernel.h:860` `KFILE *kevent_create(unsigned long long initval, int semaphore);` -- eventfd(2) descriptions (docs/spec/smp-sched.md): create with an initial counter, read (0 or -EAGAIN when the...
- `kevent_read` (function) `headers/kernel.h:861` `long kevent_read(KFILE *f, unsigned long long *out);`
- `kevent_write` (function) `headers/kernel.h:862` `long kevent_write(KFILE *f, unsigned long long v);`
- `kevent_readable` (function) `headers/kernel.h:863` `int kevent_readable(KFILE *f);`
- `kevent_writable` (function) `headers/kernel.h:864` `int kevent_writable(KFILE *f);`
- `fd_lock` (function) `headers/kernel.h:867` `* fd_lock (never nested, never held across yields);`
- `C` (function) `headers/kernel.h:881` `* it with pointer subtraction in C (undefined behaviour). The value is
 * a link-time difference,...`
- `ktime_ms` (function) `headers/kernel.h:890` `unsigned long ktime_ms(void);` -- ramdisk_size is an absolute linker symbol (kernel.ld computes it as ramdisk_end - ramdisk_start, where the...
- `ktime_us` (function) `headers/kernel.h:891` `unsigned long ktime_us(void);`
- `wall_us_now` (function) `headers/kernel.h:892` `unsigned long wall_us_now(void);`
- `bootlog_mark` (function) `headers/kernel.h:895` `void bootlog_mark(const char *name);` -- it with pointer subtraction in C (undefined behaviour).
- `bootlog_report` (function) `headers/kernel.h:896` `void bootlog_report(void);`
- `pcspk_init` (function) `headers/kernel.h:899` `void pcspk_init(void);` -- static inline unsigned long ramdisk_image_size(void) { return (unsigned long)ramdisk_size; } /*
- `pcspk_tone` (function) `headers/kernel.h:900` `void pcspk_tone(unsigned freq);`
- `pcspk_off` (function) `headers/kernel.h:901` `void pcspk_off(void);`
- `pcspk_set_volume` (function) `headers/kernel.h:902` `void pcspk_set_volume(unsigned volume);`
- `pcspk_get_volume` (function) `headers/kernel.h:903` `unsigned pcspk_get_volume(void);`
- `rtc_read_tod` (function) `headers/kernel.h:906` `int rtc_read_tod(int *hour, int *min, int *sec);` -- unsigned long wall_us_now(void); /*
- `ide_init` (function) `headers/kernel.h:909` `void ide_init(void);` -- void bootlog_mark(const char *name); void bootlog_report(void); /*
- `ide_read_sectors` (function) `headers/kernel.h:910` `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf);`
- `ide_write_sectors` (function) `headers/kernel.h:911` `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf);`
- `ide_read_sector` (function) `headers/kernel.h:912` `int ide_read_sector(unsigned int lba, void *buf);`
- `ide_write_sector` (function) `headers/kernel.h:913` `int ide_write_sector(unsigned int lba, const void *buf);`
- `ide_total_sectors` (function) `headers/kernel.h:914` `unsigned int ide_total_sectors(void);`
- `ide_present` (function) `headers/kernel.h:915` `int ide_present(void);`
- `block_init` (function) `headers/kernel.h:918` `void block_init(void);`
- `block_read` (function) `headers/kernel.h:919` `int block_read(unsigned int block_num, void *buf);`
- `block_write` (function) `headers/kernel.h:920` `int block_write(unsigned int block_num, const void *buf);`
- `block_read_multi` (function) `headers/kernel.h:921` `int block_read_multi(unsigned int block_num, unsigned int count, void *buf);`
- `block_write_multi` (function) `headers/kernel.h:922` `int block_write_multi(unsigned int block_num, unsigned int count, const void *buf);`
- `block_total` (function) `headers/kernel.h:923` `unsigned int block_total(void);`
- `k_user_fault_return` (function) `headers/kernel.h:926` `void k_user_fault_return(void);` -- int  ide_read_sector(unsigned int lba, void *buf); int  ide_write_sector(unsigned int lba, const void *buf)...

## headers/kernel/console_in.h
Imported by: `headers/shell.h`, `kernel/console_in.c`, `kernel/shell.c`, `kernel/syscalls_desktop.c`
- `Consumers` (function) `headers/kernel/console_in.h:7` `* Consumers (shell prompt, editor, SPAWN waits, GETC_RAW syscall) include * this header instead of reaching into...`
- `console_history_page` (function) `headers/kernel/console_in.h:19` `void console_history_page(int dir);` -- Docstring: Page the console history by one screen (dir -1 up, +1 down).
- `console_peek` (function) `headers/kernel/console_in.h:22` `int console_peek(void);` -- Docstring: Page the console history by one screen (dir -1 up, +1 down).
- `console_raw_try` (function) `headers/kernel/console_in.h:26` `int console_raw_try(void);` -- Docstring: Raw console multiplexer backing GETC_RAW: same sources, * no line buffering, echo or scrollback. try...
- `console_raw_get` (function) `headers/kernel/console_in.h:27` `int console_raw_get(void);`
- `console_job_try` (function) `headers/kernel/console_in.h:30` `int console_job_try(void);` -- Docstring: Raw console multiplexer backing GETC_RAW: same sources, * no line buffering, echo or scrollback. try...
- `console_job_get` (function) `headers/kernel/console_in.h:31` `int console_job_get(void);`
- `console_ungetc` (function) `headers/kernel/console_in.h:35` `void console_ungetc(unsigned char c);` -- Docstring: Push one byte back into the console FIFO; the next * console_getc/console_peek serves it first.
- `console_stdin_push` (function) `headers/kernel/console_in.h:42` `int console_stdin_push(const char *data, unsigned long len);` -- Docstring: Pipeline stdin override: the next console_getc calls serve len bytes from data, then report EOF (-1)...
- `console_stdin_clear` (function) `headers/kernel/console_in.h:43` `void console_stdin_clear(void);`
- `console_stdin_active` (function) `headers/kernel/console_in.h:44` `int console_stdin_active(void);`

## headers/kernel/vga_cursor.h
Imported by: `kernel/vga_cursor.c`, `kernel/vga_fb.c`
- `cursor_over` (function) `headers/kernel/vga_cursor.h:16` `int cursor_over(int x0, int y0, int w, int h);` -- Docstring: vga_cursor.h -- boundary of the pointer sprite layer (kernel/vga_cursor.c).
- `cursor_place` (function) `headers/kernel/vga_cursor.h:19` `void cursor_place(int mx, int my);` -- (kernel/vga_cursor.c).
- `cursor_move` (function) `headers/kernel/vga_cursor.h:22` `void cursor_move(int mx, int my);` -- #include "kernel.h" /** Docstring: Pointer sprite dimensions in pixels. #define CURSOR_W 8 #define CURSOR_H 8 /**...
- `cursor_erase` (function) `headers/kernel/vga_cursor.h:25` `void cursor_erase(void);` -- /** Docstring: Pointer sprite dimensions in pixels. #define CURSOR_W 8 #define CURSOR_H 8 /** Docstring: True when...
- `cursor_on_screen` (function) `headers/kernel/vga_cursor.h:26` `int cursor_on_screen(int *x, int *y);`
- `cursor_invalidate` (function) `headers/kernel/vga_cursor.h:29` `void cursor_invalidate(void);` -- /** Docstring: True when the sprite overlaps the given screen rectangle. int cursor_over(int x0, int y0, int w, int...
- `cursor_note_repaint` (function) `headers/kernel/vga_cursor.h:32` `void cursor_note_repaint(int x0, int y0, int w, int h);` -- /** Docstring: Paint the pointer at mx/my unconditionally. void cursor_place(int mx, int my); /** Docstring...

## headers/ksignal.h
Imported by: `arch/arm64/task.c`, `kernel/kfd_io.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/signal.c`, `tests/test_signal.c`
- `signal_bit` (function) `headers/ksignal.h:192` `static inline uint64_t signal_bit(int sig)`
- `signal_set_member` (function) `headers/ksignal.h:196` `static inline int signal_set_member(uint64_t set, int sig)`
- `signal_set_add` (function) `headers/ksignal.h:200` `static inline uint64_t signal_set_add(uint64_t set, int sig)`
- `signal_set_del` (function) `headers/ksignal.h:204` `static inline uint64_t signal_set_del(uint64_t set, int sig)`
- `signal_set_normalize` (function) `headers/ksignal.h:209` `static inline uint64_t signal_set_normalize(uint64_t set)` -- static inline int signal_set_member(uint64_t set, int sig) { return (int)((set >> (unsigned)(sig - 1)) & 1u); }...
- `signal_next_pending` (function) `headers/ksignal.h:214` `static inline int signal_next_pending(uint64_t pending, uint64_t blocked)` -- static inline uint64_t signal_set_add(uint64_t set, int sig) { return set | signal_bit(sig); } static inline...
- `signal_default_action` (function) `headers/ksignal.h:226` `static inline int signal_default_action(int sig)` -- /* Lowest pending signal not blocked, 0 when none is deliverable. static inline int signal_next_pending(uint64_t...
- `signal_handler_mask` (function) `headers/ksignal.h:256` `static inline uint64_t signal_handler_mask(uint64_t blocked, int sig,
                           ...` -- The blocked set a handler runs under: the process mask plus the handler's own mask plus the delivered signal itself...
- `signal_rflags_restore` (function) `headers/ksignal.h:265` `static inline uint64_t signal_rflags_restore(uint64_t saved)` -- The blocked set a handler runs under: the process mask plus the handler's own mask plus the delivered signal itself...

## headers/ktime.h
Imported by: `arch/arm64/clone.c`, `arch/arm64/linux_sys.c`, `arch/arm64/platform.c`, `arch/arm64/task.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `kernel/time.c`, `tests/test_ktime.c`
- `ktime_us_from_delta` (function) `headers/ktime.h:19` `static inline unsigned long ktime_us_from_delta(unsigned long delta_ticks,
                      ...`
- `wall_us_from_parts` (function) `headers/ktime.h:30` `static inline unsigned long wall_us_from_parts(unsigned long base_sec,
                          ...` -- wall_us_from_parts: wall-clock microseconds from an RTC-anchored base. base_sec is the last seen RTC second...

## headers/ldso.h
Imported by: `headers/kernel.h`, `kernel/ldso_parse.c`, `kernel/loader.c`, `kernel/mm/paging.c`, `tests/test_ldso.c`
- `ldso_find_dynamic` (function) `headers/ldso.h:86` `int ldso_find_dynamic(const unsigned char *file, unsigned long long fsize, unsigned long long *dyn_off, unsigned...` -- Docstring: Locate the PT_DYNAMIC file range.
- `ldso_vaddr_to_offset` (function) `headers/ldso.h:92` `int ldso_vaddr_to_offset(const unsigned char *file, unsigned long long fsize, unsigned long long va, unsigned long...` -- Docstring: Translate a link VA through PT_LOAD into a file offset.
- `ldso_segments` (function) `headers/ldso.h:97` `int ldso_segments(const unsigned char *file, unsigned long long fsize, LdsoSeg *segs, unsigned ncap, unsigned *nseg);` -- Docstring: Collect PT_LOAD spans (at most ncap) for reservation and * GOT-range checks.
- `ldso_scan_dynamic` (function) `headers/ldso.h:103` `int ldso_scan_dynamic(const unsigned char *file, unsigned long long fsize, unsigned long long dyn_off, unsigned long...` -- Docstring: Walk the dynamic array into info.
- `ldso_sym_count` (function) `headers/ldso.h:110` `int ldso_sym_count(const unsigned char *file, unsigned long long fsize, unsigned long long hash_off, unsigned *nsyms);` -- Docstring: Read the SYSV hash header at a file offset into bucket and chain counts.
- `ldso_copy_str` (function) `headers/ldso.h:116` `int ldso_copy_str(const unsigned char *file, unsigned long long fsize, unsigned long long strtab_off, unsigned long...` -- Docstring: Bounded copy of one dynamic string (NEEDED/SONAME/symbol).
- `ldso_sym_lookup` (function) `headers/ldso.h:124` `int ldso_sym_lookup(const unsigned char *file, unsigned long long fsize, unsigned long long symtab_off, unsigned...` -- Docstring: Linear search of a dynamic symbol table by name.
- `ldso_rela_count` (function) `headers/ldso.h:132` `int ldso_rela_count(const LdsoDynInfo *info, unsigned *nrela);` -- Docstring: Validate the RELA header triple and report the row count.
- `ldso_read_rela` (function) `headers/ldso.h:137` `int ldso_read_rela(const unsigned char *file, unsigned long long fsize, unsigned long long rela_off, unsigned nrela...` -- Docstring: Read one RELA row with full validation: row inside the table, type GLOB_DAT/JUMP_SLOT (anything else is...
- `ldso_basename` (function) `headers/ldso.h:144` `void ldso_basename(char *out, const char *src);` -- Docstring: Basename normalization for registry keys ("a/b.so" to "b.so", bounded, always terminated).

## headers/leakcheck.h
Depends on: `arch/arm64/libc/stdio.h`, `arch/arm64/libc/stdlib.h`, `arch/arm64/libc/string.h`
Imported by: `progs/file/file.c`, `progs/vedit/vedit.c`, `tests/test_leakcheck.c`
- `kmalloc` (function) `headers/leakcheck.h:79` `extern void *kmalloc(unsigned long size);` -- ifdef MINIOS_LK_KERNEL
- `kfree` (function) `headers/leakcheck.h:80` `extern void kfree(void *ptr);`
- `kprintf` (function) `headers/leakcheck.h:81` `extern int kprintf(const char *fmt, ...);`
- `lk_malloc` (function) `headers/leakcheck.h:96` `void *lk_malloc(size_t size, const char *file, int line)` -- #define MINIOS_LK_RAW_ALLOC(sz) kmalloc((unsigned long)(sz)) #define MINIOS_LK_RAW_FREE(p) kfree(p) #else #include...
- `lk_unlink` (function) `headers/leakcheck.h:110` `static void lk_unlink(lk_block_t *b)` -- void *lk_malloc(size_t size, const char *file, int line) { lk_block_t *b = (lk_block_t *)MINIOS_LK_RAW_ALLOC(size +...
- `lk_find` (function) `headers/leakcheck.h:120` `static lk_block_t *lk_find(void *ptr)` -- return b + 1; } /** Docstring: unlink one record from the live-block list. static void lk_unlink(lk_block_t *b) { if...
- `lk_free` (function) `headers/leakcheck.h:130` `void lk_free(void *ptr)` -- if (b->next) b->next->prev = b->prev; } /** Docstring: find the record owning ptr by scanning for its payload base....
- `lk_realloc` (function) `headers/leakcheck.h:143` `void *lk_realloc(void *ptr, size_t size, const char *file, int line)` -- /** Docstring: tracked free, passes unknown blocks to the raw backend. void lk_free(void *ptr) { lk_block_t *b; if...
- `lk_print` (function) `headers/leakcheck.h:186` `static void lk_print(const char *reason, const lk_block_t *b)` -- return ptr; } q = lk_malloc(size, file, line); if (q) { d = (unsigned char *)q; s = (unsigned char *)ptr; keep =...
- `lk_dumpmem` (function) `headers/leakcheck.h:197` `void lk_dumpmem(void)` -- } /** Docstring: print one live record on the configured pipe. static void lk_print(const char *reason, const...
- `lk_live_count` (function) `headers/leakcheck.h:206` `unsigned long lk_live_count(void)` -- b->file, b->line, (unsigned long)b->size, (const void *)(b + 1)); #endif } /** Docstring: report every block still...
- `lk_live_bytes` (function) `headers/leakcheck.h:217` `unsigned long lk_live_bytes(void)` -- } /** Docstring: count of blocks still live. unsigned long lk_live_count(void) { unsigned long n = 0; lk_block_t *b...

## headers/lz4_kernel.h
Imported by: `fs/minifs.c`, `kernel/lz4_kernel.c`, `kernel/mm/swap.c`, `kernel/syscalls.c`
- `LZ4_compress_default` (function) `headers/lz4_kernel.h:4` `int LZ4_compress_default(const char *src, char *dst, int srcSize, int dstCapacity);`
- `LZ4_compressBound` (function) `headers/lz4_kernel.h:5` `int LZ4_compressBound(int inputSize);`
- `LZ4_decompress_safe` (function) `headers/lz4_kernel.h:6` `int LZ4_decompress_safe(const char *src, char *dst, int compressedSize, int dstCapacity);`

## headers/minifetch.h
Imported by: `kernel/minifetch.c`, `kernel/shell.c`
- `shell_cmd_minifetch` (function) `headers/minifetch.h:14` `void shell_cmd_minifetch(void);`


Next: [API_p6.md](API_p6.md)

# Symbols (page 8 of 36)
Previous: [SYMBOLS_p7.md](SYMBOLS_p7.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `IDE_H` | macro | `headers/ide.h:2` | `#define IDE_H` |
| `IDE_PRIMARY_BASE` | macro | `headers/ide.h:9` | `#define IDE_PRIMARY_BASE` |
| `IDE_PRIMARY_CTRL` | macro | `headers/ide.h:10` | `#define IDE_PRIMARY_CTRL` |
| `IDE_REG_ALTSTATUS` | macro | `headers/ide.h:21` | `#define IDE_REG_ALTSTATUS` |
| `IDE_REG_DATA` | macro | `headers/ide.h:13` | `#define IDE_REG_DATA` |
| `IDE_REG_DRIVE` | macro | `headers/ide.h:19` | `#define IDE_REG_DRIVE` |
| `IDE_REG_ERROR` | macro | `headers/ide.h:14` | `#define IDE_REG_ERROR` |
| `IDE_REG_LBA_HI` | macro | `headers/ide.h:18` | `#define IDE_REG_LBA_HI` |
| `IDE_REG_LBA_LO` | macro | `headers/ide.h:16` | `#define IDE_REG_LBA_LO` |
| `IDE_REG_LBA_MID` | macro | `headers/ide.h:17` | `#define IDE_REG_LBA_MID` |
| `IDE_REG_SECCOUNT` | macro | `headers/ide.h:15` | `#define IDE_REG_SECCOUNT` |
| `IDE_REG_STATUS` | macro | `headers/ide.h:20` | `#define IDE_REG_STATUS` |
| `IDE_SECTOR_SIZE` | macro | `headers/ide.h:46` | `#define IDE_SECTOR_SIZE` |
| `IDE_STATUS_BSY` | macro | `headers/ide.h:29` | `#define IDE_STATUS_BSY` |
| `IDE_STATUS_DF` | macro | `headers/ide.h:27` | `#define IDE_STATUS_DF` |
| `IDE_STATUS_DRQ` | macro | `headers/ide.h:25` | `#define IDE_STATUS_DRQ` |
| `IDE_STATUS_ERR` | macro | `headers/ide.h:24` | `#define IDE_STATUS_ERR` |
| `IDE_STATUS_RDY` | macro | `headers/ide.h:28` | `#define IDE_STATUS_RDY` |
| `IDE_STATUS_SRV` | macro | `headers/ide.h:26` | `#define IDE_STATUS_SRV` |
| `IDE_TIMEOUT` | macro | `headers/ide.h:43` | `#define IDE_TIMEOUT` |
| `ide_init` | function | `headers/ide.h:49` | `void ide_init(void);` |
| `ide_present` | function | `headers/ide.h:64` | `int ide_present(void);` |
| `ide_read_sector` | function | `headers/ide.h:57` | `int ide_read_sector(unsigned int lba, void *buf);` |
| `ide_read_sectors` | function | `headers/ide.h:53` | `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf);` |
| `ide_register_device` | function | `headers/ide.h:68` | `void ide_register_device(void);` |
| `ide_total_sectors` | function | `headers/ide.h:61` | `unsigned int ide_total_sectors(void);` |
| `ide_write_sector` | function | `headers/ide.h:58` | `int ide_write_sector(unsigned int lba, const void *buf);` |
| `ide_write_sectors` | function | `headers/ide.h:54` | `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf);` |
| `ALIGN_UP` | macro | `headers/kernel.h:20` | `#define ALIGN_UP(x, a)` |
| `C` | function | `headers/kernel.h:916` | `* it with pointer subtraction in C (undefined behaviour). The value is  * a link-time difference,...` |
| `DEV_MMIO_VBASE` | macro | `headers/kernel.h:160` | `#define DEV_MMIO_VBASE` |
| `EACCES` | macro | `headers/kernel.h:491` | `#define EACCES` |
| `EAGAIN` | macro | `headers/kernel.h:499` | `#define EAGAIN` |
| `EBADF` | macro | `headers/kernel.h:489` | `#define EBADF` |
| `EBUSY` | macro | `headers/kernel.h:493` | `#define EBUSY` |
| `EEXIST` | macro | `headers/kernel.h:492` | `#define EEXIST` |
| `EFAULT` | macro | `headers/kernel.h:4` | `#define EFAULT` |
| `EFBIG` | macro | `headers/kernel.h:497` | `#define EFBIG` |
| `EINVAL` | macro | `headers/kernel.h:496` | `#define EINVAL` |
| `EIO` | macro | `headers/kernel.h:488` | `#define EIO` |
| `EISDIR` | macro | `headers/kernel.h:495` | `#define EISDIR` |
| `EI_NIDENT` | macro | `headers/kernel.h:720` | `#define EI_NIDENT` |
| `EMFILE` | macro | `headers/kernel.h:501` | `#define EMFILE` |
| `ENAMETOOLONG` | macro | `headers/kernel.h:505` | `#define ENAMETOOLONG` |
| `ENODEV` | macro | `headers/kernel.h:500` | `#define ENODEV` |
| `ENOENT` | macro | `headers/kernel.h:486` | `#define ENOENT` |
| `ENOMEM` | macro | `headers/kernel.h:490` | `#define ENOMEM` |
| `ENOSPC` | macro | `headers/kernel.h:498` | `#define ENOSPC` |
| `ENOTDIR` | macro | `headers/kernel.h:494` | `#define ENOTDIR` |
| `ENOTTY` | macro | `headers/kernel.h:502` | `#define ENOTTY` |
| `EOF` | macro | `headers/kernel.h:425` | `#define EOF` |
| `EPERM` | macro | `headers/kernel.h:485` | `#define EPERM` |
| `EPIPE` | macro | `headers/kernel.h:504` | `#define EPIPE` |
| `ESPIPE` | macro | `headers/kernel.h:503` | `#define ESPIPE` |
| `ESRCH` | macro | `headers/kernel.h:487` | `#define ESRCH` |
| `ETREL_TRUSTED_DIR` | macro | `headers/kernel.h:277` | `#define ETREL_TRUSTED_DIR` |
| `ETREL_TRUSTED_LEN` | macro | `headers/kernel.h:278` | `#define ETREL_TRUSTED_LEN` |
| `ET_DYN` | macro | `headers/kernel.h:747` | `#define ET_DYN` |
| `ET_EXEC` | macro | `headers/kernel.h:746` | `#define ET_EXEC` |
| `ET_REL` | macro | `headers/kernel.h:745` | `#define ET_REL` |
| `Elf64_Addr` | type_alias | `headers/kernel.h:721` | `typedef unsigned long long Elf64_Addr;` |
| `Elf64_Ehdr` | struct | `headers/kernel.h:728` | `` |
| `Elf64_Half` | type_alias | `headers/kernel.h:724` | `typedef unsigned short Elf64_Half;` |
| `Elf64_Off` | type_alias | `headers/kernel.h:722` | `typedef unsigned long long Elf64_Off;` |
| `Elf64_Sxword` | type_alias | `headers/kernel.h:726` | `typedef long long Elf64_Sxword;` |
| `Elf64_Word` | type_alias | `headers/kernel.h:723` | `typedef unsigned int Elf64_Word;` |
| `Elf64_Xword` | type_alias | `headers/kernel.h:725` | `typedef unsigned long long Elf64_Xword;` |
| `HEAP_BASE` | macro | `headers/kernel.h:154` | `#define HEAP_BASE` |
| `HEAP_SIZE` | macro | `headers/kernel.h:155` | `#define HEAP_SIZE` |
| `KERNEL_H` | macro | `headers/kernel.h:2` | `#define KERNEL_H` |
| `KEVENT_MAX` | macro | `headers/kernel.h:891` | `#define KEVENT_MAX` |
| `KEY_ARR_DOWN` | macro | `headers/kernel.h:101` | `#define KEY_ARR_DOWN` |
| `KEY_ARR_LEFT` | macro | `headers/kernel.h:103` | `#define KEY_ARR_LEFT` |
| `KEY_ARR_RIGHT` | macro | `headers/kernel.h:102` | `#define KEY_ARR_RIGHT` |
| `KEY_ARR_UP` | macro | `headers/kernel.h:100` | `#define KEY_ARR_UP` |
| `KEY_BACKSPACE` | macro | `headers/kernel.h:88` | `#define KEY_BACKSPACE` |
| `KEY_CAPS` | macro | `headers/kernel.h:92` | `#define KEY_CAPS` |
| `KEY_CSI` | macro | `headers/kernel.h:99` | `#define KEY_CSI` |
| `KEY_DOWN` | macro | `headers/kernel.h:95` | `#define KEY_DOWN` |
| `KEY_E0` | macro | `headers/kernel.h:93` | `#define KEY_E0` |
| `KEY_END` | macro | `headers/kernel.h:118` | `#define KEY_END` |
| `KEY_END_SEQ` | macro | `headers/kernel.h:105` | `#define KEY_END_SEQ` |
| `KEY_ENTER` | macro | `headers/kernel.h:89` | `#define KEY_ENTER` |
| `KEY_ESC` | macro | `headers/kernel.h:98` | `#define KEY_ESC` |
| `KEY_F11` | macro | `headers/kernel.h:113` | `#define KEY_F11` |
| `KEY_F5` | macro | `headers/kernel.h:112` | `#define KEY_F5` |
| `KEY_HOME` | macro | `headers/kernel.h:117` | `#define KEY_HOME` |
| `KEY_HOME_SEQ` | macro | `headers/kernel.h:104` | `#define KEY_HOME_SEQ` |
| `KEY_LALT` | macro | `headers/kernel.h:115` | `#define KEY_LALT` |
| `KEY_LCTRL` | macro | `headers/kernel.h:110` | `#define KEY_LCTRL` |
| `KEY_LEFT` | macro | `headers/kernel.h:108` | `#define KEY_LEFT` |
| `KEY_LSHIFT` | macro | `headers/kernel.h:90` | `#define KEY_LSHIFT` |
| `KEY_PGDN` | macro | `headers/kernel.h:97` | `#define KEY_PGDN` |
| `KEY_PGDN_SEQ` | macro | `headers/kernel.h:107` | `#define KEY_PGDN_SEQ` |
| `KEY_PGUP` | macro | `headers/kernel.h:96` | `#define KEY_PGUP` |
| `KEY_PGUP_SEQ` | macro | `headers/kernel.h:106` | `#define KEY_PGUP_SEQ` |
| `KEY_RALT` | macro | `headers/kernel.h:116` | `#define KEY_RALT` |
| `KEY_RCTRL` | macro | `headers/kernel.h:111` | `#define KEY_RCTRL` |
| `KEY_RIGHT` | macro | `headers/kernel.h:109` | `#define KEY_RIGHT` |
| `KEY_RSHIFT` | macro | `headers/kernel.h:91` | `#define KEY_RSHIFT` |
| `KEY_SUPER_L` | macro | `headers/kernel.h:120` | `#define KEY_SUPER_L` |
| `KEY_SUPER_R` | macro | `headers/kernel.h:121` | `#define KEY_SUPER_R` |
| `KEY_TAB` | macro | `headers/kernel.h:119` | `#define KEY_TAB` |
| `KEY_TILDE` | macro | `headers/kernel.h:114` | `#define KEY_TILDE` |
| `KEY_UP` | macro | `headers/kernel.h:94` | `#define KEY_UP` |
| `KFD_MAX` | macro | `headers/kernel.h:837` | `#define KFD_MAX` |
| `KMALLOC_PAGE` | macro | `headers/kernel.h:175` | `#define KMALLOC_PAGE` |
| `KPROG_MAX` | macro | `headers/kernel.h:615` | `#define KPROG_MAX` |
| `KProg` | struct | `headers/kernel.h:622` | `` |
| `KSYM_MAX` | macro | `headers/kernel.h:614` | `#define KSYM_MAX` |
| `KSym` | struct | `headers/kernel.h:617` | `` |
| `LDSO_REGION_BASE` | macro | `headers/kernel.h:144` | `#define LDSO_REGION_BASE` |
| `LDSO_REGION_END` | macro | `headers/kernel.h:146` | `#define LDSO_REGION_END` |
| `LDSO_REGION_SIZE` | macro | `headers/kernel.h:145` | `#define LDSO_REGION_SIZE` |
| `LINUX_PROT_EXEC` | macro | `headers/kernel.h:796` | `#define LINUX_PROT_EXEC` |
| `LINUX_PROT_READ` | macro | `headers/kernel.h:794` | `#define LINUX_PROT_READ` |
| `LINUX_PROT_WRITE` | macro | `headers/kernel.h:795` | `#define LINUX_PROT_WRITE` |
| `PCI_MMIO_SIZE` | macro | `headers/kernel.h:161` | `#define PCI_MMIO_SIZE` |
| `PTE_DEMAND` | macro | `headers/kernel.h:790` | `#define PTE_DEMAND` |
| `PTE_DEMAND_EXEC` | macro | `headers/kernel.h:793` | `#define PTE_DEMAND_EXEC` |
| `PTE_DEMAND_READ` | macro | `headers/kernel.h:791` | `#define PTE_DEMAND_READ` |
| `PTE_DEMAND_WRITE` | macro | `headers/kernel.h:792` | `#define PTE_DEMAND_WRITE` |
| `RAMDISK_FNAME_LEN` | macro | `headers/kernel.h:234` | `#define RAMDISK_FNAME_LEN` |
| `RAMDISK_FNAME_LEN` | function | `headers/kernel.h:250` | `* RAMDISK_FNAME_LEN (fs_resolve guarantees it);` |
| `RAMDISK_MAX_FILES` | macro | `headers/kernel.h:224` | `#define RAMDISK_MAX_FILES` |
| `RDFile` | struct | `headers/kernel.h:236` | `` |
| `RD_DATA_MAX` | macro | `headers/kernel.h:260` | `#define RD_DATA_MAX` |
| `SYS_KSTK_BASE` | macro | `headers/kernel.h:152` | `#define SYS_KSTK_BASE` |
| `SYS_KSTK_TOP` | macro | `headers/kernel.h:151` | `#define SYS_KSTK_TOP` |
| `USER_BRK_END` | macro | `headers/kernel.h:140` | `#define USER_BRK_END` |
| `USER_HEAP_CEIL` | macro | `headers/kernel.h:754` | `#define USER_HEAP_CEIL` |
| `USER_LOAD_BASE` | macro | `headers/kernel.h:135` | `#define USER_LOAD_BASE` |
| `USER_LOAD_END` | macro | `headers/kernel.h:136` | `#define USER_LOAD_END` |
| `USER_STACK_BASE` | macro | `headers/kernel.h:139` | `#define USER_STACK_BASE` |
| `USER_STACK_SIZE` | macro | `headers/kernel.h:137` | `#define USER_STACK_SIZE` |
| `USER_STACK_TOP` | macro | `headers/kernel.h:138` | `#define USER_STACK_TOP` |
| `VFS_DRIVER_LEN` | macro | `headers/kernel.h:377` | `#define VFS_DRIVER_LEN` |
| `VFS_MAX_MOUNTS` | macro | `headers/kernel.h:375` | `#define VFS_MAX_MOUNTS` |
| `VFS_NAME_MAX` | macro | `headers/kernel.h:337` | `#define VFS_NAME_MAX` |
| `VFS_PREFIX_LEN` | macro | `headers/kernel.h:376` | `#define VFS_PREFIX_LEN` |
| `VGA_BASE` | macro | `headers/kernel.h:25` | `#define VGA_BASE` |
| `VGA_COLS` | macro | `headers/kernel.h:26` | `#define VGA_COLS` |
| `VGA_ROWS` | macro | `headers/kernel.h:27` | `#define VGA_ROWS` |
| `block_init` | function | `headers/kernel.h:959` | `void block_init(void);` |
| `block_read` | function | `headers/kernel.h:960` | `int block_read(unsigned int block_num, void *buf);` |
| `block_read_multi` | function | `headers/kernel.h:962` | `int block_read_multi(unsigned int block_num, unsigned int count, void *buf);` |
| `block_total` | function | `headers/kernel.h:964` | `unsigned int block_total(void);` |
| `block_write` | function | `headers/kernel.h:961` | `int block_write(unsigned int block_num, const void *buf);` |
| `block_write_multi` | function | `headers/kernel.h:963` | `int block_write_multi(unsigned int block_num, unsigned int count, const void *buf);` |
| `bootlog_mark` | function | `headers/kernel.h:934` | `void bootlog_mark(const char *name);` |
| `bootlog_report` | function | `headers/kernel.h:935` | `void bootlog_report(void);` |
| `clip_clear` | function | `headers/kernel.h:601` | `void clip_clear(void);` |
| `clip_get` | function | `headers/kernel.h:600` | `int clip_get(char *out, unsigned long cap);` |
| `clip_len_get` | function | `headers/kernel.h:602` | `int clip_len_get(void);` |
| `clip_set` | function | `headers/kernel.h:599` | `int clip_set(const char *data, unsigned long len);` |
| `console_flush` | function | `headers/kernel.h:52` | `void console_flush(int now);` |
| `console_getc` | function | `headers/kernel.h:576` | `int console_getc(void);` |
| `console_input_pending` | function | `headers/kernel.h:579` | `int console_input_pending(void);` |
| `console_lock` | variable | `headers/kernel.h:40` | `extern spinlock_t console_lock;` |
| `console_peek` | function | `headers/kernel.h:578` | `int console_peek(void);` |
| `console_stdin_active` | function | `headers/kernel.h:592` | `int console_stdin_active(void);` |
| `console_stdin_clear` | function | `headers/kernel.h:591` | `void console_stdin_clear(void);` |
| `console_stdin_push` | function | `headers/kernel.h:590` | `int console_stdin_push(const char *data, unsigned long len);` |
| `console_tty_read` | function | `headers/kernel.h:577` | `long console_tty_read(char *buf, unsigned cnt);` |
| `console_turn_begin` | function | `headers/kernel.h:53` | `void console_turn_begin(console_turn_t *turn);` |
| `console_turn_end` | function | `headers/kernel.h:54` | `void console_turn_end(const console_turn_t *turn);` |
| `console_turn_t` | struct | `headers/kernel.h:47` | `` |
| `cow_drop_ref` | function | `headers/kernel.h:803` | `int cow_drop_ref(unsigned long phys);` |
| `cow_page_shared` | function | `headers/kernel.h:823` | `int cow_page_shared(unsigned long phys);` |
| `cow_release_window` | function | `headers/kernel.h:821` | `void cow_release_window(unsigned long cr3);` |
| `cow_resolve` | function | `headers/kernel.h:819` | `int cow_resolve(unsigned long cr3, unsigned long va);` |
| `cow_shared` | function | `headers/kernel.h:822` | `int cow_shared(void);` |
| `desktop_launch` | function | `headers/kernel.h:668` | `void desktop_launch(const char *cmd);` |
| `dlmalloc_calloc` | function | `headers/kernel.h:188` | `void *dlmalloc_calloc(unsigned long nmemb, unsigned long size);` |
| `dlmalloc_free` | function | `headers/kernel.h:187` | `void dlmalloc_free(void *ptr);` |
| `dlmalloc_init` | function | `headers/kernel.h:181` | `void dlmalloc_init(unsigned long size);` |
| `dlmalloc_malloc` | function | `headers/kernel.h:185` | `void *dlmalloc_malloc(unsigned long size);` |
| `dlmalloc_memalign` | function | `headers/kernel.h:186` | `void *dlmalloc_memalign(unsigned long align, unsigned long size);` |
| `dlmalloc_realloc` | function | `headers/kernel.h:189` | `void *dlmalloc_realloc(void *ptr, unsigned long size);` |
| `dlmalloc_usage` | function | `headers/kernel.h:191` | `void dlmalloc_usage(unsigned long *used, unsigned long *free_b, unsigned long *arena);` |
| `elf_load` | function | `headers/kernel.h:756` | `void *elf_load(void *data, unsigned size, void **base_out);` |
| `elf_static_end` | function | `headers/kernel.h:760` | `unsigned long elf_static_end(const void *data);` |
| `elf_wants_process` | function | `headers/kernel.h:758` | `int elf_wants_process(const void *data, unsigned size);` |
| `epoll_poll_revents` | function | `headers/kernel.h:862` | `int epoll_poll_revents(KFILE *f);` |
| `epoll_release` | function | `headers/kernel.h:863` | `void epoll_release(struct epoll_state *st);` |
| `epoll_state` | struct | `headers/kernel.h:427` | `` |
| `exec_exit_code` | variable | `headers/kernel.h:660` | `extern int exec_exit_code;` |
| `exec_initial_brk` | function | `headers/kernel.h:759` | `unsigned long exec_initial_brk(unsigned long end);` |
| `exec_return` | variable | `headers/kernel.h:659` | `extern kjmpbuf exec_return;` |
| `fault` | function | `headers/kernel.h:816` | `* fixes one write fault (0 = resume), cow_release_window drops a * dying window's shares ahead of pt_free_user. */...` |
| `fd_lock` | variable | `headers/kernel.h:856` | `extern spinlock_t fd_lock;` |
| `fd_lock` | function | `headers/kernel.h:899` | `* fd_lock (never nested, never held across yields);` |
| `file_operations` | type_alias | `headers/kernel.h:370` | `typedef vfs_ops_t file_operations;` |
| `fs_cwd` | variable | `headers/kernel.h:391` | `extern char fs_cwd[];` |
| `fs_dir_exists` | function | `headers/kernel.h:267` | `int fs_dir_exists(const char *dir);` |
| `fs_is_dir` | function | `headers/kernel.h:268` | `int fs_is_dir(const char *resolved);` |
| `fs_lock` | variable | `headers/kernel.h:901` | `extern spinlock_t fs_lock;` |
| `fs_rename` | function | `headers/kernel.h:510` | `int fs_rename(const char *oldr, const char *newr);` |
| `fs_resolve` | function | `headers/kernel.h:266` | `int fs_resolve(const char *path, char *out, unsigned cap);` |
| `g_brk` | variable | `headers/kernel.h:713` | `extern unsigned long g_brk;` |
| `g_brk_limit` | variable | `headers/kernel.h:714` | `extern unsigned long g_brk_limit;` |
| `ide_init` | function | `headers/kernel.h:950` | `void ide_init(void);` |
| `ide_present` | function | `headers/kernel.h:956` | `int ide_present(void);` |
| `ide_read_sector` | function | `headers/kernel.h:953` | `int ide_read_sector(unsigned int lba, void *buf);` |
| `ide_read_sectors` | function | `headers/kernel.h:951` | `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf);` |
| `ide_total_sectors` | function | `headers/kernel.h:955` | `unsigned int ide_total_sectors(void);` |
| `ide_write_sector` | function | `headers/kernel.h:954` | `int ide_write_sector(unsigned int lba, const void *buf);` |
| `ide_write_sectors` | function | `headers/kernel.h:952` | `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf);` |
| `k_exec_user` | function | `headers/kernel.h:647` | `int k_exec_user(void *entry, int argc, char **argv);` |
| `k_register_process` | function | `headers/kernel.h:639` | `void k_register_process(const char *name, void *proc_entry);` |
| `k_register_program` | function | `headers/kernel.h:638` | `void k_register_program(const char *name, prog_entry_t entry);` |
| `k_register_symbol` | function | `headers/kernel.h:640` | `void k_register_symbol(const char *name, void *addr);` |
| `k_run_on_stack` | function | `headers/kernel.h:652` | `int k_run_on_stack(void *stack_top, prog_entry_t entry, int argc, char **argv);` |
| `k_run_rel` | function | `headers/kernel.h:648` | `int k_run_rel(prog_entry_t entry, int argc, char **argv);` |
| `k_spawn` | function | `headers/kernel.h:637` | `int k_spawn(const char *name, int argc, char **argv);` |
| `k_user_fault_return` | function | `headers/kernel.h:967` | `void k_user_fault_return(void);` |
| `kallocator_init` | function | `headers/kernel.h:173` | `void kallocator_init(void);` |
| `katol` | function | `headers/kernel.h:543` | `long katol(const char *s);` |
| `kbd_available` | function | `headers/kernel.h:124` | `int kbd_available(void);` |
| `kbd_read` | function | `headers/kernel.h:123` | `int kbd_read(void);` |
| `kbd_reset_for_shell` | function | `headers/kernel.h:125` | `void kbd_reset_for_shell(void);` |
| `kcalloc` | function | `headers/kernel.h:171` | `void *kcalloc(unsigned long nmemb, unsigned long size);` |
| `kernel_end` | variable | `headers/kernel.h:904` | `extern unsigned long kernel_end;` |
| `kerrno` | variable | `headers/kernel.h:507` | `extern int kerrno;` |
| `kevent_create` | function | `headers/kernel.h:892` | `KFILE *kevent_create(unsigned long long initval, int semaphore);` |
| `kevent_read` | function | `headers/kernel.h:893` | `long kevent_read(KFILE *f, unsigned long long *out);` |
| `kevent_readable` | function | `headers/kernel.h:895` | `int kevent_readable(KFILE *f);` |
| `kevent_writable` | function | `headers/kernel.h:896` | `int kevent_writable(KFILE *f);` |
| `kevent_write` | function | `headers/kernel.h:894` | `long kevent_write(KFILE *f, unsigned long long v);` |
| `kexit` | function | `headers/kernel.h:649` | `void kexit(int code);` |
| `kfclose` | function | `headers/kernel.h:476` | `int kfclose(KFILE *f);` |
| `kfd_claim_file` | function | `headers/kernel.h:861` | `long kfd_claim_file(KFILE *f, int cloexec);` |
| `kfd_get` | function | `headers/kernel.h:857` | `KFILE *kfd_get(int fd);` |
| `kfd_override` | function | `headers/kernel.h:869` | `KFILE *kfd_override(int fd, KFILE *f);` |
| `kfd_poll_revents` | function | `headers/kernel.h:878` | `int kfd_poll_revents(int fd);` |
| `kfd_put` | function | `headers/kernel.h:858` | `void kfd_put(KFILE *f);` |
| `kfd_same_file` | function | `headers/kernel.h:860` | `int kfd_same_file(int fd, KFILE *f);` |
| `kfd_view` | struct | `headers/kernel.h:847` | `` |
| `kfflush` | function | `headers/kernel.h:520` | `int kfflush(KFILE *f);` |
| `kfgetc` | function | `headers/kernel.h:511` | `int kfgetc(KFILE *f);` |
| `kfgets` | function | `headers/kernel.h:512` | `char *kfgets(char *buf, int size, KFILE *f);` |
| `kfile` | struct | `headers/kernel.h:429` | `` |
| `kfile_getdents64` | function | `headers/kernel.h:473` | `long kfile_getdents64(KFILE *f, char *out, unsigned long cap);` |
| `kfile_load_persistent` | function | `headers/kernel.h:474` | `int kfile_load_persistent(const char *path, char *buf, unsigned cap);` |
| `kfile_pread` | function | `headers/kernel.h:883` | `long kfile_pread(KFILE *f, char *buf, long cnt, unsigned long long off);` |
| `kfile_pwrite` | function | `headers/kernel.h:884` | `long kfile_pwrite(KFILE *f, const char *buf, long cnt, unsigned long long off);` |
| `kfile_revents` | function | `headers/kernel.h:886` | `int kfile_revents(KFILE *f);` |
| `kfile_save_persistent` | function | `headers/kernel.h:475` | `int kfile_save_persistent(const char *path, const char *tmp, const char *buf, unsigned len);` |
| `kfile_stderr` | function | `headers/kernel.h:528` | `KFILE *kfile_stderr(void);` |
| `kfile_stdin` | function | `headers/kernel.h:526` | `KFILE *kfile_stdin(void);` |
| `kfile_stdout` | function | `headers/kernel.h:527` | `KFILE *kfile_stdout(void);` |
| `kfile_truncate` | function | `headers/kernel.h:885` | `long kfile_truncate(KFILE *f, unsigned long long size);` |
| `kfile_user_read` | function | `headers/kernel.h:881` | `long kfile_user_read(KFILE *f, char *buf, long cnt);` |
| `kfile_user_write` | function | `headers/kernel.h:882` | `long kfile_user_write(KFILE *f, const char *buf, long cnt);` |
| `kfopen` | function | `headers/kernel.h:465` | `KFILE *kfopen(const char *path, const char *mode);` |
| `kfopen_dir` | function | `headers/kernel.h:469` | `KFILE *kfopen_dir(const char *resolved);` |
| `kfprintf` | function | `headers/kernel.h:547` | `int kfprintf(KFILE *f, const char *fmt, ...);` |
| `kfputc` | function | `headers/kernel.h:519` | `int kfputc(int c, KFILE *f);` |
| `kfputs` | function | `headers/kernel.h:518` | `int kfputs(const char *s, KFILE *f);` |
| `kfread` | function | `headers/kernel.h:514` | `unsigned long kfread(void *ptr, unsigned long size, unsigned long nmemb, KFILE *f);` |
| `kfree` | function | `headers/kernel.h:170` | `void kfree(void *ptr);` |
| `kfree_aligned` | function | `headers/kernel.h:177` | `void kfree_aligned(void *ptr);` |
| `kfseek` | function | `headers/kernel.h:516` | `int kfseek(KFILE *f, long offset, int whence);` |
| `kftell` | function | `headers/kernel.h:517` | `long kftell(KFILE *f);` |
| `kfungetc` | function | `headers/kernel.h:513` | `int kfungetc(int c, KFILE *f);` |
| `kfwrite` | function | `headers/kernel.h:515` | `unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long nmemb, KFILE *f);` |
| `kheap_guard_scan` | function | `headers/kernel.h:165` | `void kheap_guard_scan(long call);` |
| `kheap_guard_scan` | macro | `headers/kernel.h:167` | `#define kheap_guard_scan(call)` |
| `kheap_size` | variable | `headers/kernel.h:184` | `extern unsigned long kheap_size;` |
| `kjmpbuf` | struct | `headers/kernel.h:656` | `` |
| `klog` | function | `headers/kernel.h:564` | `void klog(log_level_t level, log_subsystem_t subsys, const char *fmt, ...);` |
| `klog_disable` | function | `headers/kernel.h:570` | `void klog_disable(void);` |
| `klog_enable` | function | `headers/kernel.h:571` | `void klog_enable(void);` |
| `klog_hexdump` | function | `headers/kernel.h:566` | `void klog_hexdump(log_level_t level, log_subsystem_t subsys, const void *data, unsigned long len, const char *label);` |
| `klog_set_level` | function | `headers/kernel.h:568` | `void klog_set_level(log_level_t level);` |
| `klog_set_subsys_level` | function | `headers/kernel.h:569` | `void klog_set_subsys_level(log_subsystem_t subsys, log_level_t level);` |
| `klongjmp` | function | `headers/kernel.h:658` | `void klongjmp(void *buf, int val) __attribute__((noreturn));` |
| `kmalloc` | function | `headers/kernel.h:163` | `void *kmalloc(unsigned long size);` |
| `kmalloc_aligned` | function | `headers/kernel.h:174` | `void *kmalloc_aligned(unsigned long size, unsigned long align);` |
| `kmalloc_fail_after` | variable | `headers/kernel.h:169` | `extern long kmalloc_fail_after;` |
| `kmalloc_page` | function | `headers/kernel.h:176` | `void *kmalloc_page(void);` |
| `kmemcmp` | function | `headers/kernel.h:541` | `int kmemcmp(const void *a, const void *b, unsigned long n);` |
| `kmemcpy` | function | `headers/kernel.h:539` | `void *kmemcpy(void *dst, const void *src, unsigned long n);` |
| `kmemmove` | function | `headers/kernel.h:542` | `void *kmemmove(void *dst, const void *src, unsigned long n);` |
| `kmemset` | function | `headers/kernel.h:540` | `void *kmemset(void *dst, int c, unsigned long n);` |
| `kmm_make_uncached` | function | `headers/kernel.h:811` | `int kmm_make_uncached(unsigned long phys, unsigned long len);` |
| `kpipe_empty_wopen` | function | `headers/kernel.h:871` | `int kpipe_empty_wopen(KFILE *f);` |
| `kpipe_is_write_end` | function | `headers/kernel.h:872` | `int kpipe_is_write_end(KFILE *f);` |
| `kpipe_pair` | function | `headers/kernel.h:870` | `int kpipe_pair(KFILE **rend_out, KFILE **wend_out);` |
| `kpipe_state` | function | `headers/kernel.h:875` | `int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen);` |
| `kprintf` | function | `headers/kernel.h:546` | `int kprintf(const char *fmt, ...);` |
| `kprog_count` | variable | `headers/kernel.h:632` | `extern int kprog_count;` |
| `kprog_lookup` | function | `headers/kernel.h:635` | `KProg *kprog_lookup(const char *name);` |
| `kprog_slot` | function | `headers/kernel.h:634` | `KProg *kprog_slot(const char *name);` |
| `kprog_table` | variable | `headers/kernel.h:631` | `extern KProg kprog_table[];` |
| `krealloc` | function | `headers/kernel.h:172` | `void *krealloc(void *ptr, unsigned long size);` |
| `krewind` | function | `headers/kernel.h:521` | `void krewind(KFILE *f);` |
| `ksetjmp` | function | `headers/kernel.h:657` | `int ksetjmp(void *buf) __attribute__((returns_twice));` |
| `ksnprintf` | function | `headers/kernel.h:549` | `int ksnprintf(char *buf, unsigned long size, const char *fmt, ...);` |
| `ksprintf` | function | `headers/kernel.h:548` | `int ksprintf(char *buf, const char *fmt, ...);` |
| `kstderr` | variable | `headers/kernel.h:525` | `extern KFILE *kstderr;` |
| `kstdin` | variable | `headers/kernel.h:523` | `extern KFILE *kstdin;` |
| `kstdout` | variable | `headers/kernel.h:524` | `extern KFILE *kstdout;` |
| `kstrchr` | function | `headers/kernel.h:537` | `char *kstrchr(const char *s, int c);` |
| `kstrcmp` | function | `headers/kernel.h:535` | `int kstrcmp(const char *a, const char *b);` |
| `kstrcpy` | function | `headers/kernel.h:532` | `char *kstrcpy(char *dst, const char *src);` |
| `kstrlen` | function | `headers/kernel.h:531` | `unsigned long kstrlen(const char *s);` |
| `kstrncat` | function | `headers/kernel.h:534` | `char *kstrncat(char *dst, const char *src, unsigned long n);` |
| `kstrncmp` | function | `headers/kernel.h:536` | `int kstrncmp(const char *a, const char *b, unsigned long n);` |
| `kstrncpy` | function | `headers/kernel.h:533` | `char *kstrncpy(char *dst, const char *src, unsigned long n);` |
| `kstrstr` | function | `headers/kernel.h:538` | `char *kstrstr(const char *hay, const char *ndl);` |
| `ksym_count` | variable | `headers/kernel.h:630` | `extern int ksym_count;` |
| `ksym_resolve` | function | `headers/kernel.h:636` | `void *ksym_resolve(const char *name);` |
| `ksym_table` | variable | `headers/kernel.h:629` | `extern KSym ksym_table[];` |
| `ksyscall` | function | `headers/kernel.h:830` | `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);` |
| `ktime_ms` | function | `headers/kernel.h:929` | `unsigned long ktime_ms(void);` |
| `ktime_us` | function | `headers/kernel.h:930` | `unsigned long ktime_us(void);` |
| `ldso_bind_into` | function | `headers/kernel.h:770` | `int ldso_bind_into(void *data, unsigned size, unsigned long base, unsigned long cr3, vma_ctx_t *vma);` |
| `ldso_pseudo_read` | function | `headers/kernel.h:773` | `int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len);` |
| `ldso_pseudo_stat` | function | `headers/kernel.h:772` | `int ldso_pseudo_stat(int ino, unsigned long *size_out);` |
| `load_exec_elf` | function | `headers/kernel.h:757` | `void *load_exec_elf(void *data, unsigned size);` |
| `load_exec_elf_into` | function | `headers/kernel.h:761` | `void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3, unsigned long *brk_out, unsigned long *base_out);` |
| `minfo_sleep_init` | function | `headers/kernel.h:65` | `void minfo_sleep_init(int tick_ok);` |
| `minfo_tick_wake` | function | `headers/kernel.h:66` | `void minfo_tick_wake(void *ctx);` |
| `minifs_mkdir_p` | function | `headers/kernel.h:390` | `int minifs_mkdir_p(const char *resolved);` |
| `mm_anon_fault` | function | `headers/kernel.h:800` | `int mm_anon_fault(unsigned long cr3, unsigned long va, int write);` |
| `mm_anon_release` | function | `headers/kernel.h:802` | `void mm_anon_release(unsigned long cr3, unsigned long base, unsigned long len);` |
| `mm_anon_reserve` | function | `headers/kernel.h:798` | `int mm_anon_reserve(unsigned long cr3, unsigned long base, unsigned long len, unsigned long prot);` |
| `mm_copy_user_page` | function | `headers/kernel.h:812` | `int mm_copy_user_page(unsigned long dst_cr3, unsigned long src_cr3, unsigned long va);` |
| `mm_demand_pte` | function | `headers/kernel.h:797` | `unsigned long mm_demand_pte(unsigned long prot);` |
| `mm_file_break` | function | `headers/kernel.h:779` | `int mm_file_break(unsigned long cr3, unsigned long va);` |
| `mm_file_fault` | function | `headers/kernel.h:778` | `int mm_file_fault(unsigned long cr3, unsigned long va);` |
| `mm_file_page_phys` | function | `headers/kernel.h:780` | `unsigned long mm_file_page_phys(unsigned long cr3, unsigned long va);` |
| `mm_file_range_release` | function | `headers/kernel.h:781` | `void mm_file_range_release(unsigned long cr3, unsigned long base, unsigned long len, int ino, unsigned long off, int...` |
| `mm_setup_protections` | function | `headers/kernel.h:702` | `void mm_setup_protections(void);` |
| `mm_user_ensure_page` | function | `headers/kernel.h:775` | `int mm_user_ensure_page(unsigned long cr3, unsigned long va);` |
| `mm_user_map_page` | function | `headers/kernel.h:776` | `int mm_user_map_page(unsigned long cr3, unsigned long va, unsigned long phys, int write, int exec);` |
| `mm_user_pte_update` | function | `headers/kernel.h:705` | `void mm_user_pte_update(unsigned long vaddr, int exec, unsigned long cr3);` |
| `mm_user_set_exec` | function | `headers/kernel.h:706` | `void mm_user_set_exec(unsigned long start, unsigned long end, unsigned long cr3);` |
| `name` | type_alias | `headers/kernel.h:338` | `typedef struct vfs_dirent { char name[VFS_NAME_MAX + 1];` |
| `panic_screen` | function | `headers/kernel.h:595` | `void panic_screen(unsigned long vector, unsigned long err, unsigned long rip, unsigned long rsp, unsigned long rbp...` |
| `pcspk_get_volume` | function | `headers/kernel.h:942` | `unsigned pcspk_get_volume(void);` |
| `pcspk_init` | function | `headers/kernel.h:938` | `void pcspk_init(void);` |
| `pcspk_off` | function | `headers/kernel.h:940` | `void pcspk_off(void);` |
| `pcspk_release` | function | `headers/kernel.h:944` | `void pcspk_release(int pid);` |
| `pcspk_set_owner` | function | `headers/kernel.h:943` | `void pcspk_set_owner(int pid);` |
| `pcspk_set_volume` | function | `headers/kernel.h:941` | `void pcspk_set_volume(unsigned volume);` |
| `pcspk_tone` | function | `headers/kernel.h:939` | `void pcspk_tone(unsigned freq);` |
| `port_ramdisk_end` | variable | `headers/kernel.h:910` | `extern char port_ramdisk[], port_ramdisk_end[];` |
| `pt_clone_user_empty` | function | `headers/kernel.h:774` | `unsigned long pt_clone_user_empty(void);` |
| `pt_page_alloc` | function | `headers/kernel.h:703` | `void *pt_page_alloc(void);` |
| `pt_page_free` | function | `headers/kernel.h:704` | `void pt_page_free(void *ptr);` |
| `pt_page_owned` | function | `headers/kernel.h:801` | `int pt_page_owned(unsigned long phys);` |
| `ramdisk_count` | function | `headers/kernel.h:255` | `int ramdisk_count(void);` |
| `ramdisk_create` | function | `headers/kernel.h:246` | `RDFile *ramdisk_create(const char *name, unsigned size);` |
| `ramdisk_delete` | function | `headers/kernel.h:248` | `int ramdisk_delete(RDFile *f);` |
| `ramdisk_end` | variable | `headers/kernel.h:906` | `extern char ramdisk_end[];` |
| `ramdisk_file_name` | function | `headers/kernel.h:256` | `const char *ramdisk_file_name(int idx);` |
| `ramdisk_init` | function | `headers/kernel.h:242` | `void ramdisk_init(void);` |
| `ramdisk_list` | function | `headers/kernel.h:253` | `int ramdisk_list(RDFile **out, int max);` |
| `ramdisk_open` | function | `headers/kernel.h:243` | `RDFile *ramdisk_open(const char *name);` |
| `ramdisk_read` | function | `headers/kernel.h:244` | `int ramdisk_read(RDFile *f, void *buf, unsigned offset, unsigned len);` |
| `ramdisk_rename` | function | `headers/kernel.h:252` | `int ramdisk_rename(const char *oldname, const char *newname);` |
| `ramdisk_resize` | function | `headers/kernel.h:247` | `int ramdisk_resize(RDFile *f, unsigned newsize);` |
| `ramdisk_setup_from` | function | `headers/kernel.h:254` | `void ramdisk_setup_from(void *data, unsigned size);` |
| `ramdisk_size` | variable | `headers/kernel.h:907` | `extern char ramdisk_size[];` |
| `ramdisk_start` | variable | `headers/kernel.h:905` | `extern char ramdisk_start[];` |
| `ramdisk_usage` | function | `headers/kernel.h:258` | `void ramdisk_usage(unsigned *used, unsigned *cap, unsigned *max);` |
| `ramdisk_write` | function | `headers/kernel.h:245` | `int ramdisk_write(RDFile *f, const void *buf, unsigned offset, unsigned len);` |
| `redirect_active` | function | `headers/kernel.h:589` | `int redirect_active(void);` |
| `redirect_begin` | function | `headers/kernel.h:582` | `int redirect_begin(void);` |
| `redirect_commit` | function | `headers/kernel.h:583` | `int redirect_commit(const char *path, int append_mode);` |
| `redirect_discard` | function | `headers/kernel.h:588` | `void redirect_discard(void);` |
| `redirect_pending` | function | `headers/kernel.h:585` | `unsigned long redirect_pending(void);` |
| `redirect_resume` | function | `headers/kernel.h:581` | `void redirect_resume(int was);` |
| `redirect_suspend` | function | `headers/kernel.h:580` | `int redirect_suspend(void);` |
| `redirect_take` | function | `headers/kernel.h:584` | `char *redirect_take(unsigned long *len_out);` |
| `redirect_take_into` | function | `headers/kernel.h:586` | `unsigned long redirect_take_into(char *dst, unsigned long cap, unsigned long *len_out);` |
| `refused` | function | `headers/kernel.h:809` | `* refused (see kernel/mm/paging.c for the fail-closed list). */ unsigned long kmm_map_device(unsigned long phys...` |
| `register_libc_symbols` | function | `headers/kernel.h:644` | `void register_libc_symbols(void);` |
| `rtc_read_tod` | function | `headers/kernel.h:947` | `int rtc_read_tod(int *hour, int *min, int *sec);` |
| `sb_capture_row0` | function | `headers/kernel.h:70` | `void sb_capture_row0(void);` |
| `sb_get_char` | function | `headers/kernel.h:74` | `char sb_get_char(int row, int col);` |
| `sb_get_count` | function | `headers/kernel.h:72` | `int sb_get_count(void);` |
| `sb_get_head` | function | `headers/kernel.h:73` | `int sb_get_head(void);` |
| `sb_init` | function | `headers/kernel.h:69` | `void sb_init(void);` |
| `sb_reset` | function | `headers/kernel.h:71` | `void sb_reset(void);` |
| `sc_record_dump` | function | `headers/kernel.h:80` | `void sc_record_dump(int pid);` |
| `ser_e_cpu` | variable | `headers/kernel.h:82` | `extern unsigned long ser_e_ra, ser_e_cpu;` |
| `serial_available` | function | `headers/kernel.h:83` | `int serial_available(void);` |
| `serial_e_count` | function | `headers/kernel.h:81` | `unsigned long serial_e_count(void);` |
| `serial_getc` | function | `headers/kernel.h:85` | `int serial_getc(void);` |
| `serial_init` | function | `headers/kernel.h:77` | `void serial_init(void);` |
| `serial_irq_enable` | function | `headers/kernel.h:84` | `void serial_irq_enable(void);` |
| `serial_putc` | function | `headers/kernel.h:78` | `void serial_putc(char c);` |
| `serial_puts` | function | `headers/kernel.h:79` | `void serial_puts(const char *s);` |
| `setup_user_stack` | function | `headers/kernel.h:661` | `unsigned long *setup_user_stack(char *sbase, unsigned long ssize, int argc, char **argv);` |
| `shell_exec_builtin` | function | `headers/kernel.h:606` | `void shell_exec_builtin(int argc, char **argv);` |
| `shell_fg_active` | variable | `headers/kernel.h:695` | `extern volatile int shell_fg_active;` |
| `shell_focus_park` | function | `headers/kernel.h:692` | `void shell_focus_park(void);` |
| `shell_focus_restore` | function | `headers/kernel.h:693` | `void shell_focus_restore(void);` |
| `shell_init` | function | `headers/kernel.h:574` | `void shell_init(void);` |
| `shell_queue_launch` | function | `headers/kernel.h:669` | `void shell_queue_launch(const char *cmd);` |
| `shell_read_elf_bytes` | function | `headers/kernel.h:605` | `int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size);` |
| `shell_readline_active` | function | `headers/kernel.h:691` | `int shell_readline_active(void);` |
| `shell_report` | function | `headers/kernel.h:609` | `void shell_report(const char *what, const char *detail);` |
| `shell_report_crash` | function | `headers/kernel.h:608` | `void shell_report_crash(const char *name);` |
| `shell_report_exit` | function | `headers/kernel.h:607` | `void shell_report_exit(int code);` |
| `shell_run` | function | `headers/kernel.h:575` | `void shell_run(void);` |
| `shell_run_any` | function | `headers/kernel.h:604` | `int shell_run_any(const char *name, int argc, char **argv);` |
| `shell_take_redirect` | function | `headers/kernel.h:603` | `int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode);` |
| `swap_in` | function | `headers/kernel.h:710` | `int swap_in(void);` |
| `swap_out` | function | `headers/kernel.h:709` | `int swap_out(unsigned long window_sz);` |
| `sys_linux_epoll_create1` | function | `headers/kernel.h:865` | `long sys_linux_epoll_create1(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_epoll_ctl` | function | `headers/kernel.h:866` | `long sys_linux_epoll_ctl(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_epoll_pwait` | function | `headers/kernel.h:868` | `long sys_linux_epoll_pwait(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_epoll_wait` | function | `headers/kernel.h:867` | `long sys_linux_epoll_wait(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `sys_linux_ppoll` | function | `headers/kernel.h:864` | `long sys_linux_ppoll(long a1, long a2, long a3, long a4, long a5, long a6);` |
| `syscall_init` | function | `headers/kernel.h:826` | `void syscall_init(void);` |
| `syscall_name` | function | `headers/kernel.h:836` | `const char *syscall_name(long n);` |
| `syscall_trace_enabled` | function | `headers/kernel.h:831` | `long syscall_trace_enabled(void);` |
| `syscall_trace_set` | function | `headers/kernel.h:832` | `void syscall_trace_set(int on);` |
| `syscall_trace_shown` | function | `headers/kernel.h:835` | `unsigned long syscall_trace_shown(void);` |
| `syscall_trace_verbose_enabled` | function | `headers/kernel.h:833` | `long syscall_trace_verbose_enabled(void);` |
| `syscall_trace_verbose_set` | function | `headers/kernel.h:834` | `void syscall_trace_verbose_set(int on);` |
| `today` | function | `headers/kernel.h:481` | `* cell is correct today (single shared ET_REL window, no miniGCC * threads);` |
| `user_mmap_cur` | variable | `headers/kernel.h:715` | `extern unsigned long user_mmap_cur;` |
| `user_page_present` | function | `headers/kernel.h:820` | `int user_page_present(unsigned long cr3, unsigned long va);` |
| `user_range_ok` | function | `headers/kernel.h:698` | `int user_range_ok(unsigned long p, unsigned long len);` |
| `user_str_ok` | function | `headers/kernel.h:699` | `int user_str_ok(unsigned long p, unsigned long maxlen);` |
| `vfs_close` | function | `headers/kernel.h:384` | `int vfs_close(vfs_file_t *f);` |
| `vfs_dirent` | struct | `headers/kernel.h:338` | `` |
| `vfs_file` | struct | `headers/kernel.h:354` | `` |
| `vfs_fstat` | function | `headers/kernel.h:385` | `int vfs_fstat(vfs_file_t *f, unsigned long *size_out);` |
| `vfs_init` | function | `headers/kernel.h:388` | `void vfs_init(void);` |
| `vfs_list` | function | `headers/kernel.h:378` | `int vfs_list(char prefixes[][VFS_PREFIX_LEN], char drivers[][VFS_DRIVER_LEN], int refs[], int cap);` |
| `vfs_mount_driver` | function | `headers/kernel.h:380` | `int vfs_mount_driver(const char *prefix, const char *driver);` |
| `vfs_open` | function | `headers/kernel.h:381` | `int vfs_open(const char *path, int mode, vfs_file_t *f);` |
| `vfs_ops` | struct | `headers/kernel.h:343` | `` |
| `vfs_owner` | function | `headers/kernel.h:386` | `int vfs_owner(vfs_file_t *f, unsigned *uid, unsigned *gid);` |
| `vfs_read` | function | `headers/kernel.h:382` | `int vfs_read(vfs_file_t *f, void *buf, unsigned long len);` |
| `vfs_readdir` | function | `headers/kernel.h:387` | `int vfs_readdir(const char *path, vfs_dirent_t *ents, int cap);` |
| `vfs_register` | function | `headers/kernel.h:373` | `int vfs_register(const char *prefix, const vfs_ops_t *ops, const char *driver);` |
| `vfs_register_builtins` | function | `headers/kernel.h:389` | `void vfs_register_builtins(void);` |
| `vfs_unregister` | function | `headers/kernel.h:374` | `int vfs_unregister(const char *prefix);` |
| `vfs_write` | function | `headers/kernel.h:383` | `int vfs_write(vfs_file_t *f, const void *buf, unsigned long len);` |
| `vga_clear` | function | `headers/kernel.h:29` | `void vga_clear(void);` |
| `vga_cursor_enable` | function | `headers/kernel.h:35` | `void vga_cursor_enable(int on);` |
| `vga_fb_act_empty` | function | `headers/kernel.h:683` | `int vga_fb_act_empty(void);` |
| `vga_fb_clear_prompt` | function | `headers/kernel.h:686` | `void vga_fb_clear_prompt(void);` |
| `vga_fb_focus_get` | function | `headers/kernel.h:674` | `int vga_fb_focus_get(void);` |
| `vga_fb_focus_id` | function | `headers/kernel.h:673` | `int vga_fb_focus_id(int id);` |
| `vga_fb_focus_next` | function | `headers/kernel.h:672` | `void vga_fb_focus_next(void);` |
| `vga_fb_list_windows` | function | `headers/kernel.h:679` | `void vga_fb_list_windows(void);` |
| `vga_fb_note_prompt` | function | `headers/kernel.h:685` | `void vga_fb_note_prompt(void);` |
| `vga_fb_nterms_get` | function | `headers/kernel.h:675` | `int vga_fb_nterms_get(void);` |
| `vga_fb_park_line` | function | `headers/kernel.h:680` | `void vga_fb_park_line(const char *b, int p);` |
| `vga_fb_prompt_live` | function | `headers/kernel.h:684` | `int vga_fb_prompt_live(void);` |
| `vga_fb_prompted` | function | `headers/kernel.h:687` | `int vga_fb_prompted(void);` |
| `vga_fb_set_gfx_program` | function | `headers/kernel.h:682` | `void vga_fb_set_gfx_program(const char *name);` |
| `vga_fb_term_close_focused` | function | `headers/kernel.h:677` | `int vga_fb_term_close_focused(void);` |
| `vga_fb_term_split` | function | `headers/kernel.h:676` | `int vga_fb_term_split(void);` |
| `vga_fb_tile_all` | function | `headers/kernel.h:678` | `void vga_fb_tile_all(void);` |
| `vga_fb_unpark_line` | function | `headers/kernel.h:681` | `int vga_fb_unpark_line(char *b, int *p);` |
| `vga_get_color` | function | `headers/kernel.h:60` | `char vga_get_color(void);` |
| `vga_get_x` | function | `headers/kernel.h:57` | `int vga_get_x(void);` |
| `vga_get_y` | function | `headers/kernel.h:58` | `int vga_get_y(void);` |
| `vga_gfx_ran_set` | function | `headers/kernel.h:665` | `void vga_gfx_ran_set(int on);` |
| `vga_mode_is_active` | function | `headers/kernel.h:664` | `int vga_mode_is_active(void);` |
| `vga_mode_set` | function | `headers/kernel.h:663` | `void vga_mode_set(int on);` |
| `vga_newline` | function | `headers/kernel.h:34` | `void vga_newline(void);` |
| `vga_putc` | function | `headers/kernel.h:30` | `void vga_putc(char c);` |
| `vga_puts` | function | `headers/kernel.h:31` | `void vga_puts(const char *s);` |
| `vga_scroll` | function | `headers/kernel.h:32` | `void vga_scroll(void);` |
| `vga_set_cursor` | function | `headers/kernel.h:33` | `void vga_set_cursor(int x, int y);` |
| `vga_set_xy` | function | `headers/kernel.h:59` | `void vga_set_xy(int x, int y);` |
| `vnode_t` | type_alias | `headers/kernel.h:371` | `typedef vfs_file_t vnode_t;` |
| `wall_us_now` | function | `headers/kernel.h:931` | `unsigned long wall_us_now(void);` |
| `CONSOLE_IN_H` | macro | `headers/kernel/console_in.h:2` | `#define CONSOLE_IN_H` |
| `Consumers` | function | `headers/kernel/console_in.h:7` | `* Consumers (shell prompt, editor, SPAWN waits, GETC_RAW syscall) include * this header instead of reaching into...` |
| `console_history_page` | function | `headers/kernel/console_in.h:19` | `void console_history_page(int dir);` |
| `console_job_get` | function | `headers/kernel/console_in.h:31` | `int console_job_get(void);` |
| `console_job_try` | function | `headers/kernel/console_in.h:30` | `int console_job_try(void);` |
| `console_peek` | function | `headers/kernel/console_in.h:22` | `int console_peek(void);` |
| `console_raw_get` | function | `headers/kernel/console_in.h:27` | `int console_raw_get(void);` |
| `console_raw_try` | function | `headers/kernel/console_in.h:26` | `int console_raw_try(void);` |
| `console_stdin_active` | function | `headers/kernel/console_in.h:44` | `int console_stdin_active(void);` |
| `console_stdin_clear` | function | `headers/kernel/console_in.h:43` | `void console_stdin_clear(void);` |
| `console_stdin_push` | function | `headers/kernel/console_in.h:42` | `int console_stdin_push(const char *data, unsigned long len);` |
| `console_ungetc` | function | `headers/kernel/console_in.h:35` | `void console_ungetc(unsigned char c);` |
| `CURSOR_H` | macro | `headers/kernel/vga_cursor.h:13` | `#define CURSOR_H` |
| `CURSOR_W` | macro | `headers/kernel/vga_cursor.h:12` | `#define CURSOR_W` |
| `VGA_CURSOR_H` | macro | `headers/kernel/vga_cursor.h:2` | `#define VGA_CURSOR_H` |

Next: [SYMBOLS_p9.md](SYMBOLS_p9.md)

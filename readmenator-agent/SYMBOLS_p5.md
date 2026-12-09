# Symbols (page 5 of 29)
Previous: [SYMBOLS_p4.md](SYMBOLS_p4.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `ide_register_device` | function | `headers/ide.h:68` | `void ide_register_device(void);` |
| `ide_total_sectors` | function | `headers/ide.h:61` | `unsigned int ide_total_sectors(void);` |
| `ide_write_sector` | function | `headers/ide.h:58` | `int ide_write_sector(unsigned int lba, const void *buf);` |
| `ide_write_sectors` | function | `headers/ide.h:54` | `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf);` |
| `ALIGN_UP` | macro | `headers/kernel.h:20` | `#define ALIGN_UP(x, a)` |
| `C` | function | `headers/kernel.h:911` | `* it with pointer subtraction in C (undefined behaviour). The value is  * a link-time difference,...` |
| `DEV_MMIO_VBASE` | macro | `headers/kernel.h:210` | `#define DEV_MMIO_VBASE` |
| `EACCES` | macro | `headers/kernel.h:517` | `#define EACCES` |
| `EBADF` | macro | `headers/kernel.h:515` | `#define EBADF` |
| `EBUSY` | macro | `headers/kernel.h:519` | `#define EBUSY` |
| `EEXIST` | macro | `headers/kernel.h:518` | `#define EEXIST` |
| `EFAULT` | macro | `headers/kernel.h:4` | `#define EFAULT` |
| `EFBIG` | macro | `headers/kernel.h:523` | `#define EFBIG` |
| `EINVAL` | macro | `headers/kernel.h:522` | `#define EINVAL` |
| `EIO` | macro | `headers/kernel.h:514` | `#define EIO` |
| `EISDIR` | macro | `headers/kernel.h:521` | `#define EISDIR` |
| `EI_NIDENT` | macro | `headers/kernel.h:738` | `#define EI_NIDENT` |
| `ENAMETOOLONG` | macro | `headers/kernel.h:526` | `#define ENAMETOOLONG` |
| `ENOENT` | macro | `headers/kernel.h:512` | `#define ENOENT` |
| `ENOMEM` | macro | `headers/kernel.h:516` | `#define ENOMEM` |
| `ENOSPC` | macro | `headers/kernel.h:524` | `#define ENOSPC` |
| `ENOTDIR` | macro | `headers/kernel.h:520` | `#define ENOTDIR` |
| `EOF` | macro | `headers/kernel.h:470` | `#define EOF` |
| `EPERM` | macro | `headers/kernel.h:511` | `#define EPERM` |
| `ESPIPE` | macro | `headers/kernel.h:525` | `#define ESPIPE` |
| `ESRCH` | macro | `headers/kernel.h:513` | `#define ESRCH` |
| `ETREL_TRUSTED_DIR` | macro | `headers/kernel.h:322` | `#define ETREL_TRUSTED_DIR` |
| `ETREL_TRUSTED_LEN` | macro | `headers/kernel.h:323` | `#define ETREL_TRUSTED_LEN` |
| `ET_DYN` | macro | `headers/kernel.h:765` | `#define ET_DYN` |
| `ET_EXEC` | macro | `headers/kernel.h:764` | `#define ET_EXEC` |
| `ET_REL` | macro | `headers/kernel.h:763` | `#define ET_REL` |
| `Elf64_Addr` | type_alias | `headers/kernel.h:739` | `typedef unsigned long long Elf64_Addr;` |
| `Elf64_Ehdr` | struct | `headers/kernel.h:746` | `` |
| `Elf64_Half` | type_alias | `headers/kernel.h:742` | `typedef unsigned short Elf64_Half;` |
| `Elf64_Off` | type_alias | `headers/kernel.h:740` | `typedef unsigned long long Elf64_Off;` |
| `Elf64_Sxword` | type_alias | `headers/kernel.h:744` | `typedef long long Elf64_Sxword;` |
| `Elf64_Word` | type_alias | `headers/kernel.h:741` | `typedef unsigned int Elf64_Word;` |
| `Elf64_Xword` | type_alias | `headers/kernel.h:743` | `typedef unsigned long long Elf64_Xword;` |
| `HEAP_BASE` | macro | `headers/kernel.h:204` | `#define HEAP_BASE` |
| `HEAP_SIZE` | macro | `headers/kernel.h:205` | `#define HEAP_SIZE` |
| `KERNEL_H` | macro | `headers/kernel.h:2` | `#define KERNEL_H` |
| `KEVENT_MAX` | macro | `headers/kernel.h:889` | `#define KEVENT_MAX` |
| `KEY_ARR_DOWN` | macro | `headers/kernel.h:151` | `#define KEY_ARR_DOWN` |
| `KEY_ARR_LEFT` | macro | `headers/kernel.h:153` | `#define KEY_ARR_LEFT` |
| `KEY_ARR_RIGHT` | macro | `headers/kernel.h:152` | `#define KEY_ARR_RIGHT` |
| `KEY_ARR_UP` | macro | `headers/kernel.h:150` | `#define KEY_ARR_UP` |
| `KEY_BACKSPACE` | macro | `headers/kernel.h:138` | `#define KEY_BACKSPACE` |
| `KEY_CAPS` | macro | `headers/kernel.h:142` | `#define KEY_CAPS` |
| `KEY_CSI` | macro | `headers/kernel.h:149` | `#define KEY_CSI` |
| `KEY_DOWN` | macro | `headers/kernel.h:145` | `#define KEY_DOWN` |
| `KEY_E0` | macro | `headers/kernel.h:143` | `#define KEY_E0` |
| `KEY_END` | macro | `headers/kernel.h:168` | `#define KEY_END` |
| `KEY_END_SEQ` | macro | `headers/kernel.h:155` | `#define KEY_END_SEQ` |
| `KEY_ENTER` | macro | `headers/kernel.h:139` | `#define KEY_ENTER` |
| `KEY_ESC` | macro | `headers/kernel.h:148` | `#define KEY_ESC` |
| `KEY_F11` | macro | `headers/kernel.h:163` | `#define KEY_F11` |
| `KEY_F5` | macro | `headers/kernel.h:162` | `#define KEY_F5` |
| `KEY_HOME` | macro | `headers/kernel.h:167` | `#define KEY_HOME` |
| `KEY_HOME_SEQ` | macro | `headers/kernel.h:154` | `#define KEY_HOME_SEQ` |
| `KEY_LALT` | macro | `headers/kernel.h:165` | `#define KEY_LALT` |
| `KEY_LCTRL` | macro | `headers/kernel.h:160` | `#define KEY_LCTRL` |
| `KEY_LEFT` | macro | `headers/kernel.h:158` | `#define KEY_LEFT` |
| `KEY_LSHIFT` | macro | `headers/kernel.h:140` | `#define KEY_LSHIFT` |
| `KEY_PGDN` | macro | `headers/kernel.h:147` | `#define KEY_PGDN` |
| `KEY_PGDN_SEQ` | macro | `headers/kernel.h:157` | `#define KEY_PGDN_SEQ` |
| `KEY_PGUP` | macro | `headers/kernel.h:146` | `#define KEY_PGUP` |
| `KEY_PGUP_SEQ` | macro | `headers/kernel.h:156` | `#define KEY_PGUP_SEQ` |
| `KEY_RALT` | macro | `headers/kernel.h:166` | `#define KEY_RALT` |
| `KEY_RCTRL` | macro | `headers/kernel.h:161` | `#define KEY_RCTRL` |
| `KEY_RIGHT` | macro | `headers/kernel.h:159` | `#define KEY_RIGHT` |
| `KEY_RSHIFT` | macro | `headers/kernel.h:141` | `#define KEY_RSHIFT` |
| `KEY_SUPER_L` | macro | `headers/kernel.h:170` | `#define KEY_SUPER_L` |
| `KEY_SUPER_R` | macro | `headers/kernel.h:171` | `#define KEY_SUPER_R` |
| `KEY_TAB` | macro | `headers/kernel.h:169` | `#define KEY_TAB` |
| `KEY_TILDE` | macro | `headers/kernel.h:164` | `#define KEY_TILDE` |
| `KEY_UP` | macro | `headers/kernel.h:144` | `#define KEY_UP` |
| `KFD_MAX` | macro | `headers/kernel.h:853` | `#define KFD_MAX` |
| `KFILE` | struct | `headers/kernel.h:472` | `` |
| `KMALLOC_PAGE` | macro | `headers/kernel.h:220` | `#define KMALLOC_PAGE` |
| `KPROG_MAX` | macro | `headers/kernel.h:633` | `#define KPROG_MAX` |
| `KProg` | struct | `headers/kernel.h:640` | `` |
| `KSYM_MAX` | macro | `headers/kernel.h:632` | `#define KSYM_MAX` |
| `KSym` | struct | `headers/kernel.h:635` | `` |
| `LDSO_REGION_BASE` | macro | `headers/kernel.h:194` | `#define LDSO_REGION_BASE` |
| `LDSO_REGION_END` | macro | `headers/kernel.h:196` | `#define LDSO_REGION_END` |
| `LDSO_REGION_SIZE` | macro | `headers/kernel.h:195` | `#define LDSO_REGION_SIZE` |
| `LINUX_PROT_EXEC` | macro | `headers/kernel.h:812` | `#define LINUX_PROT_EXEC` |
| `LINUX_PROT_READ` | macro | `headers/kernel.h:810` | `#define LINUX_PROT_READ` |
| `LINUX_PROT_WRITE` | macro | `headers/kernel.h:811` | `#define LINUX_PROT_WRITE` |
| `PCI_MMIO_SIZE` | macro | `headers/kernel.h:211` | `#define PCI_MMIO_SIZE` |
| `PORT_IO_DEFINED` | macro | `headers/kernel.h:22` | `#define PORT_IO_DEFINED` |
| `PTE_DEMAND` | macro | `headers/kernel.h:806` | `#define PTE_DEMAND` |
| `PTE_DEMAND_EXEC` | macro | `headers/kernel.h:809` | `#define PTE_DEMAND_EXEC` |
| `PTE_DEMAND_READ` | macro | `headers/kernel.h:807` | `#define PTE_DEMAND_READ` |
| `PTE_DEMAND_WRITE` | macro | `headers/kernel.h:808` | `#define PTE_DEMAND_WRITE` |
| `RAMDISK_FNAME_LEN` | macro | `headers/kernel.h:279` | `#define RAMDISK_FNAME_LEN` |
| `RAMDISK_FNAME_LEN` | function | `headers/kernel.h:295` | `* RAMDISK_FNAME_LEN (fs_resolve guarantees it);` |
| `RAMDISK_MAX_FILES` | macro | `headers/kernel.h:269` | `#define RAMDISK_MAX_FILES` |
| `RDFile` | struct | `headers/kernel.h:281` | `` |
| `RD_DATA_MAX` | macro | `headers/kernel.h:305` | `#define RD_DATA_MAX` |
| `SYS_KSTK_BASE` | macro | `headers/kernel.h:202` | `#define SYS_KSTK_BASE` |
| `SYS_KSTK_TOP` | macro | `headers/kernel.h:201` | `#define SYS_KSTK_TOP` |
| `USER_BRK_END` | macro | `headers/kernel.h:190` | `#define USER_BRK_END` |
| `USER_HEAP_CEIL` | macro | `headers/kernel.h:772` | `#define USER_HEAP_CEIL` |
| `USER_LOAD_BASE` | macro | `headers/kernel.h:185` | `#define USER_LOAD_BASE` |
| `USER_LOAD_END` | macro | `headers/kernel.h:186` | `#define USER_LOAD_END` |
| `USER_STACK_BASE` | macro | `headers/kernel.h:189` | `#define USER_STACK_BASE` |
| `USER_STACK_SIZE` | macro | `headers/kernel.h:187` | `#define USER_STACK_SIZE` |
| `USER_STACK_TOP` | macro | `headers/kernel.h:188` | `#define USER_STACK_TOP` |
| `VFS_DRIVER_LEN` | macro | `headers/kernel.h:422` | `#define VFS_DRIVER_LEN` |
| `VFS_MAX_MOUNTS` | macro | `headers/kernel.h:420` | `#define VFS_MAX_MOUNTS` |
| `VFS_NAME_MAX` | macro | `headers/kernel.h:382` | `#define VFS_NAME_MAX` |
| `VFS_PREFIX_LEN` | macro | `headers/kernel.h:421` | `#define VFS_PREFIX_LEN` |
| `VGA_BASE` | macro | `headers/kernel.h:90` | `#define VGA_BASE` |
| `VGA_COLS` | macro | `headers/kernel.h:91` | `#define VGA_COLS` |
| `VGA_ROWS` | macro | `headers/kernel.h:92` | `#define VGA_ROWS` |
| `block_init` | function | `headers/kernel.h:948` | `void block_init(void);` |
| `block_read` | function | `headers/kernel.h:949` | `int block_read(unsigned int block_num, void *buf);` |
| `block_read_multi` | function | `headers/kernel.h:951` | `int block_read_multi(unsigned int block_num, unsigned int count, void *buf);` |
| `block_total` | function | `headers/kernel.h:953` | `unsigned int block_total(void);` |
| `block_write` | function | `headers/kernel.h:950` | `int block_write(unsigned int block_num, const void *buf);` |
| `block_write_multi` | function | `headers/kernel.h:952` | `int block_write_multi(unsigned int block_num, unsigned int count, const void *buf);` |
| `bootlog_mark` | function | `headers/kernel.h:925` | `void bootlog_mark(const char *name);` |
| `bootlog_report` | function | `headers/kernel.h:926` | `void bootlog_report(void);` |
| `clip_clear` | function | `headers/kernel.h:621` | `void clip_clear(void);` |
| `clip_get` | function | `headers/kernel.h:620` | `int clip_get(char *out, unsigned long cap);` |
| `clip_len_get` | function | `headers/kernel.h:622` | `int clip_len_get(void);` |
| `clip_set` | function | `headers/kernel.h:619` | `int clip_set(const char *data, unsigned long len);` |
| `console_getc` | function | `headers/kernel.h:597` | `int console_getc(void);` |
| `console_lock` | variable | `headers/kernel.h:105` | `extern spinlock_t console_lock;` |
| `console_peek` | function | `headers/kernel.h:599` | `int console_peek(void);` |
| `console_stdin_active` | function | `headers/kernel.h:612` | `int console_stdin_active(void);` |
| `console_stdin_clear` | function | `headers/kernel.h:611` | `void console_stdin_clear(void);` |
| `console_stdin_push` | function | `headers/kernel.h:610` | `int console_stdin_push(const char *data, unsigned long len);` |
| `console_tty_read` | function | `headers/kernel.h:598` | `long console_tty_read(char *buf, unsigned cnt);` |
| `cow_drop_ref` | function | `headers/kernel.h:819` | `int cow_drop_ref(unsigned long phys);` |
| `cow_page_shared` | function | `headers/kernel.h:839` | `int cow_page_shared(unsigned long phys);` |
| `cow_release_window` | function | `headers/kernel.h:837` | `void cow_release_window(unsigned long cr3);` |
| `cow_resolve` | function | `headers/kernel.h:835` | `int cow_resolve(unsigned long cr3, unsigned long va);` |
| `cow_shared` | function | `headers/kernel.h:838` | `int cow_shared(void);` |
| `desktop_launch` | function | `headers/kernel.h:686` | `void desktop_launch(const char *cmd);` |
| `dlmalloc_calloc` | function | `headers/kernel.h:233` | `void *dlmalloc_calloc(unsigned long nmemb, unsigned long size);` |
| `dlmalloc_free` | function | `headers/kernel.h:232` | `void dlmalloc_free(void *ptr);` |
| `dlmalloc_init` | function | `headers/kernel.h:226` | `void dlmalloc_init(unsigned long size);` |
| `dlmalloc_malloc` | function | `headers/kernel.h:230` | `void *dlmalloc_malloc(unsigned long size);` |
| `dlmalloc_memalign` | function | `headers/kernel.h:231` | `void *dlmalloc_memalign(unsigned long align, unsigned long size);` |
| `dlmalloc_realloc` | function | `headers/kernel.h:234` | `void *dlmalloc_realloc(void *ptr, unsigned long size);` |
| `dlmalloc_usage` | function | `headers/kernel.h:236` | `void dlmalloc_usage(unsigned long *used, unsigned long *free_b, unsigned long *arena);` |
| `elf_load` | function | `headers/kernel.h:774` | `void *elf_load(void *data, unsigned size, void **base_out);` |
| `elf_wants_process` | function | `headers/kernel.h:776` | `int elf_wants_process(const void *data, unsigned size);` |
| `exec_exit_code` | variable | `headers/kernel.h:678` | `extern int exec_exit_code;` |
| `exec_return` | variable | `headers/kernel.h:677` | `extern kjmpbuf exec_return;` |
| `fault` | function | `headers/kernel.h:832` | `* fixes one write fault (0 = resume), cow_release_window drops a * dying window's shares ahead of pt_free_user. */...` |
| `fd_lock` | variable | `headers/kernel.h:872` | `extern spinlock_t fd_lock;` |
| `fd_lock` | function | `headers/kernel.h:897` | `* fd_lock (never nested, never held across yields);` |
| `file_operations` | type_alias | `headers/kernel.h:415` | `typedef vfs_ops_t file_operations;` |
| `fs_cwd` | variable | `headers/kernel.h:436` | `extern char fs_cwd[];` |
| `fs_dir_exists` | function | `headers/kernel.h:312` | `int fs_dir_exists(const char *dir);` |
| `fs_is_dir` | function | `headers/kernel.h:313` | `int fs_is_dir(const char *resolved);` |
| `fs_lock` | variable | `headers/kernel.h:899` | `extern spinlock_t fs_lock;` |
| `fs_rename` | function | `headers/kernel.h:531` | `int fs_rename(const char *oldr, const char *newr);` |
| `fs_resolve` | function | `headers/kernel.h:311` | `int fs_resolve(const char *path, char *out, unsigned cap);` |
| `g_brk` | variable | `headers/kernel.h:731` | `extern unsigned long g_brk;` |
| `g_brk_limit` | variable | `headers/kernel.h:732` | `extern unsigned long g_brk_limit;` |
| `ide_init` | function | `headers/kernel.h:939` | `void ide_init(void);` |
| `ide_present` | function | `headers/kernel.h:945` | `int ide_present(void);` |
| `ide_read_sector` | function | `headers/kernel.h:942` | `int ide_read_sector(unsigned int lba, void *buf);` |
| `ide_read_sectors` | function | `headers/kernel.h:940` | `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf);` |
| `ide_total_sectors` | function | `headers/kernel.h:944` | `unsigned int ide_total_sectors(void);` |
| `ide_write_sector` | function | `headers/kernel.h:943` | `int ide_write_sector(unsigned int lba, const void *buf);` |
| `ide_write_sectors` | function | `headers/kernel.h:941` | `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf);` |
| `inb` | function | `headers/kernel.h:29` | `static inline unsigned char inb(unsigned short port)` |
| `insw` | function | `headers/kernel.h:47` | `static inline void insw(unsigned short port, unsigned short *buf,                         unsigne...` |
| `inw` | function | `headers/kernel.h:37` | `static inline unsigned short inw(unsigned short port)` |
| `k_exec_user` | function | `headers/kernel.h:665` | `int k_exec_user(void *entry, int argc, char **argv);` |
| `k_register_process` | function | `headers/kernel.h:657` | `void k_register_process(const char *name, void *proc_entry);` |
| `k_register_program` | function | `headers/kernel.h:656` | `void k_register_program(const char *name, prog_entry_t entry);` |
| `k_register_symbol` | function | `headers/kernel.h:658` | `void k_register_symbol(const char *name, void *addr);` |
| `k_run_on_stack` | function | `headers/kernel.h:670` | `int k_run_on_stack(void *stack_top, prog_entry_t entry, int argc, char **argv);` |
| `k_run_rel` | function | `headers/kernel.h:666` | `int k_run_rel(prog_entry_t entry, int argc, char **argv);` |
| `k_spawn` | function | `headers/kernel.h:655` | `int k_spawn(const char *name, int argc, char **argv);` |
| `k_user_fault_return` | function | `headers/kernel.h:956` | `void k_user_fault_return(void);` |
| `kallocator_init` | function | `headers/kernel.h:218` | `void kallocator_init(void);` |
| `katol` | function | `headers/kernel.h:564` | `long katol(const char *s);` |
| `kbd_available` | function | `headers/kernel.h:174` | `int kbd_available(void);` |
| `kbd_read` | function | `headers/kernel.h:173` | `int kbd_read(void);` |
| `kbd_reset_for_shell` | function | `headers/kernel.h:175` | `void kbd_reset_for_shell(void);` |
| `kcalloc` | function | `headers/kernel.h:216` | `void *kcalloc(unsigned long nmemb, unsigned long size);` |
| `kernel_end` | variable | `headers/kernel.h:902` | `extern unsigned long kernel_end;` |
| `kerrno` | variable | `headers/kernel.h:528` | `extern int kerrno;` |
| `kevent_create` | function | `headers/kernel.h:890` | `KFILE *kevent_create(unsigned long long initval, int semaphore);` |
| `kevent_read` | function | `headers/kernel.h:891` | `long kevent_read(KFILE *f, unsigned long long *out);` |
| `kevent_readable` | function | `headers/kernel.h:893` | `int kevent_readable(KFILE *f);` |
| `kevent_writable` | function | `headers/kernel.h:894` | `int kevent_writable(KFILE *f);` |
| `kevent_write` | function | `headers/kernel.h:892` | `long kevent_write(KFILE *f, unsigned long long v);` |
| `kexit` | function | `headers/kernel.h:667` | `void kexit(int code);` |
| `kfclose` | function | `headers/kernel.h:502` | `int kfclose(KFILE *f);` |
| `kfd_get` | function | `headers/kernel.h:873` | `KFILE *kfd_get(int fd);` |
| `kfd_override` | function | `headers/kernel.h:875` | `KFILE *kfd_override(int fd, KFILE *f);` |
| `kfd_poll_revents` | function | `headers/kernel.h:884` | `int kfd_poll_revents(int fd);` |
| `kfd_put` | function | `headers/kernel.h:874` | `void kfd_put(KFILE *f);` |
| `kfd_view` | struct | `headers/kernel.h:863` | `` |
| `kfflush` | function | `headers/kernel.h:541` | `int kfflush(KFILE *f);` |
| `kfgetc` | function | `headers/kernel.h:532` | `int kfgetc(KFILE *f);` |
| `kfgets` | function | `headers/kernel.h:533` | `char *kfgets(char *buf, int size, KFILE *f);` |
| `kfile_stderr` | function | `headers/kernel.h:549` | `KFILE *kfile_stderr(void);` |
| `kfile_stdin` | function | `headers/kernel.h:547` | `KFILE *kfile_stdin(void);` |
| `kfile_stdout` | function | `headers/kernel.h:548` | `KFILE *kfile_stdout(void);` |
| `kfopen` | function | `headers/kernel.h:497` | `KFILE *kfopen(const char *path, const char *mode);` |
| `kfopen_dir` | function | `headers/kernel.h:501` | `KFILE *kfopen_dir(const char *resolved);` |
| `kfprintf` | function | `headers/kernel.h:568` | `int kfprintf(KFILE *f, const char *fmt, ...);` |
| `kfputc` | function | `headers/kernel.h:540` | `int kfputc(int c, KFILE *f);` |
| `kfputs` | function | `headers/kernel.h:539` | `int kfputs(const char *s, KFILE *f);` |
| `kfread` | function | `headers/kernel.h:535` | `unsigned long kfread(void *ptr, unsigned long size, unsigned long nmemb, KFILE *f);` |
| `kfree` | function | `headers/kernel.h:215` | `void kfree(void *ptr);` |
| `kfree_aligned` | function | `headers/kernel.h:222` | `void kfree_aligned(void *ptr);` |
| `kfseek` | function | `headers/kernel.h:537` | `int kfseek(KFILE *f, long offset, int whence);` |
| `kftell` | function | `headers/kernel.h:538` | `long kftell(KFILE *f);` |
| `kfungetc` | function | `headers/kernel.h:534` | `int kfungetc(int c, KFILE *f);` |
| `kfwrite` | function | `headers/kernel.h:536` | `unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long nmemb, KFILE *f);` |
| `kheap_size` | variable | `headers/kernel.h:229` | `extern unsigned long kheap_size;` |
| `kjmpbuf` | struct | `headers/kernel.h:674` | `` |
| `klog` | function | `headers/kernel.h:585` | `void klog(log_level_t level, log_subsystem_t subsys, const char *fmt, ...);` |
| `klog_disable` | function | `headers/kernel.h:591` | `void klog_disable(void);` |
| `klog_enable` | function | `headers/kernel.h:592` | `void klog_enable(void);` |
| `klog_hexdump` | function | `headers/kernel.h:587` | `void klog_hexdump(log_level_t level, log_subsystem_t subsys, const void *data, unsigned long len, const char *label);` |
| `klog_set_level` | function | `headers/kernel.h:589` | `void klog_set_level(log_level_t level);` |
| `klog_set_subsys_level` | function | `headers/kernel.h:590` | `void klog_set_subsys_level(log_subsystem_t subsys, log_level_t level);` |
| `klongjmp` | function | `headers/kernel.h:676` | `void klongjmp(void *buf, int val) __attribute__((noreturn));` |
| `kmalloc` | function | `headers/kernel.h:213` | `void *kmalloc(unsigned long size);` |
| `kmalloc_aligned` | function | `headers/kernel.h:219` | `void *kmalloc_aligned(unsigned long size, unsigned long align);` |
| `kmalloc_fail_after` | variable | `headers/kernel.h:214` | `extern long kmalloc_fail_after;` |
| `kmalloc_page` | function | `headers/kernel.h:221` | `void *kmalloc_page(void);` |
| `kmemcmp` | function | `headers/kernel.h:562` | `int kmemcmp(const void *a, const void *b, unsigned long n);` |
| `kmemcpy` | function | `headers/kernel.h:560` | `void *kmemcpy(void *dst, const void *src, unsigned long n);` |
| `kmemmove` | function | `headers/kernel.h:563` | `void *kmemmove(void *dst, const void *src, unsigned long n);` |
| `kmemset` | function | `headers/kernel.h:561` | `void *kmemset(void *dst, int c, unsigned long n);` |
| `kmm_make_uncached` | function | `headers/kernel.h:827` | `int kmm_make_uncached(unsigned long phys, unsigned long len);` |
| `kpipe_empty_wopen` | function | `headers/kernel.h:877` | `int kpipe_empty_wopen(KFILE *f);` |
| `kpipe_is_write_end` | function | `headers/kernel.h:878` | `int kpipe_is_write_end(KFILE *f);` |
| `kpipe_pair` | function | `headers/kernel.h:876` | `int kpipe_pair(KFILE **rend_out, KFILE **wend_out);` |
| `kpipe_state` | function | `headers/kernel.h:881` | `int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen);` |
| `kprintf` | function | `headers/kernel.h:567` | `int kprintf(const char *fmt, ...);` |
| `kprog_count` | variable | `headers/kernel.h:650` | `extern int kprog_count;` |
| `kprog_lookup` | function | `headers/kernel.h:653` | `KProg *kprog_lookup(const char *name);` |
| `kprog_slot` | function | `headers/kernel.h:652` | `KProg *kprog_slot(const char *name);` |
| `kprog_table` | variable | `headers/kernel.h:649` | `extern KProg kprog_table[];` |
| `krealloc` | function | `headers/kernel.h:217` | `void *krealloc(void *ptr, unsigned long size);` |
| `krewind` | function | `headers/kernel.h:542` | `void krewind(KFILE *f);` |
| `ksetjmp` | function | `headers/kernel.h:675` | `int ksetjmp(void *buf) __attribute__((returns_twice));` |
| `ksnprintf` | function | `headers/kernel.h:570` | `int ksnprintf(char *buf, unsigned long size, const char *fmt, ...);` |
| `ksprintf` | function | `headers/kernel.h:569` | `int ksprintf(char *buf, const char *fmt, ...);` |
| `kstderr` | variable | `headers/kernel.h:546` | `extern KFILE *kstderr;` |
| `kstdin` | variable | `headers/kernel.h:544` | `extern KFILE *kstdin;` |
| `kstdout` | variable | `headers/kernel.h:545` | `extern KFILE *kstdout;` |
| `kstrchr` | function | `headers/kernel.h:558` | `char *kstrchr(const char *s, int c);` |
| `kstrcmp` | function | `headers/kernel.h:556` | `int kstrcmp(const char *a, const char *b);` |
| `kstrcpy` | function | `headers/kernel.h:553` | `char *kstrcpy(char *dst, const char *src);` |
| `kstrlen` | function | `headers/kernel.h:552` | `unsigned long kstrlen(const char *s);` |
| `kstrncat` | function | `headers/kernel.h:555` | `char *kstrncat(char *dst, const char *src, unsigned long n);` |
| `kstrncmp` | function | `headers/kernel.h:557` | `int kstrncmp(const char *a, const char *b, unsigned long n);` |
| `kstrncpy` | function | `headers/kernel.h:554` | `char *kstrncpy(char *dst, const char *src, unsigned long n);` |
| `kstrstr` | function | `headers/kernel.h:559` | `char *kstrstr(const char *hay, const char *ndl);` |
| `ksym_count` | variable | `headers/kernel.h:648` | `extern int ksym_count;` |
| `ksym_resolve` | function | `headers/kernel.h:654` | `void *ksym_resolve(const char *name);` |
| `ksym_table` | variable | `headers/kernel.h:647` | `extern KSym ksym_table[];` |
| `ksyscall` | function | `headers/kernel.h:846` | `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);` |
| `ktime_ms` | function | `headers/kernel.h:25` | `unsigned long ktime_ms(void);` |
| `ktime_us` | function | `headers/kernel.h:921` | `unsigned long ktime_us(void);` |
| `ldso_bind_into` | function | `headers/kernel.h:786` | `int ldso_bind_into(void *data, unsigned size, unsigned long base, unsigned long cr3, vma_ctx_t *vma);` |
| `ldso_pseudo_read` | function | `headers/kernel.h:789` | `int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len);` |
| `ldso_pseudo_stat` | function | `headers/kernel.h:788` | `int ldso_pseudo_stat(int ino, unsigned long *size_out);` |
| `load_exec_elf` | function | `headers/kernel.h:775` | `void *load_exec_elf(void *data, unsigned size);` |
| `load_exec_elf_into` | function | `headers/kernel.h:777` | `void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3, unsigned long *brk_out, unsigned long *base_out);` |
| `minfo_sleep_init` | function | `headers/kernel.h:116` | `void minfo_sleep_init(int tick_ok);` |
| `minfo_tick_wake` | function | `headers/kernel.h:117` | `void minfo_tick_wake(void *ctx);` |
| `minifs_mkdir_p` | function | `headers/kernel.h:435` | `int minifs_mkdir_p(const char *resolved);` |
| `mm_anon_fault` | function | `headers/kernel.h:816` | `int mm_anon_fault(unsigned long cr3, unsigned long va, int write);` |
| `mm_anon_release` | function | `headers/kernel.h:818` | `void mm_anon_release(unsigned long cr3, unsigned long base, unsigned long len);` |
| `mm_anon_reserve` | function | `headers/kernel.h:814` | `int mm_anon_reserve(unsigned long cr3, unsigned long base, unsigned long len, unsigned long prot);` |
| `mm_copy_user_page` | function | `headers/kernel.h:828` | `int mm_copy_user_page(unsigned long dst_cr3, unsigned long src_cr3, unsigned long va);` |
| `mm_demand_pte` | function | `headers/kernel.h:813` | `unsigned long mm_demand_pte(unsigned long prot);` |
| `mm_file_break` | function | `headers/kernel.h:795` | `int mm_file_break(unsigned long cr3, unsigned long va);` |
| `mm_file_fault` | function | `headers/kernel.h:794` | `int mm_file_fault(unsigned long cr3, unsigned long va);` |
| `mm_file_page_phys` | function | `headers/kernel.h:796` | `unsigned long mm_file_page_phys(unsigned long cr3, unsigned long va);` |
| `mm_file_range_release` | function | `headers/kernel.h:797` | `void mm_file_range_release(unsigned long cr3, unsigned long base, unsigned long len, int ino, unsigned long off, int...` |
| `mm_setup_protections` | function | `headers/kernel.h:720` | `void mm_setup_protections(void);` |
| `mm_user_ensure_page` | function | `headers/kernel.h:791` | `int mm_user_ensure_page(unsigned long cr3, unsigned long va);` |
| `mm_user_map_page` | function | `headers/kernel.h:792` | `int mm_user_map_page(unsigned long cr3, unsigned long va, unsigned long phys, int write, int exec);` |
| `mm_user_pte_update` | function | `headers/kernel.h:723` | `void mm_user_pte_update(unsigned long vaddr, int exec, unsigned long cr3);` |
| `mm_user_set_exec` | function | `headers/kernel.h:724` | `void mm_user_set_exec(unsigned long start, unsigned long end, unsigned long cr3);` |
| `name` | type_alias | `headers/kernel.h:383` | `typedef struct vfs_dirent { char name[VFS_NAME_MAX + 1];` |
| `outb` | function | `headers/kernel.h:26` | `static inline void outb(unsigned short port, unsigned char val)` |
| `outsw` | function | `headers/kernel.h:54` | `static inline void outsw(unsigned short port, const unsigned short *buf,                         ...` |
| `outw` | function | `headers/kernel.h:34` | `static inline void outw(unsigned short port, unsigned short val)` |
| `panic_screen` | function | `headers/kernel.h:615` | `void panic_screen(unsigned long vector, unsigned long err, unsigned long rip, unsigned long rsp, unsigned long rbp...` |
| `pcspk_get_volume` | function | `headers/kernel.h:933` | `unsigned pcspk_get_volume(void);` |
| `pcspk_init` | function | `headers/kernel.h:929` | `void pcspk_init(void);` |
| `pcspk_off` | function | `headers/kernel.h:931` | `void pcspk_off(void);` |
| `pcspk_set_volume` | function | `headers/kernel.h:932` | `void pcspk_set_volume(unsigned volume);` |
| `pcspk_tone` | function | `headers/kernel.h:930` | `void pcspk_tone(unsigned freq);` |
| `pt_clone_user_empty` | function | `headers/kernel.h:790` | `unsigned long pt_clone_user_empty(void);` |
| `pt_page_alloc` | function | `headers/kernel.h:721` | `void *pt_page_alloc(void);` |
| `pt_page_free` | function | `headers/kernel.h:722` | `void pt_page_free(void *ptr);` |
| `pt_page_owned` | function | `headers/kernel.h:817` | `int pt_page_owned(unsigned long phys);` |
| `ramdisk_count` | function | `headers/kernel.h:300` | `int ramdisk_count(void);` |
| `ramdisk_create` | function | `headers/kernel.h:291` | `RDFile *ramdisk_create(const char *name, unsigned size);` |
| `ramdisk_delete` | function | `headers/kernel.h:293` | `int ramdisk_delete(RDFile *f);` |
| `ramdisk_end` | variable | `headers/kernel.h:904` | `extern char ramdisk_end[];` |
| `ramdisk_file_name` | function | `headers/kernel.h:301` | `const char *ramdisk_file_name(int idx);` |
| `ramdisk_init` | function | `headers/kernel.h:287` | `void ramdisk_init(void);` |
| `ramdisk_list` | function | `headers/kernel.h:298` | `int ramdisk_list(RDFile **out, int max);` |
| `ramdisk_open` | function | `headers/kernel.h:288` | `RDFile *ramdisk_open(const char *name);` |
| `ramdisk_read` | function | `headers/kernel.h:289` | `int ramdisk_read(RDFile *f, void *buf, unsigned offset, unsigned len);` |
| `ramdisk_rename` | function | `headers/kernel.h:297` | `int ramdisk_rename(const char *oldname, const char *newname);` |
| `ramdisk_resize` | function | `headers/kernel.h:292` | `int ramdisk_resize(RDFile *f, unsigned newsize);` |
| `ramdisk_setup_from` | function | `headers/kernel.h:299` | `void ramdisk_setup_from(void *data, unsigned size);` |
| `ramdisk_size` | variable | `headers/kernel.h:905` | `extern char ramdisk_size[];` |
| `ramdisk_start` | variable | `headers/kernel.h:903` | `extern char ramdisk_start[];` |
| `ramdisk_usage` | function | `headers/kernel.h:303` | `void ramdisk_usage(unsigned *used, unsigned *cap, unsigned *max);` |
| `ramdisk_write` | function | `headers/kernel.h:290` | `int ramdisk_write(RDFile *f, const void *buf, unsigned offset, unsigned len);` |
| `redirect_active` | function | `headers/kernel.h:609` | `int redirect_active(void);` |
| `redirect_begin` | function | `headers/kernel.h:602` | `int redirect_begin(void);` |
| `redirect_commit` | function | `headers/kernel.h:603` | `int redirect_commit(const char *path, int append_mode);` |
| `redirect_discard` | function | `headers/kernel.h:608` | `void redirect_discard(void);` |
| `redirect_pending` | function | `headers/kernel.h:605` | `unsigned long redirect_pending(void);` |
| `redirect_resume` | function | `headers/kernel.h:601` | `void redirect_resume(int was);` |
| `redirect_suspend` | function | `headers/kernel.h:600` | `int redirect_suspend(void);` |
| `redirect_take` | function | `headers/kernel.h:604` | `char *redirect_take(unsigned long *len_out);` |
| `redirect_take_into` | function | `headers/kernel.h:606` | `unsigned long redirect_take_into(char *dst, unsigned long cap, unsigned long *len_out);` |
| `refused` | function | `headers/kernel.h:825` | `* refused (see kernel/mm/paging.c for the fail-closed list). */ unsigned long kmm_map_device(unsigned long phys...` |
| `register_libc_symbols` | function | `headers/kernel.h:662` | `void register_libc_symbols(void);` |
| `rtc_read_tod` | function | `headers/kernel.h:936` | `int rtc_read_tod(int *hour, int *min, int *sec);` |
| `sb_capture_row0` | function | `headers/kernel.h:121` | `void sb_capture_row0(void);` |
| `sb_get_char` | function | `headers/kernel.h:125` | `char sb_get_char(int row, int col);` |
| `sb_get_count` | function | `headers/kernel.h:123` | `int sb_get_count(void);` |
| `sb_get_head` | function | `headers/kernel.h:124` | `int sb_get_head(void);` |
| `sb_init` | function | `headers/kernel.h:120` | `void sb_init(void);` |
| `sb_reset` | function | `headers/kernel.h:122` | `void sb_reset(void);` |
| `sc_record_dump` | function | `headers/kernel.h:131` | `void sc_record_dump(int pid);` |
| `ser_e_cpu` | variable | `headers/kernel.h:133` | `extern unsigned long ser_e_ra, ser_e_cpu;` |
| `serial_available` | function | `headers/kernel.h:134` | `int serial_available(void);` |
| `serial_e_count` | function | `headers/kernel.h:132` | `unsigned long serial_e_count(void);` |
| `serial_getc` | function | `headers/kernel.h:135` | `int serial_getc(void);` |
| `serial_init` | function | `headers/kernel.h:128` | `void serial_init(void);` |
| `serial_putc` | function | `headers/kernel.h:129` | `void serial_putc(char c);` |
| `serial_puts` | function | `headers/kernel.h:130` | `void serial_puts(const char *s);` |
| `setup_user_stack` | function | `headers/kernel.h:679` | `unsigned long *setup_user_stack(char *sbase, unsigned long ssize, int argc, char **argv);` |
| `shell_exec_builtin` | function | `headers/kernel.h:625` | `void shell_exec_builtin(int argc, char **argv);` |
| `shell_fg_active` | variable | `headers/kernel.h:713` | `extern volatile int shell_fg_active;` |
| `shell_focus_park` | function | `headers/kernel.h:710` | `void shell_focus_park(void);` |
| `shell_focus_restore` | function | `headers/kernel.h:711` | `void shell_focus_restore(void);` |
| `shell_init` | function | `headers/kernel.h:595` | `void shell_init(void);` |
| `shell_queue_launch` | function | `headers/kernel.h:687` | `void shell_queue_launch(const char *cmd);` |
| `shell_readline_active` | function | `headers/kernel.h:709` | `int shell_readline_active(void);` |
| `shell_report` | function | `headers/kernel.h:627` | `void shell_report(const char *what, const char *detail);` |
| `shell_report_exit` | function | `headers/kernel.h:626` | `void shell_report_exit(int code);` |
| `shell_run` | function | `headers/kernel.h:596` | `void shell_run(void);` |
| `shell_run_any` | function | `headers/kernel.h:624` | `int shell_run_any(const char *name, int argc, char **argv);` |
| `shell_take_redirect` | function | `headers/kernel.h:623` | `int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode);` |
| `swap_in` | function | `headers/kernel.h:728` | `int swap_in(void);` |
| `swap_out` | function | `headers/kernel.h:727` | `int swap_out(unsigned long window_sz);` |
| `syscall_init` | function | `headers/kernel.h:842` | `void syscall_init(void);` |
| `syscall_name` | function | `headers/kernel.h:852` | `const char *syscall_name(long n);` |
| `syscall_trace_enabled` | function | `headers/kernel.h:847` | `long syscall_trace_enabled(void);` |
| `syscall_trace_set` | function | `headers/kernel.h:848` | `void syscall_trace_set(int on);` |
| `syscall_trace_shown` | function | `headers/kernel.h:851` | `unsigned long syscall_trace_shown(void);` |
| `syscall_trace_verbose_enabled` | function | `headers/kernel.h:849` | `long syscall_trace_verbose_enabled(void);` |
| `syscall_trace_verbose_set` | function | `headers/kernel.h:850` | `void syscall_trace_verbose_set(int on);` |
| `today` | function | `headers/kernel.h:507` | `* cell is correct today (single shared ET_REL window, no miniGCC * threads);` |
| `user_mmap_cur` | variable | `headers/kernel.h:733` | `extern unsigned long user_mmap_cur;` |
| `user_page_present` | function | `headers/kernel.h:836` | `int user_page_present(unsigned long cr3, unsigned long va);` |
| `user_range_ok` | function | `headers/kernel.h:716` | `int user_range_ok(unsigned long p, unsigned long len);` |
| `user_str_ok` | function | `headers/kernel.h:717` | `int user_str_ok(unsigned long p, unsigned long maxlen);` |
| `vfs_close` | function | `headers/kernel.h:429` | `int vfs_close(vfs_file_t *f);` |
| `vfs_dirent` | struct | `headers/kernel.h:383` | `` |
| `vfs_file` | struct | `headers/kernel.h:399` | `` |
| `vfs_fstat` | function | `headers/kernel.h:430` | `int vfs_fstat(vfs_file_t *f, unsigned long *size_out);` |
| `vfs_init` | function | `headers/kernel.h:433` | `void vfs_init(void);` |
| `vfs_list` | function | `headers/kernel.h:423` | `int vfs_list(char prefixes[][VFS_PREFIX_LEN], char drivers[][VFS_DRIVER_LEN], int refs[], int cap);` |
| `vfs_mount_driver` | function | `headers/kernel.h:425` | `int vfs_mount_driver(const char *prefix, const char *driver);` |
| `vfs_open` | function | `headers/kernel.h:426` | `int vfs_open(const char *path, int mode, vfs_file_t *f);` |
| `vfs_ops` | struct | `headers/kernel.h:388` | `` |
| `vfs_owner` | function | `headers/kernel.h:431` | `int vfs_owner(vfs_file_t *f, unsigned *uid, unsigned *gid);` |
| `vfs_read` | function | `headers/kernel.h:427` | `int vfs_read(vfs_file_t *f, void *buf, unsigned long len);` |
| `vfs_readdir` | function | `headers/kernel.h:432` | `int vfs_readdir(const char *path, vfs_dirent_t *ents, int cap);` |
| `vfs_register` | function | `headers/kernel.h:418` | `int vfs_register(const char *prefix, const vfs_ops_t *ops, const char *driver);` |
| `vfs_register_builtins` | function | `headers/kernel.h:434` | `void vfs_register_builtins(void);` |
| `vfs_unregister` | function | `headers/kernel.h:419` | `int vfs_unregister(const char *prefix);` |
| `vfs_write` | function | `headers/kernel.h:428` | `int vfs_write(vfs_file_t *f, const void *buf, unsigned long len);` |
| `vga_clear` | function | `headers/kernel.h:94` | `void vga_clear(void);` |
| `vga_cursor_enable` | function | `headers/kernel.h:100` | `void vga_cursor_enable(int on);` |
| `vga_fb_act_empty` | function | `headers/kernel.h:701` | `int vga_fb_act_empty(void);` |
| `vga_fb_clear_prompt` | function | `headers/kernel.h:704` | `void vga_fb_clear_prompt(void);` |
| `vga_fb_focus_get` | function | `headers/kernel.h:692` | `int vga_fb_focus_get(void);` |
| `vga_fb_focus_id` | function | `headers/kernel.h:691` | `int vga_fb_focus_id(int id);` |
| `vga_fb_focus_next` | function | `headers/kernel.h:690` | `void vga_fb_focus_next(void);` |
| `vga_fb_list_windows` | function | `headers/kernel.h:697` | `void vga_fb_list_windows(void);` |
| `vga_fb_note_prompt` | function | `headers/kernel.h:703` | `void vga_fb_note_prompt(void);` |
| `vga_fb_nterms_get` | function | `headers/kernel.h:693` | `int vga_fb_nterms_get(void);` |
| `vga_fb_park_line` | function | `headers/kernel.h:698` | `void vga_fb_park_line(const char *b, int p);` |
| `vga_fb_prompt_live` | function | `headers/kernel.h:702` | `int vga_fb_prompt_live(void);` |
| `vga_fb_prompted` | function | `headers/kernel.h:705` | `int vga_fb_prompted(void);` |
| `vga_fb_set_gfx_program` | function | `headers/kernel.h:700` | `void vga_fb_set_gfx_program(const char *name);` |
| `vga_fb_term_close_focused` | function | `headers/kernel.h:695` | `int vga_fb_term_close_focused(void);` |
| `vga_fb_term_split` | function | `headers/kernel.h:694` | `int vga_fb_term_split(void);` |
| `vga_fb_tile_all` | function | `headers/kernel.h:696` | `void vga_fb_tile_all(void);` |
| `vga_fb_unpark_line` | function | `headers/kernel.h:699` | `int vga_fb_unpark_line(char *b, int *p);` |
| `vga_get_color` | function | `headers/kernel.h:111` | `char vga_get_color(void);` |
| `vga_get_x` | function | `headers/kernel.h:108` | `int vga_get_x(void);` |
| `vga_get_y` | function | `headers/kernel.h:109` | `int vga_get_y(void);` |
| `vga_gfx_ran_set` | function | `headers/kernel.h:683` | `void vga_gfx_ran_set(int on);` |
| `vga_mode_is_active` | function | `headers/kernel.h:682` | `int vga_mode_is_active(void);` |
| `vga_mode_set` | function | `headers/kernel.h:681` | `void vga_mode_set(int on);` |
| `vga_newline` | function | `headers/kernel.h:99` | `void vga_newline(void);` |
| `vga_putc` | function | `headers/kernel.h:95` | `void vga_putc(char c);` |
| `vga_puts` | function | `headers/kernel.h:96` | `void vga_puts(const char *s);` |
| `vga_scroll` | function | `headers/kernel.h:97` | `void vga_scroll(void);` |
| `vga_set_cursor` | function | `headers/kernel.h:98` | `void vga_set_cursor(int x, int y);` |
| `vga_set_xy` | function | `headers/kernel.h:110` | `void vga_set_xy(int x, int y);` |
| `vnode_t` | type_alias | `headers/kernel.h:416` | `typedef vfs_file_t vnode_t;` |
| `waits` | function | `headers/kernel.h:64` | `* and mouse_hw_init issues dozens of waits (measured 5 s of boot).  This  * polls the port once p...` |
| `wall_us_now` | function | `headers/kernel.h:922` | `unsigned long wall_us_now(void);` |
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
| `cursor_erase` | function | `headers/kernel/vga_cursor.h:25` | `void cursor_erase(void);` |
| `cursor_invalidate` | function | `headers/kernel/vga_cursor.h:28` | `void cursor_invalidate(void);` |
| `cursor_move` | function | `headers/kernel/vga_cursor.h:22` | `void cursor_move(int mx, int my);` |
| `cursor_note_repaint` | function | `headers/kernel/vga_cursor.h:31` | `void cursor_note_repaint(int x0, int y0, int w, int h);` |
| `cursor_over` | function | `headers/kernel/vga_cursor.h:16` | `int cursor_over(int x0, int y0, int w, int h);` |
| `cursor_place` | function | `headers/kernel/vga_cursor.h:19` | `void cursor_place(int mx, int my);` |
| `KERNEL_SIGACTION_BYTES` | macro | `headers/ksignal.h:96` | `#define KERNEL_SIGACTION_BYTES` |
| `KSIGNAL_FPSTATE_BYTES` | macro | `headers/ksignal.h:162` | `#define KSIGNAL_FPSTATE_BYTES` |
| `KSIGNAL_FPSTATE_MXCSR_OFF` | macro | `headers/ksignal.h:163` | `#define KSIGNAL_FPSTATE_MXCSR_OFF` |
| `KSIGNAL_FPSTATE_OFF` | macro | `headers/ksignal.h:180` | `#define KSIGNAL_FPSTATE_OFF` |
| `KSIGNAL_FRAME_BYTES` | macro | `headers/ksignal.h:173` | `#define KSIGNAL_FRAME_BYTES` |
| `KSIGNAL_FRAME_SLACK` | macro | `headers/ksignal.h:174` | `#define KSIGNAL_FRAME_SLACK` |
| `KSIGNAL_H` | macro | `headers/ksignal.h:2` | `#define KSIGNAL_H` |
| `KSIGNAL_INFO_CHLD_STATUS_OFF` | macro | `headers/ksignal.h:155` | `#define KSIGNAL_INFO_CHLD_STATUS_OFF` |
| `KSIGNAL_INFO_FAULT_ADDR_OFF` | macro | `headers/ksignal.h:156` | `#define KSIGNAL_INFO_FAULT_ADDR_OFF` |
| `KSIGNAL_INFO_KILL_PID_OFF` | macro | `headers/ksignal.h:153` | `#define KSIGNAL_INFO_KILL_PID_OFF` |
| `KSIGNAL_INFO_KILL_UID_OFF` | macro | `headers/ksignal.h:154` | `#define KSIGNAL_INFO_KILL_UID_OFF` |
| `KSIGNAL_INFO_OFF` | macro | `headers/ksignal.h:179` | `#define KSIGNAL_INFO_OFF` |
| `KSIGNAL_MCONTEXT_OFF` | macro | `headers/ksignal.h:177` | `#define KSIGNAL_MCONTEXT_OFF` |
| `KSIGNAL_MXCSR_VALID` | macro | `headers/ksignal.h:164` | `#define KSIGNAL_MXCSR_VALID` |
| `KSIGNAL_PRETCODE_BYTES` | macro | `headers/ksignal.h:175` | `#define KSIGNAL_PRETCODE_BYTES` |
| `KSIGNAL_RFLAGS_FORCE` | macro | `headers/ksignal.h:186` | `#define KSIGNAL_RFLAGS_FORCE` |
| `KSIGNAL_RFLAGS_KEEP` | macro | `headers/ksignal.h:185` | `#define KSIGNAL_RFLAGS_KEEP` |
| `KSIGNAL_SIGINFO_BYTES` | macro | `headers/ksignal.h:152` | `#define KSIGNAL_SIGINFO_BYTES` |
| `KSIGNAL_SIGMASK_OFF` | macro | `headers/ksignal.h:178` | `#define KSIGNAL_SIGMASK_OFF` |
| `KSIGNAL_UCONTEXT_BYTES` | macro | `headers/ksignal.h:141` | `#define KSIGNAL_UCONTEXT_BYTES` |
| `KSIGNAL_UC_OFF` | macro | `headers/ksignal.h:176` | `#define KSIGNAL_UC_OFF` |
| `KSIGNAL_UC_SIGMASK_OFF` | macro | `headers/ksignal.h:142` | `#define KSIGNAL_UC_SIGMASK_OFF` |
| `LINUX_CLD_CONTINUED` | macro | `headers/ksignal.h:85` | `#define LINUX_CLD_CONTINUED` |
| `LINUX_CLD_DUMPED` | macro | `headers/ksignal.h:83` | `#define LINUX_CLD_DUMPED` |
| `LINUX_CLD_EXITED` | macro | `headers/ksignal.h:81` | `#define LINUX_CLD_EXITED` |
| `LINUX_CLD_KILLED` | macro | `headers/ksignal.h:82` | `#define LINUX_CLD_KILLED` |
| `LINUX_CLD_STOPPED` | macro | `headers/ksignal.h:84` | `#define LINUX_CLD_STOPPED` |
| `LINUX_NSIG` | macro | `headers/ksignal.h:24` | `#define LINUX_NSIG` |
| `LINUX_SA_NOCLDSTOP` | macro | `headers/ksignal.h:57` | `#define LINUX_SA_NOCLDSTOP` |
| `LINUX_SA_NOCLDWAIT` | macro | `headers/ksignal.h:58` | `#define LINUX_SA_NOCLDWAIT` |
| `LINUX_SA_NODEFER` | macro | `headers/ksignal.h:63` | `#define LINUX_SA_NODEFER` |
| `LINUX_SA_ONSTACK` | macro | `headers/ksignal.h:61` | `#define LINUX_SA_ONSTACK` |
| `LINUX_SA_RESETHAND` | macro | `headers/ksignal.h:64` | `#define LINUX_SA_RESETHAND` |
| `LINUX_SA_RESTART` | macro | `headers/ksignal.h:62` | `#define LINUX_SA_RESTART` |
| `LINUX_SA_RESTORER` | macro | `headers/ksignal.h:60` | `#define LINUX_SA_RESTORER` |
| `LINUX_SA_SIGINFO` | macro | `headers/ksignal.h:59` | `#define LINUX_SA_SIGINFO` |
| `LINUX_SIGABRT` | macro | `headers/ksignal.h:33` | `#define LINUX_SIGABRT` |
| `LINUX_SIGALRM` | macro | `headers/ksignal.h:41` | `#define LINUX_SIGALRM` |
| `LINUX_SIGBUS` | macro | `headers/ksignal.h:34` | `#define LINUX_SIGBUS` |
| `LINUX_SIGCHLD` | macro | `headers/ksignal.h:43` | `#define LINUX_SIGCHLD` |
| `LINUX_SIGCONT` | macro | `headers/ksignal.h:44` | `#define LINUX_SIGCONT` |
| `LINUX_SIGFPE` | macro | `headers/ksignal.h:35` | `#define LINUX_SIGFPE` |
| `LINUX_SIGHUP` | macro | `headers/ksignal.h:28` | `#define LINUX_SIGHUP` |
| `LINUX_SIGILL` | macro | `headers/ksignal.h:31` | `#define LINUX_SIGILL` |
| `LINUX_SIGINT` | macro | `headers/ksignal.h:29` | `#define LINUX_SIGINT` |
| `LINUX_SIGKILL` | macro | `headers/ksignal.h:36` | `#define LINUX_SIGKILL` |
| `LINUX_SIGNAL_MAX` | macro | `headers/ksignal.h:25` | `#define LINUX_SIGNAL_MAX` |
| `LINUX_SIGPIPE` | macro | `headers/ksignal.h:40` | `#define LINUX_SIGPIPE` |
| `LINUX_SIGQUIT` | macro | `headers/ksignal.h:30` | `#define LINUX_SIGQUIT` |

Next: [SYMBOLS_p6.md](SYMBOLS_p6.md)

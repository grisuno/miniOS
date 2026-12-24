# Symbols (page 8 of 33)
Previous: [SYMBOLS_p7.md](SYMBOLS_p7.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `kstrcmp` | function | `headers/kernel.h:519` | `int kstrcmp(const char *a, const char *b);` |
| `kstrcpy` | function | `headers/kernel.h:516` | `char *kstrcpy(char *dst, const char *src);` |
| `kstrlen` | function | `headers/kernel.h:515` | `unsigned long kstrlen(const char *s);` |
| `kstrncat` | function | `headers/kernel.h:518` | `char *kstrncat(char *dst, const char *src, unsigned long n);` |
| `kstrncmp` | function | `headers/kernel.h:520` | `int kstrncmp(const char *a, const char *b, unsigned long n);` |
| `kstrncpy` | function | `headers/kernel.h:517` | `char *kstrncpy(char *dst, const char *src, unsigned long n);` |
| `kstrstr` | function | `headers/kernel.h:522` | `char *kstrstr(const char *hay, const char *ndl);` |
| `ksym_count` | variable | `headers/kernel.h:613` | `extern int ksym_count;` |
| `ksym_resolve` | function | `headers/kernel.h:619` | `void *ksym_resolve(const char *name);` |
| `ksym_table` | variable | `headers/kernel.h:612` | `extern KSym ksym_table[];` |
| `ksyscall` | function | `headers/kernel.h:811` | `long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);` |
| `ktime_ms` | function | `headers/kernel.h:890` | `unsigned long ktime_ms(void);` |
| `ktime_us` | function | `headers/kernel.h:891` | `unsigned long ktime_us(void);` |
| `ldso_bind_into` | function | `headers/kernel.h:751` | `int ldso_bind_into(void *data, unsigned size, unsigned long base, unsigned long cr3, vma_ctx_t *vma);` |
| `ldso_pseudo_read` | function | `headers/kernel.h:754` | `int ldso_pseudo_read(int ino, void *dst, unsigned long off, unsigned len);` |
| `ldso_pseudo_stat` | function | `headers/kernel.h:753` | `int ldso_pseudo_stat(int ino, unsigned long *size_out);` |
| `load_exec_elf` | function | `headers/kernel.h:740` | `void *load_exec_elf(void *data, unsigned size);` |
| `load_exec_elf_into` | function | `headers/kernel.h:742` | `void *load_exec_elf_into(void *data, unsigned size, unsigned long cr3, unsigned long *brk_out, unsigned long *base_out);` |
| `minfo_sleep_init` | function | `headers/kernel.h:65` | `void minfo_sleep_init(int tick_ok);` |
| `minfo_tick_wake` | function | `headers/kernel.h:66` | `void minfo_tick_wake(void *ctx);` |
| `minifs_mkdir_p` | function | `headers/kernel.h:384` | `int minifs_mkdir_p(const char *resolved);` |
| `mm_anon_fault` | function | `headers/kernel.h:781` | `int mm_anon_fault(unsigned long cr3, unsigned long va, int write);` |
| `mm_anon_release` | function | `headers/kernel.h:783` | `void mm_anon_release(unsigned long cr3, unsigned long base, unsigned long len);` |
| `mm_anon_reserve` | function | `headers/kernel.h:779` | `int mm_anon_reserve(unsigned long cr3, unsigned long base, unsigned long len, unsigned long prot);` |
| `mm_copy_user_page` | function | `headers/kernel.h:793` | `int mm_copy_user_page(unsigned long dst_cr3, unsigned long src_cr3, unsigned long va);` |
| `mm_demand_pte` | function | `headers/kernel.h:778` | `unsigned long mm_demand_pte(unsigned long prot);` |
| `mm_file_break` | function | `headers/kernel.h:760` | `int mm_file_break(unsigned long cr3, unsigned long va);` |
| `mm_file_fault` | function | `headers/kernel.h:759` | `int mm_file_fault(unsigned long cr3, unsigned long va);` |
| `mm_file_page_phys` | function | `headers/kernel.h:761` | `unsigned long mm_file_page_phys(unsigned long cr3, unsigned long va);` |
| `mm_file_range_release` | function | `headers/kernel.h:762` | `void mm_file_range_release(unsigned long cr3, unsigned long base, unsigned long len, int ino, unsigned long off, int...` |
| `mm_setup_protections` | function | `headers/kernel.h:685` | `void mm_setup_protections(void);` |
| `mm_user_ensure_page` | function | `headers/kernel.h:756` | `int mm_user_ensure_page(unsigned long cr3, unsigned long va);` |
| `mm_user_map_page` | function | `headers/kernel.h:757` | `int mm_user_map_page(unsigned long cr3, unsigned long va, unsigned long phys, int write, int exec);` |
| `mm_user_pte_update` | function | `headers/kernel.h:688` | `void mm_user_pte_update(unsigned long vaddr, int exec, unsigned long cr3);` |
| `mm_user_set_exec` | function | `headers/kernel.h:689` | `void mm_user_set_exec(unsigned long start, unsigned long end, unsigned long cr3);` |
| `name` | type_alias | `headers/kernel.h:332` | `typedef struct vfs_dirent { char name[VFS_NAME_MAX + 1];` |
| `panic_screen` | function | `headers/kernel.h:578` | `void panic_screen(unsigned long vector, unsigned long err, unsigned long rip, unsigned long rsp, unsigned long rbp...` |
| `pcspk_get_volume` | function | `headers/kernel.h:903` | `unsigned pcspk_get_volume(void);` |
| `pcspk_init` | function | `headers/kernel.h:899` | `void pcspk_init(void);` |
| `pcspk_off` | function | `headers/kernel.h:901` | `void pcspk_off(void);` |
| `pcspk_set_volume` | function | `headers/kernel.h:902` | `void pcspk_set_volume(unsigned volume);` |
| `pcspk_tone` | function | `headers/kernel.h:900` | `void pcspk_tone(unsigned freq);` |
| `pt_clone_user_empty` | function | `headers/kernel.h:755` | `unsigned long pt_clone_user_empty(void);` |
| `pt_page_alloc` | function | `headers/kernel.h:686` | `void *pt_page_alloc(void);` |
| `pt_page_free` | function | `headers/kernel.h:687` | `void pt_page_free(void *ptr);` |
| `pt_page_owned` | function | `headers/kernel.h:782` | `int pt_page_owned(unsigned long phys);` |
| `ramdisk_count` | function | `headers/kernel.h:249` | `int ramdisk_count(void);` |
| `ramdisk_create` | function | `headers/kernel.h:240` | `RDFile *ramdisk_create(const char *name, unsigned size);` |
| `ramdisk_delete` | function | `headers/kernel.h:242` | `int ramdisk_delete(RDFile *f);` |
| `ramdisk_end` | variable | `headers/kernel.h:874` | `extern char ramdisk_end[];` |
| `ramdisk_file_name` | function | `headers/kernel.h:250` | `const char *ramdisk_file_name(int idx);` |
| `ramdisk_init` | function | `headers/kernel.h:236` | `void ramdisk_init(void);` |
| `ramdisk_list` | function | `headers/kernel.h:247` | `int ramdisk_list(RDFile **out, int max);` |
| `ramdisk_open` | function | `headers/kernel.h:237` | `RDFile *ramdisk_open(const char *name);` |
| `ramdisk_read` | function | `headers/kernel.h:238` | `int ramdisk_read(RDFile *f, void *buf, unsigned offset, unsigned len);` |
| `ramdisk_rename` | function | `headers/kernel.h:246` | `int ramdisk_rename(const char *oldname, const char *newname);` |
| `ramdisk_resize` | function | `headers/kernel.h:241` | `int ramdisk_resize(RDFile *f, unsigned newsize);` |
| `ramdisk_setup_from` | function | `headers/kernel.h:248` | `void ramdisk_setup_from(void *data, unsigned size);` |
| `ramdisk_size` | variable | `headers/kernel.h:875` | `extern char ramdisk_size[];` |
| `ramdisk_start` | variable | `headers/kernel.h:873` | `extern char ramdisk_start[];` |
| `ramdisk_usage` | function | `headers/kernel.h:252` | `void ramdisk_usage(unsigned *used, unsigned *cap, unsigned *max);` |
| `ramdisk_write` | function | `headers/kernel.h:239` | `int ramdisk_write(RDFile *f, const void *buf, unsigned offset, unsigned len);` |
| `redirect_active` | function | `headers/kernel.h:572` | `int redirect_active(void);` |
| `redirect_begin` | function | `headers/kernel.h:565` | `int redirect_begin(void);` |
| `redirect_commit` | function | `headers/kernel.h:566` | `int redirect_commit(const char *path, int append_mode);` |
| `redirect_discard` | function | `headers/kernel.h:571` | `void redirect_discard(void);` |
| `redirect_pending` | function | `headers/kernel.h:568` | `unsigned long redirect_pending(void);` |
| `redirect_resume` | function | `headers/kernel.h:564` | `void redirect_resume(int was);` |
| `redirect_suspend` | function | `headers/kernel.h:563` | `int redirect_suspend(void);` |
| `redirect_take` | function | `headers/kernel.h:567` | `char *redirect_take(unsigned long *len_out);` |
| `redirect_take_into` | function | `headers/kernel.h:569` | `unsigned long redirect_take_into(char *dst, unsigned long cap, unsigned long *len_out);` |
| `refused` | function | `headers/kernel.h:790` | `* refused (see kernel/mm/paging.c for the fail-closed list). */ unsigned long kmm_map_device(unsigned long phys...` |
| `register_libc_symbols` | function | `headers/kernel.h:627` | `void register_libc_symbols(void);` |
| `rtc_read_tod` | function | `headers/kernel.h:906` | `int rtc_read_tod(int *hour, int *min, int *sec);` |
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
| `serial_getc` | function | `headers/kernel.h:84` | `int serial_getc(void);` |
| `serial_init` | function | `headers/kernel.h:77` | `void serial_init(void);` |
| `serial_putc` | function | `headers/kernel.h:78` | `void serial_putc(char c);` |
| `serial_puts` | function | `headers/kernel.h:79` | `void serial_puts(const char *s);` |
| `setup_user_stack` | function | `headers/kernel.h:644` | `unsigned long *setup_user_stack(char *sbase, unsigned long ssize, int argc, char **argv);` |
| `shell_exec_builtin` | function | `headers/kernel.h:589` | `void shell_exec_builtin(int argc, char **argv);` |
| `shell_fg_active` | variable | `headers/kernel.h:678` | `extern volatile int shell_fg_active;` |
| `shell_focus_park` | function | `headers/kernel.h:675` | `void shell_focus_park(void);` |
| `shell_focus_restore` | function | `headers/kernel.h:676` | `void shell_focus_restore(void);` |
| `shell_init` | function | `headers/kernel.h:558` | `void shell_init(void);` |
| `shell_queue_launch` | function | `headers/kernel.h:652` | `void shell_queue_launch(const char *cmd);` |
| `shell_read_elf_bytes` | function | `headers/kernel.h:588` | `int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size);` |
| `shell_readline_active` | function | `headers/kernel.h:674` | `int shell_readline_active(void);` |
| `shell_report` | function | `headers/kernel.h:592` | `void shell_report(const char *what, const char *detail);` |
| `shell_report_crash` | function | `headers/kernel.h:591` | `void shell_report_crash(const char *name);` |
| `shell_report_exit` | function | `headers/kernel.h:590` | `void shell_report_exit(int code);` |
| `shell_run` | function | `headers/kernel.h:559` | `void shell_run(void);` |
| `shell_run_any` | function | `headers/kernel.h:587` | `int shell_run_any(const char *name, int argc, char **argv);` |
| `shell_take_redirect` | function | `headers/kernel.h:586` | `int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode);` |
| `swap_in` | function | `headers/kernel.h:693` | `int swap_in(void);` |
| `swap_out` | function | `headers/kernel.h:692` | `int swap_out(unsigned long window_sz);` |
| `syscall_init` | function | `headers/kernel.h:807` | `void syscall_init(void);` |
| `syscall_name` | function | `headers/kernel.h:817` | `const char *syscall_name(long n);` |
| `syscall_trace_enabled` | function | `headers/kernel.h:812` | `long syscall_trace_enabled(void);` |
| `syscall_trace_set` | function | `headers/kernel.h:813` | `void syscall_trace_set(int on);` |
| `syscall_trace_shown` | function | `headers/kernel.h:816` | `unsigned long syscall_trace_shown(void);` |
| `syscall_trace_verbose_enabled` | function | `headers/kernel.h:814` | `long syscall_trace_verbose_enabled(void);` |
| `syscall_trace_verbose_set` | function | `headers/kernel.h:815` | `void syscall_trace_verbose_set(int on);` |
| `today` | function | `headers/kernel.h:465` | `* cell is correct today (single shared ET_REL window, no miniGCC * threads);` |
| `user_mmap_cur` | variable | `headers/kernel.h:698` | `extern unsigned long user_mmap_cur;` |
| `user_page_present` | function | `headers/kernel.h:801` | `int user_page_present(unsigned long cr3, unsigned long va);` |
| `user_range_ok` | function | `headers/kernel.h:681` | `int user_range_ok(unsigned long p, unsigned long len);` |
| `user_str_ok` | function | `headers/kernel.h:682` | `int user_str_ok(unsigned long p, unsigned long maxlen);` |
| `vfs_close` | function | `headers/kernel.h:378` | `int vfs_close(vfs_file_t *f);` |
| `vfs_dirent` | struct | `headers/kernel.h:332` | `` |
| `vfs_file` | struct | `headers/kernel.h:348` | `` |
| `vfs_fstat` | function | `headers/kernel.h:379` | `int vfs_fstat(vfs_file_t *f, unsigned long *size_out);` |
| `vfs_init` | function | `headers/kernel.h:382` | `void vfs_init(void);` |
| `vfs_list` | function | `headers/kernel.h:372` | `int vfs_list(char prefixes[][VFS_PREFIX_LEN], char drivers[][VFS_DRIVER_LEN], int refs[], int cap);` |
| `vfs_mount_driver` | function | `headers/kernel.h:374` | `int vfs_mount_driver(const char *prefix, const char *driver);` |
| `vfs_open` | function | `headers/kernel.h:375` | `int vfs_open(const char *path, int mode, vfs_file_t *f);` |
| `vfs_ops` | struct | `headers/kernel.h:337` | `` |
| `vfs_owner` | function | `headers/kernel.h:380` | `int vfs_owner(vfs_file_t *f, unsigned *uid, unsigned *gid);` |
| `vfs_read` | function | `headers/kernel.h:376` | `int vfs_read(vfs_file_t *f, void *buf, unsigned long len);` |
| `vfs_readdir` | function | `headers/kernel.h:381` | `int vfs_readdir(const char *path, vfs_dirent_t *ents, int cap);` |
| `vfs_register` | function | `headers/kernel.h:367` | `int vfs_register(const char *prefix, const vfs_ops_t *ops, const char *driver);` |
| `vfs_register_builtins` | function | `headers/kernel.h:383` | `void vfs_register_builtins(void);` |
| `vfs_unregister` | function | `headers/kernel.h:368` | `int vfs_unregister(const char *prefix);` |
| `vfs_write` | function | `headers/kernel.h:377` | `int vfs_write(vfs_file_t *f, const void *buf, unsigned long len);` |
| `vga_clear` | function | `headers/kernel.h:29` | `void vga_clear(void);` |
| `vga_cursor_enable` | function | `headers/kernel.h:35` | `void vga_cursor_enable(int on);` |
| `vga_fb_act_empty` | function | `headers/kernel.h:666` | `int vga_fb_act_empty(void);` |
| `vga_fb_clear_prompt` | function | `headers/kernel.h:669` | `void vga_fb_clear_prompt(void);` |
| `vga_fb_focus_get` | function | `headers/kernel.h:657` | `int vga_fb_focus_get(void);` |
| `vga_fb_focus_id` | function | `headers/kernel.h:656` | `int vga_fb_focus_id(int id);` |
| `vga_fb_focus_next` | function | `headers/kernel.h:655` | `void vga_fb_focus_next(void);` |
| `vga_fb_list_windows` | function | `headers/kernel.h:662` | `void vga_fb_list_windows(void);` |
| `vga_fb_note_prompt` | function | `headers/kernel.h:668` | `void vga_fb_note_prompt(void);` |
| `vga_fb_nterms_get` | function | `headers/kernel.h:658` | `int vga_fb_nterms_get(void);` |
| `vga_fb_park_line` | function | `headers/kernel.h:663` | `void vga_fb_park_line(const char *b, int p);` |
| `vga_fb_prompt_live` | function | `headers/kernel.h:667` | `int vga_fb_prompt_live(void);` |
| `vga_fb_prompted` | function | `headers/kernel.h:670` | `int vga_fb_prompted(void);` |
| `vga_fb_set_gfx_program` | function | `headers/kernel.h:665` | `void vga_fb_set_gfx_program(const char *name);` |
| `vga_fb_term_close_focused` | function | `headers/kernel.h:660` | `int vga_fb_term_close_focused(void);` |
| `vga_fb_term_split` | function | `headers/kernel.h:659` | `int vga_fb_term_split(void);` |
| `vga_fb_tile_all` | function | `headers/kernel.h:661` | `void vga_fb_tile_all(void);` |
| `vga_fb_unpark_line` | function | `headers/kernel.h:664` | `int vga_fb_unpark_line(char *b, int *p);` |
| `vga_get_color` | function | `headers/kernel.h:60` | `char vga_get_color(void);` |
| `vga_get_x` | function | `headers/kernel.h:57` | `int vga_get_x(void);` |
| `vga_get_y` | function | `headers/kernel.h:58` | `int vga_get_y(void);` |
| `vga_gfx_ran_set` | function | `headers/kernel.h:648` | `void vga_gfx_ran_set(int on);` |
| `vga_mode_is_active` | function | `headers/kernel.h:647` | `int vga_mode_is_active(void);` |
| `vga_mode_set` | function | `headers/kernel.h:646` | `void vga_mode_set(int on);` |
| `vga_newline` | function | `headers/kernel.h:34` | `void vga_newline(void);` |
| `vga_putc` | function | `headers/kernel.h:30` | `void vga_putc(char c);` |
| `vga_puts` | function | `headers/kernel.h:31` | `void vga_puts(const char *s);` |
| `vga_scroll` | function | `headers/kernel.h:32` | `void vga_scroll(void);` |
| `vga_set_cursor` | function | `headers/kernel.h:33` | `void vga_set_cursor(int x, int y);` |
| `vga_set_xy` | function | `headers/kernel.h:59` | `void vga_set_xy(int x, int y);` |
| `vnode_t` | type_alias | `headers/kernel.h:365` | `typedef vfs_file_t vnode_t;` |
| `wall_us_now` | function | `headers/kernel.h:892` | `unsigned long wall_us_now(void);` |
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
| `cursor_invalidate` | function | `headers/kernel/vga_cursor.h:29` | `void cursor_invalidate(void);` |
| `cursor_move` | function | `headers/kernel/vga_cursor.h:22` | `void cursor_move(int mx, int my);` |
| `cursor_note_repaint` | function | `headers/kernel/vga_cursor.h:32` | `void cursor_note_repaint(int x0, int y0, int w, int h);` |
| `cursor_on_screen` | function | `headers/kernel/vga_cursor.h:26` | `int cursor_on_screen(int *x, int *y);` |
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
| `LINUX_SIGRTMIN` | macro | `headers/ksignal.h:52` | `#define LINUX_SIGRTMIN` |
| `LINUX_SIGSEGV` | macro | `headers/ksignal.h:38` | `#define LINUX_SIGSEGV` |
| `LINUX_SIGSET_BYTES` | macro | `headers/ksignal.h:26` | `#define LINUX_SIGSET_BYTES` |
| `LINUX_SIGSTOP` | macro | `headers/ksignal.h:45` | `#define LINUX_SIGSTOP` |
| `LINUX_SIGSYS` | macro | `headers/ksignal.h:51` | `#define LINUX_SIGSYS` |
| `LINUX_SIGTERM` | macro | `headers/ksignal.h:42` | `#define LINUX_SIGTERM` |
| `LINUX_SIGTRAP` | macro | `headers/ksignal.h:32` | `#define LINUX_SIGTRAP` |
| `LINUX_SIGTSTP` | macro | `headers/ksignal.h:46` | `#define LINUX_SIGTSTP` |
| `LINUX_SIGTTIN` | macro | `headers/ksignal.h:47` | `#define LINUX_SIGTTIN` |
| `LINUX_SIGTTOU` | macro | `headers/ksignal.h:48` | `#define LINUX_SIGTTOU` |
| `LINUX_SIGURG` | macro | `headers/ksignal.h:49` | `#define LINUX_SIGURG` |
| `LINUX_SIGUSR1` | macro | `headers/ksignal.h:37` | `#define LINUX_SIGUSR1` |
| `LINUX_SIGUSR2` | macro | `headers/ksignal.h:39` | `#define LINUX_SIGUSR2` |
| `LINUX_SIGWINCH` | macro | `headers/ksignal.h:50` | `#define LINUX_SIGWINCH` |
| `LINUX_SIG_BLOCK` | macro | `headers/ksignal.h:66` | `#define LINUX_SIG_BLOCK` |
| `LINUX_SIG_DFL` | macro | `headers/ksignal.h:54` | `#define LINUX_SIG_DFL` |
| `LINUX_SIG_IGN` | macro | `headers/ksignal.h:55` | `#define LINUX_SIG_IGN` |
| `LINUX_SIG_SETMASK` | macro | `headers/ksignal.h:68` | `#define LINUX_SIG_SETMASK` |
| `LINUX_SIG_UNBLOCK` | macro | `headers/ksignal.h:67` | `#define LINUX_SIG_UNBLOCK` |
| `LINUX_SI_KERNEL` | macro | `headers/ksignal.h:79` | `#define LINUX_SI_KERNEL` |
| `LINUX_SI_TKILL` | macro | `headers/ksignal.h:80` | `#define LINUX_SI_TKILL` |
| `LINUX_SI_USER` | macro | `headers/ksignal.h:78` | `#define LINUX_SI_USER` |
| `SIGDEF_CONT` | macro | `headers/ksignal.h:75` | `#define SIGDEF_CONT` |
| `SIGDEF_CORE` | macro | `headers/ksignal.h:72` | `#define SIGDEF_CORE` |
| `SIGDEF_IGNORE` | macro | `headers/ksignal.h:73` | `#define SIGDEF_IGNORE` |
| `SIGDEF_STOP` | macro | `headers/ksignal.h:74` | `#define SIGDEF_STOP` |
| `SIGDEF_TERM` | macro | `headers/ksignal.h:71` | `#define SIGDEF_TERM` |
| `SIGREG_CR2` | macro | `headers/ksignal.h:121` | `#define SIGREG_CR2` |
| `SIGREG_CSGSFS` | macro | `headers/ksignal.h:117` | `#define SIGREG_CSGSFS` |
| `SIGREG_EFL` | macro | `headers/ksignal.h:116` | `#define SIGREG_EFL` |
| `SIGREG_ERR` | macro | `headers/ksignal.h:118` | `#define SIGREG_ERR` |
| `SIGREG_NGREG` | macro | `headers/ksignal.h:122` | `#define SIGREG_NGREG` |
| `SIGREG_OLDMASK` | macro | `headers/ksignal.h:120` | `#define SIGREG_OLDMASK` |
| `SIGREG_R10` | macro | `headers/ksignal.h:101` | `#define SIGREG_R10` |
| `SIGREG_R11` | macro | `headers/ksignal.h:102` | `#define SIGREG_R11` |
| `SIGREG_R12` | macro | `headers/ksignal.h:103` | `#define SIGREG_R12` |
| `SIGREG_R13` | macro | `headers/ksignal.h:104` | `#define SIGREG_R13` |
| `SIGREG_R14` | macro | `headers/ksignal.h:105` | `#define SIGREG_R14` |
| `SIGREG_R15` | macro | `headers/ksignal.h:106` | `#define SIGREG_R15` |
| `SIGREG_R8` | macro | `headers/ksignal.h:99` | `#define SIGREG_R8` |
| `SIGREG_R9` | macro | `headers/ksignal.h:100` | `#define SIGREG_R9` |
| `SIGREG_RAX` | macro | `headers/ksignal.h:112` | `#define SIGREG_RAX` |
| `SIGREG_RBP` | macro | `headers/ksignal.h:109` | `#define SIGREG_RBP` |
| `SIGREG_RBX` | macro | `headers/ksignal.h:110` | `#define SIGREG_RBX` |
| `SIGREG_RCX` | macro | `headers/ksignal.h:113` | `#define SIGREG_RCX` |
| `SIGREG_RDI` | macro | `headers/ksignal.h:107` | `#define SIGREG_RDI` |
| `SIGREG_RDX` | macro | `headers/ksignal.h:111` | `#define SIGREG_RDX` |
| `SIGREG_RIP` | macro | `headers/ksignal.h:115` | `#define SIGREG_RIP` |
| `SIGREG_RSI` | macro | `headers/ksignal.h:108` | `#define SIGREG_RSI` |
| `SIGREG_RSP` | macro | `headers/ksignal.h:114` | `#define SIGREG_RSP` |
| `SIGREG_TRAPNO` | macro | `headers/ksignal.h:119` | `#define SIGREG_TRAPNO` |
| `kernel_sigaction_t` | struct | `headers/ksignal.h:89` | `` |
| `ksignal_frame_t` | struct | `headers/ksignal.h:166` | `` |
| `ksignal_mcontext_t` | struct | `headers/ksignal.h:124` | `` |
| `ksignal_siginfo_t` | struct | `headers/ksignal.h:144` | `` |
| `ksignal_ucontext_t` | struct | `headers/ksignal.h:130` | `` |
| `signal_bit` | function | `headers/ksignal.h:192` | `static inline uint64_t signal_bit(int sig)` |
| `signal_default_action` | function | `headers/ksignal.h:226` | `static inline int signal_default_action(int sig)` |
| `signal_handler_mask` | function | `headers/ksignal.h:256` | `static inline uint64_t signal_handler_mask(uint64_t blocked, int sig,                            ...` |
| `signal_next_pending` | function | `headers/ksignal.h:214` | `static inline int signal_next_pending(uint64_t pending, uint64_t blocked)` |
| `signal_rflags_restore` | function | `headers/ksignal.h:265` | `static inline uint64_t signal_rflags_restore(uint64_t saved)` |
| `signal_set_add` | function | `headers/ksignal.h:200` | `static inline uint64_t signal_set_add(uint64_t set, int sig)` |
| `signal_set_del` | function | `headers/ksignal.h:204` | `static inline uint64_t signal_set_del(uint64_t set, int sig)` |
| `signal_set_member` | function | `headers/ksignal.h:196` | `static inline int signal_set_member(uint64_t set, int sig)` |
| `signal_set_normalize` | function | `headers/ksignal.h:209` | `static inline uint64_t signal_set_normalize(uint64_t set)` |
| `KTIME_H` | macro | `headers/ktime.h:2` | `#define KTIME_H` |
| `ktime_us_from_delta` | function | `headers/ktime.h:19` | `static inline unsigned long ktime_us_from_delta(unsigned long delta_ticks,                       ...` |
| `wall_us_from_parts` | function | `headers/ktime.h:30` | `static inline unsigned long wall_us_from_parts(unsigned long base_sec,                           ...` |
| `LDSO_DT_HASH` | macro | `headers/ldso.h:33` | `#define LDSO_DT_HASH` |
| `LDSO_DT_NEEDED` | macro | `headers/ldso.h:32` | `#define LDSO_DT_NEEDED` |
| `LDSO_DT_NULL` | macro | `headers/ldso.h:31` | `#define LDSO_DT_NULL` |
| `LDSO_DT_RELA` | macro | `headers/ldso.h:36` | `#define LDSO_DT_RELA` |
| `LDSO_DT_RELAENT` | macro | `headers/ldso.h:38` | `#define LDSO_DT_RELAENT` |
| `LDSO_DT_RELASZ` | macro | `headers/ldso.h:37` | `#define LDSO_DT_RELASZ` |
| `LDSO_DT_SONAME` | macro | `headers/ldso.h:41` | `#define LDSO_DT_SONAME` |
| `LDSO_DT_STRSZ` | macro | `headers/ldso.h:39` | `#define LDSO_DT_STRSZ` |
| `LDSO_DT_STRTAB` | macro | `headers/ldso.h:34` | `#define LDSO_DT_STRTAB` |
| `LDSO_DT_SYMENT` | macro | `headers/ldso.h:40` | `#define LDSO_DT_SYMENT` |
| `LDSO_DT_SYMTAB` | macro | `headers/ldso.h:35` | `#define LDSO_DT_SYMTAB` |
| `LDSO_EM_X86_64` | macro | `headers/ldso.h:26` | `#define LDSO_EM_X86_64` |
| `LDSO_ET_DYN` | macro | `headers/ldso.h:25` | `#define LDSO_ET_DYN` |
| `LDSO_ET_EXEC` | macro | `headers/ldso.h:24` | `#define LDSO_ET_EXEC` |
| `LDSO_FILE_MAX` | macro | `headers/ldso.h:21` | `#define LDSO_FILE_MAX` |
| `LDSO_H` | macro | `headers/ldso.h:15` | `#define LDSO_H` |
| `LDSO_INO_BASE` | macro | `headers/ldso.h:22` | `#define LDSO_INO_BASE` |
| `LDSO_MAX_DYN` | macro | `headers/ldso.h:20` | `#define LDSO_MAX_DYN` |
| `LDSO_MAX_LIBS` | macro | `headers/ldso.h:17` | `#define LDSO_MAX_LIBS` |
| `LDSO_MAX_NEEDED` | macro | `headers/ldso.h:18` | `#define LDSO_MAX_NEEDED` |
| `LDSO_NAME_LEN` | macro | `headers/ldso.h:19` | `#define LDSO_NAME_LEN` |
| `LDSO_PF_X` | macro | `headers/ldso.h:29` | `#define LDSO_PF_X` |
| `LDSO_PT_DYNAMIC` | macro | `headers/ldso.h:28` | `#define LDSO_PT_DYNAMIC` |
| `LDSO_PT_LOAD` | macro | `headers/ldso.h:27` | `#define LDSO_PT_LOAD` |
| `LDSO_RELA_SIZE` | macro | `headers/ldso.h:51` | `#define LDSO_RELA_SIZE` |
| `LDSO_R_GLOB_DAT` | macro | `headers/ldso.h:43` | `#define LDSO_R_GLOB_DAT` |
| `LDSO_R_JUMP_SLOT` | macro | `headers/ldso.h:44` | `#define LDSO_R_JUMP_SLOT` |
| `LDSO_SHN_UNDEF` | macro | `headers/ldso.h:49` | `#define LDSO_SHN_UNDEF` |
| `LDSO_STB_GLOBAL` | macro | `headers/ldso.h:46` | `#define LDSO_STB_GLOBAL` |
| `LDSO_STT_FUNC` | macro | `headers/ldso.h:48` | `#define LDSO_STT_FUNC` |
| `LDSO_STT_NOTYPE` | macro | `headers/ldso.h:47` | `#define LDSO_STT_NOTYPE` |
| `LDSO_SYM_SIZE` | macro | `headers/ldso.h:50` | `#define LDSO_SYM_SIZE` |
| `LdsoDynInfo` | struct | `headers/ldso.h:61` | `` |
| `LdsoRelaRow` | struct | `headers/ldso.h:77` | `` |
| `LdsoSeg` | struct | `headers/ldso.h:53` | `` |
| `ldso_basename` | function | `headers/ldso.h:144` | `void ldso_basename(char *out, const char *src);` |
| `ldso_copy_str` | function | `headers/ldso.h:116` | `int ldso_copy_str(const unsigned char *file, unsigned long long fsize, unsigned long long strtab_off, unsigned long...` |
| `ldso_find_dynamic` | function | `headers/ldso.h:86` | `int ldso_find_dynamic(const unsigned char *file, unsigned long long fsize, unsigned long long *dyn_off, unsigned...` |
| `ldso_read_rela` | function | `headers/ldso.h:137` | `int ldso_read_rela(const unsigned char *file, unsigned long long fsize, unsigned long long rela_off, unsigned nrela...` |
| `ldso_rela_count` | function | `headers/ldso.h:132` | `int ldso_rela_count(const LdsoDynInfo *info, unsigned *nrela);` |
| `ldso_scan_dynamic` | function | `headers/ldso.h:103` | `int ldso_scan_dynamic(const unsigned char *file, unsigned long long fsize, unsigned long long dyn_off, unsigned long...` |
| `ldso_segments` | function | `headers/ldso.h:97` | `int ldso_segments(const unsigned char *file, unsigned long long fsize, LdsoSeg *segs, unsigned ncap, unsigned *nseg);` |
| `ldso_sym_count` | function | `headers/ldso.h:110` | `int ldso_sym_count(const unsigned char *file, unsigned long long fsize, unsigned long long hash_off, unsigned *nsyms);` |
| `ldso_sym_lookup` | function | `headers/ldso.h:124` | `int ldso_sym_lookup(const unsigned char *file, unsigned long long fsize, unsigned long long symtab_off, unsigned...` |
| `ldso_vaddr_to_offset` | function | `headers/ldso.h:92` | `int ldso_vaddr_to_offset(const unsigned char *file, unsigned long long fsize, unsigned long long va, unsigned long...` |
| `MINIOS_LEAKCHECK_H` | macro | `headers/leakcheck.h:28` | `#define MINIOS_LEAKCHECK_H` |
| `MINIOS_LK_PIPE` | macro | `headers/leakcheck.h:42` | `#define MINIOS_LK_PIPE` |
| `MINIOS_LK_PIPE` | macro | `headers/leakcheck.h:44` | `#define MINIOS_LK_PIPE` |
| `MINIOS_LK_RAW_ALLOC` | macro | `headers/leakcheck.h:82` | `#define MINIOS_LK_RAW_ALLOC(sz)` |
| `MINIOS_LK_RAW_ALLOC` | macro | `headers/leakcheck.h:88` | `#define MINIOS_LK_RAW_ALLOC(sz)` |
| `MINIOS_LK_RAW_FREE` | macro | `headers/leakcheck.h:83` | `#define MINIOS_LK_RAW_FREE(p)` |
| `MINIOS_LK_RAW_FREE` | macro | `headers/leakcheck.h:89` | `#define MINIOS_LK_RAW_FREE(p)` |
| `free` | macro | `headers/leakcheck.h:236` | `#define free(p)` |
| `kfree` | function | `headers/leakcheck.h:80` | `extern void kfree(void *ptr);` |
| `kmalloc` | function | `headers/leakcheck.h:79` | `extern void *kmalloc(unsigned long size);` |
| `kprintf` | function | `headers/leakcheck.h:81` | `extern int kprintf(const char *fmt, ...);` |
| `lk_block` | struct | `headers/leakcheck.h:50` | `` |
| `lk_block_t` | type_alias | `headers/leakcheck.h:49` | `typedef struct lk_block lk_block_t;` |
| `lk_dumpmem` | function | `headers/leakcheck.h:197` | `void lk_dumpmem(void)` |
| `lk_find` | function | `headers/leakcheck.h:120` | `static lk_block_t *lk_find(void *ptr)` |
| `lk_free` | function | `headers/leakcheck.h:130` | `void lk_free(void *ptr)` |
| `lk_live_bytes` | function | `headers/leakcheck.h:217` | `unsigned long lk_live_bytes(void)` |
| `lk_live_count` | function | `headers/leakcheck.h:206` | `unsigned long lk_live_count(void)` |
| `lk_malloc` | function | `headers/leakcheck.h:96` | `void *lk_malloc(size_t size, const char *file, int line)` |
| `lk_print` | function | `headers/leakcheck.h:186` | `static void lk_print(const char *reason, const lk_block_t *b)` |
| `lk_realloc` | function | `headers/leakcheck.h:143` | `void *lk_realloc(void *ptr, size_t size, const char *file, int line)` |
| `lk_unlink` | function | `headers/leakcheck.h:110` | `static void lk_unlink(lk_block_t *b)` |
| `malloc` | macro | `headers/leakcheck.h:235` | `#define malloc(sz)` |
| `realloc` | macro | `headers/leakcheck.h:237` | `#define realloc(p, sz)` |
| `LZ4_KERNEL_H` | macro | `headers/lz4_kernel.h:2` | `#define LZ4_KERNEL_H` |
| `LZ4_compressBound` | function | `headers/lz4_kernel.h:5` | `int LZ4_compressBound(int inputSize);` |
| `LZ4_compress_default` | function | `headers/lz4_kernel.h:4` | `int LZ4_compress_default(const char *src, char *dst, int srcSize, int dstCapacity);` |
| `LZ4_decompress_safe` | function | `headers/lz4_kernel.h:6` | `int LZ4_decompress_safe(const char *src, char *dst, int compressedSize, int dstCapacity);` |
| `MINIFETCH_H` | macro | `headers/minifetch.h:12` | `#define MINIFETCH_H` |
| `shell_cmd_minifetch` | function | `headers/minifetch.h:14` | `void shell_cmd_minifetch(void);` |
| `MINIFS_BLOCK_SIZE` | macro | `headers/minifs.h:10` | `#define MINIFS_BLOCK_SIZE` |
| `MINIFS_DIR_ENTRIES_PER_BLOCK` | macro | `headers/minifs.h:14` | `#define MINIFS_DIR_ENTRIES_PER_BLOCK` |
| `MINIFS_DIR_ENTRY_HDR_SIZE` | macro | `headers/minifs.h:78` | `#define MINIFS_DIR_ENTRY_HDR_SIZE` |
| `MINIFS_FT_DIR` | macro | `headers/minifs.h:27` | `#define MINIFS_FT_DIR` |
| `MINIFS_FT_FILE` | macro | `headers/minifs.h:26` | `#define MINIFS_FT_FILE` |
| `MINIFS_FT_SYMLINK` | macro | `headers/minifs.h:28` | `#define MINIFS_FT_SYMLINK` |
| `MINIFS_H` | macro | `headers/minifs.h:2` | `#define MINIFS_H` |
| `MINIFS_INODES_PER_BLOCK` | macro | `headers/minifs.h:13` | `#define MINIFS_INODES_PER_BLOCK` |
| `MINIFS_INODE_COMPRESSED` | macro | `headers/minifs.h:30` | `#define MINIFS_INODE_COMPRESSED` |
| `MINIFS_JOP_COMMIT` | macro | `headers/minifs.h:88` | `#define MINIFS_JOP_COMMIT` |
| `MINIFS_JOP_CREATE` | macro | `headers/minifs.h:83` | `#define MINIFS_JOP_CREATE` |
| `MINIFS_JOP_DELETE` | macro | `headers/minifs.h:84` | `#define MINIFS_JOP_DELETE` |
| `MINIFS_JOP_MKDIR` | macro | `headers/minifs.h:85` | `#define MINIFS_JOP_MKDIR` |
| `MINIFS_JOP_RMDIR` | macro | `headers/minifs.h:86` | `#define MINIFS_JOP_RMDIR` |
| `MINIFS_JOP_TRUNCATE` | macro | `headers/minifs.h:87` | `#define MINIFS_JOP_TRUNCATE` |
| `MINIFS_JOP_WRITE` | macro | `headers/minifs.h:82` | `#define MINIFS_JOP_WRITE` |
| `MINIFS_JOURNAL_BLOCKS` | macro | `headers/minifs.h:80` | `#define MINIFS_JOURNAL_BLOCKS` |
| `MINIFS_JOURNAL_MAX_ENTRIES` | macro | `headers/minifs.h:81` | `#define MINIFS_JOURNAL_MAX_ENTRIES` |
| `MINIFS_JSTATE_CLEAN` | macro | `headers/minifs.h:90` | `#define MINIFS_JSTATE_CLEAN` |
| `MINIFS_JSTATE_DIRTY` | macro | `headers/minifs.h:91` | `#define MINIFS_JSTATE_DIRTY` |
| `MINIFS_MAGIC` | macro | `headers/minifs.h:8` | `#define MINIFS_MAGIC` |
| `MINIFS_MAX_FILENAME` | macro | `headers/minifs.h:11` | `#define MINIFS_MAX_FILENAME` |
| `MINIFS_PERM_MASK` | macro | `headers/minifs.h:24` | `#define MINIFS_PERM_MASK` |
| `MINIFS_ROOT_INODE` | macro | `headers/minifs.h:12` | `#define MINIFS_ROOT_INODE` |
| `MINIFS_S_IFDIR` | macro | `headers/minifs.h:18` | `#define MINIFS_S_IFDIR` |
| `MINIFS_S_IFLNK` | macro | `headers/minifs.h:19` | `#define MINIFS_S_IFLNK` |
| `MINIFS_S_IFMT` | macro | `headers/minifs.h:16` | `#define MINIFS_S_IFMT` |
| `MINIFS_S_IFREG` | macro | `headers/minifs.h:17` | `#define MINIFS_S_IFREG` |
| `MINIFS_S_IRWXG` | macro | `headers/minifs.h:21` | `#define MINIFS_S_IRWXG` |
| `MINIFS_S_IRWXO` | macro | `headers/minifs.h:22` | `#define MINIFS_S_IRWXO` |
| `MINIFS_S_IRWXU` | macro | `headers/minifs.h:20` | `#define MINIFS_S_IRWXU` |
| `MINIFS_S_ISVTX` | macro | `headers/minifs.h:23` | `#define MINIFS_S_ISVTX` |
| `MINIFS_VERSION` | macro | `headers/minifs.h:9` | `#define MINIFS_VERSION` |
| `MiniFSDirEntry` | struct | `headers/minifs.h:71` | `` |
| `MiniFSFile` | struct | `headers/minifs.h:113` | `` |
| `MiniFSInode` | struct | `headers/minifs.h:54` | `` |
| `MiniFSJournalEntry` | struct | `headers/minifs.h:101` | `` |
| `MiniFSJournalSuper` | struct | `headers/minifs.h:93` | `` |
| `MiniFSSuper` | struct | `headers/minifs.h:35` | `` |
| `minifs_access` | function | `headers/minifs.h:138` | `int minifs_access(const char *path);` |
| `minifs_access_ino` | function | `headers/minifs.h:139` | `int minifs_access_ino(int inode_num, int want);` |
| `minifs_alloc_block` | function | `headers/minifs.h:151` | `int minifs_alloc_block(void);` |
| `minifs_alloc_inode` | function | `headers/minifs.h:153` | `int minifs_alloc_inode(void);` |
| `minifs_chmod` | function | `headers/minifs.h:140` | `int minifs_chmod(const char *path, unsigned short mode);` |
| `minifs_chmod_ino` | function | `headers/minifs.h:142` | `int minifs_chmod_ino(int ino, unsigned short mode);` |
| `minifs_chown` | function | `headers/minifs.h:141` | `int minifs_chown(const char *path, unsigned int uid, unsigned int gid);` |
| `minifs_chown_ino` | function | `headers/minifs.h:143` | `int minifs_chown_ino(int ino, unsigned int uid, unsigned int gid);` |
| `minifs_compress` | function | `headers/minifs.h:32` | `unsigned int minifs_compress(const void *src, unsigned int src_len, void *dst, unsigned int dst_cap);` |
| `minifs_create` | function | `headers/minifs.h:125` | `int minifs_create(const char *path, unsigned short mode);` |
| `minifs_decompress` | function | `headers/minifs.h:33` | `unsigned int minifs_decompress(const void *src, unsigned int src_len, void *dst, unsigned int dst_cap);` |
| `minifs_dir_add_entry` | function | `headers/minifs.h:147` | `int minifs_dir_add_entry(int dir_inode, const char *name, int child_inode, unsigned char type);` |
| `minifs_dir_lookup` | function | `headers/minifs.h:146` | `int minifs_dir_lookup(int dir_inode, const char *name);` |
| `minifs_dir_read` | function | `headers/minifs.h:149` | `int minifs_dir_read(int dir_inode, int index, MiniFSDirEntry *out, char *name_out);` |
| `minifs_dir_remove_entry` | function | `headers/minifs.h:148` | `int minifs_dir_remove_entry(int dir_inode, const char *name);` |
| `minifs_file_close` | function | `headers/minifs.h:167` | `int minifs_file_close(MiniFSFile *f);` |
| `minifs_file_open` | function | `headers/minifs.h:166` | `MiniFSFile *minifs_file_open(int inode_num, int flags);` |
| `minifs_free_block` | function | `headers/minifs.h:152` | `void minifs_free_block(unsigned int block);` |
| `minifs_free_inode` | function | `headers/minifs.h:154` | `void minifs_free_inode(int inode_num);` |
| `minifs_get_lba_start` | function | `headers/minifs.h:169` | `unsigned int minifs_get_lba_start(void);` |
| `minifs_get_total_blocks` | function | `headers/minifs.h:170` | `unsigned int minifs_get_total_blocks(void);` |
| `minifs_init` | function | `headers/minifs.h:120` | `void minifs_init(void);` |
| `minifs_inode_alloc_block` | function | `headers/minifs.h:156` | `int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logical_block);` |
| `minifs_inode_get_block` | function | `headers/minifs.h:155` | `int minifs_inode_get_block(MiniFSInode *inode, unsigned int logical_block, unsigned int *phys_block);` |
| `minifs_is_mounted` | function | `headers/minifs.h:123` | `int minifs_is_mounted(void);` |
| `minifs_journal_abort` | function | `headers/minifs.h:163` | `void minifs_journal_abort(void);` |
| `minifs_journal_add_block` | function | `headers/minifs.h:159` | `void minifs_journal_add_block(unsigned int block);` |
| `minifs_journal_begin` | function | `headers/minifs.h:158` | `void minifs_journal_begin(unsigned int txn_id);` |
| `minifs_journal_clear` | function | `headers/minifs.h:162` | `void minifs_journal_clear(void);` |
| `minifs_journal_commit` | function | `headers/minifs.h:161` | `int minifs_journal_commit(unsigned int txn_id);` |
| `minifs_journal_recover` | function | `headers/minifs.h:164` | `void minifs_journal_recover(void);` |
| `minifs_journal_touch` | function | `headers/minifs.h:160` | `void minifs_journal_touch(unsigned int phys);` |
| `minifs_mkdir` | function | `headers/minifs.h:126` | `int minifs_mkdir(const char *path, unsigned short mode);` |
| `minifs_mount` | function | `headers/minifs.h:121` | `int minifs_mount(void);` |
| `minifs_read` | function | `headers/minifs.h:134` | `int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len);` |
| `minifs_rename` | function | `headers/minifs.h:133` | `int minifs_rename(const char *oldpath, const char *newpath);` |
| `minifs_resolve_path` | function | `headers/minifs.h:145` | `int minifs_resolve_path(const char *path);` |
| `minifs_rmdir` | function | `headers/minifs.h:128` | `int minifs_rmdir(const char *path);` |
| `minifs_stat` | function | `headers/minifs.h:137` | `int minifs_stat(int inode_num, MiniFSInode *out);` |
| `minifs_sync` | function | `headers/minifs.h:122` | `int minifs_sync(void);` |
| `minifs_truncate` | function | `headers/minifs.h:136` | `int minifs_truncate(int inode_num, unsigned int new_size);` |
| `minifs_unlink` | function | `headers/minifs.h:127` | `int minifs_unlink(const char *path);` |
| `minifs_usage` | function | `headers/minifs.h:172` | `void minifs_usage(unsigned int *free_b, unsigned int *total_b, unsigned int *free_i, unsigned int *total_i);` |
| `minifs_write` | function | `headers/minifs.h:135` | `int minifs_write(int inode_num, const void *buf, unsigned int offset, unsigned int len);` |
| `refuses` | function | `headers/minifs.h:131` | `* An existing file dst refuses (no silent overwrite);` |
| `NET_ACCEPT_TMO_MS` | macro | `headers/net.h:71` | `#define NET_ACCEPT_TMO_MS` |
| `NET_ARP_CACHE` | macro | `headers/net.h:50` | `#define NET_ARP_CACHE` |
| `NET_ARP_REPLY` | macro | `headers/net.h:52` | `#define NET_ARP_REPLY` |
| `NET_ARP_REQUEST` | macro | `headers/net.h:51` | `#define NET_ARP_REQUEST` |
| `NET_CONNECT_TMO_S` | macro | `headers/net.h:69` | `#define NET_CONNECT_TMO_S` |
| `NET_DNS` | macro | `headers/net.h:8` | `#define NET_DNS` |
| `NET_DNS_PORT` | macro | `headers/net.h:65` | `#define NET_DNS_PORT` |
| `NET_DNS_TMO_MS` | macro | `headers/net.h:68` | `#define NET_DNS_TMO_MS` |
| `NET_DNS_TRIES` | macro | `headers/net.h:67` | `#define NET_DNS_TRIES` |
| `NET_EPHEMERAL_MIN` | macro | `headers/net.h:66` | `#define NET_EPHEMERAL_MIN` |
| `NET_ETHERTYPE_ARP` | macro | `headers/net.h:41` | `#define NET_ETHERTYPE_ARP` |
| `NET_ETHERTYPE_IP` | macro | `headers/net.h:40` | `#define NET_ETHERTYPE_IP` |
| `NET_ETHERTYPE_IPV6` | macro | `headers/net.h:42` | `#define NET_ETHERTYPE_IPV6` |
| `NET_ETH_ALEN` | macro | `headers/net.h:39` | `#define NET_ETH_ALEN` |
| `NET_FD_BASE` | macro | `headers/net.h:75` | `#define NET_FD_BASE` |
| `NET_GATEWAY` | macro | `headers/net.h:7` | `#define NET_GATEWAY` |
| `NET_H` | macro | `headers/net.h:2` | `#define NET_H` |
| `NET_IOV_LEN` | macro | `headers/net.h:101` | `#define NET_IOV_LEN` |
| `NET_IOV_MAX` | macro | `headers/net.h:102` | `#define NET_IOV_MAX` |
| `NET_IP_ADDR` | macro | `headers/net.h:5` | `#define NET_IP_ADDR` |
| `NET_MAX_FRAME` | macro | `headers/net.h:35` | `#define NET_MAX_FRAME` |
| `NET_MMSGHDR_LEN` | macro | `headers/net.h:95` | `#define NET_MMSGHDR_LEN` |
| `NET_MMSGHDR_LEN_OFF` | macro | `headers/net.h:100` | `#define NET_MMSGHDR_LEN_OFF` |
| `NET_MMSG_MAX` | macro | `headers/net.h:103` | `#define NET_MMSG_MAX` |
| `NET_MSGHDR_IOVLEN_OFF` | macro | `headers/net.h:99` | `#define NET_MSGHDR_IOVLEN_OFF` |
| `NET_MSGHDR_IOV_OFF` | macro | `headers/net.h:98` | `#define NET_MSGHDR_IOV_OFF` |
| `NET_MSGHDR_LEN` | macro | `headers/net.h:94` | `#define NET_MSGHDR_LEN` |
| `NET_MSGHDR_NAMELEN_OFF` | macro | `headers/net.h:97` | `#define NET_MSGHDR_NAMELEN_OFF` |
| `NET_MSGHDR_NAME_OFF` | macro | `headers/net.h:96` | `#define NET_MSGHDR_NAME_OFF` |
| `NET_NETMASK` | macro | `headers/net.h:6` | `#define NET_NETMASK` |

Next: [SYMBOLS_p9.md](SYMBOLS_p9.md)

# Symbols (page 9 of 36)
Previous: [SYMBOLS_p8.md](SYMBOLS_p8.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `cursor_erase` | function | `headers/kernel/vga_cursor.h:25` | `void cursor_erase(void);` |
| `cursor_invalidate` | function | `headers/kernel/vga_cursor.h:29` | `void cursor_invalidate(void);` |
| `cursor_move` | function | `headers/kernel/vga_cursor.h:22` | `void cursor_move(int mx, int my);` |
| `cursor_note_repaint` | function | `headers/kernel/vga_cursor.h:32` | `void cursor_note_repaint(int x0, int y0, int w, int h);` |
| `cursor_on_screen` | function | `headers/kernel/vga_cursor.h:26` | `int cursor_on_screen(int *x, int *y);` |
| `cursor_over` | function | `headers/kernel/vga_cursor.h:16` | `int cursor_over(int x0, int y0, int w, int h);` |
| `cursor_place` | function | `headers/kernel/vga_cursor.h:19` | `void cursor_place(int mx, int my);` |
| `KERNEL_SIGACTION_BYTES` | macro | `headers/ksignal.h:108` | `#define KERNEL_SIGACTION_BYTES` |
| `KSIGNAL_FPSTATE_BYTES` | macro | `headers/ksignal.h:174` | `#define KSIGNAL_FPSTATE_BYTES` |
| `KSIGNAL_FPSTATE_MXCSR_OFF` | macro | `headers/ksignal.h:175` | `#define KSIGNAL_FPSTATE_MXCSR_OFF` |
| `KSIGNAL_FPSTATE_OFF` | macro | `headers/ksignal.h:192` | `#define KSIGNAL_FPSTATE_OFF` |
| `KSIGNAL_FRAME_BYTES` | macro | `headers/ksignal.h:185` | `#define KSIGNAL_FRAME_BYTES` |
| `KSIGNAL_FRAME_SLACK` | macro | `headers/ksignal.h:186` | `#define KSIGNAL_FRAME_SLACK` |
| `KSIGNAL_H` | macro | `headers/ksignal.h:2` | `#define KSIGNAL_H` |
| `KSIGNAL_INFO_CHLD_STATUS_OFF` | macro | `headers/ksignal.h:167` | `#define KSIGNAL_INFO_CHLD_STATUS_OFF` |
| `KSIGNAL_INFO_FAULT_ADDR_OFF` | macro | `headers/ksignal.h:168` | `#define KSIGNAL_INFO_FAULT_ADDR_OFF` |
| `KSIGNAL_INFO_KILL_PID_OFF` | macro | `headers/ksignal.h:165` | `#define KSIGNAL_INFO_KILL_PID_OFF` |
| `KSIGNAL_INFO_KILL_UID_OFF` | macro | `headers/ksignal.h:166` | `#define KSIGNAL_INFO_KILL_UID_OFF` |
| `KSIGNAL_INFO_OFF` | macro | `headers/ksignal.h:191` | `#define KSIGNAL_INFO_OFF` |
| `KSIGNAL_MCONTEXT_OFF` | macro | `headers/ksignal.h:189` | `#define KSIGNAL_MCONTEXT_OFF` |
| `KSIGNAL_MXCSR_VALID` | macro | `headers/ksignal.h:176` | `#define KSIGNAL_MXCSR_VALID` |
| `KSIGNAL_PRETCODE_BYTES` | macro | `headers/ksignal.h:187` | `#define KSIGNAL_PRETCODE_BYTES` |
| `KSIGNAL_RFLAGS_FORCE` | macro | `headers/ksignal.h:198` | `#define KSIGNAL_RFLAGS_FORCE` |
| `KSIGNAL_RFLAGS_KEEP` | macro | `headers/ksignal.h:197` | `#define KSIGNAL_RFLAGS_KEEP` |
| `KSIGNAL_SIGINFO_BYTES` | macro | `headers/ksignal.h:164` | `#define KSIGNAL_SIGINFO_BYTES` |
| `KSIGNAL_SIGMASK_OFF` | macro | `headers/ksignal.h:190` | `#define KSIGNAL_SIGMASK_OFF` |
| `KSIGNAL_UCONTEXT_BYTES` | macro | `headers/ksignal.h:153` | `#define KSIGNAL_UCONTEXT_BYTES` |
| `KSIGNAL_UC_OFF` | macro | `headers/ksignal.h:188` | `#define KSIGNAL_UC_OFF` |
| `KSIGNAL_UC_SIGMASK_OFF` | macro | `headers/ksignal.h:154` | `#define KSIGNAL_UC_SIGMASK_OFF` |
| `LINUX_CLD_CONTINUED` | macro | `headers/ksignal.h:90` | `#define LINUX_CLD_CONTINUED` |
| `LINUX_CLD_DUMPED` | macro | `headers/ksignal.h:88` | `#define LINUX_CLD_DUMPED` |
| `LINUX_CLD_EXITED` | macro | `headers/ksignal.h:86` | `#define LINUX_CLD_EXITED` |
| `LINUX_CLD_KILLED` | macro | `headers/ksignal.h:87` | `#define LINUX_CLD_KILLED` |
| `LINUX_CLD_STOPPED` | macro | `headers/ksignal.h:89` | `#define LINUX_CLD_STOPPED` |
| `LINUX_MINSIGSTKSZ` | macro | `headers/ksignal.h:31` | `#define LINUX_MINSIGSTKSZ` |
| `LINUX_NSIG` | macro | `headers/ksignal.h:24` | `#define LINUX_NSIG` |
| `LINUX_SA_NOCLDSTOP` | macro | `headers/ksignal.h:62` | `#define LINUX_SA_NOCLDSTOP` |
| `LINUX_SA_NOCLDWAIT` | macro | `headers/ksignal.h:63` | `#define LINUX_SA_NOCLDWAIT` |
| `LINUX_SA_NODEFER` | macro | `headers/ksignal.h:68` | `#define LINUX_SA_NODEFER` |
| `LINUX_SA_ONSTACK` | macro | `headers/ksignal.h:66` | `#define LINUX_SA_ONSTACK` |
| `LINUX_SA_RESETHAND` | macro | `headers/ksignal.h:69` | `#define LINUX_SA_RESETHAND` |
| `LINUX_SA_RESTART` | macro | `headers/ksignal.h:67` | `#define LINUX_SA_RESTART` |
| `LINUX_SA_RESTORER` | macro | `headers/ksignal.h:65` | `#define LINUX_SA_RESTORER` |
| `LINUX_SA_SIGINFO` | macro | `headers/ksignal.h:64` | `#define LINUX_SA_SIGINFO` |
| `LINUX_SIGABRT` | macro | `headers/ksignal.h:38` | `#define LINUX_SIGABRT` |
| `LINUX_SIGALRM` | macro | `headers/ksignal.h:46` | `#define LINUX_SIGALRM` |
| `LINUX_SIGBUS` | macro | `headers/ksignal.h:39` | `#define LINUX_SIGBUS` |
| `LINUX_SIGCHLD` | macro | `headers/ksignal.h:48` | `#define LINUX_SIGCHLD` |
| `LINUX_SIGCONT` | macro | `headers/ksignal.h:49` | `#define LINUX_SIGCONT` |
| `LINUX_SIGFPE` | macro | `headers/ksignal.h:40` | `#define LINUX_SIGFPE` |
| `LINUX_SIGHUP` | macro | `headers/ksignal.h:33` | `#define LINUX_SIGHUP` |
| `LINUX_SIGILL` | macro | `headers/ksignal.h:36` | `#define LINUX_SIGILL` |
| `LINUX_SIGINT` | macro | `headers/ksignal.h:34` | `#define LINUX_SIGINT` |
| `LINUX_SIGKILL` | macro | `headers/ksignal.h:41` | `#define LINUX_SIGKILL` |
| `LINUX_SIGNAL_MAX` | macro | `headers/ksignal.h:25` | `#define LINUX_SIGNAL_MAX` |
| `LINUX_SIGPIPE` | macro | `headers/ksignal.h:45` | `#define LINUX_SIGPIPE` |
| `LINUX_SIGQUIT` | macro | `headers/ksignal.h:35` | `#define LINUX_SIGQUIT` |
| `LINUX_SIGRTMIN` | macro | `headers/ksignal.h:57` | `#define LINUX_SIGRTMIN` |
| `LINUX_SIGSEGV` | macro | `headers/ksignal.h:43` | `#define LINUX_SIGSEGV` |
| `LINUX_SIGSET_BYTES` | macro | `headers/ksignal.h:26` | `#define LINUX_SIGSET_BYTES` |
| `LINUX_SIGSTOP` | macro | `headers/ksignal.h:50` | `#define LINUX_SIGSTOP` |
| `LINUX_SIGSYS` | macro | `headers/ksignal.h:56` | `#define LINUX_SIGSYS` |
| `LINUX_SIGTERM` | macro | `headers/ksignal.h:47` | `#define LINUX_SIGTERM` |
| `LINUX_SIGTRAP` | macro | `headers/ksignal.h:37` | `#define LINUX_SIGTRAP` |
| `LINUX_SIGTSTP` | macro | `headers/ksignal.h:51` | `#define LINUX_SIGTSTP` |
| `LINUX_SIGTTIN` | macro | `headers/ksignal.h:52` | `#define LINUX_SIGTTIN` |
| `LINUX_SIGTTOU` | macro | `headers/ksignal.h:53` | `#define LINUX_SIGTTOU` |
| `LINUX_SIGURG` | macro | `headers/ksignal.h:54` | `#define LINUX_SIGURG` |
| `LINUX_SIGUSR1` | macro | `headers/ksignal.h:42` | `#define LINUX_SIGUSR1` |
| `LINUX_SIGUSR2` | macro | `headers/ksignal.h:44` | `#define LINUX_SIGUSR2` |
| `LINUX_SIGWINCH` | macro | `headers/ksignal.h:55` | `#define LINUX_SIGWINCH` |
| `LINUX_SIG_BLOCK` | macro | `headers/ksignal.h:71` | `#define LINUX_SIG_BLOCK` |
| `LINUX_SIG_DFL` | macro | `headers/ksignal.h:59` | `#define LINUX_SIG_DFL` |
| `LINUX_SIG_IGN` | macro | `headers/ksignal.h:60` | `#define LINUX_SIG_IGN` |
| `LINUX_SIG_SETMASK` | macro | `headers/ksignal.h:73` | `#define LINUX_SIG_SETMASK` |
| `LINUX_SIG_UNBLOCK` | macro | `headers/ksignal.h:72` | `#define LINUX_SIG_UNBLOCK` |
| `LINUX_SI_KERNEL` | macro | `headers/ksignal.h:84` | `#define LINUX_SI_KERNEL` |
| `LINUX_SI_TKILL` | macro | `headers/ksignal.h:85` | `#define LINUX_SI_TKILL` |
| `LINUX_SI_USER` | macro | `headers/ksignal.h:83` | `#define LINUX_SI_USER` |
| `LINUX_SS_AUTODISARM` | macro | `headers/ksignal.h:29` | `#define LINUX_SS_AUTODISARM` |
| `LINUX_SS_DISABLE` | macro | `headers/ksignal.h:28` | `#define LINUX_SS_DISABLE` |
| `LINUX_SS_ONSTACK` | macro | `headers/ksignal.h:27` | `#define LINUX_SS_ONSTACK` |
| `LINUX_STACK_T_BYTES` | macro | `headers/ksignal.h:30` | `#define LINUX_STACK_T_BYTES` |
| `SIGDEF_CONT` | macro | `headers/ksignal.h:80` | `#define SIGDEF_CONT` |
| `SIGDEF_CORE` | macro | `headers/ksignal.h:77` | `#define SIGDEF_CORE` |
| `SIGDEF_IGNORE` | macro | `headers/ksignal.h:78` | `#define SIGDEF_IGNORE` |
| `SIGDEF_STOP` | macro | `headers/ksignal.h:79` | `#define SIGDEF_STOP` |
| `SIGDEF_TERM` | macro | `headers/ksignal.h:76` | `#define SIGDEF_TERM` |
| `SIGREG_CR2` | macro | `headers/ksignal.h:133` | `#define SIGREG_CR2` |
| `SIGREG_CSGSFS` | macro | `headers/ksignal.h:129` | `#define SIGREG_CSGSFS` |
| `SIGREG_EFL` | macro | `headers/ksignal.h:128` | `#define SIGREG_EFL` |
| `SIGREG_ERR` | macro | `headers/ksignal.h:130` | `#define SIGREG_ERR` |
| `SIGREG_NGREG` | macro | `headers/ksignal.h:134` | `#define SIGREG_NGREG` |
| `SIGREG_OLDMASK` | macro | `headers/ksignal.h:132` | `#define SIGREG_OLDMASK` |
| `SIGREG_R10` | macro | `headers/ksignal.h:113` | `#define SIGREG_R10` |
| `SIGREG_R11` | macro | `headers/ksignal.h:114` | `#define SIGREG_R11` |
| `SIGREG_R12` | macro | `headers/ksignal.h:115` | `#define SIGREG_R12` |
| `SIGREG_R13` | macro | `headers/ksignal.h:116` | `#define SIGREG_R13` |
| `SIGREG_R14` | macro | `headers/ksignal.h:117` | `#define SIGREG_R14` |
| `SIGREG_R15` | macro | `headers/ksignal.h:118` | `#define SIGREG_R15` |
| `SIGREG_R8` | macro | `headers/ksignal.h:111` | `#define SIGREG_R8` |
| `SIGREG_R9` | macro | `headers/ksignal.h:112` | `#define SIGREG_R9` |
| `SIGREG_RAX` | macro | `headers/ksignal.h:124` | `#define SIGREG_RAX` |
| `SIGREG_RBP` | macro | `headers/ksignal.h:121` | `#define SIGREG_RBP` |
| `SIGREG_RBX` | macro | `headers/ksignal.h:122` | `#define SIGREG_RBX` |
| `SIGREG_RCX` | macro | `headers/ksignal.h:125` | `#define SIGREG_RCX` |
| `SIGREG_RDI` | macro | `headers/ksignal.h:119` | `#define SIGREG_RDI` |
| `SIGREG_RDX` | macro | `headers/ksignal.h:123` | `#define SIGREG_RDX` |
| `SIGREG_RIP` | macro | `headers/ksignal.h:127` | `#define SIGREG_RIP` |
| `SIGREG_RSI` | macro | `headers/ksignal.h:120` | `#define SIGREG_RSI` |
| `SIGREG_RSP` | macro | `headers/ksignal.h:126` | `#define SIGREG_RSP` |
| `SIGREG_TRAPNO` | macro | `headers/ksignal.h:131` | `#define SIGREG_TRAPNO` |
| `kernel_sigaction_t` | struct | `headers/ksignal.h:94` | `` |
| `ksignal_frame_t` | struct | `headers/ksignal.h:178` | `` |
| `ksignal_mcontext_t` | struct | `headers/ksignal.h:136` | `` |
| `ksignal_siginfo_t` | struct | `headers/ksignal.h:156` | `` |
| `ksignal_ucontext_t` | struct | `headers/ksignal.h:142` | `` |
| `signal_altstack_t` | struct | `headers/ksignal.h:101` | `` |
| `signal_bit` | function | `headers/ksignal.h:204` | `static inline uint64_t signal_bit(int sig)` |
| `signal_default_action` | function | `headers/ksignal.h:238` | `static inline int signal_default_action(int sig)` |
| `signal_handler_mask` | function | `headers/ksignal.h:268` | `static inline uint64_t signal_handler_mask(uint64_t blocked, int sig,                            ...` |
| `signal_next_pending` | function | `headers/ksignal.h:226` | `static inline int signal_next_pending(uint64_t pending, uint64_t blocked)` |
| `signal_rflags_restore` | function | `headers/ksignal.h:277` | `static inline uint64_t signal_rflags_restore(uint64_t saved)` |
| `signal_set_add` | function | `headers/ksignal.h:212` | `static inline uint64_t signal_set_add(uint64_t set, int sig)` |
| `signal_set_del` | function | `headers/ksignal.h:216` | `static inline uint64_t signal_set_del(uint64_t set, int sig)` |
| `signal_set_member` | function | `headers/ksignal.h:208` | `static inline int signal_set_member(uint64_t set, int sig)` |
| `signal_set_normalize` | function | `headers/ksignal.h:221` | `static inline uint64_t signal_set_normalize(uint64_t set)` |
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
| `minifs_access` | function | `headers/minifs.h:139` | `int minifs_access(const char *path);` |
| `minifs_access_ino` | function | `headers/minifs.h:140` | `int minifs_access_ino(int inode_num, int want);` |
| `minifs_alloc_block` | function | `headers/minifs.h:153` | `int minifs_alloc_block(void);` |
| `minifs_alloc_inode` | function | `headers/minifs.h:155` | `int minifs_alloc_inode(void);` |
| `minifs_chmod` | function | `headers/minifs.h:141` | `int minifs_chmod(const char *path, unsigned short mode);` |
| `minifs_chmod_ino` | function | `headers/minifs.h:143` | `int minifs_chmod_ino(int ino, unsigned short mode);` |
| `minifs_chown` | function | `headers/minifs.h:142` | `int minifs_chown(const char *path, unsigned int uid, unsigned int gid);` |
| `minifs_chown_ino` | function | `headers/minifs.h:144` | `int minifs_chown_ino(int ino, unsigned int uid, unsigned int gid);` |
| `minifs_compress` | function | `headers/minifs.h:32` | `unsigned int minifs_compress(const void *src, unsigned int src_len, void *dst, unsigned int dst_cap);` |
| `minifs_content_version` | function | `headers/minifs.h:135` | `unsigned minifs_content_version(int ino);` |
| `minifs_create` | function | `headers/minifs.h:125` | `int minifs_create(const char *path, unsigned short mode);` |
| `minifs_decompress` | function | `headers/minifs.h:33` | `unsigned int minifs_decompress(const void *src, unsigned int src_len, void *dst, unsigned int dst_cap);` |
| `minifs_dir_add_entry` | function | `headers/minifs.h:149` | `int minifs_dir_add_entry(int dir_inode, const char *name, int child_inode, unsigned char type);` |
| `minifs_dir_lookup` | function | `headers/minifs.h:148` | `int minifs_dir_lookup(int dir_inode, const char *name);` |
| `minifs_dir_read` | function | `headers/minifs.h:151` | `int minifs_dir_read(int dir_inode, int index, MiniFSDirEntry *out, char *name_out);` |
| `minifs_dir_remove_entry` | function | `headers/minifs.h:150` | `int minifs_dir_remove_entry(int dir_inode, const char *name);` |
| `minifs_file_close` | function | `headers/minifs.h:169` | `int minifs_file_close(MiniFSFile *f);` |
| `minifs_file_open` | function | `headers/minifs.h:168` | `MiniFSFile *minifs_file_open(int inode_num, int flags);` |
| `minifs_free_block` | function | `headers/minifs.h:154` | `void minifs_free_block(unsigned int block);` |
| `minifs_free_inode` | function | `headers/minifs.h:156` | `void minifs_free_inode(int inode_num);` |
| `minifs_get_lba_start` | function | `headers/minifs.h:171` | `unsigned int minifs_get_lba_start(void);` |
| `minifs_get_total_blocks` | function | `headers/minifs.h:172` | `unsigned int minifs_get_total_blocks(void);` |
| `minifs_init` | function | `headers/minifs.h:120` | `void minifs_init(void);` |
| `minifs_inode_alloc_block` | function | `headers/minifs.h:158` | `int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logical_block);` |
| `minifs_inode_get_block` | function | `headers/minifs.h:157` | `int minifs_inode_get_block(MiniFSInode *inode, unsigned int logical_block, unsigned int *phys_block);` |
| `minifs_is_mounted` | function | `headers/minifs.h:123` | `int minifs_is_mounted(void);` |
| `minifs_journal_abort` | function | `headers/minifs.h:165` | `void minifs_journal_abort(void);` |
| `minifs_journal_add_block` | function | `headers/minifs.h:161` | `void minifs_journal_add_block(unsigned int block);` |
| `minifs_journal_begin` | function | `headers/minifs.h:160` | `void minifs_journal_begin(unsigned int txn_id);` |
| `minifs_journal_clear` | function | `headers/minifs.h:164` | `void minifs_journal_clear(void);` |
| `minifs_journal_commit` | function | `headers/minifs.h:163` | `int minifs_journal_commit(unsigned int txn_id);` |
| `minifs_journal_recover` | function | `headers/minifs.h:166` | `void minifs_journal_recover(void);` |
| `minifs_journal_touch` | function | `headers/minifs.h:162` | `void minifs_journal_touch(unsigned int phys);` |
| `minifs_mkdir` | function | `headers/minifs.h:126` | `int minifs_mkdir(const char *path, unsigned short mode);` |
| `minifs_mount` | function | `headers/minifs.h:121` | `int minifs_mount(void);` |
| `minifs_read` | function | `headers/minifs.h:134` | `int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len);` |
| `minifs_rename` | function | `headers/minifs.h:133` | `int minifs_rename(const char *oldpath, const char *newpath);` |
| `minifs_resolve_path` | function | `headers/minifs.h:147` | `int minifs_resolve_path(const char *path);` |
| `minifs_rmdir` | function | `headers/minifs.h:128` | `int minifs_rmdir(const char *path);` |
| `minifs_set_times` | function | `headers/minifs.h:145` | `int minifs_set_times(int ino, unsigned int atime, unsigned int mtime);` |
| `minifs_stat` | function | `headers/minifs.h:138` | `int minifs_stat(int inode_num, MiniFSInode *out);` |
| `minifs_sync` | function | `headers/minifs.h:122` | `int minifs_sync(void);` |
| `minifs_truncate` | function | `headers/minifs.h:137` | `int minifs_truncate(int inode_num, unsigned int new_size);` |
| `minifs_unlink` | function | `headers/minifs.h:127` | `int minifs_unlink(const char *path);` |
| `minifs_usage` | function | `headers/minifs.h:174` | `void minifs_usage(unsigned int *free_b, unsigned int *total_b, unsigned int *free_i, unsigned int *total_i);` |
| `minifs_write` | function | `headers/minifs.h:136` | `int minifs_write(int inode_num, const void *buf, unsigned int offset, unsigned int len);` |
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
| `NET_IOV_LEN` | macro | `headers/net.h:104` | `#define NET_IOV_LEN` |
| `NET_IOV_MAX` | macro | `headers/net.h:105` | `#define NET_IOV_MAX` |
| `NET_IP_ADDR` | macro | `headers/net.h:5` | `#define NET_IP_ADDR` |
| `NET_MAX_FRAME` | macro | `headers/net.h:35` | `#define NET_MAX_FRAME` |
| `NET_MMSGHDR_LEN` | macro | `headers/net.h:95` | `#define NET_MMSGHDR_LEN` |
| `NET_MMSGHDR_LEN_OFF` | macro | `headers/net.h:103` | `#define NET_MMSGHDR_LEN_OFF` |
| `NET_MMSG_MAX` | macro | `headers/net.h:106` | `#define NET_MMSG_MAX` |
| `NET_MSGHDR_CONTROLLEN_OFF` | macro | `headers/net.h:101` | `#define NET_MSGHDR_CONTROLLEN_OFF` |
| `NET_MSGHDR_CONTROL_OFF` | macro | `headers/net.h:100` | `#define NET_MSGHDR_CONTROL_OFF` |
| `NET_MSGHDR_FLAGS_OFF` | macro | `headers/net.h:102` | `#define NET_MSGHDR_FLAGS_OFF` |
| `NET_MSGHDR_IOVLEN_OFF` | macro | `headers/net.h:99` | `#define NET_MSGHDR_IOVLEN_OFF` |
| `NET_MSGHDR_IOV_OFF` | macro | `headers/net.h:98` | `#define NET_MSGHDR_IOV_OFF` |
| `NET_MSGHDR_LEN` | macro | `headers/net.h:94` | `#define NET_MSGHDR_LEN` |
| `NET_MSGHDR_NAMELEN_OFF` | macro | `headers/net.h:97` | `#define NET_MSGHDR_NAMELEN_OFF` |
| `NET_MSGHDR_NAME_OFF` | macro | `headers/net.h:96` | `#define NET_MSGHDR_NAME_OFF` |
| `NET_NETMASK` | macro | `headers/net.h:6` | `#define NET_NETMASK` |
| `NET_PCI_DEVICE` | macro | `headers/net.h:20` | `#define NET_PCI_DEVICE` |
| `NET_PCI_VENDOR` | macro | `headers/net.h:19` | `#define NET_PCI_VENDOR` |
| `NET_POLLERR` | macro | `headers/net.h:14` | `#define NET_POLLERR` |
| `NET_POLLHUP` | macro | `headers/net.h:15` | `#define NET_POLLHUP` |
| `NET_POLLIN` | macro | `headers/net.h:12` | `#define NET_POLLIN` |
| `NET_POLLNVAL` | macro | `headers/net.h:16` | `#define NET_POLLNVAL` |
| `NET_POLLOUT` | macro | `headers/net.h:13` | `#define NET_POLLOUT` |
| `NET_PROTO_ICMP` | macro | `headers/net.h:45` | `#define NET_PROTO_ICMP` |
| `NET_PROTO_TCP` | macro | `headers/net.h:46` | `#define NET_PROTO_TCP` |
| `NET_PROTO_UDP` | macro | `headers/net.h:47` | `#define NET_PROTO_UDP` |
| `NET_RCR` | macro | `headers/net.h:34` | `#define NET_RCR` |
| `NET_RETRY_MS` | macro | `headers/net.h:70` | `#define NET_RETRY_MS` |
| `NET_RX_ALIGN` | macro | `headers/net.h:27` | `#define NET_RX_ALIGN` |
| `NET_RX_BUF_LEN` | macro | `headers/net.h:26` | `#define NET_RX_BUF_LEN` |
| `NET_RX_RING_PAD` | macro | `headers/net.h:31` | `#define NET_RX_RING_PAD` |
| `NET_RX_RING_SIZE` | macro | `headers/net.h:63` | `#define NET_RX_RING_SIZE` |
| `NET_SOCKADDR_IN_LEN` | macro | `headers/net.h:92` | `#define NET_SOCKADDR_IN_LEN` |
| `NET_SOCKETS` | macro | `headers/net.h:64` | `#define NET_SOCKETS` |
| `NET_SOCK_RX_BUF` | macro | `headers/net.h:61` | `#define NET_SOCK_RX_BUF` |
| `NET_TCP_MSS` | macro | `headers/net.h:55` | `#define NET_TCP_MSS` |
| `NET_TCP_MSS_RX` | macro | `headers/net.h:57` | `#define NET_TCP_MSS_RX` |
| `NET_TX_MAX` | macro | `headers/net.h:72` | `#define NET_TX_MAX` |
| `NET_TX_SLOTS` | macro | `headers/net.h:36` | `#define NET_TX_SLOTS` |
| `NET_UDP_DGRAM_MAX` | macro | `headers/net.h:82` | `#define NET_UDP_DGRAM_MAX` |
| `NET_UDP_EPHEMERAL_MAX` | macro | `headers/net.h:85` | `#define NET_UDP_EPHEMERAL_MAX` |
| `NET_UDP_EPHEMERAL_MIN` | macro | `headers/net.h:84` | `#define NET_UDP_EPHEMERAL_MIN` |
| `NET_UDP_FD_BASE` | macro | `headers/net.h:83` | `#define NET_UDP_FD_BASE` |
| `NET_UDP_QUEUE` | macro | `headers/net.h:81` | `#define NET_UDP_QUEUE` |
| `NET_UDP_SOCKETS` | macro | `headers/net.h:80` | `#define NET_UDP_SOCKETS` |
| `NET_UNIX_BUF` | macro | `headers/net.h:91` | `#define NET_UNIX_BUF` |
| `NET_UNIX_FD_BASE` | macro | `headers/net.h:90` | `#define NET_UNIX_FD_BASE` |
| `NET_UNIX_PAIRS` | macro | `headers/net.h:89` | `#define NET_UNIX_PAIRS` |
| `NET_WINDOW_STEP` | macro | `headers/net.h:62` | `#define NET_WINDOW_STEP` |
| `demux` | function | `headers/net.h:156` | `* segment through the production demux (httpd selftest). */ int net_listen(unsigned short port);` |
| `net6_rx_dropped` | variable | `headers/net.h:193` | `extern unsigned int net6_rx_dropped;` |
| `net_accept` | function | `headers/net.h:159` | `int net_accept(int fd, unsigned long timeout_ms);` |
| `net_accept_nb` | function | `headers/net.h:158` | `int net_accept_nb(int fd);` |
| `net_close` | function | `headers/net.h:150` | `void net_close(int fd);` |
| `net_cmd_dns` | function | `headers/net.h:141` | `void net_cmd_dns(const char *host);` |
| `net_cmd_ping` | function | `headers/net.h:139` | `void net_cmd_ping(const char *ip_text);` |
| `net_cmd_status` | function | `headers/net.h:138` | `void net_cmd_status(void);` |
| `net_connect` | function | `headers/net.h:145` | `int net_connect(const char *host, unsigned short port);` |
| `net_counters` | function | `headers/net.h:113` | `void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);` |
| `net_fd_cookie` | function | `headers/net.h:180` | `unsigned long long net_fd_cookie(long fd);` |
| `net_fd_revents` | function | `headers/net.h:178` | `int net_fd_revents(long fd);` |
| `net_get_addrs` | function | `headers/net.h:140` | `void net_get_addrs(unsigned char mac_out[NET_ETH_ALEN], unsigned char ip_out[4]);` |
| `net_init` | function | `headers/net.h:111` | `void net_init(void);` |
| `net_open` | function | `headers/net.h:144` | `int net_open(void);` |
| `net_recv` | function | `headers/net.h:147` | `int net_recv(int fd, char *buf, int len);` |
| `net_recv_timeout` | function | `headers/net.h:149` | `int net_recv_timeout(int fd, char *buf, int len, unsigned long timeout_ms);` |
| `net_register_symbols` | function | `headers/net.h:135` | `void net_register_symbols(void);` |
| `net_rx_dropped` | variable | `headers/net.h:192` | `extern unsigned int net_rx_dropped;` |
| `net_rx_handle_frame` | function | `headers/net.h:188` | `void net_rx_handle_frame(const unsigned char *frame, unsigned len);` |
| `net_send` | function | `headers/net.h:146` | `int net_send(int fd, const char *buf, int len);` |
| `net_sock_seq` | function | `headers/net.h:161` | `int net_sock_seq(int fd, unsigned *seq_out, unsigned *ack_out);` |
| `net_sock_state` | function | `headers/net.h:160` | `int net_sock_state(int fd);` |
| `net_sys_accept` | function | `headers/net.h:171` | `long net_sys_accept(long fd, long sockaddr, long addrlen);` |
| `net_sys_accept4` | function | `headers/net.h:172` | `long net_sys_accept4(long fd, long sockaddr, long addrlen, long flags);` |
| `net_sys_bind` | function | `headers/net.h:169` | `long net_sys_bind(long fd, long sockaddr, long addrlen);` |
| `net_sys_close` | function | `headers/net.h:176` | `long net_sys_close(long fd);` |
| `net_sys_connect` | function | `headers/net.h:168` | `long net_sys_connect(long fd, long sockaddr, long addrlen);` |
| `net_sys_dns` | function | `headers/net.h:181` | `long net_sys_dns(long host);` |
| `net_sys_fcntl` | function | `headers/net.h:123` | `long net_sys_fcntl(long fd, long cmd, long arg);` |
| `net_sys_getpeername` | function | `headers/net.h:119` | `long net_sys_getpeername(long fd, long addr, long lenp);` |
| `net_sys_getsockname` | function | `headers/net.h:118` | `long net_sys_getsockname(long fd, long addr, long lenp);` |
| `net_sys_getsockopt` | function | `headers/net.h:117` | `long net_sys_getsockopt(long fd, long level, long name, long val, long lenp);` |
| `net_sys_ioctl` | function | `headers/net.h:124` | `long net_sys_ioctl(long fd, long req, long arg);` |
| `net_sys_is_socket` | function | `headers/net.h:115` | `int net_sys_is_socket(long fd);` |
| `net_sys_is_unix` | function | `headers/net.h:128` | `int net_sys_is_unix(long fd);` |
| `net_sys_listen` | function | `headers/net.h:170` | `long net_sys_listen(long fd, long backlog);` |
| `net_sys_poll` | function | `headers/net.h:177` | `long net_sys_poll(long fds, long nfds, long timeout_ms);` |
| `net_sys_recvfrom` | function | `headers/net.h:174` | `long net_sys_recvfrom(long fd, long buf, long len, long flags, long from, long fromlen);` |
| `net_sys_recvmsg` | function | `headers/net.h:121` | `long net_sys_recvmsg(long fd, long msg, long flags);` |
| `net_sys_sendmmsg` | function | `headers/net.h:122` | `long net_sys_sendmmsg(long fd, long vec, long vlen, long flags);` |
| `net_sys_sendmsg` | function | `headers/net.h:120` | `long net_sys_sendmsg(long fd, long msg, long flags);` |
| `net_sys_sendto` | function | `headers/net.h:173` | `long net_sys_sendto(long fd, long buf, long len, long flags, long to, long tolen);` |
| `net_sys_setsockopt` | function | `headers/net.h:116` | `long net_sys_setsockopt(long fd, long level, long name, long val, long len);` |
| `net_sys_shutdown` | function | `headers/net.h:175` | `long net_sys_shutdown(long fd, long how);` |
| `net_sys_socket` | function | `headers/net.h:167` | `long net_sys_socket(long a1, long a2, long a3);` |
| `net_sys_unix_fcntl` | function | `headers/net.h:133` | `long net_sys_unix_fcntl(long fd, long cmd, long arg);` |
| `net_sys_unix_ioctl` | function | `headers/net.h:134` | `long net_sys_unix_ioctl(long fd, long req, long arg);` |
| `net_sys_unix_recv` | function | `headers/net.h:130` | `long net_sys_unix_recv(long fd, long buf, long len, long flags);` |
| `net_sys_unix_revents` | function | `headers/net.h:132` | `int net_sys_unix_revents(long fd);` |
| `net_sys_unix_send` | function | `headers/net.h:131` | `long net_sys_unix_send(long fd, long buf, long len, long flags);` |
| `net_sys_unix_socketpair` | function | `headers/net.h:129` | `long net_sys_unix_socketpair(long family, long type, long protocol, long sv);` |
| `net_test_inject_tcp` | function | `headers/net.h:162` | `int net_test_inject_tcp(const unsigned char peer[4], unsigned short pport, unsigned short lport, unsigned char...` |
| `net_time_ms` | function | `headers/net.h:184` | `unsigned long net_time_ms(void);` |
| `stack` | function | `headers/net.h:191` | `* the stack (dropped fragments);` |
| `tls_free_fd` | function | `headers/net.h:199` | `void tls_free_fd(int fd);` |
| `NET_CONFIG_H` | macro | `headers/net/net_config.h:8` | `#define NET_CONFIG_H` |
| `connected` | function | `headers/net/net_config.h:36` | `* cable is connected (yes when the card cannot tell);` |
| `net_checksum` | function | `headers/net/net_config.h:43` | `unsigned short net_checksum(const void *data, unsigned len);` |
| `net_config` | variable | `headers/net/net_config.h:18` | `extern net_config_t net_config;` |
| `net_config_dns` | function | `headers/net/net_config.h:32` | `const unsigned char *net_config_dns(void);` |
| `net_config_prefer_dns` | function | `headers/net/net_config.h:30` | `void net_config_prefer_dns(const unsigned char ip[4]);` |
| `net_config_renew` | function | `headers/net/net_config.h:25` | `int net_config_renew(void);` |
| `net_config_rx` | function | `headers/net/net_config.h:28` | `void net_config_rx(const unsigned char *data, unsigned len);` |
| `net_config_t` | struct | `headers/net/net_config.h:10` | `` |
| `net_config_update` | function | `headers/net/net_config.h:23` | `void net_config_update(int boot);` |
| `net_config_waiting` | function | `headers/net/net_config.h:27` | `int net_config_waiting(void);` |
| `net_link_forget` | function | `headers/net/net_config.h:41` | `void net_link_forget(void);` |
| `net_link_mac` | function | `headers/net/net_config.h:37` | `const unsigned char *net_link_mac(void);` |
| `net_link_poll` | function | `headers/net/net_config.h:39` | `void net_link_poll(void);` |
| `net_link_send` | function | `headers/net/net_config.h:38` | `int net_link_send(const unsigned char *frame, unsigned len);` |
| `net_link_up` | function | `headers/net/net_config.h:40` | `int net_link_up(void);` |
| `RTL8139_H` | macro | `headers/net/rtl8139.h:2` | `#define RTL8139_H` |
| `net_rx_handle_frame` | function | `headers/net/rtl8139.h:28` | `* net_rx_handle_frame (the protocol demux in net.c). */ void rtl_poll(void);` |
| `rtl_counters` | function | `headers/net/rtl8139.h:38` | `void rtl_counters(unsigned int *tx_frames, unsigned int *rx_frames);` |
| `rtl_get_mac` | function | `headers/net/rtl8139.h:32` | `void rtl_get_mac(unsigned char out[NET_ETH_ALEN]);` |
| `rtl_init` | function | `headers/net/rtl8139.h:21` | `void rtl_init(void);` |
| `rtl_iobase` | function | `headers/net/rtl8139.h:35` | `unsigned short rtl_iobase(void);` |
| `rtl_present` | function | `headers/net/rtl8139.h:18` | `int rtl_present(void);` |
| `rtl_send` | function | `headers/net/rtl8139.h:25` | `int rtl_send(const unsigned char *frame, unsigned len);` |
| `PANIC_BT_MAX` | macro | `headers/panic.h:17` | `#define PANIC_BT_MAX` |
| `PANIC_H` | macro | `headers/panic.h:15` | `#define PANIC_H` |
| `PANIC_HEX_MAX_DIGITS` | macro | `headers/panic.h:20` | `#define PANIC_HEX_MAX_DIGITS` |
| `panic_backtrace` | function | `headers/panic.h:51` | `static inline int panic_backtrace(unsigned long rbp, panic_valid_fn valid,         unsigned long ...` |
| `panic_hex_str` | function | `headers/panic.h:28` | `static inline int panic_hex_str(char *buf, int cap, unsigned long v, int digits)` |
| `PCACHE_H` | macro | `headers/pcache.h:17` | `#define PCACHE_H` |
| `PCACHE_PAGE` | macro | `headers/pcache.h:23` | `#define PCACHE_PAGE` |
| `PCACHE_PAGES` | macro | `headers/pcache.h:20` | `#define PCACHE_PAGES` |
| `match` | function | `headers/pcache.h:75` | `* a phys match (owned, ref dropped unless already zero), 0 * otherwise. */ int pcache_put_if(int ino, unsigned...` |
| `pcache_data` | function | `headers/pcache.h:93` | `unsigned char *pcache_data(int slot);` |
| `pcache_get` | function | `headers/pcache.h:42` | `int pcache_get(int ino, unsigned index, int *is_new);` |
| `pcache_init` | function | `headers/pcache.h:28` | `void pcache_init(void);` |
| `pcache_invalidate_ino` | function | `headers/pcache.h:102` | `void pcache_invalidate_ino(int ino);` |
| `pcache_lookup` | function | `headers/pcache.h:32` | `int pcache_lookup(int ino, unsigned index);` |
| `pcache_mark_dirty` | function | `headers/pcache.h:98` | `void pcache_mark_dirty(int slot);` |
| `pcache_owns_phys` | function | `headers/pcache.h:88` | `int pcache_owns_phys(unsigned long phys);` |
| `pcache_publish` | function | `headers/pcache.h:51` | `int pcache_publish(int ino, unsigned index, const unsigned char *data);` |
| `pcache_put` | function | `headers/pcache.h:55` | `void pcache_put(int slot);` |
| `pcache_ref` | function | `headers/pcache.h:61` | `int pcache_ref(int ino, unsigned index);` |
| `pcache_ref_if` | function | `headers/pcache.h:83` | `int pcache_ref_if(int ino, unsigned index, unsigned long phys);` |
| `pcache_stats` | function | `headers/pcache.h:106` | `void pcache_stats(unsigned long *pages_out, unsigned long *hits_out, unsigned long *miss_out, unsigned long...` |
| `pcache_unmap` | function | `headers/pcache.h:69` | `void pcache_unmap(int ino, unsigned index);` |
| `PCM2_DMA_BYTES` | macro | `headers/pcm2.h:55` | `#define PCM2_DMA_BYTES` |
| `PCM2_ERR_BUSY` | macro | `headers/pcm2.h:60` | `#define PCM2_ERR_BUSY` |
| `PCM2_ERR_INVAL` | macro | `headers/pcm2.h:65` | `#define PCM2_ERR_INVAL` |
| `PCM2_ERR_NODEV` | macro | `headers/pcm2.h:61` | `#define PCM2_ERR_NODEV` |
| `PCM2_ERR_NOMEM` | macro | `headers/pcm2.h:62` | `#define PCM2_ERR_NOMEM` |
| `PCM2_ERR_PERM` | macro | `headers/pcm2.h:63` | `#define PCM2_ERR_PERM` |
| `PCM2_ERR_PIPE` | macro | `headers/pcm2.h:64` | `#define PCM2_ERR_PIPE` |
| `PCM2_FLAG_NONBLOCK` | macro | `headers/pcm2.h:58` | `#define PCM2_FLAG_NONBLOCK` |
| `PCM2_FRAG` | macro | `headers/pcm2.h:53` | `#define PCM2_FRAG` |
| `PCM2_FRAGS` | macro | `headers/pcm2.h:54` | `#define PCM2_FRAGS` |
| `PCM2_H` | macro | `headers/pcm2.h:2` | `#define PCM2_H` |
| `PCM2_RATE` | macro | `headers/pcm2.h:52` | `#define PCM2_RATE` |
| `PCM2_RING` | macro | `headers/pcm2.h:56` | `#define PCM2_RING` |
| `pcm2_active` | function | `headers/pcm2.h:77` | `int pcm2_active(void);` |
| `pcm2_close` | function | `headers/pcm2.h:80` | `void pcm2_close(int owner);` |
| `pcm2_counters` | function | `headers/pcm2.h:83` | `void pcm2_counters(pcm2_counters_t *out);` |
| `pcm2_counters_t` | struct | `headers/pcm2.h:67` | `` |
| `pcm2_irq` | function | `headers/pcm2.h:81` | `void pcm2_irq(void);` |
| `pcm2_open` | function | `headers/pcm2.h:78` | `int pcm2_open(unsigned flags, int owner);` |
| `pcm2_poll` | function | `headers/pcm2.h:82` | `void pcm2_poll(void);` |
| `pcm2_write` | function | `headers/pcm2.h:79` | `int pcm2_write(const unsigned char *user, unsigned len, int owner);` |
| `PCM_RING_H` | macro | `headers/pcm_ring.h:2` | `#define PCM_RING_H` |
| `pcm_ring_free` | function | `headers/pcm_ring.h:51` | `static inline unsigned pcm_ring_free(const pcm_ring_t *r)` |
| `pcm_ring_init` | function | `headers/pcm_ring.h:36` | `static inline void pcm_ring_init(pcm_ring_t *r, unsigned char *buf,                              ...` |
| `pcm_ring_read` | function | `headers/pcm_ring.h:76` | `static inline unsigned pcm_ring_read(pcm_ring_t *r, unsigned char *dst,                          ...` |
| `pcm_ring_t` | struct | `headers/pcm_ring.h:26` | `` |
| `pcm_ring_used` | function | `headers/pcm_ring.h:47` | `static inline unsigned pcm_ring_used(const pcm_ring_t *r)` |
| `pcm_ring_write` | function | `headers/pcm_ring.h:55` | `static inline unsigned pcm_ring_write(pcm_ring_t *r, const unsigned char *src,                   ...` |
| `PCSPK_H` | macro | `headers/pcspk.h:2` | `#define PCSPK_H` |
| `PCSPK_VOL_DEFAULT` | macro | `headers/pcspk.h:6` | `#define PCSPK_VOL_DEFAULT` |
| `PCSPK_VOL_MAX` | macro | `headers/pcspk.h:5` | `#define PCSPK_VOL_MAX` |
| `PCSPK_VOL_MIN` | macro | `headers/pcspk.h:4` | `#define PCSPK_VOL_MIN` |
| `pcspk_get_volume` | function | `headers/pcspk.h:12` | `unsigned pcspk_get_volume(void);` |
| `pcspk_init` | function | `headers/pcspk.h:8` | `void pcspk_init(void);` |

Next: [SYMBOLS_p10.md](SYMBOLS_p10.md)

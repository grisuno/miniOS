# API (page 7 of 25)
Previous: [API_p6.md](API_p6.md)

## headers/startmenu_model.h
Imported by: `kernel/startmenu.c`, `tests/test_startmenu.c`
- `sm_field` (function) `headers/startmenu_model.h:52` `static inline const char *sm_field(const char *s, char *dst, int cap, int last)` -- Docstring: Copy one |-separated field with surrounding blanks dropped.
- `sm_parse` (function) `headers/startmenu_model.h:69` `static inline int sm_parse(const char *line, sm_entry_t *e)` -- Docstring: Parse "group|name|icon|command".
- `sm_lower` (function) `headers/startmenu_model.h:79` `static inline char sm_lower(char c)` -- Docstring: Parse "group|name|icon|command".
- `sm_contains` (function) `headers/startmenu_model.h:84` `static inline int sm_contains(const char *hay, const char *needle)` -- const char *s = line; if (!line || !e || *line == '#') return 0; if (!(s = sm_field(s, e->group, SM_GROUP_LEN, 0)))...
- `sm_filter` (function) `headers/startmenu_model.h:96` `static inline int sm_filter(const sm_entry_t *all, int n, const char *query, unsigned char *out)` -- Docstring: Entries matching a query by name, group or command, in * catalogue order.
- `sm_layout` (function) `headers/startmenu_model.h:107` `static inline int sm_layout(int w, int h, int bar, sm_layout_t *l)` -- Docstring: Place the menu above a taskbar of height bar on a w x h * display, with as many rows as fit.
- `sm_rows_y` (function) `headers/startmenu_model.h:121` `static inline int sm_rows_y(const sm_layout_t *l)` -- static inline int sm_layout(int w, int h, int bar, sm_layout_t *l) { int room = h - bar - 2 * SM_MARGIN - 2 * SM_PAD...
- `sm_hit` (function) `headers/startmenu_model.h:127` `static inline int sm_hit(const sm_layout_t *l, int px, int py, int *idx)` -- Docstring: Classify a point; idx receives the visible row or the footer * button.
- `sm_clamp` (function) `headers/startmenu_model.h:143` `static inline void sm_clamp(int count, int rows, int *sel, int *top)` -- int fy = ry + l->rows * SM_ROW_H; if (px < l->x || py < l->y || px >= l->x + l->w || py >= l->y + l->h) return...

## headers/sync.h
Depends on: `headers/sched.h`, `headers/spinlock.h`
Imported by: `drivers/sb16.c`, `headers/futex.h`, `kernel/futex.c`, `kernel/sched.c`, `kernel/sync.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `tests/test_sync.c`
- `wq_init` (function) `headers/sync.h:50` `void wq_init(wait_queue_t *q);`
- `sleep_on` (function) `headers/sync.h:51` `void sleep_on(wait_queue_t *q);`
- `wake_up` (function) `headers/sync.h:52` `int wake_up(wait_queue_t *q);`
- `wake_up_all` (function) `headers/sync.h:53` `int wake_up_all(wait_queue_t *q);`
- `inheritance` (function) `headers/sync.h:56` `* Priority inheritance (thesis correction 3): a low-priority holder that * blocks a high-priority waiter is boosted...`
- `mutex_init` (function) `headers/sync.h:72` `void mutex_init(mutex_t *m);`
- `mutex_lock` (function) `headers/sync.h:73` `void mutex_lock(mutex_t *m);`
- `mutex_unlock` (function) `headers/sync.h:74` `void mutex_unlock(mutex_t *m);`
- `mutex_trylock` (function) `headers/sync.h:75` `int mutex_trylock(mutex_t *m);`
- `mutex_note_waiter` (function) `headers/sync.h:76` `void mutex_note_waiter(mutex_t *m, int waiter);`
- `pi_set_base` (function) `headers/sync.h:77` `void pi_set_base(int pid, int prio);`
- `pi_get_eff` (function) `headers/sync.h:78` `int pi_get_eff(int pid);`
- `sem_init` (function) `headers/sync.h:89` `void sem_init(sem_t *s, int value);`
- `sem_wait` (function) `headers/sync.h:90` `void sem_wait(sem_t *s);`
- `sem_post` (function) `headers/sync.h:91` `void sem_post(sem_t *s);`
- `cond_init` (function) `headers/sync.h:103` `void cond_init(cond_t *c);`
- `cond_wait` (function) `headers/sync.h:104` `void cond_wait(cond_t *c, mutex_t *m);`
- `cond_signal` (function) `headers/sync.h:105` `void cond_signal(cond_t *c);`
- `cond_broadcast` (function) `headers/sync.h:106` `void cond_broadcast(cond_t *c);`
- `rwlock_init` (function) `headers/sync.h:124` `void rwlock_init(rwlock_t *rw);`
- `rwlock_read_lock` (function) `headers/sync.h:125` `void rwlock_read_lock(rwlock_t *rw);`
- `rwlock_read_unlock` (function) `headers/sync.h:126` `void rwlock_read_unlock(rwlock_t *rw);`
- `rwlock_write_lock` (function) `headers/sync.h:127` `void rwlock_write_lock(rwlock_t *rw);`
- `rwlock_write_unlock` (function) `headers/sync.h:128` `void rwlock_write_unlock(rwlock_t *rw);`
- `now` (function) `headers/sync.h:130` `* available right now (a reader never takes it while a writer waits). */ int rwlock_read_trylock(rwlock_t *rw);`
- `rwlock_write_trylock` (function) `headers/sync.h:132` `int rwlock_write_trylock(rwlock_t *rw);`

## headers/syscalls_desktop.h
Imported by: `arch/arm64/linux_sys.c`, `kernel/select.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`
- `sys_minios_time` (function) `headers/syscalls_desktop.h:7` `long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_kbd` (function) `headers/syscalls_desktop.h:8` `long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_palette` (function) `headers/syscalls_desktop.h:9` `long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_kbd_raw` (function) `headers/syscalls_desktop.h:10` `long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_vga_mode` (function) `headers/syscalls_desktop.h:11` `long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_doom_frame` (function) `headers/syscalls_desktop.h:12` `long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_gfx_zoom` (function) `headers/syscalls_desktop.h:13` `long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_fb_info` (function) `headers/syscalls_desktop.h:14` `long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_minfo` (function) `headers/syscalls_desktop.h:15` `long sys_minios_minfo(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_mouse` (function) `headers/syscalls_desktop.h:16` `long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_nk_frame` (function) `headers/syscalls_desktop.h:17` `long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_gfx_title` (function) `headers/syscalls_desktop.h:18` `long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_gfx_present` (function) `headers/syscalls_desktop.h:19` `long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_dir_list` (function) `headers/syscalls_desktop.h:20` `long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_clip_set` (function) `headers/syscalls_desktop.h:21` `long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_clip_get` (function) `headers/syscalls_desktop.h:22` `long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_setting` (function) `headers/syscalls_desktop.h:23` `long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_dns` (function) `headers/syscalls_desktop.h:24` `long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_rtc` (function) `headers/syscalls_desktop.h:25` `long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_pcspk_vol` (function) `headers/syscalls_desktop.h:26` `long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_getc_raw` (function) `headers/syscalls_desktop.h:27` `long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6);`
- `select_common` (function) `headers/syscalls_desktop.h:31` `long select_common(long nfds, long rp, long wp, long ep, long tp, int pselect);` -- Docstring: Linux select (pselect 0, timeval written back) and pselect6 * (pselect 1); in kernel/select.c.

## headers/syscalls_proc.h
Imported by: `kernel/proc_sec.c`, `kernel/syscalls.c`, `kernel/syscalls_proc.c`
- `dispatcher` (function) `headers/syscalls_proc.h:5` `* dispatcher (kernel/syscalls.c). These handlers touch only scheduler * state (current_pid, procs[], do_* /...`
- `sys_minios_nice` (function) `headers/syscalls_proc.h:12` `long sys_minios_nice(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_minios_clone` (function) `headers/syscalls_proc.h:13` `long sys_minios_clone(long flags, long newsp, long a3, long a4, long a5, long a6);`
- `sys_minios_thread_spawn` (function) `headers/syscalls_proc.h:14` `long sys_minios_thread_spawn(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_yield` (function) `headers/syscalls_proc.h:15` `long sys_linux_yield(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_getpid` (function) `headers/syscalls_proc.h:16` `long sys_linux_getpid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_gettid` (function) `headers/syscalls_proc.h:17` `long sys_linux_gettid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_fork` (function) `headers/syscalls_proc.h:18` `long sys_linux_fork(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_clone` (function) `headers/syscalls_proc.h:19` `long sys_linux_clone(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_vfork` (function) `headers/syscalls_proc.h:20` `long sys_linux_vfork(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_execve` (function) `headers/syscalls_proc.h:21` `long sys_linux_execve(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_exit` (function) `headers/syscalls_proc.h:22` `long sys_linux_exit(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_wait4` (function) `headers/syscalls_proc.h:23` `long sys_linux_wait4(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_kill` (function) `headers/syscalls_proc.h:24` `long sys_linux_kill(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_setpgid` (function) `headers/syscalls_proc.h:25` `long sys_linux_setpgid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_getpgrp` (function) `headers/syscalls_proc.h:26` `long sys_linux_getpgrp(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_getpgid` (function) `headers/syscalls_proc.h:27` `long sys_linux_getpgid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_setsid` (function) `headers/syscalls_proc.h:28` `long sys_linux_setsid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_getsid` (function) `headers/syscalls_proc.h:29` `long sys_linux_getsid(long a1, long a2, long a3, long a4, long a5, long a6);`
- `linux_signal_fatal` (function) `headers/syscalls_proc.h:36` `int linux_signal_fatal(long sig);` -- Linux signal numbers 1..LINUX_SIGNAL_MAX; a fatal one ends its target. * The foreground shell reports a signal death...
- `do_proc_exit` (function) `headers/syscalls_proc.h:39` `long do_proc_exit(long code);` -- Linux signal numbers 1..LINUX_SIGNAL_MAX; a fatal one ends its target. * The foreground shell reports a signal death...

## headers/tick.h
Imported by: `kernel/sched.c`, `kernel/tick.c`, `tests/test_tick.c`
- `tick_reset` (function) `headers/tick.h:47` `void tick_reset(void);` -- needs; the bound exists so the tables stay fixed-size. #define TICK_MAX_USB_LISTENERS 2 /** Docstring: Default bus...
- `tick_register_audio` (function) `headers/tick.h:54` `int tick_register_audio(tick_fn_t fn, void *ctx);` -- Docstring: Register an unconditional BSP audio effect.
- `tick_register_desktop` (function) `headers/tick.h:61` `int tick_register_desktop(tick_fn_t fn, void *ctx);` -- Docstring: Register a gated desktop effect.
- `tick_register_usb` (function) `headers/tick.h:69` `int tick_register_usb(tick_fn_t fn, void *ctx);` -- Docstring: Register a polled USB controller effect.
- `tick_run_usb` (function) `headers/tick.h:72` `void tick_run_usb(void);` -- Docstring: Register a polled USB controller effect.
- `tick_run_audio` (function) `headers/tick.h:75` `void tick_run_audio(void);` -- Docstring: Register a polled USB controller effect.
- `tick_run_desktop` (function) `headers/tick.h:78` `void tick_run_desktop(void);` -- The xHCI event ring is polled by decision rather than interrupt-driven, so this listener is the polling trigger.
- `tick_audio_count` (function) `headers/tick.h:81` `int tick_audio_count(void);` -- handler is null or the USB table is full.
- `tick_desktop_count` (function) `headers/tick.h:84` `int tick_desktop_count(void);` -- /** Docstring: Run USB listeners in registration order. void tick_run_usb(void); /** Docstring: Run audio listeners...
- `tick_desktop_due` (function) `headers/tick.h:92` `int tick_desktop_due(unsigned long long ticks, unsigned interval);` -- Docstring: Pure desktop gating predicate.

## headers/tlb.h
Imported by: `kernel/mm/cow.c`, `kernel/mm/paging.c`, `kernel/mm/tlb.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `space` (function) `headers/tlb.h:4` `* while that CPU keeps running the same address space (CLONE_VM threads on * an AP). Callers clear the PTEs, flush...`
- `tlb_shootdown_count` (function) `headers/tlb.h:22` `unsigned long tlb_shootdown_count(void);` -- Shootdowns broadcast and acknowledgement waits that ran out of budget * (reported by the smp builtin).
- `tlb_shootdown_timeouts` (function) `headers/tlb.h:23` `unsigned long tlb_shootdown_timeouts(void);`
- `tlb_nmi_entry` (function) `headers/tlb.h:26` `void tlb_nmi_entry(void);` -- Shootdowns broadcast and acknowledgement waits that ran out of budget * (reported by the smp builtin). unsigned long...

## headers/tls.h
Imported by: `net/net.c`, `net/tls.c`, `net/tls_crypto.c`, `net/tls_x509.c`, `progs/tls_u/tls_u_main.c`, `tls_test.c`
- `sha256_init` (function) `headers/tls.h:168` `void sha256_init(struct sha256_ctx *c);`
- `sha256_update` (function) `headers/tls.h:169` `void sha256_update(struct sha256_ctx *c, const unsigned char *data, unsigned len);`
- `sha256_final` (function) `headers/tls.h:170` `void sha256_final(struct sha256_ctx *c, unsigned char out[32]);`
- `sha256` (function) `headers/tls.h:171` `void sha256(const unsigned char *data, unsigned len, unsigned char out[32]);`
- `sha384` (function) `headers/tls.h:172` `void sha384(const unsigned char *data, unsigned len, unsigned char out[48]);`
- `hmac_sha256` (function) `headers/tls.h:174` `void hmac_sha256(const unsigned char *key, unsigned klen, const unsigned char *data, unsigned dlen, unsigned char...`
- `tls_prf` (function) `headers/tls.h:179` `void tls_prf(const unsigned char *secret, unsigned secret_len, const char *label, const unsigned char *seed...`
- `aes128_encrypt_block` (function) `headers/tls.h:184` `void aes128_encrypt_block(const unsigned char key[16], const unsigned char in[16], unsigned char out[16]);` -- void sha256_final(struct sha256_ctx *c, unsigned char out[32]); void sha256(const unsigned char *data, unsigned len...
- `aes128_gcm_seal` (function) `headers/tls.h:189` `int aes128_gcm_seal(const unsigned char key[16], const unsigned char salt[4], unsigned long long seq, const unsigned...` -- GCM.
- `aes128_gcm_open` (function) `headers/tls.h:197` `int aes128_gcm_open(const unsigned char key[16], const unsigned char salt[4], unsigned long long seq, const unsigned...` -- GCM.
- `aes128_gcm_seal_core` (function) `headers/tls.h:208` `int aes128_gcm_seal_core(const unsigned char key[16], const unsigned char nonce[12], const unsigned char *aad...` -- Core GCM with an arbitrary 12-byte nonce (the TLS API above is the 4-byte salt + 8-byte sequence special case).
- `aes128_gcm_open_core` (function) `headers/tls.h:213` `int aes128_gcm_open_core(const unsigned char key[16], const unsigned char nonce[12], const unsigned char *aad...`
- `p256_scalar_mult` (function) `headers/tls.h:222` `int p256_scalar_mult(const unsigned char scalar[32], const unsigned char qx[32], const unsigned char qy[32]...` -- secp256r1 / secp384r1: shared Jacobian point arithmetic over NIST * primes. curve: 0 = P-256, 1 = P-384.
- `p384_scalar_mult` (function) `headers/tls.h:225` `int p384_scalar_mult(const unsigned char scalar[48], const unsigned char qx[48], const unsigned char qy[48]...`
- `p256_ecdh` (function) `headers/tls.h:231` `int p256_ecdh(const unsigned char priv[32], const unsigned char peer_x[32], const unsigned char peer_y[32], unsigned...` -- ECDH shared secret: Z = priv * peer_pub (P-256).
- `p256_point_valid` (function) `headers/tls.h:236` `int p256_point_valid(const unsigned char x[32], const unsigned char y[32]);` -- ECDH shared secret: Z = priv * peer_pub (P-256).
- `p256_pub` (function) `headers/tls.h:237` `int p256_pub(const unsigned char priv[32], unsigned char x[32], unsigned char y[32]);`
- `p256_scalar_valid` (function) `headers/tls.h:239` `int p256_scalar_valid(const unsigned char scalar[32]);`
- `ecdsa_verify` (function) `headers/tls.h:243` `int ecdsa_verify(int curve, const unsigned char pub_x[], const unsigned char pub_y[], const unsigned char digest[]...` -- ECDSA verify over a SHA-256 or SHA-384 digest. curve: 0 = P-256, * 1 = P-384.
- `rsa_pkcs1_verify_sha256` (function) `headers/tls.h:249` `int rsa_pkcs1_verify_sha256(const unsigned char *n, unsigned n_len, const unsigned char *e, unsigned e_len, const...` -- RSA PKCS#1 v1.5 signature verify with SHA-256. modulus up to 4096 bits. * digest is the SHA-256 of the signed data.
- `rsa_pkcs1_verify_sha384` (function) `headers/tls.h:253` `int rsa_pkcs1_verify_sha384(const unsigned char *n, unsigned n_len, const unsigned char *e, unsigned e_len, const...`
- `tls_x509_parse_pubkey` (function) `headers/tls.h:261` `int tls_x509_parse_pubkey(const unsigned char *der, unsigned len, struct tls_pubkey *pk);` -- RSA PKCS#1 v1.5 signature verify with SHA-256. modulus up to 4096 bits. * digest is the SHA-256 of the signed data.
- `now` (function) `headers/tls.h:267` `* window against now (days since epoch). Returns 0 on success. */ int tls_x509_verify_chain(const unsigned char...`
- `tls_handshake` (function) `headers/tls.h:277` `int tls_handshake(int fd, const char *host);` -- Blocking TLS 1.2 handshake over an open TCP socket (net fd index). host is the SNI + certificate hostname.
- `tls_send` (function) `headers/tls.h:280` `int tls_send(int fd, const char *buf, int len);` -- Blocking TLS 1.2 handshake over an open TCP socket (net fd index). host is the SNI + certificate hostname.
- `tls_recv` (function) `headers/tls.h:284` `int tls_recv(int fd, char *buf, int len);` -- Receive decrypted application bytes.
- `tls_free_fd` (function) `headers/tls.h:293` `static inline void tls_free_fd(int fd)` -- Kernel built without the TLS engine (net/tls*.c unlinked): no session can ever exist, so the net.c close path needs...
- `tls_sys_handshake` (function) `headers/tls.h:297` `long tls_sys_handshake(long fd, long host);` -- Kernel built without the TLS engine (net/tls*.c unlinked): no session can ever exist, so the net.c close path needs...
- `tls_sys_send` (function) `headers/tls.h:298` `long tls_sys_send(long fd, long buf, long len);`
- `tls_sys_recv` (function) `headers/tls.h:299` `long tls_sys_recv(long fd, long buf, long len);`

## headers/tls_port.h
Depends on: `arch/arm64/libc/stdio.h`, `arch/arm64/libc/stdlib.h`, `arch/arm64/libc/string.h`, `arch/arm64/libc/time.h`, `headers/kernel.h`, `headers/net.h`
Imported by: `net/tls.c`, `net/tls_crypto.c`, `net/tls_x509.c`, `progs/tls_u/tls_u_main.c`, `tls_test.c`
- `these` (function) `headers/tls_port.h:29` `* of these (tls_test.c). */ extern int tls_test_send(int fd, const char *buf, int len);`
- `tls_test_recv` (function) `headers/tls_port.h:31` `extern int tls_test_recv(int fd, char *buf, int len);`
- `tls_test_recv_timeout` (function) `headers/tls_port.h:32` `extern int tls_test_recv_timeout(int fd, char *buf, int len, unsigned long ms);`
- `tls_test_close` (function) `headers/tls_port.h:33` `extern void tls_test_close(int fd);`
- `tls_now_days` (function) `headers/tls_port.h:40` `static inline long tls_now_days(void)`
- `tls_random` (function) `headers/tls_port.h:44` `static inline void tls_random(unsigned char *out, unsigned len)`
- `sockets` (function) `headers/tls_port.h:62` `* sockets (glibc maps socket/connect/send/recv/poll onto the MiniOS * Linux ABI numbers the kernel implements);`
- `gettimeofday` (function) `headers/tls_port.h:64` `* gettimeofday(96) and entropy from /dev/urandom with a time/pid * fallback. Session slots are indexed by raw OS fd...`
- `tls_u_recv` (function) `headers/tls_port.h:82` `int tls_u_recv(int fd, char *buf, int len);`
- `tls_u_recv_timeout` (function) `headers/tls_port.h:83` `int tls_u_recv_timeout(int fd, char *buf, int len, unsigned long ms);`
- `tls_u_close` (function) `headers/tls_port.h:84` `void tls_u_close(int fd);`
- `syscall` (function) `headers/tls_port.h:95` `* the MiniOS DNS syscall (200, invoked sig-0-safe). 0 on success. */ int tls_u_resolve(const char *host, unsigned...`

## headers/tty.h
Imported by: `arch/arm64/linux_sys.c`, `arch/arm64/main.c`, `arch/arm64/task.c`, `arch/arm64/user.c`, `kernel.c`, `kernel/console_in.c`, `kernel/pty.c`, `kernel/shell.c`, `kernel/syscalls.c`, `kernel/tty.c`, `tests/test_tty.c`
- `programs` (function) `headers/tty.h:6` `* programs (glibc, libc-less ones with raw syscalls) share one ABI: * [0..3] c_iflag [4..7] c_oflag [8..11] c_cflag...`
- `tty_init` (function) `headers/tty.h:66` `void tty_init(tty_t *t, void (*putc)(int));`
- `tty_reset_input` (function) `headers/tty.h:67` `void tty_reset_input(tty_t *t);`
- `tty_feed` (function) `headers/tty.h:68` `void tty_feed(tty_t *t, int c);`
- `tty_ready` (function) `headers/tty.h:69` `unsigned tty_ready(const tty_t *t);`
- `tty_take` (function) `headers/tty.h:70` `unsigned tty_take(tty_t *t, char *buf, unsigned n);`
- `tty_eof` (function) `headers/tty.h:71` `int tty_eof(tty_t *t);`
- `tty_get_attrs` (function) `headers/tty.h:72` `int tty_get_attrs(const tty_t *t, unsigned char *out);`
- `tty_set_attrs` (function) `headers/tty.h:73` `int tty_set_attrs(tty_t *t, const unsigned char *in);`

## headers/ui_font.h
Imported by: `kernel/startmenu.c`, `kernel/ui_font.c`, `kernel/vga_fb.c`, `progs/nuklear/nuklear_minios.c`, `tests/test_startmenu.c`
- `ui_font_u16` (function) `headers/ui_font.h:33` `static inline unsigned ui_font_u16(const unsigned char *p)` -- #define UI_FONT_MAX_CELL   32u #define UI_FONT_ASCII_FIRST 0x20u #define UI_FONT_LATIN_FIRST 0xA0u /** Docstring: A...
- `ui_font_u32` (function) `headers/ui_font.h:36` `static inline unsigned ui_font_u32(const unsigned char *p)`
- `ui_font_parse` (function) `headers/ui_font.h:42` `static inline int ui_font_parse(const unsigned char *blob, unsigned long len, ui_font_t *f)` -- Docstring: Validate a whole font file: magic, bounds of the glyph table * and of every glyph's rows.
- `ui_font_glyph` (function) `headers/ui_font.h:67` `static inline const unsigned char *ui_font_glyph(const ui_font_t *f, unsigned long cp, unsigned *...` -- Docstring: Coverage rows and advance of a code point; an unknown one * answers the question mark.
- `ui_font_is_cell` (function) `headers/ui_font.h:85` `static inline int ui_font_is_cell(const ui_font_t *f, unsigned w, unsigned h)` -- Docstring: 1 when every glyph fills a w by h cell, 1 only then: terminal * cells are painted without asking each...
- `term_font_glyph` (function) `headers/ui_font.h:95` `const unsigned char *term_font_glyph(unsigned long cp);` -- Docstring: Coverage of a code point in the terminal font, TERM_FONT_W by * TERM_FONT_H bytes; 0 when the font lacks...
- `ui_text_height` (function) `headers/ui_font.h:98` `int ui_text_height(void);` -- Docstring: Coverage of a code point in the terminal font, TERM_FONT_W by * TERM_FONT_H bytes; 0 when the font lacks...
- `ui_text_width` (function) `headers/ui_font.h:100` `int ui_text_width(const char *s);` -- Docstring: Coverage of a code point in the terminal font, TERM_FONT_W by * TERM_FONT_H bytes; 0 when the font lacks...
- `ui_text` (function) `headers/ui_font.h:103` `int ui_text(int x, int y, int max_w, const char *s, unsigned long rgb);` -- Docstring: Draw UTF-8 text over whatever is there, cut at max_w pixels * (0 means no limit). rgb is 0xRRGGBB.

## headers/vga_fb.h
Depends on: `headers/wm_notify.h`, `progs/minios_abi.h`
Imported by: `arch/arm64/devices.c`, `arch/arm64/linux_sys.c`, `arch/arm64/main.c`, `arch/arm64/task.c`, `arch/arm64/user.c`, `drivers/kbd.c`, `drivers/usbhid.c`, `kernel.c`, `kernel/console.c`, `kernel/console_in.c`, `kernel/exec.c`, `kernel/loader.c`, `kernel/minifetch.c`, `kernel/mm/cow.c`, `kernel/mm/paging.c`, `kernel/panic.c`, `kernel/sched.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/spawn.c`, `kernel/startmenu.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `kernel/ui_font.c`, `kernel/vga_cursor.c`, `kernel/vga_fb.c`, `kernel/vga_fx.c`, `progs/src/freedom_wl.c`
- `fb_user_bytes` (function) `headers/vga_fb.h:31` `unsigned long fb_user_bytes(void);` -- The 320x200 VGA window sits in the first megabyte, and only its 64 KB may * be shown to ring 3: what follows it is...
- `vga_fb_set_resolution` (function) `headers/vga_fb.h:34` `int vga_fb_set_resolution(int w, int h);` -- Docstring: Change the mode before the desktop starts.
- `vga_fb_clamp_mode` (function) `headers/vga_fb.h:37` `void vga_fb_clamp_mode(void);` -- Docstring: Cut the mode to what the kernel view and the terminal grid * can hold.
- `fb_bytes_per_pixel` (function) `headers/vga_fb.h:45` `int fb_bytes_per_pixel(void);` -- Bytes per framebuffer pixel derived from fb_bpp (1 for 8-bit, 3 for 24, * 4 for 32).
- `vga_fb_read_rgb` (function) `headers/vga_fb.h:49` `unsigned long vga_fb_read_rgb(int x, int y);` -- Read one desktop pixel as packed 0x00RRGGBB (palette-resolved in 8-bit mode, native in true color).
- `vga_fb_set_gfx_palette` (function) `headers/vga_fb.h:53` `void vga_fb_set_gfx_palette(const unsigned char *pal);` -- Store the graphics program's 768-byte palette (SYS_PALETTE).
- `vga_fb_boot_config` (function) `headers/vga_fb.h:55` `void vga_fb_boot_config(void);`
- `SYS_DOOM_FRAME` (function) `headers/vga_fb.h:59` `* and calls SYS_DOOM_FRAME (211) to have the kernel composite it onto the * desktop at its native resolution, so the...`
- `SYS_NK_FRAME` (function) `headers/vga_fb.h:78` `* SYS_NK_FRAME (220);`
- `vga_fb_xrgb_want` (function) `headers/vga_fb.h:98` `unsigned long vga_fb_xrgb_want(void);` -- Docstring: Capacity the surface needs for the live framebuffer mode: * width x height x 4 rounded up to a page...
- `vga_fb_blit_xrgb_window` (function) `headers/vga_fb.h:101` `int vga_fb_blit_xrgb_window(long w, long h);` -- Docstring: Present a w x h XRGB frame.
- `vga_fb_gfx_area` (function) `headers/vga_fb.h:104` `void vga_fb_gfx_area(int *w, int *h);` -- Docstring: Content area the WM gives the graphics window: the tiled cell * or the whole display, 0 x 0 while...
- `vga_fb_blit_nk_window` (function) `headers/vga_fb.h:117` `void vga_fb_blit_nk_window(void);`
- `vga_fb_blit_nk_rgb_window` (function) `headers/vga_fb.h:118` `void vga_fb_blit_nk_rgb_window(void);`
- `below` (function) `headers/vga_fb.h:141` `* file below (800x600 RGB PNG on the ramdisk, produced by * tools/gen_desktop_pngs.py) is decoded once per boot via...`
- `vga_fb_init` (function) `headers/vga_fb.h:232` `void vga_fb_init(void);` -- A scrollback line can be up to the widest terminal (TERM_MAX_COLS), and a long logical line that wrapped across...
- `vga_fb_term_ring_init` (function) `headers/vga_fb.h:237` `void vga_fb_term_ring_init(void);` -- Feed one completed console line into the terminal history (the text-mode console has no other history) and page that...
- `vga_fb_term_feed` (function) `headers/vga_fb.h:238` `void vga_fb_term_feed(const char *line, int len);`
- `vga_fb_history_page` (function) `headers/vga_fb.h:239` `void vga_fb_history_page(int dir);`
- `vga_fb_clear` (function) `headers/vga_fb.h:240` `void vga_fb_clear(void);`
- `vga_fb_pixel` (function) `headers/vga_fb.h:241` `void vga_fb_pixel(int x, int y, uint8_t color);`
- `vga_fb_rect` (function) `headers/vga_fb.h:242` `void vga_fb_rect(int x, int y, int w, int h, uint8_t color);`
- `vga_fb_pixel_rgb` (function) `headers/vga_fb.h:244` `void vga_fb_pixel_rgb(int x, int y, uint8_t r, uint8_t g, uint8_t b);` -- Feed one completed console line into the terminal history (the text-mode console has no other history) and page that...
- `vga_fb_rect_rgb` (function) `headers/vga_fb.h:245` `void vga_fb_rect_rgb(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);`
- `vga_fb_char` (function) `headers/vga_fb.h:246` `void vga_fb_char(int col, int row, char c, uint8_t fg, uint8_t bg);`
- `vga_fb_str` (function) `headers/vga_fb.h:247` `void vga_fb_str(int col, int row, const char *s, uint8_t fg, uint8_t bg);`
- `vga_fb_putc_term` (function) `headers/vga_fb.h:248` `void vga_fb_putc_term(char c);`
- `painted` (function) `headers/vga_fb.h:250` `* waiting to be painted (now 0: and it is time to). flush: paint it. Outside * vga_fb.c use console_flush, which...`
- `vga_fb_term_flush` (function) `headers/vga_fb.h:253` `void vga_fb_term_flush(void);`
- `vga_fb_puts_term` (function) `headers/vga_fb.h:254` `void vga_fb_puts_term(const char *s);`
- `term_clear` (function) `headers/vga_fb.h:255` `void term_clear(void);`
- `vga_fb_text_cursor` (function) `headers/vga_fb.h:256` `void vga_fb_text_cursor(int col);`
- `vga_fb_hide_text_cursor` (function) `headers/vga_fb.h:257` `void vga_fb_hide_text_cursor(void);`
- `fb_read_packed` (function) `headers/vga_fb.h:260` `unsigned long fb_read_packed(int x, int y);` -- Packed-pixel primitives (0x00RRGGBB): the cursor layer draws through * these so it never touches raw framebuffer...
- `fb_write_packed` (function) `headers/vga_fb.h:261` `void fb_write_packed(int x, int y, unsigned long rgb);`
- `vga_fb_draw_desktop` (function) `headers/vga_fb.h:262` `void vga_fb_draw_desktop(void);`
- `vga_fb_toggle_fullscreen` (function) `headers/vga_fb.h:263` `void vga_fb_toggle_fullscreen(void);`
- `vga_fb_move_terminal` (function) `headers/vga_fb.h:264` `void vga_fb_move_terminal(int dx, int dy);`
- `vga_fb_snap_window` (function) `headers/vga_fb.h:265` `void vga_fb_snap_window(int zone);`
- `vga_fb_resize` (function) `headers/vga_fb.h:266` `void vga_fb_resize(int dcols, int drows);`
- `vga_fb_reset_default` (function) `headers/vga_fb.h:267` `void vga_fb_reset_default(void);`
- `vga_fb_toggle_minimize` (function) `headers/vga_fb.h:268` `void vga_fb_toggle_minimize(void);`
- `vga_fb_is_minimized` (function) `headers/vga_fb.h:269` `int vga_fb_is_minimized(void);`
- `vga_fb_is_fullscreen` (function) `headers/vga_fb.h:270` `int vga_fb_is_fullscreen(void);`
- `vga_fb_gfx_set_fullscreen` (function) `headers/vga_fb.h:278` `int vga_fb_gfx_set_fullscreen(int on);` -- Graphics window view (headers/wm_gfxview.h owns the math).
- `vga_fb_gfx_set_hidden` (function) `headers/vga_fb.h:279` `int vga_fb_gfx_set_hidden(int hide);`
- `vga_fb_gfx_view_name` (function) `headers/vga_fb.h:280` `const char *vga_fb_gfx_view_name(void);`
- `vga_fb_gfx_origin` (function) `headers/vga_fb.h:281` `void vga_fb_gfx_origin(int *x, int *y);`
- `vga_fb_gfx_map_mouse` (function) `headers/vga_fb.h:282` `void vga_fb_gfx_map_mouse(int *x, int *y);`
- `fb_write_row_packed` (function) `headers/vga_fb.h:284` `void fb_write_row_packed(int x, int y, const unsigned int *src, int n);` -- Graphics window view (headers/wm_gfxview.h owns the math).
- `fb_read_row_packed` (function) `headers/vga_fb.h:285` `void fb_read_row_packed(int x, int y, unsigned int *dst, int n);`
- `vga_fb_close_active` (function) `headers/vga_fb.h:286` `int vga_fb_close_active(void);`
- `vga_fb_focus_next` (function) `headers/vga_fb.h:290` `void vga_fb_focus_next(void);` -- Multi-window manager: Alt-Tab focus cycle, Super-Tab tiling, second * terminal.
- `vga_fb_focus_id` (function) `headers/vga_fb.h:291` `int vga_fb_focus_id(int id);`
- `vga_fb_focus_get` (function) `headers/vga_fb.h:292` `int vga_fb_focus_get(void);`
- `vga_fb_focus_event` (function) `headers/vga_fb.h:295` `const wm_notify_event_t *vga_fb_focus_event(void);` -- Focus event bus (wm_notify.h): last move for serial-observable state, * plus programmatic reporting for focus moves...
- `vga_fb_focus_report` (function) `headers/vga_fb.h:296` `void vga_fb_focus_report(int before, int source);`
- `vga_fb_theme_name` (function) `headers/vga_fb.h:297` `int vga_fb_theme_name(char *dst, int cap);`
- `vga_fb_ps2_owner` (function) `headers/vga_fb.h:303` `int vga_fb_ps2_owner(int pid);` -- PS/2 ownership for pid: 1 when pid may consume the keyboard port.
- `vga_fb_nterms_get` (function) `headers/vga_fb.h:304` `int vga_fb_nterms_get(void);`
- `vga_fb_term_split` (function) `headers/vga_fb.h:305` `int vga_fb_term_split(void);`
- `vga_fb_term_close_focused` (function) `headers/vga_fb.h:306` `int vga_fb_term_close_focused(void);`
- `vga_fb_tile_all` (function) `headers/vga_fb.h:307` `void vga_fb_tile_all(void);`
- `vga_fb_layout_set` (function) `headers/vga_fb.h:308` `int vga_fb_layout_set(int mode);`
- `vga_fb_layout_cycle` (function) `headers/vga_fb.h:309` `void vga_fb_layout_cycle(void);`
- `vga_fb_layout_get` (function) `headers/vga_fb.h:310` `int vga_fb_layout_get(void);`
- `vga_fb_layout_name` (function) `headers/vga_fb.h:311` `const char *vga_fb_layout_name(void);`
- `vga_fb_list_windows` (function) `headers/vga_fb.h:312` `void vga_fb_list_windows(void);`
- `wm_close_pending` (function) `headers/vga_fb.h:313` `int wm_close_pending(void);`
- `wm_clear_close` (function) `headers/vga_fb.h:314` `void wm_clear_close(void);`
- `wm_gfx_mode_active` (function) `headers/vga_fb.h:315` `int wm_gfx_mode_active(void);`
- `vga_fb_mouse_tick` (function) `headers/vga_fb.h:316` `void vga_fb_mouse_tick(void);`
- `vga_fb_wait_tick` (function) `headers/vga_fb.h:320` `void vga_fb_wait_tick(void);` -- Desktop tick for a kernel wait loop (foreground process wait, mrun): runs vga_fb_mouse_tick at DESKTOP_TICK_INTERVAL...
- `vga_fb_poll_tick` (function) `headers/vga_fb.h:323` `void vga_fb_poll_tick(void);` -- The same whoever owns the desktop, for a port whose timer interrupt does * not run it.
- `vga_fb_mouse_init` (function) `headers/vga_fb.h:324` `void vga_fb_mouse_init(void);`
- `dock_bounce_counts` (function) `headers/vga_fb.h:327` `void dock_bounce_counts(unsigned long *kicks, unsigned long *paints);` -- Dock click bounce (Mac style): arm count and strip repaints while live, * for the serial-observable proof (`wm...
- `dock_click_count` (function) `headers/vga_fb.h:328` `void dock_click_count(unsigned long *edges);`
- `dock_pending_active` (function) `headers/vga_fb.h:329` `int dock_pending_active(void);`
- `dock_mag_counts` (function) `headers/vga_fb.h:332` `void dock_mag_counts(int *level, unsigned long *paints);` -- Fluid dock magnification (headers/wm_dock.h): live bell level * (0..WM_DOCK_LEVEL_ONE) and the strip repaints that...
- `chrome_blur_counts` (function) `headers/vga_fb.h:335` `void chrome_blur_counts(int *active, unsigned long *panels);` -- Frosted glass (headers/wm_blur.h): whether translucent panels blur their * backdrop right now and how many have...
- `pixels` (function) `headers/vga_fb.h:339` `* are heap buffers of packed pixels (fb_read_packed order), 0 on OOM or a * degenerate rect. A disabled effect or a...`
- `vga_fx_enabled` (function) `headers/vga_fb.h:343` `int vga_fx_enabled(void);`
- `vga_fx_snap_rect` (function) `headers/vga_fb.h:344` `unsigned int *vga_fx_snap_rect(int x, int y, int w, int h);`
- `vga_fx_restore_rect` (function) `headers/vga_fb.h:345` `void vga_fx_restore_rect(int x, int y, int w, int h, const unsigned int *buf);`
- `vga_fx_free` (function) `headers/vga_fb.h:346` `void vga_fx_free(unsigned int *buf);`
- `vga_fx_melt_rect` (function) `headers/vga_fb.h:347` `void vga_fx_melt_rect(int x, int y, int w, int h, const unsigned int *oldb, const unsigned int *newb);`
- `vga_fx_melt_from_black` (function) `headers/vga_fb.h:349` `void vga_fx_melt_from_black(int x, int y, int w, int h, const unsigned int *newb);`
- `vga_fx_burn_rect` (function) `headers/vga_fb.h:350` `void vga_fx_burn_rect(int x, int y, int w, int h, const unsigned int *oldb, const unsigned int *newb, int stride);`
- `vga_fx_genie_rect` (function) `headers/vga_fb.h:352` `void vga_fx_genie_rect(int wx, int wy, int ww, int wh, int tx, int ty, const unsigned int *bgb, const unsigned int...`
- `vga_fb_set_gfx_mode` (function) `headers/vga_fb.h:366` `void vga_fb_set_gfx_mode(int on);` -- Graphics-mode pointer.
- `vga_fb_glyph` (function) `headers/vga_fb.h:371` `const unsigned char *vga_fb_glyph(unsigned long cp);` -- Graphics-mode pointer.
- `vga_fb_icon` (function) `headers/vga_fb.h:374` `const unsigned char *vga_fb_icon(const char *path);` -- Docstring: Decode an image into a heap 32x32 RGBA icon, null when it is * missing or undecodable.
- `vga_fb_overlay_paint` (function) `headers/vga_fb.h:377` `void vga_fb_overlay_paint(int x, int y, int w, int h, void (*paint)(void));` -- Docstring: Repaint one rect off screen through paint() and present it in * one copy, keeping the pointer's saved...
- `vga_fb_dock_shown` (function) `headers/vga_fb.h:382` `int vga_fb_dock_shown(void);` -- Docstring: Settings hooks: dock visibility, wallpaper file under WALLPAPER_DIR and theme under THEME_DIR.
- `vga_fb_dock_show` (function) `headers/vga_fb.h:383` `void vga_fb_dock_show(int on);`
- `vga_fb_card_shown` (function) `headers/vga_fb.h:386` `int vga_fb_card_shown(void);` -- Docstring: The profile card, the terminal text colour (by its place in the * terminal_color setting), whether it...
- `vga_fb_card_show` (function) `headers/vga_fb.h:387` `void vga_fb_card_show(int on);`
- `vga_fb_term_color_get` (function) `headers/vga_fb.h:388` `int vga_fb_term_color_get(void);`
- `vga_fb_term_color` (function) `headers/vga_fb.h:389` `void vga_fb_term_color(int choice);`
- `vga_fb_term_default` (function) `headers/vga_fb.h:390` `void vga_fb_term_default(int cols, int rows);`
- `vga_fb_term_font_get` (function) `headers/vga_fb.h:391` `int vga_fb_term_font_get(void);`
- `vga_fb_term_font` (function) `headers/vga_fb.h:392` `void vga_fb_term_font(int small);`
- `vga_fb_wallpaper_name` (function) `headers/vga_fb.h:393` `const char *vga_fb_wallpaper_name(void);`
- `vga_fb_wallpaper_set` (function) `headers/vga_fb.h:394` `int vga_fb_wallpaper_set(const char *name);`
- `vga_fb_theme_set` (function) `headers/vga_fb.h:395` `int vga_fb_theme_set(const char *name);`

## headers/vga_fx.h
Imported by: `kernel/vga_fb.c`, `kernel/vga_fx.c`, `tests/test_fx.c`
- `vga_fx_rand` (function) `headers/vga_fx.h:30` `static inline unsigned long vga_fx_rand(unsigned long *s)` -- typedef struct { int step_px; int frame_ms; int max_delay; unsigned long seed; } vga_fx_config_t; /** Docstring...
- `vga_fx_init_cols` (function) `headers/vga_fx.h:47` `static inline int vga_fx_init_cols(const vga_fx_config_t *cfg, int *cols, int w)` -- Docstring: Seed consecutive column fronts with staggered delays.
- `vga_fx_advance` (function) `headers/vga_fx.h:71` `static inline int vga_fx_advance(const vga_fx_config_t *cfg, int *cols, int w, int h)` -- Docstring: Advance every column front one melt frame. * Returns 1 when every front reached the rect bottom, 0 otherwise.
- `vga_fx_front` (function) `headers/vga_fx.h:97` `static inline int vga_fx_front(int col_y, int h)` -- done = 0; } else if (cols[i] < h) { int dy = (cols[i] < 16) ? cols[i] + 1 : step; cols[i] += dy; if (cols[i] > h) {...
- `vga_fx_clamp_rect` (function) `headers/vga_fx.h:109` `static inline int vga_fx_clamp_rect(int *x, int *y, int *w, int *h, int fb_w, int fb_h)` -- /** Docstring: Rows [0, front) of one column already show the new frame. static inline int vga_fx_front(int col_y...
- `vga_fx_smooth` (function) `headers/vga_fx.h:177` `static inline int vga_fx_smooth(int q)` -- Docstring: Integer smoothstep of q in [0, PROG_ONE]: slow start, slow * end, the ease every genie row follows.
- `vga_fx_hash2` (function) `headers/vga_fx.h:191` `static inline unsigned long vga_fx_hash2(int x, int y, unsigned long seed)` -- static inline int vga_fx_smooth(int q) { long v; if (q <= 0) { return 0; } if (q >= VGA_FX_PROG_ONE) { return...
- `vga_fx_noise` (function) `headers/vga_fx.h:204` `static inline int vga_fx_noise(int x, int y, int cell, unsigned long seed)` -- Docstring: Bilinear value noise in [0, 255] over cells of `cell` pixels * (x and y non-negative).
- `vga_fx_burn_span` (function) `headers/vga_fx.h:230` `static inline int vga_fx_burn_span(const vga_fx_motion_t *cfg)` -- Docstring: Total progress the burn runs over: the climb, the noise * spread and the flame thickness.
- `vga_fx_burn_threshold` (function) `headers/vga_fx.h:241` `static inline int vga_fx_burn_threshold(const vga_fx_motion_t *cfg, int lx, int ly, int w, int h)` -- Docstring: Ignition time of window pixel (lx, ly) of a w x h window: the bottom ignites first and the front climbs...
- `vga_fx_burn_pixel` (function) `headers/vga_fx.h:260` `static inline int vga_fx_burn_pixel(const vga_fx_motion_t *cfg, int thr, int prog, int *heat)` -- Docstring: What one pixel shows at progress `prog` given its ignition time: *heat is the flame overlay strength (0...
- `vga_fx_fire_color` (function) `headers/vga_fx.h:289` `static inline unsigned int vga_fx_fire_color(int heat)` -- Docstring: Flame colour (0x00RRGGBB) of a heat: dark red embers up * through red, orange and yellow to a white-hot core.
- `vga_fx_mix` (function) `headers/vga_fx.h:319` `static inline unsigned int vga_fx_mix(unsigned int a, unsigned int b, int alpha)` -- } t = ((heat - seg * VGA_FX_HEAT_STEP) * 256) / VGA_FX_HEAT_STEP; if (t > 256) { t = 256; } for (i = 0; i < 3; i++)...
- `vga_fx_burn_compose` (function) `headers/vga_fx.h:340` `static inline unsigned int vga_fx_burn_compose(unsigned int base, int heat)` -- Docstring: Final pixel of a burn: the base frame pixel under the flame overlay, whose opacity grows with the square...
- `longer` (function) `headers/vga_fx.h:353` `* longer (the lag), every row follows the same smoothstep toward the
 * target and narrows to gen...`

## headers/vma.h
Imported by: `headers/kernel.h`, `headers/sched.h`, `headers/spawn.h`, `kernel/spawn.c`, `tests/test_fault.c`, `tests/test_vma.c`, `tests/test_vma_bench.c`, `vma.c`
- `vma_tree_init` (function) `headers/vma.h:64` `void vma_tree_init(void);`
- `vma_tree_insert` (function) `headers/vma.h:65` `vma_node_t *vma_tree_insert(vma_node_t **root, unsigned long base, unsigned long len);`
- `vma_tree_find` (function) `headers/vma.h:66` `vma_node_t *vma_tree_find(vma_node_t *root, unsigned long base);`
- `vma_tree_find_containing` (function) `headers/vma.h:67` `vma_node_t *vma_tree_find_containing(vma_node_t *root, unsigned long va);`
- `vma_tree_delete` (function) `headers/vma.h:68` `int vma_tree_delete(vma_node_t **root, unsigned long base);`
- `vma_ctx_init` (function) `headers/vma.h:69` `void vma_ctx_init(vma_ctx_t *c, vma_node_t *pool);`
- `vma_ctx_bind` (function) `headers/vma.h:70` `void vma_ctx_bind(vma_ctx_t *c);`
- `vma_ctx_save` (function) `headers/vma.h:71` `void vma_ctx_save(vma_ctx_t *c);`
- `vma_view_save` (function) `headers/vma.h:86` `void vma_view_save(vma_view_t *v);`
- `vma_view_load` (function) `headers/vma.h:87` `void vma_view_load(const vma_view_t *v);`
- `vma_ctx_alloc` (function) `headers/vma.h:90` `vma_ctx_t *vma_ctx_alloc(void);` -- Heap-backed contexts live in sched.c (vma.c stays host-testable): * alloc returns a fresh context with a private...
- `vma_ctx_free` (function) `headers/vma.h:91` `void vma_ctx_free(vma_ctx_t *c);`

## headers/wm_blur.h
Imported by: `kernel/vga_fb.c`, `tests/test_blur.c`
- `wm_blur_config_valid` (function) `headers/wm_blur.h:50` `static inline int wm_blur_config_valid(const wm_blur_config_t *cfg)` -- Docstring: Default frost: two passes of a 9-pixel box (radius 4), a triangle kernel 17 pixels wide that hides text...
- `wm_blur_line_len` (function) `headers/wm_blur.h:58` `static inline unsigned long wm_blur_line_len(int w, int h)` -- Docstring: Scratch entries wm_blur_rect needs for a w by h rect: one * full line in either direction.
- `wm_blur_recip` (function) `headers/wm_blur.h:68` `static inline unsigned long wm_blur_recip(int win)` -- Docstring: Reciprocal of a window of win pixels, rounded up, in * WM_BLUR_RECIP_SHIFT fixed point.
- `wm_blur_edge` (function) `headers/wm_blur.h:84` `static inline int wm_blur_edge(int i, int n)` -- Docstring: Rounded average of a channel sum over win pixels through * the reciprocal: equals (sum + win / 2) / win...
- `wm_blur_line` (function) `headers/wm_blur.h:93` `static inline void wm_blur_line(unsigned int *px, long stride, int n, int radius,
               ...` -- Docstring: Box-blur one line of n pixels spaced stride entries apart, in place. line is a scratch of at least n...

## headers/wm_chrome.h
Imported by: `kernel/ui_font.c`, `kernel/vga_fb.c`, `tests/test_chrome.c`
- `wm_chrome_isqrt` (function) `headers/wm_chrome.h:41` `static inline unsigned long wm_chrome_isqrt(unsigned long v)` -- Docstring: Default chrome: 8 px soft shadow offset 2/4 px at 110/255, 4 px corners (an 8 px title strip cannot carry...
- `wm_chrome_clamp` (function) `headers/wm_chrome.h:61` `static inline int wm_chrome_clamp(int v)` -- } while (bit != 0) { if (v >= r + bit) { v -= r + bit; r = (r >> 1) + bit; } else { r >>= 1; } bit >>= 2; } return...
- `wm_chrome_blend_channel` (function) `headers/wm_chrome.h:67` `static inline int wm_chrome_blend_channel(int dst, int src, int alpha)` -- r >>= 1; } bit >>= 2; } return r; } /** Docstring: Clamp a channel to 0..255. static inline int wm_chrome_clamp(int...
- `wm_chrome_blend` (function) `headers/wm_chrome.h:76` `static inline unsigned long wm_chrome_blend(unsigned long dst, unsigned long src, int alpha)` -- { return v < 0 ?
- `wm_chrome_shift` (function) `headers/wm_chrome.h:85` `static inline unsigned long wm_chrome_shift(unsigned long px, int delta)` -- src = wm_chrome_clamp(src); return (src * a + dst * (255 - a) + 127) / 255; } /** Docstring: Blend a packed src...
- `wm_chrome_gradient` (function) `headers/wm_chrome.h:95` `static inline unsigned long wm_chrome_gradient(unsigned long base, int row, int span,
           ...` -- Docstring: Vertical gradient row: lighter by lift at row 0, darker by * sink at the last row of span rows, linear in...
- `by` (function) `headers/wm_chrome.h:107` `* The shadow is the window rect shifted by (dx,dy);`
- `wm_chrome_shadow_alpha` (function) `headers/wm_chrome.h:110` `static inline int wm_chrome_shadow_alpha(const wm_chrome_config_t *cfg, int px, int py,
         ...` -- Docstring: Shadow alpha for pixel (px,py) of a window at (rx,ry,rw,rh).
- `wm_chrome_corner_coverage` (function) `headers/wm_chrome.h:141` `static inline int wm_chrome_corner_coverage(int radius, int x, int y)` -- Docstring: Coverage 0..255 of pixel (x,y) inside a rounded corner of the given radius.
- `wm_chrome_disc_coverage` (function) `headers/wm_chrome.h:162` `static inline int wm_chrome_disc_coverage(int radius, int x, int y)` -- Docstring: Coverage 0..255 of pixel (x,y) of a disc of the given radius inscribed in a 2*radius square, anti-aliased...

## headers/wm_dock.h
Imported by: `kernel/vga_fb.c`, `tests/test_dock.c`
- `wm_dock_abs` (function) `headers/wm_dock.h:46` `static inline long wm_dock_abs(long v)` -- Docstring: Centralized magnification configuration, no magic numbers: resting size, size under the pointer, and the...
- `wm_dock_level_clamp` (function) `headers/wm_dock.h:52` `static inline int wm_dock_level_clamp(long level)` -- icon is back to its resting size. typedef struct { int base; int peak; int reach; } wm_dock_config_t; /** Docstring...
- `wm_dock_level` (function) `headers/wm_dock.h:61` `static inline int wm_dock_level(int from, int rising, unsigned long elapsed,
                    ...` -- Docstring: Magnification level after elapsed ticks of a ramp that started at from: rising toward WM_DOCK_LEVEL_ONE...
- `wm_dock_mag_size` (function) `headers/wm_dock.h:78` `static inline int wm_dock_mag_size(const wm_dock_config_t *cfg, long dist, int level)` -- Docstring: Size of an icon whose centre lies dist pixels from the pointer, at the given level.
- `wm_dock_src_coord` (function) `headers/wm_dock.h:104` `static inline long wm_dock_src_coord(int o, int d, int s)` -- Docstring: Source coordinate, in 8.8 fixed point, that destination pixel o of a d-pixel span maps to in an s-texel span.
- `wm_dock_sample` (function) `headers/wm_dock.h:120` `static inline unsigned long wm_dock_sample(const unsigned char *rgba, int sw, int sh,
           ...` -- Docstring: Bilinear sample of destination pixel (ox,oy) of an sw by sh RGBA source scaled to dw by dh.

## headers/wm_events.h
Depends on: `headers/drivers/modifiers.h`
Imported by: `drivers/kbd.c`, `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_is_click_edge` (function) `headers/wm_events.h:52` `static inline int wm_is_click_edge(const wm_event_config_t *cfg, int prev_buttons, int curr_buttons)` -- int button; int wheel; } wm_event_t; /** Docstring: Centralized event translator configuration. typedef struct { int...
- `wm_is_release_edge` (function) `headers/wm_events.h:59` `static inline int wm_is_release_edge(const wm_event_config_t *cfg, int prev_buttons, int curr_but...` -- int wheel_step; } wm_event_config_t; /** Docstring: Default event configuration matching the PS/2 mouse path....
- `wm_translate_event` (function) `headers/wm_events.h:66` `static inline wm_event_t wm_translate_event(const wm_event_config_t *cfg, const wm_mouse_t *prev,...` -- static inline int wm_is_click_edge(const wm_event_config_t *cfg, int prev_buttons, int curr_buttons) { int mask =...
- `wm_event_suppresses_drag` (function) `headers/wm_events.h:104` `static inline int wm_event_suppresses_drag(const wm_event_t *evt)` -- return evt; } if (curr->wheel != 0) { evt.type = WM_EVT_SCROLL; return evt; } if (curr->x != prev->x || curr->y !=...
- `wm_combo_lookup` (function) `headers/wm_events.h:201` `static inline int wm_combo_lookup(int alt, int altgr, int sup, int e0, int sc, int path, int *zon...` -- {1, 0, 1, WM_SC_HOME, WM_PATH_COOKED, WM_COMBO_SNAP, WM_SNAP_TOP_LEFT}, {1, 0, 1, WM_SC_END, WM_PATH_COOKED...
- `wm_combo_lookup_mods` (function) `headers/wm_events.h:238` `static inline int wm_combo_lookup_mods(const modifier_state_t *st, int e0, int sc, int path, int ...` -- continue; } if (!(WM_COMBOS[i].paths & path)) { continue; } if (zone_out != 0) { zone_out = WM_COMBOS[i].zone; }...

## headers/wm_focus.h
Depends on: `headers/wm_window.h`
Imported by: `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_focus_selectable` (function) `headers/wm_focus.h:23` `static inline int wm_focus_selectable(const wm_focus_state_t *st, int id)` -- #ifndef WM_FOCUS_H #define WM_FOCUS_H #include "wm_window.h" /** Docstring: Focus state snapshot consumed by every...
- `wm_focus_next` (function) `headers/wm_focus.h:38` `static inline int wm_focus_next(const wm_focus_state_t *st)` -- { if (st == 0) { return 0; } if (id == WM_WINDOW_GFX_ID) { return st->gfx_active ?
- `wm_focus_set` (function) `headers/wm_focus.h:55` `static inline int wm_focus_set(const wm_focus_state_t *st, int id)` -- int i; if (st == 0) { return 0; } for (i = 0; i < 4; i++) { flat[i] = 0; } for (i = 0; i < st->nterms && i < 4; i++)...

## headers/wm_geom.h
Imported by: `headers/wm_window.h`, `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_rect_valid` (function) `headers/wm_geom.h:33` `static inline int wm_rect_valid(const wm_rect_t *r)` -- } wm_geom_config_t; /** Docstring: Default geometry matching the kernel 8x8 font layout. #define...
- `wm_rect_contains` (function) `headers/wm_geom.h:39` `static inline int wm_rect_contains(const wm_rect_t *r, int px, int py)` -- typedef struct { int x; int y; int w; int h; } wm_rect_t; /** Docstring: True when the rectangle can contain any...
- `wm_title_bar_rect` (function) `headers/wm_geom.h:48` `static inline wm_rect_t wm_title_bar_rect(const wm_geom_config_t *cfg, int px, int py, int w)` -- { return r != 0 && r->w > 0 && r->h > 0; } /** Docstring: True when point px,py lies inside rectangle r. static...
- `wm_content_rect` (function) `headers/wm_geom.h:59` `static inline wm_rect_t wm_content_rect(const wm_geom_config_t *cfg, int px, int py, int w, int h)` -- } /** Docstring: Title bar strip for a window at px,py with total width w. static inline wm_rect_t...
- `wm_scrollbar_rect` (function) `headers/wm_geom.h:71` `static inline wm_rect_t wm_scrollbar_rect(const wm_geom_config_t *cfg, int px, int py, int conten...` -- /** Docstring: Text content area below the title bar. static inline wm_rect_t wm_content_rect(const wm_geom_config_t...
- `wm_hit_title_bar` (function) `headers/wm_geom.h:84` `static inline int wm_hit_title_bar(const wm_geom_config_t *cfg, int wx, int wy, int w, int px, in...` -- /** Docstring: Scrollbar strip at the right edge of the content area. static inline wm_rect_t...
- `wm_clamp_point` (function) `headers/wm_geom.h:91` `static inline void wm_clamp_point(int *px, int *py, int fb_w, int fb_h)` -- r.y = py + th; r.w = sw; r.h = content_h > 0 ? content_h : 0; return r; } /** Docstring: True when point px,py hits...
- `wm_rect_overlap` (function) `headers/wm_geom.h:117` `static inline int wm_rect_overlap(const wm_rect_t *a, const wm_rect_t *b)` -- px = fb_w - 1; } if (*py < 0) { py = 0; } if (*py >= fb_h) { py = fb_h - 1; } } /** Docstring: Most pieces left when...
- `wm_rect_emit` (function) `headers/wm_geom.h:127` `static inline int wm_rect_emit(wm_rect_t *out, int n, int x0, int y0, int x1, int y1)` -- /** Docstring: Most pieces left when one rectangle is cut from another. #define WM_RECT_SUB_MAX 4 /** Docstring: 1...
- `wm_rect_subtract` (function) `headers/wm_geom.h:141` `static inline int wm_rect_subtract(const wm_rect_t *a, const wm_rect_t *b, wm_rect_t *out)` -- Docstring: The parts of a that b does not cover, as disjoint bands (top, * bottom, left, right).

## headers/wm_gfxview.h
Imported by: `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_gfxview_mode_name` (function) `headers/wm_gfxview.h:64` `static inline const char *wm_gfxview_mode_name(int mode)` -- Docstring: One computed view: frame (chrome plus content area), * title strip height (0 in fullscreen) and the...
- `wm_gfxview_dims_ok` (function) `headers/wm_gfxview.h:79` `static inline int wm_gfxview_dims_ok(int w, int h)` -- { switch (mode) { case WM_GFXVIEW_FLOAT: return "floating"; case WM_GFXVIEW_TILED: return "tiled"; case...
- `Downscale` (function) `headers/wm_gfxview.h:88` `* Downscale (fit below 1x) always takes the exact fit. Returns 1 on
 * success, 0 on degenerate i...`
- `wm_gfxview_covers` (function) `headers/wm_gfxview.h:133` `static inline int wm_gfxview_covers(const wm_gfxview_rect_t *outer, const wm_gfxview_rect_t *inner)` -- den = (cfg != 0 && cfg->snap_den > 0) ? cfg->snap_den : 8; if (num > den) { num = den; } if (k >= 1 && k * (long)sw...
- `wm_gfxview_clamp` (function) `headers/wm_gfxview.h:142` `static inline void wm_gfxview_clamp(wm_gfxview_rect_t *r, int fb_w, int fb_h)` -- Docstring: Clamp a rect inside the framebuffer by moving, then by * shrinking when it is larger than the screen.
- `wm_gfxview_place_content` (function) `headers/wm_gfxview.h:168` `static inline int wm_gfxview_place_content(const wm_gfxview_config_t *cfg, int sw, int sh,
      ...` -- r->x = fb_w - r->w; } if (r->y + r->h > fb_h) { r->y = fb_h - r->h; } if (r->x < 0) { r->x = 0; } if (r->y < 0) {...
- `wm_gfxview_map_point` (function) `headers/wm_gfxview.h:294` `static inline int wm_gfxview_map_point(const wm_gfxview_t *v, int sw, int sh,
                   ...` -- Docstring: Map a framebuffer point into back-buffer space.
- `wm_gfxview_ease` (function) `headers/wm_gfxview.h:330` `static inline long wm_gfxview_ease(int t, int n, long den)` -- Docstring: Ease-out cubic progress in [0, den] for step t of n.
- `wm_gfxview_lerp_rect` (function) `headers/wm_gfxview.h:352` `static inline int wm_gfxview_lerp_rect(const wm_gfxview_rect_t *a, const wm_gfxview_rect_t *b,
  ...` -- return 0; } inv = (long)(n - t); r = den - (den * inv * inv * inv) / ((long)n * (long)n * (long)n); if (r < 0) { r =...
- `wm_gfxview_rect_same` (function) `headers/wm_gfxview.h:375` `static inline int wm_gfxview_rect_same(const wm_gfxview_rect_t *a, const wm_gfxview_rect_t *b)` -- out->x = a->x + (int)(((long)(b->x - a->x) * p) / den); out->y = a->y + (int)(((long)(b->y - a->y) * p) / den)...

## headers/wm_jelly.h
Imported by: `kernel/vga_fb.c`, `tests/test_jelly.c`
- `wm_jelly_clamp` (function) `headers/wm_jelly.h:59` `static inline int wm_jelly_clamp(int v, int lim)` -- Docstring: Default feel: period near 18 frames, damping ratio near 0.25, a move also launches the nodes at 43% of...
- `wm_jelly_abs` (function) `headers/wm_jelly.h:71` `static inline int wm_jelly_abs(int v)` -- /** Docstring: Clamp v to plus or minus lim. static inline int wm_jelly_clamp(int v, int lim) { if (v > lim) {...
- `wm_jelly_reset` (function) `headers/wm_jelly.h:77` `static inline void wm_jelly_reset(wm_jelly_t *j)` -- } if (v < -lim) { return -lim; } return v; } /** Docstring: Absolute value. static inline int wm_jelly_abs(int v) {...
- `wm_jelly_neighbours` (function) `headers/wm_jelly.h:130` `static inline int wm_jelly_neighbours(const int *d, int r, int c)` -- for (c = 0; c < WM_JELLY_GRID; c++) { int i = r * WM_JELLY_GRID + c; int px = (c * (w - 1)) / (WM_JELLY_GRID - 1)...
- `wm_jelly_step` (function) `headers/wm_jelly.h:155` `static inline void wm_jelly_step(const wm_jelly_config_t *cfg, wm_jelly_t *j)` -- Docstring: Advance the mesh one frame: spring toward home, coupling * toward the neighbour average, velocity...
- `wm_jelly_at_rest` (function) `headers/wm_jelly.h:186` `static inline int wm_jelly_at_rest(const wm_jelly_config_t *cfg, const wm_jelly_t *j)` -- Docstring: 1 when every node is within the rest thresholds in both * displacement and velocity; null input reads as...
- `wm_jelly_sample` (function) `headers/wm_jelly.h:203` `static inline void wm_jelly_sample(const wm_jelly_t *j, int x, int y, int w, int h,
             ...` -- Docstring: Displacement in whole pixels at window point (x, y) of a * w x h window, bilinear over the grid.

## headers/wm_layout.h
Imported by: `kernel/settings.c`, `kernel/shell.c`, `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_layout_mode_name` (function) `headers/wm_layout.h:57` `static inline const char *wm_layout_mode_name(int mode)` -- /** Docstring: Default layout matching the legacy two terminal split. #define WM_LAYOUT_CONFIG_DEFAULT { 0, 4, 2...
- `wm_layout_mode_valid` (function) `headers/wm_layout.h:76` `static inline int wm_layout_mode_valid(int mode)` -- case WM_LAYOUT_BSP: return "bsp"; case WM_LAYOUT_CASCADE: return "cascade"; case WM_LAYOUT_FIBONACCI: return...
- `wm_layout_clamp_cell` (function) `headers/wm_layout.h:82` `static inline int wm_layout_clamp_cell(wm_layout_cell_t *cell, int max_cols, int max_rows)` -- case WM_LAYOUT_FULLSCREEN: return "fullscreen"; default: return 0; } } /** Docstring: True when mode is a selectable...
- `wm_layout_fullscreen_cell` (function) `headers/wm_layout.h:118` `static inline int wm_layout_fullscreen_cell(int max_cols, int max_rows, wm_layout_cell_t *out)` -- } if (cell->rows < 1) { cell->rows = 1; } if (cell->x + cell->cols > max_cols) { cell->cols = max_cols - cell->x; }...
- `wm_layout_compute_tile` (function) `headers/wm_layout.h:135` `static inline int wm_layout_compute_tile(const wm_layout_window_t *wins, int nwin, int max_cols, ...` -- return 0; } if (max_cols <= 0 || max_rows <= 0) { return 0; } out->x = 0; out->y = 0; out->cols = max_cols...
- `wm_layout_compute_bsp` (function) `headers/wm_layout.h:182` `static inline int wm_layout_compute_bsp(const wm_layout_window_t *wins, int nwin, int max_cols, i...` -- } base = max_rows / nwin; rem = max_rows - base * nwin; for (i = 0; i < nwin; i++) { out[i].x = 0; out[i].y = i *...
- `wm_layout_compute_cascade` (function) `headers/wm_layout.h:250` `static inline int wm_layout_compute_cascade(const wm_layout_config_t *cfg, const wm_layout_window...` -- } out[i].x = rx; out[i].y = ry; out[i].cols = rw; out[i].rows = half; out[i].fullscreen = 0; ry = ry + half; rh = rh...
- `wm_layout_compute_fibonacci` (function) `headers/wm_layout.h:285` `static inline int wm_layout_compute_fibonacci(const wm_layout_config_t *cfg, const wm_layout_wind...` -- out[i].cols = max_cols - ox; out[i].rows = max_rows - oy; out[i].fullscreen = 0; if (out[i].cols < 1) { out[i].cols...
- `wm_layout_compute` (function) `headers/wm_layout.h:361` `static inline int wm_layout_compute(const wm_layout_config_t *cfg, const wm_layout_window_t *wins...` -- } out[i].x = rx; out[i].y = ry; out[i].cols = rw; out[i].rows = cut; out[i].fullscreen = 0; ry = ry + cut; rh = rh...
- `wm_layout_same` (function) `headers/wm_layout.h:443` `static inline int wm_layout_same(const wm_layout_cell_t *a, const wm_layout_cell_t *b, int n)` -- } if (n != nc) { return 0; } for (i = 0; i < nc; i++) { if (!wm_layout_clamp_cell(&cells[i], max_cols, max_rows)) {...

## headers/wm_notify.h
Imported by: `headers/vga_fb.h`, `kernel/shell.c`, `kernel/vga_fb.c`, `tests/test_notify.c`
- `wm_notify_reset` (function) `headers/wm_notify.h:51` `static inline void wm_notify_reset(wm_notify_bus_t *bus)` -- /** Docstring: Focus listener, runs synchronously inside emit. typedef void (*wm_notify_handler_t)(const...
- `wm_notify_subscribe` (function) `headers/wm_notify.h:66` `static inline int wm_notify_subscribe(wm_notify_bus_t *bus,
                                     ...` -- { int i; if (bus == 0) return; for (i = 0; i < WM_NOTIFY_MAX_HANDLERS; i++) bus->handlers[i] = 0; bus->count = 0...
- `wm_notify_emit` (function) `headers/wm_notify.h:76` `static inline void wm_notify_emit(wm_notify_bus_t *bus,
                                  const w...` -- bus->has_event = 0; } /** Docstring: Register one listener, -1 when full or null. static inline int...
- `wm_notify_last` (function) `headers/wm_notify.h:90` `static inline const wm_notify_event_t *wm_notify_last(
    const wm_notify_bus_t *bus)` -- static inline void wm_notify_emit(wm_notify_bus_t *bus, const wm_notify_event_t *event) { int i; if (bus == 0 ||...
- `wm_notify_src_name` (function) `headers/wm_notify.h:98` `static inline const char *wm_notify_src_name(int source)` -- } bus->last = *event; bus->has_event = 1; } /** Docstring: Last emitted event, 0 when none was ever emitted. static...

## headers/wm_render.h
Depends on: `headers/wm_window.h`
Imported by: `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_build_render_plan` (function) `headers/wm_render.h:39` `static inline int wm_build_render_plan(const wm_render_config_t *cfg, const int *present, int nte...` -- typedef struct { wm_layer_t layer; int id; } wm_render_item_t; /** Docstring: Centralized render pipeline...

## headers/wm_tiling.h
Imported by: `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_tile_layout` (function) `headers/wm_tiling.h:22` `static inline int wm_tile_layout(const int *present, int nterms, int gfx_active, int max_cols, in...` -- #ifndef WM_TILING_H #define WM_TILING_H /** Docstring: Terminal cell in character units. typedef struct { int x; int...

## headers/wm_window.h
Depends on: `headers/wm_geom.h`
Imported by: `headers/wm_focus.h`, `headers/wm_render.h`, `kernel/vga_fb.c`, `tests/test_wm.c`
- `wm_window_active` (function) `headers/wm_window.h:41` `static inline int wm_window_active(const wm_window_t *w)` -- /** Docstring: Unified window descriptor in framebuffer pixels. typedef struct { wm_window_kind_t kind; int id; int...
- `wm_window_rect` (function) `headers/wm_window.h:47` `static inline wm_rect_t wm_window_rect(const wm_window_t *w)` -- int y; int w; int h; int present; int minimized; } wm_window_t; /** Docstring: True when the window can receive...
- `wm_window_contains` (function) `headers/wm_window.h:58` `static inline int wm_window_contains(const wm_window_t *w, int px, int py)` -- } /** Docstring: Rectangle covering the whole window including decorations. static inline wm_rect_t...
- `wm_window_title_hits` (function) `headers/wm_window.h:68` `static inline int wm_window_title_hits(const wm_geom_config_t *cfg, const wm_window_t *w, int px,...` -- return r; } /** Docstring: True when point px,py hits the window body or decorations. static inline int...
- `wm_focus_next_id` (function) `headers/wm_window.h:77` `static inline int wm_focus_next_id(const int *present, int nterms, int gfx_active, int focus)` -- } return wm_rect_contains(&r, px, py); } /** Docstring: True when point px,py hits the window title bar. static...
- `wm_paint_order` (function) `headers/wm_window.h:114` `static inline int wm_paint_order(const int *present, int nterms, int focus, int *order, int cap)` -- return focus; } for (k = 0; k < n; k++) { if (ids[k] == focus) { at = k; } } if (at < 0) { return ids[0]; } return...

## headers/zip.h
Imported by: `kernel/shell.c`, `kernel/syscalls.c`
- `miniz` (function) `headers/zip.h:6` `* * The shell builtins over miniz (see zip.c) are declared here so kernel.c's * shell dispatcher can route the...`
- `shell_cmd_zip` (function) `headers/zip.h:15` `void shell_cmd_zip(int argc, char **argv);`

## kernel.c
Depends on: `headers/abi.h`, `headers/acpi_hw.h`, `headers/arch/x86/boot/bootdefs.h`, `headers/arch/x86/cpu_setup.h`, `headers/arch/x86/msr.h`, `headers/block.h`, `headers/drivers/ahci.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/xhci.h`, `headers/ide.h`, `headers/minifs.h`, `headers/net.h`, `headers/net/net_config.h`, `headers/pcache.h`, `headers/pty.h`, `headers/sb16.h`, `headers/sched.h`, `headers/settings.h`, `headers/smp.h`, `headers/syscall_asm.h`, `headers/tty.h`, `headers/vga_fb.h`
- `table` (function) `kernel.c:110` `* Symbol table (for resolving program references) * ================================================================...`
- `syscall_init` (function) `kernel.c:123` `void syscall_init(void)`
- `ksyscall` (function) `kernel.c:136` `extern long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);`
- `kstack` (function) `kernel.c:152` `* Reading gs:8 instead resolves every thread to the wrong kstack (0 on * the BSP, 1 on APs): harmless while a single...`
- `ms` (function) `kernel.c:191` `* 0 ms (TSC ticks since power-on divided down, still monotonic);`
- `bootlog_mark` (function) `kernel.c:198` `void bootlog_mark(const char *name)`
- `bootlog_report` (function) `kernel.c:205` `void bootlog_report(void)`
- `tty_console_putc` (function) `kernel.c:214` `static void tty_console_putc(int c)` -- if (bootlog_n < 0 || bootlog_n >= BOOTLOG_MAX) return; bootlog_name[bootlog_n] = name; bootlog_ms[bootlog_n] = ms...
- `tty_console_sig_pgrp` (function) `kernel.c:218` `static void tty_console_sig_pgrp(int pgid, int sig)` -- ISIG hook: a signal character on the console tty goes to the * foreground process group, not to the reader's queue.
- `size` (function) `kernel.c:284` `* image size (see kernel.ld);`
- `tables` (function) `kernel.c:306` `* tables (already built above) for its uncached register window and the
     * heap for its rings...`

## kernel/abi.c
Depends on: `headers/abi.h`
- `abi_parse_num` (function) `kernel/abi.c:20` `static int abi_parse_num(const char **pp, const char *end, unsigned long *out)` -- order, junk, overflow, missing newline) fails closed as BAD_FORMAT.
- `abi_verify` (function) `kernel/abi.c:38` `int abi_verify(const char *text, long version, unsigned long checksum)` -- return 0; while (p < end && *p >= '0' && *p <= '9') { unsigned digit = (unsigned)(*p - '0'); if (v >...
- `abi_check_manifest` (function) `kernel/abi.c:74` `int abi_check_manifest(void)` -- p += 2; if (!abi_parse_num(&p, end, &c)) return ABI_BAD_FORMAT; if (p + 1 != end || *p != '\n') return...


Next: [API_p8.md](API_p8.md)

# API (page 6 of 25)
Previous: [API_p5.md](API_p5.md)

## headers/minifs.h
Imported by: `arch/arm64/linux_sys.c`, `arch/arm64/main.c`, `drivers/block.c`, `fs/ext4.c`, `fs/fat32.c`, `fs/fsimg.c`, `fs/kfile.c`, `fs/minifs.c`, `fs/vfs.c`, `kernel.c`, `kernel/loader.c`, `kernel/minifetch.c`, `kernel/mm/paging.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `tests/test_ext4.c`, `tests/test_fat32.c`
- `minifs_compress` (function) `headers/minifs.h:32` `unsigned int minifs_compress(const void *src, unsigned int src_len, void *dst, unsigned int dst_cap);`
- `minifs_decompress` (function) `headers/minifs.h:33` `unsigned int minifs_decompress(const void *src, unsigned int src_len, void *dst, unsigned int dst_cap);`
- `minifs_init` (function) `headers/minifs.h:120` `void minifs_init(void);`
- `minifs_mount` (function) `headers/minifs.h:121` `int minifs_mount(void);`
- `minifs_sync` (function) `headers/minifs.h:122` `int minifs_sync(void);`
- `minifs_is_mounted` (function) `headers/minifs.h:123` `int minifs_is_mounted(void);`
- `minifs_create` (function) `headers/minifs.h:125` `int minifs_create(const char *path, unsigned short mode);`
- `minifs_mkdir` (function) `headers/minifs.h:126` `int minifs_mkdir(const char *path, unsigned short mode);`
- `minifs_unlink` (function) `headers/minifs.h:127` `int minifs_unlink(const char *path);`
- `minifs_rmdir` (function) `headers/minifs.h:128` `int minifs_rmdir(const char *path);`
- `refuses` (function) `headers/minifs.h:131` `* An existing file dst refuses (no silent overwrite);`
- `minifs_rename` (function) `headers/minifs.h:133` `int minifs_rename(const char *oldpath, const char *newpath);` -- Docstring: Move one MiniFS directory entry to a new parent/name, keeping its inode (no data moves).
- `minifs_read` (function) `headers/minifs.h:134` `int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len);`
- `minifs_write` (function) `headers/minifs.h:135` `int minifs_write(int inode_num, const void *buf, unsigned int offset, unsigned int len);`
- `minifs_truncate` (function) `headers/minifs.h:136` `int minifs_truncate(int inode_num, unsigned int new_size);`
- `minifs_stat` (function) `headers/minifs.h:137` `int minifs_stat(int inode_num, MiniFSInode *out);`
- `minifs_access` (function) `headers/minifs.h:138` `int minifs_access(const char *path);`
- `minifs_access_ino` (function) `headers/minifs.h:139` `int minifs_access_ino(int inode_num, int want);`
- `minifs_chmod` (function) `headers/minifs.h:140` `int minifs_chmod(const char *path, unsigned short mode);`
- `minifs_chown` (function) `headers/minifs.h:141` `int minifs_chown(const char *path, unsigned int uid, unsigned int gid);`
- `minifs_chmod_ino` (function) `headers/minifs.h:142` `int minifs_chmod_ino(int ino, unsigned short mode);`
- `minifs_chown_ino` (function) `headers/minifs.h:143` `int minifs_chown_ino(int ino, unsigned int uid, unsigned int gid);`
- `minifs_resolve_path` (function) `headers/minifs.h:145` `int minifs_resolve_path(const char *path);`
- `minifs_dir_lookup` (function) `headers/minifs.h:146` `int minifs_dir_lookup(int dir_inode, const char *name);`
- `minifs_dir_add_entry` (function) `headers/minifs.h:147` `int minifs_dir_add_entry(int dir_inode, const char *name, int child_inode, unsigned char type);`
- `minifs_dir_remove_entry` (function) `headers/minifs.h:148` `int minifs_dir_remove_entry(int dir_inode, const char *name);`
- `minifs_dir_read` (function) `headers/minifs.h:149` `int minifs_dir_read(int dir_inode, int index, MiniFSDirEntry *out, char *name_out);`
- `minifs_alloc_block` (function) `headers/minifs.h:151` `int minifs_alloc_block(void);`
- `minifs_free_block` (function) `headers/minifs.h:152` `void minifs_free_block(unsigned int block);`
- `minifs_alloc_inode` (function) `headers/minifs.h:153` `int minifs_alloc_inode(void);`
- `minifs_free_inode` (function) `headers/minifs.h:154` `void minifs_free_inode(int inode_num);`
- `minifs_inode_get_block` (function) `headers/minifs.h:155` `int minifs_inode_get_block(MiniFSInode *inode, unsigned int logical_block, unsigned int *phys_block);`
- `minifs_inode_alloc_block` (function) `headers/minifs.h:156` `int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logical_block);`
- `minifs_journal_begin` (function) `headers/minifs.h:158` `void minifs_journal_begin(unsigned int txn_id);`
- `minifs_journal_add_block` (function) `headers/minifs.h:159` `void minifs_journal_add_block(unsigned int block);`
- `minifs_journal_touch` (function) `headers/minifs.h:160` `void minifs_journal_touch(unsigned int phys);`
- `minifs_journal_commit` (function) `headers/minifs.h:161` `int minifs_journal_commit(unsigned int txn_id);`
- `minifs_journal_clear` (function) `headers/minifs.h:162` `void minifs_journal_clear(void);`
- `minifs_journal_abort` (function) `headers/minifs.h:163` `void minifs_journal_abort(void);`
- `minifs_journal_recover` (function) `headers/minifs.h:164` `void minifs_journal_recover(void);`
- `minifs_file_open` (function) `headers/minifs.h:166` `MiniFSFile *minifs_file_open(int inode_num, int flags);`
- `minifs_file_close` (function) `headers/minifs.h:167` `int minifs_file_close(MiniFSFile *f);`
- `minifs_get_lba_start` (function) `headers/minifs.h:169` `unsigned int minifs_get_lba_start(void);`
- `minifs_get_total_blocks` (function) `headers/minifs.h:170` `unsigned int minifs_get_total_blocks(void);`
- `minifs_usage` (function) `headers/minifs.h:172` `void minifs_usage(unsigned int *free_b, unsigned int *total_b, unsigned int *free_i, unsigned int *total_i);` -- void minifs_journal_begin(unsigned int txn_id); void minifs_journal_add_block(unsigned int block); void...

## headers/net.h
Imported by: `arch/arm64/absent.c`, `arch/arm64/linux_sys.c`, `arch/arm64/main.c`, `arch/arm64/net_mmio.c`, `drivers/intel_nic.c`, `drivers/virtio_net.c`, `headers/net/rtl8139.h`, `headers/tls_port.h`, `kernel.c`, `kernel/kfd_io.c`, `kernel/minifetch.c`, `kernel/select.c`, `kernel/shell.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `net/net.c`, `net/net_config.c`, `net/rtl8139.c`
- `net_init` (function) `headers/net.h:108` `void net_init(void);`
- `net_counters` (function) `headers/net.h:110` `void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);` -- net_connect / socket fds are NET_FD_BASE + index for Linux syscalls and * 0..NET_SOCKETS-1 for the libc-style...
- `net_sys_is_socket` (function) `headers/net.h:112` `int net_sys_is_socket(long fd);` -- net_connect / socket fds are NET_FD_BASE + index for Linux syscalls and * 0..NET_SOCKETS-1 for the libc-style...
- `net_sys_setsockopt` (function) `headers/net.h:113` `long net_sys_setsockopt(long fd, long level, long name, long val, long len);`
- `net_sys_getsockopt` (function) `headers/net.h:114` `long net_sys_getsockopt(long fd, long level, long name, long val, long lenp);`
- `net_sys_getsockname` (function) `headers/net.h:115` `long net_sys_getsockname(long fd, long addr, long lenp);`
- `net_sys_getpeername` (function) `headers/net.h:116` `long net_sys_getpeername(long fd, long addr, long lenp);`
- `net_sys_sendmsg` (function) `headers/net.h:117` `long net_sys_sendmsg(long fd, long msg, long flags);`
- `net_sys_sendmmsg` (function) `headers/net.h:118` `long net_sys_sendmmsg(long fd, long vec, long vlen, long flags);`
- `net_sys_fcntl` (function) `headers/net.h:119` `long net_sys_fcntl(long fd, long cmd, long arg);`
- `net_sys_ioctl` (function) `headers/net.h:120` `long net_sys_ioctl(long fd, long req, long arg);`
- `net_sys_is_unix` (function) `headers/net.h:124` `int net_sys_is_unix(long fd);` -- AF_UNIX socket pairs: socketpair(2) plus the per-end read/write/poll verbs the fd dispatch routes to.
- `net_sys_unix_socketpair` (function) `headers/net.h:125` `long net_sys_unix_socketpair(long family, long type, long protocol, long sv);`
- `net_sys_unix_recv` (function) `headers/net.h:126` `long net_sys_unix_recv(long fd, long buf, long len, long flags);`
- `net_sys_unix_send` (function) `headers/net.h:127` `long net_sys_unix_send(long fd, long buf, long len, long flags);`
- `net_sys_unix_revents` (function) `headers/net.h:128` `int net_sys_unix_revents(long fd);`
- `net_sys_unix_fcntl` (function) `headers/net.h:129` `long net_sys_unix_fcntl(long fd, long cmd, long arg);`
- `net_sys_unix_ioctl` (function) `headers/net.h:130` `long net_sys_unix_ioctl(long fd, long req, long arg);`
- `net_register_symbols` (function) `headers/net.h:131` `void net_register_symbols(void);`
- `net_cmd_status` (function) `headers/net.h:134` `void net_cmd_status(void);` -- AF_UNIX socket pairs: socketpair(2) plus the per-end read/write/poll verbs the fd dispatch routes to.
- `net_cmd_ping` (function) `headers/net.h:135` `void net_cmd_ping(const char *ip_text);`
- `net_get_addrs` (function) `headers/net.h:136` `void net_get_addrs(unsigned char mac_out[NET_ETH_ALEN], unsigned char ip_out[4]);`
- `net_cmd_dns` (function) `headers/net.h:137` `void net_cmd_dns(const char *host);`
- `net_open` (function) `headers/net.h:140` `int net_open(void);` -- long net_sys_unix_recv(long fd, long buf, long len, long flags); long net_sys_unix_send(long fd, long buf, long len...
- `net_connect` (function) `headers/net.h:141` `int net_connect(const char *host, unsigned short port);`
- `net_send` (function) `headers/net.h:142` `int net_send(int fd, const char *buf, int len);`
- `net_recv` (function) `headers/net.h:143` `int net_recv(int fd, char *buf, int len);`
- `net_recv_timeout` (function) `headers/net.h:145` `int net_recv_timeout(int fd, char *buf, int len, unsigned long timeout_ms);` -- void net_register_symbols(void); /* Shell commands void net_cmd_status(void); void net_cmd_ping(const char...
- `net_close` (function) `headers/net.h:146` `void net_close(int fd);`
- `demux` (function) `headers/net.h:152` `* segment through the production demux (httpd selftest). */ int net_listen(unsigned short port);`
- `net_accept_nb` (function) `headers/net.h:154` `int net_accept_nb(int fd);`
- `net_accept` (function) `headers/net.h:155` `int net_accept(int fd, unsigned long timeout_ms);`
- `net_sock_state` (function) `headers/net.h:156` `int net_sock_state(int fd);`
- `net_sock_seq` (function) `headers/net.h:157` `int net_sock_seq(int fd, unsigned *seq_out, unsigned *ack_out);`
- `net_test_inject_tcp` (function) `headers/net.h:158` `int net_test_inject_tcp(const unsigned char peer[4], unsigned short pport, unsigned short lport, unsigned char...`
- `net_sys_socket` (function) `headers/net.h:163` `long net_sys_socket(long a1, long a2, long a3);` -- index, or -1). net_accept_nb takes an established child without waiting; net_accept waits up to timeout_ms....
- `net_sys_connect` (function) `headers/net.h:164` `long net_sys_connect(long fd, long sockaddr, long addrlen);`
- `net_sys_bind` (function) `headers/net.h:165` `long net_sys_bind(long fd, long sockaddr, long addrlen);`
- `net_sys_listen` (function) `headers/net.h:166` `long net_sys_listen(long fd, long backlog);`
- `net_sys_accept` (function) `headers/net.h:167` `long net_sys_accept(long fd, long sockaddr, long addrlen);`
- `net_sys_sendto` (function) `headers/net.h:168` `long net_sys_sendto(long fd, long buf, long len, long flags, long to, long tolen);`
- `net_sys_recvfrom` (function) `headers/net.h:169` `long net_sys_recvfrom(long fd, long buf, long len, long flags, long from, long fromlen);`
- `net_sys_shutdown` (function) `headers/net.h:170` `long net_sys_shutdown(long fd, long how);`
- `net_sys_close` (function) `headers/net.h:171` `long net_sys_close(long fd);`
- `net_sys_poll` (function) `headers/net.h:172` `long net_sys_poll(long fds, long nfds, long timeout_ms);`
- `net_sys_dns` (function) `headers/net.h:173` `long net_sys_dns(long host);`
- `net_time_ms` (function) `headers/net.h:176` `unsigned long net_time_ms(void);` -- /* Linux syscall ABI (sockaddr_in layout matches Linux) long net_sys_socket(long a1, long a2, long a3); long...
- `net_rx_handle_frame` (function) `headers/net.h:180` `void net_rx_handle_frame(const unsigned char *frame, unsigned len);` -- Demux entry point the rtl8139 driver (rtl8139.c) calls for every * frame drained from the RX ring; lives in net.c.
- `stack` (function) `headers/net.h:183` `* the stack (dropped fragments);`
- `tls_free_fd` (function) `headers/net.h:191` `void tls_free_fd(int fd);` -- TLS sessions attached to socket fds (tls.c); net_sys_close frees them.

## headers/net/net_config.h
Imported by: `arch/arm64/main.c`, `kernel.c`, `kernel/settings.c`, `kernel/shell.c`, `net/net.c`, `net/net_config.c`
- `net_config_update` (function) `headers/net/net_config.h:23` `void net_config_update(int boot);` -- Docstring: Get or renew the address when it is time to. boot allows more attempts.
- `net_config_renew` (function) `headers/net/net_config.h:25` `int net_config_renew(void);` -- Docstring: Get or renew the address when it is time to. boot allows more attempts.
- `net_config_waiting` (function) `headers/net/net_config.h:27` `int net_config_waiting(void);` -- Docstring: Get or renew the address when it is time to. boot allows more attempts.
- `net_config_rx` (function) `headers/net/net_config.h:28` `void net_config_rx(const unsigned char *data, unsigned len);`
- `net_config_prefer_dns` (function) `headers/net/net_config.h:30` `void net_config_prefer_dns(const unsigned char ip[4]);` -- Docstring: Get or renew the address when it is time to. boot allows more attempts.
- `net_config_dns` (function) `headers/net/net_config.h:32` `const unsigned char *net_config_dns(void);` -- Docstring: Get or renew the address when it is time to. boot allows more attempts.
- `connected` (function) `headers/net/net_config.h:36` `* cable is connected (yes when the card cannot tell);`
- `net_link_mac` (function) `headers/net/net_config.h:37` `const unsigned char *net_link_mac(void);` -- Docstring: Provided by net.c: this machine's Ethernet address, 0 without a network card; send a frame; take received...
- `net_link_send` (function) `headers/net/net_config.h:38` `int net_link_send(const unsigned char *frame, unsigned len);`
- `net_link_poll` (function) `headers/net/net_config.h:39` `void net_link_poll(void);`
- `net_link_up` (function) `headers/net/net_config.h:40` `int net_link_up(void);`
- `net_link_forget` (function) `headers/net/net_config.h:41` `void net_link_forget(void);`
- `net_checksum` (function) `headers/net/net_config.h:43` `unsigned short net_checksum(const void *data, unsigned len);` -- Docstring: Provided by net.c: this machine's Ethernet address, 0 without a network card; send a frame; take received...

## headers/net/rtl8139.h
Depends on: `headers/net.h`
Imported by: `net/net.c`, `net/rtl8139.c`
- `rtl_present` (function) `headers/net/rtl8139.h:18` `int rtl_present(void);` -- rtl8139 NIC driver interface.
- `rtl_init` (function) `headers/net/rtl8139.h:21` `void rtl_init(void);` -- This header is the boundary between the polled rtl8139 driver (rtl8139.c) and the protocol stack (net.c).
- `rtl_send` (function) `headers/net/rtl8139.h:25` `int rtl_send(const unsigned char *frame, unsigned len);` -- Transmit one raw Ethernet frame.
- `net_rx_handle_frame` (function) `headers/net/rtl8139.h:28` `* net_rx_handle_frame (the protocol demux in net.c). */ void rtl_poll(void);`
- `rtl_get_mac` (function) `headers/net/rtl8139.h:32` `void rtl_get_mac(unsigned char out[NET_ETH_ALEN]);` -- Drain the RX ring once; every received frame is handed to * net_rx_handle_frame (the protocol demux in net.c). void...
- `rtl_iobase` (function) `headers/net/rtl8139.h:35` `unsigned short rtl_iobase(void);` -- Drain the RX ring once; every received frame is handed to * net_rx_handle_frame (the protocol demux in net.c). void...
- `rtl_counters` (function) `headers/net/rtl8139.h:38` `void rtl_counters(unsigned int *tx_frames, unsigned int *rx_frames);` -- Drain the RX ring once; every received frame is handed to * net_rx_handle_frame (the protocol demux in net.c). void...

## headers/panic.h
Imported by: `kernel/panic.c`, `tests/test_panic.c`
- `panic_hex_str` (function) `headers/panic.h:28` `static inline int panic_hex_str(char *buf, int cap, unsigned long v, int digits)` -- Docstring: Format an unsigned long as fixed-width lowercase hex into buf, writing exactly digits characters plus a...
- `panic_backtrace` (function) `headers/panic.h:51` `static inline int panic_backtrace(unsigned long rbp, panic_valid_fn valid,
        unsigned long ...` -- Docstring: Walk up to max frame pointers from rbp, storing each frame's return address (*(rbp+8)) into out.

## headers/pcache.h
Imported by: `arch/arm64/main.c`, `fs/minifs.c`, `fs/pcache.c`, `kernel.c`, `kernel/loader.c`, `kernel/mm/paging.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`, `tests/test_pcache.c`
- `pcache_init` (function) `headers/pcache.h:28` `void pcache_init(void);` -- Docstring: Allocate the page pool; disabled (all calls fail closed) when the heap cannot spare it, exactly like the...
- `pcache_lookup` (function) `headers/pcache.h:32` `int pcache_lookup(int ino, unsigned index);` -- Docstring: Find a cached page without reserving.
- `pcache_get` (function) `headers/pcache.h:42` `int pcache_get(int ino, unsigned index, int *is_new);` -- Docstring: Get a page, pinned with one ref.
- `pcache_publish` (function) `headers/pcache.h:51` `int pcache_publish(int ino, unsigned index, const unsigned char *data);` -- Docstring: Publish a privately filled page into the cache atomically.
- `pcache_put` (function) `headers/pcache.h:55` `void pcache_put(int slot);` -- Docstring: Drop one ref taken by get.
- `pcache_ref` (function) `headers/pcache.h:61` `int pcache_ref(int ino, unsigned index);` -- Docstring: Take one more ref on a cached page without allocating.
- `pcache_unmap` (function) `headers/pcache.h:69` `void pcache_unmap(int ino, unsigned index);` -- Docstring: Drop the ref a mapping holds on one cached page.
- `match` (function) `headers/pcache.h:75` `* a phys match (owned, ref dropped unless already zero), 0 * otherwise. */ int pcache_put_if(int ino, unsigned...`
- `pcache_ref_if` (function) `headers/pcache.h:83` `int pcache_ref_if(int ino, unsigned index, unsigned long phys);` -- Docstring: Take one more ref only when the cached page is the exact phys the caller shares.
- `pcache_owns_phys` (function) `headers/pcache.h:88` `int pcache_owns_phys(unsigned long phys);` -- Docstring: True when phys is a cache pool page.
- `pcache_data` (function) `headers/pcache.h:93` `unsigned char *pcache_data(int slot);` -- Docstring: Page data for a slot from get/lookup, 0 on a bad slot.
- `pcache_mark_dirty` (function) `headers/pcache.h:98` `void pcache_mark_dirty(int slot);` -- Docstring: Mark a pinned page dirty.
- `pcache_invalidate_ino` (function) `headers/pcache.h:102` `void pcache_invalidate_ino(int ino);` -- Docstring: Drop every page of an inode (truncate/unlink). * Dirty pages drop with them until slice 3 teaches writeback.
- `pcache_stats` (function) `headers/pcache.h:106` `void pcache_stats(unsigned long *pages_out, unsigned long *hits_out, unsigned long *miss_out, unsigned long...` -- Docstring: Snapshot for the mem builtin and BDD: live pages, * cumulative hits/misses/evictions, dirty count.

## headers/pcm2.h
Imported by: `arch/arm64/absent.c`, `drivers/pcm2.c`, `drivers/sb16.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `pcm2_active` (function) `headers/pcm2.h:77` `int pcm2_active(void);`
- `pcm2_open` (function) `headers/pcm2.h:78` `int pcm2_open(unsigned flags, int owner);`
- `pcm2_write` (function) `headers/pcm2.h:79` `int pcm2_write(const unsigned char *user, unsigned len, int owner);`
- `pcm2_close` (function) `headers/pcm2.h:80` `void pcm2_close(int owner);`
- `pcm2_irq` (function) `headers/pcm2.h:81` `void pcm2_irq(void);`
- `pcm2_poll` (function) `headers/pcm2.h:82` `void pcm2_poll(void);`
- `pcm2_counters` (function) `headers/pcm2.h:83` `void pcm2_counters(pcm2_counters_t *out);`

## headers/pcm_ring.h
Imported by: `drivers/pcm2.c`, `tests/test_pcm.c`
- `pcm_ring_init` (function) `headers/pcm_ring.h:36` `static inline void pcm_ring_init(pcm_ring_t *r, unsigned char *buf,
                             ...`
- `pcm_ring_used` (function) `headers/pcm_ring.h:47` `static inline unsigned pcm_ring_used(const pcm_ring_t *r)`
- `pcm_ring_free` (function) `headers/pcm_ring.h:51` `static inline unsigned pcm_ring_free(const pcm_ring_t *r)`
- `pcm_ring_write` (function) `headers/pcm_ring.h:55` `static inline unsigned pcm_ring_write(pcm_ring_t *r, const unsigned char *src,
                  ...`
- `pcm_ring_read` (function) `headers/pcm_ring.h:76` `static inline unsigned pcm_ring_read(pcm_ring_t *r, unsigned char *dst,
                         ...`

## headers/pcspk.h
Imported by: `drivers/pcspk.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `pcspk_init` (function) `headers/pcspk.h:8` `void pcspk_init(void);`
- `pcspk_tone` (function) `headers/pcspk.h:9` `void pcspk_tone(unsigned freq);`
- `pcspk_off` (function) `headers/pcspk.h:10` `void pcspk_off(void);`
- `pcspk_set_volume` (function) `headers/pcspk.h:11` `void pcspk_set_volume(unsigned volume);`
- `pcspk_get_volume` (function) `headers/pcspk.h:12` `unsigned pcspk_get_volume(void);`

## headers/percpu_rq.h
Depends on: `headers/sched.h`, `headers/spinlock.h`
Imported by: `kernel/percpu_rq.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`, `tests/test_percpu_rq.c`
- `rq_init` (function) `headers/percpu_rq.h:63` `void rq_init(void);`
- `rq_enqueue` (function) `headers/percpu_rq.h:64` `void rq_enqueue(int cpu, int pid);`
- `rq_pop_local` (function) `headers/percpu_rq.h:65` `int rq_pop_local(int cpu);`
- `rq_steal_once` (function) `headers/percpu_rq.h:66` `int rq_steal_once(int self_cpu, int *from_cpu);`
- `rq_empty` (function) `headers/percpu_rq.h:67` `int rq_empty(int cpu);`
- `rq_should_rescan` (function) `headers/percpu_rq.h:68` `int rq_should_rescan(int cpu);`
- `rq_note_poll` (function) `headers/percpu_rq.h:69` `void rq_note_poll(int cpu);`
- `rq_stats` (function) `headers/percpu_rq.h:70` `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals, unsigned long *drops);`
- `sched_pick_allows` (function) `headers/percpu_rq.h:82` `static inline int sched_pick_allows(int filter, int is_vm)` -- Docstring: 1 when a filter admits an entity; is_vm is nonzero for a * CLONE_VM thread.

## headers/perm.h
Imported by: `fs/kfile.c`, `fs/minifs.c`, `fs/vfs.c`, `kernel/perm.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `tests/test_perm.c`
- `decision` (function) `headers/perm.h:6` `* * The VFS and the syscall handlers share this decision (docs/spec/ * users.md): owner, group, other, root bypass...`
- `perm_check_groups` (function) `headers/perm.h:29` `int perm_check_groups(unsigned short mode, uint32_t file_uid, uint32_t file_gid, uint32_t uid, uint32_t gid, const...`

## headers/pipe.h
Imported by: `headers/kernel.h`, `kernel/console_in.c`, `kernel/pty.c`, `tests/test_pipe.c`
- `ends` (function) `headers/pipe.h:4` `* * Single source of truth for the pipe byte ring shared by the kernel * pipe ends (fs/kfile.c), the pipe/dup/dup2...`
- `pipe_ring_init` (function) `headers/pipe.h:47` `static inline int pipe_ring_init(pipe_ring_t *r, unsigned char *buf,
        unsigned cap)` -- Docstring: Bind a caller-owned buffer to a ring.
- `pipe_ring_avail` (function) `headers/pipe.h:64` `static inline unsigned pipe_ring_avail(const pipe_ring_t *r)` -- return PIPE_ERR_BOUND; if (cap == 0u || cap > PIPE_CAP_MAX) return PIPE_ERR_BOUND; r->buf = buf; r->cap = cap...
- `pipe_ring_space` (function) `headers/pipe.h:71` `static inline unsigned pipe_ring_space(const pipe_ring_t *r)` -- r->count = 0u; r->wopen = 1; r->ropen = 1; return 0; } /** Docstring: Bytes available to read.
- `pipe_ring_write` (function) `headers/pipe.h:79` `static inline unsigned pipe_ring_write(pipe_ring_t *r,
        const unsigned char *src, unsigned...` -- Docstring: Append up to len bytes, return bytes stored.
- `pipe_ring_close_writer` (function) `headers/pipe.h:118` `static inline int pipe_ring_close_writer(pipe_ring_t *r)` -- Docstring: Mark the writer closed.
- `pipe_ring_close_reader` (function) `headers/pipe.h:128` `static inline int pipe_ring_close_reader(pipe_ring_t *r)` -- Docstring: Mark the reader closed.
- `pipe_ring_ropen` (function) `headers/pipe.h:135` `static inline int pipe_ring_ropen(const pipe_ring_t *r)` -- Docstring: Mark the reader closed.
- `pipe_ring_stat` (function) `headers/pipe.h:140` `static inline int pipe_ring_stat(const pipe_ring_t *r, pipe_cfg_t *out)` -- Docstring: Snapshot ring geometry into a caller struct.

## headers/proc_sec.h
Imported by: `arch/arm64/clone.c`, `arch/arm64/linux_sys.c`, `arch/arm64/task.c`, `kernel/exec.c`, `kernel/proc_sec.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`, `kernel/syscalls_proc.c`
- `proc_sec_inherit` (function) `headers/proc_sec.h:23` `void proc_sec_inherit(int child, int parent);` -- Exit code of a process or thread a filter kills: a death by SIGSYS (31), recorded negative like every MiniOS signal...
- `proc_sec_release` (function) `headers/proc_sec.h:24` `void proc_sec_release(int pid);`
- `proc_sec_exec` (function) `headers/proc_sec.h:25` `void proc_sec_exec(int pid);`
- `proc_sec_set_exe` (function) `headers/proc_sec.h:26` `void proc_sec_set_exe(int pid, const char *resolved);`
- `proc_sec_exe` (function) `headers/proc_sec.h:28` `const char *proc_sec_exe(int pid);` -- Exit code of a process or thread a filter kills: a death by SIGSYS (31), recorded negative like every MiniOS signal...
- `it` (function) `headers/proc_sec.h:31` `* the syscall must answer in *ret when a filter decided it (ERRNO, TRACE, * USER_NOTIF);`
- `proc_sec_filter` (function) `headers/proc_sec.h:34` `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret);` -- Run the caller's filters for syscall n.
- `proc_sec_prctl` (function) `headers/proc_sec.h:36` `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5);`
- `proc_sec_seccomp` (function) `headers/proc_sec.h:37` `long proc_sec_seccomp(long op, long flags, long uargs);`

## headers/pty.h
Imported by: `fs/kfile.c`, `kernel.c`, `kernel/kfd_io.c`, `kernel/pty.c`, `kernel/syscalls.c`
- `pty_init` (function) `headers/pty.h:41` `void pty_init(void);` -- /** Docstring: Master device path. #define PTY_PATH_MASTER "/dev/ptmx" /** Docstring: Slave device path prefix...
- `pty_kfopen` (function) `headers/pty.h:46` `int pty_kfopen(const char *path, struct kfile **out);` -- Docstring: Open hook for kfopen.
- `pty_is_pty` (function) `headers/pty.h:49` `int pty_is_pty(const struct kfile *f);` -- Docstring: Open hook for kfopen.
- `pty_is_master` (function) `headers/pty.h:52` `int pty_is_master(const struct kfile *f);` -- Docstring: Open hook for kfopen.
- `pty_read` (function) `headers/pty.h:59` `unsigned long pty_read(struct kfile *f, void *buf, unsigned long n);` -- Docstring: Read from a pty end.
- `fits` (function) `headers/pty.h:64` `* in which case it stores what fits (0 with kerrno EAGAIN, or EPIPE when * the peer end is closed). */ unsigned long...`
- `pty_poll` (function) `headers/pty.h:70` `int pty_poll(struct kfile *f);` -- Docstring: poll(2) revents for a pty end: POLLIN when readable, * POLLOUT when writable, POLLHUP once the peer end...
- `needs` (function) `headers/pty.h:74` `* the master requests a multiplexer needs (TIOCGPTN, TIOCSPTLCK, * TIOCGWINSZ, FIONREAD). Returns 0, or a negative...`
- `pty_readable` (function) `headers/pty.h:79` `int pty_readable(const struct kfile *f);` -- Docstring: ioctl on a pty end, the terminal requests a slave answers (TCGETS/TCSETS/TCSETSF, TIOCGWINSZ/TIOCSWINSZ...
- `pty_at_eof` (function) `headers/pty.h:85` `int pty_at_eof(const struct kfile *f);` -- Docstring: 1 when a read would report end of file (no more bytes can ever arrive): the peer end is closed and the...
- `pty_release` (function) `headers/pty.h:88` `void pty_release(struct kfile *f);` -- Docstring: 1 when a read would report end of file (no more bytes can ever arrive): the peer end is closed and the...

## headers/qga.h
Imported by: `qga.c`
- `qga_init` (function) `headers/qga.h:48` `void qga_init(void);`
- `qga_poll` (function) `headers/qga.h:49` `void qga_poll(void);`

## headers/randmix.h
Imported by: `arch/arm64/user.c`, `kernel/syscalls.c`, `net/net_config.c`, `tests/test_randmix.c`
- `source` (function) `headers/randmix.h:11` `* source (all-zero seed) still walks, because the increment is inside
 * the mixer, not in the ca...`

## headers/rcu.h
Depends on: `headers/sched.h`, `headers/spinlock.h`
Imported by: `kernel/rcu.c`, `kernel/sched.c`, `kernel/syscalls.c`, `tests/test_rcu.c`
- `retirement` (function) `headers/rcu.h:30` `* retirement (the writer keeps ownership) instead of dropping the free. * Callbacks run in tick context with...`
- `rcu_init` (function) `headers/rcu.h:51` `void rcu_init(void);`
- `rcu_read_lock` (function) `headers/rcu.h:52` `void rcu_read_lock(void);`
- `rcu_read_unlock` (function) `headers/rcu.h:53` `void rcu_read_unlock(void);`
- `rcu_deref` (function) `headers/rcu.h:54` `void *rcu_deref(void *volatile *pp);`
- `rcu_publish` (function) `headers/rcu.h:55` `void rcu_publish(void *volatile *pp, void *v);`
- `rcu_call` (function) `headers/rcu.h:56` `long rcu_call(rcu_cb_t fn, void *arg);`
- `rcu_note_tick` (function) `headers/rcu.h:57` `void rcu_note_tick(int cpu);`
- `rcu_note_idle` (function) `headers/rcu.h:58` `void rcu_note_idle(int cpu);`
- `rcu_poll` (function) `headers/rcu.h:59` `void rcu_poll(void);`
- `rcu_synchronize` (function) `headers/rcu.h:60` `long rcu_synchronize(void);`

## headers/rtc.h
Imported by: `arch/arm64/platform.c`, `drivers/rtc.c`, `kernel/minifetch.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/syscalls.c`, `qga.c`, `tests/test_rtc.c`
- `rtc_read_tod` (function) `headers/rtc.h:4` `int rtc_read_tod(int *hour, int *min, int *sec);`
- `rtc_read_date` (function) `headers/rtc.h:11` `int rtc_read_date(int *year, int *mon, int *day);` -- Calendar date from the CMOS RTC (registers 0x07-0x09).
- `suite` (function) `headers/rtc.h:15` `* host suite (tests/test_rtc.c);`
- `rtc_days_from_civil` (function) `headers/rtc.h:18` `static inline long rtc_days_from_civil(long y, long m, long d)` -- Days since 1970-01-01 for a civil date (Howard Hinnant's algorithm, pure integer arithmetic, no tables).
- `rtc_civil_from_days` (function) `headers/rtc.h:30` `static inline void rtc_civil_from_days(long days, int *y, int *m, int *d)` -- window and far beyond.
- `rtc_wall_seconds` (function) `headers/rtc.h:43` `int rtc_wall_seconds(unsigned long *out);` -- Wall-clock seconds since the Unix epoch from one RTC snapshot.

## headers/sb16.h
Imported by: `arch/arm64/absent.c`, `drivers/pcm2.c`, `drivers/sb16.c`, `kernel.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `sb16_init` (function) `headers/sb16.h:65` `int sb16_init(void);`
- `sb16_present` (function) `headers/sb16.h:66` `int sb16_present(void);`
- `sb16_tone` (function) `headers/sb16.h:67` `void sb16_tone(unsigned freq);`
- `sb16_irq` (function) `headers/sb16.h:68` `void sb16_irq(void);`
- `sb16_poll` (function) `headers/sb16.h:69` `void sb16_poll(void);`
- `sb16_pcm_open` (function) `headers/sb16.h:73` `void sb16_pcm_open(void);` -- Legacy single-stream API (maps to mixer stream 0: pcm_open allocates it, * pcm_submit forwards into it, pcm_close...
- `sb16_pcm_submit` (function) `headers/sb16.h:74` `int sb16_pcm_submit(const unsigned char *pcm, unsigned len);`
- `sb16_pcm_close` (function) `headers/sb16.h:75` `void sb16_pcm_close(void);`
- `sb16_pump` (function) `headers/sb16.h:76` `void sb16_pump(void);`
- `sb16_stream_open` (function) `headers/sb16.h:79` `int sb16_stream_open(void);` -- Legacy single-stream API (maps to mixer stream 0: pcm_open allocates it, * pcm_submit forwards into it, pcm_close...
- `sb16_stream_close` (function) `headers/sb16.h:80` `void sb16_stream_close(int id);`
- `sb16_stream_submit` (function) `headers/sb16.h:81` `int sb16_stream_submit(int id, const unsigned char *pcm, unsigned len);`
- `sb16_stream_volume` (function) `headers/sb16.h:82` `void sb16_stream_volume(int id, unsigned char vol);`
- `sb16_stream_count` (function) `headers/sb16.h:83` `int sb16_stream_count(void);`
- `sb16_ring_free` (function) `headers/sb16.h:85` `unsigned sb16_ring_free(void);`
- `sb16_mode_active` (function) `headers/sb16.h:86` `int sb16_mode_active(void);`
- `sb16_legacy_busy` (function) `headers/sb16.h:91` `int sb16_legacy_busy(void);` -- True while the legacy engine audibly owns the DSP (PCM stream open or a tone sounding). pcm2_open consults it for...
- `sb16_counters` (function) `headers/sb16.h:93` `void sb16_counters(sb16_counters_t *out);`

## headers/sched.h
Depends on: `headers/cred.h`, `headers/spinlock.h`, `headers/vma.h`
Imported by: `arch/arm64/linux_sys.c`, `arch/arm64/main.c`, `arch/arm64/platform.c`, `arch/arm64/process.c`, `arch/arm64/task.h`, `arch/arm64/user.c`, `drivers/intel_nic.c`, `drivers/kbd.c`, `drivers/pcm2.c`, `fs/minifs.c`, `headers/futex.h`, `headers/percpu_rq.h`, `headers/rcu.h`, `headers/spawn.h`, `headers/sync.h`, `kernel.c`, `kernel/console.c`, `kernel/exec.c`, `kernel/kfd_io.c`, `kernel/loader.c`, `kernel/minifetch.c`, `kernel/mm.c`, `kernel/mm/cow.c`, `kernel/mm/tlb.c`, `kernel/panic.c`, `kernel/proc_sec.c`, `kernel/pty.c`, `kernel/sched.c`, `kernel/serial.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/signal.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `kernel/syscalls_proc.c`, `kernel/vga_fb.c`, `net/net.c`, `net/rtl8139.c`, `progs/src/lxabi.c`, `smp.c`
- `group` (function) `headers/sched.h:117` `* process is its own group (tgid == pid);`
- `entry` (function) `headers/sched.h:167` `* private view with one KFILE ref per live entry (0 on OOM), release * drops the view at reap, cloexec closes marked...`
- `kfd_view_copy` (function) `headers/sched.h:170` `int kfd_view_copy(proc_t *child, proc_t *parent);`
- `kfd_view_release` (function) `headers/sched.h:171` `void kfd_view_release(proc_t *p);`
- `cred_group_apply` (function) `headers/sched.h:176` `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t *old_id);` -- Thread-group credentials: a transition is applied to every live slot of the caller's group under sched_lock (0 or...
- `cred_group_setgroups` (function) `headers/sched.h:178` `int cred_group_setgroups(uint32_t n, const uint32_t *list);`
- `cred_group_get` (function) `headers/sched.h:179` `void cred_group_get(cred_t *out);`
- `kfd_view_cloexec` (function) `headers/sched.h:180` `void kfd_view_cloexec(void);`
- `kfd_view_root` (function) `headers/sched.h:181` `kfd_view_t *kfd_view_root(void);`
- `bytes` (function) `headers/sched.h:213` `* RLIM_AS total user bytes (brk growth + mmap) beyond the load base * RLIM_CPU timer ticks of CPU time, then...`
- `first` (function) `headers/sched.h:272` `* address first (SYSCALL_FRAME_WORDS in syscall_asm.h). It ends exactly at * the saved top (sc_top_save[pid]);`
- `syscall_frame_current` (function) `headers/sched.h:285` `const syscall_frame_t *syscall_frame_current(void);` -- The frame syscall_entry.S builds on the per-proc kernel stack, lowest address first (SYSCALL_FRAME_WORDS in...
- `sched_idle_on_kernel_cr3` (function) `headers/sched.h:397` `int sched_idle_on_kernel_cr3(int cpu);` -- 1 when cpu's idle context is parked on the kernel page tables, never on * a process's (whose tables are freed when...
- `sched_init` (function) `headers/sched.h:417` `void sched_init(void);` -- Per-CPU TSS selectors: slot 5 + 2*cpu in the runtime GDT (each TSS descriptor occupies two 8-byte slots).
- `kstack_report` (function) `headers/sched.h:418` `void kstack_report(void);`
- `schedtop_report` (function) `headers/sched.h:419` `void schedtop_report(void);`
- `irqstat_report` (function) `headers/sched.h:420` `void irqstat_report(void);`
- `gdb_regs_report` (function) `headers/sched.h:421` `void gdb_regs_report(int pid);`
- `gdb_dump_report` (function) `headers/sched.h:422` `void gdb_dump_report(unsigned long addr, unsigned long len);`
- `tss_init_ap` (function) `headers/sched.h:426` `void tss_init_ap(int cpu);`
- `smp_ap_idle_loop` (function) `headers/sched.h:427` `void smp_ap_idle_loop(void);`
- `proc_create` (function) `headers/sched.h:428` `int proc_create(const char *name, int parent_pid);`
- `proc_get` (function) `headers/sched.h:429` `proc_t *proc_get(int pid);`
- `schedule` (function) `headers/sched.h:430` `void schedule(void);`
- `sched_set_nice` (function) `headers/sched.h:431` `int sched_set_nice(int pid, int nice);`
- `seccomp_deny_one` (function) `headers/sched.h:432` `int seccomp_deny_one(int pid, int n);`
- `seccomp_allow_one` (function) `headers/sched.h:433` `int seccomp_allow_one(int pid, int n);`
- `seccomp_denied` (function) `headers/sched.h:434` `int seccomp_denied(int pid, int n);`
- `rlimit_cpu_exceeded` (function) `headers/sched.h:435` `int rlimit_cpu_exceeded(int pid);`
- `rlimit_cpu_tick` (function) `headers/sched.h:436` `void rlimit_cpu_tick(int pid);`
- `switch_to` (function) `headers/sched.h:437` `void switch_to(proc_t *prev, proc_t *next);`
- `switch_to_notrap` (function) `headers/sched.h:438` `void switch_to_notrap(proc_t *prev, proc_t *next);`
- `switch_save_only` (function) `headers/sched.h:439` `void switch_save_only(proc_t *prev);`
- `resume_iretq` (function) `headers/sched.h:446` `void resume_iretq(void);`
- `yield` (function) `headers/sched.h:447` `void yield(void);`
- `do_exit` (function) `headers/sched.h:448` `void do_exit(int code);`
- `do_clone` (function) `headers/sched.h:449` `long do_clone(long flags, long newsp);`
- `do_fork` (function) `headers/sched.h:450` `long do_fork(void);`
- `do_fork_ex` (function) `headers/sched.h:451` `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid);`
- `do_linux_clone` (function) `headers/sched.h:452` `long do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid, unsigned long ctid, unsigned long...`
- `do_group_exit` (function) `headers/sched.h:454` `void do_group_exit(int code);`
- `mm_view_claim_current` (function) `headers/sched.h:455` `void mm_view_claim_current(void);`
- `do_kill_code` (function) `headers/sched.h:456` `int do_kill_code(int pid, int code);`
- `sigstate_fork` (function) `headers/sched.h:459` `struct sigstate *sigstate_fork(struct sigstate *parent);` -- Signals (kernel/signal.c): lifecycle of the per-process state and the * delivery hook the syscall return path calls.
- `sigstate_share` (function) `headers/sched.h:460` `struct sigstate *sigstate_share(struct sigstate *parent);`
- `sigstate_release` (function) `headers/sched.h:461` `void sigstate_release(struct sigstate *st);`
- `sigstate_exec` (function) `headers/sched.h:462` `void sigstate_exec(struct sigstate *st);`
- `signal_send` (function) `headers/sched.h:463` `int signal_send(int pid, int sig);`
- `signal_send_pgrp` (function) `headers/sched.h:464` `int signal_send_pgrp(int pgid, int sig);`
- `signal_pending_current` (function) `headers/sched.h:465` `int signal_pending_current(void);`
- `signal_notify_locked` (function) `headers/sched.h:466` `void signal_notify_locked(proc_t *parent, int sig);`
- `signal_deliver_at_return` (function) `headers/sched.h:467` `void signal_deliver_at_return(void);`
- `sys_linux_sigaction` (function) `headers/sched.h:468` `long sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_sigprocmask` (function) `headers/sched.h:469` `long sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6);`
- `sys_linux_sigreturn` (function) `headers/sched.h:470` `long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6);`
- `fork_child_settid` (function) `headers/sched.h:473` `void fork_child_settid(void);` -- struct sigstate *sigstate_fork(struct sigstate *parent); struct sigstate *sigstate_share(struct sigstate *parent)...
- `aslr_stack_bytes` (function) `headers/sched.h:483` `unsigned long aslr_stack_bytes(void);` -- ASLR jitter, fresh per exec (TSC + ticks + per-exec counter, never zero for stack/brk so consecutive execs differ...
- `aslr_brk_pages` (function) `headers/sched.h:484` `unsigned long aslr_brk_pages(void);`
- `aslr_mmap_pages` (function) `headers/sched.h:485` `unsigned long aslr_mmap_pages(void);`
- `aslr_dyn_base` (function) `headers/sched.h:486` `unsigned long aslr_dyn_base(void);`
- `failure` (function) `headers/sched.h:491` `* failure (negative errno);`
- `do_execve` (function) `headers/sched.h:492` `long do_execve(char *kpath, int kargc, char **kargv);` -- do_execve() - replace the caller's image with a fresh ET_EXEC/ET_DYN program (kernel/sched.c).
- `do_thread_spawn` (function) `headers/sched.h:493` `long do_thread_spawn(unsigned long fn, unsigned long stack, unsigned long arg);`
- `do_waitpid` (function) `headers/sched.h:495` `int do_waitpid(int pid);`
- `do_waitpid_nb` (function) `headers/sched.h:496` `int do_waitpid_nb(int pid);`
- `shell_reap_nb` (function) `headers/sched.h:497` `int shell_reap_nb(int *pid_out, int *code_out);`
- `shell_reap_one` (function) `headers/sched.h:498` `int shell_reap_one(int pid, int *code_out);`
- `shell_nchildren` (function) `headers/sched.h:499` `int shell_nchildren(void);`
- `do_waitpid_linux` (function) `headers/sched.h:511` `int do_waitpid_linux(int pid, int options, int *found, int *kind);` -- int      shell_reap_nb(int *pid_out, int *code_out); int      shell_reap_one(int pid, int *code_out); int...
- `do_kill` (function) `headers/sched.h:512` `int do_kill(int pid);`
- `do_getpgid` (function) `headers/sched.h:517` `int do_getpgid(int pid);` -- Process groups and sessions (POSIX job control): 0 means the caller for the pid argument and "the target's own pid"...
- `do_setpgid` (function) `headers/sched.h:518` `int do_setpgid(int pid, int pgid);`
- `do_setsid` (function) `headers/sched.h:519` `int do_setsid(void);`
- `do_getsid` (function) `headers/sched.h:520` `int do_getsid(int pid);`
- `timer_tick` (function) `headers/sched.h:521` `void timer_tick(void);`
- `pt_clone_user` (function) `headers/sched.h:524` `uint64_t pt_clone_user(uint64_t parent_cr3);` -- Process groups and sessions (POSIX job control): 0 means the caller for the pid argument and "the target's own pid"...
- `pt_free_user` (function) `headers/sched.h:525` `void pt_free_user(uint64_t cr3);`
- `caller` (function) `headers/sched.h:530` `* caller (shell mrun) reaps it with do_waitpid. Returns pid or -1. * Programs using mmap/VMA or expecting a shared...`

## headers/seccomp_bpf.h
Imported by: `kernel/proc_sec.c`, `kernel/seccomp_bpf.c`, `tests/test_seccomp_bpf.c`
- `sbpf_check` (function) `headers/seccomp_bpf.h:96` `int sbpf_check(const sbpf_insn *prog, unsigned len, unsigned short *scratch);` -- Validate a program before it ever runs: 1..SBPF_MAX_INSNS instructions, only the opcodes Linux accepts for seccomp...
- `sbpf_run` (function) `headers/seccomp_bpf.h:101` `unsigned int sbpf_run(const sbpf_insn *prog, unsigned len, const sbpf_data *d);` -- Run a program sbpf_check accepted over one syscall's data; returns the 32-bit action.
- `sbpf_action_rank` (function) `headers/seccomp_bpf.h:105` `int sbpf_action_rank(unsigned int action);` -- Restrictiveness rank of an action (0 = most restrictive): the order * stacked filters are combined in.

## headers/select_map.h
Imported by: `arch/arm64/linux_sys.c`, `kernel/select.c`, `tests/test_select_map.c`
- `select_fd_isset` (function) `headers/select_map.h:37` `static inline int select_fd_isset(const unsigned char *set, int fd)`
- `select_fd_put` (function) `headers/select_map.h:41` `static inline void select_fd_put(unsigned char *set, int fd)`
- `select_poll_count` (function) `headers/select_map.h:46` `static inline unsigned select_poll_count(const unsigned char *r,
                                ...` -- int fd; short events; short revents; } select_pollfd_t; static inline int select_fd_isset(const unsigned char *set...
- `select_poll_build` (function) `headers/select_map.h:66` `static inline unsigned select_poll_build(select_pollfd_t *pfd,
                                  ...` -- Docstring: Build the pollfd array for the fds the sets request.
- `select_poll_result` (function) `headers/select_map.h:95` `static inline unsigned select_poll_result(unsigned char *rout,
                                  ...` -- Docstring: Map poll revents into fresh result sets (Linux classes).
- `select_poll_badfd` (function) `headers/select_map.h:131` `static inline int select_poll_badfd(const select_pollfd_t *pfd,
                                 ...` -- (rv & (SELECT_POLLOUT | SELECT_POLLERR))) { select_fd_put(wout, fd); any = 1; } if (eout && select_fd_isset(ein, fd)...

## headers/settings.h
Imported by: `arch/arm64/devices.c`, `arch/arm64/main.c`, `drivers/usbhid.c`, `kernel.c`, `kernel/console_in.c`, `kernel/sched.c`, `kernel/settings.c`, `kernel/shell.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `kernel/vga_fb.c`
- `settings_init` (function) `headers/settings.h:16` `void settings_init(void);` -- Docstring: Load the saved file and apply every valid line.
- `settings_set` (function) `headers/settings.h:19` `int settings_set(const char *key, const char *value);` -- Docstring: Validate and apply one value.
- `settings_get` (function) `headers/settings.h:21` `int settings_get(int id, char *value);` -- Docstring: Validate and apply one value.
- `settings_poll` (function) `headers/settings.h:25` `void settings_poll(int now);` -- Docstring: Save when something changed since the last save.
- `settings_clock_text` (function) `headers/settings.h:30` `int settings_clock_text(char *out);` -- Docstring: The taskbar clock as chosen: its text (SETTINGS_CLOCK_MAX * bytes, 0 without a clock) and the most...
- `settings_clock_chars` (function) `headers/settings.h:31` `int settings_clock_chars(void);`
- `settings_pointer_buttons` (function) `headers/settings.h:34` `int settings_pointer_buttons(int buttons);` -- Docstring: Every mouse driver passes its buttons (bit 0 left, bit 1 right) * and wheel steps through these.
- `settings_pointer_wheel` (function) `headers/settings.h:35` `int settings_pointer_wheel(int ticks);`
- `settings_pointer_scale` (function) `headers/settings.h:38` `int settings_pointer_scale(int axis, int delta);` -- Docstring: Pixels for a raw movement; axis 0 is x, 1 is y.
- `spec` (function) `headers/settings.h:40` `* spec ("-" when empty), min, max, step, value. out holds SETTINGS_ROW_MAX * bytes. Returns the length, -2 past the...`

## headers/settings_model.h
Imported by: `arch/arm64/main.c`, `kernel/settings.c`, `kernel/syscalls.c`, `kernel/syscalls_desktop.c`, `kernel/vga_fb.c`, `tests/test_settings.c`
- `set_streq` (function) `headers/settings_model.h:66` `static inline int set_streq(const char *a, const char *b)`
- `set_find` (function) `headers/settings_model.h:72` `static inline int set_find(const char *key)` -- { "Sound", "volume", "Volume (%)", SET_INT, "", 0, 100, 5 }, { "Network", "name_server", "Name server (DNS)"...
- `set_parse_int` (function) `headers/settings_model.h:81` `static inline int set_parse_int(const char *s, int *out)` -- Docstring: Decimal with an optional sign, whole string, bounded so it * cannot overflow.
- `set_enum_word` (function) `headers/settings_model.h:95` `static inline int set_enum_word(const char *spec, int idx, char *out, int cap)` -- Docstring: Copy word idx of an "a|b|c" spec.
- `set_parse_size` (function) `headers/settings_model.h:108` `static inline int set_parse_size(const char *s, int *w, int *h)` -- the last one or when it does not fit. static inline int set_enum_word(const char *spec, int idx, char *out, int cap)...
- `set_name_ok` (function) `headers/settings_model.h:125` `static inline int set_name_ok(const char *s)` -- Docstring: A name setting never carries a path: letters, digits, dot, * dash and underscore, not starting with a dot.
- `set_parse_value` (function) `headers/settings_model.h:139` `static inline int set_parse_value(int id, const char *text, int *out)` -- Docstring: Validate text for a numeric kind and produce its value. * Returns 0 when it is out of range, unknown or...
- `set_format_value` (function) `headers/settings_model.h:165` `static inline void set_format_value(int id, int v, char *out)` -- Docstring: Text of a numeric kind's value, the inverse of * set_parse_value. out holds SET_VALUE_MAX bytes.
- `set_split_line` (function) `headers/settings_model.h:189` `static inline int set_split_line(char *line, char **key, char **value)` -- Docstring: Split a "key=value" configuration line in place.
- `set_shift_clock` (function) `headers/settings_model.h:206` `static inline int set_shift_clock(int *h, int *m, int offset)` -- Docstring: Move a wall-clock hour and minute by a signed number of minutes, wrapping around midnight.
- `set_month_days` (function) `headers/settings_model.h:215` `static inline int set_month_days(int year, int month)`
- `set_shift_date` (function) `headers/settings_model.h:222` `static inline void set_shift_date(int *year, int *month, int *day, int days)` -- while (t < 0) { t += 1440; days--; } while (t >= 1440) { t -= 1440; days++; } h = t / 60; m = t % 60; return days; }...
- `set_parse_address` (function) `headers/settings_model.h:234` `static inline int set_parse_address(const char *s, unsigned char out[4])` -- /** Docstring: Move a date to the day before, itself or the day after. static inline void set_shift_date(int *year...

## headers/shell.h
Depends on: `headers/cred.h`, `headers/kernel.h`, `headers/kernel/console_in.h`
Imported by: `kernel/editor.c`, `kernel/shell.c`, `kernel/syscalls.c`
- `shell_readline_buf` (function) `headers/shell.h:19` `void shell_readline_buf(char *buf, int size);` -- Read one line into buf with arrow-key editing; used by the built-in * editor to edit file text.
- `shell_parse` (function) `headers/shell.h:22` `int shell_parse(char *line, char **argv, int max_args);` -- Read one line into buf with arrow-key editing; used by the built-in * editor to edit file text. void...
- `shell_parse_long` (function) `headers/shell.h:30` `int shell_parse_long(const char *s, long *out);` -- Strict signed decimal parse for numeric shell/editor operands: an optional sign followed by at least one digit...
- `shell_parse_pid` (function) `headers/shell.h:35` `int shell_parse_pid(const char *s, int min_pid, int *out);` -- Bounded pid parse: strict shell_parse_long plus min_pid <= pid < MAX_PROCS.
- `shell_login_post` (function) `headers/shell.h:40` `int shell_login_post(const cred_t *c);` -- Post a login-session request the native shell picks up when it regains control: it swaps in c's identity until `exit`.
- `shell_cmd_sh` (function) `headers/shell.h:45` `int shell_cmd_sh(int argc, char **argv);` -- Execute a shell script: read `path` line by line, skip blanks and `#` comments, parse each line and dispatch it...

## headers/sign.h
Imported by: `kernel/ed25519.c`, `kernel/loader.c`, `tests/test_sign.c`
- `sign_pubkey` (function) `headers/sign.h:47` `static inline const unsigned char *sign_pubkey(unsigned id)` -- Docstring: Look up the trusted public key for a key id. * Answers 0 for unknown ids and for the unprovisioned slot.
- `ed_sha512_init` (function) `headers/sign.h:69` `void ed_sha512_init(ed_sha *c);`
- `ed_sha512_update` (function) `headers/sign.h:70` `void ed_sha512_update(ed_sha *c, const unsigned char *data, unsigned long len);`
- `ed_sha512_final` (function) `headers/sign.h:71` `void ed_sha512_final(ed_sha *c, unsigned char out[64]);`
- `ed25519_verify` (function) `headers/sign.h:75` `int ed25519_verify(const unsigned char sig[64], const unsigned char *msg, unsigned long msglen, const unsigned char...` -- Docstring: Verify an Ed25519 signature, 1 valid else 0. * See kernel/ed25519.c for the full contract.

## headers/smp.h
Depends on: `headers/spinlock.h`
Imported by: `kernel.c`, `kernel/mm/tlb.c`, `kernel/sched.c`, `kernel/shell.c`, `smp.c`
- `smp_init` (function) `headers/smp.h:41` `void smp_init(void);`
- `smp_ap_entry` (function) `headers/smp.h:42` `void smp_ap_entry(void);`
- `smp_ipi_broadcast` (function) `headers/smp.h:43` `void smp_ipi_broadcast(int vector);` -- PIT-anchored LAPIC calibration (ticks per 10 ms at divide-by-16).
- `smp_nmi_broadcast` (function) `headers/smp.h:44` `void smp_nmi_broadcast(void);` -- PIT-anchored LAPIC calibration (ticks per 10 ms at divide-by-16).

## headers/spawn.h
Depends on: `headers/kernel.h`, `headers/sched.h`, `headers/vma.h`
Imported by: `arch/arm64/process.c`, `arch/arm64/task.c`, `kernel/sched.c`, `kernel/shell.c`, `kernel/spawn.c`, `kernel/syscalls.c`, `progs/arm64/a64proc.c`
- `spawn_backup` (function) `headers/spawn.h:28` `int spawn_backup(spawn_ctx_t *ctx);` -- Docstring: Save the caller shared-window view into ctx.
- `spawn_restore` (function) `headers/spawn.h:31` `void spawn_restore(spawn_ctx_t *ctx);` -- Docstring: Save the caller shared-window view into ctx.
- `spawn_validate_argv` (function) `headers/spawn.h:34` `int spawn_validate_argv(int argc, const char **uargv);` -- Docstring: Save the caller shared-window view into ctx.
- `spawn_copy_argv` (function) `headers/spawn.h:39` `char **spawn_copy_argv(int argc, const char **uargv);` -- Docstring: Copy user argv into kernel memory, zero terminated.
- `spawn_free_argv` (function) `headers/spawn.h:42` `void spawn_free_argv(char **kargv, int argc);` -- Docstring: Copy user argv into kernel memory, zero terminated.
- `spawn_load_image` (function) `headers/spawn.h:45` `unsigned char *spawn_load_image(const char *resolved, unsigned *size_out);` -- Docstring: Copy user argv into kernel memory, zero terminated.
- `spawn_image_owner` (function) `headers/spawn.h:46` `int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid, uint32_t *mode);`
- `spawn_execute` (function) `headers/spawn.h:50` `int spawn_execute(const char *resolved, const char *redirect, unsigned char *data, unsigned data_size, int argc...` -- Docstring: Copy user argv into kernel memory, zero terminated.

## headers/spinlock.h
Depends on: `headers/arch/cpu_ops.h`
Imported by: `drivers/pcm2.c`, `headers/futex.h`, `headers/kernel.h`, `headers/percpu_rq.h`, `headers/rcu.h`, `headers/sched.h`, `headers/smp.h`, `headers/sync.h`, `kernel/mm/tlb.c`
- `spin_init` (function) `headers/spinlock.h:48` `static inline void spin_init(spinlock_t *lock)`
- `spin_save_irq` (function) `headers/spinlock.h:58` `static inline irqflags_t spin_save_irq(void)` -- Host unit-test variants (tests/test_sync.c, `make test-sync`): cli/sti and pushf/popf are privileged and fault in...
- `spin_restore_irq` (function) `headers/spinlock.h:59` `static inline void spin_restore_irq(irqflags_t flags)`
- `spin_lock` (function) `headers/spinlock.h:60` `static inline void spin_lock(spinlock_t *lock)`
- `spin_unlock` (function) `headers/spinlock.h:66` `static inline void spin_unlock(spinlock_t *lock)`
- `spin_lock_irqsave` (function) `headers/spinlock.h:70` `static inline void spin_lock_irqsave(spinlock_t *lock, irqflags_t *flags)`
- `spin_unlock_irqrestore` (function) `headers/spinlock.h:77` `static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)`
- `spin_unlock_keep_irq` (function) `headers/spinlock.h:82` `static inline void spin_unlock_keep_irq(spinlock_t *lock)`
- `spin_trylock` (function) `headers/spinlock.h:86` `static inline int spin_trylock(spinlock_t *lock)`
- `spin_save_irq` (function) `headers/spinlock.h:94` `static inline irqflags_t spin_save_irq(void)` -- __sync_lock_release(&lock->locked); } static inline void spin_unlock_keep_irq(spinlock_t *lock) {...
- `spin_restore_irq` (function) `headers/spinlock.h:99` `static inline void spin_restore_irq(irqflags_t flags)` -- } static inline int spin_trylock(spinlock_t *lock) { int was = __sync_lock_test_and_set(&lock->locked, 1); if (!was)...
- `spin_lock` (function) `headers/spinlock.h:107` `static inline void spin_lock(spinlock_t *lock)` -- Acquire the lock and disable interrupts.
- `spin_unlock` (function) `headers/spinlock.h:118` `static inline void spin_unlock(spinlock_t *lock)` -- Release the lock and re-enable interrupts.
- `spin_unlock_keep_irq` (function) `headers/spinlock.h:130` `static inline void spin_unlock_keep_irq(spinlock_t *lock)` -- Release the lock WITHOUT touching interrupts (IF stays as-is).
- `spin_unlock_irqrestore` (function) `headers/spinlock.h:150` `static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)` -- Release the lock and restore the saved interrupt state.

## headers/startmenu.h
Imported by: `drivers/kbd.c`, `kernel/shell.c`, `kernel/startmenu.c`, `kernel/vga_fb.c`
- `startmenu_init` (function) `headers/startmenu.h:21` `void startmenu_init(void);` -- #define STARTMENU_CMD_MAX 64 /** Docstring: Keys the menu understands beside printable ASCII. enum { SM_KEY_UP =...
- `startmenu_icon` (function) `headers/startmenu.h:23` `const unsigned char *startmenu_icon(const char *name);` -- /** Docstring: Keys the menu understands beside printable ASCII. enum { SM_KEY_UP = 0x101, SM_KEY_DOWN, SM_KEY_PGUP...
- `startmenu_is_open` (function) `headers/startmenu.h:25` `int startmenu_is_open(void);` -- SM_KEY_UP = 0x101, SM_KEY_DOWN, SM_KEY_PGUP, SM_KEY_PGDN, SM_KEY_ENTER, SM_KEY_ESC, SM_KEY_BACKSPACE }; /**...
- `startmenu_toggle` (function) `headers/startmenu.h:27` `void startmenu_toggle(void);` -- SM_KEY_PGUP, SM_KEY_PGDN, SM_KEY_ENTER, SM_KEY_ESC, SM_KEY_BACKSPACE }; /** Docstring: Read the catalogue; once...
- `startmenu_close` (function) `headers/startmenu.h:29` `void startmenu_close(void);` -- SM_KEY_ENTER, SM_KEY_ESC, SM_KEY_BACKSPACE }; /** Docstring: Read the catalogue; once, outside interrupt context....
- `startmenu_key` (function) `headers/startmenu.h:31` `void startmenu_key(int key);` -- SM_KEY_BACKSPACE }; /** Docstring: Read the catalogue; once, outside interrupt context. void startmenu_init(void)...
- `startmenu_pointer` (function) `headers/startmenu.h:33` `void startmenu_pointer(int x, int y, int wheel, int click);` -- /** Docstring: Read the catalogue; once, outside interrupt context. void startmenu_init(void); /** Docstring: 32x32...
- `startmenu_draw` (function) `headers/startmenu.h:35` `void startmenu_draw(void);` -- void startmenu_init(void); /** Docstring: 32x32 RGBA icon of the entry called name, null when absent. const unsigned...
- `startmenu_take` (function) `headers/startmenu.h:38` `int startmenu_take(char *out, int cap);` -- Docstring: Hand over the chosen command once, for the launch that must * run in the tick's context.
- `startmenu_report` (function) `headers/startmenu.h:40` `void startmenu_report(void);` -- Docstring: Hand over the chosen command once, for the launch that must * run in the tick's context.


Next: [API_p7.md](API_p7.md)

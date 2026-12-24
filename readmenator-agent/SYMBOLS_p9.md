# Symbols (page 9 of 33)
Previous: [SYMBOLS_p8.md](SYMBOLS_p8.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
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
| `demux` | function | `headers/net.h:152` | `* segment through the production demux (httpd selftest). */ int net_listen(unsigned short port);` |
| `net6_rx_dropped` | variable | `headers/net.h:185` | `extern unsigned int net6_rx_dropped;` |
| `net_accept` | function | `headers/net.h:155` | `int net_accept(int fd, unsigned long timeout_ms);` |
| `net_accept_nb` | function | `headers/net.h:154` | `int net_accept_nb(int fd);` |
| `net_close` | function | `headers/net.h:146` | `void net_close(int fd);` |
| `net_cmd_dns` | function | `headers/net.h:137` | `void net_cmd_dns(const char *host);` |
| `net_cmd_ping` | function | `headers/net.h:135` | `void net_cmd_ping(const char *ip_text);` |
| `net_cmd_status` | function | `headers/net.h:134` | `void net_cmd_status(void);` |
| `net_connect` | function | `headers/net.h:141` | `int net_connect(const char *host, unsigned short port);` |
| `net_counters` | function | `headers/net.h:110` | `void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);` |
| `net_get_addrs` | function | `headers/net.h:136` | `void net_get_addrs(unsigned char mac_out[NET_ETH_ALEN], unsigned char ip_out[4]);` |
| `net_init` | function | `headers/net.h:108` | `void net_init(void);` |
| `net_open` | function | `headers/net.h:140` | `int net_open(void);` |
| `net_recv` | function | `headers/net.h:143` | `int net_recv(int fd, char *buf, int len);` |
| `net_recv_timeout` | function | `headers/net.h:145` | `int net_recv_timeout(int fd, char *buf, int len, unsigned long timeout_ms);` |
| `net_register_symbols` | function | `headers/net.h:131` | `void net_register_symbols(void);` |
| `net_rx_dropped` | variable | `headers/net.h:184` | `extern unsigned int net_rx_dropped;` |
| `net_rx_handle_frame` | function | `headers/net.h:180` | `void net_rx_handle_frame(const unsigned char *frame, unsigned len);` |
| `net_send` | function | `headers/net.h:142` | `int net_send(int fd, const char *buf, int len);` |
| `net_sock_seq` | function | `headers/net.h:157` | `int net_sock_seq(int fd, unsigned *seq_out, unsigned *ack_out);` |
| `net_sock_state` | function | `headers/net.h:156` | `int net_sock_state(int fd);` |
| `net_sys_accept` | function | `headers/net.h:167` | `long net_sys_accept(long fd, long sockaddr, long addrlen);` |
| `net_sys_bind` | function | `headers/net.h:165` | `long net_sys_bind(long fd, long sockaddr, long addrlen);` |
| `net_sys_close` | function | `headers/net.h:171` | `long net_sys_close(long fd);` |
| `net_sys_connect` | function | `headers/net.h:164` | `long net_sys_connect(long fd, long sockaddr, long addrlen);` |
| `net_sys_dns` | function | `headers/net.h:173` | `long net_sys_dns(long host);` |
| `net_sys_fcntl` | function | `headers/net.h:119` | `long net_sys_fcntl(long fd, long cmd, long arg);` |
| `net_sys_getpeername` | function | `headers/net.h:116` | `long net_sys_getpeername(long fd, long addr, long lenp);` |
| `net_sys_getsockname` | function | `headers/net.h:115` | `long net_sys_getsockname(long fd, long addr, long lenp);` |
| `net_sys_getsockopt` | function | `headers/net.h:114` | `long net_sys_getsockopt(long fd, long level, long name, long val, long lenp);` |
| `net_sys_ioctl` | function | `headers/net.h:120` | `long net_sys_ioctl(long fd, long req, long arg);` |
| `net_sys_is_socket` | function | `headers/net.h:112` | `int net_sys_is_socket(long fd);` |
| `net_sys_is_unix` | function | `headers/net.h:124` | `int net_sys_is_unix(long fd);` |
| `net_sys_listen` | function | `headers/net.h:166` | `long net_sys_listen(long fd, long backlog);` |
| `net_sys_poll` | function | `headers/net.h:172` | `long net_sys_poll(long fds, long nfds, long timeout_ms);` |
| `net_sys_recvfrom` | function | `headers/net.h:169` | `long net_sys_recvfrom(long fd, long buf, long len, long flags, long from, long fromlen);` |
| `net_sys_sendmmsg` | function | `headers/net.h:118` | `long net_sys_sendmmsg(long fd, long vec, long vlen, long flags);` |
| `net_sys_sendmsg` | function | `headers/net.h:117` | `long net_sys_sendmsg(long fd, long msg, long flags);` |
| `net_sys_sendto` | function | `headers/net.h:168` | `long net_sys_sendto(long fd, long buf, long len, long flags, long to, long tolen);` |
| `net_sys_setsockopt` | function | `headers/net.h:113` | `long net_sys_setsockopt(long fd, long level, long name, long val, long len);` |
| `net_sys_shutdown` | function | `headers/net.h:170` | `long net_sys_shutdown(long fd, long how);` |
| `net_sys_socket` | function | `headers/net.h:163` | `long net_sys_socket(long a1, long a2, long a3);` |
| `net_sys_unix_fcntl` | function | `headers/net.h:129` | `long net_sys_unix_fcntl(long fd, long cmd, long arg);` |
| `net_sys_unix_ioctl` | function | `headers/net.h:130` | `long net_sys_unix_ioctl(long fd, long req, long arg);` |
| `net_sys_unix_recv` | function | `headers/net.h:126` | `long net_sys_unix_recv(long fd, long buf, long len, long flags);` |
| `net_sys_unix_revents` | function | `headers/net.h:128` | `int net_sys_unix_revents(long fd);` |
| `net_sys_unix_send` | function | `headers/net.h:127` | `long net_sys_unix_send(long fd, long buf, long len, long flags);` |
| `net_sys_unix_socketpair` | function | `headers/net.h:125` | `long net_sys_unix_socketpair(long family, long type, long protocol, long sv);` |
| `net_test_inject_tcp` | function | `headers/net.h:158` | `int net_test_inject_tcp(const unsigned char peer[4], unsigned short pport, unsigned short lport, unsigned char...` |
| `net_time_ms` | function | `headers/net.h:176` | `unsigned long net_time_ms(void);` |
| `stack` | function | `headers/net.h:183` | `* the stack (dropped fragments);` |
| `tls_free_fd` | function | `headers/net.h:191` | `void tls_free_fd(int fd);` |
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
| `pcspk_off` | function | `headers/pcspk.h:10` | `void pcspk_off(void);` |
| `pcspk_set_volume` | function | `headers/pcspk.h:11` | `void pcspk_set_volume(unsigned volume);` |
| `pcspk_tone` | function | `headers/pcspk.h:9` | `void pcspk_tone(unsigned freq);` |
| `PERCPU_RQ_H` | macro | `headers/percpu_rq.h:2` | `#define PERCPU_RQ_H` |
| `RQ_DEPTH` | macro | `headers/percpu_rq.h:47` | `#define RQ_DEPTH` |
| `RQ_RESCAN_PERIOD` | macro | `headers/percpu_rq.h:48` | `#define RQ_RESCAN_PERIOD` |
| `RQ_VALIDATE_ATTEMPTS` | macro | `headers/percpu_rq.h:49` | `#define RQ_VALIDATE_ATTEMPTS` |
| `WQ_NONE_HINT` | macro | `headers/percpu_rq.h:50` | `#define WQ_NONE_HINT` |
| `percpu_rq_t` | struct | `headers/percpu_rq.h:52` | `` |
| `rq_empty` | function | `headers/percpu_rq.h:67` | `int rq_empty(int cpu);` |
| `rq_enqueue` | function | `headers/percpu_rq.h:64` | `void rq_enqueue(int cpu, int pid);` |
| `rq_init` | function | `headers/percpu_rq.h:63` | `void rq_init(void);` |
| `rq_note_poll` | function | `headers/percpu_rq.h:69` | `void rq_note_poll(int cpu);` |
| `rq_pop_local` | function | `headers/percpu_rq.h:65` | `int rq_pop_local(int cpu);` |
| `rq_should_rescan` | function | `headers/percpu_rq.h:68` | `int rq_should_rescan(int cpu);` |
| `rq_stats` | function | `headers/percpu_rq.h:70` | `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals, unsigned long *drops);` |
| `rq_steal_once` | function | `headers/percpu_rq.h:66` | `int rq_steal_once(int self_cpu, int *from_cpu);` |
| `sched_pick_allows` | function | `headers/percpu_rq.h:82` | `static inline int sched_pick_allows(int filter, int is_vm)` |
| `PERM_H` | macro | `headers/perm.h:2` | `#define PERM_H` |
| `PERM_MASK` | macro | `headers/perm.h:22` | `#define PERM_MASK` |
| `PERM_R` | macro | `headers/perm.h:15` | `#define PERM_R` |
| `PERM_SHIFT_GROUP` | macro | `headers/perm.h:20` | `#define PERM_SHIFT_GROUP` |
| `PERM_SHIFT_OTHER` | macro | `headers/perm.h:21` | `#define PERM_SHIFT_OTHER` |
| `PERM_SHIFT_OWNER` | macro | `headers/perm.h:19` | `#define PERM_SHIFT_OWNER` |
| `PERM_W` | macro | `headers/perm.h:16` | `#define PERM_W` |
| `PERM_X` | macro | `headers/perm.h:17` | `#define PERM_X` |
| `PERM_X_ANY` | macro | `headers/perm.h:23` | `#define PERM_X_ANY` |
| `decision` | function | `headers/perm.h:6` | `* * The VFS and the syscall handlers share this decision (docs/spec/ * users.md): owner, group, other, root bypass...` |
| `perm_check_groups` | function | `headers/perm.h:29` | `int perm_check_groups(unsigned short mode, uint32_t file_uid, uint32_t file_gid, uint32_t uid, uint32_t gid, const...` |
| `PIPE_CAP_DEFAULT` | macro | `headers/pipe.h:21` | `#define PIPE_CAP_DEFAULT` |
| `PIPE_CAP_MAX` | macro | `headers/pipe.h:22` | `#define PIPE_CAP_MAX` |
| `PIPE_CFG_DEFAULT` | macro | `headers/pipe.h:43` | `#define PIPE_CFG_DEFAULT` |
| `PIPE_EMPTY` | macro | `headers/pipe.h:25` | `#define PIPE_EMPTY` |
| `PIPE_ERR_BOUND` | macro | `headers/pipe.h:24` | `#define PIPE_ERR_BOUND` |
| `PIPE_H` | macro | `headers/pipe.h:19` | `#define PIPE_H` |
| `ends` | function | `headers/pipe.h:4` | `* * Single source of truth for the pipe byte ring shared by the kernel * pipe ends (fs/kfile.c), the pipe/dup/dup2...` |
| `pipe_cfg_t` | struct | `headers/pipe.h:37` | `` |
| `pipe_ring_avail` | function | `headers/pipe.h:64` | `static inline unsigned pipe_ring_avail(const pipe_ring_t *r)` |
| `pipe_ring_close_reader` | function | `headers/pipe.h:128` | `static inline int pipe_ring_close_reader(pipe_ring_t *r)` |
| `pipe_ring_close_writer` | function | `headers/pipe.h:118` | `static inline int pipe_ring_close_writer(pipe_ring_t *r)` |
| `pipe_ring_init` | function | `headers/pipe.h:47` | `static inline int pipe_ring_init(pipe_ring_t *r, unsigned char *buf,         unsigned cap)` |
| `pipe_ring_ropen` | function | `headers/pipe.h:135` | `static inline int pipe_ring_ropen(const pipe_ring_t *r)` |
| `pipe_ring_space` | function | `headers/pipe.h:71` | `static inline unsigned pipe_ring_space(const pipe_ring_t *r)` |
| `pipe_ring_stat` | function | `headers/pipe.h:140` | `static inline int pipe_ring_stat(const pipe_ring_t *r, pipe_cfg_t *out)` |
| `pipe_ring_t` | struct | `headers/pipe.h:27` | `` |
| `pipe_ring_write` | function | `headers/pipe.h:79` | `static inline unsigned pipe_ring_write(pipe_ring_t *r,         const unsigned char *src, unsigned...` |
| `PROC_SEC_H` | macro | `headers/proc_sec.h:13` | `#define PROC_SEC_H` |
| `SECCOMP_FILTERS_MAX` | macro | `headers/proc_sec.h:16` | `#define SECCOMP_FILTERS_MAX` |
| `SECCOMP_KILL_EXIT` | macro | `headers/proc_sec.h:20` | `#define SECCOMP_KILL_EXIT` |
| `it` | function | `headers/proc_sec.h:31` | `* the syscall must answer in *ret when a filter decided it (ERRNO, TRACE, * USER_NOTIF);` |
| `proc_sec_exe` | function | `headers/proc_sec.h:28` | `const char *proc_sec_exe(int pid);` |
| `proc_sec_exec` | function | `headers/proc_sec.h:25` | `void proc_sec_exec(int pid);` |
| `proc_sec_filter` | function | `headers/proc_sec.h:34` | `int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret);` |
| `proc_sec_inherit` | function | `headers/proc_sec.h:23` | `void proc_sec_inherit(int child, int parent);` |
| `proc_sec_prctl` | function | `headers/proc_sec.h:36` | `long proc_sec_prctl(long option, long a2, long a3, long a4, long a5);` |
| `proc_sec_release` | function | `headers/proc_sec.h:24` | `void proc_sec_release(int pid);` |
| `proc_sec_seccomp` | function | `headers/proc_sec.h:37` | `long proc_sec_seccomp(long op, long flags, long uargs);` |
| `proc_sec_set_exe` | function | `headers/proc_sec.h:26` | `void proc_sec_set_exe(int pid, const char *resolved);` |
| `PTY_CAP` | macro | `headers/pty.h:25` | `#define PTY_CAP` |
| `PTY_DEF_COLS` | macro | `headers/pty.h:37` | `#define PTY_DEF_COLS` |
| `PTY_DEF_ROWS` | macro | `headers/pty.h:38` | `#define PTY_DEF_ROWS` |
| `PTY_H` | macro | `headers/pty.h:14` | `#define PTY_H` |
| `PTY_INDEX_MAX` | macro | `headers/pty.h:34` | `#define PTY_INDEX_MAX` |
| `PTY_PAIRS` | macro | `headers/pty.h:22` | `#define PTY_PAIRS` |
| `PTY_PATH_MASTER` | macro | `headers/pty.h:28` | `#define PTY_PATH_MASTER` |
| `PTY_PATH_SLAVE` | macro | `headers/pty.h:31` | `#define PTY_PATH_SLAVE` |
| `fits` | function | `headers/pty.h:64` | `* in which case it stores what fits (0 with kerrno EAGAIN, or EPIPE when * the peer end is closed). */ unsigned long...` |
| `kfile` | struct | `headers/pty.h:18` | `` |
| `needs` | function | `headers/pty.h:74` | `* the master requests a multiplexer needs (TIOCGPTN, TIOCSPTLCK, * TIOCGWINSZ, FIONREAD). Returns 0, or a negative...` |
| `pty_at_eof` | function | `headers/pty.h:85` | `int pty_at_eof(const struct kfile *f);` |
| `pty_init` | function | `headers/pty.h:41` | `void pty_init(void);` |
| `pty_is_master` | function | `headers/pty.h:52` | `int pty_is_master(const struct kfile *f);` |
| `pty_is_pty` | function | `headers/pty.h:49` | `int pty_is_pty(const struct kfile *f);` |
| `pty_kfopen` | function | `headers/pty.h:46` | `int pty_kfopen(const char *path, struct kfile **out);` |
| `pty_poll` | function | `headers/pty.h:70` | `int pty_poll(struct kfile *f);` |
| `pty_read` | function | `headers/pty.h:59` | `unsigned long pty_read(struct kfile *f, void *buf, unsigned long n);` |
| `pty_readable` | function | `headers/pty.h:79` | `int pty_readable(const struct kfile *f);` |
| `pty_release` | function | `headers/pty.h:88` | `void pty_release(struct kfile *f);` |
| `QGA_BAUD_DIVISOR` | macro | `headers/qga.h:25` | `#define QGA_BAUD_DIVISOR` |
| `QGA_COM2_BASE` | macro | `headers/qga.h:5` | `#define QGA_COM2_BASE` |
| `QGA_COM2_IRQ` | macro | `headers/qga.h:6` | `#define QGA_COM2_IRQ` |
| `QGA_FILE_MAX` | macro | `headers/qga.h:46` | `#define QGA_FILE_MAX` |
| `QGA_FILE_READ_MAX` | macro | `headers/qga.h:34` | `#define QGA_FILE_READ_MAX` |
| `QGA_H` | macro | `headers/qga.h:2` | `#define QGA_H` |
| `QGA_KEY_MAX` | macro | `headers/qga.h:38` | `#define QGA_KEY_MAX` |
| `QGA_LINE_MAX` | macro | `headers/qga.h:30` | `#define QGA_LINE_MAX` |
| `QGA_MAX_DEPTH` | macro | `headers/qga.h:42` | `#define QGA_MAX_DEPTH` |
| `QGA_MAX_PAIRS` | macro | `headers/qga.h:37` | `#define QGA_MAX_PAIRS` |
| `QGA_RESP_MAX` | macro | `headers/qga.h:31` | `#define QGA_RESP_MAX` |
| `QGA_STR_MAX` | macro | `headers/qga.h:39` | `#define QGA_STR_MAX` |
| `QGA_UART_DLL` | macro | `headers/qga.h:11` | `#define QGA_UART_DLL` |
| `QGA_UART_DLM` | macro | `headers/qga.h:12` | `#define QGA_UART_DLM` |
| `QGA_UART_FCR` | macro | `headers/qga.h:14` | `#define QGA_UART_FCR` |
| `QGA_UART_FCR_CFG` | macro | `headers/qga.h:22` | `#define QGA_UART_FCR_CFG` |
| `QGA_UART_IER` | macro | `headers/qga.h:13` | `#define QGA_UART_IER` |
| `QGA_UART_LCR` | macro | `headers/qga.h:15` | `#define QGA_UART_LCR` |
| `QGA_UART_LCR_8N1` | macro | `headers/qga.h:21` | `#define QGA_UART_LCR_8N1` |
| `QGA_UART_LCR_DLAB` | macro | `headers/qga.h:20` | `#define QGA_UART_LCR_DLAB` |
| `QGA_UART_LSR` | macro | `headers/qga.h:16` | `#define QGA_UART_LSR` |
| `QGA_UART_LSR_RX_RDY` | macro | `headers/qga.h:19` | `#define QGA_UART_LSR_RX_RDY` |
| `QGA_UART_LSR_TX_RDY` | macro | `headers/qga.h:18` | `#define QGA_UART_LSR_TX_RDY` |
| `QGA_UART_MCR` | macro | `headers/qga.h:17` | `#define QGA_UART_MCR` |
| `QGA_UART_MCR_CFG` | macro | `headers/qga.h:23` | `#define QGA_UART_MCR_CFG` |
| `QGA_UART_RBR` | macro | `headers/qga.h:10` | `#define QGA_UART_RBR` |
| `QGA_UART_THR` | macro | `headers/qga.h:9` | `#define QGA_UART_THR` |
| `qga_init` | function | `headers/qga.h:48` | `void qga_init(void);` |
| `qga_poll` | function | `headers/qga.h:49` | `void qga_poll(void);` |
| `RANDMIX_H` | macro | `headers/randmix.h:2` | `#define RANDMIX_H` |
| `source` | function | `headers/randmix.h:11` | `* source (all-zero seed) still walks, because the increment is inside  * the mixer, not in the ca...` |
| `RCU_CB_MAX` | macro | `headers/rcu.h:42` | `#define RCU_CB_MAX` |
| `RCU_ERR_FULL` | macro | `headers/rcu.h:46` | `#define RCU_ERR_FULL` |
| `RCU_ERR_TIMEOUT` | macro | `headers/rcu.h:47` | `#define RCU_ERR_TIMEOUT` |
| `RCU_H` | macro | `headers/rcu.h:2` | `#define RCU_H` |
| `RCU_OK` | macro | `headers/rcu.h:45` | `#define RCU_OK` |
| `RCU_SYNC_SPINS` | macro | `headers/rcu.h:43` | `#define RCU_SYNC_SPINS` |
| `rcu_call` | function | `headers/rcu.h:56` | `long rcu_call(rcu_cb_t fn, void *arg);` |
| `rcu_deref` | function | `headers/rcu.h:54` | `void *rcu_deref(void *volatile *pp);` |
| `rcu_init` | function | `headers/rcu.h:51` | `void rcu_init(void);` |
| `rcu_note_idle` | function | `headers/rcu.h:58` | `void rcu_note_idle(int cpu);` |
| `rcu_note_tick` | function | `headers/rcu.h:57` | `void rcu_note_tick(int cpu);` |
| `rcu_poll` | function | `headers/rcu.h:59` | `void rcu_poll(void);` |
| `rcu_publish` | function | `headers/rcu.h:55` | `void rcu_publish(void *volatile *pp, void *v);` |
| `rcu_read_lock` | function | `headers/rcu.h:52` | `void rcu_read_lock(void);` |
| `rcu_read_unlock` | function | `headers/rcu.h:53` | `void rcu_read_unlock(void);` |
| `rcu_synchronize` | function | `headers/rcu.h:60` | `long rcu_synchronize(void);` |
| `retirement` | function | `headers/rcu.h:30` | `* retirement (the writer keeps ownership) instead of dropping the free. * Callbacks run in tick context with...` |
| `RTC_H` | macro | `headers/rtc.h:2` | `#define RTC_H` |
| `rtc_civil_from_days` | function | `headers/rtc.h:30` | `static inline void rtc_civil_from_days(long days, int *y, int *m, int *d)` |
| `rtc_days_from_civil` | function | `headers/rtc.h:18` | `static inline long rtc_days_from_civil(long y, long m, long d)` |
| `rtc_read_date` | function | `headers/rtc.h:11` | `int rtc_read_date(int *year, int *mon, int *day);` |
| `rtc_read_tod` | function | `headers/rtc.h:4` | `int rtc_read_tod(int *hour, int *min, int *sec);` |
| `rtc_wall_seconds` | function | `headers/rtc.h:43` | `int rtc_wall_seconds(unsigned long *out);` |
| `suite` | function | `headers/rtc.h:15` | `* host suite (tests/test_rtc.c);` |
| `SANITIZE_COPY_IN` | macro | `headers/sanitize.h:49` | `#define SANITIZE_COPY_IN(kbuf, uptr, count, elemsz)` |
| `SANITIZE_H` | macro | `headers/sanitize.h:2` | `#define SANITIZE_H` |
| `SANITIZE_LEN_NEG` | macro | `headers/sanitize.h:32` | `#define SANITIZE_LEN_NEG(var)` |
| `SANITIZE_RANGE` | macro | `headers/sanitize.h:37` | `#define SANITIZE_RANGE(ptr, len)` |
| `SANITIZE_STR` | macro | `headers/sanitize.h:43` | `#define SANITIZE_STR(ptr, maxlen)` |
| `SB16_ARM_PERIOD_MS` | macro | `headers/sb16.h:36` | `#define SB16_ARM_PERIOD_MS` |
| `SB16_H` | macro | `headers/sb16.h:2` | `#define SB16_H` |
| `SB16_PCM_BUF` | macro | `headers/sb16.h:32` | `#define SB16_PCM_BUF` |
| `SB16_PCM_RATE` | macro | `headers/sb16.h:33` | `#define SB16_PCM_RATE` |
| `SB16_RING_CAP` | macro | `headers/sb16.h:35` | `#define SB16_RING_CAP` |
| `SB16_SLOTS` | macro | `headers/sb16.h:34` | `#define SB16_SLOTS` |
| `SB16_STREAMS` | macro | `headers/sb16.h:42` | `#define SB16_STREAMS` |
| `SB16_STREAM_BUF` | macro | `headers/sb16.h:43` | `#define SB16_STREAM_BUF` |
| `sb16_counters` | function | `headers/sb16.h:93` | `void sb16_counters(sb16_counters_t *out);` |
| `sb16_counters_t` | struct | `headers/sb16.h:55` | `` |
| `sb16_init` | function | `headers/sb16.h:65` | `int sb16_init(void);` |
| `sb16_irq` | function | `headers/sb16.h:68` | `void sb16_irq(void);` |
| `sb16_legacy_busy` | function | `headers/sb16.h:91` | `int sb16_legacy_busy(void);` |
| `sb16_mode_active` | function | `headers/sb16.h:86` | `int sb16_mode_active(void);` |
| `sb16_pcm_close` | function | `headers/sb16.h:75` | `void sb16_pcm_close(void);` |
| `sb16_pcm_open` | function | `headers/sb16.h:73` | `void sb16_pcm_open(void);` |
| `sb16_pcm_submit` | function | `headers/sb16.h:74` | `int sb16_pcm_submit(const unsigned char *pcm, unsigned len);` |
| `sb16_poll` | function | `headers/sb16.h:69` | `void sb16_poll(void);` |
| `sb16_present` | function | `headers/sb16.h:66` | `int sb16_present(void);` |
| `sb16_pump` | function | `headers/sb16.h:76` | `void sb16_pump(void);` |
| `sb16_ring_free` | function | `headers/sb16.h:85` | `unsigned sb16_ring_free(void);` |
| `sb16_stream_close` | function | `headers/sb16.h:80` | `void sb16_stream_close(int id);` |
| `sb16_stream_count` | function | `headers/sb16.h:83` | `int sb16_stream_count(void);` |
| `sb16_stream_open` | function | `headers/sb16.h:79` | `int sb16_stream_open(void);` |
| `sb16_stream_submit` | function | `headers/sb16.h:81` | `int sb16_stream_submit(int id, const unsigned char *pcm, unsigned len);` |
| `sb16_stream_t` | struct | `headers/sb16.h:46` | `` |
| `sb16_stream_volume` | function | `headers/sb16.h:82` | `void sb16_stream_volume(int id, unsigned char vol);` |
| `sb16_tone` | function | `headers/sb16.h:67` | `void sb16_tone(unsigned freq);` |
| `BOOT_CPU` | macro | `headers/sched.h:39` | `#define BOOT_CPU` |
| `CLONE_FILES` | macro | `headers/sched.h:238` | `#define CLONE_FILES` |
| `CLONE_VM` | macro | `headers/sched.h:237` | `#define CLONE_VM` |
| `CTX_RBP_OFF` | macro | `headers/sched.h:53` | `#define CTX_RBP_OFF` |
| `CTX_RFLAGS_OFF` | macro | `headers/sched.h:56` | `#define CTX_RFLAGS_OFF` |
| `CTX_RIP_OFF` | macro | `headers/sched.h:54` | `#define CTX_RIP_OFF` |
| `CTX_RSP_OFF` | macro | `headers/sched.h:55` | `#define CTX_RSP_OFF` |
| `DESKTOP_TICK_INTERVAL` | macro | `headers/sched.h:354` | `#define DESKTOP_TICK_INTERVAL` |
| `EXECVE_MAX_ARG` | macro | `headers/sched.h:477` | `#define EXECVE_MAX_ARG` |
| `EXECVE_MAX_ARGS` | macro | `headers/sched.h:476` | `#define EXECVE_MAX_ARGS` |
| `FPU_MXCSR_DEFAULT` | macro | `headers/sched.h:199` | `#define FPU_MXCSR_DEFAULT` |
| `FPU_MXCSR_OFF` | macro | `headers/sched.h:198` | `#define FPU_MXCSR_OFF` |
| `FPU_SAVE_SZ` | macro | `headers/sched.h:197` | `#define FPU_SAVE_SZ` |
| `LINUX_CLONE_CHILD_CLEARTID` | macro | `headers/sched.h:254` | `#define LINUX_CLONE_CHILD_CLEARTID` |
| `LINUX_CLONE_CHILD_SETTID` | macro | `headers/sched.h:257` | `#define LINUX_CLONE_CHILD_SETTID` |
| `LINUX_CLONE_DETACHED` | macro | `headers/sched.h:255` | `#define LINUX_CLONE_DETACHED` |
| `LINUX_CLONE_FILES` | macro | `headers/sched.h:243` | `#define LINUX_CLONE_FILES` |
| `LINUX_CLONE_FORK_OK` | macro | `headers/sched.h:268` | `#define LINUX_CLONE_FORK_OK` |
| `LINUX_CLONE_FS` | macro | `headers/sched.h:242` | `#define LINUX_CLONE_FS` |
| `LINUX_CLONE_IO` | macro | `headers/sched.h:259` | `#define LINUX_CLONE_IO` |
| `LINUX_CLONE_NEWNS` | macro | `headers/sched.h:250` | `#define LINUX_CLONE_NEWNS` |
| `LINUX_CLONE_NEWNS_MASK` | macro | `headers/sched.h:258` | `#define LINUX_CLONE_NEWNS_MASK` |
| `LINUX_CLONE_PARENT` | macro | `headers/sched.h:248` | `#define LINUX_CLONE_PARENT` |
| `LINUX_CLONE_PARENT_SETTID` | macro | `headers/sched.h:253` | `#define LINUX_CLONE_PARENT_SETTID` |
| `LINUX_CLONE_PIDFD` | macro | `headers/sched.h:245` | `#define LINUX_CLONE_PIDFD` |
| `LINUX_CLONE_PTRACE` | macro | `headers/sched.h:246` | `#define LINUX_CLONE_PTRACE` |
| `LINUX_CLONE_SETTLS` | macro | `headers/sched.h:252` | `#define LINUX_CLONE_SETTLS` |
| `LINUX_CLONE_SIGHAND` | macro | `headers/sched.h:244` | `#define LINUX_CLONE_SIGHAND` |
| `LINUX_CLONE_SIGNAL_MASK` | macro | `headers/sched.h:240` | `#define LINUX_CLONE_SIGNAL_MASK` |
| `LINUX_CLONE_SYSVSEM` | macro | `headers/sched.h:251` | `#define LINUX_CLONE_SYSVSEM` |
| `LINUX_CLONE_THREAD` | macro | `headers/sched.h:249` | `#define LINUX_CLONE_THREAD` |
| `LINUX_CLONE_THREAD_OK` | macro | `headers/sched.h:263` | `#define LINUX_CLONE_THREAD_OK` |
| `LINUX_CLONE_UNTRACED` | macro | `headers/sched.h:256` | `#define LINUX_CLONE_UNTRACED` |
| `LINUX_CLONE_VFORK` | macro | `headers/sched.h:247` | `#define LINUX_CLONE_VFORK` |
| `LINUX_CLONE_VM` | macro | `headers/sched.h:241` | `#define LINUX_CLONE_VM` |
| `LINUX_SIGCHLD` | macro | `headers/sched.h:260` | `#define LINUX_SIGCHLD` |
| `LINUX_WCONTINUED` | macro | `headers/sched.h:509` | `#define LINUX_WCONTINUED` |
| `LINUX_WNOHANG` | macro | `headers/sched.h:503` | `#define LINUX_WNOHANG` |
| `LINUX_WUNTRACED` | macro | `headers/sched.h:508` | `#define LINUX_WUNTRACED` |
| `MAX_CPUS` | macro | `headers/sched.h:38` | `#define MAX_CPUS` |
| `MAX_PROCS` | macro | `headers/sched.h:33` | `#define MAX_PROCS` |
| `NICE_DEFAULT` | macro | `headers/sched.h:226` | `#define NICE_DEFAULT` |
| `NICE_MAX` | macro | `headers/sched.h:225` | `#define NICE_MAX` |
| `NICE_MIN` | macro | `headers/sched.h:224` | `#define NICE_MIN` |
| `PROC_BLOCKED` | macro | `headers/sched.h:21` | `#define PROC_BLOCKED` |
| `PROC_FPU_OFF` | macro | `headers/sched.h:187` | `#define PROC_FPU_OFF` |
| `PROC_FREE` | macro | `headers/sched.h:18` | `#define PROC_FREE` |
| `PROC_FSBASE_OFF` | macro | `headers/sched.h:195` | `#define PROC_FSBASE_OFF` |
| `PROC_KSTACK_OFF` | macro | `headers/sched.h:182` | `#define PROC_KSTACK_OFF` |
| `PROC_KSTACK_SZ` | macro | `headers/sched.h:35` | `#define PROC_KSTACK_SZ` |
| `PROC_PID_OFF` | macro | `headers/sched.h:194` | `#define PROC_PID_OFF` |
| `PROC_READY` | macro | `headers/sched.h:19` | `#define PROC_READY` |
| `PROC_RUNNING` | macro | `headers/sched.h:20` | `#define PROC_RUNNING` |
| `PROC_STOPPED` | macro | `headers/sched.h:30` | `#define PROC_STOPPED` |
| `PROC_SWITCHING` | macro | `headers/sched.h:26` | `#define PROC_SWITCHING` |
| `PROC_T_SIZE` | macro | `headers/sched.h:164` | `#define PROC_T_SIZE` |
| `PROC_UMASK_DEFAULT` | macro | `headers/sched.h:34` | `#define PROC_UMASK_DEFAULT` |
| `PROC_ZOMBIE` | macro | `headers/sched.h:22` | `#define PROC_ZOMBIE` |
| `RLIM_AS` | macro | `headers/sched.h:219` | `#define RLIM_AS` |
| `RLIM_CPU` | macro | `headers/sched.h:220` | `#define RLIM_CPU` |
| `RLIM_EXIT_CPU` | macro | `headers/sched.h:222` | `#define RLIM_EXIT_CPU` |
| `RLIM_NOFILE` | macro | `headers/sched.h:221` | `#define RLIM_NOFILE` |
| `RLIM_OP_GET` | macro | `headers/sched.h:218` | `#define RLIM_OP_GET` |
| `RLIM_OP_SET` | macro | `headers/sched.h:217` | `#define RLIM_OP_SET` |
| `SCHED_BASE_QUANTUM` | macro | `headers/sched.h:231` | `#define SCHED_BASE_QUANTUM` |
| `SCHED_H` | macro | `headers/sched.h:2` | `#define SCHED_H` |
| `SCHED_NICE_MULT_CHARGE` | macro | `headers/sched.h:233` | `#define SCHED_NICE_MULT_CHARGE` |
| `SCHED_NICE_MULT_KEY` | macro | `headers/sched.h:232` | `#define SCHED_NICE_MULT_KEY` |
| `SCHED_NICE_OFFSET` | macro | `headers/sched.h:234` | `#define SCHED_NICE_OFFSET` |
| `SECCOMP_BIT` | macro | `headers/sched.h:205` | `#define SECCOMP_BIT(n)` |
| `SECCOMP_MAX` | macro | `headers/sched.h:204` | `#define SECCOMP_MAX` |
| `SECCOMP_MIN` | macro | `headers/sched.h:203` | `#define SECCOMP_MIN` |
| `SECCOMP_OP_ALLOW_ONE` | macro | `headers/sched.h:209` | `#define SECCOMP_OP_ALLOW_ONE` |
| `SECCOMP_OP_DENY_ALL` | macro | `headers/sched.h:210` | `#define SECCOMP_OP_DENY_ALL` |
| `SECCOMP_OP_DENY_ONE` | macro | `headers/sched.h:208` | `#define SECCOMP_OP_DENY_ONE` |
| `TSS_SEL` | macro | `headers/sched.h:410` | `#define TSS_SEL(cpu)` |
| `USER_FAULT_SIGNAL` | macro | `headers/sched.h:472` | `#define USER_FAULT_SIGNAL` |
| `WAITPID_EINTR` | macro | `headers/sched.h:504` | `#define WAITPID_EINTR` |
| `WAITPID_NOCHILD` | macro | `headers/sched.h:510` | `#define WAITPID_NOCHILD` |
| `WAITPID_NONE` | macro | `headers/sched.h:500` | `#define WAITPID_NONE` |
| `WAIT_KIND_CONTINUED` | macro | `headers/sched.h:507` | `#define WAIT_KIND_CONTINUED` |
| `WAIT_KIND_NONE` | macro | `headers/sched.h:505` | `#define WAIT_KIND_NONE` |
| `WAIT_KIND_STOPPED` | macro | `headers/sched.h:506` | `#define WAIT_KIND_STOPPED` |
| `__attribute__` | function | `headers/sched.h:413` | `typedef struct __attribute__((packed))` |
| `ap_idle_proc` | variable | `headers/sched.h:394` | `extern proc_t ap_idle_proc[MAX_CPUS];` |
| `aslr_brk_pages` | function | `headers/sched.h:484` | `unsigned long aslr_brk_pages(void);` |
| `aslr_dyn_base` | function | `headers/sched.h:486` | `unsigned long aslr_dyn_base(void);` |
| `aslr_mmap_pages` | function | `headers/sched.h:485` | `unsigned long aslr_mmap_pages(void);` |
| `aslr_stack_bytes` | function | `headers/sched.h:483` | `unsigned long aslr_stack_bytes(void);` |
| `bsp_idtr` | variable | `headers/sched.h:414` | `extern idtr_t bsp_idtr;` |
| `bytes` | function | `headers/sched.h:213` | `* RLIM_AS total user bytes (brk growth + mmap) beyond the load base * RLIM_CPU timer ticks of CPU time, then...` |
| `caller` | function | `headers/sched.h:530` | `* caller (shell mrun) reaps it with do_waitpid. Returns pid or -1. * Programs using mmap/VMA or expecting a shared...` |
| `cpu` | struct | `headers/sched.h:308` | `` |
| `cpu_count` | variable | `headers/sched.h:335` | `extern int cpu_count;` |
| `cpu_idle_ticks` | variable | `headers/sched.h:402` | `extern volatile unsigned long cpu_idle_ticks[MAX_CPUS];` |
| `cpus` | variable | `headers/sched.h:334` | `extern cpu_t cpus[MAX_CPUS];` |
| `cred_group_apply` | function | `headers/sched.h:176` | `int cred_group_apply(cred_op_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t *old_id);` |
| `cred_group_get` | function | `headers/sched.h:179` | `void cred_group_get(cred_t *out);` |
| `cred_group_setgroups` | function | `headers/sched.h:178` | `int cred_group_setgroups(uint32_t n, const uint32_t *list);` |
| `ctx_regs_t` | struct | `headers/sched.h:42` | `` |
| `current_pid` | macro | `headers/sched.h:350` | `#define current_pid` |
| `do_clone` | function | `headers/sched.h:449` | `long do_clone(long flags, long newsp);` |
| `do_execve` | function | `headers/sched.h:492` | `long do_execve(char *kpath, int kargc, char **kargv);` |
| `do_exit` | function | `headers/sched.h:448` | `void do_exit(int code);` |
| `do_fork` | function | `headers/sched.h:450` | `long do_fork(void);` |
| `do_fork_ex` | function | `headers/sched.h:451` | `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid);` |
| `do_getpgid` | function | `headers/sched.h:517` | `int do_getpgid(int pid);` |
| `do_getsid` | function | `headers/sched.h:520` | `int do_getsid(int pid);` |
| `do_group_exit` | function | `headers/sched.h:454` | `void do_group_exit(int code);` |
| `do_kill` | function | `headers/sched.h:512` | `int do_kill(int pid);` |
| `do_kill_code` | function | `headers/sched.h:456` | `int do_kill_code(int pid, int code);` |
| `do_linux_clone` | function | `headers/sched.h:452` | `long do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid, unsigned long ctid, unsigned long...` |
| `do_setpgid` | function | `headers/sched.h:518` | `int do_setpgid(int pid, int pgid);` |
| `do_setsid` | function | `headers/sched.h:519` | `int do_setsid(void);` |
| `do_thread_spawn` | function | `headers/sched.h:493` | `long do_thread_spawn(unsigned long fn, unsigned long stack, unsigned long arg);` |
| `do_waitpid` | function | `headers/sched.h:495` | `int do_waitpid(int pid);` |
| `do_waitpid_linux` | function | `headers/sched.h:511` | `int do_waitpid_linux(int pid, int options, int *found, int *kind);` |
| `do_waitpid_nb` | function | `headers/sched.h:496` | `int do_waitpid_nb(int pid);` |
| `entry` | function | `headers/sched.h:167` | `* private view with one KFILE ref per live entry (0 on OOM), release * drops the view at reap, cloexec closes marked...` |
| `failure` | function | `headers/sched.h:491` | `* failure (negative errno);` |
| `first` | function | `headers/sched.h:272` | `* address first (SYSCALL_FRAME_WORDS in syscall_asm.h). It ends exactly at * the saved top (sc_top_save[pid]);` |
| `fork_child_settid` | function | `headers/sched.h:473` | `void fork_child_settid(void);` |
| `gdb_dump_report` | function | `headers/sched.h:422` | `void gdb_dump_report(unsigned long addr, unsigned long len);` |
| `gdb_regs_report` | function | `headers/sched.h:421` | `void gdb_regs_report(int pid);` |
| `group` | function | `headers/sched.h:117` | `* process is its own group (tgid == pid);` |
| `irqstat_report` | function | `headers/sched.h:420` | `void irqstat_report(void);` |
| `isr_cnt_kbd` | variable | `headers/sched.h:423` | `extern volatile unsigned long isr_cnt_kbd;` |
| `isr_cnt_mouse` | variable | `headers/sched.h:424` | `extern volatile unsigned long isr_cnt_mouse;` |
| `isr_cnt_sb16` | variable | `headers/sched.h:425` | `extern volatile unsigned long isr_cnt_sb16;` |
| `kfd_view_cloexec` | function | `headers/sched.h:180` | `void kfd_view_cloexec(void);` |
| `kfd_view_copy` | function | `headers/sched.h:170` | `int kfd_view_copy(proc_t *child, proc_t *parent);` |
| `kfd_view_release` | function | `headers/sched.h:171` | `void kfd_view_release(proc_t *p);` |
| `kfd_view_root` | function | `headers/sched.h:181` | `kfd_view_t *kfd_view_root(void);` |
| `kfd_view_t` | type_alias | `headers/sched.h:12` | `typedef struct kfd_view kfd_view_t;` |
| `kstack_report` | function | `headers/sched.h:418` | `void kstack_report(void);` |
| `limit` | type_alias | `headers/sched.h:413` | `typedef struct __attribute__((packed)) { uint16_t limit;` |
| `mm_view_claim_current` | function | `headers/sched.h:455` | `void mm_view_claim_current(void);` |
| `proc_count` | variable | `headers/sched.h:372` | `extern int proc_count;` |
| `proc_create` | function | `headers/sched.h:428` | `int proc_create(const char *name, int parent_pid);` |
| `proc_get` | function | `headers/sched.h:429` | `proc_t *proc_get(int pid);` |
| `proc_t` | struct | `headers/sched.h:59` | `` |
| `procs` | variable | `headers/sched.h:371` | `extern proc_t procs[MAX_PROCS];` |
| `pt_clone_user` | function | `headers/sched.h:524` | `uint64_t pt_clone_user(uint64_t parent_cr3);` |
| `pt_free_user` | function | `headers/sched.h:525` | `void pt_free_user(uint64_t cr3);` |
| `resume_iretq` | function | `headers/sched.h:446` | `void resume_iretq(void);` |
| `rlimit_cpu_exceeded` | function | `headers/sched.h:435` | `int rlimit_cpu_exceeded(int pid);` |
| `rlimit_cpu_tick` | function | `headers/sched.h:436` | `void rlimit_cpu_tick(int pid);` |
| `sched_idle_on_kernel_cr3` | function | `headers/sched.h:397` | `int sched_idle_on_kernel_cr3(int cpu);` |
| `sched_init` | function | `headers/sched.h:417` | `void sched_init(void);` |
| `sched_lock` | variable | `headers/sched.h:375` | `extern spinlock_t sched_lock;` |
| `sched_ready` | variable | `headers/sched.h:376` | `extern volatile int sched_ready;` |
| `sched_set_nice` | function | `headers/sched.h:431` | `int sched_set_nice(int pid, int nice);` |
| `schedtop_report` | function | `headers/sched.h:419` | `void schedtop_report(void);` |
| `schedule` | function | `headers/sched.h:430` | `void schedule(void);` |
| `seccomp_allow_one` | function | `headers/sched.h:433` | `int seccomp_allow_one(int pid, int n);` |
| `seccomp_denied` | function | `headers/sched.h:434` | `int seccomp_denied(int pid, int n);` |
| `seccomp_deny_one` | function | `headers/sched.h:432` | `int seccomp_deny_one(int pid, int n);` |
| `shell_nchildren` | function | `headers/sched.h:499` | `int shell_nchildren(void);` |
| `shell_reap_nb` | function | `headers/sched.h:497` | `int shell_reap_nb(int *pid_out, int *code_out);` |
| `shell_reap_one` | function | `headers/sched.h:498` | `int shell_reap_one(int pid, int *code_out);` |
| `signal_deliver_at_return` | function | `headers/sched.h:467` | `void signal_deliver_at_return(void);` |
| `signal_notify_locked` | function | `headers/sched.h:466` | `void signal_notify_locked(proc_t *parent, int sig);` |

Next: [SYMBOLS_p10.md](SYMBOLS_p10.md)

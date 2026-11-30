# Symbols (page 6 of 28)
Previous: [SYMBOLS_p5.md](SYMBOLS_p5.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `MINIFS_JOP_RMDIR` | macro | `headers/minifs.h:83` | `#define MINIFS_JOP_RMDIR` |
| `MINIFS_JOP_TRUNCATE` | macro | `headers/minifs.h:84` | `#define MINIFS_JOP_TRUNCATE` |
| `MINIFS_JOP_WRITE` | macro | `headers/minifs.h:79` | `#define MINIFS_JOP_WRITE` |
| `MINIFS_JOURNAL_BLOCKS` | macro | `headers/minifs.h:77` | `#define MINIFS_JOURNAL_BLOCKS` |
| `MINIFS_JOURNAL_MAX_ENTRIES` | macro | `headers/minifs.h:78` | `#define MINIFS_JOURNAL_MAX_ENTRIES` |
| `MINIFS_JSTATE_CLEAN` | macro | `headers/minifs.h:87` | `#define MINIFS_JSTATE_CLEAN` |
| `MINIFS_JSTATE_DIRTY` | macro | `headers/minifs.h:88` | `#define MINIFS_JSTATE_DIRTY` |
| `MINIFS_MAGIC` | macro | `headers/minifs.h:8` | `#define MINIFS_MAGIC` |
| `MINIFS_MAX_FILENAME` | macro | `headers/minifs.h:11` | `#define MINIFS_MAX_FILENAME` |
| `MINIFS_ROOT_INODE` | macro | `headers/minifs.h:12` | `#define MINIFS_ROOT_INODE` |
| `MINIFS_S_IFDIR` | macro | `headers/minifs.h:18` | `#define MINIFS_S_IFDIR` |
| `MINIFS_S_IFLNK` | macro | `headers/minifs.h:19` | `#define MINIFS_S_IFLNK` |
| `MINIFS_S_IFMT` | macro | `headers/minifs.h:16` | `#define MINIFS_S_IFMT` |
| `MINIFS_S_IFREG` | macro | `headers/minifs.h:17` | `#define MINIFS_S_IFREG` |
| `MINIFS_S_IRWXG` | macro | `headers/minifs.h:21` | `#define MINIFS_S_IRWXG` |
| `MINIFS_S_IRWXO` | macro | `headers/minifs.h:22` | `#define MINIFS_S_IRWXO` |
| `MINIFS_S_IRWXU` | macro | `headers/minifs.h:20` | `#define MINIFS_S_IRWXU` |
| `MINIFS_VERSION` | macro | `headers/minifs.h:9` | `#define MINIFS_VERSION` |
| `MiniFSDirEntry` | struct | `headers/minifs.h:68` | `` |
| `MiniFSFile` | struct | `headers/minifs.h:110` | `` |
| `MiniFSInode` | struct | `headers/minifs.h:52` | `` |
| `MiniFSJournalEntry` | struct | `headers/minifs.h:98` | `` |
| `MiniFSJournalSuper` | struct | `headers/minifs.h:90` | `` |
| `MiniFSSuper` | struct | `headers/minifs.h:33` | `` |
| `minifs_access` | function | `headers/minifs.h:135` | `int minifs_access(const char *path);` |
| `minifs_alloc_block` | function | `headers/minifs.h:143` | `int minifs_alloc_block(void);` |
| `minifs_alloc_inode` | function | `headers/minifs.h:145` | `int minifs_alloc_inode(void);` |
| `minifs_compress` | function | `headers/minifs.h:30` | `unsigned int minifs_compress(const void *src, unsigned int src_len, void *dst, unsigned int dst_cap);` |
| `minifs_create` | function | `headers/minifs.h:122` | `int minifs_create(const char *path, unsigned short mode);` |
| `minifs_decompress` | function | `headers/minifs.h:31` | `unsigned int minifs_decompress(const void *src, unsigned int src_len, void *dst, unsigned int dst_cap);` |
| `minifs_dir_add_entry` | function | `headers/minifs.h:139` | `int minifs_dir_add_entry(int dir_inode, const char *name, int child_inode, unsigned char type);` |
| `minifs_dir_lookup` | function | `headers/minifs.h:138` | `int minifs_dir_lookup(int dir_inode, const char *name);` |
| `minifs_dir_read` | function | `headers/minifs.h:141` | `int minifs_dir_read(int dir_inode, int index, MiniFSDirEntry *out, char *name_out);` |
| `minifs_dir_remove_entry` | function | `headers/minifs.h:140` | `int minifs_dir_remove_entry(int dir_inode, const char *name);` |
| `minifs_file_close` | function | `headers/minifs.h:159` | `int minifs_file_close(MiniFSFile *f);` |
| `minifs_file_open` | function | `headers/minifs.h:158` | `MiniFSFile *minifs_file_open(int inode_num, int flags);` |
| `minifs_free_block` | function | `headers/minifs.h:144` | `void minifs_free_block(unsigned int block);` |
| `minifs_free_inode` | function | `headers/minifs.h:146` | `void minifs_free_inode(int inode_num);` |
| `minifs_get_lba_start` | function | `headers/minifs.h:161` | `unsigned int minifs_get_lba_start(void);` |
| `minifs_get_total_blocks` | function | `headers/minifs.h:162` | `unsigned int minifs_get_total_blocks(void);` |
| `minifs_init` | function | `headers/minifs.h:117` | `void minifs_init(void);` |
| `minifs_inode_alloc_block` | function | `headers/minifs.h:148` | `int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logical_block);` |
| `minifs_inode_get_block` | function | `headers/minifs.h:147` | `int minifs_inode_get_block(MiniFSInode *inode, unsigned int logical_block, unsigned int *phys_block);` |
| `minifs_is_mounted` | function | `headers/minifs.h:120` | `int minifs_is_mounted(void);` |
| `minifs_journal_abort` | function | `headers/minifs.h:155` | `void minifs_journal_abort(void);` |
| `minifs_journal_add_block` | function | `headers/minifs.h:151` | `void minifs_journal_add_block(unsigned int block);` |
| `minifs_journal_begin` | function | `headers/minifs.h:150` | `void minifs_journal_begin(unsigned int txn_id);` |
| `minifs_journal_clear` | function | `headers/minifs.h:154` | `void minifs_journal_clear(void);` |
| `minifs_journal_commit` | function | `headers/minifs.h:153` | `int minifs_journal_commit(unsigned int txn_id);` |
| `minifs_journal_recover` | function | `headers/minifs.h:156` | `void minifs_journal_recover(void);` |
| `minifs_journal_touch` | function | `headers/minifs.h:152` | `void minifs_journal_touch(unsigned int phys);` |
| `minifs_mkdir` | function | `headers/minifs.h:123` | `int minifs_mkdir(const char *path, unsigned short mode);` |
| `minifs_mount` | function | `headers/minifs.h:118` | `int minifs_mount(void);` |
| `minifs_read` | function | `headers/minifs.h:131` | `int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len);` |
| `minifs_rename` | function | `headers/minifs.h:130` | `int minifs_rename(const char *oldpath, const char *newpath);` |
| `minifs_resolve_path` | function | `headers/minifs.h:137` | `int minifs_resolve_path(const char *path);` |
| `minifs_rmdir` | function | `headers/minifs.h:125` | `int minifs_rmdir(const char *path);` |
| `minifs_stat` | function | `headers/minifs.h:134` | `int minifs_stat(int inode_num, MiniFSInode *out);` |
| `minifs_sync` | function | `headers/minifs.h:119` | `int minifs_sync(void);` |
| `minifs_truncate` | function | `headers/minifs.h:133` | `int minifs_truncate(int inode_num, unsigned int new_size);` |
| `minifs_unlink` | function | `headers/minifs.h:124` | `int minifs_unlink(const char *path);` |
| `minifs_usage` | function | `headers/minifs.h:164` | `void minifs_usage(unsigned int *free_b, unsigned int *total_b, unsigned int *free_i, unsigned int *total_i);` |
| `minifs_write` | function | `headers/minifs.h:132` | `int minifs_write(int inode_num, const void *buf, unsigned int offset, unsigned int len);` |
| `refuses` | function | `headers/minifs.h:128` | `* An existing file dst refuses (no silent overwrite);` |
| `NET_ACCEPT_TMO_MS` | macro | `headers/net.h:68` | `#define NET_ACCEPT_TMO_MS` |
| `NET_ARP_CACHE` | macro | `headers/net.h:50` | `#define NET_ARP_CACHE` |
| `NET_ARP_REPLY` | macro | `headers/net.h:52` | `#define NET_ARP_REPLY` |
| `NET_ARP_REQUEST` | macro | `headers/net.h:51` | `#define NET_ARP_REQUEST` |
| `NET_CONNECT_TMO_S` | macro | `headers/net.h:66` | `#define NET_CONNECT_TMO_S` |
| `NET_DNS` | macro | `headers/net.h:8` | `#define NET_DNS` |
| `NET_DNS_PORT` | macro | `headers/net.h:62` | `#define NET_DNS_PORT` |
| `NET_DNS_TMO_MS` | macro | `headers/net.h:65` | `#define NET_DNS_TMO_MS` |
| `NET_DNS_TRIES` | macro | `headers/net.h:64` | `#define NET_DNS_TRIES` |
| `NET_EPHEMERAL_MIN` | macro | `headers/net.h:63` | `#define NET_EPHEMERAL_MIN` |
| `NET_ETHERTYPE_ARP` | macro | `headers/net.h:41` | `#define NET_ETHERTYPE_ARP` |
| `NET_ETHERTYPE_IP` | macro | `headers/net.h:40` | `#define NET_ETHERTYPE_IP` |
| `NET_ETHERTYPE_IPV6` | macro | `headers/net.h:42` | `#define NET_ETHERTYPE_IPV6` |
| `NET_ETH_ALEN` | macro | `headers/net.h:39` | `#define NET_ETH_ALEN` |
| `NET_FD_BASE` | macro | `headers/net.h:72` | `#define NET_FD_BASE` |
| `NET_GATEWAY` | macro | `headers/net.h:7` | `#define NET_GATEWAY` |
| `NET_H` | macro | `headers/net.h:2` | `#define NET_H` |
| `NET_IOV_LEN` | macro | `headers/net.h:92` | `#define NET_IOV_LEN` |
| `NET_IOV_MAX` | macro | `headers/net.h:93` | `#define NET_IOV_MAX` |
| `NET_IP_ADDR` | macro | `headers/net.h:5` | `#define NET_IP_ADDR` |
| `NET_MAX_FRAME` | macro | `headers/net.h:35` | `#define NET_MAX_FRAME` |
| `NET_MMSGHDR_LEN` | macro | `headers/net.h:86` | `#define NET_MMSGHDR_LEN` |
| `NET_MMSGHDR_LEN_OFF` | macro | `headers/net.h:91` | `#define NET_MMSGHDR_LEN_OFF` |
| `NET_MMSG_MAX` | macro | `headers/net.h:94` | `#define NET_MMSG_MAX` |
| `NET_MSGHDR_IOVLEN_OFF` | macro | `headers/net.h:90` | `#define NET_MSGHDR_IOVLEN_OFF` |
| `NET_MSGHDR_IOV_OFF` | macro | `headers/net.h:89` | `#define NET_MSGHDR_IOV_OFF` |
| `NET_MSGHDR_LEN` | macro | `headers/net.h:85` | `#define NET_MSGHDR_LEN` |
| `NET_MSGHDR_NAMELEN_OFF` | macro | `headers/net.h:88` | `#define NET_MSGHDR_NAMELEN_OFF` |
| `NET_MSGHDR_NAME_OFF` | macro | `headers/net.h:87` | `#define NET_MSGHDR_NAME_OFF` |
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
| `NET_RETRY_MS` | macro | `headers/net.h:67` | `#define NET_RETRY_MS` |
| `NET_RX_ALIGN` | macro | `headers/net.h:27` | `#define NET_RX_ALIGN` |
| `NET_RX_BUF_LEN` | macro | `headers/net.h:26` | `#define NET_RX_BUF_LEN` |
| `NET_RX_RING_PAD` | macro | `headers/net.h:31` | `#define NET_RX_RING_PAD` |
| `NET_RX_RING_SIZE` | macro | `headers/net.h:60` | `#define NET_RX_RING_SIZE` |
| `NET_SOCKADDR_IN_LEN` | macro | `headers/net.h:83` | `#define NET_SOCKADDR_IN_LEN` |
| `NET_SOCKETS` | macro | `headers/net.h:61` | `#define NET_SOCKETS` |
| `NET_SOCK_RX_BUF` | macro | `headers/net.h:59` | `#define NET_SOCK_RX_BUF` |
| `NET_TCP_MSS` | macro | `headers/net.h:55` | `#define NET_TCP_MSS` |
| `NET_TCP_WINDOW` | macro | `headers/net.h:56` | `#define NET_TCP_WINDOW` |
| `NET_TX_MAX` | macro | `headers/net.h:69` | `#define NET_TX_MAX` |
| `NET_TX_SLOTS` | macro | `headers/net.h:36` | `#define NET_TX_SLOTS` |
| `NET_UDP_DGRAM_MAX` | macro | `headers/net.h:79` | `#define NET_UDP_DGRAM_MAX` |
| `NET_UDP_EPHEMERAL_MAX` | macro | `headers/net.h:82` | `#define NET_UDP_EPHEMERAL_MAX` |
| `NET_UDP_EPHEMERAL_MIN` | macro | `headers/net.h:81` | `#define NET_UDP_EPHEMERAL_MIN` |
| `NET_UDP_FD_BASE` | macro | `headers/net.h:80` | `#define NET_UDP_FD_BASE` |
| `NET_UDP_QUEUE` | macro | `headers/net.h:78` | `#define NET_UDP_QUEUE` |
| `NET_UDP_SOCKETS` | macro | `headers/net.h:77` | `#define NET_UDP_SOCKETS` |
| `demux` | function | `headers/net.h:131` | `* segment through the production demux (httpd selftest). */ int net_listen(unsigned short port);` |
| `net6_rx_dropped` | variable | `headers/net.h:164` | `extern unsigned int net6_rx_dropped;` |
| `net_accept` | function | `headers/net.h:134` | `int net_accept(int fd, unsigned long timeout_ms);` |
| `net_accept_nb` | function | `headers/net.h:133` | `int net_accept_nb(int fd);` |
| `net_close` | function | `headers/net.h:125` | `void net_close(int fd);` |
| `net_cmd_dns` | function | `headers/net.h:116` | `void net_cmd_dns(const char *host);` |
| `net_cmd_ping` | function | `headers/net.h:114` | `void net_cmd_ping(const char *ip_text);` |
| `net_cmd_status` | function | `headers/net.h:113` | `void net_cmd_status(void);` |
| `net_connect` | function | `headers/net.h:120` | `int net_connect(const char *host, unsigned short port);` |
| `net_get_addrs` | function | `headers/net.h:115` | `void net_get_addrs(unsigned char mac_out[NET_ETH_ALEN], unsigned char ip_out[4]);` |
| `net_open` | function | `headers/net.h:119` | `int net_open(void);` |
| `net_recv` | function | `headers/net.h:122` | `int net_recv(int fd, char *buf, int len);` |
| `net_recv_timeout` | function | `headers/net.h:124` | `int net_recv_timeout(int fd, char *buf, int len, unsigned long timeout_ms);` |
| `net_register_symbols` | function | `headers/net.h:110` | `void net_register_symbols(void);` |
| `net_rx_dropped` | variable | `headers/net.h:163` | `extern unsigned int net_rx_dropped;` |
| `net_rx_handle_frame` | function | `headers/net.h:159` | `void net_rx_handle_frame(const unsigned char *frame, unsigned len);` |
| `net_send` | function | `headers/net.h:121` | `int net_send(int fd, const char *buf, int len);` |
| `net_sock_seq` | function | `headers/net.h:136` | `int net_sock_seq(int fd, unsigned *seq_out, unsigned *ack_out);` |
| `net_sock_state` | function | `headers/net.h:135` | `int net_sock_state(int fd);` |
| `net_sys_accept` | function | `headers/net.h:146` | `long net_sys_accept(long fd, long sockaddr, long addrlen);` |
| `net_sys_bind` | function | `headers/net.h:144` | `long net_sys_bind(long fd, long sockaddr, long addrlen);` |
| `net_sys_close` | function | `headers/net.h:150` | `long net_sys_close(long fd);` |
| `net_sys_connect` | function | `headers/net.h:143` | `long net_sys_connect(long fd, long sockaddr, long addrlen);` |
| `net_sys_dns` | function | `headers/net.h:152` | `long net_sys_dns(long host);` |
| `net_sys_fcntl` | function | `headers/net.h:108` | `long net_sys_fcntl(long fd, long cmd, long arg);` |
| `net_sys_getpeername` | function | `headers/net.h:105` | `long net_sys_getpeername(long fd, long addr, long lenp);` |
| `net_sys_getsockname` | function | `headers/net.h:104` | `long net_sys_getsockname(long fd, long addr, long lenp);` |
| `net_sys_getsockopt` | function | `headers/net.h:103` | `long net_sys_getsockopt(long fd, long level, long name, long val, long lenp);` |
| `net_sys_ioctl` | function | `headers/net.h:109` | `long net_sys_ioctl(long fd, long req, long arg);` |
| `net_sys_is_socket` | function | `headers/net.h:101` | `int net_sys_is_socket(long fd);` |
| `net_sys_listen` | function | `headers/net.h:145` | `long net_sys_listen(long fd, long backlog);` |
| `net_sys_poll` | function | `headers/net.h:151` | `long net_sys_poll(long fds, long nfds, long timeout_ms);` |
| `net_sys_recvfrom` | function | `headers/net.h:148` | `long net_sys_recvfrom(long fd, long buf, long len, long flags, long from, long fromlen);` |
| `net_sys_sendmmsg` | function | `headers/net.h:107` | `long net_sys_sendmmsg(long fd, long vec, long vlen, long flags);` |
| `net_sys_sendmsg` | function | `headers/net.h:106` | `long net_sys_sendmsg(long fd, long msg, long flags);` |
| `net_sys_sendto` | function | `headers/net.h:147` | `long net_sys_sendto(long fd, long buf, long len, long flags, long to, long tolen);` |
| `net_sys_setsockopt` | function | `headers/net.h:102` | `long net_sys_setsockopt(long fd, long level, long name, long val, long len);` |
| `net_sys_shutdown` | function | `headers/net.h:149` | `long net_sys_shutdown(long fd, long how);` |
| `net_sys_socket` | function | `headers/net.h:142` | `long net_sys_socket(long a1, long a2, long a3);` |
| `net_test_inject_tcp` | function | `headers/net.h:137` | `int net_test_inject_tcp(const unsigned char peer[4], unsigned short pport, unsigned short lport, unsigned char...` |
| `net_time_ms` | function | `headers/net.h:155` | `unsigned long net_time_ms(void);` |
| `ring` | function | `headers/net.h:58` | `* ring (below) is the rtl8139's 8 KB hardware ring, unrelated. */ #define NET_SOCK_RX_BUF 16384 #define...` |
| `stack` | function | `headers/net.h:162` | `* the stack (dropped fragments);` |
| `tls_free_fd` | function | `headers/net.h:170` | `void tls_free_fd(int fd);` |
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
| `RQ_DEPTH` | macro | `headers/percpu_rq.h:45` | `#define RQ_DEPTH` |
| `RQ_RESCAN_PERIOD` | macro | `headers/percpu_rq.h:46` | `#define RQ_RESCAN_PERIOD` |
| `RQ_VALIDATE_ATTEMPTS` | macro | `headers/percpu_rq.h:47` | `#define RQ_VALIDATE_ATTEMPTS` |
| `WQ_NONE_HINT` | macro | `headers/percpu_rq.h:48` | `#define WQ_NONE_HINT` |
| `percpu_rq_t` | struct | `headers/percpu_rq.h:50` | `` |
| `rq_empty` | function | `headers/percpu_rq.h:65` | `int rq_empty(int cpu);` |
| `rq_enqueue` | function | `headers/percpu_rq.h:62` | `void rq_enqueue(int cpu, int pid);` |
| `rq_init` | function | `headers/percpu_rq.h:61` | `void rq_init(void);` |
| `rq_note_poll` | function | `headers/percpu_rq.h:67` | `void rq_note_poll(int cpu);` |
| `rq_pop_local` | function | `headers/percpu_rq.h:63` | `int rq_pop_local(int cpu);` |
| `rq_should_rescan` | function | `headers/percpu_rq.h:66` | `int rq_should_rescan(int cpu);` |
| `rq_stats` | function | `headers/percpu_rq.h:68` | `void rq_stats(int cpu, unsigned long *hits, unsigned long *steals, unsigned long *drops);` |
| `rq_steal_once` | function | `headers/percpu_rq.h:64` | `int rq_steal_once(int self_cpu, int *from_cpu);` |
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
| `rtc_days_from_civil` | function | `headers/rtc.h:18` | `static inline long rtc_days_from_civil(long y, long m, long d)` |
| `rtc_read_date` | function | `headers/rtc.h:11` | `int rtc_read_date(int *year, int *mon, int *day);` |
| `rtc_read_tod` | function | `headers/rtc.h:4` | `int rtc_read_tod(int *hour, int *min, int *sec);` |
| `rtc_wall_seconds` | function | `headers/rtc.h:33` | `int rtc_wall_seconds(unsigned long *out);` |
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
| `BOOT_CPU` | macro | `headers/sched.h:30` | `#define BOOT_CPU` |
| `CLONE_FILES` | macro | `headers/sched.h:198` | `#define CLONE_FILES` |
| `CLONE_VM` | macro | `headers/sched.h:197` | `#define CLONE_VM` |
| `CTX_RBP_OFF` | macro | `headers/sched.h:44` | `#define CTX_RBP_OFF` |
| `CTX_RFLAGS_OFF` | macro | `headers/sched.h:47` | `#define CTX_RFLAGS_OFF` |
| `CTX_RIP_OFF` | macro | `headers/sched.h:45` | `#define CTX_RIP_OFF` |
| `CTX_RSP_OFF` | macro | `headers/sched.h:46` | `#define CTX_RSP_OFF` |
| `DESKTOP_TICK_INTERVAL` | macro | `headers/sched.h:316` | `#define DESKTOP_TICK_INTERVAL` |
| `EXECVE_MAX_ARG` | macro | `headers/sched.h:425` | `#define EXECVE_MAX_ARG` |
| `EXECVE_MAX_ARGS` | macro | `headers/sched.h:424` | `#define EXECVE_MAX_ARGS` |
| `FPU_MXCSR_DEFAULT` | macro | `headers/sched.h:159` | `#define FPU_MXCSR_DEFAULT` |
| `FPU_MXCSR_OFF` | macro | `headers/sched.h:158` | `#define FPU_MXCSR_OFF` |
| `FPU_SAVE_SZ` | macro | `headers/sched.h:157` | `#define FPU_SAVE_SZ` |
| `LINUX_CLONE_CHILD_CLEARTID` | macro | `headers/sched.h:214` | `#define LINUX_CLONE_CHILD_CLEARTID` |
| `LINUX_CLONE_CHILD_SETTID` | macro | `headers/sched.h:217` | `#define LINUX_CLONE_CHILD_SETTID` |
| `LINUX_CLONE_DETACHED` | macro | `headers/sched.h:215` | `#define LINUX_CLONE_DETACHED` |
| `LINUX_CLONE_FILES` | macro | `headers/sched.h:203` | `#define LINUX_CLONE_FILES` |
| `LINUX_CLONE_FORK_OK` | macro | `headers/sched.h:228` | `#define LINUX_CLONE_FORK_OK` |
| `LINUX_CLONE_FS` | macro | `headers/sched.h:202` | `#define LINUX_CLONE_FS` |
| `LINUX_CLONE_IO` | macro | `headers/sched.h:219` | `#define LINUX_CLONE_IO` |
| `LINUX_CLONE_NEWNS` | macro | `headers/sched.h:210` | `#define LINUX_CLONE_NEWNS` |
| `LINUX_CLONE_NEWNS_MASK` | macro | `headers/sched.h:218` | `#define LINUX_CLONE_NEWNS_MASK` |
| `LINUX_CLONE_PARENT` | macro | `headers/sched.h:208` | `#define LINUX_CLONE_PARENT` |
| `LINUX_CLONE_PARENT_SETTID` | macro | `headers/sched.h:213` | `#define LINUX_CLONE_PARENT_SETTID` |
| `LINUX_CLONE_PIDFD` | macro | `headers/sched.h:205` | `#define LINUX_CLONE_PIDFD` |
| `LINUX_CLONE_PTRACE` | macro | `headers/sched.h:206` | `#define LINUX_CLONE_PTRACE` |
| `LINUX_CLONE_SETTLS` | macro | `headers/sched.h:212` | `#define LINUX_CLONE_SETTLS` |
| `LINUX_CLONE_SIGHAND` | macro | `headers/sched.h:204` | `#define LINUX_CLONE_SIGHAND` |
| `LINUX_CLONE_SIGNAL_MASK` | macro | `headers/sched.h:200` | `#define LINUX_CLONE_SIGNAL_MASK` |
| `LINUX_CLONE_SYSVSEM` | macro | `headers/sched.h:211` | `#define LINUX_CLONE_SYSVSEM` |
| `LINUX_CLONE_THREAD` | macro | `headers/sched.h:209` | `#define LINUX_CLONE_THREAD` |
| `LINUX_CLONE_THREAD_OK` | macro | `headers/sched.h:223` | `#define LINUX_CLONE_THREAD_OK` |
| `LINUX_CLONE_UNTRACED` | macro | `headers/sched.h:216` | `#define LINUX_CLONE_UNTRACED` |
| `LINUX_CLONE_VFORK` | macro | `headers/sched.h:207` | `#define LINUX_CLONE_VFORK` |
| `LINUX_CLONE_VM` | macro | `headers/sched.h:201` | `#define LINUX_CLONE_VM` |
| `LINUX_SIGCHLD` | macro | `headers/sched.h:220` | `#define LINUX_SIGCHLD` |
| `MAX_CPUS` | macro | `headers/sched.h:29` | `#define MAX_CPUS` |
| `MAX_PROCS` | macro | `headers/sched.h:25` | `#define MAX_PROCS` |
| `NICE_DEFAULT` | macro | `headers/sched.h:186` | `#define NICE_DEFAULT` |
| `NICE_MAX` | macro | `headers/sched.h:185` | `#define NICE_MAX` |
| `NICE_MIN` | macro | `headers/sched.h:184` | `#define NICE_MIN` |
| `PROC_BLOCKED` | macro | `headers/sched.h:17` | `#define PROC_BLOCKED` |
| `PROC_FPU_OFF` | macro | `headers/sched.h:147` | `#define PROC_FPU_OFF` |
| `PROC_FREE` | macro | `headers/sched.h:14` | `#define PROC_FREE` |
| `PROC_FSBASE_OFF` | macro | `headers/sched.h:155` | `#define PROC_FSBASE_OFF` |
| `PROC_KSTACK_OFF` | macro | `headers/sched.h:142` | `#define PROC_KSTACK_OFF` |
| `PROC_KSTACK_SZ` | macro | `headers/sched.h:26` | `#define PROC_KSTACK_SZ` |
| `PROC_PID_OFF` | macro | `headers/sched.h:154` | `#define PROC_PID_OFF` |
| `PROC_READY` | macro | `headers/sched.h:15` | `#define PROC_READY` |
| `PROC_RUNNING` | macro | `headers/sched.h:16` | `#define PROC_RUNNING` |
| `PROC_SWITCHING` | macro | `headers/sched.h:22` | `#define PROC_SWITCHING` |
| `PROC_T_SIZE` | macro | `headers/sched.h:132` | `#define PROC_T_SIZE` |
| `PROC_ZOMBIE` | macro | `headers/sched.h:18` | `#define PROC_ZOMBIE` |
| `RLIM_AS` | macro | `headers/sched.h:179` | `#define RLIM_AS` |
| `RLIM_CPU` | macro | `headers/sched.h:180` | `#define RLIM_CPU` |
| `RLIM_EXIT_CPU` | macro | `headers/sched.h:182` | `#define RLIM_EXIT_CPU` |
| `RLIM_NOFILE` | macro | `headers/sched.h:181` | `#define RLIM_NOFILE` |
| `RLIM_OP_GET` | macro | `headers/sched.h:178` | `#define RLIM_OP_GET` |
| `RLIM_OP_SET` | macro | `headers/sched.h:177` | `#define RLIM_OP_SET` |
| `SCHED_BASE_QUANTUM` | macro | `headers/sched.h:191` | `#define SCHED_BASE_QUANTUM` |
| `SCHED_H` | macro | `headers/sched.h:2` | `#define SCHED_H` |
| `SCHED_NICE_MULT_CHARGE` | macro | `headers/sched.h:193` | `#define SCHED_NICE_MULT_CHARGE` |
| `SCHED_NICE_MULT_KEY` | macro | `headers/sched.h:192` | `#define SCHED_NICE_MULT_KEY` |
| `SCHED_NICE_OFFSET` | macro | `headers/sched.h:194` | `#define SCHED_NICE_OFFSET` |
| `SECCOMP_BIT` | macro | `headers/sched.h:165` | `#define SECCOMP_BIT(n)` |
| `SECCOMP_MAX` | macro | `headers/sched.h:164` | `#define SECCOMP_MAX` |
| `SECCOMP_MIN` | macro | `headers/sched.h:163` | `#define SECCOMP_MIN` |
| `SECCOMP_OP_ALLOW_ONE` | macro | `headers/sched.h:169` | `#define SECCOMP_OP_ALLOW_ONE` |
| `SECCOMP_OP_DENY_ALL` | macro | `headers/sched.h:170` | `#define SECCOMP_OP_DENY_ALL` |
| `SECCOMP_OP_DENY_ONE` | macro | `headers/sched.h:168` | `#define SECCOMP_OP_DENY_ONE` |
| `TSS_SEL` | macro | `headers/sched.h:372` | `#define TSS_SEL(cpu)` |
| `USER_FAULT_SIGNAL` | macro | `headers/sched.h:420` | `#define USER_FAULT_SIGNAL` |
| `WAITPID_NOCHILD` | macro | `headers/sched.h:450` | `#define WAITPID_NOCHILD` |
| `WAITPID_NONE` | macro | `headers/sched.h:448` | `#define WAITPID_NONE` |
| `__attribute__` | function | `headers/sched.h:375` | `typedef struct __attribute__((packed))` |
| `ap_idle_proc` | variable | `headers/sched.h:356` | `extern proc_t ap_idle_proc[MAX_CPUS];` |
| `aslr_brk_pages` | function | `headers/sched.h:432` | `unsigned long aslr_brk_pages(void);` |
| `aslr_dyn_base` | function | `headers/sched.h:434` | `unsigned long aslr_dyn_base(void);` |
| `aslr_mmap_pages` | function | `headers/sched.h:433` | `unsigned long aslr_mmap_pages(void);` |
| `aslr_stack_bytes` | function | `headers/sched.h:431` | `unsigned long aslr_stack_bytes(void);` |
| `bsp_idtr` | variable | `headers/sched.h:376` | `extern idtr_t bsp_idtr;` |
| `bytes` | function | `headers/sched.h:173` | `* RLIM_AS total user bytes (brk growth + mmap) beyond the load base * RLIM_CPU timer ticks of CPU time, then...` |
| `caller` | function | `headers/sched.h:462` | `* caller (shell mrun) reaps it with do_waitpid. Returns pid or -1. * Programs using mmap/VMA or expecting a shared...` |
| `cpu` | struct | `headers/sched.h:268` | `` |
| `cpu_count` | variable | `headers/sched.h:295` | `extern int cpu_count;` |
| `cpu_idle_ticks` | variable | `headers/sched.h:364` | `extern volatile unsigned long cpu_idle_ticks[MAX_CPUS];` |
| `cpus` | variable | `headers/sched.h:294` | `extern cpu_t cpus[MAX_CPUS];` |
| `ctx_regs_t` | struct | `headers/sched.h:33` | `` |
| `current_pid` | macro | `headers/sched.h:312` | `#define current_pid` |
| `do_clone` | function | `headers/sched.h:411` | `long do_clone(long flags, long newsp);` |
| `do_execve` | function | `headers/sched.h:440` | `long do_execve(char *kpath, int kargc, char **kargv);` |
| `do_exit` | function | `headers/sched.h:410` | `void do_exit(int code);` |
| `do_fork` | function | `headers/sched.h:412` | `long do_fork(void);` |
| `do_fork_ex` | function | `headers/sched.h:413` | `long do_fork_ex(uint64_t set_tid, uint64_t clear_tid);` |
| `do_group_exit` | function | `headers/sched.h:416` | `void do_group_exit(int code);` |
| `do_kill` | function | `headers/sched.h:452` | `int do_kill(int pid);` |
| `do_kill_code` | function | `headers/sched.h:418` | `int do_kill_code(int pid, int code);` |
| `do_linux_clone` | function | `headers/sched.h:414` | `long do_linux_clone(unsigned long flags, unsigned long newsp, unsigned long ptid, unsigned long ctid, unsigned long...` |
| `do_thread_spawn` | function | `headers/sched.h:441` | `long do_thread_spawn(unsigned long fn, unsigned long stack, unsigned long arg);` |
| `do_waitpid` | function | `headers/sched.h:443` | `int do_waitpid(int pid);` |
| `do_waitpid_linux` | function | `headers/sched.h:451` | `int do_waitpid_linux(int pid, int nohang, int *found);` |
| `do_waitpid_nb` | function | `headers/sched.h:444` | `int do_waitpid_nb(int pid);` |
| `entry` | function | `headers/sched.h:135` | `* private view with one KFILE ref per live entry (0 on OOM), release * drops the view at reap, cloexec closes marked...` |
| `failure` | function | `headers/sched.h:439` | `* failure (negative errno);` |
| `first` | function | `headers/sched.h:232` | `* address first (SYSCALL_FRAME_WORDS in syscall_asm.h). It ends exactly at * the saved top (sc_top_save[pid]);` |
| `fork_child_settid` | function | `headers/sched.h:421` | `void fork_child_settid(void);` |
| `gdb_dump_report` | function | `headers/sched.h:384` | `void gdb_dump_report(unsigned long addr, unsigned long len);` |
| `gdb_regs_report` | function | `headers/sched.h:383` | `void gdb_regs_report(int pid);` |
| `group` | function | `headers/sched.h:108` | `* process is its own group (tgid == pid);` |
| `irqstat_report` | function | `headers/sched.h:382` | `void irqstat_report(void);` |
| `isr_cnt_kbd` | variable | `headers/sched.h:385` | `extern volatile unsigned long isr_cnt_kbd;` |
| `isr_cnt_mouse` | variable | `headers/sched.h:386` | `extern volatile unsigned long isr_cnt_mouse;` |
| `isr_cnt_sb16` | variable | `headers/sched.h:387` | `extern volatile unsigned long isr_cnt_sb16;` |
| `kfd_view_cloexec` | function | `headers/sched.h:140` | `void kfd_view_cloexec(void);` |
| `kfd_view_copy` | function | `headers/sched.h:138` | `int kfd_view_copy(proc_t *child, proc_t *parent);` |
| `kfd_view_release` | function | `headers/sched.h:139` | `void kfd_view_release(proc_t *p);` |
| `kfd_view_root` | function | `headers/sched.h:141` | `kfd_view_t *kfd_view_root(void);` |
| `kfd_view_t` | type_alias | `headers/sched.h:11` | `typedef struct kfd_view kfd_view_t;` |
| `kstack_report` | function | `headers/sched.h:380` | `void kstack_report(void);` |
| `limit` | type_alias | `headers/sched.h:375` | `typedef struct __attribute__((packed)) { uint16_t limit;` |
| `mm_view_claim_current` | function | `headers/sched.h:417` | `void mm_view_claim_current(void);` |
| `proc_count` | variable | `headers/sched.h:334` | `extern int proc_count;` |
| `proc_create` | function | `headers/sched.h:390` | `int proc_create(const char *name, int parent_pid);` |
| `proc_get` | function | `headers/sched.h:391` | `proc_t *proc_get(int pid);` |
| `proc_t` | struct | `headers/sched.h:50` | `` |
| `procs` | variable | `headers/sched.h:333` | `extern proc_t procs[MAX_PROCS];` |
| `pt_clone_user` | function | `headers/sched.h:456` | `uint64_t pt_clone_user(uint64_t parent_cr3);` |
| `pt_free_user` | function | `headers/sched.h:457` | `void pt_free_user(uint64_t cr3);` |
| `resume_iretq` | function | `headers/sched.h:408` | `void resume_iretq(void);` |

Next: [SYMBOLS_p7.md](SYMBOLS_p7.md)

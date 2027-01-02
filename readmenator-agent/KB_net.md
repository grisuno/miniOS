# Subsystem: net

## net/net.c
- Doc: MiniOS network stack: virtio-net preferred, rtl8139 fallback, under
- Layer: utility
- Language: c
- Symbols:
  - `net_driver` (struct, line 34)
  - `net_arp_entry` (struct, line 118)
  - `net_dns_state` (struct, line 253)
  - `net_tcp_sock` (struct, line 442)
  - `net_udp_dgram` (struct, line 473)
  - `net_udp_sock` (struct, line 481)
  - `net_unix_pair` (struct, line 499)
  - `rtl_start` (function, line 45) `static int rtl_start(void)`
  - `rtl_describe` (function, line 46) `static void rtl_describe(void)`
  - `vnet_describe` (function, line 47) `static void vnet_describe(void)`
  - `net_drv_send` (function, line 59) `static int net_drv_send(const unsigned char *frame, unsigned len)`
  - `net_drv_poll` (function, line 63) `static void net_drv_poll(void)`
  - `net_drv_present` (function, line 67) `static int net_drv_present(void)`
  - `net_counters` (function, line 71) `void net_counters(unsigned int *tx_frames, unsigned int *rx_frames)`
  - `net_put16` (function, line 80) `static void net_put16(unsigned char *p, unsigned short v)`
  - `net_put32` (function, line 85) `static void net_put32(unsigned char *p, unsigned int v)`
  - `net_get16` (function, line 92) `static unsigned short net_get16(const unsigned char *p)`
  - `net_get32` (function, line 96) `static unsigned int net_get32(const unsigned char *p)`
  - `net_checksum` (function, line 101) `unsigned short net_checksum(const void *data, unsigned len)`
  - `net_arp_store` (function, line 126) `static void net_arp_store(const unsigned char *ip, const unsigned char *mac)`
  - `net_arp_lookup` (function, line 141) `static int net_arp_lookup(const unsigned char *ip, unsigned char *mac_out)`
  - `net_arp_request` (function, line 152) `static void net_arp_request(const unsigned char *ip)`
  - `net_link_mac` (function, line 169) `const unsigned char *net_link_mac(void)`
  - `net_link_send` (function, line 170) `int net_link_send(const unsigned char *frame, unsigned len)`
  - `net_link_poll` (function, line 171) `void net_link_poll(void)`
  - `net_link_up` (function, line 172) `int net_link_up(void)`
  - `net_link_forget` (function, line 173) `void net_link_forget(void)`
  - `net_arp_resolve` (function, line 176) `static int net_arp_resolve(const unsigned char *ip, unsigned char *mac_out)`
  - `net_ip_send` (function, line 203) `static int net_ip_send(const unsigned char *dip, unsigned char proto,
                       cons...`
  - `net_udp_send` (function, line 240) `static int net_udp_send(const unsigned char *dip, unsigned short sport,
                        u...`
  - `net_dns_parse` (function, line 262) `static void net_dns_parse(const unsigned char *data, unsigned len)`
  - `net_dns_resolve` (function, line 300) `static int net_dns_resolve(const char *host, unsigned char ip_out[4])`
  - `net_icmp_rx` (function, line 382) `static void net_icmp_rx(const unsigned char *ip, unsigned len)`
  - `net_ping` (function, line 411) `static int net_ping(const unsigned char ip[4])`
  - `net_next_cookie` (function, line 527) `static unsigned long long net_next_cookie(void)`
  - `net_sock_alloc` (function, line 531) `static struct net_tcp_sock *net_sock_alloc(void)`
  - `net_sock_index` (function, line 547) `static int net_sock_index(const struct net_tcp_sock *s)`
  - `net_tcp_checksum` (function, line 556) `static unsigned short net_tcp_checksum(const unsigned char *src, const unsigned char *dst,
      ...`
  - `net_udp_checksum_ok` (function, line 572) `static int net_udp_checksum_ok(const unsigned char *src, const unsigned char *dst,
              ...`
  - `net_tcp_window` (function, line 589) `static unsigned net_tcp_window(const struct net_tcp_sock *s)`
  - `net_tcp_xmit` (function, line 593) `static int net_tcp_xmit(struct net_tcp_sock *s, unsigned flags,
                        const uns...`
  - `net_tcp_consumed` (function, line 630) `static void net_tcp_consumed(struct net_tcp_sock *s, unsigned n)`
  - `net_tcp_rx` (function, line 637) `static void net_tcp_rx(const unsigned char *ip, unsigned len)`
  - `net_tcp_passive_open` (function, line 770) `static int net_tcp_passive_open(struct net_tcp_sock *ls,
        const unsigned char peer[4], uns...`
  - `net_tcp_connect_into` (function, line 794) `static int net_tcp_connect_into(struct net_tcp_sock *s, const unsigned char ip[4],
              ...`
  - `net_tcp_send` (function, line 821) `static int net_tcp_send(struct net_tcp_sock *s, const char *buf, int len)`
  - `net_tcp_recv` (function, line 847) `static int net_tcp_recv(struct net_tcp_sock *s, char *buf, int len)`
  - `net_tcp_close` (function, line 883) `static void net_tcp_close(struct net_tcp_sock *s)`
  - `net_rx_handle_frame` (function, line 903) `void net_rx_handle_frame(const unsigned char *frame, unsigned len)`
  - `net_open` (function, line 974) `int net_open(void)`
  - `net_connect` (function, line 980) `int net_connect(const char *host, unsigned short port)`
  - `net_send` (function, line 989) `int net_send(int fd, const char *buf, int len)`
  - `net_recv` (function, line 994) `int net_recv(int fd, char *buf, int len)`
  - `net_recv_timeout` (function, line 999) `int net_recv_timeout(int fd, char *buf, int len, unsigned long timeout_ms)`
  - `net_close` (function, line 1004) `void net_close(int fd)`
  - `net_listen` (function, line 1015) `int net_listen(unsigned short port)`
  - `net_accept_nb` (function, line 1030) `int net_accept_nb(int fd)`
  - `polling` (function, line 1047) `* without polling (the peer's ACK arrives through the driver poll). */
int net_accept(int fd, uns...`
  - `net_sock_state` (function, line 1064) `int net_sock_state(int fd)`
  - `net_fd_udp` (function, line 1188) `static int net_fd_udp(long fd)`
  - `net_sys_is_socket` (function, line 1194) `int net_sys_is_socket(long fd)`
  - `net_udp_alloc` (function, line 1198) `static struct net_udp_sock *net_udp_alloc(void)`
  - `net_udp_ephemeral` (function, line 1213) `static unsigned short net_udp_ephemeral(void)`
  - `net_udp_deliver` (function, line 1229) `static int net_udp_deliver(const unsigned char sip[4], unsigned short sport,
                    ...`
  - `net_put_sockaddr` (function, line 1251) `static void net_put_sockaddr(unsigned char *sa, const unsigned char ip[4], unsigned short port)`
  - `net_store_sockaddr` (function, line 1261) `static long net_store_sockaddr(long addr, long lenp, const unsigned char ip[4],
                 ...`
  - `net_load_sockaddr` (function, line 1278) `static long net_load_sockaddr(long addr, long len, unsigned char ip[4], unsigned short *port)`
  - `net_sys_socket` (function, line 1315) `long net_sys_socket(long a1, long a2, long a3)`
  - `net_sys_connect` (function, line 1342) `long net_sys_connect(long fd, long sockaddr, long addrlen)`
  - `net_sys_bind` (function, line 1390) `long net_sys_bind(long fd, long sockaddr, long addrlen)`
  - `net_sys_listen` (function, line 1412) `long net_sys_listen(long fd, long backlog)`
  - `net_sys_accept` (function, line 1423) `long net_sys_accept(long fd, long sockaddr, long addrlen)`
  - `net_sys_accept4` (function, line 1441) `long net_sys_accept4(long fd, long sockaddr, long addrlen, long flags)`
  - `net_send_bytes` (function, line 1460) `static long net_send_bytes(long fd, const unsigned char *buf, long len,
                         ...`
  - `net_sys_sendto` (function, line 1488) `long net_sys_sendto(long fd, long buf, long len, long flags, long to, long tolen)`
  - `net_socket_recv_core` (function, line 1507) `static long net_socket_recv_core(long fd, long buf, long len, long flags,
                       ...`
  - `net_sys_recvfrom` (function, line 1570) `long net_sys_recvfrom(long fd, long buf, long len, long flags, long from, long fromlen)`
  - `net_gather_msg` (function, line 1594) `static long net_gather_msg(long msg, unsigned char *kbuf, long cap)`
  - `net_sys_sendmsg` (function, line 1614) `long net_sys_sendmsg(long fd, long msg, long flags)`
  - `net_sys_sendmmsg` (function, line 1729) `long net_sys_sendmmsg(long fd, long vec, long vlen, long flags)`
  - `net_sys_shutdown` (function, line 1745) `long net_sys_shutdown(long fd, long how)`
  - `net_sys_close` (function, line 1755) `long net_sys_close(long fd)`
  - `net_sys_setsockopt` (function, line 1771) `long net_sys_setsockopt(long fd, long level, long name, long val, long len)`
  - `net_sys_getsockopt` (function, line 1806) `long net_sys_getsockopt(long fd, long level, long name, long val, long lenp)`
  - `net_sys_getsockname` (function, line 1853) `long net_sys_getsockname(long fd, long addr, long lenp)`
  - `net_sys_getpeername` (function, line 1862) `long net_sys_getpeername(long fd, long addr, long lenp)`
  - `net_sys_fcntl` (function, line 1880) `long net_sys_fcntl(long fd, long cmd, long arg)`
  - `net_sys_ioctl` (function, line 1912) `long net_sys_ioctl(long fd, long req, long arg)`
  - `net_socket_revents` (function, line 1946) `static unsigned short net_socket_revents(long fd)`
  - `net_sys_is_unix` (function, line 1979) `int net_sys_is_unix(long fd)`
  - `net_unix_of` (function, line 1984) `static struct net_unix_pair *net_unix_of(long fd)`
  - `net_unix_end` (function, line 1990) `static int net_unix_end(long fd)`
  - `net_sys_unix_socketpair` (function, line 1994) `long net_sys_unix_socketpair(long family, long type, long protocol, long sv)`
  - `net_unix_take` (function, line 2042) `static unsigned net_unix_take(pipe_ring_t *r, unsigned char *dst,
                              u...`
  - `net_unix_recv_core` (function, line 2052) `static long net_unix_recv_core(long fd, long buf, long len, long flags,
                         ...`
  - `net_sys_unix_recv` (function, line 2088) `long net_sys_unix_recv(long fd, long buf, long len, long flags)`
  - `net_sys_unix_send` (function, line 2097) `long net_sys_unix_send(long fd, long buf, long len, long flags)`
  - `net_sys_unix_revents` (function, line 2136) `int net_sys_unix_revents(long fd)`
  - `net_unix_close` (function, line 2152) `static long net_unix_close(long fd)`
  - `net_sys_unix_fcntl` (function, line 2170) `long net_sys_unix_fcntl(long fd, long cmd, long arg)`
  - `net_sys_unix_ioctl` (function, line 2184) `long net_sys_unix_ioctl(long fd, long req, long arg)`
  - `net_fd_cookie` (function, line 2206) `unsigned long long net_fd_cookie(long fd)`
  - `net_fd_revents` (function, line 2220) `int net_fd_revents(long fd)`
  - `net_sys_poll` (function, line 2233) `long net_sys_poll(long fds, long nfds, long timeout_ms)`
  - `net_sys_dns` (function, line 2278) `long net_sys_dns(long host)`
  - `net_parse_ip` (function, line 2289) `static int net_parse_ip(const char *text, unsigned char ip[4])`
  - `net_cmd_status` (function, line 2314) `void net_cmd_status(void)`
  - `net_get_addrs` (function, line 2340) `void net_get_addrs(unsigned char mac_out[NET_ETH_ALEN], unsigned char ip_out[4])`
  - `net_cmd_ping` (function, line 2346) `void net_cmd_ping(const char *ip_text)`
  - `net_cmd_dns` (function, line 2357) `void net_cmd_dns(const char *host)`
  - `net_register_symbols` (function, line 2370) `void net_register_symbols(void)`
  - `net_init` (function, line 2378) `void net_init(void)`
  - `net_fd_unix` (function, line 517) `static int net_fd_unix(long fd);`
  - `NET_TCP_CLOSED` (macro, line 434) `#define NET_TCP_CLOSED`
  - `NET_TCP_SYN_SENT` (macro, line 435) `#define NET_TCP_SYN_SENT`
  - `NET_TCP_ESTABLISHED` (macro, line 436) `#define NET_TCP_ESTABLISHED`
  - `NET_TCP_FIN_SENT` (macro, line 437) `#define NET_TCP_FIN_SENT`
  - `NET_TCP_DEAD` (macro, line 438) `#define NET_TCP_DEAD`
  - `NET_TCP_LISTEN` (macro, line 439) `#define NET_TCP_LISTEN`
  - `NET_TCP_SYN_RCVD` (macro, line 440) `#define NET_TCP_SYN_RCVD`
  - `LNX_AF_UNIX` (macro, line 1116) `#define LNX_AF_UNIX`
  - `LNX_AF_INET` (macro, line 1117) `#define LNX_AF_INET`
  - `LNX_SOCK_STREAM` (macro, line 1118) `#define LNX_SOCK_STREAM`
  - `LNX_SOCK_DGRAM` (macro, line 1119) `#define LNX_SOCK_DGRAM`
  - `LNX_SOCK_TYPE_MASK` (macro, line 1120) `#define LNX_SOCK_TYPE_MASK`
  - `LNX_SOCK_NONBLOCK` (macro, line 1121) `#define LNX_SOCK_NONBLOCK`
  - `LNX_SOCK_CLOEXEC` (macro, line 1122) `#define LNX_SOCK_CLOEXEC`
  - `LNX_IPPROTO_TCP` (macro, line 1123) `#define LNX_IPPROTO_TCP`
  - `LNX_IPPROTO_UDP` (macro, line 1124) `#define LNX_IPPROTO_UDP`
  - `LNX_MSG_PEEK` (macro, line 1125) `#define LNX_MSG_PEEK`
  - `LNX_MSG_TRUNC` (macro, line 1126) `#define LNX_MSG_TRUNC`
  - `LNX_MSG_DONTWAIT` (macro, line 1127) `#define LNX_MSG_DONTWAIT`
  - `LNX_MSG_NOSIGNAL` (macro, line 1128) `#define LNX_MSG_NOSIGNAL`
  - `LNX_SOL_SOCKET` (macro, line 1129) `#define LNX_SOL_SOCKET`
  - `LNX_SO_REUSEADDR` (macro, line 1130) `#define LNX_SO_REUSEADDR`
  - `LNX_SO_TYPE` (macro, line 1131) `#define LNX_SO_TYPE`
  - `LNX_SO_ERROR` (macro, line 1132) `#define LNX_SO_ERROR`
  - `LNX_SO_SNDBUF` (macro, line 1133) `#define LNX_SO_SNDBUF`
  - `LNX_SO_RCVBUF` (macro, line 1134) `#define LNX_SO_RCVBUF`
  - `LNX_SO_KEEPALIVE` (macro, line 1135) `#define LNX_SO_KEEPALIVE`
  - `LNX_SO_LINGER` (macro, line 1136) `#define LNX_SO_LINGER`
  - `LNX_SO_RCVTIMEO` (macro, line 1137) `#define LNX_SO_RCVTIMEO`
  - `LNX_SO_SNDTIMEO` (macro, line 1138) `#define LNX_SO_SNDTIMEO`
  - `LNX_IPPROTO_IP` (macro, line 1139) `#define LNX_IPPROTO_IP`
  - `LNX_IP_TOS` (macro, line 1140) `#define LNX_IP_TOS`
  - `LNX_IP_TTL` (macro, line 1141) `#define LNX_IP_TTL`
  - `LNX_IP_MTU_DISCOVER` (macro, line 1142) `#define LNX_IP_MTU_DISCOVER`
  - `LNX_IP_RECVERR` (macro, line 1143) `#define LNX_IP_RECVERR`
  - `NET_IP_DEFAULT_TTL` (macro, line 1144) `#define NET_IP_DEFAULT_TTL`
  - `LNX_TCP_NODELAY` (macro, line 1145) `#define LNX_TCP_NODELAY`
  - `LNX_TCP_KEEPIDLE` (macro, line 1146) `#define LNX_TCP_KEEPIDLE`
  - `LNX_TCP_KEEPINTVL` (macro, line 1147) `#define LNX_TCP_KEEPINTVL`
  - `LNX_TCP_KEEPCNT` (macro, line 1148) `#define LNX_TCP_KEEPCNT`
  - `LNX_O_RDWR` (macro, line 1149) `#define LNX_O_RDWR`
  - `LNX_O_NONBLOCK` (macro, line 1150) `#define LNX_O_NONBLOCK`
  - `LNX_FD_CLOEXEC` (macro, line 1151) `#define LNX_FD_CLOEXEC`
  - `LNX_F_GETFD` (macro, line 1152) `#define LNX_F_GETFD`
  - `LNX_F_SETFD` (macro, line 1153) `#define LNX_F_SETFD`
  - `LNX_F_GETFL` (macro, line 1154) `#define LNX_F_GETFL`
  - `LNX_F_SETFL` (macro, line 1155) `#define LNX_F_SETFL`
  - `LNX_POLLIN` (macro, line 1156) `#define LNX_POLLIN`
  - `LNX_POLLOUT` (macro, line 1157) `#define LNX_POLLOUT`
  - `LNX_POLLERR` (macro, line 1158) `#define LNX_POLLERR`
  - `LNX_POLLHUP` (macro, line 1159) `#define LNX_POLLHUP`
  - `LNX_POLLNVAL` (macro, line 1160) `#define LNX_POLLNVAL`
  - `LNX_EBADF` (macro, line 1161) `#define LNX_EBADF`
  - `LNX_EMFILE` (macro, line 1162) `#define LNX_EMFILE`
  - `LNX_EAGAIN` (macro, line 1163) `#define LNX_EAGAIN`
  - `LNX_EFAULT` (macro, line 1164) `#define LNX_EFAULT`
  - `LNX_EINVAL` (macro, line 1165) `#define LNX_EINVAL`
  - `LNX_EPIPE` (macro, line 1166) `#define LNX_EPIPE`
  - `LNX_EDESTADDRREQ` (macro, line 1167) `#define LNX_EDESTADDRREQ`
  - `LNX_EMSGSIZE` (macro, line 1168) `#define LNX_EMSGSIZE`
  - `LNX_ENOPROTOOPT` (macro, line 1169) `#define LNX_ENOPROTOOPT`
  - `LNX_EPROTONOSUPPORT` (macro, line 1170) `#define LNX_EPROTONOSUPPORT`
  - `LNX_EOPNOTSUPP` (macro, line 1171) `#define LNX_EOPNOTSUPP`
  - `LNX_EAFNOSUPPORT` (macro, line 1172) `#define LNX_EAFNOSUPPORT`
  - `LNX_EISCONN` (macro, line 1173) `#define LNX_EISCONN`
  - `LNX_ENOTCONN` (macro, line 1174) `#define LNX_ENOTCONN`
  - `LNX_ETIMEDOUT` (macro, line 1175) `#define LNX_ETIMEDOUT`
  - `LNX_ECONNREFUSED` (macro, line 1176) `#define LNX_ECONNREFUSED`
  - `LNX_EALREADY` (macro, line 1177) `#define LNX_EALREADY`
  - `LNX_EINPROGRESS` (macro, line 1178) `#define LNX_EINPROGRESS`
  - `NET_SEND_FLAGS_OK` (macro, line 1179) `#define NET_SEND_FLAGS_OK`
  - `NET_UNIX_FLAGS_OK` (macro, line 1180) `#define NET_UNIX_FLAGS_OK`
  - `NET_RECV_FLAGS_OK` (macro, line 1181) `#define NET_RECV_FLAGS_OK`
  - `LNX_FIONREAD` (macro, line 1901) `#define LNX_FIONREAD`
  - `LNX_FIONBIO` (macro, line 1902) `#define LNX_FIONBIO`
  - `LNX_FIONCLEX` (macro, line 1903) `#define LNX_FIONCLEX`
  - `LNX_FIOCLEX` (macro, line 1904) `#define LNX_FIOCLEX`
  - `LNX_ENOTTY` (macro, line 1905) `#define LNX_ENOTTY`
- Depends on: `headers/dhcp_msg.h`, `headers/drivers/intel_nic.h`, `headers/drivers/virtio_net.h`, `headers/net.h`, `headers/net/net_config.h`, `headers/net/rtl8139.h`, `headers/sched.h`, `headers/tls.h`

## net/net_config.c
- Doc: Docstring: net_config.c - IPv4 configuration over DHCP.
- Layer: infrastructure
- Language: c
- Symbols:
  - `is_zero` (function, line 45) `static int is_zero(const unsigned char ip[4])`
  - `net_config_dns` (function, line 49) `const unsigned char *net_config_dns(void)`
  - `publish_dns` (function, line 55) `static void publish_dns(void)`
  - `net_config_prefer_dns` (function, line 68) `void net_config_prefer_dns(const unsigned char ip[4])`
  - `net_config_waiting` (function, line 73) `int net_config_waiting(void)`
  - `net_config_rx` (function, line 77) `void net_config_rx(const unsigned char *data, unsigned len)`
  - `send_request` (function, line 87) `static int send_request(int type, const unsigned char *want, const unsigned char *server)`
  - `exchange` (function, line 121) `static int exchange(int type, int reply_type, const unsigned char *want, const unsigned char *ser...`
  - `adopt` (function, line 136) `static void adopt(void)`
  - `acquire` (function, line 147) `static int acquire(int tries)`
  - `report` (function, line 168) `static void report(void)`
  - `net_config_update` (function, line 179) `void net_config_update(int boot)`
  - `net_config_renew` (function, line 191) `int net_config_renew(void)`
  - `ANSWER_MS` (macro, line 15) `#define ANSWER_MS`
  - `TRIES_BOOT` (macro, line 16) `#define TRIES_BOOT`
  - `TRIES_LATER` (macro, line 17) `#define TRIES_LATER`
  - `RETRY_MS` (macro, line 18) `#define RETRY_MS`
  - `CABLE_MS` (macro, line 20) `#define CABLE_MS`
  - `RENEW_MAX_S` (macro, line 21) `#define RENEW_MAX_S`
  - `ETH_LEN` (macro, line 23) `#define ETH_LEN`
  - `IP_LEN` (macro, line 24) `#define IP_LEN`
  - `UDP_LEN` (macro, line 25) `#define UDP_LEN`
  - `IP_TTL` (macro, line 26) `#define IP_TTL`
  - `FRAME_LEN` (macro, line 27) `#define FRAME_LEN`
  - `RESOLV_PATH` (macro, line 29) `#define RESOLV_PATH`
  - `RESOLV_TMP` (macro, line 30) `#define RESOLV_TMP`
  - `RESOLV_MAX` (macro, line 31) `#define RESOLV_MAX`
- Depends on: `headers/dhcp_msg.h`, `headers/net.h`, `headers/net/net_config.h`, `headers/randmix.h`

## net/rtl8139.c
- Doc: outl_port: Byte/word port I/O comes from kernel.h (outb/inb/outw/inw, same asm). * Only the...
- Layer: utility
- Language: c
- Symbols:
  - `outl_port` (function, line 29) `static void outl_port(unsigned short port, unsigned int val)`
  - `inl_port` (function, line 33) `static unsigned int inl_port(unsigned short port)`
  - `rtl_reg8` (function, line 39) `static unsigned char rtl_reg8(unsigned short off)`
  - `rtl_reg8_w` (function, line 40) `static void rtl_reg8_w(unsigned short off, unsigned char v)`
  - `rtl_reg16` (function, line 41) `static unsigned short rtl_reg16(unsigned short off)`
  - `rtl_reg16_w` (function, line 42) `static void rtl_reg16_w(unsigned short off, unsigned short v)`
  - `rtl_reg32` (function, line 43) `static unsigned int rtl_reg32(unsigned short off)`
  - `rtl_reg32_w` (function, line 44) `static void rtl_reg32_w(unsigned short off, unsigned int v)`
  - `rtl_find` (function, line 58) `static unsigned short rtl_find(void)`
  - `deleted` (function, line 79) `* been deleted (a second base/per-ms pair beside ktime's is a second
 * clock, and drivers must n...`
  - `rtl_present` (function, line 107) `int rtl_present(void)`
  - `rtl_reset` (function, line 111) `static void rtl_reset(void)`
  - `rtl_init` (function, line 120) `void rtl_init(void)`
  - `rtl_tx_wait` (function, line 168) `static int rtl_tx_wait(unsigned slot, unsigned long deadline)`
  - `rtl_send` (function, line 177) `int rtl_send(const unsigned char *frame, unsigned len)`
  - `rtl_get_mac` (function, line 205) `void rtl_get_mac(unsigned char out[NET_ETH_ALEN])`
  - `rtl_iobase` (function, line 210) `unsigned short rtl_iobase(void)`
  - `rtl_counters` (function, line 214) `void rtl_counters(unsigned int *tx_frames, unsigned int *rx_frames)`
  - `rtl_poll` (function, line 238) `void rtl_poll(void)`
  - `RTL_REG_CR` (macro, line 46) `#define RTL_REG_CR`
  - `RTL_REG_TSD0` (macro, line 47) `#define RTL_REG_TSD0`
  - `RTL_REG_TSAD0` (macro, line 48) `#define RTL_REG_TSAD0`
  - `RTL_REG_RBSTART` (macro, line 49) `#define RTL_REG_RBSTART`
  - `RTL_REG_CAPR` (macro, line 50) `#define RTL_REG_CAPR`
  - `RTL_REG_CBR` (macro, line 51) `#define RTL_REG_CBR`
  - `RTL_REG_9346CR` (macro, line 52) `#define RTL_REG_9346CR`
  - `RTL_REG_CONFIG1` (macro, line 53) `#define RTL_REG_CONFIG1`
  - `RTL_MIN_FRAME` (macro, line 99) `#define RTL_MIN_FRAME`
  - `RTL_TX_YIELD_EVERY` (macro, line 166) `#define RTL_TX_YIELD_EVERY`
- Depends on: `headers/drivers/pci.h`, `headers/net.h`, `headers/net/rtl8139.h`, `headers/sched.h`

## net/tls.c
- Doc: TLS 1.2 client sessions for MiniOS.
- Layer: utility
- Language: c
- Symbols:
  - `tls_fail` (function, line 25) `static void tls_fail(struct tls_session *s, const char *stage, const char *reason)`
  - `tls_fd_of` (function, line 33) `static int tls_fd_of(const struct tls_session *s)`
  - `tls_free_fd` (function, line 40) `void tls_free_fd(int fd)`
  - `tls_aad` (function, line 52) `static void tls_aad(unsigned char aad[13], int type, unsigned long long seq,
                    ...`
  - `tls_send_record` (function, line 66) `static int tls_send_record(struct tls_session *s, int type,
                           const unsi...`
  - `tls_send_raw_record` (function, line 95) `static int tls_send_raw_record(struct tls_session *s, int type,
                               co...`
  - `tls_read_record` (function, line 114) `static int tls_read_record(struct tls_session *s, int fd, int deadline_ms)`
  - `exchange` (function, line 173) `* key exchange (ClientHello, ClientKeyExchange) go out in plaintext
 * records, as TLS 1.2 requir...`
  - `build_client_hello` (function, line 190) `static int build_client_hello(struct tls_session *s, unsigned char *out)`
  - `client_finish_flight` (function, line 244) `static int client_finish_flight(struct tls_session *s)`
  - `parse_server_hello` (function, line 340) `static int parse_server_hello(struct tls_session *s,
                              const unsigned...`
  - `parse_certificate` (function, line 370) `static int parse_certificate(struct tls_session *s,
                             const unsigned c...`
  - `parse_server_key_exchange` (function, line 401) `static int parse_server_key_exchange(struct tls_session *s,
                                     ...`
  - `tls_handshake` (function, line 466) `int tls_handshake(int fd, const char *host)`
  - `tls_send` (function, line 687) `int tls_send(int fd, const char *buf, int len)`
  - `tls_recv` (function, line 696) `int tls_recv(int fd, char *buf, int len)`
  - `tls_sys_handshake` (function, line 772) `long tls_sys_handshake(long fd, long host)`
  - `tls_sys_send` (function, line 777) `long tls_sys_send(long fd, long buf, long len)`
  - `tls_sys_recv` (function, line 782) `long tls_sys_recv(long fd, long buf, long len)`
  - `tls_rdtsc` (function, line 789) `static inline unsigned long long tls_rdtsc(void)`
  - `tls_random` (function, line 795) `void tls_random(unsigned char *out, unsigned len)`
  - `outb` (function, line 810) `static inline void outb(unsigned short port, unsigned char v)`
  - `inb` (function, line 813) `static inline unsigned char inb(unsigned short port)`
  - `cmos_read` (function, line 821) `static inline unsigned char cmos_read(unsigned char reg)`
  - `tls_now_days` (function, line 826) `long tls_now_days(void)`
  - `number` (function, line 64) `* The nonce_explicit is the sequence number (RFC 5288 allows it and * OpenSSL uses it);`
  - `PORT_IO_DEFINED` (macro, line 809) `#define PORT_IO_DEFINED`
- Depends on: `headers/tls.h`, `headers/tls_port.h`, `headers/tls_roots.h`

## net/tls_crypto.c
- Doc: the crypto behind the kernel TLS 1.2 client.
- Layer: utility
- Language: c
- Symbols:
  - `mont_ctx` (struct, line 655)
  - `ec_curve` (struct, line 838)
  - `jpt` (struct, line 859)
  - `gf128` (struct, line 316)
  - `sha256_rotr` (function, line 33) `static unsigned sha256_rotr(unsigned x, unsigned n)`
  - `sha256_init` (function, line 37) `void sha256_init(struct sha256_ctx *c)`
  - `sha256_block` (function, line 50) `static void sha256_block(struct sha256_ctx *c, const unsigned char *p)`
  - `sha256_update` (function, line 80) `void sha256_update(struct sha256_ctx *c, const unsigned char *data, unsigned len)`
  - `sha256_final` (function, line 105) `void sha256_final(struct sha256_ctx *c, unsigned char out[32])`
  - `sha256` (function, line 126) `void sha256(const unsigned char *data, unsigned len, unsigned char out[32])`
  - `hmac_sha256` (function, line 135) `void hmac_sha256(const unsigned char *key, unsigned klen,
                 const unsigned char *d...`
  - `p_hash` (function, line 165) `static void p_hash(const unsigned char *secret, unsigned secret_len,
                   const uns...`
  - `tls_prf` (function, line 188) `void tls_prf(const unsigned char *secret, unsigned secret_len,
             const char *label, co...`
  - `aes_xtime` (function, line 230) `static unsigned aes_xtime(unsigned x)`
  - `aes_key_expand` (function, line 235) `static void aes_key_expand(const unsigned char key[16], unsigned rk[44])`
  - `aes_mixcol` (function, line 253) `static void aes_mixcol(unsigned a0, unsigned a1, unsigned a2, unsigned a3,
                      ...`
  - `aes128_encrypt_block` (function, line 263) `void aes128_encrypt_block(const unsigned char key[16],
                          const unsigned c...`
  - `gf_shift_right` (function, line 321) `static gf128 gf_shift_right(gf128 v)`
  - `gf_mul` (function, line 334) `static gf128 gf_mul(gf128 z, gf128 h)`
  - `gf_put` (function, line 351) `static gf128 gf_put(const unsigned char *p)`
  - `ghash_blocks` (function, line 361) `static gf128 ghash_blocks(gf128 z, gf128 h, const unsigned char *data, unsigned len)`
  - `gcm_tag_core` (function, line 384) `static void gcm_tag_core(const unsigned char key[16],
                         const unsigned cha...`
  - `gcm_ctr_core` (function, line 427) `static void gcm_ctr_core(const unsigned char key[16],
                         const unsigned cha...`
  - `tls_nonce` (function, line 450) `static void tls_nonce(const unsigned char salt[4], unsigned long long seq,
                      ...`
  - `gcm_tag` (function, line 457) `static void gcm_tag(const unsigned char key[16], const unsigned char salt[4],
                   ...`
  - `gcm_ctr` (function, line 467) `static void gcm_ctr(const unsigned char key[16], const unsigned char salt[4],
                   ...`
  - `aes128_gcm_seal` (function, line 475) `int aes128_gcm_seal(const unsigned char key[16],
                    const unsigned char salt[4],...`
  - `aes128_gcm_open` (function, line 487) `int aes128_gcm_open(const unsigned char key[16],
                    const unsigned char salt[4],...`
  - `aes128_gcm_seal_core` (function, line 505) `int aes128_gcm_seal_core(const unsigned char key[16],
                         const unsigned cha...`
  - `aes128_gcm_open_core` (function, line 516) `int aes128_gcm_open_core(const unsigned char key[16],
                         const unsigned cha...`
  - `bn_zero` (function, line 537) `static void bn_zero(unsigned *a, int nw)`
  - `bn_is_zero` (function, line 542) `static int bn_is_zero(const unsigned *a, int nw)`
  - `bn_cmp` (function, line 549) `static int bn_cmp(const unsigned *a, const unsigned *b, int nw)`
  - `bn_add` (function, line 559) `static unsigned bn_add(const unsigned *a, const unsigned *b, unsigned *r, int nw)`
  - `bn_sub` (function, line 571) `static unsigned bn_sub(const unsigned *a, const unsigned *b, unsigned *r, int nw)`
  - `bn_dbl_mod` (function, line 584) `static void bn_dbl_mod(const unsigned *a, const unsigned *n, const unsigned *v,
                 ...`
  - `bn_mont_mul` (function, line 596) `static void bn_mont_mul(const unsigned *a, const unsigned *b, const unsigned *n,
                ...`
  - `bn_mont_n0inv` (function, line 635) `static unsigned bn_mont_n0inv(unsigned n0)`
  - `bn_mont_r2` (function, line 643) `static void bn_mont_r2(const unsigned *n, const unsigned *v, int nw,
                       unsig...`
  - `bn_from_be` (function, line 663) `static void bn_from_be(const unsigned char *bytes, unsigned len,
                       unsigned ...`
  - `bn_to_be` (function, line 671) `static void bn_to_be(const unsigned *a, unsigned char *out, unsigned len)`
  - `mont_init` (function, line 677) `static void mont_init(struct mont_ctx *m, const unsigned char *p_bytes,
                      uns...`
  - `mont_to` (function, line 689) `static void mont_to(struct mont_ctx *m, const unsigned *a, unsigned *r)`
  - `mont_from` (function, line 693) `static void mont_from(struct mont_ctx *m, const unsigned *a, unsigned *r)`
  - `mont_mul` (function, line 700) `static void mont_mul(struct mont_ctx *m, const unsigned *a, const unsigned *b,
                  ...`
  - `mont_sqr` (function, line 705) `static void mont_sqr(struct mont_ctx *m, const unsigned *a, unsigned *r)`
  - `mont_add` (function, line 712) `static void mont_add(struct mont_ctx *m, const unsigned *a, const unsigned *b,
                  ...`
  - `mont_sub` (function, line 721) `static void mont_sub(struct mont_ctx *m, const unsigned *a, const unsigned *b,
                  ...`
  - `mont_inv` (function, line 736) `static void mont_inv(struct mont_ctx *m, const unsigned *a, unsigned *r)`
  - `ec_init` (function, line 848) `static void ec_init(struct ec_curve *c, const unsigned char *p,
                    const unsigne...`
  - `jpt_is_inf` (function, line 865) `static int jpt_is_inf(const struct jpt *p, int nw)`
  - `jpt_set_inf` (function, line 869) `static void jpt_set_inf(struct jpt *p, int nw)`
  - `jpt_copy` (function, line 875) `static void jpt_copy(struct jpt *d, const struct jpt *s, int nw)`
  - `jpt_cswap` (function, line 885) `static void jpt_cswap(struct jpt *a, struct jpt *b, unsigned mask, int nw)`
  - `jpt_dbl` (function, line 896) `static void jpt_dbl(struct ec_curve *c, const struct jpt *p1, struct jpt *p3)`
  - `jpt_add` (function, line 936) `static void jpt_add(struct ec_curve *c, const struct jpt *p1, const struct jpt *p2,
             ...`
  - `jpt_scalar_mult` (function, line 980) `static void jpt_scalar_mult(struct ec_curve *c, const struct jpt *base,
                         ...`
  - `jpt_to_affine` (function, line 1007) `static void jpt_to_affine(struct ec_curve *c, const struct jpt *p,
                          unsi...`
  - `jpt_from_affine` (function, line 1032) `static int jpt_from_affine(struct ec_curve *c, const unsigned char *x_bytes,
                    ...`
  - `ec_curve_by_id` (function, line 1076) `static struct ec_curve *ec_curve_by_id(int curve)`
  - `ec_boot` (function, line 1080) `static void ec_boot(void)`
  - `p256_scalar_mult` (function, line 1088) `int p256_scalar_mult(const unsigned char scalar[32],
                     const unsigned char qx[...`
  - `p384_scalar_mult` (function, line 1101) `int p384_scalar_mult(const unsigned char scalar[48],
                     const unsigned char qx[...`
  - `p256_ecdh` (function, line 1114) `int p256_ecdh(const unsigned char priv[32],
              const unsigned char peer_x[32], const u...`
  - `der_parse_sig` (function, line 1129) `static int der_parse_sig(const unsigned char *sig, unsigned sig_len,
                         con...`
  - `ecdsa_verify` (function, line 1163) `int ecdsa_verify(int curve, const unsigned char pub_x[], const unsigned char pub_y[],
           ...`
  - `rsa_verify_digestinfo` (function, line 1261) `static int rsa_verify_digestinfo(const unsigned char *em, unsigned em_len,
                      ...`
  - `rsa_pkcs1_verify_raw` (function, line 1285) `static int rsa_pkcs1_verify_raw(const unsigned char *n, unsigned n_len,
                         ...`
  - `rsa_pkcs1_verify_sha256` (function, line 1326) `int rsa_pkcs1_verify_sha256(const unsigned char *n, unsigned n_len,
                            c...`
  - `rsa_pkcs1_verify_sha384` (function, line 1340) `int rsa_pkcs1_verify_sha384(const unsigned char *n, unsigned n_len,
                            c...`
  - `sha384_rotr` (function, line 1386) `static unsigned long long sha384_rotr(unsigned long long x, unsigned n)`
  - `sha384_raw` (function, line 1390) `static void sha384_raw(const unsigned char *data, unsigned len,
                       unsigned c...`
  - `sha384` (function, line 1506) `void sha384(const unsigned char *data, unsigned len, unsigned char out[48])`
  - `p256_point_valid` (function, line 1512) `int p256_point_valid(const unsigned char x[32], const unsigned char y[32])`
  - `p256_pub` (function, line 1520) `int p256_pub(const unsigned char priv[32],
             unsigned char x[32], unsigned char y[32])`
  - `p256_scalar_valid` (function, line 1539) `int p256_scalar_valid(const unsigned char scalar[32])`
  - `word` (function, line 326) `* of the low word (hi holds bits 64..127, lo bits 0..63). Masked in, * so the shift never branches on key bits. */...`
  - `TLS_BN_WORDS` (macro, line 535) `#define TLS_BN_WORDS`
- Depends on: `headers/tls.h`, `headers/tls_port.h`

## net/tls_x509.c
- Doc: minimal X.509 DER parsing and chain verification.
- Layer: utility
- Language: c
- Symbols:
  - `der_tlv` (struct, line 43)
  - `x509_name` (struct, line 129)
  - `x509_sans` (struct, line 172)
  - `x509_cert` (struct, line 265)
  - `oid_eq` (function, line 36) `static int oid_eq(const unsigned char *bytes, unsigned len,
                  const unsigned char...`
  - `der_next` (function, line 51) `static int der_next(const unsigned char *p, unsigned limit, unsigned *pos,
                    st...`
  - `der_container` (function, line 82) `static int der_container(const unsigned char *p, unsigned limit, unsigned *pos,
                 ...`
  - `days_from_civil` (function, line 94) `static long days_from_civil(int y, int m, int d)`
  - `der_time_to_days` (function, line 106) `static long der_time_to_days(const struct der_tlv *t)`
  - `name_find_cn` (function, line 135) `static int name_find_cn(const unsigned char *p, unsigned limit,
                        struct x5...`
  - `san_add` (function, line 178) `static void san_add(struct x509_sans *out, const unsigned char *v, unsigned len)`
  - `san_parse` (function, line 186) `static void san_parse(const unsigned char *p, unsigned limit,
                      struct x509_s...`
  - `spki_parse` (function, line 203) `static int spki_parse(const unsigned char *p, unsigned limit,
                      struct tls_pu...`
  - `cert_parse` (function, line 279) `static int cert_parse(const unsigned char *der, unsigned len,
                      struct x509_c...`
  - `ascii_lower` (function, line 392) `static int ascii_lower(int c)`
  - `host_match_exact` (function, line 397) `static int host_match_exact(const char *host, const unsigned char *name,
                        ...`
  - `host_match_wildcard` (function, line 410) `static int host_match_wildcard(const char *host, const unsigned char *name,
                     ...`
  - `host_matches` (function, line 431) `static int host_matches(const char *host, const struct x509_cert *leaf)`
  - `tls_x509_parse_pubkey` (function, line 452) `int tls_x509_parse_pubkey(const unsigned char *der, unsigned len,
                          struc...`
  - `pubkey_equal` (function, line 468) `static int pubkey_equal(const struct tls_pubkey *a, const struct tls_pubkey *b)`
  - `cert_verify_signature` (function, line 479) `static int cert_verify_signature(const struct x509_cert *cert,
                                 c...`
  - `tls_x509_verify_chain` (function, line 521) `int tls_x509_verify_chain(const unsigned char *chain, unsigned chain_len,
                       ...`
  - `TLS_SAN_MAX` (macro, line 170) `#define TLS_SAN_MAX`
- Depends on: `headers/tls.h`, `headers/tls_port.h`

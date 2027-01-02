#ifndef NET_H
#define NET_H

/* ========== Fixed slirp configuration (QEMU -nic user) ========== */
#define NET_IP_ADDR   10, 0, 2, 15
#define NET_NETMASK   255, 255, 255, 0
#define NET_GATEWAY   10, 0, 2, 2
#define NET_DNS       10, 0, 2, 3

/* Linux poll(2) event bits (struct pollfd), shared by net_sys_poll and
 * kfd_poll_revents. */
#define NET_POLLIN   0x001
#define NET_POLLOUT  0x004
#define NET_POLLERR  0x008
#define NET_POLLHUP  0x010
#define NET_POLLNVAL 0x020

/* ========== rtl8139 ========== */
#define NET_PCI_VENDOR    0x10EC
#define NET_PCI_DEVICE    0x8139

/* QEMU masks the RCR ring-size bits (11-12) out of writes, so its
 * legacy receive ring is always 8 KB. The guest ring must match: with a
 * larger ring the guest read pointer and QEMU's 8 KB write wrap disagree
 * and the tail of every frame that crosses 8192 is lost. */
#define NET_RX_BUF_LEN    0x2000
#define NET_RX_ALIGN      256
/* The RTL8139 ring is 8K + 16 bytes (datasheet, RBLEN 00): the chip may
 * write up to 16 bytes past the 8 KB the reader indexes, so the buffer
 * carries that tail, or the NIC writes into the next heap chunk. */
#define NET_RX_RING_PAD   16
/* RCR: accept broadcast/multicast/phys (the ring size bits are ignored
 * by QEMU anyway). */
#define NET_RCR           (0x000F)
#define NET_MAX_FRAME     1536
#define NET_TX_SLOTS      4

/* ========== Ethernet ========== */
#define NET_ETH_ALEN      6
#define NET_ETHERTYPE_IP  0x0800
#define NET_ETHERTYPE_ARP 0x0806
#define NET_ETHERTYPE_IPV6 0x86DD

/* ========== IP protocols ========== */
#define NET_PROTO_ICMP    1
#define NET_PROTO_TCP     6
#define NET_PROTO_UDP     17

/* ========== ARP ========== */
#define NET_ARP_CACHE     8
#define NET_ARP_REQUEST   1
#define NET_ARP_REPLY     2

/* ========== Protocol bounds ========== */
#define NET_TCP_MSS       536
/** Docstring: Segment size announced to the other side: a full Ethernet frame. */
#define NET_TCP_MSS_RX    1460
/** Docstring: Receive buffer of a stream socket, the most a 16-bit window can
 * announce. The window is always the free part of it (network.md, "Receive
 * window"); the free part that must appear before it is announced again. */
#define NET_SOCK_RX_BUF   65520
#define NET_WINDOW_STEP   (NET_SOCK_RX_BUF / 4)
#define NET_RX_RING_SIZE  8192
#define NET_SOCKETS       16
#define NET_DNS_PORT      53
#define NET_EPHEMERAL_MIN 40000
#define NET_DNS_TRIES     3
#define NET_DNS_TMO_MS    1500
#define NET_CONNECT_TMO_S 5
#define NET_RETRY_MS      1000
#define NET_ACCEPT_TMO_MS 30000
#define NET_TX_MAX        1536

/* ========== Socket layer ========== */
#define NET_FD_BASE       100

/* Datagram sockets (docs/spec/network.md, Linux socket ABI): a second
 * table after the stream one, its own descriptor range and ephemeral
 * ports clear of the kernel's internal DNS client (NET_EPHEMERAL_MIN up). */
#define NET_UDP_SOCKETS       8
#define NET_UDP_QUEUE         8
#define NET_UDP_DGRAM_MAX     1472
#define NET_UDP_FD_BASE       (NET_FD_BASE + NET_SOCKETS)
#define NET_UDP_EPHEMERAL_MIN 50000
#define NET_UDP_EPHEMERAL_MAX 59999
/* AF_UNIX socket pairs (socketpair(2)): a third descriptor range after the
 * datagram table, two ends per pair, each direction carried by a pipe ring
 * (pipe.h) so a stream read/write reuses the kernel-tested ring arithmetic. */
#define NET_UNIX_PAIRS        8
#define NET_UNIX_FD_BASE      (NET_UDP_FD_BASE + NET_UDP_SOCKETS)
#define NET_UNIX_BUF          4096
#define NET_SOCKADDR_IN_LEN   16
/* struct msghdr / struct mmsghdr layout on x86-64. */
#define NET_MSGHDR_LEN        56
#define NET_MMSGHDR_LEN       64
#define NET_MSGHDR_NAME_OFF   0
#define NET_MSGHDR_NAMELEN_OFF 8
#define NET_MSGHDR_IOV_OFF    16
#define NET_MSGHDR_IOVLEN_OFF 24
#define NET_MSGHDR_CONTROL_OFF 32
#define NET_MSGHDR_CONTROLLEN_OFF 40
#define NET_MSGHDR_FLAGS_OFF  48
#define NET_MMSGHDR_LEN_OFF   56
#define NET_IOV_LEN           16
#define NET_IOV_MAX           1024
#define NET_MMSG_MAX          1024

/* net_connect / socket fds are NET_FD_BASE + index for Linux syscalls and
 * 0..NET_SOCKETS-1 for the libc-style symbols. */

void net_init(void);
/** Docstring: Frames sent and received by the card in use. */
void net_counters(unsigned int *tx_frames, unsigned int *rx_frames);
/* Linux socket ABI entry points (kernel/syscalls.c routes to them). */
int  net_sys_is_socket(long fd);
long net_sys_setsockopt(long fd, long level, long name, long val, long len);
long net_sys_getsockopt(long fd, long level, long name, long val, long lenp);
long net_sys_getsockname(long fd, long addr, long lenp);
long net_sys_getpeername(long fd, long addr, long lenp);
long net_sys_sendmsg(long fd, long msg, long flags);
long net_sys_recvmsg(long fd, long msg, long flags);
long net_sys_sendmmsg(long fd, long vec, long vlen, long flags);
long net_sys_fcntl(long fd, long cmd, long arg);
long net_sys_ioctl(long fd, long req, long arg);
/* AF_UNIX socket pairs: socketpair(2) plus the per-end read/write/poll
 * verbs the fd dispatch routes to. No pathname namespace yet: only
 * anonymous pairs, no SCM_RIGHTS ancillary data. */
int  net_sys_is_unix(long fd);
long net_sys_unix_socketpair(long family, long type, long protocol, long sv);
long net_sys_unix_recv(long fd, long buf, long len, long flags);
long net_sys_unix_send(long fd, long buf, long len, long flags);
int  net_sys_unix_revents(long fd);
long net_sys_unix_fcntl(long fd, long cmd, long arg);
long net_sys_unix_ioctl(long fd, long req, long arg);
void net_register_symbols(void);

/* Shell commands */
void net_cmd_status(void);
void net_cmd_ping(const char *ip_text);
void net_get_addrs(unsigned char mac_out[NET_ETH_ALEN], unsigned char ip_out[4]);
void net_cmd_dns(const char *host);

/* Libc-style API for ET_REL programs */
int  net_open(void);
int  net_connect(const char *host, unsigned short port);
int  net_send(int fd, const char *buf, int len);
int  net_recv(int fd, char *buf, int len);
/* Blocking receive with a deadline: like net_recv, but -1 on timeout. */
int  net_recv_timeout(int fd, char *buf, int len, unsigned long timeout_ms);
void net_close(int fd);

/* Server side: net_listen binds a local port and listens (socket
 * index, or -1). net_accept_nb takes an established child without
 * waiting; net_accept waits up to timeout_ms. net_sock_state reports
 * the TCP state for diagnostics. net_test_inject_tcp feeds one peer
 * segment through the production demux (httpd selftest). */
int  net_listen(unsigned short port);
int  net_accept_nb(int fd);
int  net_accept(int fd, unsigned long timeout_ms);
int  net_sock_state(int fd);
int  net_sock_seq(int fd, unsigned *seq_out, unsigned *ack_out);
int  net_test_inject_tcp(const unsigned char peer[4], unsigned short pport,
        unsigned short lport, unsigned char flags, unsigned int seq,
        unsigned int ack, const unsigned char *data, unsigned datalen);

/* Linux syscall ABI (sockaddr_in layout matches Linux) */
long net_sys_socket(long a1, long a2, long a3);
long net_sys_connect(long fd, long sockaddr, long addrlen);
long net_sys_bind(long fd, long sockaddr, long addrlen);
long net_sys_listen(long fd, long backlog);
long net_sys_accept(long fd, long sockaddr, long addrlen);
long net_sys_accept4(long fd, long sockaddr, long addrlen, long flags);
long net_sys_sendto(long fd, long buf, long len, long flags, long to, long tolen);
long net_sys_recvfrom(long fd, long buf, long len, long flags, long from, long fromlen);
long net_sys_shutdown(long fd, long how);
long net_sys_close(long fd);
long net_sys_poll(long fds, long nfds, long timeout_ms);
int  net_fd_revents(long fd);
/** Docstring: Generation cookie of a live socket descriptor, 0 when dead. */
unsigned long long net_fd_cookie(long fd);
long net_sys_dns(long host);

/* Milliseconds since net_init (PIT-calibrated TSC). */
unsigned long net_time_ms(void);

/* Demux entry point the rtl8139 driver (rtl8139.c) calls for every
 * frame drained from the RX ring; lives in net.c. */
void net_rx_handle_frame(const unsigned char *frame, unsigned len);

/* Aggregate RX drop counter shared between the driver (bad frames) and
 * the stack (dropped fragments); defined in net.c. */
extern unsigned int net_rx_dropped;
extern unsigned int net6_rx_dropped;

/* TLS sessions attached to socket fds (tls.c); net_sys_close frees them.
 * With MINIOS_NO_TLS the engine is unlinked and tls.h carries the inline
 * no-op; this declaration would collide with it, so it is omitted. */
#ifndef MINIOS_NO_TLS
void tls_free_fd(int fd);
#endif

#endif

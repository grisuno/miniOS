# `net/net.c`

> Source: [net/net.c:1](../../net/net.c#L1) | language `c` | coverage 18.6% | [API index](../index.md)

MiniOS network stack: virtio-net preferred, rtl8139 fallback, under

## Contents

- **Structs:** [`net_driver`](#net_driver), [`net_arp_entry`](#net_arp_entry), [`net_dns_state`](#net_dns_state), [`net_tcp_sock`](#net_tcp_sock), [`net_udp_dgram`](#net_udp_dgram), [`net_udp_sock`](#net_udp_sock), [`net_unix_pair`](#net_unix_pair)
- **Functions:** [`net_counters`](#net_counters), [`net_checksum`](#net_checksum), [`net_link_mac`](#net_link_mac), [`net_link_send`](#net_link_send), [`net_link_poll`](#net_link_poll), [`net_link_up`](#net_link_up), [`net_link_forget`](#net_link_forget), [`net_rx_handle_frame`](#net_rx_handle_frame), [`net_open`](#net_open), [`net_connect`](#net_connect), [`net_send`](#net_send), [`net_recv`](#net_recv), [`net_recv_timeout`](#net_recv_timeout), [`net_close`](#net_close), [`net_listen`](#net_listen), [`net_accept_nb`](#net_accept_nb), [`polling`](#polling), [`net_sock_state`](#net_sock_state), [`net_sys_is_socket`](#net_sys_is_socket), [`net_sys_socket`](#net_sys_socket), [`net_sys_connect`](#net_sys_connect), [`net_sys_bind`](#net_sys_bind), [`net_sys_listen`](#net_sys_listen), [`net_sys_accept`](#net_sys_accept), [`net_sys_accept4`](#net_sys_accept4), [`net_sys_sendto`](#net_sys_sendto), [`net_sys_recvfrom`](#net_sys_recvfrom), [`net_sys_sendmsg`](#net_sys_sendmsg), [`net_sys_sendmmsg`](#net_sys_sendmmsg), [`net_sys_shutdown`](#net_sys_shutdown), [`net_sys_close`](#net_sys_close), [`net_sys_setsockopt`](#net_sys_setsockopt), [`net_sys_getsockopt`](#net_sys_getsockopt), [`net_sys_getsockname`](#net_sys_getsockname), [`net_sys_getpeername`](#net_sys_getpeername), [`net_sys_fcntl`](#net_sys_fcntl), [`net_sys_ioctl`](#net_sys_ioctl), [`net_sys_is_unix`](#net_sys_is_unix), [`net_sys_unix_socketpair`](#net_sys_unix_socketpair), [`net_sys_unix_recv`](#net_sys_unix_recv), [`net_sys_unix_send`](#net_sys_unix_send), [`net_sys_unix_revents`](#net_sys_unix_revents), [`net_sys_unix_fcntl`](#net_sys_unix_fcntl), [`net_sys_unix_ioctl`](#net_sys_unix_ioctl), [`net_fd_cookie`](#net_fd_cookie), [`net_fd_revents`](#net_fd_revents), [`net_sys_poll`](#net_sys_poll), [`net_sys_dns`](#net_sys_dns), [`net_cmd_status`](#net_cmd_status), [`net_get_addrs`](#net_get_addrs), [`net_cmd_ping`](#net_cmd_ping), [`net_cmd_dns`](#net_cmd_dns), [`net_register_symbols`](#net_register_symbols), [`net_init`](#net_init)
- **Macros:** [`NET_TCP_CLOSED`](#net_tcp_closed), [`NET_TCP_SYN_SENT`](#net_tcp_syn_sent), [`NET_TCP_ESTABLISHED`](#net_tcp_established), [`NET_TCP_FIN_SENT`](#net_tcp_fin_sent), [`NET_TCP_DEAD`](#net_tcp_dead), [`NET_TCP_LISTEN`](#net_tcp_listen), [`NET_TCP_SYN_RCVD`](#net_tcp_syn_rcvd), [`LNX_AF_UNIX`](#lnx_af_unix), [`LNX_AF_INET`](#lnx_af_inet), [`LNX_SOCK_STREAM`](#lnx_sock_stream), [`LNX_SOCK_DGRAM`](#lnx_sock_dgram), [`LNX_SOCK_TYPE_MASK`](#lnx_sock_type_mask), [`LNX_SOCK_NONBLOCK`](#lnx_sock_nonblock), [`LNX_SOCK_CLOEXEC`](#lnx_sock_cloexec), [`LNX_IPPROTO_TCP`](#lnx_ipproto_tcp), [`LNX_IPPROTO_UDP`](#lnx_ipproto_udp), [`LNX_MSG_PEEK`](#lnx_msg_peek), [`LNX_MSG_TRUNC`](#lnx_msg_trunc), [`LNX_MSG_DONTWAIT`](#lnx_msg_dontwait), [`LNX_MSG_NOSIGNAL`](#lnx_msg_nosignal), [`LNX_SOL_SOCKET`](#lnx_sol_socket), [`LNX_SO_REUSEADDR`](#lnx_so_reuseaddr), [`LNX_SO_TYPE`](#lnx_so_type), [`LNX_SO_ERROR`](#lnx_so_error), [`LNX_SO_SNDBUF`](#lnx_so_sndbuf), [`LNX_SO_RCVBUF`](#lnx_so_rcvbuf), [`LNX_SO_KEEPALIVE`](#lnx_so_keepalive), [`LNX_SO_LINGER`](#lnx_so_linger), [`LNX_SO_RCVTIMEO`](#lnx_so_rcvtimeo), [`LNX_SO_SNDTIMEO`](#lnx_so_sndtimeo), [`LNX_IPPROTO_IP`](#lnx_ipproto_ip), [`LNX_IP_TOS`](#lnx_ip_tos), [`LNX_IP_TTL`](#lnx_ip_ttl), [`LNX_IP_MTU_DISCOVER`](#lnx_ip_mtu_discover), [`LNX_IP_RECVERR`](#lnx_ip_recverr), [`NET_IP_DEFAULT_TTL`](#net_ip_default_ttl), [`LNX_TCP_NODELAY`](#lnx_tcp_nodelay), [`LNX_TCP_KEEPIDLE`](#lnx_tcp_keepidle), [`LNX_TCP_KEEPINTVL`](#lnx_tcp_keepintvl), [`LNX_TCP_KEEPCNT`](#lnx_tcp_keepcnt), [`LNX_O_RDWR`](#lnx_o_rdwr), [`LNX_O_NONBLOCK`](#lnx_o_nonblock), [`LNX_FD_CLOEXEC`](#lnx_fd_cloexec), [`LNX_F_GETFD`](#lnx_f_getfd), [`LNX_F_SETFD`](#lnx_f_setfd), [`LNX_F_GETFL`](#lnx_f_getfl), [`LNX_F_SETFL`](#lnx_f_setfl), [`LNX_POLLIN`](#lnx_pollin), [`LNX_POLLOUT`](#lnx_pollout), [`LNX_POLLERR`](#lnx_pollerr), [`LNX_POLLHUP`](#lnx_pollhup), [`LNX_POLLNVAL`](#lnx_pollnval), [`LNX_EBADF`](#lnx_ebadf), [`LNX_EMFILE`](#lnx_emfile), [`LNX_EAGAIN`](#lnx_eagain), [`LNX_EFAULT`](#lnx_efault), [`LNX_EINVAL`](#lnx_einval), [`LNX_EPIPE`](#lnx_epipe), [`LNX_EDESTADDRREQ`](#lnx_edestaddrreq), [`LNX_EMSGSIZE`](#lnx_emsgsize), [`LNX_ENOPROTOOPT`](#lnx_enoprotoopt), [`LNX_EPROTONOSUPPORT`](#lnx_eprotonosupport), [`LNX_EOPNOTSUPP`](#lnx_eopnotsupp), [`LNX_EAFNOSUPPORT`](#lnx_eafnosupport), [`LNX_EISCONN`](#lnx_eisconn), [`LNX_ENOTCONN`](#lnx_enotconn), [`LNX_ETIMEDOUT`](#lnx_etimedout), [`LNX_ECONNREFUSED`](#lnx_econnrefused), [`LNX_EALREADY`](#lnx_ealready), [`LNX_EINPROGRESS`](#lnx_einprogress), [`NET_SEND_FLAGS_OK`](#net_send_flags_ok), [`NET_UNIX_FLAGS_OK`](#net_unix_flags_ok), [`NET_RECV_FLAGS_OK`](#net_recv_flags_ok), [`LNX_FIONREAD`](#lnx_fionread), [`LNX_FIONBIO`](#lnx_fionbio), [`LNX_FIONCLEX`](#lnx_fionclex), [`LNX_FIOCLEX`](#lnx_fioclex), [`LNX_ENOTTY`](#lnx_enotty)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class net_driver
    <<struct>> net_driver
    class net_arp_entry
    <<struct>> net_arp_entry
    class net_dns_state
    <<struct>> net_dns_state
    class net_tcp_sock
    <<struct>> net_tcp_sock
    class net_udp_dgram
    <<struct>> net_udp_dgram
    class net_udp_sock
    <<struct>> net_udp_sock
    class net_unix_pair
    <<struct>> net_unix_pair
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_net_net_c__net_rx_handle_frame(["net_rx_handle_frame"])
    n_net_net_c__net_checksum(["net_checksum"])
    n_net_net_c__polling(["polling"])
    n_net_net_c__net_accept_nb(["net_accept_nb"])
    n_net_net_c__net_sys_connect(["net_sys_connect"])
    n_net_net_c__net_sys_is_socket(["net_sys_is_socket"])
    n_net_net_c__net_sys_bind(["net_sys_bind"])
    n_net_net_c__net_sys_accept4(["net_sys_accept4"])
    n_net_net_c__net_sys_accept(["net_sys_accept"])
    n_net_net_c__net_sys_sendto(["net_sys_sendto"])
    n_net_net_c__net_sys_unix_send(["net_sys_unix_send"])
    n_net_net_c__net_sys_recvfrom(["net_sys_recvfrom"])
    n_net_net_c__net_sys_unix_recv(["net_sys_unix_recv"])
    n_net_net_c__net_sys_sendmsg(["net_sys_sendmsg"])
    n_net_net_c__net_sys_sendmmsg(["net_sys_sendmmsg"])
    n_net_net_c__net_sys_setsockopt(["net_sys_setsockopt"])
    n_net_net_c__net_sys_getsockopt(["net_sys_getsockopt"])
    n_net_net_c__net_sys_fcntl(["net_sys_fcntl"])
    n_net_net_c__net_sys_unix_fcntl(["net_sys_unix_fcntl"])
    n_net_net_c__net_sys_ioctl(["net_sys_ioctl"])
    n_net_net_c__net_sys_unix_ioctl(["net_sys_unix_ioctl"])
    n_net_net_c__net_fd_revents(["net_fd_revents"])
    n_net_net_c__net_sys_unix_revents(["net_sys_unix_revents"])
    n_net_net_c__net_sys_poll(["net_sys_poll"])
    n_net_net_c__net_cmd_status(["net_cmd_status"])
    n_net_net_c__net_counters(["net_counters"])
    n_net_net_c__net_init(["net_init"])
    n_net_net_c__net_register_symbols(["net_register_symbols"])
    n_headers_net_net_config_h__net_config_dns["net_config.net_config_dns"]
    n_headers_net_net_config_h__net_config_rx["net_config.net_config_rx"]
    n_headers_net_net_config_h__net_config_waiting["net_config.net_config_waiting"]
    n_headers_net_h__net_accept["net.net_accept"]
    n_net_net_c__net_rx_handle_frame --> n_net_net_c__net_checksum
    n_net_net_c__polling --> n_net_net_c__net_accept_nb
    n_net_net_c__net_sys_connect --> n_net_net_c__net_sys_is_socket
    n_net_net_c__net_sys_bind --> n_net_net_c__net_sys_is_socket
    n_net_net_c__net_sys_accept4 --> n_net_net_c__net_sys_accept
    n_net_net_c__net_sys_sendto --> n_net_net_c__net_sys_is_socket
    n_net_net_c__net_sys_sendto --> n_net_net_c__net_sys_unix_send
    n_net_net_c__net_sys_recvfrom --> n_net_net_c__net_sys_is_socket
    n_net_net_c__net_sys_recvfrom --> n_net_net_c__net_sys_unix_recv
    n_net_net_c__net_sys_sendmsg --> n_net_net_c__net_sys_is_socket
    n_net_net_c__net_sys_sendmmsg --> n_net_net_c__net_sys_is_socket
    n_net_net_c__net_sys_sendmmsg --> n_net_net_c__net_sys_sendmsg
    n_net_net_c__net_sys_setsockopt --> n_net_net_c__net_sys_is_socket
    n_net_net_c__net_sys_getsockopt --> n_net_net_c__net_sys_is_socket
    n_net_net_c__net_sys_fcntl --> n_net_net_c__net_sys_unix_fcntl
    n_net_net_c__net_sys_ioctl --> n_net_net_c__net_sys_unix_ioctl
    n_net_net_c__net_fd_revents --> n_net_net_c__net_sys_unix_revents
    n_net_net_c__net_sys_poll --> n_net_net_c__net_fd_revents
    n_net_net_c__net_cmd_status --> n_net_net_c__net_counters
    n_net_net_c__net_init --> n_net_net_c__net_register_symbols
    n_net_net_c__net_rx_handle_frame -.-> n_headers_net_net_config_h__net_config_dns
    n_net_net_c__net_rx_handle_frame -.-> n_headers_net_net_config_h__net_config_rx
    n_net_net_c__net_rx_handle_frame -.-> n_headers_net_net_config_h__net_config_waiting
    n_net_net_c__polling -.-> n_headers_net_h__net_accept
```

## Structs

<a id="net_driver"></a>

### `net_driver`

`struct` | [net/net.c:34](../../net/net.c#L34)

```c
struct net_driver
```

Docstring: A network card driver. link is null when it cannot tell.

---

<a id="net_arp_entry"></a>

### `net_arp_entry`

`struct` | [net/net.c:118](../../net/net.c#L118)

```c
struct net_arp_entry
```

---

<a id="net_dns_state"></a>

### `net_dns_state`

`struct` | [net/net.c:253](../../net/net.c#L253)

```c
struct net_dns_state
```

---

<a id="net_tcp_sock"></a>

### `net_tcp_sock`

`struct` | [net/net.c:442](../../net/net.c#L442)

```c
struct net_tcp_sock
```

---

<a id="net_udp_dgram"></a>

### `net_udp_dgram`

`struct` | [net/net.c:473](../../net/net.c#L473)

```c
struct net_udp_dgram
```

One received datagram.

---

<a id="net_udp_sock"></a>

### `net_udp_sock`

`struct` | [net/net.c:481](../../net/net.c#L481)

```c
struct net_udp_sock
```

Datagram socket: a bounded ring of received datagrams.

---

<a id="net_unix_pair"></a>

### `net_unix_pair`

`struct` | [net/net.c:499](../../net/net.c#L499)

```c
struct net_unix_pair
```

Docstring: One anonymous AF_UNIX socket pair (socketpair(2)): two ends, each direction carried by a pipe ring (end d writes ring[d], end 1-d reads it), per-end nonblock/cloexec flags, and a datagram mode that keeps message boundaries with a two-byte length prefix.

Buffers are heap-owned and released with the last end so .bss stays flat.

---

## Functions

<a id="net_counters"></a>

### `net_counters`

`function` | [net/net.c:71](../../net/net.c#L71)

```c
void net_counters(unsigned int *tx_frames, unsigned int *rx_frames)
```

Docstring: Frames sent and received by the card in use.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tx_frames` | `unsigned int *` |  |  |
| `rx_frames` | `unsigned int *` |  |  |

> **Inherited:** Documentation from [`net_counters`](#net_counters) (headers/net.h:113).

*Called by:* [`net_cmd_status`](#net_cmd_status)

---

<a id="net_checksum"></a>

### `net_checksum`

`function` | [net/net.c:101](../../net/net.c#L101)

```c
unsigned short net_checksum(const void *data, unsigned len)
```

Docstring: Internet checksum in host order.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `void *` |  |  |
| `len` | `unsigned` |  |  |

**Returns:** `unsigned short`

> **Inherited:** Documentation from [`net_checksum`](#net_checksum) (headers/net/net_config.h:43).

*Called by:* [`net_rx_handle_frame`](#net_rx_handle_frame)

---

<a id="net_link_mac"></a>

### `net_link_mac`

`function` `const` | [net/net.c:169](../../net/net.c#L169)

```c
const unsigned char *net_link_mac(void)
```

Docstring: Provided by net.c: this machine's Ethernet address, 0 without a network card; send a frame; take received ones; whether a cable is connected (yes when the card cannot tell); forget known neighbours.

**Returns:** `unsigned char *`

> **Inherited:** Documentation from [`net_link_mac`](#net_link_mac) (headers/net/net_config.h:37).

---

<a id="net_link_send"></a>

### `net_link_send`

`function` | [net/net.c:170](../../net/net.c#L170)

```c
int net_link_send(const unsigned char *frame, unsigned len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |

**Returns:** `int`

---

<a id="net_link_poll"></a>

### `net_link_poll`

`function` | [net/net.c:171](../../net/net.c#L171)

```c
void net_link_poll(void)
```

---

<a id="net_link_up"></a>

### `net_link_up`

`function` | [net/net.c:172](../../net/net.c#L172)

```c
int net_link_up(void)
```

**Returns:** `int`

---

<a id="net_link_forget"></a>

### `net_link_forget`

`function` | [net/net.c:173](../../net/net.c#L173)

```c
void net_link_forget(void)
```

---

<a id="net_rx_handle_frame"></a>

### `net_rx_handle_frame`

`function` | [net/net.c:903](../../net/net.c#L903)

```c
void net_rx_handle_frame(const unsigned char *frame, unsigned len)
```

Demux entry point the rtl8139 driver (rtl8139.c) calls for every frame drained from the RX ring; lives in net.c.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |

> **Inherited:** Documentation from [`net_rx_handle_frame`](#net_rx_handle_frame) (headers/net.h:188).

*Calls:* [`net_config_dns`](headers.net.net_config.h.md#net_config_dns), [`net_config_rx`](headers.net.net_config.h.md#net_config_rx), [`net_config_waiting`](headers.net.net_config.h.md#net_config_waiting), [`net_checksum`](#net_checksum)

---

<a id="net_open"></a>

### `net_open`

`function` | [net/net.c:974](../../net/net.c#L974)

```c
int net_open(void)
```

Libc-style API for ET_REL programs

**Returns:** `int`

> **Inherited:** Documentation from [`net_open`](#net_open) (headers/net.h:144).

---

<a id="net_connect"></a>

### `net_connect`

`function` | [net/net.c:980](../../net/net.c#L980)

```c
int net_connect(const char *host, unsigned short port)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `host` | `char *` |  |  |
| `port` | `unsigned short` |  |  |

**Returns:** `int`

---

<a id="net_send"></a>

### `net_send`

`function` | [net/net.c:989](../../net/net.c#L989)

```c
int net_send(int fd, const char *buf, int len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `char *` |  |  |
| `len` | `int` |  |  |

**Returns:** `int`

---

<a id="net_recv"></a>

### `net_recv`

`function` | [net/net.c:994](../../net/net.c#L994)

```c
int net_recv(int fd, char *buf, int len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `char *` |  |  |
| `len` | `int` |  |  |

**Returns:** `int`

---

<a id="net_recv_timeout"></a>

### `net_recv_timeout`

`function` | [net/net.c:999](../../net/net.c#L999)

```c
int net_recv_timeout(int fd, char *buf, int len, unsigned long timeout_ms)
```

Blocking receive with a deadline: like net_recv, but -1 on timeout.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `char *` |  |  |
| `len` | `int` |  |  |
| `timeout_ms` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`net_recv_timeout`](#net_recv_timeout) (headers/net.h:149).

---

<a id="net_close"></a>

### `net_close`

`function` | [net/net.c:1004](../../net/net.c#L1004)

```c
void net_close(int fd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

---

<a id="net_listen"></a>

### `net_listen`

`function` | [net/net.c:1015](../../net/net.c#L1015)

```c
int net_listen(unsigned short port)
```

Docstring: Allocate a socket bound to a local port and listening.

Returns the socket index, or -1 when the table is full.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `int`

---

<a id="net_accept_nb"></a>

### `net_accept_nb`

`function` | [net/net.c:1030](../../net/net.c#L1030)

```c
int net_accept_nb(int fd)
```

Docstring: Take a pending child off a LISTEN socket without waiting.

Returns the child index, or -1 when no handshake has completed yet. The child is ESTABLISHED and owned by the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

**Returns:** `int`

*Called by:* [`polling`](#polling)

---

<a id="polling"></a>

### `polling`

`function` | [net/net.c:1047](../../net/net.c#L1047)

```c
* without polling (the peer's ACK arrives through the driver poll). */ int net_accept(int fd, uns...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `poll` | `the peer's ACK arrives through the driver` |  |  |

**Returns:** `* without`

*Calls:* [`net_accept`](headers.net.h.md#net_accept), [`net_time_ms`](headers.net.h.md#net_time_ms), [`net_accept_nb`](#net_accept_nb)

---

<a id="net_sock_state"></a>

### `net_sock_state`

`function` | [net/net.c:1064](../../net/net.c#L1064)

```c
int net_sock_state(int fd)
```

Docstring: Socket state for diagnostics (the `net` builtin and the httpd selftest). -1 on a wild fd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

**Returns:** `int`

---

<a id="net_sys_is_socket"></a>

### `net_sys_is_socket`

`function` | [net/net.c:1194](../../net/net.c#L1194)

```c
int net_sys_is_socket(long fd)
```

Linux socket ABI entry points (kernel/syscalls.c routes to them).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`net_sys_is_socket`](#net_sys_is_socket) (headers/net.h:115).

*Called by:* [`net_sys_bind`](#net_sys_bind), [`net_sys_connect`](#net_sys_connect), [`net_sys_getsockopt`](#net_sys_getsockopt), [`net_sys_recvfrom`](#net_sys_recvfrom), [`net_sys_sendmmsg`](#net_sys_sendmmsg), [`net_sys_sendmsg`](#net_sys_sendmsg), [`net_sys_sendto`](#net_sys_sendto), [`net_sys_setsockopt`](#net_sys_setsockopt)

---

<a id="net_sys_socket"></a>

### `net_sys_socket`

`function` | [net/net.c:1315](../../net/net.c#L1315)

```c
long net_sys_socket(long a1, long a2, long a3)
```

Linux syscall ABI (sockaddr_in layout matches Linux)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`net_sys_socket`](#net_sys_socket) (headers/net.h:167).

---

<a id="net_sys_connect"></a>

### `net_sys_connect`

`function` | [net/net.c:1342](../../net/net.c#L1342)

```c
long net_sys_connect(long fd, long sockaddr, long addrlen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `sockaddr` | `long` |  |  |
| `addrlen` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_time_ms`](headers.net.h.md#net_time_ms), [`net_config_update`](headers.net.net_config.h.md#net_config_update), [`net_sys_is_socket`](#net_sys_is_socket)

---

<a id="net_sys_bind"></a>

### `net_sys_bind`

`function` | [net/net.c:1390](../../net/net.c#L1390)

```c
long net_sys_bind(long fd, long sockaddr, long addrlen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `sockaddr` | `long` |  |  |
| `addrlen` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_is_socket`](#net_sys_is_socket)

---

<a id="net_sys_listen"></a>

### `net_sys_listen`

`function` | [net/net.c:1412](../../net/net.c#L1412)

```c
long net_sys_listen(long fd, long backlog)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `backlog` | `long` |  |  |

**Returns:** `long`

---

<a id="net_sys_accept"></a>

### `net_sys_accept`

`function` | [net/net.c:1423](../../net/net.c#L1423)

```c
long net_sys_accept(long fd, long sockaddr, long addrlen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `sockaddr` | `long` |  |  |
| `addrlen` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_accept`](headers.net.h.md#net_accept)

*Called by:* [`net_sys_accept4`](#net_sys_accept4)

---

<a id="net_sys_accept4"></a>

### `net_sys_accept4`

`function` | [net/net.c:1441](../../net/net.c#L1441)

```c
long net_sys_accept4(long fd, long sockaddr, long addrlen, long flags)
```

Docstring: accept4(288): accept plus SOCK_NONBLOCK/SOCK_CLOEXEC on the child descriptor.

Flags other than those two are rejected with EINVAL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `sockaddr` | `long` |  |  |
| `addrlen` | `long` |  |  |
| `flags` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_accept`](#net_sys_accept)

---

<a id="net_sys_sendto"></a>

### `net_sys_sendto`

`function` | [net/net.c:1488](../../net/net.c#L1488)

```c
long net_sys_sendto(long fd, long buf, long len, long flags, long to, long tolen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `buf` | `long` |  |  |
| `len` | `long` |  |  |
| `flags` | `long` |  |  |
| `to` | `long` |  |  |
| `tolen` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_is_socket`](#net_sys_is_socket), [`net_sys_unix_send`](#net_sys_unix_send)

---

<a id="net_sys_recvfrom"></a>

### `net_sys_recvfrom`

`function` | [net/net.c:1570](../../net/net.c#L1570)

```c
long net_sys_recvfrom(long fd, long buf, long len, long flags, long from, long fromlen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `buf` | `long` |  |  |
| `len` | `long` |  |  |
| `flags` | `long` |  |  |
| `from` | `long` |  |  |
| `fromlen` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_is_socket`](#net_sys_is_socket), [`net_sys_unix_recv`](#net_sys_unix_recv)

---

<a id="net_sys_sendmsg"></a>

### `net_sys_sendmsg`

`function` | [net/net.c:1614](../../net/net.c#L1614)

```c
long net_sys_sendmsg(long fd, long msg, long flags)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `msg` | `long` |  |  |
| `flags` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_is_socket`](#net_sys_is_socket)

*Called by:* [`net_sys_sendmmsg`](#net_sys_sendmmsg)

---

<a id="net_sys_sendmmsg"></a>

### `net_sys_sendmmsg`

`function` | [net/net.c:1729](../../net/net.c#L1729)

```c
long net_sys_sendmmsg(long fd, long vec, long vlen, long flags)
```

sendmmsg (307): glibc's resolver sends its A and AAAA queries together and treats ENOSYS as a failed lookup.

Returns the messages sent, storing each one's byte count in msg_len; an error on the first is returned.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `vec` | `long` |  |  |
| `vlen` | `long` |  |  |
| `flags` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_is_socket`](#net_sys_is_socket), [`net_sys_sendmsg`](#net_sys_sendmsg)

---

<a id="net_sys_shutdown"></a>

### `net_sys_shutdown`

`function` | [net/net.c:1745](../../net/net.c#L1745)

```c
long net_sys_shutdown(long fd, long how)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `how` | `long` |  |  |

**Returns:** `long`

---

<a id="net_sys_close"></a>

### `net_sys_close`

`function` | [net/net.c:1755](../../net/net.c#L1755)

```c
long net_sys_close(long fd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |

**Returns:** `long`

*Calls:* [`tls_free_fd`](headers.net.h.md#tls_free_fd), [`io_event_post`](headers.sched.h.md#io_event_post)

---

<a id="net_sys_setsockopt"></a>

### `net_sys_setsockopt`

`function` | [net/net.c:1771](../../net/net.c#L1771)

```c
long net_sys_setsockopt(long fd, long level, long name, long val, long len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `level` | `long` |  |  |
| `name` | `long` |  |  |
| `val` | `long` |  |  |
| `len` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_is_socket`](#net_sys_is_socket)

---

<a id="net_sys_getsockopt"></a>

### `net_sys_getsockopt`

`function` | [net/net.c:1806](../../net/net.c#L1806)

```c
long net_sys_getsockopt(long fd, long level, long name, long val, long lenp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `level` | `long` |  |  |
| `name` | `long` |  |  |
| `val` | `long` |  |  |
| `lenp` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_is_socket`](#net_sys_is_socket)

---

<a id="net_sys_getsockname"></a>

### `net_sys_getsockname`

`function` | [net/net.c:1853](../../net/net.c#L1853)

```c
long net_sys_getsockname(long fd, long addr, long lenp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `addr` | `long` |  |  |
| `lenp` | `long` |  |  |

**Returns:** `long`

---

<a id="net_sys_getpeername"></a>

### `net_sys_getpeername`

`function` | [net/net.c:1862](../../net/net.c#L1862)

```c
long net_sys_getpeername(long fd, long addr, long lenp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `addr` | `long` |  |  |
| `lenp` | `long` |  |  |

**Returns:** `long`

---

<a id="net_sys_fcntl"></a>

### `net_sys_fcntl`

`function` | [net/net.c:1880](../../net/net.c#L1880)

```c
long net_sys_fcntl(long fd, long cmd, long arg)
```

fcntl on a socket: O_NONBLOCK through F_GETFL/F_SETFL, FD_CLOEXEC recorded through F_GETFD/F_SETFD (sockets live in one table shared by fork, so execve keeps them; docs/spec/network.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `cmd` | `long` |  |  |
| `arg` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_unix_fcntl`](#net_sys_unix_fcntl)

---

<a id="net_sys_ioctl"></a>

### `net_sys_ioctl`

`function` | [net/net.c:1912](../../net/net.c#L1912)

```c
long net_sys_ioctl(long fd, long req, long arg)
```

ioctl on a socket: FIONREAD answers the bytes a read would return now (a stream's buffered bytes, the size of a datagram socket's next datagram), FIONBIO sets O_NONBLOCK from the int at arg, FIOCLEX and FIONCLEX record FD_CLOEXEC; terminal and every other request is ENOTTY, as Linux answers it for a socket. arg is validated by the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `req` | `long` |  |  |
| `arg` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_unix_ioctl`](#net_sys_unix_ioctl)

---

<a id="net_sys_is_unix"></a>

### `net_sys_is_unix`

`function` | [net/net.c:1979](../../net/net.c#L1979)

```c
int net_sys_is_unix(long fd)
```

AF_UNIX socket pairs: socketpair(2) plus the per-end read/write/poll verbs the fd dispatch routes to.

No pathname namespace yet: only anonymous pairs, no SCM_RIGHTS ancillary data.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`net_sys_is_unix`](#net_sys_is_unix) (headers/net.h:128).

---

<a id="net_sys_unix_socketpair"></a>

### `net_sys_unix_socketpair`

`function` | [net/net.c:1994](../../net/net.c#L1994)

```c
long net_sys_unix_socketpair(long family, long type, long protocol, long sv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `family` | `long` |  |  |
| `type` | `long` |  |  |
| `protocol` | `long` |  |  |
| `sv` | `long` |  |  |

**Returns:** `long`

*Calls:* [`pipe_ring_init`](headers.pipe.h.md#pipe_ring_init)

---

<a id="net_sys_unix_recv"></a>

### `net_sys_unix_recv`

`function` | [net/net.c:2088](../../net/net.c#L2088)

```c
long net_sys_unix_recv(long fd, long buf, long len, long flags)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `buf` | `long` |  |  |
| `len` | `long` |  |  |
| `flags` | `long` |  |  |

**Returns:** `long`

*Called by:* [`net_sys_recvfrom`](#net_sys_recvfrom)

---

<a id="net_sys_unix_send"></a>

### `net_sys_unix_send`

`function` | [net/net.c:2097](../../net/net.c#L2097)

```c
long net_sys_unix_send(long fd, long buf, long len, long flags)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `buf` | `long` |  |  |
| `len` | `long` |  |  |
| `flags` | `long` |  |  |

**Returns:** `long`

*Calls:* [`pipe_ring_space`](headers.pipe.h.md#pipe_ring_space), [`pipe_ring_write`](headers.pipe.h.md#pipe_ring_write), [`yield`](headers.sched.h.md#yield)

*Called by:* [`net_sys_sendto`](#net_sys_sendto)

---

<a id="net_sys_unix_revents"></a>

### `net_sys_unix_revents`

`function` | [net/net.c:2136](../../net/net.c#L2136)

```c
int net_sys_unix_revents(long fd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |

**Returns:** `int`

*Calls:* [`pipe_ring_space`](headers.pipe.h.md#pipe_ring_space)

*Called by:* [`net_fd_revents`](#net_fd_revents)

---

<a id="net_sys_unix_fcntl"></a>

### `net_sys_unix_fcntl`

`function` | [net/net.c:2170](../../net/net.c#L2170)

```c
long net_sys_unix_fcntl(long fd, long cmd, long arg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `cmd` | `long` |  |  |
| `arg` | `long` |  |  |

**Returns:** `long`

*Called by:* [`net_sys_fcntl`](#net_sys_fcntl)

---

<a id="net_sys_unix_ioctl"></a>

### `net_sys_unix_ioctl`

`function` | [net/net.c:2184](../../net/net.c#L2184)

```c
long net_sys_unix_ioctl(long fd, long req, long arg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |
| `req` | `long` |  |  |
| `arg` | `long` |  |  |

**Returns:** `long`

*Called by:* [`net_sys_ioctl`](#net_sys_ioctl)

---

<a id="net_fd_cookie"></a>

### `net_fd_cookie`

`function` | [net/net.c:2206](../../net/net.c#L2206)

```c
unsigned long long net_fd_cookie(long fd)
```

Docstring: Generation cookie of a live socket descriptor, 0 when dead.

Epoll stores it so reuse of the same fd number is detected.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |

**Returns:** `unsigned long long`

---

<a id="net_fd_revents"></a>

### `net_fd_revents`

`function` | [net/net.c:2220](../../net/net.c#L2220)

```c
int net_fd_revents(long fd)
```

Docstring: Unified poll readiness for any descriptor (sockets, UNIX pairs, pipes, eventfds, ttys, files), driving the NIC once so epoll and poll share one truth.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `long` |  |  |

**Returns:** `int`

*Calls:* [`net_sys_unix_revents`](#net_sys_unix_revents)

*Called by:* [`net_sys_poll`](#net_sys_poll)

---

<a id="net_sys_poll"></a>

### `net_sys_poll`

`function` | [net/net.c:2233](../../net/net.c#L2233)

```c
long net_sys_poll(long fds, long nfds, long timeout_ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fds` | `long` |  |  |
| `nfds` | `long` |  |  |
| `timeout_ms` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_time_ms`](headers.net.h.md#net_time_ms), [`io_event_nap`](headers.sched.h.md#io_event_nap), [`io_event_seq`](headers.sched.h.md#io_event_seq), [`signal_pending_current`](headers.sched.h.md#signal_pending_current), [`yield`](headers.sched.h.md#yield), [`net_fd_revents`](#net_fd_revents)

---

<a id="net_sys_dns"></a>

### `net_sys_dns`

`function` | [net/net.c:2278](../../net/net.c#L2278)

```c
long net_sys_dns(long host)
```

MiniOS syscall 200: resolve a hostname, returned as a network-order 32-bit address (like inet_addr), or -1 on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `host` | `long` |  |  |

**Returns:** `long`

---

<a id="net_cmd_status"></a>

### `net_cmd_status`

`function` | [net/net.c:2314](../../net/net.c#L2314)

```c
void net_cmd_status(void)
```

Shell commands

> **Inherited:** Documentation from [`net_cmd_status`](#net_cmd_status) (headers/net.h:138).

*Calls:* [`net_config_dns`](headers.net.net_config.h.md#net_config_dns), [`net_counters`](#net_counters)

---

<a id="net_get_addrs"></a>

### `net_get_addrs`

`function` | [net/net.c:2340](../../net/net.c#L2340)

```c
void net_get_addrs(unsigned char mac_out[NET_ETH_ALEN], unsigned char ip_out[4])
```

Docstring: Copy the station MAC and IP out for status screens.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `NET_ETH_ALEN` | `unsigned char mac_out[ ]` |  |  |
| `ip_out` | `unsigned char [4]` |  |  |

---

<a id="net_cmd_ping"></a>

### `net_cmd_ping`

`function` | [net/net.c:2346](../../net/net.c#L2346)

```c
void net_cmd_ping(const char *ip_text)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ip_text` | `char *` |  |  |

---

<a id="net_cmd_dns"></a>

### `net_cmd_dns`

`function` | [net/net.c:2357](../../net/net.c#L2357)

```c
void net_cmd_dns(const char *host)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `host` | `char *` |  |  |

---

<a id="net_register_symbols"></a>

### `net_register_symbols`

`function` | [net/net.c:2370](../../net/net.c#L2370)

```c
void net_register_symbols(void)
```

*Called by:* [`net_init`](#net_init)

---

<a id="net_init"></a>

### `net_init`

`function` | [net/net.c:2378](../../net/net.c#L2378)

```c
void net_init(void)
```

*Calls:* [`net_register_symbols`](#net_register_symbols)

---

## Macros

<a id="net_tcp_closed"></a>

### `NET_TCP_CLOSED`

`macro` | [net/net.c:434](../../net/net.c#L434)

```c
#define NET_TCP_CLOSED
```

---

<a id="net_tcp_syn_sent"></a>

### `NET_TCP_SYN_SENT`

`macro` | [net/net.c:435](../../net/net.c#L435)

```c
#define NET_TCP_SYN_SENT
```

---

<a id="net_tcp_established"></a>

### `NET_TCP_ESTABLISHED`

`macro` | [net/net.c:436](../../net/net.c#L436)

```c
#define NET_TCP_ESTABLISHED
```

---

<a id="net_tcp_fin_sent"></a>

### `NET_TCP_FIN_SENT`

`macro` | [net/net.c:437](../../net/net.c#L437)

```c
#define NET_TCP_FIN_SENT
```

---

<a id="net_tcp_dead"></a>

### `NET_TCP_DEAD`

`macro` | [net/net.c:438](../../net/net.c#L438)

```c
#define NET_TCP_DEAD
```

---

<a id="net_tcp_listen"></a>

### `NET_TCP_LISTEN`

`macro` | [net/net.c:439](../../net/net.c#L439)

```c
#define NET_TCP_LISTEN
```

---

<a id="net_tcp_syn_rcvd"></a>

### `NET_TCP_SYN_RCVD`

`macro` | [net/net.c:440](../../net/net.c#L440)

```c
#define NET_TCP_SYN_RCVD
```

---

<a id="lnx_af_unix"></a>

### `LNX_AF_UNIX`

`macro` | [net/net.c:1116](../../net/net.c#L1116)

```c
#define LNX_AF_UNIX
```

---

<a id="lnx_af_inet"></a>

### `LNX_AF_INET`

`macro` | [net/net.c:1117](../../net/net.c#L1117)

```c
#define LNX_AF_INET
```

---

<a id="lnx_sock_stream"></a>

### `LNX_SOCK_STREAM`

`macro` | [net/net.c:1118](../../net/net.c#L1118)

```c
#define LNX_SOCK_STREAM
```

---

<a id="lnx_sock_dgram"></a>

### `LNX_SOCK_DGRAM`

`macro` | [net/net.c:1119](../../net/net.c#L1119)

```c
#define LNX_SOCK_DGRAM
```

---

<a id="lnx_sock_type_mask"></a>

### `LNX_SOCK_TYPE_MASK`

`macro` | [net/net.c:1120](../../net/net.c#L1120)

```c
#define LNX_SOCK_TYPE_MASK
```

---

<a id="lnx_sock_nonblock"></a>

### `LNX_SOCK_NONBLOCK`

`macro` | [net/net.c:1121](../../net/net.c#L1121)

```c
#define LNX_SOCK_NONBLOCK
```

---

<a id="lnx_sock_cloexec"></a>

### `LNX_SOCK_CLOEXEC`

`macro` | [net/net.c:1122](../../net/net.c#L1122)

```c
#define LNX_SOCK_CLOEXEC
```

---

<a id="lnx_ipproto_tcp"></a>

### `LNX_IPPROTO_TCP`

`macro` | [net/net.c:1123](../../net/net.c#L1123)

```c
#define LNX_IPPROTO_TCP
```

---

<a id="lnx_ipproto_udp"></a>

### `LNX_IPPROTO_UDP`

`macro` | [net/net.c:1124](../../net/net.c#L1124)

```c
#define LNX_IPPROTO_UDP
```

---

<a id="lnx_msg_peek"></a>

### `LNX_MSG_PEEK`

`macro` | [net/net.c:1125](../../net/net.c#L1125)

```c
#define LNX_MSG_PEEK
```

---

<a id="lnx_msg_trunc"></a>

### `LNX_MSG_TRUNC`

`macro` | [net/net.c:1126](../../net/net.c#L1126)

```c
#define LNX_MSG_TRUNC
```

---

<a id="lnx_msg_dontwait"></a>

### `LNX_MSG_DONTWAIT`

`macro` | [net/net.c:1127](../../net/net.c#L1127)

```c
#define LNX_MSG_DONTWAIT
```

---

<a id="lnx_msg_nosignal"></a>

### `LNX_MSG_NOSIGNAL`

`macro` | [net/net.c:1128](../../net/net.c#L1128)

```c
#define LNX_MSG_NOSIGNAL
```

---

<a id="lnx_sol_socket"></a>

### `LNX_SOL_SOCKET`

`macro` | [net/net.c:1129](../../net/net.c#L1129)

```c
#define LNX_SOL_SOCKET
```

---

<a id="lnx_so_reuseaddr"></a>

### `LNX_SO_REUSEADDR`

`macro` | [net/net.c:1130](../../net/net.c#L1130)

```c
#define LNX_SO_REUSEADDR
```

---

<a id="lnx_so_type"></a>

### `LNX_SO_TYPE`

`macro` | [net/net.c:1131](../../net/net.c#L1131)

```c
#define LNX_SO_TYPE
```

---

<a id="lnx_so_error"></a>

### `LNX_SO_ERROR`

`macro` | [net/net.c:1132](../../net/net.c#L1132)

```c
#define LNX_SO_ERROR
```

---

<a id="lnx_so_sndbuf"></a>

### `LNX_SO_SNDBUF`

`macro` | [net/net.c:1133](../../net/net.c#L1133)

```c
#define LNX_SO_SNDBUF
```

---

<a id="lnx_so_rcvbuf"></a>

### `LNX_SO_RCVBUF`

`macro` | [net/net.c:1134](../../net/net.c#L1134)

```c
#define LNX_SO_RCVBUF
```

---

<a id="lnx_so_keepalive"></a>

### `LNX_SO_KEEPALIVE`

`macro` | [net/net.c:1135](../../net/net.c#L1135)

```c
#define LNX_SO_KEEPALIVE
```

---

<a id="lnx_so_linger"></a>

### `LNX_SO_LINGER`

`macro` | [net/net.c:1136](../../net/net.c#L1136)

```c
#define LNX_SO_LINGER
```

---

<a id="lnx_so_rcvtimeo"></a>

### `LNX_SO_RCVTIMEO`

`macro` | [net/net.c:1137](../../net/net.c#L1137)

```c
#define LNX_SO_RCVTIMEO
```

---

<a id="lnx_so_sndtimeo"></a>

### `LNX_SO_SNDTIMEO`

`macro` | [net/net.c:1138](../../net/net.c#L1138)

```c
#define LNX_SO_SNDTIMEO
```

---

<a id="lnx_ipproto_ip"></a>

### `LNX_IPPROTO_IP`

`macro` | [net/net.c:1139](../../net/net.c#L1139)

```c
#define LNX_IPPROTO_IP
```

---

<a id="lnx_ip_tos"></a>

### `LNX_IP_TOS`

`macro` | [net/net.c:1140](../../net/net.c#L1140)

```c
#define LNX_IP_TOS
```

---

<a id="lnx_ip_ttl"></a>

### `LNX_IP_TTL`

`macro` | [net/net.c:1141](../../net/net.c#L1141)

```c
#define LNX_IP_TTL
```

---

<a id="lnx_ip_mtu_discover"></a>

### `LNX_IP_MTU_DISCOVER`

`macro` | [net/net.c:1142](../../net/net.c#L1142)

```c
#define LNX_IP_MTU_DISCOVER
```

---

<a id="lnx_ip_recverr"></a>

### `LNX_IP_RECVERR`

`macro` | [net/net.c:1143](../../net/net.c#L1143)

```c
#define LNX_IP_RECVERR
```

---

<a id="net_ip_default_ttl"></a>

### `NET_IP_DEFAULT_TTL`

`macro` | [net/net.c:1144](../../net/net.c#L1144)

```c
#define NET_IP_DEFAULT_TTL
```

---

<a id="lnx_tcp_nodelay"></a>

### `LNX_TCP_NODELAY`

`macro` | [net/net.c:1145](../../net/net.c#L1145)

```c
#define LNX_TCP_NODELAY
```

---

<a id="lnx_tcp_keepidle"></a>

### `LNX_TCP_KEEPIDLE`

`macro` | [net/net.c:1146](../../net/net.c#L1146)

```c
#define LNX_TCP_KEEPIDLE
```

---

<a id="lnx_tcp_keepintvl"></a>

### `LNX_TCP_KEEPINTVL`

`macro` | [net/net.c:1147](../../net/net.c#L1147)

```c
#define LNX_TCP_KEEPINTVL
```

---

<a id="lnx_tcp_keepcnt"></a>

### `LNX_TCP_KEEPCNT`

`macro` | [net/net.c:1148](../../net/net.c#L1148)

```c
#define LNX_TCP_KEEPCNT
```

---

<a id="lnx_o_rdwr"></a>

### `LNX_O_RDWR`

`macro` | [net/net.c:1149](../../net/net.c#L1149)

```c
#define LNX_O_RDWR
```

---

<a id="lnx_o_nonblock"></a>

### `LNX_O_NONBLOCK`

`macro` | [net/net.c:1150](../../net/net.c#L1150)

```c
#define LNX_O_NONBLOCK
```

---

<a id="lnx_fd_cloexec"></a>

### `LNX_FD_CLOEXEC`

`macro` | [net/net.c:1151](../../net/net.c#L1151)

```c
#define LNX_FD_CLOEXEC
```

---

<a id="lnx_f_getfd"></a>

### `LNX_F_GETFD`

`macro` | [net/net.c:1152](../../net/net.c#L1152)

```c
#define LNX_F_GETFD
```

---

<a id="lnx_f_setfd"></a>

### `LNX_F_SETFD`

`macro` | [net/net.c:1153](../../net/net.c#L1153)

```c
#define LNX_F_SETFD
```

---

<a id="lnx_f_getfl"></a>

### `LNX_F_GETFL`

`macro` | [net/net.c:1154](../../net/net.c#L1154)

```c
#define LNX_F_GETFL
```

---

<a id="lnx_f_setfl"></a>

### `LNX_F_SETFL`

`macro` | [net/net.c:1155](../../net/net.c#L1155)

```c
#define LNX_F_SETFL
```

---

<a id="lnx_pollin"></a>

### `LNX_POLLIN`

`macro` | [net/net.c:1156](../../net/net.c#L1156)

```c
#define LNX_POLLIN
```

---

<a id="lnx_pollout"></a>

### `LNX_POLLOUT`

`macro` | [net/net.c:1157](../../net/net.c#L1157)

```c
#define LNX_POLLOUT
```

---

<a id="lnx_pollerr"></a>

### `LNX_POLLERR`

`macro` | [net/net.c:1158](../../net/net.c#L1158)

```c
#define LNX_POLLERR
```

---

<a id="lnx_pollhup"></a>

### `LNX_POLLHUP`

`macro` | [net/net.c:1159](../../net/net.c#L1159)

```c
#define LNX_POLLHUP
```

---

<a id="lnx_pollnval"></a>

### `LNX_POLLNVAL`

`macro` | [net/net.c:1160](../../net/net.c#L1160)

```c
#define LNX_POLLNVAL
```

---

<a id="lnx_ebadf"></a>

### `LNX_EBADF`

`macro` | [net/net.c:1161](../../net/net.c#L1161)

```c
#define LNX_EBADF
```

---

<a id="lnx_emfile"></a>

### `LNX_EMFILE`

`macro` | [net/net.c:1162](../../net/net.c#L1162)

```c
#define LNX_EMFILE
```

---

<a id="lnx_eagain"></a>

### `LNX_EAGAIN`

`macro` | [net/net.c:1163](../../net/net.c#L1163)

```c
#define LNX_EAGAIN
```

---

<a id="lnx_efault"></a>

### `LNX_EFAULT`

`macro` | [net/net.c:1164](../../net/net.c#L1164)

```c
#define LNX_EFAULT
```

---

<a id="lnx_einval"></a>

### `LNX_EINVAL`

`macro` | [net/net.c:1165](../../net/net.c#L1165)

```c
#define LNX_EINVAL
```

---

<a id="lnx_epipe"></a>

### `LNX_EPIPE`

`macro` | [net/net.c:1166](../../net/net.c#L1166)

```c
#define LNX_EPIPE
```

---

<a id="lnx_edestaddrreq"></a>

### `LNX_EDESTADDRREQ`

`macro` | [net/net.c:1167](../../net/net.c#L1167)

```c
#define LNX_EDESTADDRREQ
```

---

<a id="lnx_emsgsize"></a>

### `LNX_EMSGSIZE`

`macro` | [net/net.c:1168](../../net/net.c#L1168)

```c
#define LNX_EMSGSIZE
```

---

<a id="lnx_enoprotoopt"></a>

### `LNX_ENOPROTOOPT`

`macro` | [net/net.c:1169](../../net/net.c#L1169)

```c
#define LNX_ENOPROTOOPT
```

---

<a id="lnx_eprotonosupport"></a>

### `LNX_EPROTONOSUPPORT`

`macro` | [net/net.c:1170](../../net/net.c#L1170)

```c
#define LNX_EPROTONOSUPPORT
```

---

<a id="lnx_eopnotsupp"></a>

### `LNX_EOPNOTSUPP`

`macro` | [net/net.c:1171](../../net/net.c#L1171)

```c
#define LNX_EOPNOTSUPP
```

---

<a id="lnx_eafnosupport"></a>

### `LNX_EAFNOSUPPORT`

`macro` | [net/net.c:1172](../../net/net.c#L1172)

```c
#define LNX_EAFNOSUPPORT
```

---

<a id="lnx_eisconn"></a>

### `LNX_EISCONN`

`macro` | [net/net.c:1173](../../net/net.c#L1173)

```c
#define LNX_EISCONN
```

---

<a id="lnx_enotconn"></a>

### `LNX_ENOTCONN`

`macro` | [net/net.c:1174](../../net/net.c#L1174)

```c
#define LNX_ENOTCONN
```

---

<a id="lnx_etimedout"></a>

### `LNX_ETIMEDOUT`

`macro` | [net/net.c:1175](../../net/net.c#L1175)

```c
#define LNX_ETIMEDOUT
```

---

<a id="lnx_econnrefused"></a>

### `LNX_ECONNREFUSED`

`macro` | [net/net.c:1176](../../net/net.c#L1176)

```c
#define LNX_ECONNREFUSED
```

---

<a id="lnx_ealready"></a>

### `LNX_EALREADY`

`macro` | [net/net.c:1177](../../net/net.c#L1177)

```c
#define LNX_EALREADY
```

---

<a id="lnx_einprogress"></a>

### `LNX_EINPROGRESS`

`macro` | [net/net.c:1178](../../net/net.c#L1178)

```c
#define LNX_EINPROGRESS
```

---

<a id="net_send_flags_ok"></a>

### `NET_SEND_FLAGS_OK`

`macro` | [net/net.c:1179](../../net/net.c#L1179)

```c
#define NET_SEND_FLAGS_OK
```

---

<a id="net_unix_flags_ok"></a>

### `NET_UNIX_FLAGS_OK`

`macro` | [net/net.c:1180](../../net/net.c#L1180)

```c
#define NET_UNIX_FLAGS_OK
```

---

<a id="net_recv_flags_ok"></a>

### `NET_RECV_FLAGS_OK`

`macro` | [net/net.c:1181](../../net/net.c#L1181)

```c
#define NET_RECV_FLAGS_OK
```

---

<a id="lnx_fionread"></a>

### `LNX_FIONREAD`

`macro` | [net/net.c:1901](../../net/net.c#L1901)

```c
#define LNX_FIONREAD
```

---

<a id="lnx_fionbio"></a>

### `LNX_FIONBIO`

`macro` | [net/net.c:1902](../../net/net.c#L1902)

```c
#define LNX_FIONBIO
```

---

<a id="lnx_fionclex"></a>

### `LNX_FIONCLEX`

`macro` | [net/net.c:1903](../../net/net.c#L1903)

```c
#define LNX_FIONCLEX
```

---

<a id="lnx_fioclex"></a>

### `LNX_FIOCLEX`

`macro` | [net/net.c:1904](../../net/net.c#L1904)

```c
#define LNX_FIOCLEX
```

---

<a id="lnx_enotty"></a>

### `LNX_ENOTTY`

`macro` | [net/net.c:1905](../../net/net.c#L1905)

```c
#define LNX_ENOTTY
```

---

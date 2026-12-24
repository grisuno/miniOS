# `headers/dhcp_msg.h`

> Source: [headers/dhcp_msg.h:1](../../headers/dhcp_msg.h#L1) | language `h` | coverage 26.7% | [API index](../index.md)

Docstring: dhcp_msg.h - DHCP client messages (RFC 2131, RFC 2132).

## Contents

- **Structs:** [`dhcp_reply_t`](#dhcp_reply_t)
- **Functions:** [`dhcp_get32`](#dhcp_get32), [`dhcp_put32`](#dhcp_put32), [`dhcp_host_ok`](#dhcp_host_ok), [`dhcp_mask_ok`](#dhcp_mask_ok), [`dhcp_same_net`](#dhcp_same_net), [`dhcp_build`](#dhcp_build), [`dhcp_parse`](#dhcp_parse)
- **Macros:** [`DHCP_CLIENT_PORT`](#dhcp_client_port), [`DHCP_SERVER_PORT`](#dhcp_server_port), [`DHCP_DISCOVER`](#dhcp_discover), [`DHCP_OFFER`](#dhcp_offer), [`DHCP_REQUEST`](#dhcp_request), [`DHCP_ACK`](#dhcp_ack), [`DHCP_NAK`](#dhcp_nak), [`DHCP_FIXED_LEN`](#dhcp_fixed_len), [`DHCP_REQUEST_LEN`](#dhcp_request_len), [`DHCP_LEASE_MIN_S`](#dhcp_lease_min_s), [`DHCP_LEASE_DEFAULT_S`](#dhcp_lease_default_s), [`DHCP_OPT_PAD`](#dhcp_opt_pad), [`DHCP_OPT_MASK`](#dhcp_opt_mask), [`DHCP_OPT_ROUTER`](#dhcp_opt_router), [`DHCP_OPT_DNS`](#dhcp_opt_dns), [`DHCP_OPT_WANTED_IP`](#dhcp_opt_wanted_ip), [`DHCP_OPT_LEASE`](#dhcp_opt_lease), [`DHCP_OPT_TYPE`](#dhcp_opt_type), [`DHCP_OPT_SERVER`](#dhcp_opt_server), [`DHCP_OPT_LIST`](#dhcp_opt_list), [`DHCP_OPT_END`](#dhcp_opt_end)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_dhcp_msg_h__dhcp_mask_ok(["dhcp_mask_ok"])
    n_headers_dhcp_msg_h__dhcp_get32(["dhcp_get32"])
    n_headers_dhcp_msg_h__dhcp_same_net(["dhcp_same_net"])
    n_headers_dhcp_msg_h__dhcp_build(["dhcp_build"])
    n_headers_dhcp_msg_h__dhcp_put32(["dhcp_put32"])
    n_headers_dhcp_msg_h__dhcp_parse(["dhcp_parse"])
    n_headers_dhcp_msg_h__dhcp_host_ok(["dhcp_host_ok"])
    n_headers_dhcp_msg_h__dhcp_mask_ok --> n_headers_dhcp_msg_h__dhcp_get32
    n_headers_dhcp_msg_h__dhcp_same_net --> n_headers_dhcp_msg_h__dhcp_get32
    n_headers_dhcp_msg_h__dhcp_build --> n_headers_dhcp_msg_h__dhcp_put32
    n_headers_dhcp_msg_h__dhcp_parse --> n_headers_dhcp_msg_h__dhcp_get32
    n_headers_dhcp_msg_h__dhcp_parse --> n_headers_dhcp_msg_h__dhcp_host_ok
    n_headers_dhcp_msg_h__dhcp_parse --> n_headers_dhcp_msg_h__dhcp_mask_ok
    n_headers_dhcp_msg_h__dhcp_parse --> n_headers_dhcp_msg_h__dhcp_same_net
```

## Structs

<a id="dhcp_reply_t"></a>

### `dhcp_reply_t`

`struct` | [headers/dhcp_msg.h:40](../../headers/dhcp_msg.h#L40)

```c
typedef struct
```

Docstring: What a reply says.

Addresses are network order; all zero means not given.

---

## Functions

<a id="dhcp_get32"></a>

### `dhcp_get32`

`function` `inline` `static` | [headers/dhcp_msg.h:50](../../headers/dhcp_msg.h#L50)

```c
static inline unsigned int dhcp_get32(const unsigned char *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned char *` |  |  |

**Returns:** `unsigned int`

*Called by:* [`dhcp_mask_ok`](#dhcp_mask_ok), [`dhcp_parse`](#dhcp_parse), [`dhcp_same_net`](#dhcp_same_net)

---

<a id="dhcp_put32"></a>

### `dhcp_put32`

`function` `inline` `static` | [headers/dhcp_msg.h:54](../../headers/dhcp_msg.h#L54)

```c
static inline void dhcp_put32(unsigned char *p, unsigned int v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned char *` |  |  |
| `v` | `unsigned int` |  |  |

*Called by:* [`dhcp_build`](#dhcp_build)

---

<a id="dhcp_host_ok"></a>

### `dhcp_host_ok`

`function` `inline` `static` | [headers/dhcp_msg.h:62](../../headers/dhcp_msg.h#L62)

```c
static inline int dhcp_host_ok(const unsigned char ip[4])
```

Docstring: 1 for an address one machine can have.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ip` | `unsigned char [4]` |  |  |

**Returns:** `int`

*Called by:* [`dhcp_parse`](#dhcp_parse)

---

<a id="dhcp_mask_ok"></a>

### `dhcp_mask_ok`

`function` `inline` `static` | [headers/dhcp_msg.h:67](../../headers/dhcp_msg.h#L67)

```c
static inline int dhcp_mask_ok(const unsigned char mask[4])
```

Docstring: 1 for a netmask: ones, then zeros, neither missing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mask` | `unsigned char [4]` |  |  |

**Returns:** `int`

*Calls:* [`dhcp_get32`](#dhcp_get32)

*Called by:* [`dhcp_parse`](#dhcp_parse)

---

<a id="dhcp_same_net"></a>

### `dhcp_same_net`

`function` `inline` `static` | [headers/dhcp_msg.h:72](../../headers/dhcp_msg.h#L72)

```c
static inline int dhcp_same_net(const unsigned char a[4], const unsigned char b[4], const unsigned char mask[4])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `unsigned char [4]` |  |  |
| `b` | `unsigned char [4]` |  |  |
| `mask` | `unsigned char [4]` |  |  |

**Returns:** `int`

*Calls:* [`dhcp_get32`](#dhcp_get32)

*Called by:* [`dhcp_parse`](#dhcp_parse)

---

<a id="dhcp_build"></a>

### `dhcp_build`

`function` `inline` `static` | [headers/dhcp_msg.h:79](../../headers/dhcp_msg.h#L79)

```c
static inline void dhcp_build(unsigned char out[DHCP_REQUEST_LEN], int type, unsigned int xid, const unsigned char mac[6], const unsigned char *want, const unsigned char *server)
```

Docstring: Write a DISCOVER or REQUEST of DHCP_REQUEST_LEN bytes. want and server may be null.

The reply is asked for by broadcast: this machine has no address yet.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `DHCP_REQUEST_LEN` | `unsigned char out[ ]` |  |  |
| `type` | `int` |  |  |
| `xid` | `unsigned int` |  |  |
| `mac` | `unsigned char [6]` |  |  |
| `want` | `unsigned char *` |  |  |
| `server` | `unsigned char *` |  |  |

*Calls:* [`dhcp_put32`](#dhcp_put32)

---

<a id="dhcp_parse"></a>

### `dhcp_parse`

`function` `inline` `static` | [headers/dhcp_msg.h:115](../../headers/dhcp_msg.h#L115)

```c
static inline int dhcp_parse(const unsigned char *p, unsigned len, unsigned int xid, const unsigned char mac[6], dhcp_reply_t *r)
```

Docstring: Read a reply to transaction xid of machine mac.

Returns 0 when it is not one, is damaged, or offers an address no machine can have. A missing or impossible mask becomes 255.255.255.0; a router outside the network is dropped, since it could not be reached.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |
| `xid` | `unsigned int` |  |  |
| `mac` | `unsigned char [6]` |  |  |
| `r` | `dhcp_reply_t *` |  |  |

**Returns:** `int`

*Calls:* [`dhcp_get32`](#dhcp_get32), [`dhcp_host_ok`](#dhcp_host_ok), [`dhcp_mask_ok`](#dhcp_mask_ok), [`dhcp_same_net`](#dhcp_same_net)

*Called by:* [`net_config_rx`](net.net_config.c.md#net_config_rx)

---

## Macros

<a id="dhcp_client_port"></a>

### `DHCP_CLIENT_PORT`

`macro` | [headers/dhcp_msg.h:11](../../headers/dhcp_msg.h#L11)

```c
#define DHCP_CLIENT_PORT
```

---

<a id="dhcp_server_port"></a>

### `DHCP_SERVER_PORT`

`macro` | [headers/dhcp_msg.h:12](../../headers/dhcp_msg.h#L12)

```c
#define DHCP_SERVER_PORT
```

---

<a id="dhcp_discover"></a>

### `DHCP_DISCOVER`

`macro` | [headers/dhcp_msg.h:13](../../headers/dhcp_msg.h#L13)

```c
#define DHCP_DISCOVER
```

---

<a id="dhcp_offer"></a>

### `DHCP_OFFER`

`macro` | [headers/dhcp_msg.h:14](../../headers/dhcp_msg.h#L14)

```c
#define DHCP_OFFER
```

---

<a id="dhcp_request"></a>

### `DHCP_REQUEST`

`macro` | [headers/dhcp_msg.h:15](../../headers/dhcp_msg.h#L15)

```c
#define DHCP_REQUEST
```

---

<a id="dhcp_ack"></a>

### `DHCP_ACK`

`macro` | [headers/dhcp_msg.h:16](../../headers/dhcp_msg.h#L16)

```c
#define DHCP_ACK
```

---

<a id="dhcp_nak"></a>

### `DHCP_NAK`

`macro` | [headers/dhcp_msg.h:17](../../headers/dhcp_msg.h#L17)

```c
#define DHCP_NAK
```

---

<a id="dhcp_fixed_len"></a>

### `DHCP_FIXED_LEN`

`macro` | [headers/dhcp_msg.h:21](../../headers/dhcp_msg.h#L21)

```c
#define DHCP_FIXED_LEN
```

Docstring: Fixed part with the magic cookie, and the size every request is padded to (the least some servers accept).

---

<a id="dhcp_request_len"></a>

### `DHCP_REQUEST_LEN`

`macro` | [headers/dhcp_msg.h:22](../../headers/dhcp_msg.h#L22)

```c
#define DHCP_REQUEST_LEN
```

---

<a id="dhcp_lease_min_s"></a>

### `DHCP_LEASE_MIN_S`

`macro` | [headers/dhcp_msg.h:24](../../headers/dhcp_msg.h#L24)

```c
#define DHCP_LEASE_MIN_S
```

Docstring: Shortest lease honoured and the one assumed when none is given.

---

<a id="dhcp_lease_default_s"></a>

### `DHCP_LEASE_DEFAULT_S`

`macro` | [headers/dhcp_msg.h:25](../../headers/dhcp_msg.h#L25)

```c
#define DHCP_LEASE_DEFAULT_S
```

---

<a id="dhcp_opt_pad"></a>

### `DHCP_OPT_PAD`

`macro` | [headers/dhcp_msg.h:27](../../headers/dhcp_msg.h#L27)

```c
#define DHCP_OPT_PAD
```

---

<a id="dhcp_opt_mask"></a>

### `DHCP_OPT_MASK`

`macro` | [headers/dhcp_msg.h:28](../../headers/dhcp_msg.h#L28)

```c
#define DHCP_OPT_MASK
```

---

<a id="dhcp_opt_router"></a>

### `DHCP_OPT_ROUTER`

`macro` | [headers/dhcp_msg.h:29](../../headers/dhcp_msg.h#L29)

```c
#define DHCP_OPT_ROUTER
```

---

<a id="dhcp_opt_dns"></a>

### `DHCP_OPT_DNS`

`macro` | [headers/dhcp_msg.h:30](../../headers/dhcp_msg.h#L30)

```c
#define DHCP_OPT_DNS
```

---

<a id="dhcp_opt_wanted_ip"></a>

### `DHCP_OPT_WANTED_IP`

`macro` | [headers/dhcp_msg.h:31](../../headers/dhcp_msg.h#L31)

```c
#define DHCP_OPT_WANTED_IP
```

---

<a id="dhcp_opt_lease"></a>

### `DHCP_OPT_LEASE`

`macro` | [headers/dhcp_msg.h:32](../../headers/dhcp_msg.h#L32)

```c
#define DHCP_OPT_LEASE
```

---

<a id="dhcp_opt_type"></a>

### `DHCP_OPT_TYPE`

`macro` | [headers/dhcp_msg.h:33](../../headers/dhcp_msg.h#L33)

```c
#define DHCP_OPT_TYPE
```

---

<a id="dhcp_opt_server"></a>

### `DHCP_OPT_SERVER`

`macro` | [headers/dhcp_msg.h:34](../../headers/dhcp_msg.h#L34)

```c
#define DHCP_OPT_SERVER
```

---

<a id="dhcp_opt_list"></a>

### `DHCP_OPT_LIST`

`macro` | [headers/dhcp_msg.h:35](../../headers/dhcp_msg.h#L35)

```c
#define DHCP_OPT_LIST
```

---

<a id="dhcp_opt_end"></a>

### `DHCP_OPT_END`

`macro` | [headers/dhcp_msg.h:36](../../headers/dhcp_msg.h#L36)

```c
#define DHCP_OPT_END
```

---

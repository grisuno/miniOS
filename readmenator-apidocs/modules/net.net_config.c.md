# `net/net_config.c`

> Source: [net/net_config.c:1](../../net/net_config.c#L1) | language `c` | coverage 38.1% | [API index](../index.md)

Docstring: net_config.c - IPv4 configuration over DHCP.

Contract in

## Contents

- **Functions:** [`net_config_dns`](#net_config_dns), [`net_config_prefer_dns`](#net_config_prefer_dns), [`net_config_waiting`](#net_config_waiting), [`net_config_rx`](#net_config_rx), [`net_config_update`](#net_config_update), [`net_config_renew`](#net_config_renew)
- **Macros:** [`ANSWER_MS`](#answer_ms), [`TRIES_BOOT`](#tries_boot), [`TRIES_LATER`](#tries_later), [`RETRY_MS`](#retry_ms), [`CABLE_MS`](#cable_ms), [`RENEW_MAX_S`](#renew_max_s), [`ETH_LEN`](#eth_len), [`IP_LEN`](#ip_len), [`UDP_LEN`](#udp_len), [`IP_TTL`](#ip_ttl), [`FRAME_LEN`](#frame_len), [`RESOLV_PATH`](#resolv_path), [`RESOLV_TMP`](#resolv_tmp), [`RESOLV_MAX`](#resolv_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_net_net_config_c__net_config_rx(["net_config_rx"])
    n_headers_dhcp_msg_h__dhcp_parse["dhcp_msg.dhcp_parse"]
    n_headers_net_net_config_h__net_link_mac["net_config.net_link_mac"]
    n_net_net_config_c__net_config_update(["net_config_update"])
    n_headers_net_h__net_time_ms["net.net_time_ms"]
    n_headers_net_net_config_h__net_link_poll["net_config.net_link_poll"]
    n_headers_net_net_config_h__net_link_up["net_config.net_link_up"]
    n_net_net_config_c__net_config_rx -.-> n_headers_dhcp_msg_h__dhcp_parse
    n_net_net_config_c__net_config_rx -.-> n_headers_net_net_config_h__net_link_mac
    n_net_net_config_c__net_config_update -.-> n_headers_net_h__net_time_ms
    n_net_net_config_c__net_config_update -.-> n_headers_net_net_config_h__net_link_mac
    n_net_net_config_c__net_config_update -.-> n_headers_net_net_config_h__net_link_poll
    n_net_net_config_c__net_config_update -.-> n_headers_net_net_config_h__net_link_up
```

## Functions

<a id="net_config_dns"></a>

### `net_config_dns`

`function` `const` | [net/net_config.c:49](../../net/net_config.c#L49)

```c
const unsigned char *net_config_dns(void)
```

Docstring: The name server in use.

**Returns:** `unsigned char *`

> **Inherited:** Documentation from [`net_config_dns`](#net_config_dns) (headers/net/net_config.h:32).

---

<a id="net_config_prefer_dns"></a>

### `net_config_prefer_dns`

`function` | [net/net_config.c:68](../../net/net_config.c#L68)

```c
void net_config_prefer_dns(const unsigned char ip[4])
```

Docstring: Prefer this name server; all zero uses the network's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ip` | `unsigned char [4]` |  |  |

> **Inherited:** Documentation from [`net_config_prefer_dns`](#net_config_prefer_dns) (headers/net/net_config.h:30).

---

<a id="net_config_waiting"></a>

### `net_config_waiting`

`function` | [net/net_config.c:73](../../net/net_config.c#L73)

```c
int net_config_waiting(void)
```

Docstring: 1 while a DHCP reply is awaited; then give it here.

**Returns:** `int`

> **Inherited:** Documentation from [`net_config_waiting`](#net_config_waiting) (headers/net/net_config.h:27).

---

<a id="net_config_rx"></a>

### `net_config_rx`

`function` | [net/net_config.c:77](../../net/net_config.c#L77)

```c
void net_config_rx(const unsigned char *data, unsigned len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |

*Calls:* [`dhcp_parse`](headers.dhcp_msg.h.md#dhcp_parse), [`net_link_mac`](headers.net.net_config.h.md#net_link_mac)

---

<a id="net_config_update"></a>

### `net_config_update`

`function` | [net/net_config.c:179](../../net/net_config.c#L179)

```c
void net_config_update(int boot)
```

Docstring: Get or renew the address when it is time to. boot allows more attempts.

Process context, no locks held: it waits for the network and writes etc/resolv.conf.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boot` | `int` |  |  |

> **Inherited:** Documentation from [`net_config_update`](#net_config_update) (headers/net/net_config.h:23).

*Calls:* [`net_time_ms`](headers.net.h.md#net_time_ms), [`net_link_mac`](headers.net.net_config.h.md#net_link_mac), [`net_link_poll`](headers.net.net_config.h.md#net_link_poll), [`net_link_up`](headers.net.net_config.h.md#net_link_up)

---

<a id="net_config_renew"></a>

### `net_config_renew`

`function` | [net/net_config.c:191](../../net/net_config.c#L191)

```c
int net_config_renew(void)
```

Docstring: Ask again now (`net dhcp`).

Returns 1 with a lease.

**Returns:** `int`

> **Inherited:** Documentation from [`net_config_renew`](#net_config_renew) (headers/net/net_config.h:25).

---

## Macros

<a id="answer_ms"></a>

### `ANSWER_MS`

`macro` | [net/net_config.c:15](../../net/net_config.c#L15)

```c
#define ANSWER_MS
```

Docstring: How long to wait for each answer, how often to ask, how long to leave an unanswered network alone, and the longest wait between renewals.

---

<a id="tries_boot"></a>

### `TRIES_BOOT`

`macro` | [net/net_config.c:16](../../net/net_config.c#L16)

```c
#define TRIES_BOOT
```

---

<a id="tries_later"></a>

### `TRIES_LATER`

`macro` | [net/net_config.c:17](../../net/net_config.c#L17)

```c
#define TRIES_LATER
```

---

<a id="retry_ms"></a>

### `RETRY_MS`

`macro` | [net/net_config.c:18](../../net/net_config.c#L18)

```c
#define RETRY_MS
```

---

<a id="cable_ms"></a>

### `CABLE_MS`

`macro` | [net/net_config.c:20](../../net/net_config.c#L20)

```c
#define CABLE_MS
```

Docstring: Longest a card takes to agree a speed after it starts.

---

<a id="renew_max_s"></a>

### `RENEW_MAX_S`

`macro` | [net/net_config.c:21](../../net/net_config.c#L21)

```c
#define RENEW_MAX_S
```

---

<a id="eth_len"></a>

### `ETH_LEN`

`macro` | [net/net_config.c:23](../../net/net_config.c#L23)

```c
#define ETH_LEN
```

---

<a id="ip_len"></a>

### `IP_LEN`

`macro` | [net/net_config.c:24](../../net/net_config.c#L24)

```c
#define IP_LEN
```

---

<a id="udp_len"></a>

### `UDP_LEN`

`macro` | [net/net_config.c:25](../../net/net_config.c#L25)

```c
#define UDP_LEN
```

---

<a id="ip_ttl"></a>

### `IP_TTL`

`macro` | [net/net_config.c:26](../../net/net_config.c#L26)

```c
#define IP_TTL
```

---

<a id="frame_len"></a>

### `FRAME_LEN`

`macro` | [net/net_config.c:27](../../net/net_config.c#L27)

```c
#define FRAME_LEN
```

---

<a id="resolv_path"></a>

### `RESOLV_PATH`

`macro` | [net/net_config.c:29](../../net/net_config.c#L29)

```c
#define RESOLV_PATH
```

---

<a id="resolv_tmp"></a>

### `RESOLV_TMP`

`macro` | [net/net_config.c:30](../../net/net_config.c#L30)

```c
#define RESOLV_TMP
```

---

<a id="resolv_max"></a>

### `RESOLV_MAX`

`macro` | [net/net_config.c:31](../../net/net_config.c#L31)

```c
#define RESOLV_MAX
```

---

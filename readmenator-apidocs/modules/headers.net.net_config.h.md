# `headers/net/net_config.h`

> Source: [headers/net/net_config.h:1](../../headers/net/net_config.h#L1) | language `h` | coverage 53.3% | [API index](../index.md)

Docstring: net_config.h - this machine's IPv4 configuration

## Contents

- **Structs:** [`net_config_t`](#net_config_t)
- **Functions:** [`net_config_update`](#net_config_update), [`net_config_renew`](#net_config_renew), [`net_config_waiting`](#net_config_waiting), [`net_config_rx`](#net_config_rx), [`net_config_prefer_dns`](#net_config_prefer_dns), [`net_config_dns`](#net_config_dns), [`connected`](#connected), [`net_link_mac`](#net_link_mac), [`net_link_send`](#net_link_send), [`net_link_poll`](#net_link_poll), [`net_link_up`](#net_link_up), [`net_link_forget`](#net_link_forget), [`net_checksum`](#net_checksum)
- **Variables:** [`net_config`](#net_config)

## Structs

<a id="net_config_t"></a>

### `net_config_t`

`struct` | [headers/net/net_config.h:10](../../headers/net/net_config.h#L10)

```c
typedef struct
```

---

## Functions

<a id="net_config_update"></a>

### `net_config_update`

`function` | [headers/net/net_config.h:23](../../headers/net/net_config.h#L23)

```c
void net_config_update(int boot);
```

Docstring: Get or renew the address when it is time to. boot allows more attempts.

Process context, no locks held: it waits for the network and writes etc/resolv.conf.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boot` | `int` |  |  |

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main), [`__attribute__`](kernel.c.md#__attribute__), [`net_sys_connect`](net.net.c.md#net_sys_connect)

---

<a id="net_config_renew"></a>

### `net_config_renew`

`function` | [headers/net/net_config.h:25](../../headers/net/net_config.h#L25)

```c
int net_config_renew(void);
```

Docstring: Ask again now (`net dhcp`).

Returns 1 with a lease.

**Returns:** `int`

---

<a id="net_config_waiting"></a>

### `net_config_waiting`

`function` | [headers/net/net_config.h:27](../../headers/net/net_config.h#L27)

```c
int net_config_waiting(void);
```

Docstring: 1 while a DHCP reply is awaited; then give it here.

**Returns:** `int`

*Called by:* [`net_rx_handle_frame`](net.net.c.md#net_rx_handle_frame)

---

<a id="net_config_rx"></a>

### `net_config_rx`

`function` | [headers/net/net_config.h:28](../../headers/net/net_config.h#L28)

```c
void net_config_rx(const unsigned char *data, unsigned len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |

*Called by:* [`net_rx_handle_frame`](net.net.c.md#net_rx_handle_frame)

---

<a id="net_config_prefer_dns"></a>

### `net_config_prefer_dns`

`function` | [headers/net/net_config.h:30](../../headers/net/net_config.h#L30)

```c
void net_config_prefer_dns(const unsigned char ip[4]);
```

Docstring: Prefer this name server; all zero uses the network's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ip` | `unsigned char [4]` |  |  |

---

<a id="net_config_dns"></a>

### `net_config_dns`

`function` `const` | [headers/net/net_config.h:32](../../headers/net/net_config.h#L32)

```c
const unsigned char *net_config_dns(void);
```

Docstring: The name server in use.

**Returns:** `unsigned char *`

*Called by:* [`net_cmd_status`](net.net.c.md#net_cmd_status), [`net_rx_handle_frame`](net.net.c.md#net_rx_handle_frame)

---

<a id="connected"></a>

### `connected`

`function` | [headers/net/net_config.h:36](../../headers/net/net_config.h#L36)

```c
* cable is connected (yes when the card cannot tell);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tell` | `yes when the card cannot` |  |  |

**Returns:** `* cable is`

---

<a id="net_link_mac"></a>

### `net_link_mac`

`function` `const` | [headers/net/net_config.h:37](../../headers/net/net_config.h#L37)

```c
const unsigned char *net_link_mac(void);
```

Docstring: Provided by net.c: this machine's Ethernet address, 0 without a network card; send a frame; take received ones; whether a cable is connected (yes when the card cannot tell); forget known neighbours.

**Returns:** `unsigned char *`

*Called by:* [`net_config_rx`](net.net_config.c.md#net_config_rx), [`net_config_update`](net.net_config.c.md#net_config_update)

---

<a id="net_link_send"></a>

### `net_link_send`

`function` | [headers/net/net_config.h:38](../../headers/net/net_config.h#L38)

```c
int net_link_send(const unsigned char *frame, unsigned len);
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

`function` | [headers/net/net_config.h:39](../../headers/net/net_config.h#L39)

```c
void net_link_poll(void);
```

*Called by:* [`net_config_update`](net.net_config.c.md#net_config_update)

---

<a id="net_link_up"></a>

### `net_link_up`

`function` | [headers/net/net_config.h:40](../../headers/net/net_config.h#L40)

```c
int net_link_up(void);
```

**Returns:** `int`

*Called by:* [`net_config_update`](net.net_config.c.md#net_config_update)

---

<a id="net_link_forget"></a>

### `net_link_forget`

`function` | [headers/net/net_config.h:41](../../headers/net/net_config.h#L41)

```c
void net_link_forget(void);
```

---

<a id="net_checksum"></a>

### `net_checksum`

`function` | [headers/net/net_config.h:43](../../headers/net/net_config.h#L43)

```c
unsigned short net_checksum(const void *data, unsigned len);
```

Docstring: Internet checksum in host order.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `void *` |  |  |
| `len` | `unsigned` |  |  |

**Returns:** `unsigned short`

---

## Variables

<a id="net_config"></a>

### `net_config`

`variable` `extern` | [headers/net/net_config.h:18](../../headers/net/net_config.h#L18)

```c
extern net_config_t net_config;
```

---

# `progs/freedomui/freedomui_minios.c`

> Source: [progs/freedomui/freedomui_minios.c:1](../../progs/freedomui/freedomui_minios.c#L1) | language `c` | coverage 28.6% | [API index](../index.md)

freedomui_minios - Real FreeDom browser on MiniOS, DOOM/Q2G pattern.

## Contents

- **Structs:** [`FreedomUiConfig`](#freedomuiconfig)
- **Functions:** [`net_dns_resolve`](#net_dns_resolve), [`tls_handshake`](#tls_handshake), [`tls_send`](#tls_send), [`tls_recv`](#tls_recv), [`tls_close`](#tls_close), [`freedomui_host_entry`](#freedomui_host_entry), [`main`](#main)
- **Macros:** [`FUI_COLS`](#fui_cols), [`FUI_TEXT_ROWS`](#fui_text_rows), [`FUI_BODY_CAP`](#fui_body_cap), [`FUI_HDR_MAX`](#fui_hdr_max), [`FUI_NET_BUF`](#fui_net_buf), [`FUI_REQ_MAX`](#fui_req_max), [`FUI_HOST_MAX`](#fui_host_max), [`FUI_PATH_MAX`](#fui_path_max), [`FUI_URL_MAX`](#fui_url_max), [`FUI_HOPS_MAX`](#fui_hops_max), [`FUI_FONT_W`](#fui_font_w), [`FUI_TITLE_MAX`](#fui_title_max), [`FUI_NOTE_MAX`](#fui_note_max), [`FUI_IDLE_NS`](#fui_idle_ns), [`FUI_SYM_BACKSPACE`](#fui_sym_backspace), [`FUI_SYM_ENTER`](#fui_sym_enter), [`FUI_SYM_ESCAPE`](#fui_sym_escape), [`FUI_SYM_HOME`](#fui_sym_home), [`FUI_SYM_UP`](#fui_sym_up), [`FUI_SYM_DOWN`](#fui_sym_down), [`FUI_SYM_PAGE_UP`](#fui_sym_page_up), [`FUI_SYM_PAGE_DOWN`](#fui_sym_page_down), [`FUI_SYM_END`](#fui_sym_end), [`FUI_SYM_KP_ENTER`](#fui_sym_kp_enter), [`FUI_HOME_HTML`](#fui_home_html)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class FreedomUiConfig
    <<struct>> FreedomUiConfig
    class FreedomUiConfig_present_buf
    <<type_alias>> FreedomUiConfig_present_buf
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_freedomui_freedomui_minios_c__main(["main"])
    n_progs_bsdsec_h__pledge["bsdsec.pledge"]
    n_progs_freedomui_freedomui_minios_c__main -.-> n_progs_bsdsec_h__pledge
```

## Structs

<a id="freedomuiconfig"></a>

### `FreedomUiConfig`

`struct` | [progs/freedomui/freedomui_minios.c:91](../../progs/freedomui/freedomui_minios.c#L91)

```c
typedef struct FreedomUiConfig
```

Centralized configuration for the MiniOS backend.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`present_buf`](#freedomuiconfig-present_buf) | type_alias | Centralized configuration for the MiniOS backend. |

<a id="freedomuiconfig-present_buf"></a>

#### `FreedomUiConfig.present_buf`

`type_alias` | [progs/freedomui/freedomui_minios.c:91](../../progs/freedomui/freedomui_minios.c#L91)

```c
typedef struct FreedomUiConfig { long present_buf;
```

Centralized configuration for the MiniOS backend.

---

## Functions

<a id="net_dns_resolve"></a>

### `net_dns_resolve`

`function` | [progs/freedomui/freedomui_minios.c:48](../../progs/freedomui/freedomui_minios.c#L48)

```c
int net_dns_resolve(const char *host);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `host` | `char *` |  |  |

**Returns:** `int`

---

<a id="tls_handshake"></a>

### `tls_handshake`

`function` | [progs/freedomui/freedomui_minios.c:49](../../progs/freedomui/freedomui_minios.c#L49)

```c
int tls_handshake(int fd, char *host);
```

Blocking TLS 1.2 handshake over an open TCP socket (net fd index). host is the SNI + certificate hostname.

Returns 0 on success, -1 with a diagnostic on the console. The session lives on the kernel heap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tls_handshake`](#tls_handshake) (headers/tls.h:277).

---

<a id="tls_send"></a>

### `tls_send`

`function` | [progs/freedomui/freedomui_minios.c:50](../../progs/freedomui/freedomui_minios.c#L50)

```c
int tls_send(int fd, char *buf, int len);
```

Send len plaintext bytes as one TLS record.

All-or-error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `char *` |  |  |
| `len` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tls_send`](#tls_send) (headers/tls.h:280).

---

<a id="tls_recv"></a>

### `tls_recv`

`function` | [progs/freedomui/freedomui_minios.c:51](../../progs/freedomui/freedomui_minios.c#L51)

```c
int tls_recv(int fd, char *buf, int len);
```

Receive decrypted application bytes.

0 = clean EOF (close_notify or FIN at a record boundary); -1 = protocol error / truncation (diagnostic).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `char *` |  |  |
| `len` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tls_recv`](#tls_recv) (headers/tls.h:284).

---

<a id="tls_close"></a>

### `tls_close`

`function` | [progs/freedomui/freedomui_minios.c:52](../../progs/freedomui/freedomui_minios.c#L52)

```c
void tls_close(int fd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

---

<a id="freedomui_host_entry"></a>

### `freedomui_host_entry`

`function` | [progs/freedomui/freedomui_minios.c:1171](../../progs/freedomui/freedomui_minios.c#L1171)

```c
int freedomui_host_entry(FreedomUiConfig *c)
```

Host harness entry for pure backend logic plus engine linkage.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `FreedomUiConfig *` |  |  |

**Returns:** `int`

---

<a id="main"></a>

### `main`

`function` | [progs/freedomui/freedomui_minios.c:1176](../../progs/freedomui/freedomui_minios.c#L1176)

```c
int main(int argc, char **argv)
```

Guest entry point shared by the MiniFS binary.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`pledge`](progs.bsdsec.h.md#pledge)

---

## Macros

<a id="fui_cols"></a>

### `FUI_COLS`

`macro` | [progs/freedomui/freedomui_minios.c:55](../../progs/freedomui/freedomui_minios.c#L55)

```c
#define FUI_COLS
```

Named limits for the browser.

---

<a id="fui_text_rows"></a>

### `FUI_TEXT_ROWS`

`macro` | [progs/freedomui/freedomui_minios.c:56](../../progs/freedomui/freedomui_minios.c#L56)

```c
#define FUI_TEXT_ROWS
```

---

<a id="fui_body_cap"></a>

### `FUI_BODY_CAP`

`macro` | [progs/freedomui/freedomui_minios.c:57](../../progs/freedomui/freedomui_minios.c#L57)

```c
#define FUI_BODY_CAP
```

---

<a id="fui_hdr_max"></a>

### `FUI_HDR_MAX`

`macro` | [progs/freedomui/freedomui_minios.c:58](../../progs/freedomui/freedomui_minios.c#L58)

```c
#define FUI_HDR_MAX
```

---

<a id="fui_net_buf"></a>

### `FUI_NET_BUF`

`macro` | [progs/freedomui/freedomui_minios.c:59](../../progs/freedomui/freedomui_minios.c#L59)

```c
#define FUI_NET_BUF
```

---

<a id="fui_req_max"></a>

### `FUI_REQ_MAX`

`macro` | [progs/freedomui/freedomui_minios.c:60](../../progs/freedomui/freedomui_minios.c#L60)

```c
#define FUI_REQ_MAX
```

---

<a id="fui_host_max"></a>

### `FUI_HOST_MAX`

`macro` | [progs/freedomui/freedomui_minios.c:61](../../progs/freedomui/freedomui_minios.c#L61)

```c
#define FUI_HOST_MAX
```

---

<a id="fui_path_max"></a>

### `FUI_PATH_MAX`

`macro` | [progs/freedomui/freedomui_minios.c:62](../../progs/freedomui/freedomui_minios.c#L62)

```c
#define FUI_PATH_MAX
```

---

<a id="fui_url_max"></a>

### `FUI_URL_MAX`

`macro` | [progs/freedomui/freedomui_minios.c:63](../../progs/freedomui/freedomui_minios.c#L63)

```c
#define FUI_URL_MAX
```

---

<a id="fui_hops_max"></a>

### `FUI_HOPS_MAX`

`macro` | [progs/freedomui/freedomui_minios.c:64](../../progs/freedomui/freedomui_minios.c#L64)

```c
#define FUI_HOPS_MAX
```

---

<a id="fui_font_w"></a>

### `FUI_FONT_W`

`macro` | [progs/freedomui/freedomui_minios.c:65](../../progs/freedomui/freedomui_minios.c#L65)

```c
#define FUI_FONT_W
```

---

<a id="fui_title_max"></a>

### `FUI_TITLE_MAX`

`macro` | [progs/freedomui/freedomui_minios.c:67](../../progs/freedomui/freedomui_minios.c#L67)

```c
#define FUI_TITLE_MAX
```

---

<a id="fui_note_max"></a>

### `FUI_NOTE_MAX`

`macro` | [progs/freedomui/freedomui_minios.c:68](../../progs/freedomui/freedomui_minios.c#L68)

```c
#define FUI_NOTE_MAX
```

---

<a id="fui_idle_ns"></a>

### `FUI_IDLE_NS`

`macro` | [progs/freedomui/freedomui_minios.c:69](../../progs/freedomui/freedomui_minios.c#L69)

```c
#define FUI_IDLE_NS
```

---

<a id="fui_sym_backspace"></a>

### `FUI_SYM_BACKSPACE`

`macro` | [progs/freedomui/freedomui_minios.c:70](../../progs/freedomui/freedomui_minios.c#L70)

```c
#define FUI_SYM_BACKSPACE
```

---

<a id="fui_sym_enter"></a>

### `FUI_SYM_ENTER`

`macro` | [progs/freedomui/freedomui_minios.c:71](../../progs/freedomui/freedomui_minios.c#L71)

```c
#define FUI_SYM_ENTER
```

---

<a id="fui_sym_escape"></a>

### `FUI_SYM_ESCAPE`

`macro` | [progs/freedomui/freedomui_minios.c:72](../../progs/freedomui/freedomui_minios.c#L72)

```c
#define FUI_SYM_ESCAPE
```

---

<a id="fui_sym_home"></a>

### `FUI_SYM_HOME`

`macro` | [progs/freedomui/freedomui_minios.c:73](../../progs/freedomui/freedomui_minios.c#L73)

```c
#define FUI_SYM_HOME
```

---

<a id="fui_sym_up"></a>

### `FUI_SYM_UP`

`macro` | [progs/freedomui/freedomui_minios.c:74](../../progs/freedomui/freedomui_minios.c#L74)

```c
#define FUI_SYM_UP
```

---

<a id="fui_sym_down"></a>

### `FUI_SYM_DOWN`

`macro` | [progs/freedomui/freedomui_minios.c:75](../../progs/freedomui/freedomui_minios.c#L75)

```c
#define FUI_SYM_DOWN
```

---

<a id="fui_sym_page_up"></a>

### `FUI_SYM_PAGE_UP`

`macro` | [progs/freedomui/freedomui_minios.c:76](../../progs/freedomui/freedomui_minios.c#L76)

```c
#define FUI_SYM_PAGE_UP
```

---

<a id="fui_sym_page_down"></a>

### `FUI_SYM_PAGE_DOWN`

`macro` | [progs/freedomui/freedomui_minios.c:77](../../progs/freedomui/freedomui_minios.c#L77)

```c
#define FUI_SYM_PAGE_DOWN
```

---

<a id="fui_sym_end"></a>

### `FUI_SYM_END`

`macro` | [progs/freedomui/freedomui_minios.c:78](../../progs/freedomui/freedomui_minios.c#L78)

```c
#define FUI_SYM_END
```

---

<a id="fui_sym_kp_enter"></a>

### `FUI_SYM_KP_ENTER`

`macro` | [progs/freedomui/freedomui_minios.c:79](../../progs/freedomui/freedomui_minios.c#L79)

```c
#define FUI_SYM_KP_ENTER
```

---

<a id="fui_home_html"></a>

### `FUI_HOME_HTML`

`macro` | [progs/freedomui/freedomui_minios.c:82](../../progs/freedomui/freedomui_minios.c#L82)

```c
#define FUI_HOME_HTML
```

Page shown without an address.

---

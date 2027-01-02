# `arch/common/net_mmio.c`

> Source: [arch/common/net_mmio.c:1](../../arch/common/net_mmio.c#L1) | language `c` | coverage 41.7% | [API index](../index.md)

Docstring: virtio-net over memory-mapped registers: the vnet_* verbs of

## Contents

- **Functions:** [`vnet_init`](#vnet_init), [`vnet_present`](#vnet_present), [`vnet_send`](#vnet_send), [`vnet_poll`](#vnet_poll), [`vnet_get_mac`](#vnet_get_mac), [`vnet_iobase`](#vnet_iobase), [`vnet_counters`](#vnet_counters), [`vnet_link_up`](#vnet_link_up), [`net_time_ms`](#net_time_ms)
- **Macros:** [`NET_F_MAC`](#net_f_mac), [`NET_F_STATUS`](#net_f_status), [`NET_LINK_UP`](#net_link_up), [`NET_RX_BUFS`](#net_rx_bufs), [`NET_TX_BUFS`](#net_tx_bufs), [`NET_BUF_BYTES`](#net_buf_bytes), [`NET_FRAME_MIN`](#net_frame_min), [`NET_FRAME_MAX`](#net_frame_max), [`NET_TX_TMO_MS`](#net_tx_tmo_ms), [`NET_QUEUE_RX`](#net_queue_rx), [`NET_QUEUE_TX`](#net_queue_tx), [`VERSION_LEGACY`](#version_legacy), [`NET_HDR_LEGACY`](#net_hdr_legacy), [`NET_HDR_MODERN`](#net_hdr_modern)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_common_net_mmio_c__vnet_init(["vnet_init"])
    n_headers_drivers_virtio_mmio_h__vmmio_config32["virtio_mmio.vmmio_config32"]
    n_headers_drivers_virtio_mmio_h__vmmio_open["virtio_mmio.vmmio_open"]
    n_headers_drivers_virtio_mmio_h__vmmio_queue["virtio_mmio.vmmio_queue"]
    n_headers_drivers_virtio_mmio_h__vmmio_start["virtio_mmio.vmmio_start"]
    n_headers_drivers_virtio_mmio_h__vmmio_submit["virtio_mmio.vmmio_submit"]
    n_headers_fdt_h__fdt_find_compatible["fdt.fdt_find_compatible"]
    n_arch_common_net_mmio_c__vnet_send(["vnet_send"])
    n_headers_spinlock_h__spin_restore_irq["spinlock.spin_restore_irq"]
    n_headers_spinlock_h__spin_save_irq["spinlock.spin_save_irq"]
    n_arch_common_net_mmio_c__vnet_poll(["vnet_poll"])
    n_headers_drivers_virtio_mmio_h__vmmio_take["virtio_mmio.vmmio_take"]
    n_headers_net_h__net_rx_handle_frame["net.net_rx_handle_frame"]
    n_arch_common_net_mmio_c__vnet_link_up(["vnet_link_up"])
    n_arch_common_net_mmio_c__vnet_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_config32
    n_arch_common_net_mmio_c__vnet_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_open
    n_arch_common_net_mmio_c__vnet_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_queue
    n_arch_common_net_mmio_c__vnet_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_start
    n_arch_common_net_mmio_c__vnet_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_submit
    n_arch_common_net_mmio_c__vnet_init -.-> n_headers_fdt_h__fdt_find_compatible
    n_arch_common_net_mmio_c__vnet_send -.-> n_headers_drivers_virtio_mmio_h__vmmio_submit
    n_arch_common_net_mmio_c__vnet_send -.-> n_headers_spinlock_h__spin_restore_irq
    n_arch_common_net_mmio_c__vnet_send -.-> n_headers_spinlock_h__spin_save_irq
    n_arch_common_net_mmio_c__vnet_poll -.-> n_headers_drivers_virtio_mmio_h__vmmio_submit
    n_arch_common_net_mmio_c__vnet_poll -.-> n_headers_drivers_virtio_mmio_h__vmmio_take
    n_arch_common_net_mmio_c__vnet_poll -.-> n_headers_net_h__net_rx_handle_frame
    n_arch_common_net_mmio_c__vnet_link_up -.-> n_headers_drivers_virtio_mmio_h__vmmio_config32
```

## Functions

<a id="vnet_init"></a>

### `vnet_init`

`function` | [arch/common/net_mmio.c:34](../../arch/common/net_mmio.c#L34)

```c
int vnet_init(void)
```

Docstring: Probe PCI for a virtio-net device and bring both queues up.

Idempotent: a second call reuses the live queues. Returns 1 when the device is ready, 0 when absent or unusable (fail-closed, rtl8139 stays).

**Returns:** `int`

> **Inherited:** Documentation from [`vnet_init`](#vnet_init) (headers/drivers/virtio_net.h:16).

*Calls:* [`vmmio_config32`](headers.drivers.virtio_mmio.h.md#vmmio_config32), [`vmmio_open`](headers.drivers.virtio_mmio.h.md#vmmio_open), [`vmmio_queue`](headers.drivers.virtio_mmio.h.md#vmmio_queue), [`vmmio_start`](headers.drivers.virtio_mmio.h.md#vmmio_start), [`vmmio_submit`](headers.drivers.virtio_mmio.h.md#vmmio_submit), [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

---

<a id="vnet_present"></a>

### `vnet_present`

`function` | [arch/common/net_mmio.c:62](../../arch/common/net_mmio.c#L62)

```c
int vnet_present(void)
```

Docstring: True once vnet_init brought the queues up.

**Returns:** `int`

> **Inherited:** Documentation from [`vnet_present`](#vnet_present) (headers/drivers/virtio_net.h:19).

---

<a id="vnet_send"></a>

### `vnet_send`

`function` | [arch/common/net_mmio.c:72](../../arch/common/net_mmio.c#L72)

```c
int vnet_send(const unsigned char *frame, unsigned len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |

**Returns:** `int`

*Calls:* [`vmmio_submit`](headers.drivers.virtio_mmio.h.md#vmmio_submit), [`spin_restore_irq`](headers.spinlock.h.md#spin_restore_irq), [`spin_save_irq`](headers.spinlock.h.md#spin_save_irq)

---

<a id="vnet_poll"></a>

### `vnet_poll`

`function` | [arch/common/net_mmio.c:101](../../arch/common/net_mmio.c#L101)

```c
void vnet_poll(void)
```

Docstring: Drain completed RX buffers into net_rx_handle_frame, reposting every descriptor.

Bounded per call, never blocks.

> **Inherited:** Documentation from [`vnet_poll`](#vnet_poll) (headers/drivers/virtio_net.h:28).

*Calls:* [`vmmio_submit`](headers.drivers.virtio_mmio.h.md#vmmio_submit), [`vmmio_take`](headers.drivers.virtio_mmio.h.md#vmmio_take), [`net_rx_handle_frame`](headers.net.h.md#net_rx_handle_frame)

---

<a id="vnet_get_mac"></a>

### `vnet_get_mac`

`function` | [arch/common/net_mmio.c:113](../../arch/common/net_mmio.c#L113)

```c
void vnet_get_mac(unsigned char out[6])
```

Docstring: Copy the NIC MAC into out (NET_ETH_ALEN bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `unsigned char [6]` |  |  |

> **Inherited:** Documentation from [`vnet_get_mac`](#vnet_get_mac) (headers/drivers/virtio_net.h:31).

---

<a id="vnet_iobase"></a>

### `vnet_iobase`

`function` | [arch/common/net_mmio.c:117](../../arch/common/net_mmio.c#L117)

```c
unsigned short vnet_iobase(void)
```

Docstring: The NIC I/O base, or 0 when the device is absent.

**Returns:** `unsigned short`

> **Inherited:** Documentation from [`vnet_iobase`](#vnet_iobase) (headers/drivers/virtio_net.h:34).

---

<a id="vnet_counters"></a>

### `vnet_counters`

`function` | [arch/common/net_mmio.c:121](../../arch/common/net_mmio.c#L121)

```c
void vnet_counters(unsigned int *t, unsigned int *r)
```

Docstring: Frame-level TX/RX counters.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `unsigned int *` |  |  |
| `r` | `unsigned int *` |  |  |

> **Inherited:** Documentation from [`vnet_counters`](#vnet_counters) (headers/drivers/virtio_net.h:37).

---

<a id="vnet_link_up"></a>

### `vnet_link_up`

`function` | [arch/common/net_mmio.c:126](../../arch/common/net_mmio.c#L126)

```c
int vnet_link_up(void)
```

Docstring: Link-up status from the config space.

**Returns:** `int`

> **Inherited:** Documentation from [`vnet_link_up`](#vnet_link_up) (headers/drivers/virtio_net.h:40).

*Calls:* [`vmmio_config32`](headers.drivers.virtio_mmio.h.md#vmmio_config32)

---

<a id="net_time_ms"></a>

### `net_time_ms`

`function` | [arch/common/net_mmio.c:132](../../arch/common/net_mmio.c#L132)

```c
unsigned long net_time_ms(void)
```

Milliseconds since net_init (PIT-calibrated TSC).

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`net_time_ms`](#net_time_ms) (headers/net.h:184).

---

## Macros

<a id="net_f_mac"></a>

### `NET_F_MAC`

`macro` | [arch/common/net_mmio.c:11](../../arch/common/net_mmio.c#L11)

```c
#define NET_F_MAC
```

---

<a id="net_f_status"></a>

### `NET_F_STATUS`

`macro` | [arch/common/net_mmio.c:12](../../arch/common/net_mmio.c#L12)

```c
#define NET_F_STATUS
```

---

<a id="net_link_up"></a>

### `NET_LINK_UP`

`macro` | [arch/common/net_mmio.c:13](../../arch/common/net_mmio.c#L13)

```c
#define NET_LINK_UP
```

---

<a id="net_rx_bufs"></a>

### `NET_RX_BUFS`

`macro` | [arch/common/net_mmio.c:14](../../arch/common/net_mmio.c#L14)

```c
#define NET_RX_BUFS
```

---

<a id="net_tx_bufs"></a>

### `NET_TX_BUFS`

`macro` | [arch/common/net_mmio.c:15](../../arch/common/net_mmio.c#L15)

```c
#define NET_TX_BUFS
```

---

<a id="net_buf_bytes"></a>

### `NET_BUF_BYTES`

`macro` | [arch/common/net_mmio.c:16](../../arch/common/net_mmio.c#L16)

```c
#define NET_BUF_BYTES
```

---

<a id="net_frame_min"></a>

### `NET_FRAME_MIN`

`macro` | [arch/common/net_mmio.c:17](../../arch/common/net_mmio.c#L17)

```c
#define NET_FRAME_MIN
```

---

<a id="net_frame_max"></a>

### `NET_FRAME_MAX`

`macro` | [arch/common/net_mmio.c:18](../../arch/common/net_mmio.c#L18)

```c
#define NET_FRAME_MAX
```

---

<a id="net_tx_tmo_ms"></a>

### `NET_TX_TMO_MS`

`macro` | [arch/common/net_mmio.c:19](../../arch/common/net_mmio.c#L19)

```c
#define NET_TX_TMO_MS
```

---

<a id="net_queue_rx"></a>

### `NET_QUEUE_RX`

`macro` | [arch/common/net_mmio.c:20](../../arch/common/net_mmio.c#L20)

```c
#define NET_QUEUE_RX
```

---

<a id="net_queue_tx"></a>

### `NET_QUEUE_TX`

`macro` | [arch/common/net_mmio.c:21](../../arch/common/net_mmio.c#L21)

```c
#define NET_QUEUE_TX
```

---

<a id="version_legacy"></a>

### `VERSION_LEGACY`

`macro` | [arch/common/net_mmio.c:22](../../arch/common/net_mmio.c#L22)

```c
#define VERSION_LEGACY
```

---

<a id="net_hdr_legacy"></a>

### `NET_HDR_LEGACY`

`macro` | [arch/common/net_mmio.c:24](../../arch/common/net_mmio.c#L24)

```c
#define NET_HDR_LEGACY
```

Docstring: Packet header: the buffer count field exists since version 1.

---

<a id="net_hdr_modern"></a>

### `NET_HDR_MODERN`

`macro` | [arch/common/net_mmio.c:25](../../arch/common/net_mmio.c#L25)

```c
#define NET_HDR_MODERN
```

---

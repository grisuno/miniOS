# `drivers/intel_nic.c`

> Source: [drivers/intel_nic.c:1](../../drivers/intel_nic.c#L1) | language `c` | coverage 12.9% | [API index](../index.md)

Docstring: intel_nic.c -- Intel Gigabit Ethernet, polled

## Contents

- **Structs:** [`card_t`](#card_t)
- **Functions:** [`intel_nic_init`](#intel_nic_init), [`intel_nic_send`](#intel_nic_send), [`intel_nic_poll`](#intel_nic_poll), [`intel_nic_get_mac`](#intel_nic_get_mac), [`intel_nic_counters`](#intel_nic_counters), [`intel_nic_link_up`](#intel_nic_link_up), [`intel_nic_describe`](#intel_nic_describe)
- **Macros:** [`VENDOR_INTEL`](#vendor_intel), [`CLASS_NETWORK`](#class_network), [`SUBCLASS_ETHERNET`](#subclass_ethernet), [`CARDS_MAX`](#cards_max), [`REG_CTRL`](#reg_ctrl), [`REG_STATUS`](#reg_status), [`REG_LINE`](#reg_line), [`REG_IMC`](#reg_imc), [`REG_RCTL`](#reg_rctl), [`REG_TCTL`](#reg_tctl), [`REG_TIPG`](#reg_tipg), [`REG_MULTICAST`](#reg_multicast), [`REG_MULTICAST_WORDS`](#reg_multicast_words), [`REG_ADDRESS_LOW`](#reg_address_low), [`REG_ADDRESS_HIGH`](#reg_address_high), [`RXQ_FIRST`](#rxq_first), [`TXQ_FIRST`](#txq_first), [`RXQ_MOVED`](#rxq_moved), [`TXQ_MOVED`](#txq_moved), [`Q_BASE_LOW`](#q_base_low), [`Q_BASE_HIGH`](#q_base_high), [`Q_LENGTH`](#q_length), [`Q_FORMAT`](#q_format), [`Q_HEAD`](#q_head), [`Q_TAIL`](#q_tail), [`Q_CONTROL`](#q_control), [`CTRL_AUTO_SPEED`](#ctrl_auto_speed), [`CTRL_LINK_UP`](#ctrl_link_up), [`CTRL_RESET`](#ctrl_reset), [`STATUS_LINK_UP`](#status_link_up), [`LINE_NEGOTIATE`](#line_negotiate), [`LINE_READY`](#line_ready), [`ADDRESS_VALID`](#address_valid), [`RCTL_ENABLE`](#rctl_enable), [`RCTL_BROADCAST`](#rctl_broadcast), [`RCTL_STRIP_CRC`](#rctl_strip_crc), [`TCTL_ENABLE`](#tctl_enable), [`TCTL_PAD`](#tctl_pad), [`TCTL_COLLISIONS`](#tctl_collisions), [`TIPG_COPPER`](#tipg_copper), [`Q_CONTROL_ENABLE`](#q_control_enable), [`TXQ_CONTROL_EXPRESS`](#txq_control_express), [`FORMAT_ONE_BUFFER`](#format_one_buffer), [`FORMAT_2K`](#format_2k), [`DESC_LEN`](#desc_len), [`TX_COUNT`](#tx_count), [`RX_COUNT`](#rx_count), [`BUF_LEN`](#buf_len), [`RING_ALIGN`](#ring_align), [`FRAME_MIN`](#frame_min), [`FRAME_MAX`](#frame_max), [`TX_EOP_FCS_REPORT`](#tx_eop_fcs_report), [`TX_MOVED_DATA`](#tx_moved_data), [`TX_MOVED_TOTAL`](#tx_moved_total), [`DESC_DONE`](#desc_done), [`DESC_END`](#desc_end), [`ALL_ONES`](#all_ones), [`RESET_WAIT_MS`](#reset_wait_ms), [`RESET_SETTLE_MS`](#reset_settle_ms), [`SEND_WAIT_MS`](#send_wait_ms), [`SPINS_PER_YIELD`](#spins_per_yield)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_drivers_intel_nic_c__intel_nic_describe(["intel_nic_describe"])
    n_drivers_intel_nic_c__intel_nic_link_up(["intel_nic_link_up"])
    n_drivers_intel_nic_c__intel_nic_init(["intel_nic_init"])
    n_headers_drivers_pci_h__pci_cfg_read["pci.pci_cfg_read"]
    n_drivers_intel_nic_c__intel_nic_send(["intel_nic_send"])
    n_headers_net_h__net_time_ms["net.net_time_ms"]
    n_headers_sched_h__yield["sched.yield"]
    n_drivers_intel_nic_c__intel_nic_poll(["intel_nic_poll"])
    n_headers_net_h__net_rx_handle_frame["net.net_rx_handle_frame"]
    n_drivers_intel_nic_c__intel_nic_describe --> n_drivers_intel_nic_c__intel_nic_link_up
    n_drivers_intel_nic_c__intel_nic_init -.-> n_headers_drivers_pci_h__pci_cfg_read
    n_drivers_intel_nic_c__intel_nic_send -.-> n_headers_net_h__net_time_ms
    n_drivers_intel_nic_c__intel_nic_send -.-> n_headers_sched_h__yield
    n_drivers_intel_nic_c__intel_nic_poll -.-> n_headers_net_h__net_rx_handle_frame
```

## Structs

<a id="card_t"></a>

### `card_t`

`struct` | [drivers/intel_nic.c:91](../../drivers/intel_nic.c#L91)

```c
typedef struct
```

---

## Functions

<a id="intel_nic_init"></a>

### `intel_nic_init`

`function` | [drivers/intel_nic.c:328](../../drivers/intel_nic.c#L328)

```c
int intel_nic_init(void)
```

Docstring: Find a supported card and bring one queue each way up.

Returns 1 when ready, 0 without one or when it did not answer; idempotent.

**Returns:** `int`

> **Inherited:** Documentation from [`intel_nic_init`](#intel_nic_init) (headers/drivers/intel_nic.h:11).

*Calls:* [`pci_cfg_read`](headers.drivers.pci.h.md#pci_cfg_read)

---

<a id="intel_nic_send"></a>

### `intel_nic_send`

`function` | [drivers/intel_nic.c:341](../../drivers/intel_nic.c#L341)

```c
int intel_nic_send(const unsigned char *frame, unsigned len)
```

Docstring: Send one frame, padded to the Ethernet minimum.

Returns 1, or 0 for no card, a frame too long, or a card that stopped sending.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`intel_nic_send`](#intel_nic_send) (headers/drivers/intel_nic.h:14).

*Calls:* [`net_time_ms`](headers.net.h.md#net_time_ms), [`yield`](headers.sched.h.md#yield)

---

<a id="intel_nic_poll"></a>

### `intel_nic_poll`

`function` | [drivers/intel_nic.c:362](../../drivers/intel_nic.c#L362)

```c
void intel_nic_poll(void)
```

Docstring: Answering a frame can poll again from inside.

Only the outermost call gives buffers back, once nobody reads them.

*Calls:* [`net_rx_handle_frame`](headers.net.h.md#net_rx_handle_frame)

---

<a id="intel_nic_get_mac"></a>

### `intel_nic_get_mac`

`function` | [drivers/intel_nic.c:384](../../drivers/intel_nic.c#L384)

```c
void intel_nic_get_mac(unsigned char out[6])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `unsigned char [6]` |  |  |

---

<a id="intel_nic_counters"></a>

### `intel_nic_counters`

`function` | [drivers/intel_nic.c:386](../../drivers/intel_nic.c#L386)

```c
void intel_nic_counters(unsigned int *tx, unsigned int *rx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tx` | `unsigned int *` |  |  |
| `rx` | `unsigned int *` |  |  |

---

<a id="intel_nic_link_up"></a>

### `intel_nic_link_up`

`function` | [drivers/intel_nic.c:391](../../drivers/intel_nic.c#L391)

```c
int intel_nic_link_up(void)
```

Docstring: 1 while a cable with something at the other end is connected.

**Returns:** `int`

> **Inherited:** Documentation from [`intel_nic_link_up`](#intel_nic_link_up) (headers/drivers/intel_nic.h:19).

*Called by:* [`intel_nic_describe`](#intel_nic_describe)

---

<a id="intel_nic_describe"></a>

### `intel_nic_describe`

`function` | [drivers/intel_nic.c:393](../../drivers/intel_nic.c#L393)

```c
void intel_nic_describe(void)
```

Docstring: Print the card's line of `net`.

> **Inherited:** Documentation from [`intel_nic_describe`](#intel_nic_describe) (headers/drivers/intel_nic.h:21).

*Calls:* [`intel_nic_link_up`](#intel_nic_link_up)

---

## Macros

<a id="vendor_intel"></a>

### `VENDOR_INTEL`

`macro` | [drivers/intel_nic.c:15](../../drivers/intel_nic.c#L15)

```c
#define VENDOR_INTEL
```

---

<a id="class_network"></a>

### `CLASS_NETWORK`

`macro` | [drivers/intel_nic.c:16](../../drivers/intel_nic.c#L16)

```c
#define CLASS_NETWORK
```

---

<a id="subclass_ethernet"></a>

### `SUBCLASS_ETHERNET`

`macro` | [drivers/intel_nic.c:17](../../drivers/intel_nic.c#L17)

```c
#define SUBCLASS_ETHERNET
```

---

<a id="cards_max"></a>

### `CARDS_MAX`

`macro` | [drivers/intel_nic.c:18](../../drivers/intel_nic.c#L18)

```c
#define CARDS_MAX
```

---

<a id="reg_ctrl"></a>

### `REG_CTRL`

`macro` | [drivers/intel_nic.c:20](../../drivers/intel_nic.c#L20)

```c
#define REG_CTRL
```

---

<a id="reg_status"></a>

### `REG_STATUS`

`macro` | [drivers/intel_nic.c:21](../../drivers/intel_nic.c#L21)

```c
#define REG_STATUS
```

---

<a id="reg_line"></a>

### `REG_LINE`

`macro` | [drivers/intel_nic.c:22](../../drivers/intel_nic.c#L22)

```c
#define REG_LINE
```

---

<a id="reg_imc"></a>

### `REG_IMC`

`macro` | [drivers/intel_nic.c:23](../../drivers/intel_nic.c#L23)

```c
#define REG_IMC
```

---

<a id="reg_rctl"></a>

### `REG_RCTL`

`macro` | [drivers/intel_nic.c:24](../../drivers/intel_nic.c#L24)

```c
#define REG_RCTL
```

---

<a id="reg_tctl"></a>

### `REG_TCTL`

`macro` | [drivers/intel_nic.c:25](../../drivers/intel_nic.c#L25)

```c
#define REG_TCTL
```

---

<a id="reg_tipg"></a>

### `REG_TIPG`

`macro` | [drivers/intel_nic.c:26](../../drivers/intel_nic.c#L26)

```c
#define REG_TIPG
```

---

<a id="reg_multicast"></a>

### `REG_MULTICAST`

`macro` | [drivers/intel_nic.c:27](../../drivers/intel_nic.c#L27)

```c
#define REG_MULTICAST
```

---

<a id="reg_multicast_words"></a>

### `REG_MULTICAST_WORDS`

`macro` | [drivers/intel_nic.c:28](../../drivers/intel_nic.c#L28)

```c
#define REG_MULTICAST_WORDS
```

---

<a id="reg_address_low"></a>

### `REG_ADDRESS_LOW`

`macro` | [drivers/intel_nic.c:29](../../drivers/intel_nic.c#L29)

```c
#define REG_ADDRESS_LOW
```

---

<a id="reg_address_high"></a>

### `REG_ADDRESS_HIGH`

`macro` | [drivers/intel_nic.c:30](../../drivers/intel_nic.c#L30)

```c
#define REG_ADDRESS_HIGH
```

---

<a id="rxq_first"></a>

### `RXQ_FIRST`

`macro` | [drivers/intel_nic.c:33](../../drivers/intel_nic.c#L33)

```c
#define RXQ_FIRST
```

Docstring: Receive and transmit queue blocks, and registers inside one.

---

<a id="txq_first"></a>

### `TXQ_FIRST`

`macro` | [drivers/intel_nic.c:34](../../drivers/intel_nic.c#L34)

```c
#define TXQ_FIRST
```

---

<a id="rxq_moved"></a>

### `RXQ_MOVED`

`macro` | [drivers/intel_nic.c:35](../../drivers/intel_nic.c#L35)

```c
#define RXQ_MOVED
```

---

<a id="txq_moved"></a>

### `TXQ_MOVED`

`macro` | [drivers/intel_nic.c:36](../../drivers/intel_nic.c#L36)

```c
#define TXQ_MOVED
```

---

<a id="q_base_low"></a>

### `Q_BASE_LOW`

`macro` | [drivers/intel_nic.c:37](../../drivers/intel_nic.c#L37)

```c
#define Q_BASE_LOW
```

---

<a id="q_base_high"></a>

### `Q_BASE_HIGH`

`macro` | [drivers/intel_nic.c:38](../../drivers/intel_nic.c#L38)

```c
#define Q_BASE_HIGH
```

---

<a id="q_length"></a>

### `Q_LENGTH`

`macro` | [drivers/intel_nic.c:39](../../drivers/intel_nic.c#L39)

```c
#define Q_LENGTH
```

---

<a id="q_format"></a>

### `Q_FORMAT`

`macro` | [drivers/intel_nic.c:40](../../drivers/intel_nic.c#L40)

```c
#define Q_FORMAT
```

---

<a id="q_head"></a>

### `Q_HEAD`

`macro` | [drivers/intel_nic.c:41](../../drivers/intel_nic.c#L41)

```c
#define Q_HEAD
```

---

<a id="q_tail"></a>

### `Q_TAIL`

`macro` | [drivers/intel_nic.c:42](../../drivers/intel_nic.c#L42)

```c
#define Q_TAIL
```

---

<a id="q_control"></a>

### `Q_CONTROL`

`macro` | [drivers/intel_nic.c:43](../../drivers/intel_nic.c#L43)

```c
#define Q_CONTROL
```

---

<a id="ctrl_auto_speed"></a>

### `CTRL_AUTO_SPEED`

`macro` | [drivers/intel_nic.c:45](../../drivers/intel_nic.c#L45)

```c
#define CTRL_AUTO_SPEED
```

---

<a id="ctrl_link_up"></a>

### `CTRL_LINK_UP`

`macro` | [drivers/intel_nic.c:46](../../drivers/intel_nic.c#L46)

```c
#define CTRL_LINK_UP
```

---

<a id="ctrl_reset"></a>

### `CTRL_RESET`

`macro` | [drivers/intel_nic.c:47](../../drivers/intel_nic.c#L47)

```c
#define CTRL_RESET
```

---

<a id="status_link_up"></a>

### `STATUS_LINK_UP`

`macro` | [drivers/intel_nic.c:48](../../drivers/intel_nic.c#L48)

```c
#define STATUS_LINK_UP
```

---

<a id="line_negotiate"></a>

### `LINE_NEGOTIATE`

`macro` | [drivers/intel_nic.c:51](../../drivers/intel_nic.c#L51)

```c
#define LINE_NEGOTIATE
```

Docstring: One write to the line chip: its control register, asking it to power up and agree a speed again.

---

<a id="line_ready"></a>

### `LINE_READY`

`macro` | [drivers/intel_nic.c:52](../../drivers/intel_nic.c#L52)

```c
#define LINE_READY
```

---

<a id="address_valid"></a>

### `ADDRESS_VALID`

`macro` | [drivers/intel_nic.c:53](../../drivers/intel_nic.c#L53)

```c
#define ADDRESS_VALID
```

---

<a id="rctl_enable"></a>

### `RCTL_ENABLE`

`macro` | [drivers/intel_nic.c:54](../../drivers/intel_nic.c#L54)

```c
#define RCTL_ENABLE
```

---

<a id="rctl_broadcast"></a>

### `RCTL_BROADCAST`

`macro` | [drivers/intel_nic.c:55](../../drivers/intel_nic.c#L55)

```c
#define RCTL_BROADCAST
```

---

<a id="rctl_strip_crc"></a>

### `RCTL_STRIP_CRC`

`macro` | [drivers/intel_nic.c:56](../../drivers/intel_nic.c#L56)

```c
#define RCTL_STRIP_CRC
```

---

<a id="tctl_enable"></a>

### `TCTL_ENABLE`

`macro` | [drivers/intel_nic.c:57](../../drivers/intel_nic.c#L57)

```c
#define TCTL_ENABLE
```

---

<a id="tctl_pad"></a>

### `TCTL_PAD`

`macro` | [drivers/intel_nic.c:58](../../drivers/intel_nic.c#L58)

```c
#define TCTL_PAD
```

---

<a id="tctl_collisions"></a>

### `TCTL_COLLISIONS`

`macro` | [drivers/intel_nic.c:59](../../drivers/intel_nic.c#L59)

```c
#define TCTL_COLLISIONS
```

---

<a id="tipg_copper"></a>

### `TIPG_COPPER`

`macro` | [drivers/intel_nic.c:60](../../drivers/intel_nic.c#L60)

```c
#define TIPG_COPPER
```

---

<a id="q_control_enable"></a>

### `Q_CONTROL_ENABLE`

`macro` | [drivers/intel_nic.c:61](../../drivers/intel_nic.c#L61)

```c
#define Q_CONTROL_ENABLE
```

---

<a id="txq_control_express"></a>

### `TXQ_CONTROL_EXPRESS`

`macro` | [drivers/intel_nic.c:62](../../drivers/intel_nic.c#L62)

```c
#define TXQ_CONTROL_EXPRESS
```

---

<a id="format_one_buffer"></a>

### `FORMAT_ONE_BUFFER`

`macro` | [drivers/intel_nic.c:63](../../drivers/intel_nic.c#L63)

```c
#define FORMAT_ONE_BUFFER
```

---

<a id="format_2k"></a>

### `FORMAT_2K`

`macro` | [drivers/intel_nic.c:64](../../drivers/intel_nic.c#L64)

```c
#define FORMAT_2K
```

---

<a id="desc_len"></a>

### `DESC_LEN`

`macro` | [drivers/intel_nic.c:66](../../drivers/intel_nic.c#L66)

```c
#define DESC_LEN
```

---

<a id="tx_count"></a>

### `TX_COUNT`

`macro` | [drivers/intel_nic.c:67](../../drivers/intel_nic.c#L67)

```c
#define TX_COUNT
```

---

<a id="rx_count"></a>

### `RX_COUNT`

`macro` | [drivers/intel_nic.c:68](../../drivers/intel_nic.c#L68)

```c
#define RX_COUNT
```

---

<a id="buf_len"></a>

### `BUF_LEN`

`macro` | [drivers/intel_nic.c:69](../../drivers/intel_nic.c#L69)

```c
#define BUF_LEN
```

---

<a id="ring_align"></a>

### `RING_ALIGN`

`macro` | [drivers/intel_nic.c:70](../../drivers/intel_nic.c#L70)

```c
#define RING_ALIGN
```

---

<a id="frame_min"></a>

### `FRAME_MIN`

`macro` | [drivers/intel_nic.c:71](../../drivers/intel_nic.c#L71)

```c
#define FRAME_MIN
```

---

<a id="frame_max"></a>

### `FRAME_MAX`

`macro` | [drivers/intel_nic.c:72](../../drivers/intel_nic.c#L72)

```c
#define FRAME_MAX
```

---

<a id="tx_eop_fcs_report"></a>

### `TX_EOP_FCS_REPORT`

`macro` | [drivers/intel_nic.c:75](../../drivers/intel_nic.c#L75)

```c
#define TX_EOP_FCS_REPORT
```

Docstring: Descriptor bits: end of packet, append CRC, report, done.

---

<a id="tx_moved_data"></a>

### `TX_MOVED_DATA`

`macro` | [drivers/intel_nic.c:76](../../drivers/intel_nic.c#L76)

```c
#define TX_MOVED_DATA
```

---

<a id="tx_moved_total"></a>

### `TX_MOVED_TOTAL`

`macro` | [drivers/intel_nic.c:77](../../drivers/intel_nic.c#L77)

```c
#define TX_MOVED_TOTAL
```

---

<a id="desc_done"></a>

### `DESC_DONE`

`macro` | [drivers/intel_nic.c:78](../../drivers/intel_nic.c#L78)

```c
#define DESC_DONE
```

---

<a id="desc_end"></a>

### `DESC_END`

`macro` | [drivers/intel_nic.c:79](../../drivers/intel_nic.c#L79)

```c
#define DESC_END
```

---

<a id="all_ones"></a>

### `ALL_ONES`

`macro` | [drivers/intel_nic.c:81](../../drivers/intel_nic.c#L81)

```c
#define ALL_ONES
```

---

<a id="reset_wait_ms"></a>

### `RESET_WAIT_MS`

`macro` | [drivers/intel_nic.c:82](../../drivers/intel_nic.c#L82)

```c
#define RESET_WAIT_MS
```

---

<a id="reset_settle_ms"></a>

### `RESET_SETTLE_MS`

`macro` | [drivers/intel_nic.c:83](../../drivers/intel_nic.c#L83)

```c
#define RESET_SETTLE_MS
```

---

<a id="send_wait_ms"></a>

### `SEND_WAIT_MS`

`macro` | [drivers/intel_nic.c:84](../../drivers/intel_nic.c#L84)

```c
#define SEND_WAIT_MS
```

---

<a id="spins_per_yield"></a>

### `SPINS_PER_YIELD`

`macro` | [drivers/intel_nic.c:85](../../drivers/intel_nic.c#L85)

```c
#define SPINS_PER_YIELD
```

---

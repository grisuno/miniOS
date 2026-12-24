# `headers/drivers/intel_nic.h`

> Source: [headers/drivers/intel_nic.h:1](../../headers/drivers/intel_nic.h#L1) | language `h` | coverage 62.5% | [API index](../index.md)

Docstring: drivers/intel_nic.h -- Intel Gigabit Ethernet boundary

## Contents

- **Functions:** [`intel_nic_init`](#intel_nic_init), [`intel_nic_send`](#intel_nic_send), [`intel_nic_poll`](#intel_nic_poll), [`intel_nic_get_mac`](#intel_nic_get_mac), [`intel_nic_counters`](#intel_nic_counters), [`intel_nic_link_up`](#intel_nic_link_up), [`intel_nic_describe`](#intel_nic_describe)

## Functions

<a id="intel_nic_init"></a>

### `intel_nic_init`

`function` | [headers/drivers/intel_nic.h:11](../../headers/drivers/intel_nic.h#L11)

```c
int intel_nic_init(void);
```

Docstring: Find a supported card and bring one queue each way up.

Returns 1 when ready, 0 without one or when it did not answer; idempotent.

**Returns:** `int`

---

<a id="intel_nic_send"></a>

### `intel_nic_send`

`function` | [headers/drivers/intel_nic.h:14](../../headers/drivers/intel_nic.h#L14)

```c
int intel_nic_send(const unsigned char *frame, unsigned len);
```

Docstring: Send one frame, padded to the Ethernet minimum.

Returns 1, or 0 for no card, a frame too long, or a card that stopped sending.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |

**Returns:** `int`

---

<a id="intel_nic_poll"></a>

### `intel_nic_poll`

`function` | [headers/drivers/intel_nic.h:15](../../headers/drivers/intel_nic.h#L15)

```c
void intel_nic_poll(void);
```

---

<a id="intel_nic_get_mac"></a>

### `intel_nic_get_mac`

`function` | [headers/drivers/intel_nic.h:16](../../headers/drivers/intel_nic.h#L16)

```c
void intel_nic_get_mac(unsigned char out[6]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `unsigned char [6]` |  |  |

---

<a id="intel_nic_counters"></a>

### `intel_nic_counters`

`function` | [headers/drivers/intel_nic.h:17](../../headers/drivers/intel_nic.h#L17)

```c
void intel_nic_counters(unsigned int *tx_frames, unsigned int *rx_frames);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tx_frames` | `unsigned int *` |  |  |
| `rx_frames` | `unsigned int *` |  |  |

---

<a id="intel_nic_link_up"></a>

### `intel_nic_link_up`

`function` | [headers/drivers/intel_nic.h:19](../../headers/drivers/intel_nic.h#L19)

```c
int intel_nic_link_up(void);
```

Docstring: 1 while a cable with something at the other end is connected.

**Returns:** `int`

---

<a id="intel_nic_describe"></a>

### `intel_nic_describe`

`function` | [headers/drivers/intel_nic.h:21](../../headers/drivers/intel_nic.h#L21)

```c
void intel_nic_describe(void);
```

Docstring: Print the card's line of `net`.

---

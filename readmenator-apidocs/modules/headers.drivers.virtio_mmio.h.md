# `headers/drivers/virtio_mmio.h`

> Source: [headers/drivers/virtio_mmio.h:1](../../headers/drivers/virtio_mmio.h#L1) | language `h` | coverage 41.2% | [API index](../index.md)

Docstring: Polled virtio over memory-mapped registers.

## Contents

- **Structs:** [`vmmio_desc_t`](#vmmio_desc_t), [`vmmio_used_t`](#vmmio_used_t), [`vmmio_t`](#vmmio_t)
- **Functions:** [`vmmio_open`](#vmmio_open), [`vmmio_queue`](#vmmio_queue), [`vmmio_start`](#vmmio_start), [`vmmio_submit`](#vmmio_submit), [`vmmio_take`](#vmmio_take), [`vmmio_config32`](#vmmio_config32)
- **Macros:** [`VIRTIO_ID_NET`](#virtio_id_net), [`VIRTIO_ID_BLOCK`](#virtio_id_block), [`VIRTIO_ID_ENTROPY`](#virtio_id_entropy), [`VIRTIO_ID_INPUT`](#virtio_id_input), [`VMMIO_QUEUE_MAX`](#vmmio_queue_max), [`VMMIO_DESC_NEXT`](#vmmio_desc_next), [`VMMIO_DESC_WRITE`](#vmmio_desc_write)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class vmmio_desc_t
    <<struct>> vmmio_desc_t
    class vmmio_used_t
    <<struct>> vmmio_used_t
    class vmmio_t
    <<struct>> vmmio_t
```

## Structs

<a id="vmmio_desc_t"></a>

### `vmmio_desc_t`

`struct` | [headers/drivers/virtio_mmio.h:19](../../headers/drivers/virtio_mmio.h#L19)

```c
typedef struct
```

---

<a id="vmmio_used_t"></a>

### `vmmio_used_t`

`struct` | [headers/drivers/virtio_mmio.h:26](../../headers/drivers/virtio_mmio.h#L26)

```c
typedef struct
```

---

<a id="vmmio_t"></a>

### `vmmio_t`

`struct` | [headers/drivers/virtio_mmio.h:31](../../headers/drivers/virtio_mmio.h#L31)

```c
typedef struct
```

---

## Functions

<a id="vmmio_open"></a>

### `vmmio_open`

`function` | [headers/drivers/virtio_mmio.h:47](../../headers/drivers/virtio_mmio.h#L47)

```c
int vmmio_open(vmmio_t *v, unsigned long base, unsigned device_id, unsigned want, unsigned num);
```

Docstring: Reset the device behind base and claim it when its type is device_id, accepting the offered subset of the low 32 feature bits in want.

Sets up queue 0 with up to num entries. 1 on success, 0 otherwise. The device runs only after vmmio_start.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |
| `base` | `unsigned long` |  |  |
| `device_id` | `unsigned` |  |  |
| `want` | `unsigned` |  |  |
| `num` | `unsigned` |  |  |

**Returns:** `int`

*Called by:* [`RNG_TRIES`](arch.common.devices.c.md#rng_tries), [`port_input_init`](arch.common.devices.c.md#port_input_init), [`vblk_init`](arch.common.devices.c.md#vblk_init), [`vnet_init`](arch.common.net_mmio.c.md#vnet_init)

---

<a id="vmmio_queue"></a>

### `vmmio_queue`

`function` | [headers/drivers/virtio_mmio.h:50](../../headers/drivers/virtio_mmio.h#L50)

```c
int vmmio_queue(vmmio_t *v, unsigned index, unsigned num);
```

Docstring: Give v (a copy of an opened device) queue index.

1 or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |
| `index` | `unsigned` |  |  |
| `num` | `unsigned` |  |  |

**Returns:** `int`

*Called by:* [`vnet_init`](arch.common.net_mmio.c.md#vnet_init)

---

<a id="vmmio_start"></a>

### `vmmio_start`

`function` | [headers/drivers/virtio_mmio.h:53](../../headers/drivers/virtio_mmio.h#L53)

```c
void vmmio_start(const vmmio_t *v);
```

Docstring: Let the device run, once every queue is in place.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |

*Called by:* [`RNG_TRIES`](arch.common.devices.c.md#rng_tries), [`port_input_init`](arch.common.devices.c.md#port_input_init), [`vblk_init`](arch.common.devices.c.md#vblk_init), [`vnet_init`](arch.common.net_mmio.c.md#vnet_init)

---

<a id="vmmio_submit"></a>

### `vmmio_submit`

`function` | [headers/drivers/virtio_mmio.h:56](../../headers/drivers/virtio_mmio.h#L56)

```c
void vmmio_submit(vmmio_t *v, unsigned short head);
```

Docstring: Publish the chain starting at descriptor head and notify.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |
| `head` | `unsigned short` |  |  |

*Called by:* [`RNG_TRIES`](arch.common.devices.c.md#rng_tries), [`port_input_init`](arch.common.devices.c.md#port_input_init), [`port_input_poll`](arch.common.devices.c.md#port_input_poll), [`vnet_init`](arch.common.net_mmio.c.md#vnet_init), [`vnet_poll`](arch.common.net_mmio.c.md#vnet_poll), [`vnet_send`](arch.common.net_mmio.c.md#vnet_send)

---

<a id="vmmio_take"></a>

### `vmmio_take`

`function` | [headers/drivers/virtio_mmio.h:59](../../headers/drivers/virtio_mmio.h#L59)

```c
int vmmio_take(vmmio_t *v, unsigned *head, unsigned *len);
```

Docstring: Take one completed chain.

1 and its head and length, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |
| `head` | `unsigned *` |  |  |
| `len` | `unsigned *` |  |  |

**Returns:** `int`

*Called by:* [`RNG_TRIES`](arch.common.devices.c.md#rng_tries), [`port_input_poll`](arch.common.devices.c.md#port_input_poll), [`vnet_poll`](arch.common.net_mmio.c.md#vnet_poll)

---

<a id="vmmio_config32"></a>

### `vmmio_config32`

`function` | [headers/drivers/virtio_mmio.h:62](../../headers/drivers/virtio_mmio.h#L62)

```c
unsigned vmmio_config32(const vmmio_t *v, unsigned off);
```

Docstring: Read a 32-bit word of the device configuration.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |
| `off` | `unsigned` |  |  |

**Returns:** `unsigned`

*Called by:* [`vblk_init`](arch.common.devices.c.md#vblk_init), [`vnet_init`](arch.common.net_mmio.c.md#vnet_init), [`vnet_link_up`](arch.common.net_mmio.c.md#vnet_link_up)

---

## Macros

<a id="virtio_id_net"></a>

### `VIRTIO_ID_NET`

`macro` | [headers/drivers/virtio_mmio.h:11](../../headers/drivers/virtio_mmio.h#L11)

```c
#define VIRTIO_ID_NET
```

---

<a id="virtio_id_block"></a>

### `VIRTIO_ID_BLOCK`

`macro` | [headers/drivers/virtio_mmio.h:12](../../headers/drivers/virtio_mmio.h#L12)

```c
#define VIRTIO_ID_BLOCK
```

---

<a id="virtio_id_entropy"></a>

### `VIRTIO_ID_ENTROPY`

`macro` | [headers/drivers/virtio_mmio.h:13](../../headers/drivers/virtio_mmio.h#L13)

```c
#define VIRTIO_ID_ENTROPY
```

---

<a id="virtio_id_input"></a>

### `VIRTIO_ID_INPUT`

`macro` | [headers/drivers/virtio_mmio.h:14](../../headers/drivers/virtio_mmio.h#L14)

```c
#define VIRTIO_ID_INPUT
```

---

<a id="vmmio_queue_max"></a>

### `VMMIO_QUEUE_MAX`

`macro` | [headers/drivers/virtio_mmio.h:15](../../headers/drivers/virtio_mmio.h#L15)

```c
#define VMMIO_QUEUE_MAX
```

---

<a id="vmmio_desc_next"></a>

### `VMMIO_DESC_NEXT`

`macro` | [headers/drivers/virtio_mmio.h:16](../../headers/drivers/virtio_mmio.h#L16)

```c
#define VMMIO_DESC_NEXT
```

---

<a id="vmmio_desc_write"></a>

### `VMMIO_DESC_WRITE`

`macro` | [headers/drivers/virtio_mmio.h:17](../../headers/drivers/virtio_mmio.h#L17)

```c
#define VMMIO_DESC_WRITE
```

---

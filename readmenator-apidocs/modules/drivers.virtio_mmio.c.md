# `drivers/virtio_mmio.c`

> Source: [drivers/virtio_mmio.c:1](../../drivers/virtio_mmio.c#L1) | language `c` | coverage 23.7% | [API index](../index.md)

Docstring: Polled virtio-mmio transport; see drivers/virtio_mmio.h.

## Contents

- **Functions:** [`vmmio_config32`](#vmmio_config32), [`vmmio_open`](#vmmio_open), [`vmmio_queue`](#vmmio_queue), [`vmmio_start`](#vmmio_start), [`vmmio_submit`](#vmmio_submit), [`vmmio_take`](#vmmio_take)
- **Macros:** [`VM_MAGIC`](#vm_magic), [`VM_VERSION`](#vm_version), [`VM_DEVICE_ID`](#vm_device_id), [`VM_DEV_FEATURES`](#vm_dev_features), [`VM_DEV_FEATURES_SEL`](#vm_dev_features_sel), [`VM_DRV_FEATURES`](#vm_drv_features), [`VM_DRV_FEATURES_SEL`](#vm_drv_features_sel), [`VM_GUEST_PAGE_SIZE`](#vm_guest_page_size), [`VM_QUEUE_SEL`](#vm_queue_sel), [`VM_QUEUE_NUM_MAX`](#vm_queue_num_max), [`VM_QUEUE_NUM`](#vm_queue_num), [`VM_QUEUE_ALIGN`](#vm_queue_align), [`VM_QUEUE_PFN`](#vm_queue_pfn), [`VM_QUEUE_READY`](#vm_queue_ready), [`VM_QUEUE_NOTIFY`](#vm_queue_notify), [`VM_STATUS`](#vm_status), [`VM_QUEUE_DESC`](#vm_queue_desc), [`VM_QUEUE_AVAIL`](#vm_queue_avail), [`VM_QUEUE_USED`](#vm_queue_used), [`VM_CONFIG`](#vm_config), [`VM_MAGIC_VALUE`](#vm_magic_value), [`VM_LEGACY`](#vm_legacy), [`VM_MODERN`](#vm_modern), [`ST_ACK`](#st_ack), [`ST_DRIVER`](#st_driver), [`ST_DRIVER_OK`](#st_driver_ok), [`ST_FEATURES_OK`](#st_features_ok), [`ST_FAILED`](#st_failed), [`VM_F_VERSION_1_HI`](#vm_f_version_1_hi), [`VM_PAGE`](#vm_page), [`VM_RING_PAGES`](#vm_ring_pages)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_drivers_virtio_mmio_c__vmmio_open(["vmmio_open"])
    n_drivers_virtio_mmio_c__vmmio_queue(["vmmio_queue"])
    n_drivers_virtio_mmio_c__VM_RING_PAGES(["VM_RING_PAGES"])
    n_headers_arch_mmio_h__hal_mmio_read32["mmio.hal_mmio_read32"]
    n_drivers_virtio_mmio_c__vmmio_open --> n_drivers_virtio_mmio_c__vmmio_queue
    n_drivers_virtio_mmio_c__VM_RING_PAGES -.-> n_headers_arch_mmio_h__hal_mmio_read32
```

## Functions

<a id="vmmio_config32"></a>

### `vmmio_config32`

`function` | [drivers/virtio_mmio.c:55](../../drivers/virtio_mmio.c#L55)

```c
unsigned vmmio_config32(const vmmio_t *v, unsigned off)
```

Docstring: Read a 32-bit word of the device configuration.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |
| `off` | `unsigned` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`vmmio_config32`](#vmmio_config32) (headers/drivers/virtio_mmio.h:62).

---

<a id="vmmio_open"></a>

### `vmmio_open`

`function` | [drivers/virtio_mmio.c:65](../../drivers/virtio_mmio.c#L65)

```c
int vmmio_open(vmmio_t *v, unsigned long base, unsigned device_id, unsigned want, unsigned num)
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

> **Inherited:** Documentation from [`vmmio_open`](#vmmio_open) (headers/drivers/virtio_mmio.h:47).

*Calls:* [`vmmio_queue`](#vmmio_queue)

---

<a id="vmmio_queue"></a>

### `vmmio_queue`

`function` | [drivers/virtio_mmio.c:90](../../drivers/virtio_mmio.c#L90)

```c
int vmmio_queue(vmmio_t *v, unsigned index, unsigned num)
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

> **Inherited:** Documentation from [`vmmio_queue`](#vmmio_queue) (headers/drivers/virtio_mmio.h:50).

*Called by:* [`vmmio_open`](#vmmio_open)

---

<a id="vmmio_start"></a>

### `vmmio_start`

`function` | [drivers/virtio_mmio.c:120](../../drivers/virtio_mmio.c#L120)

```c
void vmmio_start(const vmmio_t *v)
```

Docstring: Let the device run, once every queue is in place.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |

> **Inherited:** Documentation from [`vmmio_start`](#vmmio_start) (headers/drivers/virtio_mmio.h:53).

---

<a id="vmmio_submit"></a>

### `vmmio_submit`

`function` | [drivers/virtio_mmio.c:124](../../drivers/virtio_mmio.c#L124)

```c
void vmmio_submit(vmmio_t *v, unsigned short head)
```

Docstring: Publish the chain starting at descriptor head and notify.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `vmmio_t *` |  |  |
| `head` | `unsigned short` |  |  |

> **Inherited:** Documentation from [`vmmio_submit`](#vmmio_submit) (headers/drivers/virtio_mmio.h:56).

---

<a id="vmmio_take"></a>

### `vmmio_take`

`function` | [drivers/virtio_mmio.c:133](../../drivers/virtio_mmio.c#L133)

```c
int vmmio_take(vmmio_t *v, unsigned *head, unsigned *len)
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

> **Inherited:** Documentation from [`vmmio_take`](#vmmio_take) (headers/drivers/virtio_mmio.h:59).

---

## Macros

<a id="vm_magic"></a>

### `VM_MAGIC`

`macro` | [drivers/virtio_mmio.c:6](../../drivers/virtio_mmio.c#L6)

```c
#define VM_MAGIC
```

---

<a id="vm_version"></a>

### `VM_VERSION`

`macro` | [drivers/virtio_mmio.c:7](../../drivers/virtio_mmio.c#L7)

```c
#define VM_VERSION
```

---

<a id="vm_device_id"></a>

### `VM_DEVICE_ID`

`macro` | [drivers/virtio_mmio.c:8](../../drivers/virtio_mmio.c#L8)

```c
#define VM_DEVICE_ID
```

---

<a id="vm_dev_features"></a>

### `VM_DEV_FEATURES`

`macro` | [drivers/virtio_mmio.c:9](../../drivers/virtio_mmio.c#L9)

```c
#define VM_DEV_FEATURES
```

---

<a id="vm_dev_features_sel"></a>

### `VM_DEV_FEATURES_SEL`

`macro` | [drivers/virtio_mmio.c:10](../../drivers/virtio_mmio.c#L10)

```c
#define VM_DEV_FEATURES_SEL
```

---

<a id="vm_drv_features"></a>

### `VM_DRV_FEATURES`

`macro` | [drivers/virtio_mmio.c:11](../../drivers/virtio_mmio.c#L11)

```c
#define VM_DRV_FEATURES
```

---

<a id="vm_drv_features_sel"></a>

### `VM_DRV_FEATURES_SEL`

`macro` | [drivers/virtio_mmio.c:12](../../drivers/virtio_mmio.c#L12)

```c
#define VM_DRV_FEATURES_SEL
```

---

<a id="vm_guest_page_size"></a>

### `VM_GUEST_PAGE_SIZE`

`macro` | [drivers/virtio_mmio.c:13](../../drivers/virtio_mmio.c#L13)

```c
#define VM_GUEST_PAGE_SIZE
```

---

<a id="vm_queue_sel"></a>

### `VM_QUEUE_SEL`

`macro` | [drivers/virtio_mmio.c:14](../../drivers/virtio_mmio.c#L14)

```c
#define VM_QUEUE_SEL
```

---

<a id="vm_queue_num_max"></a>

### `VM_QUEUE_NUM_MAX`

`macro` | [drivers/virtio_mmio.c:15](../../drivers/virtio_mmio.c#L15)

```c
#define VM_QUEUE_NUM_MAX
```

---

<a id="vm_queue_num"></a>

### `VM_QUEUE_NUM`

`macro` | [drivers/virtio_mmio.c:16](../../drivers/virtio_mmio.c#L16)

```c
#define VM_QUEUE_NUM
```

---

<a id="vm_queue_align"></a>

### `VM_QUEUE_ALIGN`

`macro` | [drivers/virtio_mmio.c:17](../../drivers/virtio_mmio.c#L17)

```c
#define VM_QUEUE_ALIGN
```

---

<a id="vm_queue_pfn"></a>

### `VM_QUEUE_PFN`

`macro` | [drivers/virtio_mmio.c:18](../../drivers/virtio_mmio.c#L18)

```c
#define VM_QUEUE_PFN
```

---

<a id="vm_queue_ready"></a>

### `VM_QUEUE_READY`

`macro` | [drivers/virtio_mmio.c:19](../../drivers/virtio_mmio.c#L19)

```c
#define VM_QUEUE_READY
```

---

<a id="vm_queue_notify"></a>

### `VM_QUEUE_NOTIFY`

`macro` | [drivers/virtio_mmio.c:20](../../drivers/virtio_mmio.c#L20)

```c
#define VM_QUEUE_NOTIFY
```

---

<a id="vm_status"></a>

### `VM_STATUS`

`macro` | [drivers/virtio_mmio.c:21](../../drivers/virtio_mmio.c#L21)

```c
#define VM_STATUS
```

---

<a id="vm_queue_desc"></a>

### `VM_QUEUE_DESC`

`macro` | [drivers/virtio_mmio.c:22](../../drivers/virtio_mmio.c#L22)

```c
#define VM_QUEUE_DESC
```

---

<a id="vm_queue_avail"></a>

### `VM_QUEUE_AVAIL`

`macro` | [drivers/virtio_mmio.c:23](../../drivers/virtio_mmio.c#L23)

```c
#define VM_QUEUE_AVAIL
```

---

<a id="vm_queue_used"></a>

### `VM_QUEUE_USED`

`macro` | [drivers/virtio_mmio.c:24](../../drivers/virtio_mmio.c#L24)

```c
#define VM_QUEUE_USED
```

---

<a id="vm_config"></a>

### `VM_CONFIG`

`macro` | [drivers/virtio_mmio.c:25](../../drivers/virtio_mmio.c#L25)

```c
#define VM_CONFIG
```

---

<a id="vm_magic_value"></a>

### `VM_MAGIC_VALUE`

`macro` | [drivers/virtio_mmio.c:27](../../drivers/virtio_mmio.c#L27)

```c
#define VM_MAGIC_VALUE
```

---

<a id="vm_legacy"></a>

### `VM_LEGACY`

`macro` | [drivers/virtio_mmio.c:28](../../drivers/virtio_mmio.c#L28)

```c
#define VM_LEGACY
```

---

<a id="vm_modern"></a>

### `VM_MODERN`

`macro` | [drivers/virtio_mmio.c:29](../../drivers/virtio_mmio.c#L29)

```c
#define VM_MODERN
```

---

<a id="st_ack"></a>

### `ST_ACK`

`macro` | [drivers/virtio_mmio.c:30](../../drivers/virtio_mmio.c#L30)

```c
#define ST_ACK
```

---

<a id="st_driver"></a>

### `ST_DRIVER`

`macro` | [drivers/virtio_mmio.c:31](../../drivers/virtio_mmio.c#L31)

```c
#define ST_DRIVER
```

---

<a id="st_driver_ok"></a>

### `ST_DRIVER_OK`

`macro` | [drivers/virtio_mmio.c:32](../../drivers/virtio_mmio.c#L32)

```c
#define ST_DRIVER_OK
```

---

<a id="st_features_ok"></a>

### `ST_FEATURES_OK`

`macro` | [drivers/virtio_mmio.c:33](../../drivers/virtio_mmio.c#L33)

```c
#define ST_FEATURES_OK
```

---

<a id="st_failed"></a>

### `ST_FAILED`

`macro` | [drivers/virtio_mmio.c:34](../../drivers/virtio_mmio.c#L34)

```c
#define ST_FAILED
```

---

<a id="vm_f_version_1_hi"></a>

### `VM_F_VERSION_1_HI`

`macro` | [drivers/virtio_mmio.c:36](../../drivers/virtio_mmio.c#L36)

```c
#define VM_F_VERSION_1_HI
```

Docstring: VIRTIO_F_VERSION_1, bit 32: bit 0 of the high feature word.

---

<a id="vm_page"></a>

### `VM_PAGE`

`macro` | [drivers/virtio_mmio.c:37](../../drivers/virtio_mmio.c#L37)

```c
#define VM_PAGE
```

---

<a id="vm_ring_pages"></a>

### `VM_RING_PAGES`

`macro` | [drivers/virtio_mmio.c:40](../../drivers/virtio_mmio.c#L40)

```c
#define VM_RING_PAGES
```

Docstring: Descriptors and available ring on the first page, used ring on the second: the legacy layout for up to VMMIO_QUEUE_MAX entries.

*Calls:* [`hal_mmio_read32`](headers.arch.mmio.h.md#hal_mmio_read32)

---

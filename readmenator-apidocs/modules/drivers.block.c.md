# `drivers/block.c`

> Source: [drivers/block.c:1](../../drivers/block.c#L1) | language `c` | coverage 64.7% | [API index](../index.md)

Block device layer for MiniFS.

## Contents

- **Functions:** [`block_init`](#block_init), [`block_set_base`](#block_set_base), [`table`](#table), [`block_read`](#block_read), [`block_write`](#block_write), [`block_read_multi`](#block_read_multi), [`block_write_multi`](#block_write_multi), [`block_flush`](#block_flush), [`block_total`](#block_total), [`block_read_sectors`](#block_read_sectors), [`block_disk_sectors`](#block_disk_sectors)
- **Macros:** [`BLOCK_FS_LBA`](#block_fs_lba), [`BC_WAYS`](#bc_ways), [`BC_MASK`](#bc_mask), [`BC_LINE`](#bc_line), [`BLOCK_CMD_SECTORS`](#block_cmd_sectors)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_drivers_block_c__block_read(["block_read"])
    n_drivers_block_c__BC_LINE(["BC_LINE"])
    n_drivers_block_c__block_init(["block_init"])
    n_headers_drivers_ahci_h__ahci_init["ahci.ahci_init"]
    n_headers_drivers_ahci_h__ahci_note["ahci.ahci_note"]
    n_headers_drivers_ahci_h__ahci_port["ahci.ahci_port"]
    n_headers_drivers_ahci_h__ahci_register_device["ahci.ahci_register_device"]
    n_headers_drivers_ahci_h__ahci_sectors["ahci.ahci_sectors"]
    n_headers_drivers_ahci_h__ahci_version["ahci.ahci_version"]
    n_headers_drivers_nvme_h__nvme_init["nvme.nvme_init"]
    n_headers_drivers_nvme_h__nvme_note["nvme.nvme_note"]
    n_headers_drivers_nvme_h__nvme_register_device["nvme.nvme_register_device"]
    n_headers_drivers_nvme_h__nvme_sectors["nvme.nvme_sectors"]
    n_headers_drivers_nvme_h__nvme_version["nvme.nvme_version"]
    n_headers_drivers_usbblk_h__ubk_init["usbblk.ubk_init"]
    n_headers_drivers_usbblk_h__ubk_sectors["usbblk.ubk_sectors"]
    n_headers_drivers_virtio_blk_h__vblk_init["virtio_blk.vblk_init"]
    n_headers_drivers_virtio_blk_h__vblk_register_device["virtio_blk.vblk_register_device"]
    n_headers_drivers_virtio_blk_h__vblk_sectors["virtio_blk.vblk_sectors"]
    n_headers_ide_h__ide_init["ide.ide_init"]
    n_headers_ide_h__ide_total_sectors["ide.ide_total_sectors"]
    n_drivers_block_c__table(["table"])
    n_headers_driver_h__device_find["driver.device_find"]
    n_headers_drivers_nvme_h__nvme_read_sectors["nvme.nvme_read_sectors"]
    n_headers_ide_h__ide_read_sectors["ide.ide_read_sectors"]
    n_drivers_block_c__BLOCK_CMD_SECTORS(["BLOCK_CMD_SECTORS"])
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_drivers_block_c__block_read --> n_drivers_block_c__BC_LINE
    n_drivers_block_c__block_init -.-> n_headers_drivers_ahci_h__ahci_init
    n_drivers_block_c__block_init -.-> n_headers_drivers_ahci_h__ahci_note
    n_drivers_block_c__block_init -.-> n_headers_drivers_ahci_h__ahci_port
    n_drivers_block_c__block_init -.-> n_headers_drivers_ahci_h__ahci_register_device
    n_drivers_block_c__block_init -.-> n_headers_drivers_ahci_h__ahci_sectors
    n_drivers_block_c__block_init -.-> n_headers_drivers_ahci_h__ahci_version
    n_drivers_block_c__block_init -.-> n_headers_drivers_nvme_h__nvme_init
    n_drivers_block_c__block_init -.-> n_headers_drivers_nvme_h__nvme_note
    n_drivers_block_c__block_init -.-> n_headers_drivers_nvme_h__nvme_register_device
    n_drivers_block_c__block_init -.-> n_headers_drivers_nvme_h__nvme_sectors
    n_drivers_block_c__block_init -.-> n_headers_drivers_nvme_h__nvme_version
    n_drivers_block_c__block_init -.-> n_headers_drivers_usbblk_h__ubk_init
    n_drivers_block_c__block_init -.-> n_headers_drivers_usbblk_h__ubk_sectors
    n_drivers_block_c__block_init -.-> n_headers_drivers_virtio_blk_h__vblk_init
    n_drivers_block_c__block_init -.-> n_headers_drivers_virtio_blk_h__vblk_register_device
    n_drivers_block_c__block_init -.-> n_headers_drivers_virtio_blk_h__vblk_sectors
    n_drivers_block_c__block_init -.-> n_headers_ide_h__ide_init
    n_drivers_block_c__block_init -.-> n_headers_ide_h__ide_total_sectors
    n_drivers_block_c__table -.-> n_headers_driver_h__device_find
    n_drivers_block_c__table -.-> n_headers_drivers_nvme_h__nvme_read_sectors
    n_drivers_block_c__table -.-> n_headers_ide_h__ide_read_sectors
    n_drivers_block_c__BLOCK_CMD_SECTORS -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_drivers_block_c__BLOCK_CMD_SECTORS -.-> n_headers_spinlock_h__spin_unlock_irqrestore
```

## Functions

<a id="block_init"></a>

### `block_init`

`function` | [drivers/block.c:106](../../drivers/block.c#L106)

```c
void block_init(void)
```

Initialize the block layer.

Calls ide_init() internally.

> **Inherited:** Documentation from [`block_init`](#block_init) (headers/block.h:12).

*Calls:* [`ahci_init`](headers.drivers.ahci.h.md#ahci_init), [`ahci_note`](headers.drivers.ahci.h.md#ahci_note), [`ahci_port`](headers.drivers.ahci.h.md#ahci_port), [`ahci_register_device`](headers.drivers.ahci.h.md#ahci_register_device), [`ahci_sectors`](headers.drivers.ahci.h.md#ahci_sectors), [`ahci_version`](headers.drivers.ahci.h.md#ahci_version), [`nvme_init`](headers.drivers.nvme.h.md#nvme_init), [`nvme_note`](headers.drivers.nvme.h.md#nvme_note), [`nvme_register_device`](headers.drivers.nvme.h.md#nvme_register_device), [`nvme_sectors`](headers.drivers.nvme.h.md#nvme_sectors), [`nvme_version`](headers.drivers.nvme.h.md#nvme_version), [`ubk_init`](headers.drivers.usbblk.h.md#ubk_init) and 6 more

---

<a id="block_set_base"></a>

### `block_set_base`

`function` | [drivers/block.c:162](../../drivers/block.c#L162)

```c
void block_set_base(unsigned int lba_base)
```

Set the base LBA offset for all block I/O.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba_base` | `unsigned int` |  |  |

> **Inherited:** Documentation from [`block_set_base`](#block_set_base) (headers/block.h:15).

---

<a id="table"></a>

### `table`

`function` | [drivers/block.c:171](../../drivers/block.c#L171)

```c
* ops table (dev->ops->read/write), never straight at the hardware. The * virtio queue wins when block_init preferred it (same image as IDE, or * IDE absent on virtio-only hardware);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `write` | `dev->ops->read/` |  |  |

**Returns:** `* ops`

*Calls:* [`device_find`](headers.driver.h.md#device_find), [`nvme_read_sectors`](headers.drivers.nvme.h.md#nvme_read_sectors), [`ide_read_sectors`](headers.ide.h.md#ide_read_sectors)

---

<a id="block_read"></a>

### `block_read`

`function` | [drivers/block.c:272](../../drivers/block.c#L272)

```c
int block_read(unsigned int block_num, void *buf)
```

Read/write one 4096-byte block.

Returns 0 on success.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block_num` | `unsigned int` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`block_read`](#block_read) (headers/block.h:18).

*Calls:* [`BC_LINE`](#bc_line), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="block_write"></a>

### `block_write`

`function` | [drivers/block.c:312](../../drivers/block.c#L312)

```c
int block_write(unsigned int block_num, const void *buf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block_num` | `unsigned int` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

---

<a id="block_read_multi"></a>

### `block_read_multi`

`function` | [drivers/block.c:321](../../drivers/block.c#L321)

```c
int block_read_multi(unsigned int block_num, unsigned int count, void *buf)
```

Read/write multiple contiguous blocks.

Returns 0 on success.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block_num` | `unsigned int` |  |  |
| `count` | `unsigned int` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`block_read_multi`](#block_read_multi) (headers/block.h:23).

---

<a id="block_write_multi"></a>

### `block_write_multi`

`function` | [drivers/block.c:326](../../drivers/block.c#L326)

```c
int block_write_multi(unsigned int block_num, unsigned int count, const void *buf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block_num` | `unsigned int` |  |  |
| `count` | `unsigned int` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="block_flush"></a>

### `block_flush`

`function` | [drivers/block.c:341](../../drivers/block.c#L341)

```c
void block_flush(void)
```

Flush any cached writes (currently a no-op, IDE is synchronous).

> **Inherited:** Documentation from [`block_flush`](#block_flush) (headers/block.h:27).

---

<a id="block_total"></a>

### `block_total`

`function` | [drivers/block.c:343](../../drivers/block.c#L343)

```c
unsigned int block_total(void)
```

Total blocks available, 0 if no disk.

**Returns:** `unsigned int`

> **Inherited:** Documentation from [`block_total`](#block_total) (headers/block.h:30).

---

<a id="block_read_sectors"></a>

### `block_read_sectors`

`function` | [drivers/block.c:351](../../drivers/block.c#L351)

```c
int block_read_sectors(unsigned lba, unsigned count, void *buf)
```

Docstring: Absolute sector read on the active backend, with no cache and no base offset: partition tables and foreign filesystems address the whole disk, not the MiniFS window.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

---

<a id="block_disk_sectors"></a>

### `block_disk_sectors`

`function` | [drivers/block.c:371](../../drivers/block.c#L371)

```c
unsigned long block_disk_sectors(void)
```

Docstring: Size of the active backend in sectors, so scanners fence to the USB stick when it is the backend and not to the IDE disk.

**Returns:** `unsigned long`

---

## Macros

<a id="block_fs_lba"></a>

### `BLOCK_FS_LBA`

`macro` | [drivers/block.c:29](../../drivers/block.c#L29)

```c
#define BLOCK_FS_LBA
```

Docstring: Where the build puts the MiniFS partition of the image.

---

<a id="bc_ways"></a>

### `BC_WAYS`

`macro` | [drivers/block.c:66](../../drivers/block.c#L66)

```c
#define BC_WAYS
```

---

<a id="bc_mask"></a>

### `BC_MASK`

`macro` | [drivers/block.c:67](../../drivers/block.c#L67)

```c
#define BC_MASK
```

---

<a id="bc_line"></a>

### `BC_LINE`

`macro` | [drivers/block.c:75](../../drivers/block.c#L75)

```c
#define BC_LINE(idx)
```

*Called by:* [`block_read`](#block_read)

---

<a id="block_cmd_sectors"></a>

### `BLOCK_CMD_SECTORS`

`macro` | [drivers/block.c:236](../../drivers/block.c#L236)

```c
#define BLOCK_CMD_SECTORS
```

Docstring: Largest single command: 32 KB, inside the 8-bit sector count of the ATA register and short enough to keep the tick on time.

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

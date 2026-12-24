# `drivers/ide.c`

> Source: [drivers/ide.c:1](../../drivers/ide.c#L1) | language `c` | coverage 27.8% | [API index](../index.md)

IDE/ATA driver for MiniOS.

## Contents

- **Functions:** [`ide_init`](#ide_init), [`ide_present`](#ide_present), [`ide_total_sectors`](#ide_total_sectors), [`ide_register_device`](#ide_register_device), [`ide_read_sectors`](#ide_read_sectors), [`ide_write_sectors`](#ide_write_sectors), [`ide_read_sector`](#ide_read_sector), [`ide_write_sector`](#ide_write_sector)
- **Macros:** [`IDE_PCI_CLASS`](#ide_pci_class), [`IDE_PCI_SUBCLASS`](#ide_pci_subclass), [`IDE_PCI_PI_MASTER`](#ide_pci_pi_master), [`IDE_PCI_PI_NATIVE`](#ide_pci_pi_native), [`IDE_PCI_BAR4`](#ide_pci_bar4), [`IDE_BM_IO_MASK`](#ide_bm_io_mask), [`IDE_BM_REG_CMD`](#ide_bm_reg_cmd), [`IDE_BM_REG_STATUS`](#ide_bm_reg_status), [`IDE_BM_REG_PRDT`](#ide_bm_reg_prdt), [`IDE_BM_CMD_START`](#ide_bm_cmd_start), [`IDE_BM_CMD_TO_MEMORY`](#ide_bm_cmd_to_memory), [`IDE_BM_ST_ACTIVE`](#ide_bm_st_active), [`IDE_BM_ST_ERROR`](#ide_bm_st_error), [`IDE_BM_ST_INTR`](#ide_bm_st_intr), [`IDE_CMD_READ_DMA`](#ide_cmd_read_dma), [`IDE_CMD_WRITE_DMA`](#ide_cmd_write_dma), [`IDE_PRD_LAST`](#ide_prd_last), [`IDE_ID_CAPS`](#ide_id_caps), [`IDE_ID_CAPS_DMA`](#ide_id_caps_dma), [`IDE_ID_MWDMA`](#ide_id_mwdma), [`IDE_ID_UDMA`](#ide_id_udma), [`IDE_ID_MODE_SELECTED`](#ide_id_mode_selected), [`IDE_DMA_SECTORS`](#ide_dma_sectors), [`IDE_DMA_BYTES`](#ide_dma_bytes), [`IDE_PRDT_ALIGN`](#ide_prdt_align), [`IDE_DMA_POLLS`](#ide_dma_polls), [`IDE_STATUS_FLOATING`](#ide_status_floating)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_drivers_ide_c__ide_init(["ide_init"])
    n_drivers_ide_c__ide_register_device(["ide_register_device"])
    n_drivers_ide_c__ide_read_sector(["ide_read_sector"])
    n_drivers_ide_c__ide_read_sectors(["ide_read_sectors"])
    n_drivers_ide_c__ide_write_sector(["ide_write_sector"])
    n_drivers_ide_c__ide_write_sectors(["ide_write_sectors"])
    n_headers_driver_h__device_register["driver.device_register"]
    n_headers_arch_x86_port_io_h__insw["port_io.insw"]
    n_headers_arch_x86_port_io_h__outsw["port_io.outsw"]
    n_drivers_ide_c__ide_init --> n_drivers_ide_c__ide_register_device
    n_drivers_ide_c__ide_read_sector --> n_drivers_ide_c__ide_read_sectors
    n_drivers_ide_c__ide_write_sector --> n_drivers_ide_c__ide_write_sectors
    n_drivers_ide_c__ide_register_device -.-> n_headers_driver_h__device_register
    n_drivers_ide_c__ide_read_sectors -.-> n_headers_arch_x86_port_io_h__insw
    n_drivers_ide_c__ide_write_sectors -.-> n_headers_arch_x86_port_io_h__outsw
```

## Functions

<a id="ide_init"></a>

### `ide_init`

`function` | [drivers/ide.c:172](../../drivers/ide.c#L172)

```c
void ide_init(void)
```

Initialize the IDE driver: probe, IDENTIFY, report geometry.

> **Inherited:** Documentation from [`ide_init`](#ide_init) (headers/ide.h:49).

*Calls:* [`ide_register_device`](#ide_register_device)

---

<a id="ide_present"></a>

### `ide_present`

`function` | [drivers/ide.c:194](../../drivers/ide.c#L194)

```c
int ide_present(void)
```

Returns 1 if a disk was successfully detected.

**Returns:** `int`

> **Inherited:** Documentation from [`ide_present`](#ide_present) (headers/ide.h:64).

---

<a id="ide_total_sectors"></a>

### `ide_total_sectors`

`function` | [drivers/ide.c:195](../../drivers/ide.c#L195)

```c
unsigned int ide_total_sectors(void)
```

Returns total sectors on the disk, or 0 if not detected.

**Returns:** `unsigned int`

> **Inherited:** Documentation from [`ide_total_sectors`](#ide_total_sectors) (headers/ide.h:61).

---

<a id="ide_register_device"></a>

### `ide_register_device`

`function` | [drivers/ide.c:232](../../drivers/ide.c#L232)

```c
void ide_register_device(void)
```

Publish the Strategy ops table to the device registry (driver.h).

Called from ide_init; re-registration is a no-op (duplicate refused).

> **Inherited:** Documentation from [`ide_register_device`](#ide_register_device) (headers/ide.h:68).

*Calls:* [`device_register`](headers.driver.h.md#device_register)

*Called by:* [`ide_init`](#ide_init)

---

<a id="ide_read_sectors"></a>

### `ide_read_sectors`

`function` | [drivers/ide.c:286](../../drivers/ide.c#L286)

```c
int ide_read_sectors(unsigned int lba, unsigned int count, void *buf)
```

Read/write sectors using 28-bit LBA.

Returns 0 on success, -1 on error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned int` |  |  |
| `count` | `unsigned int` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ide_read_sectors`](#ide_read_sectors) (headers/ide.h:53).

*Calls:* [`insw`](headers.arch.x86.port_io.h.md#insw)

*Called by:* [`ide_read_sector`](#ide_read_sector)

---

<a id="ide_write_sectors"></a>

### `ide_write_sectors`

`function` | [drivers/ide.c:325](../../drivers/ide.c#L325)

```c
int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned int` |  |  |
| `count` | `unsigned int` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

*Calls:* [`outsw`](headers.arch.x86.port_io.h.md#outsw)

*Called by:* [`ide_write_sector`](#ide_write_sector)

---

<a id="ide_read_sector"></a>

### `ide_read_sector`

`function` | [drivers/ide.c:352](../../drivers/ide.c#L352)

```c
int ide_read_sector(unsigned int lba, void *buf)
```

Convenience: single sector read/write.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned int` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ide_read_sector`](#ide_read_sector) (headers/ide.h:57).

*Calls:* [`ide_read_sectors`](#ide_read_sectors)

---

<a id="ide_write_sector"></a>

### `ide_write_sector`

`function` | [drivers/ide.c:356](../../drivers/ide.c#L356)

```c
int ide_write_sector(unsigned int lba, const void *buf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned int` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

*Calls:* [`ide_write_sectors`](#ide_write_sectors)

---

## Macros

<a id="ide_pci_class"></a>

### `IDE_PCI_CLASS`

`macro` | [drivers/ide.c:15](../../drivers/ide.c#L15)

```c
#define IDE_PCI_CLASS
```

Bus-master IDE (docs/spec/performance.md, "Bus-master IDE DMA").

---

<a id="ide_pci_subclass"></a>

### `IDE_PCI_SUBCLASS`

`macro` | [drivers/ide.c:16](../../drivers/ide.c#L16)

```c
#define IDE_PCI_SUBCLASS
```

---

<a id="ide_pci_pi_master"></a>

### `IDE_PCI_PI_MASTER`

`macro` | [drivers/ide.c:17](../../drivers/ide.c#L17)

```c
#define IDE_PCI_PI_MASTER
```

---

<a id="ide_pci_pi_native"></a>

### `IDE_PCI_PI_NATIVE`

`macro` | [drivers/ide.c:18](../../drivers/ide.c#L18)

```c
#define IDE_PCI_PI_NATIVE
```

---

<a id="ide_pci_bar4"></a>

### `IDE_PCI_BAR4`

`macro` | [drivers/ide.c:19](../../drivers/ide.c#L19)

```c
#define IDE_PCI_BAR4
```

---

<a id="ide_bm_io_mask"></a>

### `IDE_BM_IO_MASK`

`macro` | [drivers/ide.c:20](../../drivers/ide.c#L20)

```c
#define IDE_BM_IO_MASK
```

---

<a id="ide_bm_reg_cmd"></a>

### `IDE_BM_REG_CMD`

`macro` | [drivers/ide.c:21](../../drivers/ide.c#L21)

```c
#define IDE_BM_REG_CMD
```

---

<a id="ide_bm_reg_status"></a>

### `IDE_BM_REG_STATUS`

`macro` | [drivers/ide.c:22](../../drivers/ide.c#L22)

```c
#define IDE_BM_REG_STATUS
```

---

<a id="ide_bm_reg_prdt"></a>

### `IDE_BM_REG_PRDT`

`macro` | [drivers/ide.c:23](../../drivers/ide.c#L23)

```c
#define IDE_BM_REG_PRDT
```

---

<a id="ide_bm_cmd_start"></a>

### `IDE_BM_CMD_START`

`macro` | [drivers/ide.c:24](../../drivers/ide.c#L24)

```c
#define IDE_BM_CMD_START
```

---

<a id="ide_bm_cmd_to_memory"></a>

### `IDE_BM_CMD_TO_MEMORY`

`macro` | [drivers/ide.c:25](../../drivers/ide.c#L25)

```c
#define IDE_BM_CMD_TO_MEMORY
```

---

<a id="ide_bm_st_active"></a>

### `IDE_BM_ST_ACTIVE`

`macro` | [drivers/ide.c:26](../../drivers/ide.c#L26)

```c
#define IDE_BM_ST_ACTIVE
```

---

<a id="ide_bm_st_error"></a>

### `IDE_BM_ST_ERROR`

`macro` | [drivers/ide.c:27](../../drivers/ide.c#L27)

```c
#define IDE_BM_ST_ERROR
```

---

<a id="ide_bm_st_intr"></a>

### `IDE_BM_ST_INTR`

`macro` | [drivers/ide.c:28](../../drivers/ide.c#L28)

```c
#define IDE_BM_ST_INTR
```

---

<a id="ide_cmd_read_dma"></a>

### `IDE_CMD_READ_DMA`

`macro` | [drivers/ide.c:29](../../drivers/ide.c#L29)

```c
#define IDE_CMD_READ_DMA
```

---

<a id="ide_cmd_write_dma"></a>

### `IDE_CMD_WRITE_DMA`

`macro` | [drivers/ide.c:30](../../drivers/ide.c#L30)

```c
#define IDE_CMD_WRITE_DMA
```

---

<a id="ide_prd_last"></a>

### `IDE_PRD_LAST`

`macro` | [drivers/ide.c:31](../../drivers/ide.c#L31)

```c
#define IDE_PRD_LAST
```

---

<a id="ide_id_caps"></a>

### `IDE_ID_CAPS`

`macro` | [drivers/ide.c:32](../../drivers/ide.c#L32)

```c
#define IDE_ID_CAPS
```

---

<a id="ide_id_caps_dma"></a>

### `IDE_ID_CAPS_DMA`

`macro` | [drivers/ide.c:33](../../drivers/ide.c#L33)

```c
#define IDE_ID_CAPS_DMA
```

---

<a id="ide_id_mwdma"></a>

### `IDE_ID_MWDMA`

`macro` | [drivers/ide.c:34](../../drivers/ide.c#L34)

```c
#define IDE_ID_MWDMA
```

---

<a id="ide_id_udma"></a>

### `IDE_ID_UDMA`

`macro` | [drivers/ide.c:35](../../drivers/ide.c#L35)

```c
#define IDE_ID_UDMA
```

---

<a id="ide_id_mode_selected"></a>

### `IDE_ID_MODE_SELECTED`

`macro` | [drivers/ide.c:36](../../drivers/ide.c#L36)

```c
#define IDE_ID_MODE_SELECTED
```

---

<a id="ide_dma_sectors"></a>

### `IDE_DMA_SECTORS`

`macro` | [drivers/ide.c:40](../../drivers/ide.c#L40)

```c
#define IDE_DMA_SECTORS
```

Docstring: Sectors one DMA command moves.

The staging buffer is aligned to its own size, so its single descriptor never crosses 64 KB.

---

<a id="ide_dma_bytes"></a>

### `IDE_DMA_BYTES`

`macro` | [drivers/ide.c:41](../../drivers/ide.c#L41)

```c
#define IDE_DMA_BYTES
```

---

<a id="ide_prdt_align"></a>

### `IDE_PRDT_ALIGN`

`macro` | [drivers/ide.c:42](../../drivers/ide.c#L42)

```c
#define IDE_PRDT_ALIGN
```

---

<a id="ide_dma_polls"></a>

### `IDE_DMA_POLLS`

`macro` | [drivers/ide.c:43](../../drivers/ide.c#L43)

```c
#define IDE_DMA_POLLS
```

---

<a id="ide_status_floating"></a>

### `IDE_STATUS_FLOATING`

`macro` | [drivers/ide.c:170](../../drivers/ide.c#L170)

```c
#define IDE_STATUS_FLOATING
```

Docstring: Status read back from a channel with no drive at all: the bus floats high.

Every current PC without legacy IDE answers this, and waiting for BSY to drop there costs the whole reset timeout.

---

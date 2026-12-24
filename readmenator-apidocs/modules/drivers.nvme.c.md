# `drivers/nvme.c`

> Source: [drivers/nvme.c:1](../../drivers/nvme.c#L1) | language `c` | coverage 14.6% | [API index](../index.md)

Docstring: Staging pages: one 32 KB command, the block layer's largest.

## Contents

- **Functions:** [`nvme_present`](#nvme_present), [`nvme_version`](#nvme_version), [`nvme_note`](#nvme_note), [`nvme_sectors`](#nvme_sectors), [`nvme_read_sectors`](#nvme_read_sectors), [`nvme_write_sectors`](#nvme_write_sectors), [`nvme_register_device`](#nvme_register_device), [`nvme_init`](#nvme_init)
- **Macros:** [`NVME_CLASS_BASE`](#nvme_class_base), [`NVME_CLASS_SUB`](#nvme_class_sub), [`NVME_CLASS_PI`](#nvme_class_pi), [`NVME_REG_VS`](#nvme_reg_vs), [`NVME_REG_CAP`](#nvme_reg_cap), [`NVME_REG_CC`](#nvme_reg_cc), [`NVME_REG_CSTS`](#nvme_reg_csts), [`NVME_REG_AQA`](#nvme_reg_aqa), [`NVME_REG_ASQ`](#nvme_reg_asq), [`NVME_REG_ACQ`](#nvme_reg_acq), [`NVME_DB_BASE`](#nvme_db_base), [`NVME_CC_EN`](#nvme_cc_en), [`NVME_CC_IOSQES`](#nvme_cc_iosqes), [`NVME_CC_IOCQES`](#nvme_cc_iocqes), [`NVME_CSTS_RDY`](#nvme_csts_rdy), [`NVME_QSIZE`](#nvme_qsize), [`NVME_SQE_LEN`](#nvme_sqe_len), [`NVME_CQE_LEN`](#nvme_cqe_len), [`NVME_PAGE`](#nvme_page), [`NVME_STAGE_PAGES`](#nvme_stage_pages), [`NVME_QPAGES`](#nvme_qpages), [`NVME_OPC_CREATE_IOSQ`](#nvme_opc_create_iosq), [`NVME_OPC_FLUSH`](#nvme_opc_flush), [`NVME_OPC_WRITE`](#nvme_opc_write), [`NVME_OPC_READ`](#nvme_opc_read), [`NVME_OPC_CREATE_IOCQ`](#nvme_opc_create_iocq), [`NVME_OPC_IDENTIFY`](#nvme_opc_identify), [`NVME_NSID`](#nvme_nsid), [`NVME_CNS_NS`](#nvme_cns_ns), [`NVME_CNS_CTRL`](#nvme_cns_ctrl), [`NVME_ID_MDTS`](#nvme_id_mdts), [`NVME_CAP_TO_SHIFT`](#nvme_cap_to_shift), [`NVME_CAP_TO_UNIT_MS`](#nvme_cap_to_unit_ms), [`NVME_CAP_MPSMIN_SHIFT`](#nvme_cap_mpsmin_shift), [`NVME_ALL_ONES`](#nvme_all_ones), [`NVME_LBADS_512`](#nvme_lbads_512), [`NVME_SECTOR`](#nvme_sector), [`NVME_PAGE_SECTORS`](#nvme_page_sectors), [`NVME_TMO_MS`](#nvme_tmo_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_drivers_nvme_c__nvme_read_sectors(["nvme_read_sectors"])
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_drivers_nvme_c__nvme_write_sectors(["nvme_write_sectors"])
    n_drivers_nvme_c__nvme_register_device(["nvme_register_device"])
    n_headers_driver_h__device_register["driver.device_register"]
    n_drivers_nvme_c__nvme_init(["nvme_init"])
    n_headers_arch_mmio_h__hal_mmio_read32["mmio.hal_mmio_read32"]
    n_headers_drivers_pci_h__pci_bar_base["pci.pci_bar_base"]
    n_headers_drivers_pci_h__pci_bar_is_io["pci.pci_bar_is_io"]
    n_headers_drivers_pci_h__pci_bar_restore["pci.pci_bar_restore"]
    n_headers_drivers_pci_h__pci_bar_size["pci.pci_bar_size"]
    n_headers_drivers_pci_h__pci_cfg_read["pci.pci_cfg_read"]
    n_headers_drivers_pci_h__pci_cfg_write["pci.pci_cfg_write"]
    n_headers_drivers_pci_h__pci_find_class["pci.pci_find_class"]
    n_drivers_nvme_c__nvme_read_sectors -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_drivers_nvme_c__nvme_read_sectors -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_drivers_nvme_c__nvme_write_sectors -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_drivers_nvme_c__nvme_write_sectors -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_drivers_nvme_c__nvme_register_device -.-> n_headers_driver_h__device_register
    n_drivers_nvme_c__nvme_init -.-> n_headers_arch_mmio_h__hal_mmio_read32
    n_drivers_nvme_c__nvme_init -.-> n_headers_drivers_pci_h__pci_bar_base
    n_drivers_nvme_c__nvme_init -.-> n_headers_drivers_pci_h__pci_bar_is_io
    n_drivers_nvme_c__nvme_init -.-> n_headers_drivers_pci_h__pci_bar_restore
    n_drivers_nvme_c__nvme_init -.-> n_headers_drivers_pci_h__pci_bar_size
    n_drivers_nvme_c__nvme_init -.-> n_headers_drivers_pci_h__pci_cfg_read
    n_drivers_nvme_c__nvme_init -.-> n_headers_drivers_pci_h__pci_cfg_write
    n_drivers_nvme_c__nvme_init -.-> n_headers_drivers_pci_h__pci_find_class
```

## Functions

<a id="nvme_present"></a>

### `nvme_present`

`function` | [drivers/nvme.c:73](../../drivers/nvme.c#L73)

```c
int nvme_present(void)
```

**Returns:** `int`

---

<a id="nvme_version"></a>

### `nvme_version`

`function` | [drivers/nvme.c:77](../../drivers/nvme.c#L77)

```c
unsigned nvme_version(void)
```

**Returns:** `unsigned`

---

<a id="nvme_note"></a>

### `nvme_note`

`function` `const` | [drivers/nvme.c:81](../../drivers/nvme.c#L81)

```c
const char *nvme_note(void)
```

**Returns:** `char *`

---

<a id="nvme_sectors"></a>

### `nvme_sectors`

`function` | [drivers/nvme.c:327](../../drivers/nvme.c#L327)

```c
unsigned long nvme_sectors(void)
```

**Returns:** `unsigned long`

---

<a id="nvme_read_sectors"></a>

### `nvme_read_sectors`

`function` | [drivers/nvme.c:357](../../drivers/nvme.c#L357)

```c
int nvme_read_sectors(unsigned lba, unsigned count, void *buf)
```

Docstring: Any count is accepted and split into device commands.

0 on success, -1 on a bad range, a device error or a timeout.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`nvme_read_sectors`](#nvme_read_sectors) (headers/drivers/nvme.h:11).

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="nvme_write_sectors"></a>

### `nvme_write_sectors`

`function` | [drivers/nvme.c:376](../../drivers/nvme.c#L376)

```c
int nvme_write_sectors(unsigned lba, unsigned count, const void *buf)
```

Docstring: Same contract; ends with FLUSH so the data survives a power cut.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`nvme_write_sectors`](#nvme_write_sectors) (headers/drivers/nvme.h:14).

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="nvme_register_device"></a>

### `nvme_register_device`

`function` | [drivers/nvme.c:441](../../drivers/nvme.c#L441)

```c
void nvme_register_device(void)
```

Docstring: Publish namespace 1 as "nvme0" in the device registry.

> **Inherited:** Documentation from [`nvme_register_device`](#nvme_register_device) (headers/drivers/nvme.h:16).

*Calls:* [`device_register`](headers.driver.h.md#device_register)

---

<a id="nvme_init"></a>

### `nvme_init`

`function` | [drivers/nvme.c:445](../../drivers/nvme.c#L445)

```c
int nvme_init(void)
```

**Returns:** `int`

*Calls:* [`hal_mmio_read32`](headers.arch.mmio.h.md#hal_mmio_read32), [`pci_bar_base`](headers.drivers.pci.h.md#pci_bar_base), [`pci_bar_is_io`](headers.drivers.pci.h.md#pci_bar_is_io), [`pci_bar_restore`](headers.drivers.pci.h.md#pci_bar_restore), [`pci_bar_size`](headers.drivers.pci.h.md#pci_bar_size), [`pci_cfg_read`](headers.drivers.pci.h.md#pci_cfg_read), [`pci_cfg_write`](headers.drivers.pci.h.md#pci_cfg_write), [`pci_find_class`](headers.drivers.pci.h.md#pci_find_class)

---

## Macros

<a id="nvme_class_base"></a>

### `NVME_CLASS_BASE`

`macro` | [drivers/nvme.c:7](../../drivers/nvme.c#L7)

```c
#define NVME_CLASS_BASE
```

---

<a id="nvme_class_sub"></a>

### `NVME_CLASS_SUB`

`macro` | [drivers/nvme.c:8](../../drivers/nvme.c#L8)

```c
#define NVME_CLASS_SUB
```

---

<a id="nvme_class_pi"></a>

### `NVME_CLASS_PI`

`macro` | [drivers/nvme.c:9](../../drivers/nvme.c#L9)

```c
#define NVME_CLASS_PI
```

---

<a id="nvme_reg_vs"></a>

### `NVME_REG_VS`

`macro` | [drivers/nvme.c:11](../../drivers/nvme.c#L11)

```c
#define NVME_REG_VS
```

---

<a id="nvme_reg_cap"></a>

### `NVME_REG_CAP`

`macro` | [drivers/nvme.c:12](../../drivers/nvme.c#L12)

```c
#define NVME_REG_CAP
```

---

<a id="nvme_reg_cc"></a>

### `NVME_REG_CC`

`macro` | [drivers/nvme.c:13](../../drivers/nvme.c#L13)

```c
#define NVME_REG_CC
```

---

<a id="nvme_reg_csts"></a>

### `NVME_REG_CSTS`

`macro` | [drivers/nvme.c:14](../../drivers/nvme.c#L14)

```c
#define NVME_REG_CSTS
```

---

<a id="nvme_reg_aqa"></a>

### `NVME_REG_AQA`

`macro` | [drivers/nvme.c:15](../../drivers/nvme.c#L15)

```c
#define NVME_REG_AQA
```

---

<a id="nvme_reg_asq"></a>

### `NVME_REG_ASQ`

`macro` | [drivers/nvme.c:16](../../drivers/nvme.c#L16)

```c
#define NVME_REG_ASQ
```

---

<a id="nvme_reg_acq"></a>

### `NVME_REG_ACQ`

`macro` | [drivers/nvme.c:17](../../drivers/nvme.c#L17)

```c
#define NVME_REG_ACQ
```

---

<a id="nvme_db_base"></a>

### `NVME_DB_BASE`

`macro` | [drivers/nvme.c:18](../../drivers/nvme.c#L18)

```c
#define NVME_DB_BASE
```

---

<a id="nvme_cc_en"></a>

### `NVME_CC_EN`

`macro` | [drivers/nvme.c:20](../../drivers/nvme.c#L20)

```c
#define NVME_CC_EN
```

---

<a id="nvme_cc_iosqes"></a>

### `NVME_CC_IOSQES`

`macro` | [drivers/nvme.c:21](../../drivers/nvme.c#L21)

```c
#define NVME_CC_IOSQES
```

---

<a id="nvme_cc_iocqes"></a>

### `NVME_CC_IOCQES`

`macro` | [drivers/nvme.c:22](../../drivers/nvme.c#L22)

```c
#define NVME_CC_IOCQES
```

---

<a id="nvme_csts_rdy"></a>

### `NVME_CSTS_RDY`

`macro` | [drivers/nvme.c:23](../../drivers/nvme.c#L23)

```c
#define NVME_CSTS_RDY
```

---

<a id="nvme_qsize"></a>

### `NVME_QSIZE`

`macro` | [drivers/nvme.c:25](../../drivers/nvme.c#L25)

```c
#define NVME_QSIZE
```

---

<a id="nvme_sqe_len"></a>

### `NVME_SQE_LEN`

`macro` | [drivers/nvme.c:26](../../drivers/nvme.c#L26)

```c
#define NVME_SQE_LEN
```

---

<a id="nvme_cqe_len"></a>

### `NVME_CQE_LEN`

`macro` | [drivers/nvme.c:27](../../drivers/nvme.c#L27)

```c
#define NVME_CQE_LEN
```

---

<a id="nvme_page"></a>

### `NVME_PAGE`

`macro` | [drivers/nvme.c:28](../../drivers/nvme.c#L28)

```c
#define NVME_PAGE
```

---

<a id="nvme_stage_pages"></a>

### `NVME_STAGE_PAGES`

`macro` | [drivers/nvme.c:30](../../drivers/nvme.c#L30)

```c
#define NVME_STAGE_PAGES
```

Docstring: Staging pages: one 32 KB command, the block layer's largest.

---

<a id="nvme_qpages"></a>

### `NVME_QPAGES`

`macro` | [drivers/nvme.c:32](../../drivers/nvme.c#L32)

```c
#define NVME_QPAGES
```

Docstring: Four queues, the Identify page, the PRP list, the staging.

---

<a id="nvme_opc_create_iosq"></a>

### `NVME_OPC_CREATE_IOSQ`

`macro` | [drivers/nvme.c:34](../../drivers/nvme.c#L34)

```c
#define NVME_OPC_CREATE_IOSQ
```

---

<a id="nvme_opc_flush"></a>

### `NVME_OPC_FLUSH`

`macro` | [drivers/nvme.c:35](../../drivers/nvme.c#L35)

```c
#define NVME_OPC_FLUSH
```

---

<a id="nvme_opc_write"></a>

### `NVME_OPC_WRITE`

`macro` | [drivers/nvme.c:36](../../drivers/nvme.c#L36)

```c
#define NVME_OPC_WRITE
```

---

<a id="nvme_opc_read"></a>

### `NVME_OPC_READ`

`macro` | [drivers/nvme.c:37](../../drivers/nvme.c#L37)

```c
#define NVME_OPC_READ
```

---

<a id="nvme_opc_create_iocq"></a>

### `NVME_OPC_CREATE_IOCQ`

`macro` | [drivers/nvme.c:38](../../drivers/nvme.c#L38)

```c
#define NVME_OPC_CREATE_IOCQ
```

---

<a id="nvme_opc_identify"></a>

### `NVME_OPC_IDENTIFY`

`macro` | [drivers/nvme.c:39](../../drivers/nvme.c#L39)

```c
#define NVME_OPC_IDENTIFY
```

---

<a id="nvme_nsid"></a>

### `NVME_NSID`

`macro` | [drivers/nvme.c:40](../../drivers/nvme.c#L40)

```c
#define NVME_NSID
```

---

<a id="nvme_cns_ns"></a>

### `NVME_CNS_NS`

`macro` | [drivers/nvme.c:41](../../drivers/nvme.c#L41)

```c
#define NVME_CNS_NS
```

---

<a id="nvme_cns_ctrl"></a>

### `NVME_CNS_CTRL`

`macro` | [drivers/nvme.c:42](../../drivers/nvme.c#L42)

```c
#define NVME_CNS_CTRL
```

---

<a id="nvme_id_mdts"></a>

### `NVME_ID_MDTS`

`macro` | [drivers/nvme.c:45](../../drivers/nvme.c#L45)

```c
#define NVME_ID_MDTS
```

Docstring: Identify controller byte with the transfer limit as a power of two of 4 KB pages, 0 for none.

---

<a id="nvme_cap_to_shift"></a>

### `NVME_CAP_TO_SHIFT`

`macro` | [drivers/nvme.c:46](../../drivers/nvme.c#L46)

```c
#define NVME_CAP_TO_SHIFT
```

---

<a id="nvme_cap_to_unit_ms"></a>

### `NVME_CAP_TO_UNIT_MS`

`macro` | [drivers/nvme.c:47](../../drivers/nvme.c#L47)

```c
#define NVME_CAP_TO_UNIT_MS
```

---

<a id="nvme_cap_mpsmin_shift"></a>

### `NVME_CAP_MPSMIN_SHIFT`

`macro` | [drivers/nvme.c:48](../../drivers/nvme.c#L48)

```c
#define NVME_CAP_MPSMIN_SHIFT
```

---

<a id="nvme_all_ones"></a>

### `NVME_ALL_ONES`

`macro` | [drivers/nvme.c:49](../../drivers/nvme.c#L49)

```c
#define NVME_ALL_ONES
```

---

<a id="nvme_lbads_512"></a>

### `NVME_LBADS_512`

`macro` | [drivers/nvme.c:50](../../drivers/nvme.c#L50)

```c
#define NVME_LBADS_512
```

---

<a id="nvme_sector"></a>

### `NVME_SECTOR`

`macro` | [drivers/nvme.c:52](../../drivers/nvme.c#L52)

```c
#define NVME_SECTOR
```

---

<a id="nvme_page_sectors"></a>

### `NVME_PAGE_SECTORS`

`macro` | [drivers/nvme.c:53](../../drivers/nvme.c#L53)

```c
#define NVME_PAGE_SECTORS
```

---

<a id="nvme_tmo_ms"></a>

### `NVME_TMO_MS`

`macro` | [drivers/nvme.c:54](../../drivers/nvme.c#L54)

```c
#define NVME_TMO_MS
```

---

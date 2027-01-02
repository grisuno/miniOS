# `arch/common/devices.c`

> Source: [arch/common/devices.c:1](../../arch/common/devices.c#L1) | language `c` | coverage 18.0% | [API index](../index.md)

Docstring: Devices of a device-tree machine: virtio disk, keyboard and pointer, and the ramfb display of the emulator's configuration port.

## Contents

- **Structs:** [`blk_header_t`](#blk_header_t), [`input_event_t`](#input_event_t), [`fwcfg_dma_t`](#fwcfg_dma_t), [`fwcfg_file_t`](#fwcfg_file_t)
- **Functions:** [`vblk_init`](#vblk_init), [`vblk_present`](#vblk_present), [`vblk_sectors`](#vblk_sectors), [`vblk_read_sectors`](#vblk_read_sectors), [`vblk_write_sectors`](#vblk_write_sectors), [`vblk_register_device`](#vblk_register_device), [`port_input_init`](#port_input_init), [`port_input_poll`](#port_input_poll), [`port_display_init`](#port_display_init), [`port_entropy`](#port_entropy)
- **Macros:** [`SECTOR`](#sector), [`BLK_F_FLUSH`](#blk_f_flush), [`BLK_T_IN`](#blk_t_in), [`BLK_T_OUT`](#blk_t_out), [`BLK_T_FLUSH`](#blk_t_flush), [`BLK_QUEUE`](#blk_queue), [`BLK_TMO_MS`](#blk_tmo_ms), [`BLK_STATUS_NONE`](#blk_status_none), [`INPUT_MAX`](#input_max), [`INPUT_EVENTS`](#input_events), [`EV_KEY`](#ev_key), [`EV_REL`](#ev_rel), [`EV_ABS`](#ev_abs), [`REL_WHEEL`](#rel_wheel), [`BTN_LEFT`](#btn_left), [`BTN_MIDDLE`](#btn_middle), [`KEY_PC_LAST`](#key_pc_last), [`ABS_RANGE`](#abs_range), [`SCAN_EXTENDED`](#scan_extended), [`SCAN_RELEASE`](#scan_release), [`FWCFG_DMA`](#fwcfg_dma), [`FWCFG_FILE_DIR`](#fwcfg_file_dir), [`FWCFG_DMA_ERROR`](#fwcfg_dma_error), [`FWCFG_DMA_READ`](#fwcfg_dma_read), [`FWCFG_DMA_SELECT`](#fwcfg_dma_select), [`FWCFG_DMA_WRITE`](#fwcfg_dma_write), [`FWCFG_NAME_LEN`](#fwcfg_name_len), [`FWCFG_MAX_FILES`](#fwcfg_max_files), [`FWCFG_TMO_MS`](#fwcfg_tmo_ms), [`FOURCC_XR24`](#fourcc_xr24), [`FB_ALIGN`](#fb_align), [`FB_BPP_BYTES`](#fb_bpp_bytes), [`RNG_BYTES`](#rng_bytes), [`RNG_TMO_MS`](#rng_tmo_ms), [`RNG_TRIES`](#rng_tries)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class blk_header_t
    <<struct>> blk_header_t
    class input_event_t
    <<struct>> input_event_t
    class fwcfg_dma_t
    <<struct>> fwcfg_dma_t
    class fwcfg_file_t
    <<struct>> fwcfg_file_t
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_common_devices_c__vblk_init(["vblk_init"])
    n_headers_drivers_virtio_mmio_h__vmmio_config32["virtio_mmio.vmmio_config32"]
    n_headers_drivers_virtio_mmio_h__vmmio_open["virtio_mmio.vmmio_open"]
    n_headers_drivers_virtio_mmio_h__vmmio_start["virtio_mmio.vmmio_start"]
    n_headers_fdt_h__fdt_find_compatible["fdt.fdt_find_compatible"]
    n_arch_common_devices_c__vblk_register_device(["vblk_register_device"])
    n_headers_driver_h__device_register["driver.device_register"]
    n_arch_common_devices_c__port_input_init(["port_input_init"])
    n_headers_drivers_virtio_mmio_h__vmmio_submit["virtio_mmio.vmmio_submit"]
    n_arch_common_devices_c__port_input_poll(["port_input_poll"])
    n_headers_drivers_virtio_mmio_h__vmmio_take["virtio_mmio.vmmio_take"]
    n_arch_common_devices_c__port_display_init(["port_display_init"])
    n_arch_common_devices_c__RNG_TRIES(["RNG_TRIES"])
    n_arch_common_devices_c__vblk_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_config32
    n_arch_common_devices_c__vblk_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_open
    n_arch_common_devices_c__vblk_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_start
    n_arch_common_devices_c__vblk_init -.-> n_headers_fdt_h__fdt_find_compatible
    n_arch_common_devices_c__vblk_register_device -.-> n_headers_driver_h__device_register
    n_arch_common_devices_c__port_input_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_open
    n_arch_common_devices_c__port_input_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_start
    n_arch_common_devices_c__port_input_init -.-> n_headers_drivers_virtio_mmio_h__vmmio_submit
    n_arch_common_devices_c__port_input_init -.-> n_headers_fdt_h__fdt_find_compatible
    n_arch_common_devices_c__port_input_poll -.-> n_headers_drivers_virtio_mmio_h__vmmio_submit
    n_arch_common_devices_c__port_input_poll -.-> n_headers_drivers_virtio_mmio_h__vmmio_take
    n_arch_common_devices_c__port_display_init -.-> n_headers_fdt_h__fdt_find_compatible
    n_arch_common_devices_c__RNG_TRIES -.-> n_headers_drivers_virtio_mmio_h__vmmio_open
    n_arch_common_devices_c__RNG_TRIES -.-> n_headers_drivers_virtio_mmio_h__vmmio_start
    n_arch_common_devices_c__RNG_TRIES -.-> n_headers_drivers_virtio_mmio_h__vmmio_submit
    n_arch_common_devices_c__RNG_TRIES -.-> n_headers_drivers_virtio_mmio_h__vmmio_take
    n_arch_common_devices_c__RNG_TRIES -.-> n_headers_fdt_h__fdt_find_compatible
```

## Structs

<a id="blk_header_t"></a>

### `blk_header_t`

`struct` | [arch/common/devices.c:24](../../arch/common/devices.c#L24)

```c
typedef struct
```

Docstring: Request header of the virtio block protocol.

---

<a id="input_event_t"></a>

### `input_event_t`

`struct` | [arch/common/devices.c:165](../../arch/common/devices.c#L165)

```c
typedef struct
```

Docstring: Event of the virtio input protocol, the Linux evdev triple.

---

<a id="fwcfg_dma_t"></a>

### `fwcfg_dma_t`

`struct` | [arch/common/devices.c:266](../../arch/common/devices.c#L266)

```c
typedef struct
```

Docstring: One DMA command, big-endian fields.

---

<a id="fwcfg_file_t"></a>

### `fwcfg_file_t`

`struct` | [arch/common/devices.c:272](../../arch/common/devices.c#L272)

```c
typedef struct
```

---

## Functions

<a id="vblk_init"></a>

### `vblk_init`

`function` | [arch/common/devices.c:37](../../arch/common/devices.c#L37)

```c
int vblk_init(void)
```

**Returns:** `int`

*Calls:* [`vmmio_config32`](headers.drivers.virtio_mmio.h.md#vmmio_config32), [`vmmio_open`](headers.drivers.virtio_mmio.h.md#vmmio_open), [`vmmio_start`](headers.drivers.virtio_mmio.h.md#vmmio_start), [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

---

<a id="vblk_present"></a>

### `vblk_present`

`function` | [arch/common/devices.c:57](../../arch/common/devices.c#L57)

```c
int vblk_present(void)
```

**Returns:** `int`

---

<a id="vblk_sectors"></a>

### `vblk_sectors`

`function` | [arch/common/devices.c:61](../../arch/common/devices.c#L61)

```c
unsigned long vblk_sectors(void)
```

**Returns:** `unsigned long`

---

<a id="vblk_read_sectors"></a>

### `vblk_read_sectors`

`function` | [arch/common/devices.c:112](../../arch/common/devices.c#L112)

```c
int vblk_read_sectors(unsigned lba, unsigned count, void *buf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

---

<a id="vblk_write_sectors"></a>

### `vblk_write_sectors`

`function` | [arch/common/devices.c:117](../../arch/common/devices.c#L117)

```c
int vblk_write_sectors(unsigned lba, unsigned count, const void *buf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

---

<a id="vblk_register_device"></a>

### `vblk_register_device`

`function` | [arch/common/devices.c:147](../../arch/common/devices.c#L147)

```c
void vblk_register_device(void)
```

Docstring: Publish vblk0 for the block layer preference.

> **Inherited:** Documentation from [`vblk_register_device`](#vblk_register_device) (headers/drivers/virtio_blk.h:18).

*Calls:* [`device_register`](headers.driver.h.md#device_register)

---

<a id="port_input_init"></a>

### `port_input_init`

`function` | [arch/common/devices.c:183](../../arch/common/devices.c#L183)

```c
int port_input_init(void)
```

Docstring: Attach every virtio keyboard and pointer; returns the count.

**Returns:** `int`

> **Inherited:** Documentation from [`port_input_init`](#port_input_init) (arch/common/port.h:45).

*Calls:* [`vmmio_open`](headers.drivers.virtio_mmio.h.md#vmmio_open), [`vmmio_start`](headers.drivers.virtio_mmio.h.md#vmmio_start), [`vmmio_submit`](headers.drivers.virtio_mmio.h.md#vmmio_submit), [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

---

<a id="port_input_poll"></a>

### `port_input_poll`

`function` | [arch/common/devices.c:240](../../arch/common/devices.c#L240)

```c
void port_input_poll(void)
```

Docstring: Drain pending input events; runs on the tick.

> **Inherited:** Documentation from [`port_input_poll`](#port_input_poll) (arch/common/port.h:50).

*Calls:* [`vmmio_submit`](headers.drivers.virtio_mmio.h.md#vmmio_submit), [`vmmio_take`](headers.drivers.virtio_mmio.h.md#vmmio_take)

---

<a id="port_display_init"></a>

### `port_display_init`

`function` | [arch/common/devices.c:326](../../arch/common/devices.c#L326)

```c
int port_display_init(int width, int height)
```

Docstring: Allocate a framebuffer and point the emulator's ramfb at it.

Returns 0 when the machine offers none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `width` | `int` |  |  |
| `height` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_display_init`](#port_display_init) (arch/common/port.h:42).

*Calls:* [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

---

<a id="port_entropy"></a>

### `port_entropy`

`function` | [arch/common/devices.c:394](../../arch/common/devices.c#L394)

```c
int port_entropy(void *out, unsigned long len)
```

Docstring: Fill out from a hardware random source: the processor's or a virtio entropy device.

1 on success, 0 when the machine has neither.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `void *` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_entropy`](#port_entropy) (arch/common/port.h:48).

---

## Macros

<a id="sector"></a>

### `SECTOR`

`macro` | [arch/common/devices.c:14](../../arch/common/devices.c#L14)

```c
#define SECTOR
```

---

<a id="blk_f_flush"></a>

### `BLK_F_FLUSH`

`macro` | [arch/common/devices.c:15](../../arch/common/devices.c#L15)

```c
#define BLK_F_FLUSH
```

---

<a id="blk_t_in"></a>

### `BLK_T_IN`

`macro` | [arch/common/devices.c:16](../../arch/common/devices.c#L16)

```c
#define BLK_T_IN
```

---

<a id="blk_t_out"></a>

### `BLK_T_OUT`

`macro` | [arch/common/devices.c:17](../../arch/common/devices.c#L17)

```c
#define BLK_T_OUT
```

---

<a id="blk_t_flush"></a>

### `BLK_T_FLUSH`

`macro` | [arch/common/devices.c:18](../../arch/common/devices.c#L18)

```c
#define BLK_T_FLUSH
```

---

<a id="blk_queue"></a>

### `BLK_QUEUE`

`macro` | [arch/common/devices.c:19](../../arch/common/devices.c#L19)

```c
#define BLK_QUEUE
```

---

<a id="blk_tmo_ms"></a>

### `BLK_TMO_MS`

`macro` | [arch/common/devices.c:20](../../arch/common/devices.c#L20)

```c
#define BLK_TMO_MS
```

---

<a id="blk_status_none"></a>

### `BLK_STATUS_NONE`

`macro` | [arch/common/devices.c:21](../../arch/common/devices.c#L21)

```c
#define BLK_STATUS_NONE
```

---

<a id="input_max"></a>

### `INPUT_MAX`

`macro` | [arch/common/devices.c:151](../../arch/common/devices.c#L151)

```c
#define INPUT_MAX
```

---

<a id="input_events"></a>

### `INPUT_EVENTS`

`macro` | [arch/common/devices.c:152](../../arch/common/devices.c#L152)

```c
#define INPUT_EVENTS
```

---

<a id="ev_key"></a>

### `EV_KEY`

`macro` | [arch/common/devices.c:153](../../arch/common/devices.c#L153)

```c
#define EV_KEY
```

---

<a id="ev_rel"></a>

### `EV_REL`

`macro` | [arch/common/devices.c:154](../../arch/common/devices.c#L154)

```c
#define EV_REL
```

---

<a id="ev_abs"></a>

### `EV_ABS`

`macro` | [arch/common/devices.c:155](../../arch/common/devices.c#L155)

```c
#define EV_ABS
```

---

<a id="rel_wheel"></a>

### `REL_WHEEL`

`macro` | [arch/common/devices.c:156](../../arch/common/devices.c#L156)

```c
#define REL_WHEEL
```

---

<a id="btn_left"></a>

### `BTN_LEFT`

`macro` | [arch/common/devices.c:157](../../arch/common/devices.c#L157)

```c
#define BTN_LEFT
```

---

<a id="btn_middle"></a>

### `BTN_MIDDLE`

`macro` | [arch/common/devices.c:158](../../arch/common/devices.c#L158)

```c
#define BTN_MIDDLE
```

---

<a id="key_pc_last"></a>

### `KEY_PC_LAST`

`macro` | [arch/common/devices.c:159](../../arch/common/devices.c#L159)

```c
#define KEY_PC_LAST
```

---

<a id="abs_range"></a>

### `ABS_RANGE`

`macro` | [arch/common/devices.c:160](../../arch/common/devices.c#L160)

```c
#define ABS_RANGE
```

---

<a id="scan_extended"></a>

### `SCAN_EXTENDED`

`macro` | [arch/common/devices.c:161](../../arch/common/devices.c#L161)

```c
#define SCAN_EXTENDED
```

---

<a id="scan_release"></a>

### `SCAN_RELEASE`

`macro` | [arch/common/devices.c:162](../../arch/common/devices.c#L162)

```c
#define SCAN_RELEASE
```

---

<a id="fwcfg_dma"></a>

### `FWCFG_DMA`

`macro` | [arch/common/devices.c:252](../../arch/common/devices.c#L252)

```c
#define FWCFG_DMA
```

---

<a id="fwcfg_file_dir"></a>

### `FWCFG_FILE_DIR`

`macro` | [arch/common/devices.c:253](../../arch/common/devices.c#L253)

```c
#define FWCFG_FILE_DIR
```

---

<a id="fwcfg_dma_error"></a>

### `FWCFG_DMA_ERROR`

`macro` | [arch/common/devices.c:254](../../arch/common/devices.c#L254)

```c
#define FWCFG_DMA_ERROR
```

---

<a id="fwcfg_dma_read"></a>

### `FWCFG_DMA_READ`

`macro` | [arch/common/devices.c:255](../../arch/common/devices.c#L255)

```c
#define FWCFG_DMA_READ
```

---

<a id="fwcfg_dma_select"></a>

### `FWCFG_DMA_SELECT`

`macro` | [arch/common/devices.c:256](../../arch/common/devices.c#L256)

```c
#define FWCFG_DMA_SELECT
```

---

<a id="fwcfg_dma_write"></a>

### `FWCFG_DMA_WRITE`

`macro` | [arch/common/devices.c:257](../../arch/common/devices.c#L257)

```c
#define FWCFG_DMA_WRITE
```

---

<a id="fwcfg_name_len"></a>

### `FWCFG_NAME_LEN`

`macro` | [arch/common/devices.c:258](../../arch/common/devices.c#L258)

```c
#define FWCFG_NAME_LEN
```

---

<a id="fwcfg_max_files"></a>

### `FWCFG_MAX_FILES`

`macro` | [arch/common/devices.c:259](../../arch/common/devices.c#L259)

```c
#define FWCFG_MAX_FILES
```

---

<a id="fwcfg_tmo_ms"></a>

### `FWCFG_TMO_MS`

`macro` | [arch/common/devices.c:260](../../arch/common/devices.c#L260)

```c
#define FWCFG_TMO_MS
```

---

<a id="fourcc_xr24"></a>

### `FOURCC_XR24`

`macro` | [arch/common/devices.c:261](../../arch/common/devices.c#L261)

```c
#define FOURCC_XR24
```

---

<a id="fb_align"></a>

### `FB_ALIGN`

`macro` | [arch/common/devices.c:262](../../arch/common/devices.c#L262)

```c
#define FB_ALIGN
```

---

<a id="fb_bpp_bytes"></a>

### `FB_BPP_BYTES`

`macro` | [arch/common/devices.c:263](../../arch/common/devices.c#L263)

```c
#define FB_BPP_BYTES
```

---

<a id="rng_bytes"></a>

### `RNG_BYTES`

`macro` | [arch/common/devices.c:357](../../arch/common/devices.c#L357)

```c
#define RNG_BYTES
```

---

<a id="rng_tmo_ms"></a>

### `RNG_TMO_MS`

`macro` | [arch/common/devices.c:358](../../arch/common/devices.c#L358)

```c
#define RNG_TMO_MS
```

---

<a id="rng_tries"></a>

### `RNG_TRIES`

`macro` | [arch/common/devices.c:359](../../arch/common/devices.c#L359)

```c
#define RNG_TRIES
```

*Calls:* [`vmmio_open`](headers.drivers.virtio_mmio.h.md#vmmio_open), [`vmmio_start`](headers.drivers.virtio_mmio.h.md#vmmio_start), [`vmmio_submit`](headers.drivers.virtio_mmio.h.md#vmmio_submit), [`vmmio_take`](headers.drivers.virtio_mmio.h.md#vmmio_take), [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

---

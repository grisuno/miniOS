# `arch/common/absent.c`

> Source: [arch/common/absent.c:1](../../arch/common/absent.c#L1) | language `c` | coverage 65.7% | [API index](../index.md)

Docstring: Devices a device-tree machine does not have.

## Contents

- **Functions:** [`ide_init`](#ide_init), [`ide_total_sectors`](#ide_total_sectors), [`ide_read_sectors`](#ide_read_sectors), [`ide_write_sectors`](#ide_write_sectors), [`ahci_init`](#ahci_init), [`ahci_present`](#ahci_present), [`ahci_port`](#ahci_port), [`ahci_version`](#ahci_version), [`ahci_ports_implemented`](#ahci_ports_implemented), [`ahci_note`](#ahci_note), [`ahci_sectors`](#ahci_sectors), [`ahci_register_device`](#ahci_register_device), [`ahci_read_sectors`](#ahci_read_sectors), [`ahci_write_sectors`](#ahci_write_sectors), [`nvme_init`](#nvme_init), [`nvme_present`](#nvme_present), [`nvme_version`](#nvme_version), [`nvme_note`](#nvme_note), [`nvme_sectors`](#nvme_sectors), [`nvme_register_device`](#nvme_register_device), [`nvme_read_sectors`](#nvme_read_sectors), [`nvme_write_sectors`](#nvme_write_sectors), [`ubk_init`](#ubk_init), [`ubk_present`](#ubk_present), [`ubk_sectors`](#ubk_sectors), [`ubk_counters`](#ubk_counters), [`usbhid_poll`](#usbhid_poll), [`usbhid_mouse_present`](#usbhid_mouse_present), [`usbhid_keyboard_present`](#usbhid_keyboard_present), [`usbhid_counters`](#usbhid_counters), [`xhc_poll`](#xhc_poll), [`xhc_device_count`](#xhc_device_count), [`xhc_probe_note`](#xhc_probe_note), [`xhc_counters`](#xhc_counters), [`xhc_device_info`](#xhc_device_info), [`xhc_port_state`](#xhc_port_state), [`xhc_info`](#xhc_info), [`bochs_vbe_set`](#bochs_vbe_set), [`pcm2_active`](#pcm2_active), [`pcm2_counters`](#pcm2_counters), [`sb16_present`](#sb16_present), [`sb16_mode_active`](#sb16_mode_active), [`sb16_stream_count`](#sb16_stream_count), [`sb16_ring_free`](#sb16_ring_free), [`sb16_counters`](#sb16_counters), [`pcspk_init`](#pcspk_init), [`pcspk_tone`](#pcspk_tone), [`pcspk_off`](#pcspk_off), [`pcspk_get_volume`](#pcspk_get_volume), [`pcspk_set_volume`](#pcspk_set_volume), [`pcspk_set_owner`](#pcspk_set_owner), [`pcspk_release`](#pcspk_release), [`intel_nic_init`](#intel_nic_init), [`intel_nic_send`](#intel_nic_send), [`intel_nic_poll`](#intel_nic_poll), [`intel_nic_get_mac`](#intel_nic_get_mac), [`intel_nic_counters`](#intel_nic_counters), [`intel_nic_link_up`](#intel_nic_link_up), [`intel_nic_describe`](#intel_nic_describe), [`rtl_init`](#rtl_init), [`rtl_present`](#rtl_present), [`rtl_send`](#rtl_send), [`rtl_poll`](#rtl_poll), [`rtl_get_mac`](#rtl_get_mac), [`rtl_iobase`](#rtl_iobase), [`rtl_counters`](#rtl_counters)

## Functions

<a id="ide_init"></a>

### `ide_init`

`function` | [arch/common/absent.c:24](../../arch/common/absent.c#L24)

```c
void ide_init(void)
```

Initialize the IDE driver: probe, IDENTIFY, report geometry.

> **Inherited:** Documentation from [`ide_init`](#ide_init) (headers/ide.h:49).

---

<a id="ide_total_sectors"></a>

### `ide_total_sectors`

`function` | [arch/common/absent.c:25](../../arch/common/absent.c#L25)

```c
unsigned int ide_total_sectors(void)
```

Returns total sectors on the disk, or 0 if not detected.

**Returns:** `unsigned int`

> **Inherited:** Documentation from [`ide_total_sectors`](#ide_total_sectors) (headers/ide.h:61).

---

<a id="ide_read_sectors"></a>

### `ide_read_sectors`

`function` | [arch/common/absent.c:26](../../arch/common/absent.c#L26)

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

---

<a id="ide_write_sectors"></a>

### `ide_write_sectors`

`function` | [arch/common/absent.c:30](../../arch/common/absent.c#L30)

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

---

<a id="ahci_init"></a>

### `ahci_init`

`function` | [arch/common/absent.c:35](../../arch/common/absent.c#L35)

```c
int ahci_init(void)
```

Docstring: Probe PCI for an AHCI function and bring up the first ATA disk.

Idempotent: a second call returns the cached result. Returns 1 when a disk is ready for I/O, 0 otherwise (ahci_note says why).

**Returns:** `int`

> **Inherited:** Documentation from [`ahci_init`](#ahci_init) (headers/drivers/ahci.h:16).

---

<a id="ahci_present"></a>

### `ahci_present`

`function` | [arch/common/absent.c:36](../../arch/common/absent.c#L36)

```c
int ahci_present(void)
```

Docstring: True once ahci_init brought a disk up.

**Returns:** `int`

> **Inherited:** Documentation from [`ahci_present`](#ahci_present) (headers/drivers/ahci.h:19).

---

<a id="ahci_port"></a>

### `ahci_port`

`function` | [arch/common/absent.c:37](../../arch/common/absent.c#L37)

```c
int ahci_port(void)
```

Docstring: Port number of the claimed disk, or -1 when none.

**Returns:** `int`

> **Inherited:** Documentation from [`ahci_port`](#ahci_port) (headers/drivers/ahci.h:25).

---

<a id="ahci_version"></a>

### `ahci_version`

`function` | [arch/common/absent.c:38](../../arch/common/absent.c#L38)

```c
unsigned ahci_version(void)
```

Docstring: HBA version register (major in bits 31:16, minor 15:0).

**Returns:** `unsigned`

> **Inherited:** Documentation from [`ahci_version`](#ahci_version) (headers/drivers/ahci.h:22).

---

<a id="ahci_ports_implemented"></a>

### `ahci_ports_implemented`

`function` | [arch/common/absent.c:39](../../arch/common/absent.c#L39)

```c
unsigned ahci_ports_implemented(void)
```

Docstring: Bitmap of ports the HBA implements (PI register).

**Returns:** `unsigned`

> **Inherited:** Documentation from [`ahci_ports_implemented`](#ahci_ports_implemented) (headers/drivers/ahci.h:28).

---

<a id="ahci_note"></a>

### `ahci_note`

`function` `const` | [arch/common/absent.c:40](../../arch/common/absent.c#L40)

```c
const char *ahci_note(void)
```

Docstring: Human-readable state of the last probe.

**Returns:** `char *`

> **Inherited:** Documentation from [`ahci_note`](#ahci_note) (headers/drivers/ahci.h:31).

---

<a id="ahci_sectors"></a>

### `ahci_sectors`

`function` | [arch/common/absent.c:41](../../arch/common/absent.c#L41)

```c
unsigned long ahci_sectors(void)
```

Docstring: Capacity of the claimed disk in 512-byte sectors.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`ahci_sectors`](#ahci_sectors) (headers/drivers/ahci.h:34).

---

<a id="ahci_register_device"></a>

### `ahci_register_device`

`function` | [arch/common/absent.c:42](../../arch/common/absent.c#L42)

```c
void ahci_register_device(void)
```

Docstring: Publish the disk as "ahci0" in the device registry.

> **Inherited:** Documentation from [`ahci_register_device`](#ahci_register_device) (headers/drivers/ahci.h:48).

---

<a id="ahci_read_sectors"></a>

### `ahci_read_sectors`

`function` | [arch/common/absent.c:43](../../arch/common/absent.c#L43)

```c
int ahci_read_sectors(unsigned lba, unsigned count, void *buf)
```

Docstring: Read count sectors starting at lba into buf.

Any count is accepted; it is split into AHCI_MAX_SECTORS commands. Returns 0 on success, -1 on a bad argument, a range past the disk, a device error or a timeout.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ahci_read_sectors`](#ahci_read_sectors) (headers/drivers/ahci.h:40).

---

<a id="ahci_write_sectors"></a>

### `ahci_write_sectors`

`function` | [arch/common/absent.c:47](../../arch/common/absent.c#L47)

```c
int ahci_write_sectors(unsigned lba, unsigned count, const void *buf)
```

Docstring: Write count sectors starting at lba from buf, followed by FLUSH CACHE EXT so the data survives a power cut.

Same contract as the read.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lba` | `unsigned` |  |  |
| `count` | `unsigned` |  |  |
| `buf` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ahci_write_sectors`](#ahci_write_sectors) (headers/drivers/ahci.h:45).

---

<a id="nvme_init"></a>

### `nvme_init`

`function` | [arch/common/absent.c:52](../../arch/common/absent.c#L52)

```c
int nvme_init(void)
```

**Returns:** `int`

---

<a id="nvme_present"></a>

### `nvme_present`

`function` | [arch/common/absent.c:53](../../arch/common/absent.c#L53)

```c
int nvme_present(void)
```

**Returns:** `int`

---

<a id="nvme_version"></a>

### `nvme_version`

`function` | [arch/common/absent.c:54](../../arch/common/absent.c#L54)

```c
unsigned nvme_version(void)
```

**Returns:** `unsigned`

---

<a id="nvme_note"></a>

### `nvme_note`

`function` `const` | [arch/common/absent.c:55](../../arch/common/absent.c#L55)

```c
const char *nvme_note(void)
```

**Returns:** `char *`

---

<a id="nvme_sectors"></a>

### `nvme_sectors`

`function` | [arch/common/absent.c:56](../../arch/common/absent.c#L56)

```c
unsigned long nvme_sectors(void)
```

**Returns:** `unsigned long`

---

<a id="nvme_register_device"></a>

### `nvme_register_device`

`function` | [arch/common/absent.c:57](../../arch/common/absent.c#L57)

```c
void nvme_register_device(void)
```

Docstring: Publish namespace 1 as "nvme0" in the device registry.

> **Inherited:** Documentation from [`nvme_register_device`](#nvme_register_device) (headers/drivers/nvme.h:16).

---

<a id="nvme_read_sectors"></a>

### `nvme_read_sectors`

`function` | [arch/common/absent.c:58](../../arch/common/absent.c#L58)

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

---

<a id="nvme_write_sectors"></a>

### `nvme_write_sectors`

`function` | [arch/common/absent.c:62](../../arch/common/absent.c#L62)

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

---

<a id="ubk_init"></a>

### `ubk_init`

`function` | [arch/common/absent.c:67](../../arch/common/absent.c#L67)

```c
int ubk_init(void)
```

Docstring: Bring up mass storage on every enumerated device.

Returns the number of disks registered, which is 0 on a machine with none and is not an error.

**Returns:** `int`

> **Inherited:** Documentation from [`ubk_init`](#ubk_init) (headers/drivers/usbblk.h:21).

---

<a id="ubk_present"></a>

### `ubk_present`

`function` | [arch/common/absent.c:68](../../arch/common/absent.c#L68)

```c
int ubk_present(void)
```

Docstring: True when a USB disk was registered and is the active backend.

**Returns:** `int`

> **Inherited:** Documentation from [`ubk_present`](#ubk_present) (headers/drivers/usbblk.h:24).

---

<a id="ubk_sectors"></a>

### `ubk_sectors`

`function` | [arch/common/absent.c:69](../../arch/common/absent.c#L69)

```c
unsigned long ubk_sectors(void)
```

Docstring: Sector count of the registered disk.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`ubk_sectors`](#ubk_sectors) (headers/drivers/usbblk.h:27).

---

<a id="ubk_counters"></a>

### `ubk_counters`

`function` | [arch/common/absent.c:70](../../arch/common/absent.c#L70)

```c
void ubk_counters(ubk_counters_t *out)
```

Docstring: Snapshot the counters.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `ubk_counters_t *` |  |  |

> **Inherited:** Documentation from [`ubk_counters`](#ubk_counters) (headers/drivers/usbblk.h:46).

---

<a id="usbhid_poll"></a>

### `usbhid_poll`

`function` | [arch/common/absent.c:72](../../arch/common/absent.c#L72)

```c
int usbhid_poll(void)
```

Docstring: Service both, for the tick bus.

Returns the reports handled.

**Returns:** `int`

> **Inherited:** Documentation from [`usbhid_poll`](#usbhid_poll) (headers/drivers/usbhid.h:71).

---

<a id="usbhid_mouse_present"></a>

### `usbhid_mouse_present`

`function` | [arch/common/absent.c:73](../../arch/common/absent.c#L73)

```c
int usbhid_mouse_present(void)
```

Docstring: True when a USB mouse is driving mouse_state.

**Returns:** `int`

> **Inherited:** Documentation from [`usbhid_mouse_present`](#usbhid_mouse_present) (headers/drivers/usbhid.h:79).

---

<a id="usbhid_keyboard_present"></a>

### `usbhid_keyboard_present`

`function` | [arch/common/absent.c:74](../../arch/common/absent.c#L74)

```c
int usbhid_keyboard_present(void)
```

Docstring: True when a USB keyboard is driving the input path, so the keyboard driver can skip the PS/2 port instead of spinning on a controller that does not exist on modern hardware.

**Returns:** `int`

> **Inherited:** Documentation from [`usbhid_keyboard_present`](#usbhid_keyboard_present) (headers/drivers/usbhid.h:76).

---

<a id="usbhid_counters"></a>

### `usbhid_counters`

`function` | [arch/common/absent.c:75](../../arch/common/absent.c#L75)

```c
void usbhid_counters(usbhid_counters_t *out)
```

Docstring: Snapshot the counters.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `usbhid_counters_t *` |  |  |

> **Inherited:** Documentation from [`usbhid_counters`](#usbhid_counters) (headers/drivers/usbhid.h:116).

---

<a id="xhc_poll"></a>

### `xhc_poll`

`function` | [arch/common/absent.c:77](../../arch/common/absent.c#L77)

```c
int xhc_poll(void)
```

Docstring: Service the event ring.

Drains every pending TRB and completes the matching transfer. Safe to call from any context, any number of times, with interrupts on or off; it allocates nothing and takes no lock. Returns 1 when it completed something.

**Returns:** `int`

> **Inherited:** Documentation from [`xhc_poll`](#xhc_poll) (headers/drivers/xhci.h:146).

---

<a id="xhc_device_count"></a>

### `xhc_device_count`

`function` | [arch/common/absent.c:78](../../arch/common/absent.c#L78)

```c
int xhc_device_count(void)
```

Docstring: Number of devices enumerated so far.

**Returns:** `int`

> **Inherited:** Documentation from [`xhc_device_count`](#xhc_device_count) (headers/drivers/xhci.h:172).

---

<a id="xhc_probe_note"></a>

### `xhc_probe_note`

`function` `const` | [arch/common/absent.c:79](../../arch/common/absent.c#L79)

```c
const char *xhc_probe_note(void)
```

Docstring: Why the last xhc_init failed, or NULL when it succeeded.

Reported by the usb builtin so an absent controller and a refused one are distinguishable.

**Returns:** `char *`

> **Inherited:** Documentation from [`xhc_probe_note`](#xhc_probe_note) (headers/drivers/xhci.h:234).

---

<a id="xhc_counters"></a>

### `xhc_counters`

`function` | [arch/common/absent.c:80](../../arch/common/absent.c#L80)

```c
void xhc_counters(xhc_counters_t *out)
```

Docstring: Snapshot the counters.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `xhc_counters_t *` |  |  |

> **Inherited:** Documentation from [`xhc_counters`](#xhc_counters) (headers/drivers/xhci.h:229).

---

<a id="xhc_device_info"></a>

### `xhc_device_info`

`function` | [arch/common/absent.c:81](../../arch/common/absent.c#L81)

```c
int xhc_device_info(int index, xhc_dev_t *out)
```

Docstring: Fetch one enumerated device's state.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `index` | `int` |  |  |
| `out` | `xhc_dev_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xhc_device_info`](#xhc_device_info) (headers/drivers/xhci.h:175).

---

<a id="xhc_port_state"></a>

### `xhc_port_state`

`function` | [arch/common/absent.c:82](../../arch/common/absent.c#L82)

```c
int xhc_port_state(int port, xhc_port_t *out)
```

Docstring: Read a root port's live state.

Returns 1 on a valid port number, 0 otherwise, and leaves out zeroed on refusal.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `int` |  |  |
| `out` | `xhc_port_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xhc_port_state`](#xhc_port_state) (headers/drivers/xhci.h:154).

---

<a id="xhc_info"></a>

### `xhc_info`

`function` | [arch/common/absent.c:83](../../arch/common/absent.c#L83)

```c
int xhc_info(unsigned *version, unsigned *slots, unsigned *ports, unsigned *ctx)
```

Docstring: Controller version and capability-derived limits for the usb builtin.

Returns 1 when a controller is present.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `version` | `unsigned *` |  |  |
| `slots` | `unsigned *` |  |  |
| `ports` | `unsigned *` |  |  |
| `ctx` | `unsigned *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xhc_info`](#xhc_info) (headers/drivers/xhci.h:238).

---

<a id="bochs_vbe_set"></a>

### `bochs_vbe_set`

`function` | [arch/common/absent.c:91](../../arch/common/absent.c#L91)

```c
int bochs_vbe_set(int w, int h, int *pitch)
```

Docstring: Switch to w x h at 32 bits.

Returns 0 and the row pitch in bytes, or -1 with the previous mode restored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `pitch` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bochs_vbe_set`](#bochs_vbe_set) (headers/drivers/bochs_vbe.h:9).

---

<a id="pcm2_active"></a>

### `pcm2_active`

`function` | [arch/common/absent.c:93](../../arch/common/absent.c#L93)

```c
int pcm2_active(void)
```

**Returns:** `int`

---

<a id="pcm2_counters"></a>

### `pcm2_counters`

`function` | [arch/common/absent.c:94](../../arch/common/absent.c#L94)

```c
void pcm2_counters(pcm2_counters_t *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `pcm2_counters_t *` |  |  |

---

<a id="sb16_present"></a>

### `sb16_present`

`function` | [arch/common/absent.c:95](../../arch/common/absent.c#L95)

```c
int sb16_present(void)
```

**Returns:** `int`

---

<a id="sb16_mode_active"></a>

### `sb16_mode_active`

`function` | [arch/common/absent.c:96](../../arch/common/absent.c#L96)

```c
int sb16_mode_active(void)
```

**Returns:** `int`

---

<a id="sb16_stream_count"></a>

### `sb16_stream_count`

`function` | [arch/common/absent.c:97](../../arch/common/absent.c#L97)

```c
int sb16_stream_count(void)
```

**Returns:** `int`

---

<a id="sb16_ring_free"></a>

### `sb16_ring_free`

`function` | [arch/common/absent.c:98](../../arch/common/absent.c#L98)

```c
unsigned sb16_ring_free(void)
```

**Returns:** `unsigned`

---

<a id="sb16_counters"></a>

### `sb16_counters`

`function` | [arch/common/absent.c:99](../../arch/common/absent.c#L99)

```c
void sb16_counters(sb16_counters_t *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `sb16_counters_t *` |  |  |

---

<a id="pcspk_init"></a>

### `pcspk_init`

`function` | [arch/common/absent.c:102](../../arch/common/absent.c#L102)

```c
void pcspk_init(void)
```

========== PC speaker ==========

> **Inherited:** Documentation from [`pcspk_init`](#pcspk_init) (headers/kernel.h:938).

---

<a id="pcspk_tone"></a>

### `pcspk_tone`

`function` | [arch/common/absent.c:103](../../arch/common/absent.c#L103)

```c
void pcspk_tone(unsigned freq)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `freq` | `unsigned` |  |  |

---

<a id="pcspk_off"></a>

### `pcspk_off`

`function` | [arch/common/absent.c:104](../../arch/common/absent.c#L104)

```c
void pcspk_off(void)
```

---

<a id="pcspk_get_volume"></a>

### `pcspk_get_volume`

`function` | [arch/common/absent.c:105](../../arch/common/absent.c#L105)

```c
unsigned pcspk_get_volume(void)
```

**Returns:** `unsigned`

---

<a id="pcspk_set_volume"></a>

### `pcspk_set_volume`

`function` | [arch/common/absent.c:106](../../arch/common/absent.c#L106)

```c
void pcspk_set_volume(unsigned v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `unsigned` |  |  |

---

<a id="pcspk_set_owner"></a>

### `pcspk_set_owner`

`function` | [arch/common/absent.c:107](../../arch/common/absent.c#L107)

```c
void pcspk_set_owner(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="pcspk_release"></a>

### `pcspk_release`

`function` | [arch/common/absent.c:108](../../arch/common/absent.c#L108)

```c
void pcspk_release(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="intel_nic_init"></a>

### `intel_nic_init`

`function` | [arch/common/absent.c:110](../../arch/common/absent.c#L110)

```c
int intel_nic_init(void)
```

Docstring: Find a supported card and bring one queue each way up.

Returns 1 when ready, 0 without one or when it did not answer; idempotent.

**Returns:** `int`

> **Inherited:** Documentation from [`intel_nic_init`](#intel_nic_init) (headers/drivers/intel_nic.h:11).

---

<a id="intel_nic_send"></a>

### `intel_nic_send`

`function` | [arch/common/absent.c:111](../../arch/common/absent.c#L111)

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

---

<a id="intel_nic_poll"></a>

### `intel_nic_poll`

`function` | [arch/common/absent.c:112](../../arch/common/absent.c#L112)

```c
void intel_nic_poll(void)
```

---

<a id="intel_nic_get_mac"></a>

### `intel_nic_get_mac`

`function` | [arch/common/absent.c:113](../../arch/common/absent.c#L113)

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

`function` | [arch/common/absent.c:114](../../arch/common/absent.c#L114)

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

`function` | [arch/common/absent.c:115](../../arch/common/absent.c#L115)

```c
int intel_nic_link_up(void)
```

Docstring: 1 while a cable with something at the other end is connected.

**Returns:** `int`

> **Inherited:** Documentation from [`intel_nic_link_up`](#intel_nic_link_up) (headers/drivers/intel_nic.h:19).

---

<a id="intel_nic_describe"></a>

### `intel_nic_describe`

`function` | [arch/common/absent.c:116](../../arch/common/absent.c#L116)

```c
void intel_nic_describe(void)
```

Docstring: Print the card's line of `net`.

> **Inherited:** Documentation from [`intel_nic_describe`](#intel_nic_describe) (headers/drivers/intel_nic.h:21).

---

<a id="rtl_init"></a>

### `rtl_init`

`function` | [arch/common/absent.c:117](../../arch/common/absent.c#L117)

```c
void rtl_init(void)
```

Calibrate the clock, probe the NIC and set up the TX/RX rings.

> **Inherited:** Documentation from [`rtl_init`](#rtl_init) (headers/net/rtl8139.h:21).

---

<a id="rtl_present"></a>

### `rtl_present`

`function` | [arch/common/absent.c:118](../../arch/common/absent.c#L118)

```c
int rtl_present(void)
```

Nonzero when the rtl8139 was found and initialized.

**Returns:** `int`

> **Inherited:** Documentation from [`rtl_present`](#rtl_present) (headers/net/rtl8139.h:18).

---

<a id="rtl_send"></a>

### `rtl_send`

`function` | [arch/common/absent.c:119](../../arch/common/absent.c#L119)

```c
int rtl_send(const unsigned char *frame, unsigned len)
```

Transmit one raw Ethernet frame.

Returns 1 on success, 0 on failure (no device, frame too large for a slot, or a TX deadline expiry).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame` | `unsigned char *` |  |  |
| `len` | `unsigned` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rtl_send`](#rtl_send) (headers/net/rtl8139.h:25).

---

<a id="rtl_poll"></a>

### `rtl_poll`

`function` | [arch/common/absent.c:120](../../arch/common/absent.c#L120)

```c
void rtl_poll(void)
```

---

<a id="rtl_get_mac"></a>

### `rtl_get_mac`

`function` | [arch/common/absent.c:121](../../arch/common/absent.c#L121)

```c
void rtl_get_mac(unsigned char out[NET_ETH_ALEN])
```

Copy the NIC MAC into out (NET_ETH_ALEN bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `NET_ETH_ALEN` | `unsigned char out[ ]` |  |  |

> **Inherited:** Documentation from [`rtl_get_mac`](#rtl_get_mac) (headers/net/rtl8139.h:32).

---

<a id="rtl_iobase"></a>

### `rtl_iobase`

`function` | [arch/common/absent.c:122](../../arch/common/absent.c#L122)

```c
unsigned short rtl_iobase(void)
```

The NIC I/O base, or 0 when the device is absent.

**Returns:** `unsigned short`

> **Inherited:** Documentation from [`rtl_iobase`](#rtl_iobase) (headers/net/rtl8139.h:35).

---

<a id="rtl_counters"></a>

### `rtl_counters`

`function` | [arch/common/absent.c:123](../../arch/common/absent.c#L123)

```c
void rtl_counters(unsigned int *tx, unsigned int *rx)
```

Frame-level TX/RX counters (bytes are protocol counters in net.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tx` | `unsigned int *` |  |  |
| `rx` | `unsigned int *` |  |  |

> **Inherited:** Documentation from [`rtl_counters`](#rtl_counters) (headers/net/rtl8139.h:38).

---

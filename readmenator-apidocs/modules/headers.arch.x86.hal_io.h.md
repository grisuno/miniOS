# `headers/arch/x86/hal_io.h`

> Source: [headers/arch/x86/hal_io.h:1](../../headers/arch/x86/hal_io.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: x86 port I/O hardware abstraction contract.

## Contents

- **Functions:** [`hal_inl`](#hal_inl), [`hal_mmio_wmb`](#hal_mmio_wmb), [`hal_mmio_rmb`](#hal_mmio_rmb), [`hal_mmio_mb`](#hal_mmio_mb), [`hal_outb`](#hal_outb), [`hal_inb`](#hal_inb), [`hal_outw`](#hal_outw), [`hal_inw`](#hal_inw), [`hal_lapic_eoi`](#hal_lapic_eoi), [`hal_pic_eoi`](#hal_pic_eoi), [`hal_outb`](#hal_outb), [`hal_inb`](#hal_inb), [`hal_outw`](#hal_outw), [`hal_inw`](#hal_inw), [`hal_lapic_eoi`](#hal_lapic_eoi), [`hal_pic_eoi`](#hal_pic_eoi)
- **Macros:** [`HAL_PIC1_CMD`](#hal_pic1_cmd), [`HAL_PIC1_DATA`](#hal_pic1_data), [`HAL_PIC2_CMD`](#hal_pic2_cmd), [`HAL_PIC2_DATA`](#hal_pic2_data), [`HAL_PIC_EOI`](#hal_pic_eoi), [`HAL_PIT_CMD`](#hal_pit_cmd), [`HAL_PIT_CH0`](#hal_pit_ch0), [`HAL_LAPIC_EOI_ADDR`](#hal_lapic_eoi_addr)
- **Variables:** [`hal_io_stub_writes`](#hal_io_stub_writes), [`hal_io_stub_last_port`](#hal_io_stub_last_port), [`hal_io_stub_last_val`](#hal_io_stub_last_val), [`hal_io_stub_lapic_eois`](#hal_io_stub_lapic_eois), [`hal_io_stub_read_val`](#hal_io_stub_read_val)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_arch_x86_hal_io_h__hal_pic_eoi(["hal_pic_eoi"])
    n_headers_arch_x86_hal_io_h__hal_outb(["hal_outb"])
    n_headers_arch_x86_hal_io_h__hal_pic_eoi_163(["hal_pic_eoi"])
    n_headers_arch_x86_hal_io_h__hal_pic_eoi --> n_headers_arch_x86_hal_io_h__hal_outb
    n_headers_arch_x86_hal_io_h__hal_pic_eoi_163 --> n_headers_arch_x86_hal_io_h__hal_outb
```

## Functions

<a id="hal_inl"></a>

### `hal_inl`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:58](../../headers/arch/x86/hal_io.h#L58)

```c
static inline unsigned hal_inl(unsigned short port)
```

Docstring: 32-bit port read.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `unsigned`

---

<a id="hal_mmio_wmb"></a>

### `hal_mmio_wmb`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:65](../../headers/arch/x86/hal_io.h#L65)

```c
static inline void hal_mmio_wmb(void)
```

Docstring: Write memory barrier, orders prior stores before later stores.

---

<a id="hal_mmio_rmb"></a>

### `hal_mmio_rmb`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:70](../../headers/arch/x86/hal_io.h#L70)

```c
static inline void hal_mmio_rmb(void)
```

Docstring: Read memory barrier, orders prior loads before later loads.

---

<a id="hal_mmio_mb"></a>

### `hal_mmio_mb`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:75](../../headers/arch/x86/hal_io.h#L75)

```c
static inline void hal_mmio_mb(void)
```

Docstring: Full memory barrier, orders every prior access before later ones.

---

<a id="hal_outb"></a>

### `hal_outb`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:93](../../headers/arch/x86/hal_io.h#L93)

```c
static inline void hal_outb(unsigned short port, unsigned char val)
```

Docstring: Stub port byte write, records port and value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `val` | `unsigned char` |  |  |

*Called by:* [`mouse_hw_init`](drivers.mouse.c.md#mouse_hw_init), [`hal_pic_eoi`](#hal_pic_eoi), [`hal_pic_eoi`](#hal_pic_eoi), [`isr_dispatch`](kernel.sched.c.md#isr_dispatch)

---

<a id="hal_inb"></a>

### `hal_inb`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:100](../../headers/arch/x86/hal_io.h#L100)

```c
static inline unsigned char hal_inb(unsigned short port)
```

Docstring: Stub port byte read, returns the canned value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `unsigned char`

*Called by:* [`mouse_hw_init`](drivers.mouse.c.md#mouse_hw_init), [`isr_dispatch`](kernel.sched.c.md#isr_dispatch)

---

<a id="hal_outw"></a>

### `hal_outw`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:106](../../headers/arch/x86/hal_io.h#L106)

```c
static inline void hal_outw(unsigned short port, unsigned short val)
```

Docstring: Stub port word write, records port and low byte.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `val` | `unsigned short` |  |  |

*Called by:* [`DISPI_BPP`](arch.x86.bochs_vbe.c.md#dispi_bpp)

---

<a id="hal_inw"></a>

### `hal_inw`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:113](../../headers/arch/x86/hal_io.h#L113)

```c
static inline unsigned short hal_inw(unsigned short port)
```

Docstring: Stub port word read, returns the canned value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `unsigned short`

---

<a id="hal_lapic_eoi"></a>

### `hal_lapic_eoi`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:119](../../headers/arch/x86/hal_io.h#L119)

```c
static inline void hal_lapic_eoi(void)
```

Docstring: Stub LAPIC EOI, counts calls.

*Called by:* [`isr_dispatch`](kernel.sched.c.md#isr_dispatch)

---

<a id="hal_pic_eoi"></a>

### `hal_pic_eoi`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:124](../../headers/arch/x86/hal_io.h#L124)

```c
static inline void hal_pic_eoi(int irq)
```

Docstring: Stub PIC EOI for an IRQ line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `irq` | `int` |  |  |

*Calls:* [`hal_outb`](#hal_outb)

---

<a id="hal_outb"></a>

### `hal_outb`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:134](../../headers/arch/x86/hal_io.h#L134)

```c
static inline void hal_outb(unsigned short port, unsigned char val)
```

Docstring: Emit a port byte write.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `val` | `unsigned char` |  |  |

---

<a id="hal_inb"></a>

### `hal_inb`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:139](../../headers/arch/x86/hal_io.h#L139)

```c
static inline unsigned char hal_inb(unsigned short port)
```

Docstring: Emit a port byte read.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `unsigned char`

---

<a id="hal_outw"></a>

### `hal_outw`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:146](../../headers/arch/x86/hal_io.h#L146)

```c
static inline void hal_outw(unsigned short port, unsigned short val)
```

Docstring: Emit a port word write.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `val` | `unsigned short` |  |  |

---

<a id="hal_inw"></a>

### `hal_inw`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:151](../../headers/arch/x86/hal_io.h#L151)

```c
static inline unsigned short hal_inw(unsigned short port)
```

Docstring: Emit a port word read.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `unsigned short`

---

<a id="hal_lapic_eoi"></a>

### `hal_lapic_eoi`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:158](../../headers/arch/x86/hal_io.h#L158)

```c
static inline void hal_lapic_eoi(void)
```

Docstring: Acknowledge the local APIC after an IPI-driven tick.

---

<a id="hal_pic_eoi"></a>

### `hal_pic_eoi`

`function` `inline` `static` | [headers/arch/x86/hal_io.h:163](../../headers/arch/x86/hal_io.h#L163)

```c
static inline void hal_pic_eoi(int irq)
```

Docstring: Send end-of-interrupt for an IRQ line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `irq` | `int` |  |  |

*Calls:* [`hal_outb`](#hal_outb)

---

## Macros

<a id="hal_pic1_cmd"></a>

### `HAL_PIC1_CMD`

`macro` | [headers/arch/x86/hal_io.h:19](../../headers/arch/x86/hal_io.h#L19)

```c
#define HAL_PIC1_CMD
```

Docstring: Master PIC command port.

---

<a id="hal_pic1_data"></a>

### `HAL_PIC1_DATA`

`macro` | [headers/arch/x86/hal_io.h:21](../../headers/arch/x86/hal_io.h#L21)

```c
#define HAL_PIC1_DATA
```

Docstring: Master PIC data port.

---

<a id="hal_pic2_cmd"></a>

### `HAL_PIC2_CMD`

`macro` | [headers/arch/x86/hal_io.h:23](../../headers/arch/x86/hal_io.h#L23)

```c
#define HAL_PIC2_CMD
```

Docstring: Slave PIC command port.

---

<a id="hal_pic2_data"></a>

### `HAL_PIC2_DATA`

`macro` | [headers/arch/x86/hal_io.h:25](../../headers/arch/x86/hal_io.h#L25)

```c
#define HAL_PIC2_DATA
```

Docstring: Slave PIC data port.

---

<a id="hal_pic_eoi"></a>

### `HAL_PIC_EOI`

`macro` | [headers/arch/x86/hal_io.h:27](../../headers/arch/x86/hal_io.h#L27)

```c
#define HAL_PIC_EOI
```

Docstring: PIC end-of-interrupt command byte.

---

<a id="hal_pit_cmd"></a>

### `HAL_PIT_CMD`

`macro` | [headers/arch/x86/hal_io.h:30](../../headers/arch/x86/hal_io.h#L30)

```c
#define HAL_PIT_CMD
```

Docstring: PIT mode/command port.

---

<a id="hal_pit_ch0"></a>

### `HAL_PIT_CH0`

`macro` | [headers/arch/x86/hal_io.h:32](../../headers/arch/x86/hal_io.h#L32)

```c
#define HAL_PIT_CH0
```

Docstring: PIT channel 0 data port.

---

<a id="hal_lapic_eoi_addr"></a>

### `HAL_LAPIC_EOI_ADDR`

`macro` | [headers/arch/x86/hal_io.h:35](../../headers/arch/x86/hal_io.h#L35)

```c
#define HAL_LAPIC_EOI_ADDR
```

Docstring: Local APIC end-of-interrupt MMIO address.

---

## Variables

<a id="hal_io_stub_writes"></a>

### `hal_io_stub_writes`

`variable` `extern` | [headers/arch/x86/hal_io.h:82](../../headers/arch/x86/hal_io.h#L82)

```c
extern unsigned hal_io_stub_writes;
```

Docstring: Stub log for host tests, counts port writes.

---

<a id="hal_io_stub_last_port"></a>

### `hal_io_stub_last_port`

`variable` `extern` | [headers/arch/x86/hal_io.h:84](../../headers/arch/x86/hal_io.h#L84)

```c
extern unsigned hal_io_stub_last_port;
```

Docstring: Stub log for host tests, last port written.

---

<a id="hal_io_stub_last_val"></a>

### `hal_io_stub_last_val`

`variable` `extern` | [headers/arch/x86/hal_io.h:86](../../headers/arch/x86/hal_io.h#L86)

```c
extern unsigned hal_io_stub_last_val;
```

Docstring: Stub log for host tests, last value written.

---

<a id="hal_io_stub_lapic_eois"></a>

### `hal_io_stub_lapic_eois`

`variable` `extern` | [headers/arch/x86/hal_io.h:88](../../headers/arch/x86/hal_io.h#L88)

```c
extern unsigned hal_io_stub_lapic_eois;
```

Docstring: Stub log for host tests, counts LAPIC EOI calls.

---

<a id="hal_io_stub_read_val"></a>

### `hal_io_stub_read_val`

`variable` `extern` | [headers/arch/x86/hal_io.h:90](../../headers/arch/x86/hal_io.h#L90)

```c
extern unsigned char hal_io_stub_read_val;
```

Docstring: Canned byte returned by stub port reads.

---

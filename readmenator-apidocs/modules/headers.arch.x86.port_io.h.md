# `headers/arch/x86/port_io.h`

> Source: [headers/arch/x86/port_io.h:1](../../headers/arch/x86/port_io.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

Docstring: x86 port I/O accessors and the deadline-bounded port poll.

## Contents

- **Functions:** [`ktime_ms`](#ktime_ms), [`outb`](#outb), [`inb`](#inb), [`outw`](#outw), [`inw`](#inw), [`insw`](#insw), [`outsw`](#outsw), [`waits`](#waits)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_arch_x86_port_io_h__waits(["waits"])
    n_headers_arch_x86_port_io_h__inb(["inb"])
    n_headers_arch_x86_port_io_h__ktime_ms(["ktime_ms"])
    n_headers_arch_x86_port_io_h__waits --> n_headers_arch_x86_port_io_h__inb
    n_headers_arch_x86_port_io_h__waits --> n_headers_arch_x86_port_io_h__ktime_ms
```

## Functions

<a id="ktime_ms"></a>

### `ktime_ms`

`function` | [headers/arch/x86/port_io.h:13](../../headers/arch/x86/port_io.h#L13)

```c
unsigned long ktime_ms(void);
```

Forward: PIT-calibrated wall clock (defined in kernel/time.c); valid once pit_init has run.

Used only by the deadline polls below.

**Returns:** `unsigned long`

*Called by:* [`waits`](#waits)

---

<a id="outb"></a>

### `outb`

`function` `inline` `static` | [headers/arch/x86/port_io.h:14](../../headers/arch/x86/port_io.h#L14)

```c
static inline void outb(unsigned short port, unsigned char val)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `val` | `unsigned char` |  |  |

*Called by:* [`pcspk_init`](drivers.pcspk.c.md#pcspk_init), [`pcspk_off`](drivers.pcspk.c.md#pcspk_off), [`pcspk_tone`](drivers.pcspk.c.md#pcspk_tone), [`RTC_UPDATE_WAIT`](drivers.rtc.c.md#rtc_update_wait), [`arch_palette_read`](headers.arch.x86.platform.h.md#arch_palette_read), [`arch_palette_write`](headers.arch.x86.platform.h.md#arch_palette_write), [`arch_ram_top`](headers.arch.x86.platform.h.md#arch_ram_top), [`arch_text_cursor_move`](headers.arch.x86.platform.h.md#arch_text_cursor_move), [`arch_text_cursor_show`](headers.arch.x86.platform.h.md#arch_text_cursor_show), [`__attribute__`](kernel.c.md#__attribute__), [`acpi_reset`](kernel.acpi_hw.c.md#acpi_reset), [`platform_reboot`](kernel.acpi_hw.c.md#platform_reboot) and 3 more

---

<a id="inb"></a>

### `inb`

`function` `inline` `static` | [headers/arch/x86/port_io.h:17](../../headers/arch/x86/port_io.h#L17)

```c
static inline unsigned char inb(unsigned short port)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `unsigned char`

*Called by:* [`pcm2_irq`](drivers.pcm2.c.md#pcm2_irq), [`pcspk_init`](drivers.pcspk.c.md#pcspk_init), [`pcspk_off`](drivers.pcspk.c.md#pcspk_off), [`pcspk_tone`](drivers.pcspk.c.md#pcspk_tone), [`RTC_UPDATE_WAIT`](drivers.rtc.c.md#rtc_update_wait), [`sb16_irq`](drivers.sb16.c.md#sb16_irq), [`arch_palette_read`](headers.arch.x86.platform.h.md#arch_palette_read), [`arch_ram_top`](headers.arch.x86.platform.h.md#arch_ram_top), [`arch_text_cursor_show`](headers.arch.x86.platform.h.md#arch_text_cursor_show), [`waits`](#waits), [`platform_reboot`](kernel.acpi_hw.c.md#platform_reboot), [`serial_getc`](kernel.serial.c.md#serial_getc) and 1 more

---

<a id="outw"></a>

### `outw`

`function` `inline` `static` | [headers/arch/x86/port_io.h:22](../../headers/arch/x86/port_io.h#L22)

```c
static inline void outw(unsigned short port, unsigned short val)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `val` | `unsigned short` |  |  |

*Called by:* [`platform_poweroff`](kernel.acpi_hw.c.md#platform_poweroff)

---

<a id="inw"></a>

### `inw`

`function` `inline` `static` | [headers/arch/x86/port_io.h:25](../../headers/arch/x86/port_io.h#L25)

```c
static inline unsigned short inw(unsigned short port)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `unsigned short`

---

<a id="insw"></a>

### `insw`

`function` `inline` `static` | [headers/arch/x86/port_io.h:35](../../headers/arch/x86/port_io.h#L35)

```c
static inline void insw(unsigned short port, unsigned short *buf, unsigned count)
```

String port I/O: one instruction moves `count` words between the port and the buffer.

Under KVM every port access is a VM-exit, so a 512 B sector costs 1 exit this way instead of 256 single-word inw/outw (measured: MiniFS reads ran at ~250 KB/s before, bulk ELF loads took minutes).  `cld` pins the direction; alignment is not required.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `buf` | `unsigned short *` |  |  |
| `count` | `unsigned` |  |  |

*Called by:* [`ide_read_sectors`](drivers.ide.c.md#ide_read_sectors)

---

<a id="outsw"></a>

### `outsw`

`function` `inline` `static` | [headers/arch/x86/port_io.h:42](../../headers/arch/x86/port_io.h#L42)

```c
static inline void outsw(unsigned short port, const unsigned short *buf, unsigned count)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `buf` | `unsigned short *` |  |  |
| `count` | `unsigned` |  |  |

*Called by:* [`ide_write_sectors`](drivers.ide.c.md#ide_write_sectors)

---

<a id="waits"></a>

### `waits`

`function` | [headers/arch/x86/port_io.h:52](../../headers/arch/x86/port_io.h#L52)

```c
* and mouse_hw_init issues dozens of waits (measured 5 s of boot). This * polls the port once p...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boot` | `measured 5 s of` |  |  |

**Returns:** `* and mouse_hw_init issues dozens of`

*Calls:* [`inb`](#inb), [`ktime_ms`](#ktime_ms)

---

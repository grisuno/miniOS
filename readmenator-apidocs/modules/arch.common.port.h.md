# `arch/common/port.h`

> Source: [arch/common/port.h:1](../../arch/common/port.h#L1) | language `h` | coverage 94.1% | [API index](../index.md)

Docstring: Interfaces between the shared part of the device-tree ports (arch/common) and each port (arch/arm64, arch/riscv64).

## Contents

- **Functions:** [`port_irq`](#port_irq), [`port_tick`](#port_tick), [`port_tick_period`](#port_tick_period), [`port_timer_hz`](#port_timer_hz), [`port_rtc_seconds`](#port_rtc_seconds), [`port_firmware_stop`](#port_firmware_stop), [`port_memory_init`](#port_memory_init), [`port_mmu_on`](#port_mmu_on), [`port_ram_bytes`](#port_ram_bytes), [`port_uart_init`](#port_uart_init), [`port_tick_start`](#port_tick_start), [`port_display_init`](#port_display_init), [`port_input_init`](#port_input_init), [`port_entropy`](#port_entropy), [`port_input_poll`](#port_input_poll)
- **Macros:** [`PORT_TICK_HZ`](#port_tick_hz)
- **Variables:** [`port_fdt`](#port_fdt)

## Functions

<a id="port_irq"></a>

### `port_irq`

`function` | [arch/common/port.h:12](../../arch/common/port.h#L12)

```c
void port_irq(port_frame_t *f);
```

Docstring: Interrupt dispatch (platform.c of the port).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

---

<a id="port_tick"></a>

### `port_tick`

`function` | [arch/common/port.h:14](../../arch/common/port.h#L14)

```c
void port_tick(void);
```

Docstring: The timer interrupt's work, once per tick (clock.c).

---

<a id="port_tick_period"></a>

### `port_tick_period`

`function` | [arch/common/port.h:16](../../arch/common/port.h#L16)

```c
unsigned long port_tick_period(void);
```

Docstring: Counter steps between two ticks.

**Returns:** `unsigned long`

---

<a id="port_timer_hz"></a>

### `port_timer_hz`

`function` | [arch/common/port.h:18](../../arch/common/port.h#L18)

```c
unsigned long port_timer_hz(void);
```

Docstring: Rate of arch_cycle_counter.

**Returns:** `unsigned long`

---

<a id="port_rtc_seconds"></a>

### `port_rtc_seconds`

`function` | [arch/common/port.h:20](../../arch/common/port.h#L20)

```c
unsigned long port_rtc_seconds(void);
```

Docstring: Seconds since 1970 from the machine's clock, 0 without one.

**Returns:** `unsigned long`

*Called by:* [`rtc_read_date`](arch.common.clock.c.md#rtc_read_date), [`rtc_read_tod`](arch.common.clock.c.md#rtc_read_tod), [`wall_us_now`](arch.common.clock.c.md#wall_us_now)

---

<a id="port_firmware_stop"></a>

### `port_firmware_stop`

`function` | [arch/common/port.h:22](../../arch/common/port.h#L22)

```c
void port_firmware_stop(int restart);
```

Docstring: Ask the firmware to stop the machine or to restart it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `restart` | `int` |  |  |

*Called by:* [`platform_poweroff`](arch.common.clock.c.md#platform_poweroff), [`platform_reboot`](arch.common.clock.c.md#platform_reboot)

---

<a id="port_memory_init"></a>

### `port_memory_init`

`function` | [arch/common/port.h:28](../../arch/common/port.h#L28)

```c
int port_memory_init(const void *fdt);
```

Docstring: Find the RAM bank and build the identity map; 0 on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fdt` | `void *` |  |  |

**Returns:** `int`

*Called by:* [`port_main`](arch.common.main.c.md#port_main)

---

<a id="port_mmu_on"></a>

### `port_mmu_on`

`function` | [arch/common/port.h:29](../../arch/common/port.h#L29)

```c
void port_mmu_on(unsigned long table);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `table` | `unsigned long` |  |  |

---

<a id="port_ram_bytes"></a>

### `port_ram_bytes`

`function` | [arch/common/port.h:31](../../arch/common/port.h#L31)

```c
unsigned long port_ram_bytes(void);
```

Docstring: Size of the RAM bank the kernel runs in.

**Returns:** `unsigned long`

*Called by:* [`port_main`](arch.common.main.c.md#port_main)

---

<a id="port_uart_init"></a>

### `port_uart_init`

`function` | [arch/common/port.h:34](../../arch/common/port.h#L34)

```c
void port_uart_init(void);
```

Docstring: Locate the UART and enable it.

*Called by:* [`port_main`](arch.common.main.c.md#port_main)

---

<a id="port_tick_start"></a>

### `port_tick_start`

`function` | [arch/common/port.h:38](../../arch/common/port.h#L38)

```c
int port_tick_start(void);
```

Docstring: Start the 100 Hz tick.

Returns 0 when the machine has no interrupt controller this port drives.

**Returns:** `int`

*Called by:* [`port_main`](arch.common.main.c.md#port_main)

---

<a id="port_display_init"></a>

### `port_display_init`

`function` | [arch/common/port.h:42](../../arch/common/port.h#L42)

```c
int port_display_init(int width, int height);
```

Docstring: Allocate a framebuffer and point the emulator's ramfb at it.

Returns 0 when the machine offers none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `width` | `int` |  |  |
| `height` | `int` |  |  |

**Returns:** `int`

*Called by:* [`port_main`](arch.common.main.c.md#port_main)

---

<a id="port_input_init"></a>

### `port_input_init`

`function` | [arch/common/port.h:45](../../arch/common/port.h#L45)

```c
int port_input_init(void);
```

Docstring: Attach every virtio keyboard and pointer; returns the count.

**Returns:** `int`

*Called by:* [`port_main`](arch.common.main.c.md#port_main)

---

<a id="port_entropy"></a>

### `port_entropy`

`function` | [arch/common/port.h:48](../../arch/common/port.h#L48)

```c
int port_entropy(void *out, unsigned long len);
```

Docstring: Fill out from a hardware random source: the processor's or a virtio entropy device.

1 on success, 0 when the machine has neither.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `void *` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="port_input_poll"></a>

### `port_input_poll`

`function` | [arch/common/port.h:50](../../arch/common/port.h#L50)

```c
void port_input_poll(void);
```

Docstring: Drain pending input events; runs on the tick.

*Called by:* [`port_tick`](arch.common.clock.c.md#port_tick)

---

## Macros

<a id="port_tick_hz"></a>

### `PORT_TICK_HZ`

`macro` | [arch/common/port.h:9](../../arch/common/port.h#L9)

```c
#define PORT_TICK_HZ
```

Docstring: Timer interrupts per second.

---

## Variables

<a id="port_fdt"></a>

### `port_fdt`

`variable` `const` `extern` | [arch/common/port.h:25](../../arch/common/port.h#L25)

```c
extern const void *port_fdt;
```

Docstring: Device tree handed over by the boot loader, 0 when invalid.

---

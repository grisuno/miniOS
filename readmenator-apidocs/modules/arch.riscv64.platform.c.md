# `arch/riscv64/platform.c`

> Source: [arch/riscv64/platform.c:1](../../arch/riscv64/platform.c#L1) | language `c` | coverage 40.6% | [API index](../index.md)

Docstring: RISC-V platform: traps, SBI firmware calls, the 16550 serial

## Contents

- **Structs:** [`sbi_result_t`](#sbi_result_t)
- **Functions:** [`port_uart_init`](#port_uart_init), [`serial_init`](#serial_init), [`serial_putc`](#serial_putc), [`serial_puts`](#serial_puts), [`serial_available`](#serial_available), [`serial_getc`](#serial_getc), [`port_tick_start`](#port_tick_start), [`port_irq`](#port_irq), [`port_kernel_trap`](#port_kernel_trap), [`port_program_trap`](#port_program_trap), [`port_timer_hz`](#port_timer_hz), [`port_rtc_seconds`](#port_rtc_seconds), [`port_firmware_stop`](#port_firmware_stop)
- **Macros:** [`UART_DATA`](#uart_data), [`UART_LSR`](#uart_lsr), [`UART_LSR_RX_READY`](#uart_lsr_rx_ready), [`UART_LSR_TX_EMPTY`](#uart_lsr_tx_empty), [`UART_POLLS`](#uart_polls), [`SBI_EXT_BASE`](#sbi_ext_base), [`SBI_BASE_PROBE`](#sbi_base_probe), [`SBI_EXT_TIME`](#sbi_ext_time), [`SBI_EXT_RESET`](#sbi_ext_reset), [`SBI_RESET_SHUTDOWN`](#sbi_reset_shutdown), [`SBI_RESET_COLD`](#sbi_reset_cold), [`RTC_TIME_LOW`](#rtc_time_low), [`RTC_TIME_HIGH`](#rtc_time_high), [`NS_PER_S`](#ns_per_s), [`ALIAS_BASE`](#alias_base), [`ALIAS_BYTES`](#alias_bytes), [`REGISTERS`](#registers)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_riscv64_platform_c__serial_init(["serial_init"])
    n_arch_riscv64_platform_c__port_uart_init(["port_uart_init"])
    n_arch_riscv64_platform_c__serial_puts(["serial_puts"])
    n_arch_riscv64_platform_c__serial_putc(["serial_putc"])
    n_arch_riscv64_platform_c__serial_getc(["serial_getc"])
    n_arch_riscv64_platform_c__serial_available(["serial_available"])
    n_arch_riscv64_platform_c__port_kernel_trap(["port_kernel_trap"])
    n_arch_riscv64_platform_c__port_irq(["port_irq"])
    n_headers_fdt_h__fdt_find_compatible["fdt.fdt_find_compatible"]
    n_headers_arch_mmio_h__hal_mmio_read8["mmio.hal_mmio_read8"]
    n_headers_arch_mmio_h__hal_mmio_write8["mmio.hal_mmio_write8"]
    n_arch_common_user_h__port_user_exit["user.port_user_exit"]
    n_arch_common_user_h__port_user_owns["user.port_user_owns"]
    n_arch_riscv64_platform_c__port_program_trap(["port_program_trap"])
    n_arch_common_user_h__port_user_call["user.port_user_call"]
    n_arch_common_user_h__port_user_fault["user.port_user_fault"]
    n_arch_common_user_h__port_user_irq["user.port_user_irq"]
    n_arch_common_user_h__port_user_touch["user.port_user_touch"]
    n_arch_riscv64_platform_c__port_timer_hz(["port_timer_hz"])
    n_headers_fdt_h__fdt_first_cell["fdt.fdt_first_cell"]
    n_arch_riscv64_platform_c__port_rtc_seconds(["port_rtc_seconds"])
    n_headers_arch_mmio_h__hal_mmio_read32["mmio.hal_mmio_read32"]
    n_arch_riscv64_platform_c__serial_init --> n_arch_riscv64_platform_c__port_uart_init
    n_arch_riscv64_platform_c__serial_puts --> n_arch_riscv64_platform_c__serial_putc
    n_arch_riscv64_platform_c__serial_getc --> n_arch_riscv64_platform_c__serial_available
    n_arch_riscv64_platform_c__port_kernel_trap --> n_arch_riscv64_platform_c__port_irq
    n_arch_riscv64_platform_c__port_uart_init -.-> n_headers_fdt_h__fdt_find_compatible
    n_arch_riscv64_platform_c__serial_putc -.-> n_headers_arch_mmio_h__hal_mmio_read8
    n_arch_riscv64_platform_c__serial_putc -.-> n_headers_arch_mmio_h__hal_mmio_write8
    n_arch_riscv64_platform_c__serial_available -.-> n_headers_arch_mmio_h__hal_mmio_read8
    n_arch_riscv64_platform_c__serial_getc -.-> n_headers_arch_mmio_h__hal_mmio_read8
    n_arch_riscv64_platform_c__port_kernel_trap -.-> n_arch_common_user_h__port_user_exit
    n_arch_riscv64_platform_c__port_kernel_trap -.-> n_arch_common_user_h__port_user_owns
    n_arch_riscv64_platform_c__port_program_trap -.-> n_arch_common_user_h__port_user_call
    n_arch_riscv64_platform_c__port_program_trap -.-> n_arch_common_user_h__port_user_fault
    n_arch_riscv64_platform_c__port_program_trap -.-> n_arch_common_user_h__port_user_irq
    n_arch_riscv64_platform_c__port_program_trap -.-> n_arch_common_user_h__port_user_touch
    n_arch_riscv64_platform_c__port_timer_hz -.-> n_headers_fdt_h__fdt_first_cell
    n_arch_riscv64_platform_c__port_rtc_seconds -.-> n_headers_arch_mmio_h__hal_mmio_read32
    n_arch_riscv64_platform_c__port_rtc_seconds -.-> n_headers_fdt_h__fdt_find_compatible
```

## Structs

<a id="sbi_result_t"></a>

### `sbi_result_t`

`struct` | [arch/riscv64/platform.c:39](../../arch/riscv64/platform.c#L39)

```c
typedef struct
```

---

## Functions

<a id="port_uart_init"></a>

### `port_uart_init`

`function` | [arch/riscv64/platform.c:62](../../arch/riscv64/platform.c#L62)

```c
void port_uart_init(void)
```

Docstring: Locate the UART and enable it.

> **Inherited:** Documentation from [`port_uart_init`](#port_uart_init) (arch/common/port.h:34).

*Calls:* [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

*Called by:* [`serial_init`](#serial_init)

---

<a id="serial_init"></a>

### `serial_init`

`function` | [arch/riscv64/platform.c:68](../../arch/riscv64/platform.c#L68)

```c
void serial_init(void)
```

========== Serial console (COM1) ==========

> **Inherited:** Documentation from [`serial_init`](#serial_init) (headers/kernel.h:77).

*Calls:* [`port_uart_init`](#port_uart_init)

---

<a id="serial_putc"></a>

### `serial_putc`

`function` | [arch/riscv64/platform.c:72](../../arch/riscv64/platform.c#L72)

```c
void serial_putc(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

*Calls:* [`hal_mmio_read8`](headers.arch.mmio.h.md#hal_mmio_read8), [`hal_mmio_write8`](headers.arch.mmio.h.md#hal_mmio_write8)

*Called by:* [`serial_puts`](#serial_puts)

---

<a id="serial_puts"></a>

### `serial_puts`

`function` | [arch/riscv64/platform.c:79](../../arch/riscv64/platform.c#L79)

```c
void serial_puts(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

*Calls:* [`serial_putc`](#serial_putc)

---

<a id="serial_available"></a>

### `serial_available`

`function` | [arch/riscv64/platform.c:83](../../arch/riscv64/platform.c#L83)

```c
int serial_available(void)
```

first 'E' writer's RA/CPU

**Returns:** `int`

> **Inherited:** Documentation from [`serial_available`](#serial_available) (headers/kernel.h:83).

*Calls:* [`hal_mmio_read8`](headers.arch.mmio.h.md#hal_mmio_read8)

*Called by:* [`serial_getc`](#serial_getc)

---

<a id="serial_getc"></a>

### `serial_getc`

`function` | [arch/riscv64/platform.c:87](../../arch/riscv64/platform.c#L87)

```c
int serial_getc(void)
```

**Returns:** `int`

*Calls:* [`serial_available`](#serial_available), [`hal_mmio_read8`](headers.arch.mmio.h.md#hal_mmio_read8)

---

<a id="port_tick_start"></a>

### `port_tick_start`

`function` | [arch/riscv64/platform.c:100](../../arch/riscv64/platform.c#L100)

```c
int port_tick_start(void)
```

Docstring: Start the 100 Hz tick.

Returns 0 when the machine has no interrupt controller this port drives.

**Returns:** `int`

> **Inherited:** Documentation from [`port_tick_start`](#port_tick_start) (arch/common/port.h:38).

---

<a id="port_irq"></a>

### `port_irq`

`function` | [arch/riscv64/platform.c:121](../../arch/riscv64/platform.c#L121)

```c
void port_irq(port_frame_t *f)
```

Docstring: Interrupt dispatch (platform.c of the port).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

> **Inherited:** Documentation from [`port_irq`](#port_irq) (arch/common/port.h:12).

*Called by:* [`port_kernel_trap`](#port_kernel_trap)

---

<a id="port_kernel_trap"></a>

### `port_kernel_trap`

`function` | [arch/riscv64/platform.c:130](../../arch/riscv64/platform.c#L130)

```c
void port_kernel_trap(port_frame_t *f)
```

Docstring: Trap taken by the kernel: the tick, or an error.

An error on an address of the running program ends the program; any other is fatal.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

*Calls:* [`port_user_exit`](arch.common.user.h.md#port_user_exit), [`port_user_owns`](arch.common.user.h.md#port_user_owns), [`port_irq`](#port_irq)

---

<a id="port_program_trap"></a>

### `port_program_trap`

`function` | [arch/riscv64/platform.c:149](../../arch/riscv64/platform.c#L149)

```c
void port_program_trap(port_frame_t *f)
```

Docstring: Trap taken by a program.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

*Calls:* [`port_user_call`](arch.common.user.h.md#port_user_call), [`port_user_fault`](arch.common.user.h.md#port_user_fault), [`port_user_irq`](arch.common.user.h.md#port_user_irq), [`port_user_touch`](arch.common.user.h.md#port_user_touch)

---

<a id="port_timer_hz"></a>

### `port_timer_hz`

`function` | [arch/riscv64/platform.c:169](../../arch/riscv64/platform.c#L169)

```c
unsigned long port_timer_hz(void)
```

Docstring: Rate of arch_cycle_counter.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`port_timer_hz`](#port_timer_hz) (arch/common/port.h:18).

*Calls:* [`fdt_first_cell`](headers.fdt.h.md#fdt_first_cell)

---

<a id="port_rtc_seconds"></a>

### `port_rtc_seconds`

`function` | [arch/riscv64/platform.c:174](../../arch/riscv64/platform.c#L174)

```c
unsigned long port_rtc_seconds(void)
```

Docstring: Seconds since 1970 from the machine's clock, 0 without one.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`port_rtc_seconds`](#port_rtc_seconds) (arch/common/port.h:20).

*Calls:* [`hal_mmio_read32`](headers.arch.mmio.h.md#hal_mmio_read32), [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

---

<a id="port_firmware_stop"></a>

### `port_firmware_stop`

`function` | [arch/riscv64/platform.c:182](../../arch/riscv64/platform.c#L182)

```c
void port_firmware_stop(int restart)
```

Docstring: Ask the firmware to stop the machine or to restart it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `restart` | `int` |  |  |

> **Inherited:** Documentation from [`port_firmware_stop`](#port_firmware_stop) (arch/common/port.h:22).

---

## Macros

<a id="uart_data"></a>

### `UART_DATA`

`macro` | [arch/riscv64/platform.c:12](../../arch/riscv64/platform.c#L12)

```c
#define UART_DATA
```

---

<a id="uart_lsr"></a>

### `UART_LSR`

`macro` | [arch/riscv64/platform.c:13](../../arch/riscv64/platform.c#L13)

```c
#define UART_LSR
```

---

<a id="uart_lsr_rx_ready"></a>

### `UART_LSR_RX_READY`

`macro` | [arch/riscv64/platform.c:14](../../arch/riscv64/platform.c#L14)

```c
#define UART_LSR_RX_READY
```

---

<a id="uart_lsr_tx_empty"></a>

### `UART_LSR_TX_EMPTY`

`macro` | [arch/riscv64/platform.c:15](../../arch/riscv64/platform.c#L15)

```c
#define UART_LSR_TX_EMPTY
```

---

<a id="uart_polls"></a>

### `UART_POLLS`

`macro` | [arch/riscv64/platform.c:17](../../arch/riscv64/platform.c#L17)

```c
#define UART_POLLS
```

Docstring: Polls before a byte is dropped on a line that never drains.

---

<a id="sbi_ext_base"></a>

### `SBI_EXT_BASE`

`macro` | [arch/riscv64/platform.c:19](../../arch/riscv64/platform.c#L19)

```c
#define SBI_EXT_BASE
```

---

<a id="sbi_base_probe"></a>

### `SBI_BASE_PROBE`

`macro` | [arch/riscv64/platform.c:20](../../arch/riscv64/platform.c#L20)

```c
#define SBI_BASE_PROBE
```

---

<a id="sbi_ext_time"></a>

### `SBI_EXT_TIME`

`macro` | [arch/riscv64/platform.c:21](../../arch/riscv64/platform.c#L21)

```c
#define SBI_EXT_TIME
```

---

<a id="sbi_ext_reset"></a>

### `SBI_EXT_RESET`

`macro` | [arch/riscv64/platform.c:22](../../arch/riscv64/platform.c#L22)

```c
#define SBI_EXT_RESET
```

---

<a id="sbi_reset_shutdown"></a>

### `SBI_RESET_SHUTDOWN`

`macro` | [arch/riscv64/platform.c:23](../../arch/riscv64/platform.c#L23)

```c
#define SBI_RESET_SHUTDOWN
```

---

<a id="sbi_reset_cold"></a>

### `SBI_RESET_COLD`

`macro` | [arch/riscv64/platform.c:24](../../arch/riscv64/platform.c#L24)

```c
#define SBI_RESET_COLD
```

---

<a id="rtc_time_low"></a>

### `RTC_TIME_LOW`

`macro` | [arch/riscv64/platform.c:28](../../arch/riscv64/platform.c#L28)

```c
#define RTC_TIME_LOW
```

Docstring: Goldfish clock: nanoseconds since 1970; reading the low half latches the high one.

---

<a id="rtc_time_high"></a>

### `RTC_TIME_HIGH`

`macro` | [arch/riscv64/platform.c:29](../../arch/riscv64/platform.c#L29)

```c
#define RTC_TIME_HIGH
```

---

<a id="ns_per_s"></a>

### `NS_PER_S`

`macro` | [arch/riscv64/platform.c:30](../../arch/riscv64/platform.c#L30)

```c
#define NS_PER_S
```

---

<a id="alias_base"></a>

### `ALIAS_BASE`

`macro` | [arch/riscv64/platform.c:31](../../arch/riscv64/platform.c#L31)

```c
#define ALIAS_BASE
```

---

<a id="alias_bytes"></a>

### `ALIAS_BYTES`

`macro` | [arch/riscv64/platform.c:32](../../arch/riscv64/platform.c#L32)

```c
#define ALIAS_BYTES
```

---

<a id="registers"></a>

### `REGISTERS`

`macro` | [arch/riscv64/platform.c:34](../../arch/riscv64/platform.c#L34)

```c
#define REGISTERS
```

---

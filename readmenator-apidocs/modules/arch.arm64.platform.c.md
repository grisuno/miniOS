# `arch/arm64/platform.c`

> Source: [arch/arm64/platform.c:1](../../arch/arm64/platform.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

Docstring: AArch64 platform: PL011 serial line, GIC, the generic timer and PSCI.

Every base address comes from the device tree.

## Contents

- **Functions:** [`port_uart_init`](#port_uart_init), [`serial_init`](#serial_init), [`serial_putc`](#serial_putc), [`serial_puts`](#serial_puts), [`serial_available`](#serial_available), [`serial_getc`](#serial_getc), [`port_tick_start`](#port_tick_start), [`port_irq`](#port_irq), [`port_fault`](#port_fault), [`port_user_sync`](#port_user_sync), [`port_timer_hz`](#port_timer_hz), [`port_firmware_stop`](#port_firmware_stop), [`port_rtc_seconds`](#port_rtc_seconds)
- **Macros:** [`UART_DR`](#uart_dr), [`UART_FR`](#uart_fr), [`UART_FR_RXFE`](#uart_fr_rxfe), [`UART_FR_TXFF`](#uart_fr_txff), [`UART_POLLS`](#uart_polls), [`GICD_CTLR`](#gicd_ctlr), [`GICD_ISENABLER`](#gicd_isenabler), [`GICD_IPRIORITYR`](#gicd_ipriorityr), [`GICC_CTLR`](#gicc_ctlr), [`GICC_PMR`](#gicc_pmr), [`GICC_IAR`](#gicc_iar), [`GICC_EOIR`](#gicc_eoir), [`GICD_V3_ENABLE_G1NS`](#gicd_v3_enable_g1ns), [`GICR_WAKER`](#gicr_waker), [`GICR_WAKER_SLEEP`](#gicr_waker_sleep), [`GICR_WAKER_ASLEEP`](#gicr_waker_asleep), [`GICR_SGI`](#gicr_sgi), [`GICR_IGROUPR0`](#gicr_igroupr0), [`GICR_ISENABLER0`](#gicr_isenabler0), [`GICR_IPRIORITYR`](#gicr_ipriorityr), [`GIC_WAKE_TMO_MS`](#gic_wake_tmo_ms), [`GIC_SPURIOUS`](#gic_spurious), [`GIC_PRIORITY`](#gic_priority), [`TIMER_INTID`](#timer_intid), [`EC_DATA_ABORT_EL1`](#ec_data_abort_el1), [`EC_SVC`](#ec_svc), [`EC_INSN_ABORT`](#ec_insn_abort), [`EC_DATA_ABORT`](#ec_data_abort), [`ESR_WNR`](#esr_wnr), [`PSCI_SYSTEM_OFF`](#psci_system_off), [`PSCI_SYSTEM_RESET`](#psci_system_reset)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_arm64_platform_c__serial_init(["serial_init"])
    n_arch_arm64_platform_c__port_uart_init(["port_uart_init"])
    n_arch_arm64_platform_c__serial_puts(["serial_puts"])
    n_arch_arm64_platform_c__serial_putc(["serial_putc"])
    n_arch_arm64_platform_c__serial_getc(["serial_getc"])
    n_arch_arm64_platform_c__serial_available(["serial_available"])
    n_headers_fdt_h__fdt_find_compatible["fdt.fdt_find_compatible"]
    n_arch_arm64_platform_c__port_fault(["port_fault"])
    n_arch_common_user_h__port_user_exit["user.port_user_exit"]
    n_arch_common_user_h__port_user_owns["user.port_user_owns"]
    n_arch_arm64_platform_c__port_user_sync(["port_user_sync"])
    n_arch_common_user_h__port_user_call["user.port_user_call"]
    n_arch_common_user_h__port_user_fault["user.port_user_fault"]
    n_arch_common_user_h__port_user_touch["user.port_user_touch"]
    n_arch_arm64_platform_c__port_rtc_seconds(["port_rtc_seconds"])
    n_headers_arch_mmio_h__hal_mmio_read32["mmio.hal_mmio_read32"]
    n_arch_arm64_platform_c__serial_init --> n_arch_arm64_platform_c__port_uart_init
    n_arch_arm64_platform_c__serial_puts --> n_arch_arm64_platform_c__serial_putc
    n_arch_arm64_platform_c__serial_getc --> n_arch_arm64_platform_c__serial_available
    n_arch_arm64_platform_c__port_uart_init -.-> n_headers_fdt_h__fdt_find_compatible
    n_arch_arm64_platform_c__port_fault -.-> n_arch_common_user_h__port_user_exit
    n_arch_arm64_platform_c__port_fault -.-> n_arch_common_user_h__port_user_owns
    n_arch_arm64_platform_c__port_user_sync -.-> n_arch_common_user_h__port_user_call
    n_arch_arm64_platform_c__port_user_sync -.-> n_arch_common_user_h__port_user_fault
    n_arch_arm64_platform_c__port_user_sync -.-> n_arch_common_user_h__port_user_touch
    n_arch_arm64_platform_c__port_rtc_seconds -.-> n_headers_arch_mmio_h__hal_mmio_read32
    n_arch_arm64_platform_c__port_rtc_seconds -.-> n_headers_fdt_h__fdt_find_compatible
```

## Functions

<a id="port_uart_init"></a>

### `port_uart_init`

`function` | [arch/arm64/platform.c:66](../../arch/arm64/platform.c#L66)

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

`function` | [arch/arm64/platform.c:72](../../arch/arm64/platform.c#L72)

```c
void serial_init(void)
```

========== Serial console (COM1) ==========

> **Inherited:** Documentation from [`serial_init`](#serial_init) (headers/kernel.h:77).

*Calls:* [`port_uart_init`](#port_uart_init)

---

<a id="serial_putc"></a>

### `serial_putc`

`function` | [arch/arm64/platform.c:76](../../arch/arm64/platform.c#L76)

```c
void serial_putc(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

*Called by:* [`serial_puts`](#serial_puts)

---

<a id="serial_puts"></a>

### `serial_puts`

`function` | [arch/arm64/platform.c:83](../../arch/arm64/platform.c#L83)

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

`function` | [arch/arm64/platform.c:87](../../arch/arm64/platform.c#L87)

```c
int serial_available(void)
```

first 'E' writer's RA/CPU

**Returns:** `int`

> **Inherited:** Documentation from [`serial_available`](#serial_available) (headers/kernel.h:83).

*Called by:* [`serial_getc`](#serial_getc)

---

<a id="serial_getc"></a>

### `serial_getc`

`function` | [arch/arm64/platform.c:91](../../arch/arm64/platform.c#L91)

```c
int serial_getc(void)
```

**Returns:** `int`

*Calls:* [`serial_available`](#serial_available)

---

<a id="port_tick_start"></a>

### `port_tick_start`

`function` | [arch/arm64/platform.c:154](../../arch/arm64/platform.c#L154)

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

`function` | [arch/arm64/platform.c:161](../../arch/arm64/platform.c#L161)

```c
void port_irq(port_frame_t *f)
```

Docstring: Interrupt dispatch (platform.c of the port).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

> **Inherited:** Documentation from [`port_irq`](#port_irq) (arch/common/port.h:12).

---

<a id="port_fault"></a>

### `port_fault`

`function` | [arch/arm64/platform.c:178](../../arch/arm64/platform.c#L178)

```c
void port_fault(port_frame_t *f, unsigned long esr, unsigned long far)
```

Docstring: Fatal exception: report on the serial line and stop.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `esr` | `unsigned long` |  |  |
| `far` | `unsigned long` |  |  |

*Calls:* [`port_user_exit`](arch.common.user.h.md#port_user_exit), [`port_user_owns`](arch.common.user.h.md#port_user_owns)

---

<a id="port_user_sync"></a>

### `port_user_sync`

`function` | [arch/arm64/platform.c:193](../../arch/arm64/platform.c#L193)

```c
void port_user_sync(port_frame_t *f, unsigned long esr, unsigned long far)
```

Docstring: System call, first touch of a page, or an error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `esr` | `unsigned long` |  |  |
| `far` | `unsigned long` |  |  |

*Calls:* [`port_user_call`](arch.common.user.h.md#port_user_call), [`port_user_fault`](arch.common.user.h.md#port_user_fault), [`port_user_touch`](arch.common.user.h.md#port_user_touch)

---

<a id="port_timer_hz"></a>

### `port_timer_hz`

`function` | [arch/arm64/platform.c:201](../../arch/arm64/platform.c#L201)

```c
unsigned long port_timer_hz(void)
```

Docstring: Rate of arch_cycle_counter.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`port_timer_hz`](#port_timer_hz) (arch/common/port.h:18).

---

<a id="port_firmware_stop"></a>

### `port_firmware_stop`

`function` | [arch/arm64/platform.c:207](../../arch/arm64/platform.c#L207)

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

<a id="port_rtc_seconds"></a>

### `port_rtc_seconds`

`function` | [arch/arm64/platform.c:216](../../arch/arm64/platform.c#L216)

```c
unsigned long port_rtc_seconds(void)
```

Docstring: Seconds since 1970 from the PL031 clock, 0 without one.

**Returns:** `unsigned long`

*Calls:* [`hal_mmio_read32`](headers.arch.mmio.h.md#hal_mmio_read32), [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

---

## Macros

<a id="uart_dr"></a>

### `UART_DR`

`macro` | [arch/arm64/platform.c:11](../../arch/arm64/platform.c#L11)

```c
#define UART_DR
```

---

<a id="uart_fr"></a>

### `UART_FR`

`macro` | [arch/arm64/platform.c:12](../../arch/arm64/platform.c#L12)

```c
#define UART_FR
```

---

<a id="uart_fr_rxfe"></a>

### `UART_FR_RXFE`

`macro` | [arch/arm64/platform.c:13](../../arch/arm64/platform.c#L13)

```c
#define UART_FR_RXFE
```

---

<a id="uart_fr_txff"></a>

### `UART_FR_TXFF`

`macro` | [arch/arm64/platform.c:14](../../arch/arm64/platform.c#L14)

```c
#define UART_FR_TXFF
```

---

<a id="uart_polls"></a>

### `UART_POLLS`

`macro` | [arch/arm64/platform.c:16](../../arch/arm64/platform.c#L16)

```c
#define UART_POLLS
```

Docstring: Polls before a byte is dropped on a line that never drains.

---

<a id="gicd_ctlr"></a>

### `GICD_CTLR`

`macro` | [arch/arm64/platform.c:18](../../arch/arm64/platform.c#L18)

```c
#define GICD_CTLR
```

---

<a id="gicd_isenabler"></a>

### `GICD_ISENABLER`

`macro` | [arch/arm64/platform.c:19](../../arch/arm64/platform.c#L19)

```c
#define GICD_ISENABLER
```

---

<a id="gicd_ipriorityr"></a>

### `GICD_IPRIORITYR`

`macro` | [arch/arm64/platform.c:20](../../arch/arm64/platform.c#L20)

```c
#define GICD_IPRIORITYR
```

---

<a id="gicc_ctlr"></a>

### `GICC_CTLR`

`macro` | [arch/arm64/platform.c:21](../../arch/arm64/platform.c#L21)

```c
#define GICC_CTLR
```

---

<a id="gicc_pmr"></a>

### `GICC_PMR`

`macro` | [arch/arm64/platform.c:22](../../arch/arm64/platform.c#L22)

```c
#define GICC_PMR
```

---

<a id="gicc_iar"></a>

### `GICC_IAR`

`macro` | [arch/arm64/platform.c:23](../../arch/arm64/platform.c#L23)

```c
#define GICC_IAR
```

---

<a id="gicc_eoir"></a>

### `GICC_EOIR`

`macro` | [arch/arm64/platform.c:24](../../arch/arm64/platform.c#L24)

```c
#define GICC_EOIR
```

---

<a id="gicd_v3_enable_g1ns"></a>

### `GICD_V3_ENABLE_G1NS`

`macro` | [arch/arm64/platform.c:25](../../arch/arm64/platform.c#L25)

```c
#define GICD_V3_ENABLE_G1NS
```

---

<a id="gicr_waker"></a>

### `GICR_WAKER`

`macro` | [arch/arm64/platform.c:26](../../arch/arm64/platform.c#L26)

```c
#define GICR_WAKER
```

---

<a id="gicr_waker_sleep"></a>

### `GICR_WAKER_SLEEP`

`macro` | [arch/arm64/platform.c:27](../../arch/arm64/platform.c#L27)

```c
#define GICR_WAKER_SLEEP
```

---

<a id="gicr_waker_asleep"></a>

### `GICR_WAKER_ASLEEP`

`macro` | [arch/arm64/platform.c:28](../../arch/arm64/platform.c#L28)

```c
#define GICR_WAKER_ASLEEP
```

---

<a id="gicr_sgi"></a>

### `GICR_SGI`

`macro` | [arch/arm64/platform.c:30](../../arch/arm64/platform.c#L30)

```c
#define GICR_SGI
```

Docstring: Second 64 KB frame of a redistributor: private interrupts.

---

<a id="gicr_igroupr0"></a>

### `GICR_IGROUPR0`

`macro` | [arch/arm64/platform.c:31](../../arch/arm64/platform.c#L31)

```c
#define GICR_IGROUPR0
```

---

<a id="gicr_isenabler0"></a>

### `GICR_ISENABLER0`

`macro` | [arch/arm64/platform.c:32](../../arch/arm64/platform.c#L32)

```c
#define GICR_ISENABLER0
```

---

<a id="gicr_ipriorityr"></a>

### `GICR_IPRIORITYR`

`macro` | [arch/arm64/platform.c:33](../../arch/arm64/platform.c#L33)

```c
#define GICR_IPRIORITYR
```

---

<a id="gic_wake_tmo_ms"></a>

### `GIC_WAKE_TMO_MS`

`macro` | [arch/arm64/platform.c:34](../../arch/arm64/platform.c#L34)

```c
#define GIC_WAKE_TMO_MS
```

---

<a id="gic_spurious"></a>

### `GIC_SPURIOUS`

`macro` | [arch/arm64/platform.c:35](../../arch/arm64/platform.c#L35)

```c
#define GIC_SPURIOUS
```

---

<a id="gic_priority"></a>

### `GIC_PRIORITY`

`macro` | [arch/arm64/platform.c:36](../../arch/arm64/platform.c#L36)

```c
#define GIC_PRIORITY
```

---

<a id="timer_intid"></a>

### `TIMER_INTID`

`macro` | [arch/arm64/platform.c:39](../../arch/arm64/platform.c#L39)

```c
#define TIMER_INTID
```

Docstring: Private interrupt of the virtual timer, fixed by the Arm base system architecture.

---

<a id="ec_data_abort_el1"></a>

### `EC_DATA_ABORT_EL1`

`macro` | [arch/arm64/platform.c:41](../../arch/arm64/platform.c#L41)

```c
#define EC_DATA_ABORT_EL1
```

Docstring: Exception class of a data abort taken in the kernel.

---

<a id="ec_svc"></a>

### `EC_SVC`

`macro` | [arch/arm64/platform.c:42](../../arch/arm64/platform.c#L42)

```c
#define EC_SVC
```

---

<a id="ec_insn_abort"></a>

### `EC_INSN_ABORT`

`macro` | [arch/arm64/platform.c:43](../../arch/arm64/platform.c#L43)

```c
#define EC_INSN_ABORT
```

---

<a id="ec_data_abort"></a>

### `EC_DATA_ABORT`

`macro` | [arch/arm64/platform.c:44](../../arch/arm64/platform.c#L44)

```c
#define EC_DATA_ABORT
```

---

<a id="esr_wnr"></a>

### `ESR_WNR`

`macro` | [arch/arm64/platform.c:45](../../arch/arm64/platform.c#L45)

```c
#define ESR_WNR
```

---

<a id="psci_system_off"></a>

### `PSCI_SYSTEM_OFF`

`macro` | [arch/arm64/platform.c:47](../../arch/arm64/platform.c#L47)

```c
#define PSCI_SYSTEM_OFF
```

---

<a id="psci_system_reset"></a>

### `PSCI_SYSTEM_RESET`

`macro` | [arch/arm64/platform.c:48](../../arch/arm64/platform.c#L48)

```c
#define PSCI_SYSTEM_RESET
```

---

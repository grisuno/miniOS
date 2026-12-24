# `arch/arm64/platform.c`

> Source: [arch/arm64/platform.c:1](../../arch/arm64/platform.c#L1) | language `c` | coverage 31.7% | [API index](../index.md)

Docstring: AArch64 platform: memory map, PL011 serial line, GICv2, the generic timer and PSCI.

Every base address comes from the device tree.

## Contents

- **Functions:** [`arch_ram_top`](#arch_ram_top), [`arm64_ram_bytes`](#arm64_ram_bytes), [`arm64_memory_init`](#arm64_memory_init), [`arm64_uart_init`](#arm64_uart_init), [`serial_init`](#serial_init), [`serial_putc`](#serial_putc), [`serial_puts`](#serial_puts), [`serial_available`](#serial_available), [`serial_getc`](#serial_getc), [`arm64_tick_start`](#arm64_tick_start), [`arm64_irq`](#arm64_irq), [`arm64_fault`](#arm64_fault), [`ktime_ms`](#ktime_ms), [`ktime_us`](#ktime_us), [`arm64_psci`](#arm64_psci), [`rtc_read_tod`](#rtc_read_tod), [`rtc_read_date`](#rtc_read_date), [`wall_us_now`](#wall_us_now), [`platform_poweroff`](#platform_poweroff), [`platform_reboot`](#platform_reboot)
- **Macros:** [`GB`](#gb), [`MB2`](#mb2), [`TABLE_ENTRIES`](#table_entries), [`MAP_GB`](#map_gb), [`PTE_BLOCK`](#pte_block), [`PTE_TABLE`](#pte_table), [`PTE_ATTR`](#pte_attr), [`PTE_RO`](#pte_ro), [`PTE_INNER_SHARED`](#pte_inner_shared), [`PTE_ACCESSED`](#pte_accessed), [`PTE_NOEXEC`](#pte_noexec), [`PTE_NORMAL`](#pte_normal), [`PTE_DEVICE`](#pte_device), [`UART_DR`](#uart_dr), [`UART_FR`](#uart_fr), [`UART_FR_RXFE`](#uart_fr_rxfe), [`UART_FR_TXFF`](#uart_fr_txff), [`UART_POLLS`](#uart_polls), [`GICD_CTLR`](#gicd_ctlr), [`GICD_ISENABLER`](#gicd_isenabler), [`GICD_IPRIORITYR`](#gicd_ipriorityr), [`GICC_CTLR`](#gicc_ctlr), [`GICC_PMR`](#gicc_pmr), [`GICC_IAR`](#gicc_iar), [`GICC_EOIR`](#gicc_eoir), [`GICD_V3_ENABLE_G1NS`](#gicd_v3_enable_g1ns), [`GICR_WAKER`](#gicr_waker), [`GICR_WAKER_SLEEP`](#gicr_waker_sleep), [`GICR_WAKER_ASLEEP`](#gicr_waker_asleep), [`GICR_SGI`](#gicr_sgi), [`GICR_IGROUPR0`](#gicr_igroupr0), [`GICR_ISENABLER0`](#gicr_isenabler0), [`GICR_IPRIORITYR`](#gicr_ipriorityr), [`GIC_WAKE_TMO_MS`](#gic_wake_tmo_ms), [`GIC_SPURIOUS`](#gic_spurious), [`GIC_PRIORITY`](#gic_priority), [`TIMER_INTID`](#timer_intid), [`TICK_HZ`](#tick_hz), [`EC_DATA_ABORT_EL1`](#ec_data_abort_el1)
- **Variables:** [`arm64_image_start`](#arm64_image_start)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_arm64_platform_c__serial_init(["serial_init"])
    n_arch_arm64_platform_c__arm64_uart_init(["arm64_uart_init"])
    n_arch_arm64_platform_c__serial_puts(["serial_puts"])
    n_arch_arm64_platform_c__serial_putc(["serial_putc"])
    n_arch_arm64_platform_c__serial_getc(["serial_getc"])
    n_arch_arm64_platform_c__serial_available(["serial_available"])
    n_arch_arm64_platform_c__arm64_tick_start(["arm64_tick_start"])
    n_arch_arm64_platform_c__ktime_ms(["ktime_ms"])
    n_arch_arm64_platform_c__wall_us_now(["wall_us_now"])
    n_arch_arm64_platform_c__ktime_us(["ktime_us"])
    n_arch_arm64_platform_c__platform_poweroff(["platform_poweroff"])
    n_arch_arm64_platform_c__arm64_psci(["arm64_psci"])
    n_arch_arm64_platform_c__platform_reboot(["platform_reboot"])
    n_arch_arm64_platform_c__arm64_memory_init(["arm64_memory_init"])
    n_arch_arm64_user_h__arm64_user_tables["user.arm64_user_tables"]
    n_headers_fdt_h__fdt_find_memory["fdt.fdt_find_memory"]
    n_headers_fdt_h__fdt_find_compatible["fdt.fdt_find_compatible"]
    n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax["cpu_ops.arch_cpu_relax"]
    n_arch_arm64_platform_c__arm64_fault(["arm64_fault"])
    n_arch_arm64_user_h__arm64_user_exit["user.arm64_user_exit"]
    n_arch_arm64_user_h__arm64_user_owns["user.arm64_user_owns"]
    n_headers_ktime_h__ktime_us_from_delta["ktime.ktime_us_from_delta"]
    n_arch_arm64_platform_c__rtc_read_date(["rtc_read_date"])
    n_headers_rtc_h__rtc_civil_from_days["rtc.rtc_civil_from_days"]
    n_arch_arm64_platform_c__serial_init --> n_arch_arm64_platform_c__arm64_uart_init
    n_arch_arm64_platform_c__serial_puts --> n_arch_arm64_platform_c__serial_putc
    n_arch_arm64_platform_c__serial_getc --> n_arch_arm64_platform_c__serial_available
    n_arch_arm64_platform_c__arm64_tick_start --> n_arch_arm64_platform_c__ktime_ms
    n_arch_arm64_platform_c__wall_us_now --> n_arch_arm64_platform_c__ktime_ms
    n_arch_arm64_platform_c__wall_us_now --> n_arch_arm64_platform_c__ktime_us
    n_arch_arm64_platform_c__platform_poweroff --> n_arch_arm64_platform_c__arm64_psci
    n_arch_arm64_platform_c__platform_reboot --> n_arch_arm64_platform_c__arm64_psci
    n_arch_arm64_platform_c__arm64_memory_init -.-> n_arch_arm64_user_h__arm64_user_tables
    n_arch_arm64_platform_c__arm64_memory_init -.-> n_headers_fdt_h__fdt_find_memory
    n_arch_arm64_platform_c__arm64_uart_init -.-> n_headers_fdt_h__fdt_find_compatible
    n_arch_arm64_platform_c__serial_putc -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
    n_arch_arm64_platform_c__arm64_fault -.-> n_arch_arm64_user_h__arm64_user_exit
    n_arch_arm64_platform_c__arm64_fault -.-> n_arch_arm64_user_h__arm64_user_owns
    n_arch_arm64_platform_c__ktime_us -.-> n_headers_ktime_h__ktime_us_from_delta
    n_arch_arm64_platform_c__rtc_read_date -.-> n_headers_rtc_h__rtc_civil_from_days
```

## Functions

<a id="arch_ram_top"></a>

### `arch_ram_top`

`function` | [arch/arm64/platform.c:76](../../arch/arm64/platform.c#L76)

```c
unsigned long arch_ram_top(void)
```

Docstring: End of the RAM bank the kernel runs in (platform.c).

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`arch_ram_top`](#arch_ram_top) (headers/arch/arm64/platform.h:24).

---

<a id="arm64_ram_bytes"></a>

### `arm64_ram_bytes`

`function` | [arch/arm64/platform.c:80](../../arch/arm64/platform.c#L80)

```c
unsigned long arm64_ram_bytes(void)
```

Docstring: Size of the RAM bank the kernel runs in.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`arm64_ram_bytes`](#arm64_ram_bytes) (arch/arm64/arm64.h:27).

---

<a id="arm64_memory_init"></a>

### `arm64_memory_init`

`function` | [arch/arm64/platform.c:84](../../arch/arm64/platform.c#L84)

```c
int arm64_memory_init(const void *fdt)
```

Docstring: Find the RAM bank and build the identity map; 0 on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fdt` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_memory_init`](#arm64_memory_init) (arch/arm64/arm64.h:24).

*Calls:* [`arm64_user_tables`](arch.arm64.user.h.md#arm64_user_tables), [`fdt_find_memory`](headers.fdt.h.md#fdt_find_memory)

---

<a id="arm64_uart_init"></a>

### `arm64_uart_init`

`function` | [arch/arm64/platform.c:122](../../arch/arm64/platform.c#L122)

```c
void arm64_uart_init(void)
```

Docstring: Locate the UART and enable it.

> **Inherited:** Documentation from [`arm64_uart_init`](#arm64_uart_init) (arch/arm64/arm64.h:30).

*Calls:* [`fdt_find_compatible`](headers.fdt.h.md#fdt_find_compatible)

*Called by:* [`serial_init`](#serial_init)

---

<a id="serial_init"></a>

### `serial_init`

`function` | [arch/arm64/platform.c:128](../../arch/arm64/platform.c#L128)

```c
void serial_init(void)
```

========== Serial console (COM1) ==========

> **Inherited:** Documentation from [`serial_init`](#serial_init) (headers/kernel.h:77).

*Calls:* [`arm64_uart_init`](#arm64_uart_init)

---

<a id="serial_putc"></a>

### `serial_putc`

`function` | [arch/arm64/platform.c:132](../../arch/arm64/platform.c#L132)

```c
void serial_putc(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

*Calls:* [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

*Called by:* [`serial_puts`](#serial_puts)

---

<a id="serial_puts"></a>

### `serial_puts`

`function` | [arch/arm64/platform.c:139](../../arch/arm64/platform.c#L139)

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

`function` | [arch/arm64/platform.c:143](../../arch/arm64/platform.c#L143)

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

`function` | [arch/arm64/platform.c:147](../../arch/arm64/platform.c#L147)

```c
int serial_getc(void)
```

**Returns:** `int`

*Calls:* [`serial_available`](#serial_available)

---

<a id="arm64_tick_start"></a>

### `arm64_tick_start`

`function` | [arch/arm64/platform.c:210](../../arch/arm64/platform.c#L210)

```c
int arm64_tick_start(void)
```

Docstring: Locate the interrupt controller and start the 100 Hz tick.

Returns 0 when the machine has no controller this port drives.

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_tick_start`](#arm64_tick_start) (arch/arm64/arm64.h:34).

*Calls:* [`ktime_ms`](#ktime_ms)

---

<a id="arm64_irq"></a>

### `arm64_irq`

`function` | [arch/arm64/platform.c:218](../../arch/arm64/platform.c#L218)

```c
void arm64_irq(arm64_frame_t *f)
```

Docstring: Interrupt dispatch (platform.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |

> **Inherited:** Documentation from [`arm64_irq`](#arm64_irq) (arch/arm64/arm64.h:13).

---

<a id="arm64_fault"></a>

### `arm64_fault`

`function` | [arch/arm64/platform.c:236](../../arch/arm64/platform.c#L236)

```c
void arm64_fault(arm64_frame_t *f, unsigned long esr, unsigned long far)
```

Docstring: Fatal exception: report on the serial line and stop.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |
| `esr` | `unsigned long` |  |  |
| `far` | `unsigned long` |  |  |

*Calls:* [`arm64_user_exit`](arch.arm64.user.h.md#arm64_user_exit), [`arm64_user_owns`](arch.arm64.user.h.md#arm64_user_owns)

---

<a id="ktime_ms"></a>

### `ktime_ms`

`function` | [arch/arm64/platform.c:256](../../arch/arm64/platform.c#L256)

```c
unsigned long ktime_ms(void)
```

Forward: PIT-calibrated wall clock (defined in kernel/time.c); valid once pit_init has run.

Used only by the deadline polls below.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`ktime_ms`](#ktime_ms) (headers/arch/x86/port_io.h:13).

*Called by:* [`arm64_tick_start`](#arm64_tick_start), [`wall_us_now`](#wall_us_now)

---

<a id="ktime_us"></a>

### `ktime_us`

`function` | [arch/arm64/platform.c:261](../../arch/arm64/platform.c#L261)

```c
unsigned long ktime_us(void)
```

**Returns:** `unsigned long`

*Calls:* [`ktime_us_from_delta`](headers.ktime.h.md#ktime_us_from_delta)

*Called by:* [`wall_us_now`](#wall_us_now)

---

<a id="arm64_psci"></a>

### `arm64_psci`

`function` | [arch/arm64/platform.c:266](../../arch/arm64/platform.c#L266)

```c
void arm64_psci(unsigned long function)
```

Docstring: Stop or restart the machine through PSCI.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `function` | `unsigned long` |  |  |

> **Inherited:** Documentation from [`arm64_psci`](#arm64_psci) (arch/arm64/arm64.h:49).

*Called by:* [`platform_poweroff`](#platform_poweroff), [`platform_reboot`](#platform_reboot)

---

<a id="rtc_read_tod"></a>

### `rtc_read_tod`

`function` | [arch/arm64/platform.c:281](../../arch/arm64/platform.c#L281)

```c
int rtc_read_tod(int *hour, int *min, int *sec)
```

========== RTC time-of-day ==========

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hour` | `int *` |  |  |
| `min` | `int *` |  |  |
| `sec` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rtc_read_tod`](#rtc_read_tod) (headers/kernel.h:906).

---

<a id="rtc_read_date"></a>

### `rtc_read_date`

`function` | [arch/arm64/platform.c:290](../../arch/arm64/platform.c#L290)

```c
int rtc_read_date(int *year, int *mon, int *day)
```

Calendar date from the CMOS RTC (registers 0x07-0x09).

Full year (CMOS carries two digits; 0..99 maps to 2000..2099). Fail-closed like the time reader: impossible month/day (including Feb 29 on a non-leap year) or a clock that never stops updating returns 0 and writes nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `year` | `int *` |  |  |
| `mon` | `int *` |  |  |
| `day` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rtc_read_date`](#rtc_read_date) (headers/rtc.h:11).

*Calls:* [`rtc_civil_from_days`](headers.rtc.h.md#rtc_civil_from_days)

---

<a id="wall_us_now"></a>

### `wall_us_now`

`function` | [arch/arm64/platform.c:297](../../arch/arm64/platform.c#L297)

```c
unsigned long wall_us_now(void)
```

**Returns:** `unsigned long`

*Calls:* [`ktime_ms`](#ktime_ms), [`ktime_us`](#ktime_us)

---

<a id="platform_poweroff"></a>

### `platform_poweroff`

`function` | [arch/arm64/platform.c:303](../../arch/arm64/platform.c#L303)

```c
void platform_poweroff(void)
```

*Calls:* [`arm64_psci`](#arm64_psci)

---

<a id="platform_reboot"></a>

### `platform_reboot`

`function` | [arch/arm64/platform.c:308](../../arch/arm64/platform.c#L308)

```c
void platform_reboot(void)
```

*Calls:* [`arm64_psci`](#arm64_psci)

---

## Macros

<a id="gb"></a>

### `GB`

`macro` | [arch/arm64/platform.c:12](../../arch/arm64/platform.c#L12)

```c
#define GB
```

---

<a id="mb2"></a>

### `MB2`

`macro` | [arch/arm64/platform.c:13](../../arch/arm64/platform.c#L13)

```c
#define MB2
```

---

<a id="table_entries"></a>

### `TABLE_ENTRIES`

`macro` | [arch/arm64/platform.c:14](../../arch/arm64/platform.c#L14)

```c
#define TABLE_ENTRIES
```

---

<a id="map_gb"></a>

### `MAP_GB`

`macro` | [arch/arm64/platform.c:16](../../arch/arm64/platform.c#L16)

```c
#define MAP_GB
```

Docstring: Gigabytes the identity map covers (39-bit addresses).

---

<a id="pte_block"></a>

### `PTE_BLOCK`

`macro` | [arch/arm64/platform.c:18](../../arch/arm64/platform.c#L18)

```c
#define PTE_BLOCK
```

---

<a id="pte_table"></a>

### `PTE_TABLE`

`macro` | [arch/arm64/platform.c:19](../../arch/arm64/platform.c#L19)

```c
#define PTE_TABLE
```

---

<a id="pte_attr"></a>

### `PTE_ATTR`

`macro` | [arch/arm64/platform.c:20](../../arch/arm64/platform.c#L20)

```c
#define PTE_ATTR(i)
```

---

<a id="pte_ro"></a>

### `PTE_RO`

`macro` | [arch/arm64/platform.c:21](../../arch/arm64/platform.c#L21)

```c
#define PTE_RO
```

---

<a id="pte_inner_shared"></a>

### `PTE_INNER_SHARED`

`macro` | [arch/arm64/platform.c:22](../../arch/arm64/platform.c#L22)

```c
#define PTE_INNER_SHARED
```

---

<a id="pte_accessed"></a>

### `PTE_ACCESSED`

`macro` | [arch/arm64/platform.c:23](../../arch/arm64/platform.c#L23)

```c
#define PTE_ACCESSED
```

---

<a id="pte_noexec"></a>

### `PTE_NOEXEC`

`macro` | [arch/arm64/platform.c:24](../../arch/arm64/platform.c#L24)

```c
#define PTE_NOEXEC
```

---

<a id="pte_normal"></a>

### `PTE_NORMAL`

`macro` | [arch/arm64/platform.c:25](../../arch/arm64/platform.c#L25)

```c
#define PTE_NORMAL
```

---

<a id="pte_device"></a>

### `PTE_DEVICE`

`macro` | [arch/arm64/platform.c:26](../../arch/arm64/platform.c#L26)

```c
#define PTE_DEVICE
```

---

<a id="uart_dr"></a>

### `UART_DR`

`macro` | [arch/arm64/platform.c:28](../../arch/arm64/platform.c#L28)

```c
#define UART_DR
```

---

<a id="uart_fr"></a>

### `UART_FR`

`macro` | [arch/arm64/platform.c:29](../../arch/arm64/platform.c#L29)

```c
#define UART_FR
```

---

<a id="uart_fr_rxfe"></a>

### `UART_FR_RXFE`

`macro` | [arch/arm64/platform.c:30](../../arch/arm64/platform.c#L30)

```c
#define UART_FR_RXFE
```

---

<a id="uart_fr_txff"></a>

### `UART_FR_TXFF`

`macro` | [arch/arm64/platform.c:31](../../arch/arm64/platform.c#L31)

```c
#define UART_FR_TXFF
```

---

<a id="uart_polls"></a>

### `UART_POLLS`

`macro` | [arch/arm64/platform.c:33](../../arch/arm64/platform.c#L33)

```c
#define UART_POLLS
```

Docstring: Polls before a byte is dropped on a line that never drains.

---

<a id="gicd_ctlr"></a>

### `GICD_CTLR`

`macro` | [arch/arm64/platform.c:35](../../arch/arm64/platform.c#L35)

```c
#define GICD_CTLR
```

---

<a id="gicd_isenabler"></a>

### `GICD_ISENABLER`

`macro` | [arch/arm64/platform.c:36](../../arch/arm64/platform.c#L36)

```c
#define GICD_ISENABLER
```

---

<a id="gicd_ipriorityr"></a>

### `GICD_IPRIORITYR`

`macro` | [arch/arm64/platform.c:37](../../arch/arm64/platform.c#L37)

```c
#define GICD_IPRIORITYR
```

---

<a id="gicc_ctlr"></a>

### `GICC_CTLR`

`macro` | [arch/arm64/platform.c:38](../../arch/arm64/platform.c#L38)

```c
#define GICC_CTLR
```

---

<a id="gicc_pmr"></a>

### `GICC_PMR`

`macro` | [arch/arm64/platform.c:39](../../arch/arm64/platform.c#L39)

```c
#define GICC_PMR
```

---

<a id="gicc_iar"></a>

### `GICC_IAR`

`macro` | [arch/arm64/platform.c:40](../../arch/arm64/platform.c#L40)

```c
#define GICC_IAR
```

---

<a id="gicc_eoir"></a>

### `GICC_EOIR`

`macro` | [arch/arm64/platform.c:41](../../arch/arm64/platform.c#L41)

```c
#define GICC_EOIR
```

---

<a id="gicd_v3_enable_g1ns"></a>

### `GICD_V3_ENABLE_G1NS`

`macro` | [arch/arm64/platform.c:42](../../arch/arm64/platform.c#L42)

```c
#define GICD_V3_ENABLE_G1NS
```

---

<a id="gicr_waker"></a>

### `GICR_WAKER`

`macro` | [arch/arm64/platform.c:43](../../arch/arm64/platform.c#L43)

```c
#define GICR_WAKER
```

---

<a id="gicr_waker_sleep"></a>

### `GICR_WAKER_SLEEP`

`macro` | [arch/arm64/platform.c:44](../../arch/arm64/platform.c#L44)

```c
#define GICR_WAKER_SLEEP
```

---

<a id="gicr_waker_asleep"></a>

### `GICR_WAKER_ASLEEP`

`macro` | [arch/arm64/platform.c:45](../../arch/arm64/platform.c#L45)

```c
#define GICR_WAKER_ASLEEP
```

---

<a id="gicr_sgi"></a>

### `GICR_SGI`

`macro` | [arch/arm64/platform.c:47](../../arch/arm64/platform.c#L47)

```c
#define GICR_SGI
```

Docstring: Second 64 KB frame of a redistributor: private interrupts.

---

<a id="gicr_igroupr0"></a>

### `GICR_IGROUPR0`

`macro` | [arch/arm64/platform.c:48](../../arch/arm64/platform.c#L48)

```c
#define GICR_IGROUPR0
```

---

<a id="gicr_isenabler0"></a>

### `GICR_ISENABLER0`

`macro` | [arch/arm64/platform.c:49](../../arch/arm64/platform.c#L49)

```c
#define GICR_ISENABLER0
```

---

<a id="gicr_ipriorityr"></a>

### `GICR_IPRIORITYR`

`macro` | [arch/arm64/platform.c:50](../../arch/arm64/platform.c#L50)

```c
#define GICR_IPRIORITYR
```

---

<a id="gic_wake_tmo_ms"></a>

### `GIC_WAKE_TMO_MS`

`macro` | [arch/arm64/platform.c:51](../../arch/arm64/platform.c#L51)

```c
#define GIC_WAKE_TMO_MS
```

---

<a id="gic_spurious"></a>

### `GIC_SPURIOUS`

`macro` | [arch/arm64/platform.c:52](../../arch/arm64/platform.c#L52)

```c
#define GIC_SPURIOUS
```

---

<a id="gic_priority"></a>

### `GIC_PRIORITY`

`macro` | [arch/arm64/platform.c:53](../../arch/arm64/platform.c#L53)

```c
#define GIC_PRIORITY
```

---

<a id="timer_intid"></a>

### `TIMER_INTID`

`macro` | [arch/arm64/platform.c:56](../../arch/arm64/platform.c#L56)

```c
#define TIMER_INTID
```

Docstring: Private interrupt of the virtual timer, fixed by the Arm base system architecture.

---

<a id="tick_hz"></a>

### `TICK_HZ`

`macro` | [arch/arm64/platform.c:57](../../arch/arm64/platform.c#L57)

```c
#define TICK_HZ
```

---

<a id="ec_data_abort_el1"></a>

### `EC_DATA_ABORT_EL1`

`macro` | [arch/arm64/platform.c:59](../../arch/arm64/platform.c#L59)

```c
#define EC_DATA_ABORT_EL1
```

Docstring: Exception class of a data abort taken in the kernel.

---

## Variables

<a id="arm64_image_start"></a>

### `arm64_image_start`

`variable` `extern` | [arch/arm64/platform.c:61](../../arch/arm64/platform.c#L61)

```c
extern char arm64_text_end[], arm64_image_start[];
```

---

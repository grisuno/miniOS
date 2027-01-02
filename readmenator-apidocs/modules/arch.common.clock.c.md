# `arch/common/clock.c`

> Source: [arch/common/clock.c:1](../../arch/common/clock.c#L1) | language `c` | coverage 63.6% | [API index](../index.md)

Docstring: Time on a device-tree machine: a free-running counter whose rate port_timer_hz reports, and the wall clock port_rtc_seconds reads.

## Contents

- **Functions:** [`port_tick_period`](#port_tick_period), [`ktime_ms`](#ktime_ms), [`ktime_us`](#ktime_us), [`port_tick`](#port_tick), [`rtc_read_tod`](#rtc_read_tod), [`rtc_read_date`](#rtc_read_date), [`wall_us_now`](#wall_us_now), [`platform_poweroff`](#platform_poweroff), [`platform_reboot`](#platform_reboot)
- **Macros:** [`MIN_TIMER_HZ`](#min_timer_hz)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_common_clock_c__wall_us_now(["wall_us_now"])
    n_arch_common_clock_c__ktime_ms(["ktime_ms"])
    n_arch_common_clock_c__ktime_us(["ktime_us"])
    n_headers_ktime_h__ktime_us_from_delta["ktime.ktime_us_from_delta"]
    n_arch_common_clock_c__port_tick(["port_tick"])
    n_arch_common_port_h__port_input_poll["port.port_input_poll"]
    n_arch_common_clock_c__rtc_read_tod(["rtc_read_tod"])
    n_arch_common_port_h__port_rtc_seconds["port.port_rtc_seconds"]
    n_arch_common_clock_c__rtc_read_date(["rtc_read_date"])
    n_headers_rtc_h__rtc_civil_from_days["rtc.rtc_civil_from_days"]
    n_arch_common_clock_c__platform_poweroff(["platform_poweroff"])
    n_arch_common_port_h__port_firmware_stop["port.port_firmware_stop"]
    n_arch_common_clock_c__platform_reboot(["platform_reboot"])
    n_arch_common_clock_c__wall_us_now --> n_arch_common_clock_c__ktime_ms
    n_arch_common_clock_c__wall_us_now --> n_arch_common_clock_c__ktime_us
    n_arch_common_clock_c__ktime_us -.-> n_headers_ktime_h__ktime_us_from_delta
    n_arch_common_clock_c__port_tick -.-> n_arch_common_port_h__port_input_poll
    n_arch_common_clock_c__rtc_read_tod -.-> n_arch_common_port_h__port_rtc_seconds
    n_arch_common_clock_c__rtc_read_date -.-> n_arch_common_port_h__port_rtc_seconds
    n_arch_common_clock_c__rtc_read_date -.-> n_headers_rtc_h__rtc_civil_from_days
    n_arch_common_clock_c__wall_us_now -.-> n_arch_common_port_h__port_rtc_seconds
    n_arch_common_clock_c__platform_poweroff -.-> n_arch_common_port_h__port_firmware_stop
    n_arch_common_clock_c__platform_reboot -.-> n_arch_common_port_h__port_firmware_stop
```

## Functions

<a id="port_tick_period"></a>

### `port_tick_period`

`function` | [arch/common/clock.c:21](../../arch/common/clock.c#L21)

```c
unsigned long port_tick_period(void)
```

Docstring: Counter steps between two ticks.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`port_tick_period`](#port_tick_period) (arch/common/port.h:16).

---

<a id="ktime_ms"></a>

### `ktime_ms`

`function` | [arch/common/clock.c:26](../../arch/common/clock.c#L26)

```c
unsigned long ktime_ms(void)
```

Forward: PIT-calibrated wall clock (defined in kernel/time.c); valid once pit_init has run.

Used only by the deadline polls below.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`ktime_ms`](#ktime_ms) (headers/arch/x86/port_io.h:13).

*Called by:* [`wall_us_now`](#wall_us_now)

---

<a id="ktime_us"></a>

### `ktime_us`

`function` | [arch/common/clock.c:31](../../arch/common/clock.c#L31)

```c
unsigned long ktime_us(void)
```

**Returns:** `unsigned long`

*Calls:* [`ktime_us_from_delta`](headers.ktime.h.md#ktime_us_from_delta)

*Called by:* [`wall_us_now`](#wall_us_now)

---

<a id="port_tick"></a>

### `port_tick`

`function` | [arch/common/clock.c:36](../../arch/common/clock.c#L36)

```c
void port_tick(void)
```

Docstring: The timer interrupt's work, once per tick (clock.c).

> **Inherited:** Documentation from [`port_tick`](#port_tick) (arch/common/port.h:14).

*Calls:* [`port_input_poll`](arch.common.port.h.md#port_input_poll)

---

<a id="rtc_read_tod"></a>

### `rtc_read_tod`

`function` | [arch/common/clock.c:44](../../arch/common/clock.c#L44)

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

> **Inherited:** Documentation from [`rtc_read_tod`](#rtc_read_tod) (headers/kernel.h:947).

*Calls:* [`port_rtc_seconds`](arch.common.port.h.md#port_rtc_seconds)

---

<a id="rtc_read_date"></a>

### `rtc_read_date`

`function` | [arch/common/clock.c:53](../../arch/common/clock.c#L53)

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

*Calls:* [`port_rtc_seconds`](arch.common.port.h.md#port_rtc_seconds), [`rtc_civil_from_days`](headers.rtc.h.md#rtc_civil_from_days)

---

<a id="wall_us_now"></a>

### `wall_us_now`

`function` | [arch/common/clock.c:60](../../arch/common/clock.c#L60)

```c
unsigned long wall_us_now(void)
```

**Returns:** `unsigned long`

*Calls:* [`ktime_ms`](#ktime_ms), [`ktime_us`](#ktime_us), [`port_rtc_seconds`](arch.common.port.h.md#port_rtc_seconds)

---

<a id="platform_poweroff"></a>

### `platform_poweroff`

`function` | [arch/common/clock.c:66](../../arch/common/clock.c#L66)

```c
void platform_poweroff(void)
```

*Calls:* [`port_firmware_stop`](arch.common.port.h.md#port_firmware_stop)

---

<a id="platform_reboot"></a>

### `platform_reboot`

`function` | [arch/common/clock.c:71](../../arch/common/clock.c#L71)

```c
void platform_reboot(void)
```

*Calls:* [`port_firmware_stop`](arch.common.port.h.md#port_firmware_stop)

---

## Macros

<a id="min_timer_hz"></a>

### `MIN_TIMER_HZ`

`macro` | [arch/common/clock.c:10](../../arch/common/clock.c#L10)

```c
#define MIN_TIMER_HZ
```

Docstring: Slowest counter accepted: one step per millisecond.

---

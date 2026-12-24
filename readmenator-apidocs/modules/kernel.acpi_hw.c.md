# `kernel/acpi_hw.c`

> Source: [kernel/acpi_hw.c:1](../../kernel/acpi_hw.c#L1) | language `c` | coverage 17.9% | [API index](../index.md)

Docstring: ACPI platform glue (contract in headers/acpi_hw.h).

## Contents

- **Structs:** [`acpi_window_t`](#acpi_window_t)
- **Functions:** [`map`](#map), [`acpi_init`](#acpi_init), [`acpi_platform`](#acpi_platform), [`acpi_poweroff`](#acpi_poweroff), [`acpi_reset`](#acpi_reset), [`platform_poweroff`](#platform_poweroff), [`platform_reboot`](#platform_reboot), [`__attribute__`](#__attribute__), [`acpi_report`](#acpi_report)
- **Macros:** [`ACPI_IDENTITY_LIMIT`](#acpi_identity_limit), [`ACPI_PAGE_MASK`](#acpi_page_mask), [`ACPI_WINDOW_BYTES`](#acpi_window_bytes), [`ACPI_MAX_WINDOWS`](#acpi_max_windows), [`ACPI_ENABLE_WAIT_MS`](#acpi_enable_wait_ms), [`ACPI_SLEEP_WAIT_MS`](#acpi_sleep_wait_ms), [`ACPI_RESET_WAIT_MS`](#acpi_reset_wait_ms), [`ACPI_PORT_MAX`](#acpi_port_max), [`PCI_RESET_PORT`](#pci_reset_port), [`PCI_RESET_SOFT`](#pci_reset_soft), [`PCI_RESET_HARD`](#pci_reset_hard), [`KBC_STATUS_PORT`](#kbc_status_port), [`KBC_STATUS_IBF`](#kbc_status_ibf), [`KBC_CMD_PULSE_RESET`](#kbc_cmd_pulse_reset), [`KBC_DRAIN_SPINS`](#kbc_drain_spins), [`QEMU_PM1A_CNT_PORT`](#qemu_pm1a_cnt_port), [`QEMU_SLP_EN_S5`](#qemu_slp_en_s5)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_acpi_hw_c__acpi_poweroff(["acpi_poweroff"])
    n_kernel_acpi_hw_c__acpi_platform(["acpi_platform"])
    n_kernel_acpi_hw_c__acpi_reset(["acpi_reset"])
    n_kernel_acpi_hw_c__platform_poweroff(["platform_poweroff"])
    n_kernel_acpi_hw_c__platform_reboot(["platform_reboot"])
    n_kernel_acpi_hw_c__acpi_report(["acpi_report"])
    n_headers_arch_x86_port_io_h__outb["port_io.outb"]
    n_headers_arch_x86_port_io_h__outw["port_io.outw"]
    n_headers_arch_x86_port_io_h__inb["port_io.inb"]
    n_kernel_acpi_hw_c__acpi_poweroff --> n_kernel_acpi_hw_c__acpi_platform
    n_kernel_acpi_hw_c__acpi_reset --> n_kernel_acpi_hw_c__acpi_platform
    n_kernel_acpi_hw_c__platform_poweroff --> n_kernel_acpi_hw_c__acpi_poweroff
    n_kernel_acpi_hw_c__platform_reboot --> n_kernel_acpi_hw_c__acpi_reset
    n_kernel_acpi_hw_c__acpi_report --> n_kernel_acpi_hw_c__acpi_platform
    n_kernel_acpi_hw_c__acpi_reset -.-> n_headers_arch_x86_port_io_h__outb
    n_kernel_acpi_hw_c__platform_poweroff -.-> n_headers_arch_x86_port_io_h__outw
    n_kernel_acpi_hw_c__platform_reboot -.-> n_headers_arch_x86_port_io_h__inb
    n_kernel_acpi_hw_c__platform_reboot -.-> n_headers_arch_x86_port_io_h__outb
```

## Structs

<a id="acpi_window_t"></a>

### `acpi_window_t`

`struct` | [kernel/acpi_hw.c:39](../../kernel/acpi_hw.c#L39)

```c
typedef struct
```

Docstring: One cached device window onto firmware memory above the identity limit.

Windows are permanent (kmm_map_device has no unmap), so a pointer the view handed out stays valid.

---

## Functions

<a id="map"></a>

### `map`

`function` | [kernel/acpi_hw.c:16](../../kernel/acpi_hw.c#L16)

```c
* identity map (PDPT slot 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `slot` | `PDPT 0` |  |  |

**Returns:** `* identity`

---

<a id="acpi_init"></a>

### `acpi_init`

`function` | [kernel/acpi_hw.c:116](../../kernel/acpi_hw.c#L116)

```c
int acpi_init(void)
```

**Returns:** `int`

---

<a id="acpi_platform"></a>

### `acpi_platform`

`function` `const` | [kernel/acpi_hw.c:129](../../kernel/acpi_hw.c#L129)

```c
const acpi_info_t *acpi_platform(void)
```

**Returns:** `acpi_info_t *`

*Called by:* [`acpi_poweroff`](#acpi_poweroff), [`acpi_report`](#acpi_report), [`acpi_reset`](#acpi_reset)

---

<a id="acpi_poweroff"></a>

### `acpi_poweroff`

`function` | [kernel/acpi_hw.c:164](../../kernel/acpi_hw.c#L164)

```c
int acpi_poweroff(void)
```

**Returns:** `int`

*Calls:* [`acpi_platform`](#acpi_platform)

*Called by:* [`platform_poweroff`](#platform_poweroff)

---

<a id="acpi_reset"></a>

### `acpi_reset`

`function` | [kernel/acpi_hw.c:178](../../kernel/acpi_hw.c#L178)

```c
int acpi_reset(void)
```

**Returns:** `int`

*Calls:* [`outb`](headers.arch.x86.port_io.h.md#outb), [`acpi_platform`](#acpi_platform)

*Called by:* [`platform_reboot`](#platform_reboot)

---

<a id="platform_poweroff"></a>

### `platform_poweroff`

`function` | [kernel/acpi_hw.c:195](../../kernel/acpi_hw.c#L195)

```c
void platform_poweroff(void)
```

*Calls:* [`outw`](headers.arch.x86.port_io.h.md#outw), [`acpi_poweroff`](#acpi_poweroff)

---

<a id="platform_reboot"></a>

### `platform_reboot`

`function` | [kernel/acpi_hw.c:203](../../kernel/acpi_hw.c#L203)

```c
void platform_reboot(void)
```

*Calls:* [`inb`](headers.arch.x86.port_io.h.md#inb), [`outb`](headers.arch.x86.port_io.h.md#outb), [`acpi_reset`](#acpi_reset)

---

<a id="__attribute__"></a>

### `__attribute__`

`function` | [kernel/acpi_hw.c:216](../../kernel/acpi_hw.c#L216)

```c
struct __attribute__((packed))
```

Exported IDTR for APs to load during SMP bring-up.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `packed` |  |  |  |

> **Inherited:** Documentation from [`__attribute__`](#__attribute__) (headers/sched.h:413).

---

<a id="acpi_report"></a>

### `acpi_report`

`function` | [kernel/acpi_hw.c:223](../../kernel/acpi_hw.c#L223)

```c
void acpi_report(void)
```

Docstring: Print the parsed platform description (shell `acpi`).

*Calls:* [`acpi_platform`](#acpi_platform)

---

## Macros

<a id="acpi_identity_limit"></a>

### `ACPI_IDENTITY_LIMIT`

`macro` | [kernel/acpi_hw.c:17](../../kernel/acpi_hw.c#L17)

```c
#define ACPI_IDENTITY_LIMIT
```

Docstring: Physical addresses below this are reachable through the boot identity map (PDPT slot 0); anything above goes through a device window.

---

<a id="acpi_page_mask"></a>

### `ACPI_PAGE_MASK`

`macro` | [kernel/acpi_hw.c:18](../../kernel/acpi_hw.c#L18)

```c
#define ACPI_PAGE_MASK
```

---

<a id="acpi_window_bytes"></a>

### `ACPI_WINDOW_BYTES`

`macro` | [kernel/acpi_hw.c:19](../../kernel/acpi_hw.c#L19)

```c
#define ACPI_WINDOW_BYTES
```

---

<a id="acpi_max_windows"></a>

### `ACPI_MAX_WINDOWS`

`macro` | [kernel/acpi_hw.c:20](../../kernel/acpi_hw.c#L20)

```c
#define ACPI_MAX_WINDOWS
```

---

<a id="acpi_enable_wait_ms"></a>

### `ACPI_ENABLE_WAIT_MS`

`macro` | [kernel/acpi_hw.c:21](../../kernel/acpi_hw.c#L21)

```c
#define ACPI_ENABLE_WAIT_MS
```

---

<a id="acpi_sleep_wait_ms"></a>

### `ACPI_SLEEP_WAIT_MS`

`macro` | [kernel/acpi_hw.c:22](../../kernel/acpi_hw.c#L22)

```c
#define ACPI_SLEEP_WAIT_MS
```

---

<a id="acpi_reset_wait_ms"></a>

### `ACPI_RESET_WAIT_MS`

`macro` | [kernel/acpi_hw.c:23](../../kernel/acpi_hw.c#L23)

```c
#define ACPI_RESET_WAIT_MS
```

---

<a id="acpi_port_max"></a>

### `ACPI_PORT_MAX`

`macro` | [kernel/acpi_hw.c:24](../../kernel/acpi_hw.c#L24)

```c
#define ACPI_PORT_MAX
```

---

<a id="pci_reset_port"></a>

### `PCI_RESET_PORT`

`macro` | [kernel/acpi_hw.c:26](../../kernel/acpi_hw.c#L26)

```c
#define PCI_RESET_PORT
```

---

<a id="pci_reset_soft"></a>

### `PCI_RESET_SOFT`

`macro` | [kernel/acpi_hw.c:27](../../kernel/acpi_hw.c#L27)

```c
#define PCI_RESET_SOFT
```

---

<a id="pci_reset_hard"></a>

### `PCI_RESET_HARD`

`macro` | [kernel/acpi_hw.c:28](../../kernel/acpi_hw.c#L28)

```c
#define PCI_RESET_HARD
```

---

<a id="kbc_status_port"></a>

### `KBC_STATUS_PORT`

`macro` | [kernel/acpi_hw.c:29](../../kernel/acpi_hw.c#L29)

```c
#define KBC_STATUS_PORT
```

---

<a id="kbc_status_ibf"></a>

### `KBC_STATUS_IBF`

`macro` | [kernel/acpi_hw.c:30](../../kernel/acpi_hw.c#L30)

```c
#define KBC_STATUS_IBF
```

---

<a id="kbc_cmd_pulse_reset"></a>

### `KBC_CMD_PULSE_RESET`

`macro` | [kernel/acpi_hw.c:31](../../kernel/acpi_hw.c#L31)

```c
#define KBC_CMD_PULSE_RESET
```

---

<a id="kbc_drain_spins"></a>

### `KBC_DRAIN_SPINS`

`macro` | [kernel/acpi_hw.c:32](../../kernel/acpi_hw.c#L32)

```c
#define KBC_DRAIN_SPINS
```

---

<a id="qemu_pm1a_cnt_port"></a>

### `QEMU_PM1A_CNT_PORT`

`macro` | [kernel/acpi_hw.c:33](../../kernel/acpi_hw.c#L33)

```c
#define QEMU_PM1A_CNT_PORT
```

---

<a id="qemu_slp_en_s5"></a>

### `QEMU_SLP_EN_S5`

`macro` | [kernel/acpi_hw.c:34](../../kernel/acpi_hw.c#L34)

```c
#define QEMU_SLP_EN_S5
```

---

# `arch/arm64/arm64.h`

> Source: [arch/arm64/arm64.h:1](../../arch/arm64/arm64.h#L1) | language `h` | coverage 80.0% | [API index](../index.md)

Docstring: Interfaces between the files of the AArch64 port.

## Contents

- **Structs:** [`arm64_frame_t`](#arm64_frame_t)
- **Functions:** [`arm64_irq`](#arm64_irq), [`arm64_memory_init`](#arm64_memory_init), [`arm64_mmu_on`](#arm64_mmu_on), [`arm64_ram_bytes`](#arm64_ram_bytes), [`arm64_uart_init`](#arm64_uart_init), [`arm64_tick_start`](#arm64_tick_start), [`arm64_display_init`](#arm64_display_init), [`arm64_input_init`](#arm64_input_init), [`arm64_entropy`](#arm64_entropy), [`arm64_input_poll`](#arm64_input_poll), [`arm64_psci`](#arm64_psci)
- **Macros:** [`PSCI_SYSTEM_OFF`](#psci_system_off), [`PSCI_SYSTEM_RESET`](#psci_system_reset)
- **Variables:** [`arm64_fdt`](#arm64_fdt), [`arm64_entry_level`](#arm64_entry_level)

## Structs

<a id="arm64_frame_t"></a>

### `arm64_frame_t`

`struct` | [arch/arm64/arm64.h:6](../../arch/arm64/arm64.h#L6)

```c
typedef struct
```

Docstring: Registers saved by the vectors (start.S SAVE_FRAME).

---

## Functions

<a id="arm64_irq"></a>

### `arm64_irq`

`function` | [arch/arm64/arm64.h:13](../../arch/arm64/arm64.h#L13)

```c
void arm64_irq(arm64_frame_t *f);
```

Docstring: Interrupt dispatch (platform.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |

---

<a id="arm64_memory_init"></a>

### `arm64_memory_init`

`function` | [arch/arm64/arm64.h:24](../../arch/arm64/arm64.h#L24)

```c
int arm64_memory_init(const void *fdt);
```

Docstring: Find the RAM bank and build the identity map; 0 on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fdt` | `void *` |  |  |

**Returns:** `int`

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main)

---

<a id="arm64_mmu_on"></a>

### `arm64_mmu_on`

`function` | [arch/arm64/arm64.h:25](../../arch/arm64/arm64.h#L25)

```c
void arm64_mmu_on(unsigned long table);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `table` | `unsigned long` |  |  |

---

<a id="arm64_ram_bytes"></a>

### `arm64_ram_bytes`

`function` | [arch/arm64/arm64.h:27](../../arch/arm64/arm64.h#L27)

```c
unsigned long arm64_ram_bytes(void);
```

Docstring: Size of the RAM bank the kernel runs in.

**Returns:** `unsigned long`

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main)

---

<a id="arm64_uart_init"></a>

### `arm64_uart_init`

`function` | [arch/arm64/arm64.h:30](../../arch/arm64/arm64.h#L30)

```c
void arm64_uart_init(void);
```

Docstring: Locate the UART and enable it.

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main)

---

<a id="arm64_tick_start"></a>

### `arm64_tick_start`

`function` | [arch/arm64/arm64.h:34](../../arch/arm64/arm64.h#L34)

```c
int arm64_tick_start(void);
```

Docstring: Locate the interrupt controller and start the 100 Hz tick.

Returns 0 when the machine has no controller this port drives.

**Returns:** `int`

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main)

---

<a id="arm64_display_init"></a>

### `arm64_display_init`

`function` | [arch/arm64/arm64.h:38](../../arch/arm64/arm64.h#L38)

```c
int arm64_display_init(int width, int height);
```

Docstring: Allocate a framebuffer and point the emulator's ramfb at it.

Returns 0 when the machine offers none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `width` | `int` |  |  |
| `height` | `int` |  |  |

**Returns:** `int`

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main)

---

<a id="arm64_input_init"></a>

### `arm64_input_init`

`function` | [arch/arm64/arm64.h:41](../../arch/arm64/arm64.h#L41)

```c
int arm64_input_init(void);
```

Docstring: Attach every virtio keyboard and pointer; returns the count.

**Returns:** `int`

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main)

---

<a id="arm64_entropy"></a>

### `arm64_entropy`

`function` | [arch/arm64/arm64.h:44](../../arch/arm64/arm64.h#L44)

```c
int arm64_entropy(void *out, unsigned long len);
```

Docstring: Fill out from a hardware random source: the RNDR register or a virtio entropy device.

1 on success, 0 when the machine has neither.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `void *` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="arm64_input_poll"></a>

### `arm64_input_poll`

`function` | [arch/arm64/arm64.h:46](../../arch/arm64/arm64.h#L46)

```c
void arm64_input_poll(void);
```

Docstring: Drain pending input events; runs on the tick.

---

<a id="arm64_psci"></a>

### `arm64_psci`

`function` | [arch/arm64/arm64.h:49](../../arch/arm64/arm64.h#L49)

```c
void arm64_psci(unsigned long function);
```

Docstring: Stop or restart the machine through PSCI.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `function` | `unsigned long` |  |  |

---

## Macros

<a id="psci_system_off"></a>

### `PSCI_SYSTEM_OFF`

`macro` | [arch/arm64/arm64.h:50](../../arch/arm64/arm64.h#L50)

```c
#define PSCI_SYSTEM_OFF
```

---

<a id="psci_system_reset"></a>

### `PSCI_SYSTEM_RESET`

`macro` | [arch/arm64/arm64.h:51](../../arch/arm64/arm64.h#L51)

```c
#define PSCI_SYSTEM_RESET
```

---

## Variables

<a id="arm64_fdt"></a>

### `arm64_fdt`

`variable` `const` `extern` | [arch/arm64/arm64.h:16](../../arch/arm64/arm64.h#L16)

```c
extern const void *arm64_fdt;
```

Docstring: Device tree handed over by the boot loader, 0 when invalid.

---

<a id="arm64_entry_level"></a>

### `arm64_entry_level`

`variable` `extern` | [arch/arm64/arm64.h:21](../../arch/arm64/arm64.h#L21)

```c
extern unsigned long arm64_entry_level;
```

Docstring: Exception level the loader entered at: 2 means the kernel owns the hypervisor level and firmware calls go to EL3 (SMC), 1 that a hypervisor answers them (HVC).

---

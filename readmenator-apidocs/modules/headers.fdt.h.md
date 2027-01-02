# `headers/fdt.h`

> Source: [headers/fdt.h:1](../../headers/fdt.h#L1) | language `h` | coverage 85.7% | [API index](../index.md)

Docstring: Flattened device tree reader (drivers/fdt.c).

## Contents

- **Functions:** [`dependencies`](#dependencies), [`fdt_find_compatible`](#fdt_find_compatible), [`fdt_find_memory`](#fdt_find_memory), [`fdt_first_cell`](#fdt_first_cell), [`fdt_bootargs`](#fdt_bootargs)
- **Macros:** [`FDT_MAX_BYTES`](#fdt_max_bytes)

## Functions

<a id="dependencies"></a>

### `dependencies`

`function` | [headers/fdt.h:7](../../headers/fdt.h#L7)

```c
* dependencies (host test: make test-fdt). */ #ifndef FDT_H #define FDT_H /** Docstring: Largest blob accepted. */ #define FDT_MAX_BYTES (2u * 1024u * 1024u) /** Docstring: Validate the header. Return
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fdt` | `host test: make test-` |  |  |

**Returns:** `*`

---

<a id="fdt_find_compatible"></a>

### `fdt_find_compatible`

`function` | [headers/fdt.h:22](../../headers/fdt.h#L22)

```c
int fdt_find_compatible(const void *blob, const char *compatible, unsigned nth, unsigned reg_index, unsigned long *base, unsigned long *size);
```

Docstring: Region reg_index of the nth node whose "compatible" list holds the given string.

Returns 1 and fills base and size, 0 when there is no such node or region.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `void *` |  |  |
| `compatible` | `char *` |  |  |
| `nth` | `unsigned` |  |  |
| `reg_index` | `unsigned` |  |  |
| `base` | `unsigned long *` |  |  |
| `size` | `unsigned long *` |  |  |

**Returns:** `int`

*Called by:* [`port_rtc_seconds`](arch.arm64.platform.c.md#port_rtc_seconds), [`port_uart_init`](arch.arm64.platform.c.md#port_uart_init), [`RNG_TRIES`](arch.common.devices.c.md#rng_tries), [`port_display_init`](arch.common.devices.c.md#port_display_init), [`port_input_init`](arch.common.devices.c.md#port_input_init), [`vblk_init`](arch.common.devices.c.md#vblk_init), [`vnet_init`](arch.common.net_mmio.c.md#vnet_init), [`port_rtc_seconds`](arch.riscv64.platform.c.md#port_rtc_seconds), [`port_uart_init`](arch.riscv64.platform.c.md#port_uart_init)

---

<a id="fdt_find_memory"></a>

### `fdt_find_memory`

`function` | [headers/fdt.h:26](../../headers/fdt.h#L26)

```c
int fdt_find_memory(const void *blob, unsigned reg_index, unsigned long *base, unsigned long *size);
```

Docstring: Region reg_index of the first node with device_type "memory".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `void *` |  |  |
| `reg_index` | `unsigned` |  |  |
| `base` | `unsigned long *` |  |  |
| `size` | `unsigned long *` |  |  |

**Returns:** `int`

*Called by:* [`port_memory_init`](arch.common.memory.c.md#port_memory_init)

---

<a id="fdt_first_cell"></a>

### `fdt_first_cell`

`function` | [headers/fdt.h:31](../../headers/fdt.h#L31)

```c
int fdt_first_cell(const void *blob, const char *name, unsigned *value);
```

Docstring: The first property of this name anywhere in the tree that is one 32-bit number.

Returns 1 and fills value, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `void *` |  |  |
| `name` | `char *` |  |  |
| `value` | `unsigned *` |  |  |

**Returns:** `int`

*Called by:* [`port_timer_hz`](arch.riscv64.platform.c.md#port_timer_hz)

---

<a id="fdt_bootargs"></a>

### `fdt_bootargs`

`function` | [headers/fdt.h:35](../../headers/fdt.h#L35)

```c
unsigned fdt_bootargs(const void *blob, char *out, unsigned cap);
```

Docstring: Copy /chosen/bootargs, always terminated.

Returns its length, 0 when absent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `void *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `unsigned` |  |  |

**Returns:** `unsigned`

---

## Macros

<a id="fdt_max_bytes"></a>

### `FDT_MAX_BYTES`

`macro` | [headers/fdt.h:13](../../headers/fdt.h#L13)

```c
#define FDT_MAX_BYTES
```

Docstring: Largest blob accepted.

---

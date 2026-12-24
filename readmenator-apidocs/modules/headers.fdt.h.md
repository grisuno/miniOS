# `headers/fdt.h`

> Source: [headers/fdt.h:1](../../headers/fdt.h#L1) | language `h` | coverage 83.3% | [API index](../index.md)

Docstring: Flattened device tree reader (drivers/fdt.c).

## Contents

- **Functions:** [`dependencies`](#dependencies), [`fdt_find_compatible`](#fdt_find_compatible), [`fdt_find_memory`](#fdt_find_memory), [`fdt_bootargs`](#fdt_bootargs)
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

*Called by:* [`arm64_display_init`](arch.arm64.devices.c.md#arm64_display_init), [`arm64_input_init`](arch.arm64.devices.c.md#arm64_input_init), [`vblk_init`](arch.arm64.devices.c.md#vblk_init), [`vnet_init`](arch.arm64.net_mmio.c.md#vnet_init), [`arm64_uart_init`](arch.arm64.platform.c.md#arm64_uart_init)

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

*Called by:* [`arm64_memory_init`](arch.arm64.platform.c.md#arm64_memory_init)

---

<a id="fdt_bootargs"></a>

### `fdt_bootargs`

`function` | [headers/fdt.h:31](../../headers/fdt.h#L31)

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

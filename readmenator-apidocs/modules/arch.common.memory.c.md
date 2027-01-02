# `arch/common/memory.c`

> Source: [arch/common/memory.c:1](../../arch/common/memory.c#L1) | language `c` | coverage 57.1% | [API index](../index.md)

Docstring: Boot memory map of a device-tree machine: every gigabyte is

## Contents

- **Functions:** [`arch_ram_top`](#arch_ram_top), [`port_ram_bytes`](#port_ram_bytes), [`port_memory_init`](#port_memory_init)
- **Macros:** [`GB`](#gb), [`MB2`](#mb2), [`TABLE_ENTRIES`](#table_entries)
- **Variables:** [`port_image_start`](#port_image_start)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_common_memory_c__port_memory_init(["port_memory_init"])
    n_arch_common_user_h__port_user_tables["user.port_user_tables"]
    n_headers_fdt_h__fdt_find_memory["fdt.fdt_find_memory"]
    n_arch_common_memory_c__port_memory_init -.-> n_arch_common_user_h__port_user_tables
    n_arch_common_memory_c__port_memory_init -.-> n_headers_fdt_h__fdt_find_memory
```

## Functions

<a id="arch_ram_top"></a>

### `arch_ram_top`

`function` | [arch/common/memory.c:23](../../arch/common/memory.c#L23)

```c
unsigned long arch_ram_top(void)
```

Docstring: End of the RAM bank the kernel runs in (arch/common/memory.c).

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`arch_ram_top`](#arch_ram_top) (headers/arch/common/platform.h:21).

---

<a id="port_ram_bytes"></a>

### `port_ram_bytes`

`function` | [arch/common/memory.c:27](../../arch/common/memory.c#L27)

```c
unsigned long port_ram_bytes(void)
```

Docstring: Size of the RAM bank the kernel runs in.

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`port_ram_bytes`](#port_ram_bytes) (arch/common/port.h:31).

---

<a id="port_memory_init"></a>

### `port_memory_init`

`function` | [arch/common/memory.c:31](../../arch/common/memory.c#L31)

```c
int port_memory_init(const void *fdt)
```

Docstring: Find the RAM bank and build the identity map; 0 on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fdt` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_memory_init`](#port_memory_init) (arch/common/port.h:28).

*Calls:* [`port_user_tables`](arch.common.user.h.md#port_user_tables), [`fdt_find_memory`](headers.fdt.h.md#fdt_find_memory)

---

## Macros

<a id="gb"></a>

### `GB`

`macro` | [arch/common/memory.c:10](../../arch/common/memory.c#L10)

```c
#define GB
```

---

<a id="mb2"></a>

### `MB2`

`macro` | [arch/common/memory.c:11](../../arch/common/memory.c#L11)

```c
#define MB2
```

---

<a id="table_entries"></a>

### `TABLE_ENTRIES`

`macro` | [arch/common/memory.c:12](../../arch/common/memory.c#L12)

```c
#define TABLE_ENTRIES
```

---

## Variables

<a id="port_image_start"></a>

### `port_image_start`

`variable` `extern` | [arch/common/memory.c:14](../../arch/common/memory.c#L14)

```c
extern char port_text_end[], port_image_start[];
```

---

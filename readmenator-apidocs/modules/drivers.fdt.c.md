# `drivers/fdt.c`

> Source: [drivers/fdt.c:1](../../drivers/fdt.c#L1) | language `c` | coverage 35.0% | [API index](../index.md)

Docstring: Flattened device tree reader; see fdt.h for the contract.

## Contents

- **Structs:** [`fdt_query_t`](#fdt_query_t), [`fdt_level_t`](#fdt_level_t)
- **Functions:** [`fdt_check`](#fdt_check), [`fdt_find_compatible`](#fdt_find_compatible), [`fdt_find_memory`](#fdt_find_memory), [`fdt_first_cell`](#fdt_first_cell), [`fdt_bootargs`](#fdt_bootargs)
- **Macros:** [`FDT_MAGIC`](#fdt_magic), [`FDT_HEADER_BYTES`](#fdt_header_bytes), [`FDT_COMPAT_VERSION`](#fdt_compat_version), [`FDT_BEGIN_NODE`](#fdt_begin_node), [`FDT_END_NODE`](#fdt_end_node), [`FDT_PROP`](#fdt_prop), [`FDT_NOP`](#fdt_nop), [`FDT_END`](#fdt_end), [`FDT_MAX_DEPTH`](#fdt_max_depth), [`FDT_DEFAULT_ADDR_CELLS`](#fdt_default_addr_cells), [`FDT_DEFAULT_SIZE_CELLS`](#fdt_default_size_cells), [`FDT_MAX_CELLS`](#fdt_max_cells)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fdt_query_t
    <<struct>> fdt_query_t
    class fdt_level_t
    <<struct>> fdt_level_t
```

## Structs

<a id="fdt_query_t"></a>

### `fdt_query_t`

`struct` | [drivers/fdt.c:18](../../drivers/fdt.c#L18)

```c
typedef struct
```

Docstring: What one walk looks for and what the current node offered.

---

<a id="fdt_level_t"></a>

### `fdt_level_t`

`struct` | [drivers/fdt.c:33](../../drivers/fdt.c#L33)

```c
typedef struct
```

Docstring: One open node: the cell counts its children use, and the properties of the node itself.

---

## Functions

<a id="fdt_check"></a>

### `fdt_check`

`function` | [drivers/fdt.c:81](../../drivers/fdt.c#L81)

```c
unsigned fdt_check(const void *blob)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `void *` |  |  |

**Returns:** `unsigned`

*Called by:* [`port_main`](arch.common.main.c.md#port_main)

---

<a id="fdt_find_compatible"></a>

### `fdt_find_compatible`

`function` | [drivers/fdt.c:191](../../drivers/fdt.c#L191)

```c
int fdt_find_compatible(const void *blob, const char *compatible, unsigned nth, unsigned reg_index, unsigned long *base, unsigned long *size)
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

> **Inherited:** Documentation from [`fdt_find_compatible`](#fdt_find_compatible) (headers/fdt.h:22).

---

<a id="fdt_find_memory"></a>

### `fdt_find_memory`

`function` | [drivers/fdt.c:200](../../drivers/fdt.c#L200)

```c
int fdt_find_memory(const void *blob, unsigned reg_index, unsigned long *base, unsigned long *size)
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

> **Inherited:** Documentation from [`fdt_find_memory`](#fdt_find_memory) (headers/fdt.h:26).

---

<a id="fdt_first_cell"></a>

### `fdt_first_cell`

`function` | [drivers/fdt.c:209](../../drivers/fdt.c#L209)

```c
int fdt_first_cell(const void *blob, const char *name, unsigned *value)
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

> **Inherited:** Documentation from [`fdt_first_cell`](#fdt_first_cell) (headers/fdt.h:31).

---

<a id="fdt_bootargs"></a>

### `fdt_bootargs`

`function` | [drivers/fdt.c:217](../../drivers/fdt.c#L217)

```c
unsigned fdt_bootargs(const void *blob, char *out, unsigned cap)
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

> **Inherited:** Documentation from [`fdt_bootargs`](#fdt_bootargs) (headers/fdt.h:35).

---

## Macros

<a id="fdt_magic"></a>

### `FDT_MAGIC`

`macro` | [drivers/fdt.c:4](../../drivers/fdt.c#L4)

```c
#define FDT_MAGIC
```

---

<a id="fdt_header_bytes"></a>

### `FDT_HEADER_BYTES`

`macro` | [drivers/fdt.c:5](../../drivers/fdt.c#L5)

```c
#define FDT_HEADER_BYTES
```

---

<a id="fdt_compat_version"></a>

### `FDT_COMPAT_VERSION`

`macro` | [drivers/fdt.c:6](../../drivers/fdt.c#L6)

```c
#define FDT_COMPAT_VERSION
```

---

<a id="fdt_begin_node"></a>

### `FDT_BEGIN_NODE`

`macro` | [drivers/fdt.c:7](../../drivers/fdt.c#L7)

```c
#define FDT_BEGIN_NODE
```

---

<a id="fdt_end_node"></a>

### `FDT_END_NODE`

`macro` | [drivers/fdt.c:8](../../drivers/fdt.c#L8)

```c
#define FDT_END_NODE
```

---

<a id="fdt_prop"></a>

### `FDT_PROP`

`macro` | [drivers/fdt.c:9](../../drivers/fdt.c#L9)

```c
#define FDT_PROP
```

---

<a id="fdt_nop"></a>

### `FDT_NOP`

`macro` | [drivers/fdt.c:10](../../drivers/fdt.c#L10)

```c
#define FDT_NOP
```

---

<a id="fdt_end"></a>

### `FDT_END`

`macro` | [drivers/fdt.c:11](../../drivers/fdt.c#L11)

```c
#define FDT_END
```

---

<a id="fdt_max_depth"></a>

### `FDT_MAX_DEPTH`

`macro` | [drivers/fdt.c:12](../../drivers/fdt.c#L12)

```c
#define FDT_MAX_DEPTH
```

---

<a id="fdt_default_addr_cells"></a>

### `FDT_DEFAULT_ADDR_CELLS`

`macro` | [drivers/fdt.c:13](../../drivers/fdt.c#L13)

```c
#define FDT_DEFAULT_ADDR_CELLS
```

---

<a id="fdt_default_size_cells"></a>

### `FDT_DEFAULT_SIZE_CELLS`

`macro` | [drivers/fdt.c:14](../../drivers/fdt.c#L14)

```c
#define FDT_DEFAULT_SIZE_CELLS
```

---

<a id="fdt_max_cells"></a>

### `FDT_MAX_CELLS`

`macro` | [drivers/fdt.c:15](../../drivers/fdt.c#L15)

```c
#define FDT_MAX_CELLS
```

---

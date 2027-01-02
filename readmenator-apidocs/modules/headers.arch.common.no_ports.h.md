# `headers/arch/common/no_ports.h`

> Source: [headers/arch/common/no_ports.h:1](../../headers/arch/common/no_ports.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: Port access on a machine without a port space.

## Contents

- **Functions:** [`hal_outb`](#hal_outb), [`hal_inb`](#hal_inb)

## Functions

<a id="hal_outb"></a>

### `hal_outb`

`function` `inline` `static` | [headers/arch/common/no_ports.h:10](../../headers/arch/common/no_ports.h#L10)

```c
static inline void hal_outb(unsigned short port, unsigned char val)
```

Docstring: Stub port byte write, records port and value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |
| `val` | `unsigned char` |  |  |

> **Inherited:** Documentation from [`hal_outb`](#hal_outb) (headers/arch/x86/hal_io.h:93).

---

<a id="hal_inb"></a>

### `hal_inb`

`function` `inline` `static` | [headers/arch/common/no_ports.h:15](../../headers/arch/common/no_ports.h#L15)

```c
static inline unsigned char hal_inb(unsigned short port)
```

Docstring: Stub port byte read, returns the canned value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `unsigned short` |  |  |

**Returns:** `unsigned char`

> **Inherited:** Documentation from [`hal_inb`](#hal_inb) (headers/arch/x86/hal_io.h:100).

---

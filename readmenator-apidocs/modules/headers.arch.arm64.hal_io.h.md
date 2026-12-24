# `headers/arch/arm64/hal_io.h`

> Source: [headers/arch/arm64/hal_io.h:1](../../headers/arch/arm64/hal_io.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: AArch64 device access: register loads and stores plus barriers.

## Contents

- **Functions:** [`hal_mmio_wmb`](#hal_mmio_wmb), [`hal_mmio_rmb`](#hal_mmio_rmb), [`hal_mmio_mb`](#hal_mmio_mb), [`hal_outb`](#hal_outb), [`hal_inb`](#hal_inb)

## Functions

<a id="hal_mmio_wmb"></a>

### `hal_mmio_wmb`

`function` `inline` `static` | [headers/arch/arm64/hal_io.h:14](../../headers/arch/arm64/hal_io.h#L14)

```c
static inline void hal_mmio_wmb(void)
```

Docstring: Orders prior stores before later stores, memory and device.

---

<a id="hal_mmio_rmb"></a>

### `hal_mmio_rmb`

`function` `inline` `static` | [headers/arch/arm64/hal_io.h:19](../../headers/arch/arm64/hal_io.h#L19)

```c
static inline void hal_mmio_rmb(void)
```

Docstring: Orders prior loads before later accesses.

---

<a id="hal_mmio_mb"></a>

### `hal_mmio_mb`

`function` `inline` `static` | [headers/arch/arm64/hal_io.h:24](../../headers/arch/arm64/hal_io.h#L24)

```c
static inline void hal_mmio_mb(void)
```

Docstring: Orders every prior access before later ones.

---

<a id="hal_outb"></a>

### `hal_outb`

`function` `inline` `static` | [headers/arch/arm64/hal_io.h:28](../../headers/arch/arm64/hal_io.h#L28)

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

`function` `inline` `static` | [headers/arch/arm64/hal_io.h:33](../../headers/arch/arm64/hal_io.h#L33)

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

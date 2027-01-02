# `headers/arch/mmio.h`

> Source: [headers/arch/mmio.h:1](../../headers/arch/mmio.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: Device register load and store, the same on every architecture.

## Contents

- **Functions:** [`hal_mmio_read32`](#hal_mmio_read32), [`hal_mmio_write32`](#hal_mmio_write32), [`hal_mmio_read64`](#hal_mmio_read64), [`hal_mmio_write64`](#hal_mmio_write64), [`hal_mmio_read16`](#hal_mmio_read16), [`hal_mmio_write16`](#hal_mmio_write16), [`hal_mmio_read8`](#hal_mmio_read8), [`hal_mmio_write8`](#hal_mmio_write8)

## Functions

<a id="hal_mmio_read32"></a>

### `hal_mmio_read32`

`function` `inline` `static` | [headers/arch/mmio.h:10](../../headers/arch/mmio.h#L10)

```c
static inline unsigned hal_mmio_read32(const volatile unsigned *addr)
```

Docstring: Read a 32-bit device register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `volatile unsigned *` |  |  |

**Returns:** `unsigned`

*Called by:* [`port_rtc_seconds`](arch.arm64.platform.c.md#port_rtc_seconds), [`port_rtc_seconds`](arch.riscv64.platform.c.md#port_rtc_seconds), [`nvme_init`](drivers.nvme.c.md#nvme_init), [`VM_RING_PAGES`](drivers.virtio_mmio.c.md#vm_ring_pages), [`xhc_init`](drivers.xhci.c.md#xhc_init)

---

<a id="hal_mmio_write32"></a>

### `hal_mmio_write32`

`function` `inline` `static` | [headers/arch/mmio.h:15](../../headers/arch/mmio.h#L15)

```c
static inline void hal_mmio_write32(volatile unsigned *addr, unsigned val)
```

Docstring: Write a 32-bit device register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `volatile unsigned *` |  |  |
| `val` | `unsigned` |  |  |

*Called by:* [`XHC_DB_COMMAND`](drivers.xhci.c.md#xhc_db_command), [`xhc_reset_endpoint`](drivers.xhci.c.md#xhc_reset_endpoint)

---

<a id="hal_mmio_read64"></a>

### `hal_mmio_read64`

`function` `inline` `static` | [headers/arch/mmio.h:20](../../headers/arch/mmio.h#L20)

```c
static inline unsigned long long hal_mmio_read64(const volatile unsigned long long *addr)
```

Docstring: Read a 64-bit device register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `volatile unsigned long long *` |  |  |

**Returns:** `unsigned long long`

---

<a id="hal_mmio_write64"></a>

### `hal_mmio_write64`

`function` `inline` `static` | [headers/arch/mmio.h:25](../../headers/arch/mmio.h#L25)

```c
static inline void hal_mmio_write64(volatile unsigned long long *addr, unsigned long long val)
```

Docstring: Write a 64-bit device register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `volatile unsigned long long *` |  |  |
| `val` | `unsigned long long` |  |  |

---

<a id="hal_mmio_read16"></a>

### `hal_mmio_read16`

`function` `inline` `static` | [headers/arch/mmio.h:31](../../headers/arch/mmio.h#L31)

```c
static inline unsigned short hal_mmio_read16(const volatile unsigned short *addr)
```

Docstring: Read a 16-bit device register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `volatile unsigned short *` |  |  |

**Returns:** `unsigned short`

---

<a id="hal_mmio_write16"></a>

### `hal_mmio_write16`

`function` `inline` `static` | [headers/arch/mmio.h:36](../../headers/arch/mmio.h#L36)

```c
static inline void hal_mmio_write16(volatile unsigned short *addr, unsigned short val)
```

Docstring: Write a 16-bit device register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `volatile unsigned short *` |  |  |
| `val` | `unsigned short` |  |  |

---

<a id="hal_mmio_read8"></a>

### `hal_mmio_read8`

`function` `inline` `static` | [headers/arch/mmio.h:42](../../headers/arch/mmio.h#L42)

```c
static inline unsigned char hal_mmio_read8(const volatile unsigned char *addr)
```

Docstring: Read an 8-bit device register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `volatile unsigned char *` |  |  |

**Returns:** `unsigned char`

*Called by:* [`serial_available`](arch.riscv64.platform.c.md#serial_available), [`serial_getc`](arch.riscv64.platform.c.md#serial_getc), [`serial_putc`](arch.riscv64.platform.c.md#serial_putc)

---

<a id="hal_mmio_write8"></a>

### `hal_mmio_write8`

`function` `inline` `static` | [headers/arch/mmio.h:47](../../headers/arch/mmio.h#L47)

```c
static inline void hal_mmio_write8(volatile unsigned char *addr, unsigned char val)
```

Docstring: Write an 8-bit device register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `volatile unsigned char *` |  |  |
| `val` | `unsigned char` |  |  |

*Called by:* [`serial_putc`](arch.riscv64.platform.c.md#serial_putc)

---

# `headers/arch/arm64/hal_io.h`

> Source: [headers/arch/arm64/hal_io.h:1](../../headers/arch/arm64/hal_io.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: AArch64 device access: register loads and stores plus barriers.

## Contents

- **Functions:** [`hal_mmio_wmb`](#hal_mmio_wmb), [`hal_mmio_rmb`](#hal_mmio_rmb), [`hal_mmio_mb`](#hal_mmio_mb)

## Functions

<a id="hal_mmio_wmb"></a>

### `hal_mmio_wmb`

`function` `inline` `static` | [headers/arch/arm64/hal_io.h:10](../../headers/arch/arm64/hal_io.h#L10)

```c
static inline void hal_mmio_wmb(void)
```

Docstring: Orders prior stores before later stores, memory and device.

---

<a id="hal_mmio_rmb"></a>

### `hal_mmio_rmb`

`function` `inline` `static` | [headers/arch/arm64/hal_io.h:15](../../headers/arch/arm64/hal_io.h#L15)

```c
static inline void hal_mmio_rmb(void)
```

Docstring: Orders prior loads before later accesses.

---

<a id="hal_mmio_mb"></a>

### `hal_mmio_mb`

`function` `inline` `static` | [headers/arch/arm64/hal_io.h:20](../../headers/arch/arm64/hal_io.h#L20)

```c
static inline void hal_mmio_mb(void)
```

Docstring: Orders every prior access before later ones.

---

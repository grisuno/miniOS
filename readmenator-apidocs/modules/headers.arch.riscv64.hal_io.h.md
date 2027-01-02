# `headers/arch/riscv64/hal_io.h`

> Source: [headers/arch/riscv64/hal_io.h:1](../../headers/arch/riscv64/hal_io.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: RISC-V device access: register loads and stores plus fences that order memory and device accesses.

## Contents

- **Functions:** [`hal_mmio_wmb`](#hal_mmio_wmb), [`hal_mmio_rmb`](#hal_mmio_rmb), [`hal_mmio_mb`](#hal_mmio_mb)

## Functions

<a id="hal_mmio_wmb"></a>

### `hal_mmio_wmb`

`function` `inline` `static` | [headers/arch/riscv64/hal_io.h:11](../../headers/arch/riscv64/hal_io.h#L11)

```c
static inline void hal_mmio_wmb(void)
```

Docstring: Orders prior stores before later stores, memory and device.

---

<a id="hal_mmio_rmb"></a>

### `hal_mmio_rmb`

`function` `inline` `static` | [headers/arch/riscv64/hal_io.h:16](../../headers/arch/riscv64/hal_io.h#L16)

```c
static inline void hal_mmio_rmb(void)
```

Docstring: Orders prior loads before later accesses.

---

<a id="hal_mmio_mb"></a>

### `hal_mmio_mb`

`function` `inline` `static` | [headers/arch/riscv64/hal_io.h:21](../../headers/arch/riscv64/hal_io.h#L21)

```c
static inline void hal_mmio_mb(void)
```

Docstring: Orders every prior access before later ones.

---

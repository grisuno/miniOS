# `headers/arch/arm64/platform.h`

> Source: [headers/arch/arm64/platform.h:1](../../headers/arch/arm64/platform.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: AArch64 platform services behind architecture-neutral names.

## Contents

- **Functions:** [`arch_copy_bytes`](#arch_copy_bytes)
- **Macros:** [`ARCH_NAME`](#arch_name)

## Functions

<a id="arch_copy_bytes"></a>

### `arch_copy_bytes`

`function` `inline` `static` | [headers/arch/arm64/platform.h:13](../../headers/arch/arm64/platform.h#L13)

```c
static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)
```

Docstring: Copy n bytes between areas that do not overlap, 16 at a time when both are aligned: the display memory accepts any size, but the kernel is built for strict alignment.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

---

## Macros

<a id="arch_name"></a>

### `ARCH_NAME`

`macro` | [headers/arch/arm64/platform.h:8](../../headers/arch/arm64/platform.h#L8)

```c
#define ARCH_NAME
```

Docstring: Name reported by minifetch and uname.

---

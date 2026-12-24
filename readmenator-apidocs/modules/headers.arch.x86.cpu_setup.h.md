# `headers/arch/x86/cpu_setup.h`

> Source: [headers/arch/x86/cpu_setup.h:1](../../headers/arch/x86/cpu_setup.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

cpu_setup.h - per-CPU control-register setup shared by the BSP (kmain)

## Contents

- **Functions:** [`cpu_enable_write_combining`](#cpu_enable_write_combining), [`cpu_enable_caches`](#cpu_enable_caches)

## Functions

<a id="cpu_enable_write_combining"></a>

### `cpu_enable_write_combining`

`function` `inline` `static` | [headers/arch/x86/cpu_setup.h:31](../../headers/arch/x86/cpu_setup.h#L31)

```c
static inline void cpu_enable_write_combining(void)
```

Docstring: Make page flag PWT mean write combining.

Framebuffer writes then leave in bursts instead of one bus transaction per store. Every CPU needs it before it touches a PT_FLAGS_WC mapping.

*Called by:* [`__attribute__`](kernel.c.md#__attribute__)

---

<a id="cpu_enable_caches"></a>

### `cpu_enable_caches`

`function` `inline` `static` | [headers/arch/x86/cpu_setup.h:43](../../headers/arch/x86/cpu_setup.h#L43)

```c
static inline void cpu_enable_caches(void)
```

Turn caching on (CR0.CD and CR0.NW clear), then write back and invalidate so no line filled under the reset policy survives.

---

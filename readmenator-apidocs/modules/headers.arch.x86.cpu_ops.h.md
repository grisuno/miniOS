# `headers/arch/x86/cpu_ops.h`

> Source: [headers/arch/x86/cpu_ops.h:1](../../headers/arch/x86/cpu_ops.h#L1) | language `h` | coverage 93.3% | [API index](../index.md)

Docstring: x86 CPU primitives behind architecture-neutral names.

## Contents

- **Functions:** [`header`](#header), [`arch_wait`](#arch_wait), [`arch_irq_save`](#arch_irq_save), [`arch_irq_restore`](#arch_irq_restore), [`arch_irq_disable`](#arch_irq_disable), [`arch_irq_enable`](#arch_irq_enable), [`arch_percpu_self`](#arch_percpu_self), [`arch_cycle_counter`](#arch_cycle_counter), [`arch_halt`](#arch_halt), [`arch_stack_pointer`](#arch_stack_pointer), [`arch_fpu_save`](#arch_fpu_save), [`arch_fpu_restore`](#arch_fpu_restore), [`arch_program_counter`](#arch_program_counter), [`arch_cpu_nop`](#arch_cpu_nop)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_arch_x86_cpu_ops_h__header(["header"])
    n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax["cpu_ops.arch_cpu_relax"]
    n_headers_arch_x86_cpu_ops_h__arch_wait(["arch_wait"])
    n_headers_arch_x86_cpu_ops_h__header -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
    n_headers_arch_x86_cpu_ops_h__arch_wait -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
```

## Functions

<a id="header"></a>

### `header`

`function` | [headers/arch/x86/cpu_ops.h:5](../../headers/arch/x86/cpu_ops.h#L5)

```c
* this header (tools/check_arch_coupling.py). A port supplies * headers/arch/<arch>/cpu_ops.h wi...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `py` | `tools/check_arch_coupling.` |  |  |

**Returns:** `* this`

*Calls:* [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

---

<a id="arch_wait"></a>

### `arch_wait`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:22](../../headers/arch/x86/cpu_ops.h#L22)

```c
static inline void arch_wait(void)
```

Docstring: One round of a loop that waits for input or a device.

The timer preempts the kernel here, so it is only a pause.

*Calls:* [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

---

<a id="arch_irq_save"></a>

### `arch_irq_save`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:27](../../headers/arch/x86/cpu_ops.h#L27)

```c
static inline unsigned long arch_irq_save(void)
```

Docstring: Return RFLAGS and disable interrupts.

**Returns:** `unsigned long`

---

<a id="arch_irq_restore"></a>

### `arch_irq_restore`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:34](../../headers/arch/x86/cpu_ops.h#L34)

```c
static inline void arch_irq_restore(unsigned long flags)
```

Docstring: Restore RFLAGS, including the interrupt flag, from a saved value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `unsigned long` |  |  |

---

<a id="arch_irq_disable"></a>

### `arch_irq_disable`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:39](../../headers/arch/x86/cpu_ops.h#L39)

```c
static inline void arch_irq_disable(void)
```

Docstring: Disable interrupts on this CPU.

---

<a id="arch_irq_enable"></a>

### `arch_irq_enable`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:44](../../headers/arch/x86/cpu_ops.h#L44)

```c
static inline void arch_irq_enable(void)
```

Docstring: Enable interrupts on this CPU.

---

<a id="arch_percpu_self"></a>

### `arch_percpu_self`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:50](../../headers/arch/x86/cpu_ops.h#L50)

```c
static inline unsigned long arch_percpu_self(void)
```

Docstring: Read the per-CPU base word: the first qword at the GS base, which the scheduler sets to a self-pointer to the executing CPU's record.

**Returns:** `unsigned long`

---

<a id="arch_cycle_counter"></a>

### `arch_cycle_counter`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:57](../../headers/arch/x86/cpu_ops.h#L57)

```c
static inline unsigned long arch_cycle_counter(void)
```

Docstring: Read the free-running cycle counter (the TSC).

**Returns:** `unsigned long`

---

<a id="arch_halt"></a>

### `arch_halt`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:64](../../headers/arch/x86/cpu_ops.h#L64)

```c
static inline void arch_halt(void)
```

Docstring: Stop this CPU until the next interrupt.

---

<a id="arch_stack_pointer"></a>

### `arch_stack_pointer`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:69](../../headers/arch/x86/cpu_ops.h#L69)

```c
static inline unsigned long arch_stack_pointer(void)
```

Docstring: Return the current stack pointer.

**Returns:** `unsigned long`

---

<a id="arch_fpu_save"></a>

### `arch_fpu_save`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:76](../../headers/arch/x86/cpu_ops.h#L76)

```c
static inline void arch_fpu_save(void *area)
```

Docstring: Save the FPU/SSE state into a 512-byte, 16-byte aligned area.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `area` | `void *` |  |  |

---

<a id="arch_fpu_restore"></a>

### `arch_fpu_restore`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:81](../../headers/arch/x86/cpu_ops.h#L81)

```c
static inline void arch_fpu_restore(const void *area)
```

Docstring: Restore the FPU/SSE state from an area written by arch_fpu_save.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `area` | `void *` |  |  |

*Called by:* [`sys_linux_sigreturn`](kernel.signal.c.md#sys_linux_sigreturn)

---

<a id="arch_program_counter"></a>

### `arch_program_counter`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:86](../../headers/arch/x86/cpu_ops.h#L86)

```c
static inline unsigned long arch_program_counter(void)
```

Docstring: Return the address of the calling code.

**Returns:** `unsigned long`

---

<a id="arch_cpu_nop"></a>

### `arch_cpu_nop`

`function` `inline` `static` | [headers/arch/x86/cpu_ops.h:93](../../headers/arch/x86/cpu_ops.h#L93)

```c
static inline void arch_cpu_nop(void)
```

Docstring: One instruction that does nothing.

---

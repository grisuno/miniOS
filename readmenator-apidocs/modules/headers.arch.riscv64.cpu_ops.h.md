# `headers/arch/riscv64/cpu_ops.h`

> Source: [headers/arch/riscv64/cpu_ops.h:1](../../headers/arch/riscv64/cpu_ops.h#L1) | language `h` | coverage 92.9% | [API index](../index.md)

Docstring: RISC-V CPU primitives behind architecture-neutral names.

## Contents

- **Functions:** [`arch_cpu_relax`](#arch_cpu_relax), [`arch_wait`](#arch_wait), [`arch_irq_save`](#arch_irq_save), [`arch_irq_restore`](#arch_irq_restore), [`arch_irq_disable`](#arch_irq_disable), [`arch_irq_enable`](#arch_irq_enable), [`arch_percpu_self`](#arch_percpu_self), [`arch_cycle_counter`](#arch_cycle_counter), [`arch_halt`](#arch_halt), [`arch_stack_pointer`](#arch_stack_pointer), [`arch_program_counter`](#arch_program_counter), [`arch_cpu_nop`](#arch_cpu_nop)
- **Macros:** [`ARCH_SSTATUS_SIE`](#arch_sstatus_sie)

## Functions

<a id="arch_cpu_relax"></a>

### `arch_cpu_relax`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:13](../../headers/arch/riscv64/cpu_ops.h#L13)

```c
static inline void arch_cpu_relax(void)
```

Docstring: Hint that the caller is in a spin-wait loop: the pause instruction, a fence that does nothing on processors without it.

---

<a id="arch_wait"></a>

### `arch_wait`

`function` | [headers/arch/riscv64/cpu_ops.h:19](../../headers/arch/riscv64/cpu_ops.h#L19)

```c
void arch_wait(void);
```

Docstring: One round of a loop that waits for input or a device; the kernel is not preempted here, so this is where others run (arch/common/task.c).

---

<a id="arch_irq_save"></a>

### `arch_irq_save`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:22](../../headers/arch/riscv64/cpu_ops.h#L22)

```c
static inline unsigned long arch_irq_save(void)
```

Docstring: Return the interrupt mask and disable interrupts.

**Returns:** `unsigned long`

---

<a id="arch_irq_restore"></a>

### `arch_irq_restore`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:29](../../headers/arch/riscv64/cpu_ops.h#L29)

```c
static inline void arch_irq_restore(unsigned long flags)
```

Docstring: Restore the mask arch_irq_save returned.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `unsigned long` |  |  |

---

<a id="arch_irq_disable"></a>

### `arch_irq_disable`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:35](../../headers/arch/riscv64/cpu_ops.h#L35)

```c
static inline void arch_irq_disable(void)
```

Docstring: Disable interrupts on this CPU.

---

<a id="arch_irq_enable"></a>

### `arch_irq_enable`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:40](../../headers/arch/riscv64/cpu_ops.h#L40)

```c
static inline void arch_irq_enable(void)
```

Docstring: Enable interrupts on this CPU.

---

<a id="arch_percpu_self"></a>

### `arch_percpu_self`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:45](../../headers/arch/riscv64/cpu_ops.h#L45)

```c
static inline unsigned long arch_percpu_self(void)
```

Docstring: Read the per-CPU base word.

**Returns:** `unsigned long`

---

<a id="arch_cycle_counter"></a>

### `arch_cycle_counter`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:52](../../headers/arch/riscv64/cpu_ops.h#L52)

```c
static inline unsigned long arch_cycle_counter(void)
```

Docstring: Read the free-running time register.

**Returns:** `unsigned long`

---

<a id="arch_halt"></a>

### `arch_halt`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:59](../../headers/arch/riscv64/cpu_ops.h#L59)

```c
static inline void arch_halt(void)
```

Docstring: Stop this CPU until the next interrupt.

---

<a id="arch_stack_pointer"></a>

### `arch_stack_pointer`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:64](../../headers/arch/riscv64/cpu_ops.h#L64)

```c
static inline unsigned long arch_stack_pointer(void)
```

Docstring: Return the current stack pointer.

**Returns:** `unsigned long`

---

<a id="arch_program_counter"></a>

### `arch_program_counter`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:71](../../headers/arch/riscv64/cpu_ops.h#L71)

```c
static inline unsigned long arch_program_counter(void)
```

Docstring: Return the address of the calling code.

**Returns:** `unsigned long`

---

<a id="arch_cpu_nop"></a>

### `arch_cpu_nop`

`function` `inline` `static` | [headers/arch/riscv64/cpu_ops.h:78](../../headers/arch/riscv64/cpu_ops.h#L78)

```c
static inline void arch_cpu_nop(void)
```

Docstring: One instruction that does nothing.

---

## Macros

<a id="arch_sstatus_sie"></a>

### `ARCH_SSTATUS_SIE`

`macro` | [headers/arch/riscv64/cpu_ops.h:9](../../headers/arch/riscv64/cpu_ops.h#L9)

```c
#define ARCH_SSTATUS_SIE
```

---

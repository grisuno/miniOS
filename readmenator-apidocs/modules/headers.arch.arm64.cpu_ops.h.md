# `headers/arch/arm64/cpu_ops.h`

> Source: [headers/arch/arm64/cpu_ops.h:1](../../headers/arch/arm64/cpu_ops.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: AArch64 CPU primitives behind architecture-neutral names.

## Contents

- **Functions:** [`arch_cpu_relax`](#arch_cpu_relax), [`arch_wait`](#arch_wait), [`arch_irq_save`](#arch_irq_save), [`arch_irq_restore`](#arch_irq_restore), [`arch_irq_disable`](#arch_irq_disable), [`arch_irq_enable`](#arch_irq_enable), [`arch_percpu_self`](#arch_percpu_self), [`arch_cycle_counter`](#arch_cycle_counter), [`arch_halt`](#arch_halt), [`arch_stack_pointer`](#arch_stack_pointer), [`arch_program_counter`](#arch_program_counter), [`arch_cpu_nop`](#arch_cpu_nop)

## Functions

<a id="arch_cpu_relax"></a>

### `arch_cpu_relax`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:10](../../headers/arch/arm64/cpu_ops.h#L10)

```c
static inline void arch_cpu_relax(void)
```

Docstring: Hint that the caller is in a spin-wait loop.

*Called by:* [`serial_putc`](arch.arm64.platform.c.md#serial_putc), [`arch_wait`](arch.arm64.task.c.md#arch_wait), [`yield`](arch.arm64.task.c.md#yield), [`kbd_read`](drivers.kbd.c.md#kbd_read), [`arch_wait`](headers.arch.x86.cpu_ops.h.md#arch_wait), [`header`](headers.arch.x86.cpu_ops.h.md#header), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`console_turn_begin`](kernel.console.c.md#console_turn_begin), [`MAX_SEQ_POLL`](kernel.console_in.c.md#max_seq_poll)

---

<a id="arch_wait"></a>

### `arch_wait`

`function` | [headers/arch/arm64/cpu_ops.h:16](../../headers/arch/arm64/cpu_ops.h#L16)

```c
void arch_wait(void);
```

Docstring: One round of a loop that waits for input or a device; the kernel is not preempted here, so this is where others run (arch/arm64/task.c).

---

<a id="arch_irq_save"></a>

### `arch_irq_save`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:19](../../headers/arch/arm64/cpu_ops.h#L19)

```c
static inline unsigned long arch_irq_save(void)
```

Docstring: Return DAIF and mask IRQs.

**Returns:** `unsigned long`

---

<a id="arch_irq_restore"></a>

### `arch_irq_restore`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:26](../../headers/arch/arm64/cpu_ops.h#L26)

```c
static inline void arch_irq_restore(unsigned long flags)
```

Docstring: Restore DAIF from a saved value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `unsigned long` |  |  |

---

<a id="arch_irq_disable"></a>

### `arch_irq_disable`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:31](../../headers/arch/arm64/cpu_ops.h#L31)

```c
static inline void arch_irq_disable(void)
```

Docstring: Disable interrupts on this CPU.

---

<a id="arch_irq_enable"></a>

### `arch_irq_enable`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:36](../../headers/arch/arm64/cpu_ops.h#L36)

```c
static inline void arch_irq_enable(void)
```

Docstring: Enable interrupts on this CPU.

---

<a id="arch_percpu_self"></a>

### `arch_percpu_self`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:41](../../headers/arch/arm64/cpu_ops.h#L41)

```c
static inline unsigned long arch_percpu_self(void)
```

Docstring: Read the per-CPU base word.

**Returns:** `unsigned long`

---

<a id="arch_cycle_counter"></a>

### `arch_cycle_counter`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:48](../../headers/arch/arm64/cpu_ops.h#L48)

```c
static inline unsigned long arch_cycle_counter(void)
```

Docstring: Read the free-running counter of the generic timer.

**Returns:** `unsigned long`

---

<a id="arch_halt"></a>

### `arch_halt`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:55](../../headers/arch/arm64/cpu_ops.h#L55)

```c
static inline void arch_halt(void)
```

Docstring: Stop this CPU until the next interrupt.

---

<a id="arch_stack_pointer"></a>

### `arch_stack_pointer`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:60](../../headers/arch/arm64/cpu_ops.h#L60)

```c
static inline unsigned long arch_stack_pointer(void)
```

Docstring: Return the current stack pointer.

**Returns:** `unsigned long`

---

<a id="arch_program_counter"></a>

### `arch_program_counter`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:67](../../headers/arch/arm64/cpu_ops.h#L67)

```c
static inline unsigned long arch_program_counter(void)
```

Docstring: Return the address of the calling code.

**Returns:** `unsigned long`

---

<a id="arch_cpu_nop"></a>

### `arch_cpu_nop`

`function` `inline` `static` | [headers/arch/arm64/cpu_ops.h:74](../../headers/arch/arm64/cpu_ops.h#L74)

```c
static inline void arch_cpu_nop(void)
```

Docstring: One instruction that does nothing.

---

# `arch/arm64/start.S`

> Source: [arch/arm64/start.S:1](../../arch/arm64/start.S#L1) | language `S` | coverage 20.0% | [API index](../index.md)

Docstring: AArch64 entry, exception vectors and early mapping.

## Contents

- **Functions:** [`_start`](#_start), [`at_el1`](#at_el1), [`park`](#park), [`port_mmu_on`](#port_mmu_on), [`irq_entry`](#irq_entry), [`user_sync_entry`](#user_sync_entry), [`user_irq_entry`](#user_irq_entry), [`port_user_enter`](#port_user_enter), [`port_user_resume`](#port_user_resume), [`port_user_leave`](#port_user_leave), [`port_switch`](#port_switch), [`port_user_ksp`](#port_user_ksp), [`fault_entry`](#fault_entry), [`port_vectors`](#port_vectors)

## Functions

<a id="_start"></a>

### `_start`

`function` | [arch/arm64/start.S:12](../../arch/arm64/start.S#L12)

```asm
_start:
```

---

<a id="at_el1"></a>

### `at_el1`

`function` | [arch/arm64/start.S:57](../../arch/arm64/start.S#L57)

```asm
at_el1:
```

---

<a id="park"></a>

### `park`

`function` | [arch/arm64/start.S:79](../../arch/arm64/start.S#L79)

```asm
park:
```

---

<a id="port_mmu_on"></a>

### `port_mmu_on`

`function` | [arch/arm64/start.S:86](../../arch/arm64/start.S#L86)

```asm
port_mmu_on:
```

---

<a id="irq_entry"></a>

### `irq_entry`

`function` | [arch/arm64/start.S:154](../../arch/arm64/start.S#L154)

```asm
irq_entry:
```

---

<a id="user_sync_entry"></a>

### `user_sync_entry`

`function` | [arch/arm64/start.S:203](../../arch/arm64/start.S#L203)

```asm
user_sync_entry:
```

---

<a id="user_irq_entry"></a>

### `user_irq_entry`

`function` | [arch/arm64/start.S:212](../../arch/arm64/start.S#L212)

```asm
user_irq_entry:
```

---

<a id="port_user_enter"></a>

### `port_user_enter`

`function` | [arch/arm64/start.S:222](../../arch/arm64/start.S#L222)

```asm
port_user_enter:
```

Docstring: start.S: enter a program, and unwind to the matching enter.

> **Inherited:** Documentation from [`port_user_enter`](#port_user_enter) (arch/common/user.h:154).

---

<a id="port_user_resume"></a>

### `port_user_resume`

`function` | [arch/arm64/start.S:251](../../arch/arm64/start.S#L251)

```asm
port_user_resume:
```

---

<a id="port_user_leave"></a>

### `port_user_leave`

`function` | [arch/arm64/start.S:277](../../arch/arm64/start.S#L277)

```asm
port_user_leave:
```

---

<a id="port_switch"></a>

### `port_switch`

`function` | [arch/arm64/start.S:293](../../arch/arm64/start.S#L293)

```asm
port_switch:
```

Docstring: start.S: store the current stack in *save, continue on next.

> **Inherited:** Documentation from [`port_switch`](#port_switch) (arch/common/user.h:131).

---

<a id="port_user_ksp"></a>

### `port_user_ksp`

`function` | [arch/arm64/start.S:330](../../arch/arm64/start.S#L330)

```asm
port_user_ksp:
```

---

<a id="fault_entry"></a>

### `fault_entry`

`function` | [arch/arm64/start.S:334](../../arch/arm64/start.S#L334)

```asm
fault_entry:
```

---

<a id="port_vectors"></a>

### `port_vectors`

`function` | [arch/arm64/start.S:349](../../arch/arm64/start.S#L349)

```asm
port_vectors:
```

---

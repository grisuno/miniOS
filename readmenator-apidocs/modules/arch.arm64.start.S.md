# `arch/arm64/start.S`

> Source: [arch/arm64/start.S:1](../../arch/arm64/start.S#L1) | language `S` | coverage 20.0% | [API index](../index.md)

Docstring: AArch64 entry, exception vectors and early mapping.

## Contents

- **Functions:** [`_start`](#_start), [`at_el1`](#at_el1), [`park`](#park), [`arm64_mmu_on`](#arm64_mmu_on), [`irq_entry`](#irq_entry), [`user_sync_entry`](#user_sync_entry), [`user_irq_entry`](#user_irq_entry), [`arm64_user_enter`](#arm64_user_enter), [`arm64_user_resume`](#arm64_user_resume), [`arm64_user_leave`](#arm64_user_leave), [`arm64_switch`](#arm64_switch), [`arm64_user_ksp`](#arm64_user_ksp), [`fault_entry`](#fault_entry), [`arm64_vectors`](#arm64_vectors)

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

`function` | [arch/arm64/start.S:78](../../arch/arm64/start.S#L78)

```asm
park:
```

---

<a id="arm64_mmu_on"></a>

### `arm64_mmu_on`

`function` | [arch/arm64/start.S:85](../../arch/arm64/start.S#L85)

```asm
arm64_mmu_on:
```

---

<a id="irq_entry"></a>

### `irq_entry`

`function` | [arch/arm64/start.S:153](../../arch/arm64/start.S#L153)

```asm
irq_entry:
```

---

<a id="user_sync_entry"></a>

### `user_sync_entry`

`function` | [arch/arm64/start.S:202](../../arch/arm64/start.S#L202)

```asm
user_sync_entry:
```

---

<a id="user_irq_entry"></a>

### `user_irq_entry`

`function` | [arch/arm64/start.S:211](../../arch/arm64/start.S#L211)

```asm
user_irq_entry:
```

---

<a id="arm64_user_enter"></a>

### `arm64_user_enter`

`function` | [arch/arm64/start.S:221](../../arch/arm64/start.S#L221)

```asm
arm64_user_enter:
```

Docstring: start.S: enter EL0, and unwind to the matching enter.

> **Inherited:** Documentation from [`arm64_user_enter`](#arm64_user_enter) (arch/arm64/user.h:142).

---

<a id="arm64_user_resume"></a>

### `arm64_user_resume`

`function` | [arch/arm64/start.S:250](../../arch/arm64/start.S#L250)

```asm
arm64_user_resume:
```

---

<a id="arm64_user_leave"></a>

### `arm64_user_leave`

`function` | [arch/arm64/start.S:276](../../arch/arm64/start.S#L276)

```asm
arm64_user_leave:
```

---

<a id="arm64_switch"></a>

### `arm64_switch`

`function` | [arch/arm64/start.S:292](../../arch/arm64/start.S#L292)

```asm
arm64_switch:
```

Docstring: start.S: store the current stack in *save, continue on next.

> **Inherited:** Documentation from [`arm64_switch`](#arm64_switch) (arch/arm64/user.h:119).

---

<a id="arm64_user_ksp"></a>

### `arm64_user_ksp`

`function` | [arch/arm64/start.S:329](../../arch/arm64/start.S#L329)

```asm
arm64_user_ksp:
```

---

<a id="fault_entry"></a>

### `fault_entry`

`function` | [arch/arm64/start.S:333](../../arch/arm64/start.S#L333)

```asm
fault_entry:
```

---

<a id="arm64_vectors"></a>

### `arm64_vectors`

`function` | [arch/arm64/start.S:348](../../arch/arm64/start.S#L348)

```asm
arm64_vectors:
```

---

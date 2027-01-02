# `arch/riscv64/start.S`

> Source: [arch/riscv64/start.S:1](../../arch/riscv64/start.S#L1) | language `S` | coverage 36.4% | [API index](../index.md)

Docstring: RISC-V entry, trap vector and program entry.

## Contents

- **Functions:** [`_start`](#_start), [`port_mmu_on`](#port_mmu_on), [`trap_entry`](#trap_entry), [`from_program`](#from_program), [`to_program`](#to_program), [`port_user_enter`](#port_user_enter), [`port_user_resume`](#port_user_resume), [`port_user_leave`](#port_user_leave), [`port_switch`](#port_switch), [`port_user_ksp`](#port_user_ksp)

## Functions

<a id="_start"></a>

### `_start`

`function` | [arch/riscv64/start.S:16](../../arch/riscv64/start.S#L16)

```asm
_start:
```

---

<a id="port_mmu_on"></a>

### `port_mmu_on`

`function` | [arch/riscv64/start.S:62](../../arch/riscv64/start.S#L62)

```asm
port_mmu_on:
```

---

<a id="trap_entry"></a>

### `trap_entry`

`function` | [arch/riscv64/start.S:101](../../arch/riscv64/start.S#L101)

```asm
trap_entry:
```

---

<a id="from_program"></a>

### `from_program`

`function` | [arch/riscv64/start.S:120](../../arch/riscv64/start.S#L120)

```asm
from_program:
```

Docstring: Entries from a program also keep its floating-point registers: the kernel's vendored PNG decoder is free to use them.

---

<a id="to_program"></a>

### `to_program`

`function` | [arch/riscv64/start.S:132](../../arch/riscv64/start.S#L132)

```asm
to_program:
```

---

<a id="port_user_enter"></a>

### `port_user_enter`

`function` | [arch/riscv64/start.S:172](../../arch/riscv64/start.S#L172)

```asm
port_user_enter:
```

Docstring: start.S: enter a program, and unwind to the matching enter.

> **Inherited:** Documentation from [`port_user_enter`](#port_user_enter) (arch/common/user.h:154).

---

<a id="port_user_resume"></a>

### `port_user_resume`

`function` | [arch/riscv64/start.S:190](../../arch/riscv64/start.S#L190)

```asm
port_user_resume:
```

---

<a id="port_user_leave"></a>

### `port_user_leave`

`function` | [arch/riscv64/start.S:207](../../arch/riscv64/start.S#L207)

```asm
port_user_leave:
```

---

<a id="port_switch"></a>

### `port_switch`

`function` | [arch/riscv64/start.S:218](../../arch/riscv64/start.S#L218)

```asm
port_switch:
```

Docstring: start.S: store the current stack in *save, continue on next.

> **Inherited:** Documentation from [`port_switch`](#port_switch) (arch/common/user.h:131).

---

<a id="port_user_ksp"></a>

### `port_user_ksp`

`function` | [arch/riscv64/start.S:230](../../arch/riscv64/start.S#L230)

```asm
port_user_ksp:
```

---

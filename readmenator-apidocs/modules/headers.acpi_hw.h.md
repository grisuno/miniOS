# `headers/acpi_hw.h`

> Source: [headers/acpi_hw.h:1](../../headers/acpi_hw.h#L1) | language `h` | coverage 12.5% | [API index](../index.md)

Docstring: Kernel-side ACPI platform contract (kernel/acpi_hw.c).

## Contents

- **Functions:** [`acpi_init`](#acpi_init), [`acpi_platform`](#acpi_platform), [`acpi_poweroff`](#acpi_poweroff), [`acpi_reset`](#acpi_reset), [`acpi_report`](#acpi_report), [`platform_poweroff`](#platform_poweroff), [`platform_reboot`](#platform_reboot)

## Functions

<a id="acpi_init"></a>

### `acpi_init`

`function` | [headers/acpi_hw.h:19](../../headers/acpi_hw.h#L19)

```c
int acpi_init(void);
```

**Returns:** `int`

*Called by:* [`__attribute__`](kernel.c.md#__attribute__)

---

<a id="acpi_platform"></a>

### `acpi_platform`

`function` `const` | [headers/acpi_hw.h:20](../../headers/acpi_hw.h#L20)

```c
const acpi_info_t *acpi_platform(void);
```

**Returns:** `acpi_info_t *`

*Called by:* [`smp_init`](smp.c.md#smp_init)

---

<a id="acpi_poweroff"></a>

### `acpi_poweroff`

`function` | [headers/acpi_hw.h:21](../../headers/acpi_hw.h#L21)

```c
int acpi_poweroff(void);
```

**Returns:** `int`

---

<a id="acpi_reset"></a>

### `acpi_reset`

`function` | [headers/acpi_hw.h:22](../../headers/acpi_hw.h#L22)

```c
int acpi_reset(void);
```

**Returns:** `int`

---

<a id="acpi_report"></a>

### `acpi_report`

`function` | [headers/acpi_hw.h:23](../../headers/acpi_hw.h#L23)

```c
void acpi_report(void);
```

*Called by:* [`shell_exec_builtin`](kernel.shell.c.md#shell_exec_builtin)

---

<a id="platform_poweroff"></a>

### `platform_poweroff`

`function` | [headers/acpi_hw.h:24](../../headers/acpi_hw.h#L24)

```c
void platform_poweroff(void) __attribute__((noreturn));
```

---

<a id="platform_reboot"></a>

### `platform_reboot`

`function` | [headers/acpi_hw.h:25](../../headers/acpi_hw.h#L25)

```c
void platform_reboot(void) __attribute__((noreturn));
```

---

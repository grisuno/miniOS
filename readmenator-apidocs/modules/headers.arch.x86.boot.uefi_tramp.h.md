# `headers/arch/x86/boot/uefi_tramp.h`

> Source: [headers/arch/x86/boot/uefi_tramp.h:1](../../headers/arch/x86/boot/uefi_tramp.h#L1) | language `h` | coverage 42.9% | [API index](../index.md)

Docstring: uefi_tramp.h -- the x86 half of the UEFI loader: the jump into

## Contents

- **Functions:** [`processor_ok`](#processor_ok)
- **Macros:** [`UBOOT_KERN_BASE`](#uboot_kern_base), [`UBOOT_TRAMP`](#uboot_tramp), [`UBOOT_GDT_DESC`](#uboot_gdt_desc), [`ASM_TEXT_1`](#asm_text_1), [`ASM_TEXT`](#asm_text)
- **Variables:** [`uefi_tramp_end`](#uefi_tramp_end)

## Functions

<a id="processor_ok"></a>

### `processor_ok`

`function` `static` | [headers/arch/x86/boot/uefi_tramp.h:70](../../headers/arch/x86/boot/uefi_tramp.h#L70)

```c
static int processor_ok(void)
```

Docstring: 1 when the processor has the 64-bit mode the kernel needs.

Only 32-bit firmware can meet one without it.

**Returns:** `int`

*Called by:* [`efi_main`](boot.uefi_stub.c.md#efi_main)

---

## Macros

<a id="uboot_kern_base"></a>

### `UBOOT_KERN_BASE`

`macro` | [headers/arch/x86/boot/uefi_tramp.h:9](../../headers/arch/x86/boot/uefi_tramp.h#L9)

```c
#define UBOOT_KERN_BASE
```

Docstring: Kernel entry, where the jump is copied, and the descriptor table pointer it loads.

---

<a id="uboot_tramp"></a>

### `UBOOT_TRAMP`

`macro` | [headers/arch/x86/boot/uefi_tramp.h:10](../../headers/arch/x86/boot/uefi_tramp.h#L10)

```c
#define UBOOT_TRAMP
```

---

<a id="uboot_gdt_desc"></a>

### `UBOOT_GDT_DESC`

`macro` | [headers/arch/x86/boot/uefi_tramp.h:11](../../headers/arch/x86/boot/uefi_tramp.h#L11)

```c
#define UBOOT_GDT_DESC
```

---

<a id="asm_text_1"></a>

### `ASM_TEXT_1`

`macro` | [headers/arch/x86/boot/uefi_tramp.h:13](../../headers/arch/x86/boot/uefi_tramp.h#L13)

```c
#define ASM_TEXT_1(x)
```

---

<a id="asm_text"></a>

### `ASM_TEXT`

`macro` | [headers/arch/x86/boot/uefi_tramp.h:14](../../headers/arch/x86/boot/uefi_tramp.h#L14)

```c
#define ASM_TEXT(x)
```

---

## Variables

<a id="uefi_tramp_end"></a>

### `uefi_tramp_end`

`variable` `const` `extern` | [headers/arch/x86/boot/uefi_tramp.h:66](../../headers/arch/x86/boot/uefi_tramp.h#L66)

```c
extern const unsigned char uefi_tramp[], uefi_tramp_end[];
```

---

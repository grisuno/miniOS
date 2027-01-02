# `headers/arch/arm64/machine.h`

> Source: [headers/arch/arm64/machine.h:1](../../headers/arch/arm64/machine.h#L1) | language `h` | coverage 46.7% | [API index](../index.md)

Docstring: AArch64 behind the names of headers/arch/machine.h.

## Contents

- **Structs:** [`port_frame_t`](#port_frame_t)
- **Functions:** [`port_user_regs_get`](#port_user_regs_get), [`port_user_regs_start`](#port_user_regs_start), [`pte_address`](#pte_address), [`pte_table`](#pte_table), [`pte_move`](#pte_move), [`pte_executable`](#pte_executable), [`pte_user_page`](#pte_user_page), [`pte_kernel_device`](#pte_kernel_device), [`pte_kernel_data`](#pte_kernel_data), [`pte_kernel_code`](#pte_kernel_code), [`port_pte_sync`](#port_pte_sync), [`port_tlb_flush_page`](#port_tlb_flush_page), [`port_tlb_flush_all`](#port_tlb_flush_all), [`port_translate_with`](#port_translate_with), [`port_code_clean`](#port_code_clean), [`port_code_sync`](#port_code_sync), [`port_percpu_set`](#port_percpu_set), [`port_cpu_random_present`](#port_cpu_random_present), [`port_cpu_random`](#port_cpu_random), [`port_own_call`](#port_own_call)
- **Macros:** [`PORT_EM_MACHINE`](#port_em_machine), [`PORT_UTS_MACHINE`](#port_uts_machine), [`PORT_HWCAP`](#port_hwcap), [`PORT_MAP_GB`](#port_map_gb), [`PORT_HIGH_GB`](#port_high_gb), [`PORT_LOW_START`](#port_low_start), [`PORT_ARGS`](#port_args), [`PORT_NR_ARG`](#port_nr_arg), [`PORT_RETURN_ADDRESS`](#port_return_address), [`PTE_VALID`](#pte_valid), [`PTE_TABLE_BITS`](#pte_table_bits), [`PTE_ADDR_BITS`](#pte_addr_bits), [`PTE_ATTR`](#pte_attr), [`PTE_USER`](#pte_user), [`PTE_READONLY`](#pte_readonly), [`PTE_INNER_SHARED`](#pte_inner_shared), [`PTE_ACCESSED`](#pte_accessed), [`PTE_PXN`](#pte_pxn), [`PTE_UXN`](#pte_uxn), [`PTE_BORROWED`](#pte_borrowed), [`PTE_NORMAL`](#pte_normal), [`ISAR0_RNDR_SHIFT`](#isar0_rndr_shift), [`ISAR0_FIELD`](#isar0_field)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_arch_arm64_machine_h__pte_kernel_device(["pte_kernel_device"])
    n_headers_arch_arm64_machine_h__PTE_ATTR(["PTE_ATTR"])
    n_headers_arch_arm64_machine_h__pte_kernel_device --> n_headers_arch_arm64_machine_h__PTE_ATTR
```

## Structs

<a id="port_frame_t"></a>

### `port_frame_t`

`struct` | [headers/arch/arm64/machine.h:20](../../headers/arch/arm64/machine.h#L20)

```c
typedef struct
```

Docstring: Registers saved by the vectors (start.S SAVE_FRAME).

---

## Functions

<a id="port_user_regs_get"></a>

### `port_user_regs_get`

`function` `inline` `static` | [headers/arch/arm64/machine.h:32](../../headers/arch/arm64/machine.h#L32)

```c
static inline void port_user_regs_get(const port_frame_t *f, unsigned long *sp, unsigned long *tls)
```

Docstring: Stack and thread pointer of the program in the kernel.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `sp` | `unsigned long *` |  |  |
| `tls` | `unsigned long *` |  |  |

---

<a id="port_user_regs_start"></a>

### `port_user_regs_start`

`function` `inline` `static` | [headers/arch/arm64/machine.h:38](../../headers/arch/arm64/machine.h#L38)

```c
static inline void port_user_regs_start(port_frame_t *f, unsigned long entry, unsigned long sp)
```

Docstring: Make a cleared frame start a program.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `entry` | `unsigned long` |  |  |
| `sp` | `unsigned long` |  |  |

---

<a id="pte_address"></a>

### `pte_address`

`function` `inline` `static` | [headers/arch/arm64/machine.h:58](../../headers/arch/arm64/machine.h#L58)

```c
static inline unsigned long pte_address(unsigned long pte)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pte` | `unsigned long` |  |  |

**Returns:** `unsigned long`

---

<a id="pte_table"></a>

### `pte_table`

`function` `inline` `static` | [headers/arch/arm64/machine.h:63](../../headers/arch/arm64/machine.h#L63)

```c
static inline unsigned long pte_table(const void *table)
```

Docstring: Entry pointing at the next table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `table` | `void *` |  |  |

**Returns:** `unsigned long`

---

<a id="pte_move"></a>

### `pte_move`

`function` `inline` `static` | [headers/arch/arm64/machine.h:68](../../headers/arch/arm64/machine.h#L68)

```c
static inline unsigned long pte_move(unsigned long pte, const void *page)
```

Docstring: The same permissions on another page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pte` | `unsigned long` |  |  |
| `page` | `void *` |  |  |

**Returns:** `unsigned long`

---

<a id="pte_executable"></a>

### `pte_executable`

`function` `inline` `static` | [headers/arch/arm64/machine.h:72](../../headers/arch/arm64/machine.h#L72)

```c
static inline int pte_executable(unsigned long pte)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pte` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="pte_user_page"></a>

### `pte_user_page`

`function` `inline` `static` | [headers/arch/arm64/machine.h:77](../../headers/arch/arm64/machine.h#L77)

```c
static inline unsigned long pte_user_page(unsigned long pa, int read, int write, int exec)
```

Docstring: Program page; without any permission only the kernel reads it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `unsigned long` |  |  |
| `read` | `int` |  |  |
| `write` | `int` |  |  |
| `exec` | `int` |  |  |

**Returns:** `unsigned long`

---

<a id="pte_kernel_device"></a>

### `pte_kernel_device`

`function` `inline` `static` | [headers/arch/arm64/machine.h:86](../../headers/arch/arm64/machine.h#L86)

```c
static inline unsigned long pte_kernel_device(unsigned long pa)
```

Docstring: Kernel blocks of any size a table level offers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `unsigned long` |  |  |

**Returns:** `unsigned long`

*Calls:* [`PTE_ATTR`](#pte_attr)

---

<a id="pte_kernel_data"></a>

### `pte_kernel_data`

`function` `inline` `static` | [headers/arch/arm64/machine.h:89](../../headers/arch/arm64/machine.h#L89)

```c
static inline unsigned long pte_kernel_data(unsigned long pa)
```

Docstring: Kernel blocks of any size a table level offers.

The platform, not the entry, says which addresses are devices.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `unsigned long` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`pte_kernel_data`](#pte_kernel_data) (headers/arch/riscv64/machine.h:104).

---

<a id="pte_kernel_code"></a>

### `pte_kernel_code`

`function` `inline` `static` | [headers/arch/arm64/machine.h:92](../../headers/arch/arm64/machine.h#L92)

```c
static inline unsigned long pte_kernel_code(unsigned long pa)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `unsigned long` |  |  |

**Returns:** `unsigned long`

---

<a id="port_pte_sync"></a>

### `port_pte_sync`

`function` `inline` `static` | [headers/arch/arm64/machine.h:97](../../headers/arch/arm64/machine.h#L97)

```c
static inline void port_pte_sync(void)
```

Docstring: Entries went from nothing to something.

---

<a id="port_tlb_flush_page"></a>

### `port_tlb_flush_page`

`function` `inline` `static` | [headers/arch/arm64/machine.h:101](../../headers/arch/arm64/machine.h#L101)

```c
static inline void port_tlb_flush_page(unsigned long va)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |

---

<a id="port_tlb_flush_all"></a>

### `port_tlb_flush_all`

`function` `inline` `static` | [headers/arch/arm64/machine.h:105](../../headers/arch/arm64/machine.h#L105)

```c
static inline void port_tlb_flush_all(void)
```

---

<a id="port_translate_with"></a>

### `port_translate_with`

`function` `inline` `static` | [headers/arch/arm64/machine.h:111](../../headers/arch/arm64/machine.h#L111)

```c
static inline void port_translate_with(const unsigned long *l1)
```

Docstring: Translate with another table.

Spaces carry no hardware tag, so every cached translation is dropped.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l1` | `unsigned long *` |  |  |

---

<a id="port_code_clean"></a>

### `port_code_clean`

`function` `inline` `static` | [headers/arch/arm64/machine.h:118](../../headers/arch/arm64/machine.h#L118)

```c
static inline void port_code_clean(const unsigned char *page, unsigned long bytes)
```

Docstring: Make written instructions visible: clean each page, then once port_code_sync.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page` | `unsigned char *` |  |  |
| `bytes` | `unsigned long` |  |  |

---

<a id="port_code_sync"></a>

### `port_code_sync`

`function` `inline` `static` | [headers/arch/arm64/machine.h:122](../../headers/arch/arm64/machine.h#L122)

```c
static inline void port_code_sync(void)
```

---

<a id="port_percpu_set"></a>

### `port_percpu_set`

`function` `inline` `static` | [headers/arch/arm64/machine.h:127](../../headers/arch/arm64/machine.h#L127)

```c
static inline void port_percpu_set(const void *self)
```

Docstring: Tell the kernel which processor it runs on.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `self` | `void *` |  |  |

---

<a id="port_cpu_random_present"></a>

### `port_cpu_random_present`

`function` `inline` `static` | [headers/arch/arm64/machine.h:134](../../headers/arch/arm64/machine.h#L134)

```c
static inline int port_cpu_random_present(void)
```

Docstring: The entropy register belongs to the firmware unless it says otherwise, so randomness comes from a virtio device.

**Returns:** `int`

> **Inherited:** Documentation from [`port_cpu_random_present`](#port_cpu_random_present) (headers/arch/riscv64/machine.h:152).

---

<a id="port_cpu_random"></a>

### `port_cpu_random`

`function` `inline` `static` | [headers/arch/arm64/machine.h:143](../../headers/arch/arm64/machine.h#L143)

```c
static inline int port_cpu_random(unsigned long *out)
```

Docstring: One word from the processor's generator.

The register's encoding is spelled out because the kernel targets processors without it. The condition flags say whether it had a number ready.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `unsigned long *` |  |  |

**Returns:** `int`

---

<a id="port_own_call"></a>

### `port_own_call`

`function` `inline` `static` | [headers/arch/arm64/machine.h:151](../../headers/arch/arm64/machine.h#L151)

```c
static inline int port_own_call(long nr, long *result)
```

Docstring: System calls only this processor has: none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nr` | `long` |  |  |
| `result` | `long *` |  |  |

**Returns:** `int`

---

## Macros

<a id="port_em_machine"></a>

### `PORT_EM_MACHINE`

`macro` | [headers/arch/arm64/machine.h:7](../../headers/arch/arm64/machine.h#L7)

```c
#define PORT_EM_MACHINE
```

---

<a id="port_uts_machine"></a>

### `PORT_UTS_MACHINE`

`macro` | [headers/arch/arm64/machine.h:8](../../headers/arch/arm64/machine.h#L8)

```c
#define PORT_UTS_MACHINE
```

---

<a id="port_hwcap"></a>

### `PORT_HWCAP`

`macro` | [headers/arch/arm64/machine.h:10](../../headers/arch/arm64/machine.h#L10)

```c
#define PORT_HWCAP
```

Docstring: Processor features told to programs: floating point and SIMD.

---

<a id="port_map_gb"></a>

### `PORT_MAP_GB`

`macro` | [headers/arch/arm64/machine.h:14](../../headers/arch/arm64/machine.h#L14)

```c
#define PORT_MAP_GB
```

Docstring: Gigabytes the translation covers from address 0, and the one that holds program mappings: above any RAM or device this port maps.

---

<a id="port_high_gb"></a>

### `PORT_HIGH_GB`

`macro` | [headers/arch/arm64/machine.h:15](../../headers/arch/arm64/machine.h#L15)

```c
#define PORT_HIGH_GB
```

---

<a id="port_low_start"></a>

### `PORT_LOW_START`

`macro` | [headers/arch/arm64/machine.h:17](../../headers/arch/arm64/machine.h#L17)

```c
#define PORT_LOW_START
```

Docstring: First address of the low program window.

---

<a id="port_args"></a>

### `PORT_ARGS`

`macro` | [headers/arch/arm64/machine.h:27](../../headers/arch/arm64/machine.h#L27)

```c
#define PORT_ARGS(f)
```

Docstring: Arguments of a system call, and the place of its number.

---

<a id="port_nr_arg"></a>

### `PORT_NR_ARG`

`macro` | [headers/arch/arm64/machine.h:28](../../headers/arch/arm64/machine.h#L28)

```c
#define PORT_NR_ARG
```

---

<a id="port_return_address"></a>

### `PORT_RETURN_ADDRESS`

`macro` | [headers/arch/arm64/machine.h:29](../../headers/arch/arm64/machine.h#L29)

```c
#define PORT_RETURN_ADDRESS(f)
```

---

<a id="pte_valid"></a>

### `PTE_VALID`

`macro` | [headers/arch/arm64/machine.h:43](../../headers/arch/arm64/machine.h#L43)

```c
#define PTE_VALID
```

---

<a id="pte_table_bits"></a>

### `PTE_TABLE_BITS`

`macro` | [headers/arch/arm64/machine.h:44](../../headers/arch/arm64/machine.h#L44)

```c
#define PTE_TABLE_BITS
```

---

<a id="pte_addr_bits"></a>

### `PTE_ADDR_BITS`

`macro` | [headers/arch/arm64/machine.h:45](../../headers/arch/arm64/machine.h#L45)

```c
#define PTE_ADDR_BITS
```

---

<a id="pte_attr"></a>

### `PTE_ATTR`

`macro` | [headers/arch/arm64/machine.h:46](../../headers/arch/arm64/machine.h#L46)

```c
#define PTE_ATTR(i)
```

*Called by:* [`pte_kernel_device`](#pte_kernel_device)

---

<a id="pte_user"></a>

### `PTE_USER`

`macro` | [headers/arch/arm64/machine.h:47](../../headers/arch/arm64/machine.h#L47)

```c
#define PTE_USER
```

---

<a id="pte_readonly"></a>

### `PTE_READONLY`

`macro` | [headers/arch/arm64/machine.h:48](../../headers/arch/arm64/machine.h#L48)

```c
#define PTE_READONLY
```

---

<a id="pte_inner_shared"></a>

### `PTE_INNER_SHARED`

`macro` | [headers/arch/arm64/machine.h:49](../../headers/arch/arm64/machine.h#L49)

```c
#define PTE_INNER_SHARED
```

---

<a id="pte_accessed"></a>

### `PTE_ACCESSED`

`macro` | [headers/arch/arm64/machine.h:50](../../headers/arch/arm64/machine.h#L50)

```c
#define PTE_ACCESSED
```

---

<a id="pte_pxn"></a>

### `PTE_PXN`

`macro` | [headers/arch/arm64/machine.h:51](../../headers/arch/arm64/machine.h#L51)

```c
#define PTE_PXN
```

---

<a id="pte_uxn"></a>

### `PTE_UXN`

`macro` | [headers/arch/arm64/machine.h:52](../../headers/arch/arm64/machine.h#L52)

```c
#define PTE_UXN
```

---

<a id="pte_borrowed"></a>

### `PTE_BORROWED`

`macro` | [headers/arch/arm64/machine.h:55](../../headers/arch/arm64/machine.h#L55)

```c
#define PTE_BORROWED
```

Docstring: Software bit: the page is the screen's, not the program's.

It is never freed with the program and never writable.

---

<a id="pte_normal"></a>

### `PTE_NORMAL`

`macro` | [headers/arch/arm64/machine.h:56](../../headers/arch/arm64/machine.h#L56)

```c
#define PTE_NORMAL
```

---

<a id="isar0_rndr_shift"></a>

### `ISAR0_RNDR_SHIFT`

`macro` | [headers/arch/arm64/machine.h:131](../../headers/arch/arm64/machine.h#L131)

```c
#define ISAR0_RNDR_SHIFT
```

---

<a id="isar0_field"></a>

### `ISAR0_FIELD`

`macro` | [headers/arch/arm64/machine.h:132](../../headers/arch/arm64/machine.h#L132)

```c
#define ISAR0_FIELD
```

---

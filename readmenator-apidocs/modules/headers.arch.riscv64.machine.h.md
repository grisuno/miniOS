# `headers/arch/riscv64/machine.h`

> Source: [headers/arch/riscv64/machine.h:1](../../headers/arch/riscv64/machine.h#L1) | language `h` | coverage 52.2% | [API index](../index.md)

Docstring: RISC-V (RV64GC, Sv39) behind the names of headers/arch/machine.h.

## Contents

- **Structs:** [`port_frame_t`](#port_frame_t)
- **Functions:** [`port_user_regs_get`](#port_user_regs_get), [`port_user_regs_start`](#port_user_regs_start), [`pte_address`](#pte_address), [`pte_frame`](#pte_frame), [`pte_table`](#pte_table), [`pte_move`](#pte_move), [`pte_executable`](#pte_executable), [`pte_user_page`](#pte_user_page), [`pte_kernel_data`](#pte_kernel_data), [`pte_kernel_device`](#pte_kernel_device), [`pte_kernel_code`](#pte_kernel_code), [`port_tlb_flush_page`](#port_tlb_flush_page), [`port_tlb_flush_all`](#port_tlb_flush_all), [`port_pte_sync`](#port_pte_sync), [`port_translate_with`](#port_translate_with), [`port_code_clean`](#port_code_clean), [`port_code_sync`](#port_code_sync), [`port_percpu_set`](#port_percpu_set), [`port_cpu_random_present`](#port_cpu_random_present), [`port_cpu_random`](#port_cpu_random), [`port_own_call`](#port_own_call)
- **Macros:** [`PORT_EM_MACHINE`](#port_em_machine), [`PORT_UTS_MACHINE`](#port_uts_machine), [`PORT_HWCAP`](#port_hwcap), [`PORT_MAP_GB`](#port_map_gb), [`PORT_HIGH_GB`](#port_high_gb), [`PORT_LOW_START`](#port_low_start), [`PORT_ALIAS_GB`](#port_alias_gb), [`PORT_ARGS`](#port_args), [`PORT_NR_ARG`](#port_nr_arg), [`PORT_RETURN_ADDRESS`](#port_return_address), [`PORT_FRAME_SP`](#port_frame_sp), [`PORT_FRAME_TP`](#port_frame_tp), [`PTE_VALID`](#pte_valid), [`PTE_READ`](#pte_read), [`PTE_WRITE`](#pte_write), [`PTE_EXEC`](#pte_exec), [`PTE_USER`](#pte_user), [`PTE_GLOBAL`](#pte_global), [`PTE_USED`](#pte_used), [`PTE_BORROWED`](#pte_borrowed), [`PTE_FLAG_BITS`](#pte_flag_bits), [`PTE_FRAME_BITS`](#pte_frame_bits), [`LINUX_RISCV_FLUSH_ICACHE`](#linux_riscv_flush_icache)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_arch_riscv64_machine_h__pte_table(["pte_table"])
    n_headers_arch_riscv64_machine_h__pte_frame(["pte_frame"])
    n_headers_arch_riscv64_machine_h__pte_move(["pte_move"])
    n_headers_arch_riscv64_machine_h__pte_user_page(["pte_user_page"])
    n_headers_arch_riscv64_machine_h__pte_kernel_data(["pte_kernel_data"])
    n_headers_arch_riscv64_machine_h__pte_kernel_device(["pte_kernel_device"])
    n_headers_arch_riscv64_machine_h__pte_kernel_code(["pte_kernel_code"])
    n_headers_arch_riscv64_machine_h__port_pte_sync(["port_pte_sync"])
    n_headers_arch_riscv64_machine_h__port_tlb_flush_all(["port_tlb_flush_all"])
    n_headers_arch_riscv64_machine_h__port_own_call(["port_own_call"])
    n_headers_arch_riscv64_machine_h__port_code_sync(["port_code_sync"])
    n_headers_arch_riscv64_machine_h__pte_table --> n_headers_arch_riscv64_machine_h__pte_frame
    n_headers_arch_riscv64_machine_h__pte_move --> n_headers_arch_riscv64_machine_h__pte_frame
    n_headers_arch_riscv64_machine_h__pte_user_page --> n_headers_arch_riscv64_machine_h__pte_frame
    n_headers_arch_riscv64_machine_h__pte_kernel_data --> n_headers_arch_riscv64_machine_h__pte_frame
    n_headers_arch_riscv64_machine_h__pte_kernel_device --> n_headers_arch_riscv64_machine_h__pte_kernel_data
    n_headers_arch_riscv64_machine_h__pte_kernel_code --> n_headers_arch_riscv64_machine_h__pte_frame
    n_headers_arch_riscv64_machine_h__port_pte_sync --> n_headers_arch_riscv64_machine_h__port_tlb_flush_all
    n_headers_arch_riscv64_machine_h__port_own_call --> n_headers_arch_riscv64_machine_h__port_code_sync
```

## Structs

<a id="port_frame_t"></a>

### `port_frame_t`

`struct` | [headers/arch/riscv64/machine.h:26](../../headers/arch/riscv64/machine.h#L26)

```c
typedef struct
```

Docstring: Registers saved at a trap (start.S); x[0] is unused.

---

## Functions

<a id="port_user_regs_get"></a>

### `port_user_regs_get`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:41](../../headers/arch/riscv64/machine.h#L41)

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

`function` `inline` `static` | [headers/arch/riscv64/machine.h:47](../../headers/arch/riscv64/machine.h#L47)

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

`function` `inline` `static` | [headers/arch/riscv64/machine.h:68](../../headers/arch/riscv64/machine.h#L68)

```c
static inline unsigned long pte_address(unsigned long pte)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pte` | `unsigned long` |  |  |

**Returns:** `unsigned long`

---

<a id="pte_frame"></a>

### `pte_frame`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:72](../../headers/arch/riscv64/machine.h#L72)

```c
static inline unsigned long pte_frame(unsigned long pa)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `unsigned long` |  |  |

**Returns:** `unsigned long`

*Called by:* [`pte_kernel_code`](#pte_kernel_code), [`pte_kernel_data`](#pte_kernel_data), [`pte_move`](#pte_move), [`pte_table`](#pte_table), [`pte_user_page`](#pte_user_page)

---

<a id="pte_table"></a>

### `pte_table`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:77](../../headers/arch/riscv64/machine.h#L77)

```c
static inline unsigned long pte_table(const void *table)
```

Docstring: Entry pointing at the next table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `table` | `void *` |  |  |

**Returns:** `unsigned long`

*Calls:* [`pte_frame`](#pte_frame)

---

<a id="pte_move"></a>

### `pte_move`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:82](../../headers/arch/riscv64/machine.h#L82)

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

*Calls:* [`pte_frame`](#pte_frame)

---

<a id="pte_executable"></a>

### `pte_executable`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:86](../../headers/arch/riscv64/machine.h#L86)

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

`function` `inline` `static` | [headers/arch/riscv64/machine.h:93](../../headers/arch/riscv64/machine.h#L93)

```c
static inline unsigned long pte_user_page(unsigned long pa, int read, int write, int exec)
```

Docstring: Program page; without any permission only the kernel reads it.

An entry that cannot be read or executed would mean "next table", and a writable page has to be readable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `unsigned long` |  |  |
| `read` | `int` |  |  |
| `write` | `int` |  |  |
| `exec` | `int` |  |  |

**Returns:** `unsigned long`

*Calls:* [`pte_frame`](#pte_frame)

---

<a id="pte_kernel_data"></a>

### `pte_kernel_data`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:104](../../headers/arch/riscv64/machine.h#L104)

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

*Calls:* [`pte_frame`](#pte_frame)

*Called by:* [`pte_kernel_device`](#pte_kernel_device)

---

<a id="pte_kernel_device"></a>

### `pte_kernel_device`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:107](../../headers/arch/riscv64/machine.h#L107)

```c
static inline unsigned long pte_kernel_device(unsigned long pa)
```

Docstring: Kernel blocks of any size a table level offers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `unsigned long` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`pte_kernel_device`](#pte_kernel_device) (headers/arch/arm64/machine.h:86).

*Calls:* [`pte_kernel_data`](#pte_kernel_data)

---

<a id="pte_kernel_code"></a>

### `pte_kernel_code`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:110](../../headers/arch/riscv64/machine.h#L110)

```c
static inline unsigned long pte_kernel_code(unsigned long pa)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `unsigned long` |  |  |

**Returns:** `unsigned long`

*Calls:* [`pte_frame`](#pte_frame)

---

<a id="port_tlb_flush_page"></a>

### `port_tlb_flush_page`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:114](../../headers/arch/riscv64/machine.h#L114)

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

`function` `inline` `static` | [headers/arch/riscv64/machine.h:118](../../headers/arch/riscv64/machine.h#L118)

```c
static inline void port_tlb_flush_all(void)
```

*Called by:* [`port_pte_sync`](#port_pte_sync)

---

<a id="port_pte_sync"></a>

### `port_pte_sync`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:124](../../headers/arch/riscv64/machine.h#L124)

```c
static inline void port_pte_sync(void)
```

Docstring: Entries went from nothing to something.

A processor may have remembered the nothing.

*Calls:* [`port_tlb_flush_all`](#port_tlb_flush_all)

---

<a id="port_translate_with"></a>

### `port_translate_with`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:130](../../headers/arch/riscv64/machine.h#L130)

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

`function` `inline` `static` | [headers/arch/riscv64/machine.h:137](../../headers/arch/riscv64/machine.h#L137)

```c
static inline void port_code_clean(const unsigned char *page, unsigned long bytes)
```

Docstring: Make written instructions visible: clean each page, then once port_code_sync. fence.i does both here.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page` | `unsigned char *` |  |  |
| `bytes` | `unsigned long` |  |  |

---

<a id="port_code_sync"></a>

### `port_code_sync`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:141](../../headers/arch/riscv64/machine.h#L141)

```c
static inline void port_code_sync(void)
```

*Called by:* [`port_own_call`](#port_own_call)

---

<a id="port_percpu_set"></a>

### `port_percpu_set`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:146](../../headers/arch/riscv64/machine.h#L146)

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

`function` `inline` `static` | [headers/arch/riscv64/machine.h:152](../../headers/arch/riscv64/machine.h#L152)

```c
static inline int port_cpu_random_present(void)
```

Docstring: The entropy register belongs to the firmware unless it says otherwise, so randomness comes from a virtio device.

**Returns:** `int`

---

<a id="port_cpu_random"></a>

### `port_cpu_random`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:155](../../headers/arch/riscv64/machine.h#L155)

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

> **Inherited:** Documentation from [`port_cpu_random`](#port_cpu_random) (headers/arch/arm64/machine.h:143).

---

<a id="port_own_call"></a>

### `port_own_call`

`function` `inline` `static` | [headers/arch/riscv64/machine.h:162](../../headers/arch/riscv64/machine.h#L162)

```c
static inline int port_own_call(long nr, long *result)
```

Docstring: The entropy register belongs to the firmware unless it says * otherwise, so randomness comes from a virtio device. static inline int port_cpu_random_present(void) { return 0; } static inline int port_cpu_random(unsigned long *out) { out = 0; return 0; } /** Docstring: riscv_flush_icache: programs that write code call it. define LINUX_RISCV_FLUSH_ICACHE 259

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nr` | `long` |  |  |
| `result` | `long *` |  |  |

**Returns:** `int`

*Calls:* [`port_code_sync`](#port_code_sync)

---

## Macros

<a id="port_em_machine"></a>

### `PORT_EM_MACHINE`

`macro` | [headers/arch/riscv64/machine.h:8](../../headers/arch/riscv64/machine.h#L8)

```c
#define PORT_EM_MACHINE
```

---

<a id="port_uts_machine"></a>

### `PORT_UTS_MACHINE`

`macro` | [headers/arch/riscv64/machine.h:9](../../headers/arch/riscv64/machine.h#L9)

```c
#define PORT_UTS_MACHINE
```

---

<a id="port_hwcap"></a>

### `PORT_HWCAP`

`macro` | [headers/arch/riscv64/machine.h:12](../../headers/arch/riscv64/machine.h#L12)

```c
#define PORT_HWCAP
```

Docstring: Processor features told to programs: one bit per extension letter, here I, M, A, F, D and C.

---

<a id="port_map_gb"></a>

### `PORT_MAP_GB`

`macro` | [headers/arch/riscv64/machine.h:16](../../headers/arch/riscv64/machine.h#L16)

```c
#define PORT_MAP_GB
```

Docstring: Gigabytes the translation covers from address 0, and the one that holds program mappings: above any RAM or device this port maps.

---

<a id="port_high_gb"></a>

### `PORT_HIGH_GB`

`macro` | [headers/arch/riscv64/machine.h:17](../../headers/arch/riscv64/machine.h#L17)

```c
#define PORT_HIGH_GB
```

---

<a id="port_low_start"></a>

### `PORT_LOW_START`

`macro` | [headers/arch/riscv64/machine.h:20](../../headers/arch/riscv64/machine.h#L20)

```c
#define PORT_LOW_START
```

Docstring: First address of the low program window: static Linux executables are linked there.

---

<a id="port_alias_gb"></a>

### `PORT_ALIAS_GB`

`macro` | [headers/arch/riscv64/machine.h:23](../../headers/arch/riscv64/machine.h#L23)

```c
#define PORT_ALIAS_GB
```

Docstring: The first gigabyte again, for devices that sit where programs live.

---

<a id="port_args"></a>

### `PORT_ARGS`

`macro` | [headers/arch/riscv64/machine.h:34](../../headers/arch/riscv64/machine.h#L34)

```c
#define PORT_ARGS(f)
```

Docstring: Arguments of a system call (a0) and the place of its number (a7).

---

<a id="port_nr_arg"></a>

### `PORT_NR_ARG`

`macro` | [headers/arch/riscv64/machine.h:35](../../headers/arch/riscv64/machine.h#L35)

```c
#define PORT_NR_ARG
```

---

<a id="port_return_address"></a>

### `PORT_RETURN_ADDRESS`

`macro` | [headers/arch/riscv64/machine.h:36](../../headers/arch/riscv64/machine.h#L36)

```c
#define PORT_RETURN_ADDRESS(f)
```

---

<a id="port_frame_sp"></a>

### `PORT_FRAME_SP`

`macro` | [headers/arch/riscv64/machine.h:37](../../headers/arch/riscv64/machine.h#L37)

```c
#define PORT_FRAME_SP
```

---

<a id="port_frame_tp"></a>

### `PORT_FRAME_TP`

`macro` | [headers/arch/riscv64/machine.h:38](../../headers/arch/riscv64/machine.h#L38)

```c
#define PORT_FRAME_TP
```

---

<a id="pte_valid"></a>

### `PTE_VALID`

`macro` | [headers/arch/riscv64/machine.h:53](../../headers/arch/riscv64/machine.h#L53)

```c
#define PTE_VALID
```

---

<a id="pte_read"></a>

### `PTE_READ`

`macro` | [headers/arch/riscv64/machine.h:54](../../headers/arch/riscv64/machine.h#L54)

```c
#define PTE_READ
```

---

<a id="pte_write"></a>

### `PTE_WRITE`

`macro` | [headers/arch/riscv64/machine.h:55](../../headers/arch/riscv64/machine.h#L55)

```c
#define PTE_WRITE
```

---

<a id="pte_exec"></a>

### `PTE_EXEC`

`macro` | [headers/arch/riscv64/machine.h:56](../../headers/arch/riscv64/machine.h#L56)

```c
#define PTE_EXEC
```

---

<a id="pte_user"></a>

### `PTE_USER`

`macro` | [headers/arch/riscv64/machine.h:57](../../headers/arch/riscv64/machine.h#L57)

```c
#define PTE_USER
```

---

<a id="pte_global"></a>

### `PTE_GLOBAL`

`macro` | [headers/arch/riscv64/machine.h:58](../../headers/arch/riscv64/machine.h#L58)

```c
#define PTE_GLOBAL
```

---

<a id="pte_used"></a>

### `PTE_USED`

`macro` | [headers/arch/riscv64/machine.h:61](../../headers/arch/riscv64/machine.h#L61)

```c
#define PTE_USED
```

Docstring: Accessed and dirty, set from the start: some processors trap to have them set.

---

<a id="pte_borrowed"></a>

### `PTE_BORROWED`

`macro` | [headers/arch/riscv64/machine.h:64](../../headers/arch/riscv64/machine.h#L64)

```c
#define PTE_BORROWED
```

Docstring: Software bit: the page is the screen's, not the program's.

It is never freed with the program and never writable.

---

<a id="pte_flag_bits"></a>

### `PTE_FLAG_BITS`

`macro` | [headers/arch/riscv64/machine.h:65](../../headers/arch/riscv64/machine.h#L65)

```c
#define PTE_FLAG_BITS
```

---

<a id="pte_frame_bits"></a>

### `PTE_FRAME_BITS`

`macro` | [headers/arch/riscv64/machine.h:66](../../headers/arch/riscv64/machine.h#L66)

```c
#define PTE_FRAME_BITS
```

---

<a id="linux_riscv_flush_icache"></a>

### `LINUX_RISCV_FLUSH_ICACHE`

`macro` | [headers/arch/riscv64/machine.h:161](../../headers/arch/riscv64/machine.h#L161)

```c
#define LINUX_RISCV_FLUSH_ICACHE
```

Docstring: riscv_flush_icache: programs that write code call it.

---

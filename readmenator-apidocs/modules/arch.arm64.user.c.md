# `arch/arm64/user.c`

> Source: [arch/arm64/user.c:1](../../arch/arm64/user.c#L1) | language `c` | coverage 34.7% | [API index](../index.md)

Docstring: EL0 address space, ELF loader and exceptions of the AArch64

## Contents

- **Structs:** [`Elf64_Phdr`](#elf64_phdr), [`uregion_t`](#uregion_t), [`uspace`](#uspace)
- **Functions:** [`arm64_user_tables`](#arm64_user_tables), [`arm64_space_shell`](#arm64_space_shell), [`arm64_space_new`](#arm64_space_new), [`arm64_space_share`](#arm64_space_share), [`arm64_space_current`](#arm64_space_current), [`arm64_space_use`](#arm64_space_use), [`arm64_user_data_max`](#arm64_user_data_max), [`arm64_user_unmap`](#arm64_user_unmap), [`arm64_user_map`](#arm64_user_map), [`arm64_user_protect`](#arm64_user_protect), [`arm64_user_mark_file`](#arm64_user_mark_file), [`arm64_user_discard`](#arm64_user_discard), [`arm64_user_brk`](#arm64_user_brk), [`arm64_user_poke`](#arm64_user_poke), [`user_range_ok`](#user_range_ok), [`arm64_user_writable`](#arm64_user_writable), [`user_str_ok`](#user_str_ok), [`arm64_space_fork`](#arm64_space_fork), [`arm64_space_empty_shell`](#arm64_space_empty_shell), [`arm64_space_delete`](#arm64_space_delete), [`load_exec_elf`](#load_exec_elf), [`arm64_user_stack`](#arm64_user_stack), [`k_exec_user`](#k_exec_user), [`arm64_user_owns`](#arm64_user_owns), [`arm64_user_sync`](#arm64_user_sync), [`arm64_user_irq`](#arm64_user_irq)
- **Macros:** [`TABLE_ENTRIES`](#table_entries), [`GB`](#gb), [`MB2`](#mb2), [`LOW_START`](#low_start), [`LOW_END`](#low_end), [`PIE_BASE`](#pie_base), [`HIGH_GB`](#high_gb), [`SURFACE_START`](#surface_start), [`SURFACE_END`](#surface_end), [`HIGH_START`](#high_start), [`HIGH_END`](#high_end), [`STACK_BYTES`](#stack_bytes), [`STACK_TOP`](#stack_top), [`STACK_GUARD`](#stack_guard), [`UPROT_FILE`](#uprot_file), [`DESC_TABLE`](#desc_table), [`DESC_PAGE`](#desc_page), [`DESC_BLOCK`](#desc_block), [`DESC_ADDR`](#desc_addr), [`DESC_ATTR`](#desc_attr), [`DESC_EL0`](#desc_el0), [`DESC_RO`](#desc_ro), [`DESC_INNER`](#desc_inner), [`DESC_AF`](#desc_af), [`DESC_PXN`](#desc_pxn), [`DESC_UXN`](#desc_uxn), [`DESC_BORROWED`](#desc_borrowed), [`EC_ILLEGAL`](#ec_illegal), [`EC_SVC`](#ec_svc), [`EC_INSN_ABORT`](#ec_insn_abort), [`EC_DATA_ABORT`](#ec_data_abort), [`ESR_WNR`](#esr_wnr), [`EM_AARCH64`](#em_aarch64), [`PT_LOAD`](#pt_load), [`PT_INTERP`](#pt_interp), [`PF_X`](#pf_x), [`PF_W`](#pf_w), [`PF_R`](#pf_r), [`ARGV_BYTES_MAX`](#argv_bytes_max), [`ARGV_COUNT_MAX`](#argv_count_max), [`AUX_PAIRS`](#aux_pairs), [`E_NOMEM`](#e_nomem), [`E_ACCES`](#e_acces), [`E_INVAL`](#e_inval), [`REGIONS_MAX`](#regions_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class Elf64_Phdr
    <<struct>> Elf64_Phdr
    class uregion_t
    <<struct>> uregion_t
    class uspace
    <<struct>> uspace
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_arm64_user_c__arm64_user_map(["arm64_user_map"])
    n_arch_arm64_user_c__arm64_user_unmap(["arm64_user_unmap"])
    n_arch_arm64_user_c__arm64_user_brk(["arm64_user_brk"])
    n_arch_arm64_user_c__user_str_ok(["user_str_ok"])
    n_arch_arm64_user_c__user_range_ok(["user_range_ok"])
    n_arch_arm64_user_c__arm64_space_fork(["arm64_space_fork"])
    n_arch_arm64_user_c__arm64_space_delete(["arm64_space_delete"])
    n_arch_arm64_user_c__arm64_space_new(["arm64_space_new"])
    n_arch_arm64_user_c__arm64_space_empty_shell(["arm64_space_empty_shell"])
    n_arch_arm64_user_c__arm64_space_use(["arm64_space_use"])
    n_arch_arm64_user_c__k_exec_user(["k_exec_user"])
    n_arch_arm64_user_c__arm64_user_stack(["arm64_user_stack"])
    n_arch_arm64_user_c__REGIONS_MAX(["REGIONS_MAX"])
    n_headers_sched_h____attribute__["sched.__attribute__"]
    n_arch_arm64_user_h__UPAGE_UP["user.UPAGE_UP"]
    n_arch_arm64_user_c__arm64_user_protect(["arm64_user_protect"])
    n_arch_arm64_user_c__arm64_user_discard(["arm64_user_discard"])
    n_arch_arm64_user_h__arm64_program_begin["user.arm64_program_begin"]
    n_arch_arm64_user_h__arm64_program_end["user.arm64_program_end"]
    n_arch_arm64_user_h__arm64_syscall_finish["user.arm64_syscall_finish"]
    n_arch_arm64_user_h__arm64_syscall_start["user.arm64_syscall_start"]
    n_arch_arm64_user_h__arm64_user_enter["user.arm64_user_enter"]
    n_progs_doomgeneric_r_main_h__void["r_main.void"]
    n_arch_arm64_user_c__arm64_user_sync(["arm64_user_sync"])
    n_arch_arm64_user_h__arm64_desktop_turn["user.arm64_desktop_turn"]
    n_arch_arm64_user_h__arm64_syscall["user.arm64_syscall"]
    n_arch_arm64_user_c__arm64_user_irq(["arm64_user_irq"])
    n_arch_arm64_user_h__arm64_check_interrupt["user.arm64_check_interrupt"]
    n_headers_sched_h__yield["sched.yield"]
    n_arch_arm64_user_c__arm64_user_map --> n_arch_arm64_user_c__arm64_user_unmap
    n_arch_arm64_user_c__arm64_user_brk --> n_arch_arm64_user_c__arm64_user_unmap
    n_arch_arm64_user_c__user_str_ok --> n_arch_arm64_user_c__user_range_ok
    n_arch_arm64_user_c__arm64_space_fork --> n_arch_arm64_user_c__arm64_space_delete
    n_arch_arm64_user_c__arm64_space_fork --> n_arch_arm64_user_c__arm64_space_new
    n_arch_arm64_user_c__arm64_space_empty_shell --> n_arch_arm64_user_c__arm64_space_use
    n_arch_arm64_user_c__arm64_space_delete --> n_arch_arm64_user_c__arm64_space_use
    n_arch_arm64_user_c__k_exec_user --> n_arch_arm64_user_c__arm64_user_stack
    n_arch_arm64_user_c__REGIONS_MAX -.-> n_headers_sched_h____attribute__
    n_arch_arm64_user_c__arm64_user_unmap -.-> n_arch_arm64_user_h__UPAGE_UP
    n_arch_arm64_user_c__arm64_user_map -.-> n_arch_arm64_user_h__UPAGE_UP
    n_arch_arm64_user_c__arm64_user_protect -.-> n_arch_arm64_user_h__UPAGE_UP
    n_arch_arm64_user_c__arm64_user_discard -.-> n_arch_arm64_user_h__UPAGE_UP
    n_arch_arm64_user_c__arm64_user_brk -.-> n_arch_arm64_user_h__UPAGE_UP
    n_arch_arm64_user_c__k_exec_user -.-> n_arch_arm64_user_h__arm64_program_begin
    n_arch_arm64_user_c__k_exec_user -.-> n_arch_arm64_user_h__arm64_program_end
    n_arch_arm64_user_c__k_exec_user -.-> n_arch_arm64_user_h__arm64_syscall_finish
    n_arch_arm64_user_c__k_exec_user -.-> n_arch_arm64_user_h__arm64_syscall_start
    n_arch_arm64_user_c__k_exec_user -.-> n_arch_arm64_user_h__arm64_user_enter
    n_arch_arm64_user_c__k_exec_user -.-> n_progs_doomgeneric_r_main_h__void
    n_arch_arm64_user_c__arm64_user_sync -.-> n_arch_arm64_user_h__arm64_desktop_turn
    n_arch_arm64_user_c__arm64_user_sync -.-> n_arch_arm64_user_h__arm64_syscall
    n_arch_arm64_user_c__arm64_user_irq -.-> n_arch_arm64_user_h__arm64_check_interrupt
    n_arch_arm64_user_c__arm64_user_irq -.-> n_headers_sched_h__yield
```

## Structs

<a id="elf64_phdr"></a>

### `Elf64_Phdr`

`struct` | [arch/arm64/user.c:81](../../arch/arm64/user.c#L81)

```c
typedef struct
```

Docstring: ELF64 program header.

---

<a id="uregion_t"></a>

### `uregion_t`

`struct` | [arch/arm64/user.c:92](../../arch/arm64/user.c#L92)

```c
typedef struct
```

Docstring: A mapped range.

The table is unordered; ranges never overlap.

---

<a id="uspace"></a>

### `uspace`

`struct` | [arch/arm64/user.c:101](../../arch/arm64/user.c#L101)

```c
struct uspace
```

Docstring: Everything that makes one program's address space.

The tables come first: each needs a page of its own. l1 is the whole translation; the kernel's part of it is the same in every space.

---

## Functions

<a id="arm64_user_tables"></a>

### `arm64_user_tables`

`function` | [arch/arm64/user.c:135](../../arch/arm64/user.c#L135)

```c
void arm64_user_tables(unsigned long *l1)
```

Docstring: Hook the program windows into the boot page table; runs before the MMU is on. l1 maps one gigabyte per entry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l1` | `unsigned long *` |  |  |

> **Inherited:** Documentation from [`arm64_user_tables`](#arm64_user_tables) (arch/arm64/user.h:25).

---

<a id="arm64_space_shell"></a>

### `arm64_space_shell`

`function` | [arch/arm64/user.c:140](../../arch/arm64/user.c#L140)

```c
uspace_t *arm64_space_shell(void)
```

**Returns:** `uspace_t *`

---

<a id="arm64_space_new"></a>

### `arm64_space_new`

`function` | [arch/arm64/user.c:144](../../arch/arm64/user.c#L144)

```c
uspace_t *arm64_space_new(void)
```

**Returns:** `uspace_t *`

*Called by:* [`arm64_space_fork`](#arm64_space_fork)

---

<a id="arm64_space_share"></a>

### `arm64_space_share`

`function` | [arch/arm64/user.c:154](../../arch/arm64/user.c#L154)

```c
uspace_t *arm64_space_share(uspace_t *sp)
```

Docstring: One more user of a space, and one less: the last frees it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

**Returns:** `uspace_t *`

> **Inherited:** Documentation from [`arm64_space_share`](#arm64_space_share) (arch/arm64/user.h:35).

---

<a id="arm64_space_current"></a>

### `arm64_space_current`

`function` | [arch/arm64/user.c:159](../../arch/arm64/user.c#L159)

```c
uspace_t *arm64_space_current(void)
```

**Returns:** `uspace_t *`

---

<a id="arm64_space_use"></a>

### `arm64_space_use`

`function` | [arch/arm64/user.c:165](../../arch/arm64/user.c#L165)

```c
void arm64_space_use(uspace_t *sp)
```

Docstring: Spaces carry no hardware tag, so a change drops every cached translation.

Kernel addresses mean the same before and after.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

*Called by:* [`arm64_space_delete`](#arm64_space_delete), [`arm64_space_empty_shell`](#arm64_space_empty_shell)

---

<a id="arm64_user_data_max"></a>

### `arm64_user_data_max`

`function` | [arch/arm64/user.c:277](../../arch/arm64/user.c#L277)

```c
void arm64_user_data_max(unsigned long bytes)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `unsigned long` |  |  |

---

<a id="arm64_user_unmap"></a>

### `arm64_user_unmap`

`function` | [arch/arm64/user.c:288](../../arch/arm64/user.c#L288)

```c
long arm64_user_unmap(unsigned long addr, unsigned long len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `long`

*Calls:* [`UPAGE_UP`](arch.arm64.user.h.md#upage_up)

*Called by:* [`arm64_user_brk`](#arm64_user_brk), [`arm64_user_map`](#arm64_user_map)

---

<a id="arm64_user_map"></a>

### `arm64_user_map`

`function` | [arch/arm64/user.c:304](../../arch/arm64/user.c#L304)

```c
long arm64_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |
| `prot` | `unsigned` |  |  |
| `fixed` | `int` |  |  |

**Returns:** `long`

*Calls:* [`arm64_user_unmap`](#arm64_user_unmap), [`UPAGE_UP`](arch.arm64.user.h.md#upage_up)

---

<a id="arm64_user_protect"></a>

### `arm64_user_protect`

`function` | [arch/arm64/user.c:327](../../arch/arm64/user.c#L327)

```c
long arm64_user_protect(unsigned long addr, unsigned long len, unsigned prot)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |
| `prot` | `unsigned` |  |  |

**Returns:** `long`

*Calls:* [`UPAGE_UP`](arch.arm64.user.h.md#upage_up)

---

<a id="arm64_user_mark_file"></a>

### `arm64_user_mark_file`

`function` | [arch/arm64/user.c:351](../../arch/arm64/user.c#L351)

```c
void arm64_user_mark_file(unsigned long addr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |

---

<a id="arm64_user_discard"></a>

### `arm64_user_discard`

`function` | [arch/arm64/user.c:358](../../arch/arm64/user.c#L358)

```c
long arm64_user_discard(unsigned long addr, unsigned long len)
```

Docstring: MADV_DONTNEED: anonymous pages are zero again when next touched.

Pages with a file's or the program's own bytes stay as they are.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `long`

*Calls:* [`UPAGE_UP`](arch.arm64.user.h.md#upage_up)

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_user_brk"></a>

### `arm64_user_brk`

`function` | [arch/arm64/user.c:369](../../arch/arm64/user.c#L369)

```c
long arm64_user_brk(unsigned long end)
```

Docstring: Address-space calls.

Addresses are page aligned and results negative Linux errno values on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `end` | `unsigned long` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`arm64_user_brk`](#arm64_user_brk) (arch/arm64/user.h:47).

*Calls:* [`arm64_user_unmap`](#arm64_user_unmap), [`UPAGE_UP`](arch.arm64.user.h.md#upage_up)

---

<a id="arm64_user_poke"></a>

### `arm64_user_poke`

`function` | [arch/arm64/user.c:382](../../arch/arm64/user.c#L382)

```c
int arm64_user_poke(unsigned long va, const void *src, unsigned long len)
```

Docstring: Copy into program memory whatever its protection.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |
| `src` | `void *` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_user_poke`](#arm64_user_poke) (arch/arm64/user.h:59).

---

<a id="user_range_ok"></a>

### `user_range_ok`

`function` | [arch/arm64/user.c:404](../../arch/arm64/user.c#L404)

```c
int user_range_ok(unsigned long p, unsigned long len)
```

Docstring: Validate a range handed to the kernel and give it pages, so the kernel's own reads cannot fault.

For writes see arm64_user_writable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

*Called by:* [`user_str_ok`](#user_str_ok)

---

<a id="arm64_user_writable"></a>

### `arm64_user_writable`

`function` | [arch/arm64/user.c:414](../../arch/arm64/user.c#L414)

```c
int arm64_user_writable(unsigned long p, unsigned long len)
```

Docstring: 1 when every page of the range may be written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_user_writable`](#arm64_user_writable) (arch/arm64/user.h:57).

---

<a id="user_str_ok"></a>

### `user_str_ok`

`function` | [arch/arm64/user.c:423](../../arch/arm64/user.c#L423)

```c
int user_str_ok(unsigned long p, unsigned long maxlen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `maxlen` | `unsigned long` |  |  |

**Returns:** `int`

*Calls:* [`user_range_ok`](#user_range_ok)

---

<a id="arm64_space_fork"></a>

### `arm64_space_fork`

`function` | [arch/arm64/user.c:485](../../arch/arm64/user.c#L485)

```c
uspace_t *arm64_space_fork(void)
```

Docstring: Copy of the space in use; 0 without memory.

**Returns:** `uspace_t *`

> **Inherited:** Documentation from [`arm64_space_fork`](#arm64_space_fork) (arch/arm64/user.h:38).

*Calls:* [`arm64_space_delete`](#arm64_space_delete), [`arm64_space_new`](#arm64_space_new)

---

<a id="arm64_space_empty_shell"></a>

### `arm64_space_empty_shell`

`function` | [arch/arm64/user.c:502](../../arch/arm64/user.c#L502)

```c
void arm64_space_empty_shell(void)
```

Docstring: Free the memory in the shell's space, which nobody uses.

> **Inherited:** Documentation from [`arm64_space_empty_shell`](#arm64_space_empty_shell) (arch/arm64/user.h:40).

*Calls:* [`arm64_space_use`](#arm64_space_use)

---

<a id="arm64_space_delete"></a>

### `arm64_space_delete`

`function` | [arch/arm64/user.c:509](../../arch/arm64/user.c#L509)

```c
void arm64_space_delete(uspace_t *sp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

*Calls:* [`arm64_space_use`](#arm64_space_use)

*Called by:* [`arm64_space_fork`](#arm64_space_fork)

---

<a id="load_exec_elf"></a>

### `load_exec_elf`

`function` | [arch/arm64/user.c:561](../../arch/arm64/user.c#L561)

```c
void *load_exec_elf(void *data, unsigned size)
```

ET_REL relocatable .o

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `void *` |  |  |
| `size` | `unsigned` |  |  |

**Returns:** `void *`

> **Inherited:** Documentation from [`load_exec_elf`](#load_exec_elf) (headers/kernel.h:740).

---

<a id="arm64_user_stack"></a>

### `arm64_user_stack`

`function` | [arch/arm64/user.c:649](../../arch/arm64/user.c#L649)

```c
unsigned long arm64_user_stack(int argc, char **argv, char **envp)
```

Docstring: Entry stack of the loaded program; 0 after printing why not. envp 0 gives the environment of a login.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |
| `envp` | `char **` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`arm64_user_stack`](#arm64_user_stack) (arch/arm64/user.h:43).

*Called by:* [`k_exec_user`](#k_exec_user)

---

<a id="k_exec_user"></a>

### `k_exec_user`

`function` | [arch/arm64/user.c:664](../../arch/arm64/user.c#L664)

```c
int k_exec_user(void *entry, int argc, char **argv)
```

========== Process execution (Linux ELF binaries) ==========

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `entry` | `void *` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`k_exec_user`](#k_exec_user) (headers/kernel.h:630).

*Calls:* [`arm64_user_stack`](#arm64_user_stack), [`arm64_program_begin`](arch.arm64.user.h.md#arm64_program_begin), [`arm64_program_end`](arch.arm64.user.h.md#arm64_program_end), [`arm64_syscall_finish`](arch.arm64.user.h.md#arm64_syscall_finish), [`arm64_syscall_start`](arch.arm64.user.h.md#arm64_syscall_start), [`arm64_user_enter`](arch.arm64.user.h.md#arm64_user_enter), [`void`](progs.doomgeneric.r_main.h.md#void)

---

<a id="arm64_user_owns"></a>

### `arm64_user_owns`

`function` | [arch/arm64/user.c:688](../../arch/arm64/user.c#L688)

```c
int arm64_user_owns(unsigned long va)
```

Docstring: 1 when va belongs to the running program: a kernel fault there is the program's fault.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_user_owns`](#arm64_user_owns) (arch/arm64/user.h:84).

---

<a id="arm64_user_sync"></a>

### `arm64_user_sync`

`function` | [arch/arm64/user.c:699](../../arch/arm64/user.c#L699)

```c
void arm64_user_sync(arm64_frame_t *f, unsigned long esr, unsigned long far)
```

Docstring: Synchronous exception from EL0: a system call, a first touch of a page, or an error that ends the program.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |
| `esr` | `unsigned long` |  |  |
| `far` | `unsigned long` |  |  |

*Calls:* [`arm64_desktop_turn`](arch.arm64.user.h.md#arm64_desktop_turn), [`arm64_syscall`](arch.arm64.user.h.md#arm64_syscall)

---

<a id="arm64_user_irq"></a>

### `arm64_user_irq`

`function` | [arch/arm64/user.c:723](../../arch/arm64/user.c#L723)

```c
void arm64_user_irq(arm64_frame_t *f)
```

Docstring: Interrupt from EL0.

Ctrl+C is noticed here when the program computes without calling the kernel; a graphics program gets it as a key. This is also where a program that never waits gives the others their turn.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |

*Calls:* [`arm64_check_interrupt`](arch.arm64.user.h.md#arm64_check_interrupt), [`yield`](headers.sched.h.md#yield)

---

## Macros

<a id="table_entries"></a>

### `TABLE_ENTRIES`

`macro` | [arch/arm64/user.c:20](../../arch/arm64/user.c#L20)

```c
#define TABLE_ENTRIES
```

---

<a id="gb"></a>

### `GB`

`macro` | [arch/arm64/user.c:21](../../arch/arm64/user.c#L21)

```c
#define GB
```

---

<a id="mb2"></a>

### `MB2`

`macro` | [arch/arm64/user.c:22](../../arch/arm64/user.c#L22)

```c
#define MB2
```

---

<a id="low_start"></a>

### `LOW_START`

`macro` | [arch/arm64/user.c:24](../../arch/arm64/user.c#L24)

```c
#define LOW_START
```

---

<a id="low_end"></a>

### `LOW_END`

`macro` | [arch/arm64/user.c:25](../../arch/arm64/user.c#L25)

```c
#define LOW_END
```

---

<a id="pie_base"></a>

### `PIE_BASE`

`macro` | [arch/arm64/user.c:27](../../arch/arm64/user.c#L27)

```c
#define PIE_BASE
```

Docstring: Load base of position-independent executables.

---

<a id="high_gb"></a>

### `HIGH_GB`

`macro` | [arch/arm64/user.c:30](../../arch/arm64/user.c#L30)

```c
#define HIGH_GB
```

Docstring: Gigabyte of the high window: above any RAM or device this port maps, inside 39 bits.

---

<a id="surface_start"></a>

### `SURFACE_START`

`macro` | [arch/arm64/user.c:32](../../arch/arm64/user.c#L32)

```c
#define SURFACE_START
```

Docstring: Window drawing buffers, at the addresses the ABI gives them.

---

<a id="surface_end"></a>

### `SURFACE_END`

`macro` | [arch/arm64/user.c:33](../../arch/arm64/user.c#L33)

```c
#define SURFACE_END
```

---

<a id="high_start"></a>

### `HIGH_START`

`macro` | [arch/arm64/user.c:34](../../arch/arm64/user.c#L34)

```c
#define HIGH_START
```

---

<a id="high_end"></a>

### `HIGH_END`

`macro` | [arch/arm64/user.c:35](../../arch/arm64/user.c#L35)

```c
#define HIGH_END
```

---

<a id="stack_bytes"></a>

### `STACK_BYTES`

`macro` | [arch/arm64/user.c:36](../../arch/arm64/user.c#L36)

```c
#define STACK_BYTES
```

---

<a id="stack_top"></a>

### `STACK_TOP`

`macro` | [arch/arm64/user.c:37](../../arch/arm64/user.c#L37)

```c
#define STACK_TOP
```

---

<a id="stack_guard"></a>

### `STACK_GUARD`

`macro` | [arch/arm64/user.c:39](../../arch/arm64/user.c#L39)

```c
#define STACK_GUARD
```

Docstring: Unmapped space below the stack.

---

<a id="uprot_file"></a>

### `UPROT_FILE`

`macro` | [arch/arm64/user.c:43](../../arch/arm64/user.c#L43)

```c
#define UPROT_FILE
```

Docstring: In a range's protection: it holds bytes of a file, which are not zero when touched again.

---

<a id="desc_table"></a>

### `DESC_TABLE`

`macro` | [arch/arm64/user.c:45](../../arch/arm64/user.c#L45)

```c
#define DESC_TABLE
```

---

<a id="desc_page"></a>

### `DESC_PAGE`

`macro` | [arch/arm64/user.c:46](../../arch/arm64/user.c#L46)

```c
#define DESC_PAGE
```

---

<a id="desc_block"></a>

### `DESC_BLOCK`

`macro` | [arch/arm64/user.c:47](../../arch/arm64/user.c#L47)

```c
#define DESC_BLOCK
```

---

<a id="desc_addr"></a>

### `DESC_ADDR`

`macro` | [arch/arm64/user.c:48](../../arch/arm64/user.c#L48)

```c
#define DESC_ADDR
```

---

<a id="desc_attr"></a>

### `DESC_ATTR`

`macro` | [arch/arm64/user.c:49](../../arch/arm64/user.c#L49)

```c
#define DESC_ATTR(i)
```

---

<a id="desc_el0"></a>

### `DESC_EL0`

`macro` | [arch/arm64/user.c:50](../../arch/arm64/user.c#L50)

```c
#define DESC_EL0
```

---

<a id="desc_ro"></a>

### `DESC_RO`

`macro` | [arch/arm64/user.c:51](../../arch/arm64/user.c#L51)

```c
#define DESC_RO
```

---

<a id="desc_inner"></a>

### `DESC_INNER`

`macro` | [arch/arm64/user.c:52](../../arch/arm64/user.c#L52)

```c
#define DESC_INNER
```

---

<a id="desc_af"></a>

### `DESC_AF`

`macro` | [arch/arm64/user.c:53](../../arch/arm64/user.c#L53)

```c
#define DESC_AF
```

---

<a id="desc_pxn"></a>

### `DESC_PXN`

`macro` | [arch/arm64/user.c:54](../../arch/arm64/user.c#L54)

```c
#define DESC_PXN
```

---

<a id="desc_uxn"></a>

### `DESC_UXN`

`macro` | [arch/arm64/user.c:55](../../arch/arm64/user.c#L55)

```c
#define DESC_UXN
```

---

<a id="desc_borrowed"></a>

### `DESC_BORROWED`

`macro` | [arch/arm64/user.c:58](../../arch/arm64/user.c#L58)

```c
#define DESC_BORROWED
```

Docstring: Software bit: the page is the screen's, not the program's.

It is never freed with the program and never writable.

---

<a id="ec_illegal"></a>

### `EC_ILLEGAL`

`macro` | [arch/arm64/user.c:60](../../arch/arm64/user.c#L60)

```c
#define EC_ILLEGAL
```

---

<a id="ec_svc"></a>

### `EC_SVC`

`macro` | [arch/arm64/user.c:61](../../arch/arm64/user.c#L61)

```c
#define EC_SVC
```

---

<a id="ec_insn_abort"></a>

### `EC_INSN_ABORT`

`macro` | [arch/arm64/user.c:62](../../arch/arm64/user.c#L62)

```c
#define EC_INSN_ABORT
```

---

<a id="ec_data_abort"></a>

### `EC_DATA_ABORT`

`macro` | [arch/arm64/user.c:63](../../arch/arm64/user.c#L63)

```c
#define EC_DATA_ABORT
```

---

<a id="esr_wnr"></a>

### `ESR_WNR`

`macro` | [arch/arm64/user.c:64](../../arch/arm64/user.c#L64)

```c
#define ESR_WNR
```

---

<a id="em_aarch64"></a>

### `EM_AARCH64`

`macro` | [arch/arm64/user.c:66](../../arch/arm64/user.c#L66)

```c
#define EM_AARCH64
```

---

<a id="pt_load"></a>

### `PT_LOAD`

`macro` | [arch/arm64/user.c:67](../../arch/arm64/user.c#L67)

```c
#define PT_LOAD
```

---

<a id="pt_interp"></a>

### `PT_INTERP`

`macro` | [arch/arm64/user.c:68](../../arch/arm64/user.c#L68)

```c
#define PT_INTERP
```

---

<a id="pf_x"></a>

### `PF_X`

`macro` | [arch/arm64/user.c:69](../../arch/arm64/user.c#L69)

```c
#define PF_X
```

---

<a id="pf_w"></a>

### `PF_W`

`macro` | [arch/arm64/user.c:70](../../arch/arm64/user.c#L70)

```c
#define PF_W
```

---

<a id="pf_r"></a>

### `PF_R`

`macro` | [arch/arm64/user.c:71](../../arch/arm64/user.c#L71)

```c
#define PF_R
```

---

<a id="argv_bytes_max"></a>

### `ARGV_BYTES_MAX`

`macro` | [arch/arm64/user.c:72](../../arch/arm64/user.c#L72)

```c
#define ARGV_BYTES_MAX
```

---

<a id="argv_count_max"></a>

### `ARGV_COUNT_MAX`

`macro` | [arch/arm64/user.c:73](../../arch/arm64/user.c#L73)

```c
#define ARGV_COUNT_MAX
```

---

<a id="aux_pairs"></a>

### `AUX_PAIRS`

`macro` | [arch/arm64/user.c:74](../../arch/arm64/user.c#L74)

```c
#define AUX_PAIRS
```

---

<a id="e_nomem"></a>

### `E_NOMEM`

`macro` | [arch/arm64/user.c:76](../../arch/arm64/user.c#L76)

```c
#define E_NOMEM
```

---

<a id="e_acces"></a>

### `E_ACCES`

`macro` | [arch/arm64/user.c:77](../../arch/arm64/user.c#L77)

```c
#define E_ACCES
```

---

<a id="e_inval"></a>

### `E_INVAL`

`macro` | [arch/arm64/user.c:78](../../arch/arm64/user.c#L78)

```c
#define E_INVAL
```

---

<a id="regions_max"></a>

### `REGIONS_MAX`

`macro` | [arch/arm64/user.c:96](../../arch/arm64/user.c#L96)

```c
#define REGIONS_MAX
```

*Calls:* [`__attribute__`](headers.sched.h.md#__attribute__)

---

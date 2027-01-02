# `arch/common/user.c`

> Source: [arch/common/user.c:1](../../arch/common/user.c#L1) | language `c` | coverage 40.7% | [API index](../index.md)

Docstring: Address space, ELF loader and faults of programs on the

## Contents

- **Structs:** [`Elf64_Phdr`](#elf64_phdr), [`uregion_t`](#uregion_t), [`uspace`](#uspace)
- **Functions:** [`port_user_tables`](#port_user_tables), [`port_space_shell`](#port_space_shell), [`port_space_new`](#port_space_new), [`port_space_share`](#port_space_share), [`port_space_current`](#port_space_current), [`port_space_use`](#port_space_use), [`port_user_data_max`](#port_user_data_max), [`port_user_unmap`](#port_user_unmap), [`port_user_map`](#port_user_map), [`port_user_protect`](#port_user_protect), [`port_user_mark_file`](#port_user_mark_file), [`port_user_discard`](#port_user_discard), [`port_user_brk`](#port_user_brk), [`port_user_poke`](#port_user_poke), [`user_range_ok`](#user_range_ok), [`port_user_writable`](#port_user_writable), [`user_str_ok`](#user_str_ok), [`port_space_fork`](#port_space_fork), [`port_space_empty_shell`](#port_space_empty_shell), [`port_space_delete`](#port_space_delete), [`load_exec_elf`](#load_exec_elf), [`port_user_stack`](#port_user_stack), [`k_exec_user`](#k_exec_user), [`port_user_owns`](#port_user_owns), [`port_user_fault`](#port_user_fault), [`port_user_call`](#port_user_call), [`port_user_touch`](#port_user_touch), [`port_user_irq`](#port_user_irq)
- **Macros:** [`TABLE_ENTRIES`](#table_entries), [`GB`](#gb), [`MB2`](#mb2), [`LOW_START`](#low_start), [`LOW_END`](#low_end), [`PIE_BASE`](#pie_base), [`HIGH_GB`](#high_gb), [`SURFACE_START`](#surface_start), [`SURFACE_END`](#surface_end), [`HIGH_START`](#high_start), [`HIGH_END`](#high_end), [`STACK_BYTES`](#stack_bytes), [`STACK_TOP`](#stack_top), [`STACK_GUARD`](#stack_guard), [`UPROT_FILE`](#uprot_file), [`PT_LOAD`](#pt_load), [`PT_INTERP`](#pt_interp), [`PF_X`](#pf_x), [`PF_W`](#pf_w), [`PF_R`](#pf_r), [`ARGV_BYTES_MAX`](#argv_bytes_max), [`ARGV_COUNT_MAX`](#argv_count_max), [`AUX_PAIRS`](#aux_pairs), [`E_NOMEM`](#e_nomem), [`E_ACCES`](#e_acces), [`E_INVAL`](#e_inval), [`REGIONS_MAX`](#regions_max)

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
    n_arch_common_user_c__port_user_map(["port_user_map"])
    n_arch_common_user_c__port_user_unmap(["port_user_unmap"])
    n_arch_common_user_c__port_user_brk(["port_user_brk"])
    n_arch_common_user_c__user_str_ok(["user_str_ok"])
    n_arch_common_user_c__user_range_ok(["user_range_ok"])
    n_arch_common_user_c__port_space_fork(["port_space_fork"])
    n_arch_common_user_c__port_space_delete(["port_space_delete"])
    n_arch_common_user_c__port_space_new(["port_space_new"])
    n_arch_common_user_c__port_space_empty_shell(["port_space_empty_shell"])
    n_arch_common_user_c__port_space_use(["port_space_use"])
    n_arch_common_user_c__k_exec_user(["k_exec_user"])
    n_arch_common_user_c__port_user_stack(["port_user_stack"])
    n_arch_common_user_c__port_user_touch(["port_user_touch"])
    n_arch_common_user_c__port_user_fault(["port_user_fault"])
    n_arch_common_user_c__REGIONS_MAX(["REGIONS_MAX"])
    n_headers_sched_h____attribute__["sched.__attribute__"]
    n_arch_common_user_h__UPAGE_UP["user.UPAGE_UP"]
    n_arch_common_user_c__port_user_protect(["port_user_protect"])
    n_arch_common_user_c__port_user_discard(["port_user_discard"])
    n_arch_common_user_h__port_program_begin["user.port_program_begin"]
    n_arch_common_user_h__port_program_end["user.port_program_end"]
    n_arch_common_user_h__port_syscall_finish["user.port_syscall_finish"]
    n_arch_common_user_h__port_syscall_start["user.port_syscall_start"]
    n_arch_common_user_h__port_user_enter["user.port_user_enter"]
    n_progs_doomgeneric_r_main_h__void["r_main.void"]
    n_arch_common_user_h__port_user_exit["user.port_user_exit"]
    n_arch_common_user_c__port_user_call(["port_user_call"])
    n_arch_common_user_h__port_desktop_turn["user.port_desktop_turn"]
    n_arch_common_user_h__port_syscall["user.port_syscall"]
    n_arch_common_user_c__port_user_map --> n_arch_common_user_c__port_user_unmap
    n_arch_common_user_c__port_user_brk --> n_arch_common_user_c__port_user_unmap
    n_arch_common_user_c__user_str_ok --> n_arch_common_user_c__user_range_ok
    n_arch_common_user_c__port_space_fork --> n_arch_common_user_c__port_space_delete
    n_arch_common_user_c__port_space_fork --> n_arch_common_user_c__port_space_new
    n_arch_common_user_c__port_space_empty_shell --> n_arch_common_user_c__port_space_use
    n_arch_common_user_c__port_space_delete --> n_arch_common_user_c__port_space_use
    n_arch_common_user_c__k_exec_user --> n_arch_common_user_c__port_user_stack
    n_arch_common_user_c__port_user_touch --> n_arch_common_user_c__port_user_fault
    n_arch_common_user_c__REGIONS_MAX -.-> n_headers_sched_h____attribute__
    n_arch_common_user_c__port_user_unmap -.-> n_arch_common_user_h__UPAGE_UP
    n_arch_common_user_c__port_user_map -.-> n_arch_common_user_h__UPAGE_UP
    n_arch_common_user_c__port_user_protect -.-> n_arch_common_user_h__UPAGE_UP
    n_arch_common_user_c__port_user_discard -.-> n_arch_common_user_h__UPAGE_UP
    n_arch_common_user_c__port_user_brk -.-> n_arch_common_user_h__UPAGE_UP
    n_arch_common_user_c__k_exec_user -.-> n_arch_common_user_h__port_program_begin
    n_arch_common_user_c__k_exec_user -.-> n_arch_common_user_h__port_program_end
    n_arch_common_user_c__k_exec_user -.-> n_arch_common_user_h__port_syscall_finish
    n_arch_common_user_c__k_exec_user -.-> n_arch_common_user_h__port_syscall_start
    n_arch_common_user_c__k_exec_user -.-> n_arch_common_user_h__port_user_enter
    n_arch_common_user_c__k_exec_user -.-> n_progs_doomgeneric_r_main_h__void
    n_arch_common_user_c__port_user_fault -.-> n_arch_common_user_h__port_user_exit
    n_arch_common_user_c__port_user_call -.-> n_arch_common_user_h__port_desktop_turn
    n_arch_common_user_c__port_user_call -.-> n_arch_common_user_h__port_syscall
```

## Structs

<a id="elf64_phdr"></a>

### `Elf64_Phdr`

`struct` | [arch/common/user.c:57](../../arch/common/user.c#L57)

```c
typedef struct
```

Docstring: ELF64 program header.

---

<a id="uregion_t"></a>

### `uregion_t`

`struct` | [arch/common/user.c:68](../../arch/common/user.c#L68)

```c
typedef struct
```

Docstring: A mapped range.

The table is unordered; ranges never overlap.

---

<a id="uspace"></a>

### `uspace`

`struct` | [arch/common/user.c:77](../../arch/common/user.c#L77)

```c
struct uspace
```

Docstring: Everything that makes one program's address space.

The tables come first: each needs a page of its own. l1 is the whole translation; the kernel's part of it is the same in every space.

---

## Functions

<a id="port_user_tables"></a>

### `port_user_tables`

`function` | [arch/common/user.c:111](../../arch/common/user.c#L111)

```c
void port_user_tables(unsigned long *l1)
```

Docstring: Hook the program windows into the boot page table; runs before the MMU is on. l1 maps one gigabyte per entry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l1` | `unsigned long *` |  |  |

> **Inherited:** Documentation from [`port_user_tables`](#port_user_tables) (arch/common/user.h:25).

---

<a id="port_space_shell"></a>

### `port_space_shell`

`function` | [arch/common/user.c:116](../../arch/common/user.c#L116)

```c
uspace_t *port_space_shell(void)
```

**Returns:** `uspace_t *`

---

<a id="port_space_new"></a>

### `port_space_new`

`function` | [arch/common/user.c:120](../../arch/common/user.c#L120)

```c
uspace_t *port_space_new(void)
```

**Returns:** `uspace_t *`

*Called by:* [`port_space_fork`](#port_space_fork)

---

<a id="port_space_share"></a>

### `port_space_share`

`function` | [arch/common/user.c:130](../../arch/common/user.c#L130)

```c
uspace_t *port_space_share(uspace_t *sp)
```

Docstring: One more user of a space, and one less: the last frees it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

**Returns:** `uspace_t *`

> **Inherited:** Documentation from [`port_space_share`](#port_space_share) (arch/common/user.h:35).

---

<a id="port_space_current"></a>

### `port_space_current`

`function` | [arch/common/user.c:135](../../arch/common/user.c#L135)

```c
uspace_t *port_space_current(void)
```

**Returns:** `uspace_t *`

---

<a id="port_space_use"></a>

### `port_space_use`

`function` | [arch/common/user.c:141](../../arch/common/user.c#L141)

```c
void port_space_use(uspace_t *sp)
```

Docstring: Spaces carry no hardware tag, so a change drops every cached translation.

Kernel addresses mean the same before and after.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

*Called by:* [`port_space_delete`](#port_space_delete), [`port_space_empty_shell`](#port_space_empty_shell)

---

<a id="port_user_data_max"></a>

### `port_user_data_max`

`function` | [arch/common/user.c:244](../../arch/common/user.c#L244)

```c
void port_user_data_max(unsigned long bytes)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `unsigned long` |  |  |

---

<a id="port_user_unmap"></a>

### `port_user_unmap`

`function` | [arch/common/user.c:255](../../arch/common/user.c#L255)

```c
long port_user_unmap(unsigned long addr, unsigned long len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `long`

*Calls:* [`UPAGE_UP`](arch.common.user.h.md#upage_up)

*Called by:* [`port_user_brk`](#port_user_brk), [`port_user_map`](#port_user_map)

---

<a id="port_user_map"></a>

### `port_user_map`

`function` | [arch/common/user.c:271](../../arch/common/user.c#L271)

```c
long port_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |
| `prot` | `unsigned` |  |  |
| `fixed` | `int` |  |  |

**Returns:** `long`

*Calls:* [`port_user_unmap`](#port_user_unmap), [`UPAGE_UP`](arch.common.user.h.md#upage_up)

---

<a id="port_user_protect"></a>

### `port_user_protect`

`function` | [arch/common/user.c:294](../../arch/common/user.c#L294)

```c
long port_user_protect(unsigned long addr, unsigned long len, unsigned prot)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |
| `prot` | `unsigned` |  |  |

**Returns:** `long`

*Calls:* [`UPAGE_UP`](arch.common.user.h.md#upage_up)

---

<a id="port_user_mark_file"></a>

### `port_user_mark_file`

`function` | [arch/common/user.c:318](../../arch/common/user.c#L318)

```c
void port_user_mark_file(unsigned long addr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |

---

<a id="port_user_discard"></a>

### `port_user_discard`

`function` | [arch/common/user.c:325](../../arch/common/user.c#L325)

```c
long port_user_discard(unsigned long addr, unsigned long len)
```

Docstring: MADV_DONTNEED: anonymous pages are zero again when next touched.

Pages with a file's or the program's own bytes stay as they are.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `long`

*Calls:* [`UPAGE_UP`](arch.common.user.h.md#upage_up)

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_user_brk"></a>

### `port_user_brk`

`function` | [arch/common/user.c:336](../../arch/common/user.c#L336)

```c
long port_user_brk(unsigned long end)
```

Docstring: Address-space calls.

Addresses are page aligned and results negative Linux errno values on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `end` | `unsigned long` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`port_user_brk`](#port_user_brk) (arch/common/user.h:47).

*Calls:* [`port_user_unmap`](#port_user_unmap), [`UPAGE_UP`](arch.common.user.h.md#upage_up)

---

<a id="port_user_poke"></a>

### `port_user_poke`

`function` | [arch/common/user.c:349](../../arch/common/user.c#L349)

```c
int port_user_poke(unsigned long va, const void *src, unsigned long len)
```

Docstring: Copy into program memory whatever its protection.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |
| `src` | `void *` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_user_poke`](#port_user_poke) (arch/common/user.h:59).

---

<a id="user_range_ok"></a>

### `user_range_ok`

`function` | [arch/common/user.c:369](../../arch/common/user.c#L369)

```c
int user_range_ok(unsigned long p, unsigned long len)
```

Docstring: Validate a range handed to the kernel and give it pages, so the kernel's own reads cannot fault.

For writes see port_user_writable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

*Called by:* [`user_str_ok`](#user_str_ok)

---

<a id="port_user_writable"></a>

### `port_user_writable`

`function` | [arch/common/user.c:379](../../arch/common/user.c#L379)

```c
int port_user_writable(unsigned long p, unsigned long len)
```

Docstring: 1 when every page of the range may be written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_user_writable`](#port_user_writable) (arch/common/user.h:57).

---

<a id="user_str_ok"></a>

### `user_str_ok`

`function` | [arch/common/user.c:388](../../arch/common/user.c#L388)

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

<a id="port_space_fork"></a>

### `port_space_fork`

`function` | [arch/common/user.c:449](../../arch/common/user.c#L449)

```c
uspace_t *port_space_fork(void)
```

Docstring: Copy of the space in use; 0 without memory.

**Returns:** `uspace_t *`

> **Inherited:** Documentation from [`port_space_fork`](#port_space_fork) (arch/common/user.h:38).

*Calls:* [`port_space_delete`](#port_space_delete), [`port_space_new`](#port_space_new)

---

<a id="port_space_empty_shell"></a>

### `port_space_empty_shell`

`function` | [arch/common/user.c:466](../../arch/common/user.c#L466)

```c
void port_space_empty_shell(void)
```

Docstring: Free the memory in the shell's space, which nobody uses.

> **Inherited:** Documentation from [`port_space_empty_shell`](#port_space_empty_shell) (arch/common/user.h:40).

*Calls:* [`port_space_use`](#port_space_use)

---

<a id="port_space_delete"></a>

### `port_space_delete`

`function` | [arch/common/user.c:473](../../arch/common/user.c#L473)

```c
void port_space_delete(uspace_t *sp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

*Calls:* [`port_space_use`](#port_space_use)

*Called by:* [`port_space_fork`](#port_space_fork)

---

<a id="load_exec_elf"></a>

### `load_exec_elf`

`function` | [arch/common/user.c:525](../../arch/common/user.c#L525)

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

> **Inherited:** Documentation from [`load_exec_elf`](#load_exec_elf) (headers/kernel.h:757).

---

<a id="port_user_stack"></a>

### `port_user_stack`

`function` | [arch/common/user.c:613](../../arch/common/user.c#L613)

```c
unsigned long port_user_stack(int argc, char **argv, char **envp)
```

Docstring: Entry stack of the loaded program; 0 after printing why not. envp 0 gives the environment of a login.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |
| `envp` | `char **` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`port_user_stack`](#port_user_stack) (arch/common/user.h:43).

*Called by:* [`k_exec_user`](#k_exec_user)

---

<a id="k_exec_user"></a>

### `k_exec_user`

`function` | [arch/common/user.c:628](../../arch/common/user.c#L628)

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

> **Inherited:** Documentation from [`k_exec_user`](#k_exec_user) (headers/kernel.h:647).

*Calls:* [`port_user_stack`](#port_user_stack), [`port_program_begin`](arch.common.user.h.md#port_program_begin), [`port_program_end`](arch.common.user.h.md#port_program_end), [`port_syscall_finish`](arch.common.user.h.md#port_syscall_finish), [`port_syscall_start`](arch.common.user.h.md#port_syscall_start), [`port_user_enter`](arch.common.user.h.md#port_user_enter), [`void`](progs.doomgeneric.r_main.h.md#void)

---

<a id="port_user_owns"></a>

### `port_user_owns`

`function` | [arch/common/user.c:652](../../arch/common/user.c#L652)

```c
int port_user_owns(unsigned long va)
```

Docstring: 1 when va belongs to the running program: a kernel fault there is the program's fault.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_user_owns`](#port_user_owns) (arch/common/user.h:84).

---

<a id="port_user_fault"></a>

### `port_user_fault`

`function` | [arch/common/user.c:656](../../arch/common/user.c#L656)

```c
void port_user_fault(const port_frame_t *f, unsigned long cause, unsigned long addr, int code)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `cause` | `unsigned long` |  |  |
| `addr` | `unsigned long` |  |  |
| `code` | `int` |  |  |

*Calls:* [`port_user_exit`](arch.common.user.h.md#port_user_exit)

*Called by:* [`port_user_touch`](#port_user_touch)

---

<a id="port_user_call"></a>

### `port_user_call`

`function` | [arch/common/user.c:661](../../arch/common/user.c#L661)

```c
void port_user_call(port_frame_t *f)
```

Docstring: What the trap handler of a port calls for a program: a system call (interrupts are masked again on return); a page fault that needed one of UPROT_*; anything else, which ends the program with an exit code. cause is the processor's number for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

> **Inherited:** Documentation from [`port_user_call`](#port_user_call) (arch/common/user.h:90).

*Calls:* [`port_desktop_turn`](arch.common.user.h.md#port_desktop_turn), [`port_syscall`](arch.common.user.h.md#port_syscall)

---

<a id="port_user_touch"></a>

### `port_user_touch`

`function` | [arch/common/user.c:668](../../arch/common/user.c#L668)

```c
void port_user_touch(port_frame_t *f, unsigned long cause, unsigned long addr, unsigned need)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `cause` | `unsigned long` |  |  |
| `addr` | `unsigned long` |  |  |
| `need` | `unsigned` |  |  |

*Calls:* [`port_user_fault`](#port_user_fault)

---

<a id="port_user_irq"></a>

### `port_user_irq`

`function` | [arch/common/user.c:679](../../arch/common/user.c#L679)

```c
void port_user_irq(port_frame_t *f)
```

Docstring: Interrupt from a program.

Ctrl+C is noticed here when the program computes without calling the kernel; a graphics program gets it as a key. This is also where a program that never waits gives the others their turn.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

*Calls:* [`port_check_interrupt`](arch.common.user.h.md#port_check_interrupt), [`yield`](headers.sched.h.md#yield)

---

## Macros

<a id="table_entries"></a>

### `TABLE_ENTRIES`

`macro` | [arch/common/user.c:20](../../arch/common/user.c#L20)

```c
#define TABLE_ENTRIES
```

---

<a id="gb"></a>

### `GB`

`macro` | [arch/common/user.c:21](../../arch/common/user.c#L21)

```c
#define GB
```

---

<a id="mb2"></a>

### `MB2`

`macro` | [arch/common/user.c:22](../../arch/common/user.c#L22)

```c
#define MB2
```

---

<a id="low_start"></a>

### `LOW_START`

`macro` | [arch/common/user.c:24](../../arch/common/user.c#L24)

```c
#define LOW_START
```

---

<a id="low_end"></a>

### `LOW_END`

`macro` | [arch/common/user.c:25](../../arch/common/user.c#L25)

```c
#define LOW_END
```

---

<a id="pie_base"></a>

### `PIE_BASE`

`macro` | [arch/common/user.c:27](../../arch/common/user.c#L27)

```c
#define PIE_BASE
```

Docstring: Load base of position-independent executables.

---

<a id="high_gb"></a>

### `HIGH_GB`

`macro` | [arch/common/user.c:28](../../arch/common/user.c#L28)

```c
#define HIGH_GB
```

---

<a id="surface_start"></a>

### `SURFACE_START`

`macro` | [arch/common/user.c:30](../../arch/common/user.c#L30)

```c
#define SURFACE_START
```

Docstring: Window drawing buffers, at the addresses the ABI gives them.

---

<a id="surface_end"></a>

### `SURFACE_END`

`macro` | [arch/common/user.c:31](../../arch/common/user.c#L31)

```c
#define SURFACE_END
```

---

<a id="high_start"></a>

### `HIGH_START`

`macro` | [arch/common/user.c:32](../../arch/common/user.c#L32)

```c
#define HIGH_START
```

---

<a id="high_end"></a>

### `HIGH_END`

`macro` | [arch/common/user.c:33](../../arch/common/user.c#L33)

```c
#define HIGH_END
```

---

<a id="stack_bytes"></a>

### `STACK_BYTES`

`macro` | [arch/common/user.c:34](../../arch/common/user.c#L34)

```c
#define STACK_BYTES
```

---

<a id="stack_top"></a>

### `STACK_TOP`

`macro` | [arch/common/user.c:35](../../arch/common/user.c#L35)

```c
#define STACK_TOP
```

---

<a id="stack_guard"></a>

### `STACK_GUARD`

`macro` | [arch/common/user.c:37](../../arch/common/user.c#L37)

```c
#define STACK_GUARD
```

Docstring: Unmapped space below the stack.

---

<a id="uprot_file"></a>

### `UPROT_FILE`

`macro` | [arch/common/user.c:41](../../arch/common/user.c#L41)

```c
#define UPROT_FILE
```

Docstring: In a range's protection: it holds bytes of a file, which are not zero when touched again.

---

<a id="pt_load"></a>

### `PT_LOAD`

`macro` | [arch/common/user.c:43](../../arch/common/user.c#L43)

```c
#define PT_LOAD
```

---

<a id="pt_interp"></a>

### `PT_INTERP`

`macro` | [arch/common/user.c:44](../../arch/common/user.c#L44)

```c
#define PT_INTERP
```

---

<a id="pf_x"></a>

### `PF_X`

`macro` | [arch/common/user.c:45](../../arch/common/user.c#L45)

```c
#define PF_X
```

---

<a id="pf_w"></a>

### `PF_W`

`macro` | [arch/common/user.c:46](../../arch/common/user.c#L46)

```c
#define PF_W
```

---

<a id="pf_r"></a>

### `PF_R`

`macro` | [arch/common/user.c:47](../../arch/common/user.c#L47)

```c
#define PF_R
```

---

<a id="argv_bytes_max"></a>

### `ARGV_BYTES_MAX`

`macro` | [arch/common/user.c:48](../../arch/common/user.c#L48)

```c
#define ARGV_BYTES_MAX
```

---

<a id="argv_count_max"></a>

### `ARGV_COUNT_MAX`

`macro` | [arch/common/user.c:49](../../arch/common/user.c#L49)

```c
#define ARGV_COUNT_MAX
```

---

<a id="aux_pairs"></a>

### `AUX_PAIRS`

`macro` | [arch/common/user.c:50](../../arch/common/user.c#L50)

```c
#define AUX_PAIRS
```

---

<a id="e_nomem"></a>

### `E_NOMEM`

`macro` | [arch/common/user.c:52](../../arch/common/user.c#L52)

```c
#define E_NOMEM
```

---

<a id="e_acces"></a>

### `E_ACCES`

`macro` | [arch/common/user.c:53](../../arch/common/user.c#L53)

```c
#define E_ACCES
```

---

<a id="e_inval"></a>

### `E_INVAL`

`macro` | [arch/common/user.c:54](../../arch/common/user.c#L54)

```c
#define E_INVAL
```

---

<a id="regions_max"></a>

### `REGIONS_MAX`

`macro` | [arch/common/user.c:72](../../arch/common/user.c#L72)

```c
#define REGIONS_MAX
```

*Calls:* [`__attribute__`](headers.sched.h.md#__attribute__)

---

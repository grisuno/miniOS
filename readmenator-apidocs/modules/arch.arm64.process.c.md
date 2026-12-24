# `arch/arm64/process.c`

> Source: [arch/arm64/process.c:1](../../arch/arm64/process.c#L1) | language `c` | coverage 21.2% | [API index](../index.md)

Docstring: Process services of the AArch64 port that are data or refusals.

## Contents

- **Functions:** [`vga_gfx_ran_set`](#vga_gfx_ran_set), [`sched_idle_on_kernel_cr3`](#sched_idle_on_kernel_cr3), [`syscall_frame_current`](#syscall_frame_current), [`elf_load`](#elf_load), [`elf_wants_process`](#elf_wants_process), [`k_run_rel`](#k_run_rel), [`signal_pending_current`](#signal_pending_current), [`kexit`](#kexit), [`do_proc_exit`](#do_proc_exit), [`do_group_exit`](#do_group_exit), [`seccomp_allow_one`](#seccomp_allow_one), [`seccomp_deny_one`](#seccomp_deny_one), [`kfd_override`](#kfd_override), [`kfd_put`](#kfd_put), [`syscall_trace_set`](#syscall_trace_set), [`syscall_trace_verbose_set`](#syscall_trace_verbose_set), [`syscall_trace_enabled`](#syscall_trace_enabled), [`syscall_trace_verbose_enabled`](#syscall_trace_verbose_enabled), [`syscall_trace_shown`](#syscall_trace_shown), [`tlb_shootdown_count`](#tlb_shootdown_count), [`tlb_shootdown_timeouts`](#tlb_shootdown_timeouts), [`sc_record_dump`](#sc_record_dump), [`schedtop_report`](#schedtop_report), [`kstack_report`](#kstack_report), [`irqstat_report`](#irqstat_report), [`gdb_regs_report`](#gdb_regs_report), [`gdb_dump_report`](#gdb_dump_report), [`bootlog_report`](#bootlog_report), [`acpi_report`](#acpi_report), [`tls_free_fd`](#tls_free_fd)
- **Macros:** [`EPERM_NOPROC`](#eperm_noproc), [`ESRCH_NOPROC`](#esrch_noproc)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_arm64_process_c__do_proc_exit(["do_proc_exit"])
    n_arch_arm64_user_h__arm64_user_exit["user.arm64_user_exit"]
    n_arch_arm64_process_c__do_group_exit(["do_group_exit"])
    n_arch_arm64_process_c__do_proc_exit -.-> n_arch_arm64_user_h__arm64_user_exit
    n_arch_arm64_process_c__do_group_exit -.-> n_arch_arm64_user_h__arm64_user_exit
```

## Functions

<a id="vga_gfx_ran_set"></a>

### `vga_gfx_ran_set`

`function` | [arch/arm64/process.c:20](../../arch/arm64/process.c#L20)

```c
void vga_gfx_ran_set(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="sched_idle_on_kernel_cr3"></a>

### `sched_idle_on_kernel_cr3`

`function` | [arch/arm64/process.c:33](../../arch/arm64/process.c#L33)

```c
int sched_idle_on_kernel_cr3(int cpu)
```

1 when cpu's idle context is parked on the kernel page tables, never on a process's (whose tables are freed when it dies).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cpu` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sched_idle_on_kernel_cr3`](#sched_idle_on_kernel_cr3) (headers/sched.h:397).

---

<a id="syscall_frame_current"></a>

### `syscall_frame_current`

`function` `const` | [arch/arm64/process.c:38](../../arch/arm64/process.c#L38)

```c
const syscall_frame_t *syscall_frame_current(void)
```

The current pid's frame, or 0 outside a ring-3 syscall.

**Returns:** `syscall_frame_t *`

> **Inherited:** Documentation from [`syscall_frame_current`](#syscall_frame_current) (headers/sched.h:285).

---

<a id="elf_load"></a>

### `elf_load`

`function` | [arch/arm64/process.c:42](../../arch/arm64/process.c#L42)

```c
void *elf_load(void *data, unsigned size, void **base_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `void *` |  |  |
| `size` | `unsigned` |  |  |
| `base_out` | `void **` |  |  |

**Returns:** `void *`

---

<a id="elf_wants_process"></a>

### `elf_wants_process`

`function` | [arch/arm64/process.c:49](../../arch/arm64/process.c#L49)

```c
int elf_wants_process(const void *data, unsigned size)
```

ET_EXEC / ET_DYN

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `void *` |  |  |
| `size` | `unsigned` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`elf_wants_process`](#elf_wants_process) (headers/kernel.h:741).

---

<a id="k_run_rel"></a>

### `k_run_rel`

`function` | [arch/arm64/process.c:54](../../arch/arm64/process.c#L54)

```c
int k_run_rel(prog_entry_t entry, int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `entry` | `prog_entry_t` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

---

<a id="signal_pending_current"></a>

### `signal_pending_current`

`function` | [arch/arm64/process.c:59](../../arch/arm64/process.c#L59)

```c
int signal_pending_current(void)
```

**Returns:** `int`

---

<a id="kexit"></a>

### `kexit`

`function` | [arch/arm64/process.c:63](../../arch/arm64/process.c#L63)

```c
void kexit(int code)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

---

<a id="do_proc_exit"></a>

### `do_proc_exit`

`function` | [arch/arm64/process.c:69](../../arch/arm64/process.c#L69)

```c
long do_proc_exit(long code)
```

Docstring: Called by a seccomp filter to end its program. code is a negated signal.

One thread cannot be ended alone here, so both end the program.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `long` |  |  |

**Returns:** `long`

*Calls:* [`arm64_user_exit`](arch.arm64.user.h.md#arm64_user_exit)

---

<a id="do_group_exit"></a>

### `do_group_exit`

`function` | [arch/arm64/process.c:73](../../arch/arm64/process.c#L73)

```c
void do_group_exit(int code)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

*Calls:* [`arm64_user_exit`](arch.arm64.user.h.md#arm64_user_exit)

---

<a id="seccomp_allow_one"></a>

### `seccomp_allow_one`

`function` | [arch/arm64/process.c:77](../../arch/arm64/process.c#L77)

```c
int seccomp_allow_one(int pid, int n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

---

<a id="seccomp_deny_one"></a>

### `seccomp_deny_one`

`function` | [arch/arm64/process.c:82](../../arch/arm64/process.c#L82)

```c
int seccomp_deny_one(int pid, int n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

---

<a id="kfd_override"></a>

### `kfd_override`

`function` | [arch/arm64/process.c:87](../../arch/arm64/process.c#L87)

```c
KFILE *kfd_override(int fd, KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `KFILE *`

---

<a id="kfd_put"></a>

### `kfd_put`

`function` | [arch/arm64/process.c:92](../../arch/arm64/process.c#L92)

```c
void kfd_put(KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

---

<a id="syscall_trace_set"></a>

### `syscall_trace_set`

`function` | [arch/arm64/process.c:96](../../arch/arm64/process.c#L96)

```c
void syscall_trace_set(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="syscall_trace_verbose_set"></a>

### `syscall_trace_verbose_set`

`function` | [arch/arm64/process.c:97](../../arch/arm64/process.c#L97)

```c
void syscall_trace_verbose_set(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="syscall_trace_enabled"></a>

### `syscall_trace_enabled`

`function` | [arch/arm64/process.c:98](../../arch/arm64/process.c#L98)

```c
long syscall_trace_enabled(void)
```

**Returns:** `long`

---

<a id="syscall_trace_verbose_enabled"></a>

### `syscall_trace_verbose_enabled`

`function` | [arch/arm64/process.c:99](../../arch/arm64/process.c#L99)

```c
long syscall_trace_verbose_enabled(void)
```

**Returns:** `long`

---

<a id="syscall_trace_shown"></a>

### `syscall_trace_shown`

`function` | [arch/arm64/process.c:100](../../arch/arm64/process.c#L100)

```c
unsigned long syscall_trace_shown(void)
```

**Returns:** `unsigned long`

---

<a id="tlb_shootdown_count"></a>

### `tlb_shootdown_count`

`function` | [arch/arm64/process.c:101](../../arch/arm64/process.c#L101)

```c
unsigned long tlb_shootdown_count(void)
```

Shootdowns broadcast and acknowledgement waits that ran out of budget (reported by the smp builtin).

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`tlb_shootdown_count`](#tlb_shootdown_count) (headers/tlb.h:22).

---

<a id="tlb_shootdown_timeouts"></a>

### `tlb_shootdown_timeouts`

`function` | [arch/arm64/process.c:102](../../arch/arm64/process.c#L102)

```c
unsigned long tlb_shootdown_timeouts(void)
```

**Returns:** `unsigned long`

---

<a id="sc_record_dump"></a>

### `sc_record_dump`

`function` | [arch/arm64/process.c:108](../../arch/arm64/process.c#L108)

```c
void sc_record_dump(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="schedtop_report"></a>

### `schedtop_report`

`function` | [arch/arm64/process.c:109](../../arch/arm64/process.c#L109)

```c
void schedtop_report(void)
```

---

<a id="kstack_report"></a>

### `kstack_report`

`function` | [arch/arm64/process.c:110](../../arch/arm64/process.c#L110)

```c
void kstack_report(void)
```

---

<a id="irqstat_report"></a>

### `irqstat_report`

`function` | [arch/arm64/process.c:111](../../arch/arm64/process.c#L111)

```c
void irqstat_report(void)
```

---

<a id="gdb_regs_report"></a>

### `gdb_regs_report`

`function` | [arch/arm64/process.c:112](../../arch/arm64/process.c#L112)

```c
void gdb_regs_report(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="gdb_dump_report"></a>

### `gdb_dump_report`

`function` | [arch/arm64/process.c:113](../../arch/arm64/process.c#L113)

```c
void gdb_dump_report(unsigned long addr, unsigned long len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

---

<a id="bootlog_report"></a>

### `bootlog_report`

`function` | [arch/arm64/process.c:114](../../arch/arm64/process.c#L114)

```c
void bootlog_report(void)
```

---

<a id="acpi_report"></a>

### `acpi_report`

`function` | [arch/arm64/process.c:115](../../arch/arm64/process.c#L115)

```c
void acpi_report(void)
```

---

<a id="tls_free_fd"></a>

### `tls_free_fd`

`function` | [arch/arm64/process.c:118](../../arch/arm64/process.c#L118)

```c
void tls_free_fd(int fd)
```

Docstring: Ring-0 TLS sessions are not part of this build.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

---

## Macros

<a id="eperm_noproc"></a>

### `EPERM_NOPROC`

`macro` | [arch/arm64/process.c:13](../../arch/arm64/process.c#L13)

```c
#define EPERM_NOPROC
```

---

<a id="esrch_noproc"></a>

### `ESRCH_NOPROC`

`macro` | [arch/arm64/process.c:14](../../arch/arm64/process.c#L14)

```c
#define ESRCH_NOPROC
```

---

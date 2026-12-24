# `arch/arm64/clone.c`

> Source: [arch/arm64/clone.c:1](../../arch/arm64/clone.c#L1) | language `c` | coverage 13.6% | [API index](../index.md)

Docstring: Linux process calls of the AArch64 port: clone, execve, wait4,

## Contents

- **Functions:** [`arm64_group_pid`](#arm64_group_pid), [`arm64_thread_id`](#arm64_thread_id), [`arm64_parent_pid`](#arm64_parent_pid), [`arm64_clear_tid`](#arm64_clear_tid), [`arm64_exe_path`](#arm64_exe_path), [`arm64_clone`](#arm64_clone), [`arm64_program_begin`](#arm64_program_begin), [`arm64_exec`](#arm64_exec), [`arm64_wait4`](#arm64_wait4), [`arm64_kill`](#arm64_kill), [`arm64_futex`](#arm64_futex)
- **Macros:** [`E_NOENT`](#e_noent), [`E_SRCH`](#e_srch), [`E_NOEXEC`](#e_noexec), [`E_CHILD`](#e_child), [`E_AGAIN`](#e_again), [`E_NOMEM`](#e_nomem), [`E_INVAL`](#e_inval), [`E_NOSYS`](#e_nosys), [`E_TIMEDOUT`](#e_timedout), [`CLONE_SIGNAL_MASK`](#clone_signal_mask), [`CLONE_FS`](#clone_fs), [`CLONE_SIGHAND`](#clone_sighand), [`CLONE_VFORK`](#clone_vfork), [`CLONE_THREAD`](#clone_thread), [`CLONE_SYSVSEM`](#clone_sysvsem), [`CLONE_SETTLS`](#clone_settls), [`CLONE_PARENT_SETTID`](#clone_parent_settid), [`CLONE_CHILD_CLEARTID`](#clone_child_cleartid), [`CLONE_DETACHED`](#clone_detached), [`CLONE_CHILD_SETTID`](#clone_child_settid), [`CLONE_KNOWN`](#clone_known), [`CLONE_THREAD_NEEDS`](#clone_thread_needs), [`WNOHANG`](#wnohang), [`WUNTRACED`](#wuntraced), [`SIG_CHLD`](#sig_chld), [`SIG_CONT`](#sig_cont), [`SIG_URG`](#sig_urg), [`SIG_WINCH`](#sig_winch), [`SIG_MAX`](#sig_max), [`TICK_US`](#tick_us), [`NO_DEADLINE`](#no_deadline), [`PROC_SELF_EXE`](#proc_self_exe)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_arm64_clone_c__arm64_clone(["arm64_clone"])
    n_arch_arm64_clone_c__arm64_exe_path(["arm64_exe_path"])
    n_arch_arm64_clone_c__arm64_exec(["arm64_exec"])
    n_arch_arm64_clone_c__arm64_group_pid(["arm64_group_pid"])
    n_arch_arm64_task_h__task_group["task.task_group"]
    n_arch_arm64_clone_c__arm64_parent_pid(["arm64_parent_pid"])
    n_arch_arm64_task_h__arm64_slot_cancel["task.arm64_slot_cancel"]
    n_arch_arm64_task_h__arm64_slot_new["task.arm64_slot_new"]
    n_arch_arm64_task_h__arm64_slot_start["task.arm64_slot_start"]
    n_headers_proc_sec_h__proc_sec_inherit["proc_sec.proc_sec_inherit"]
    n_arch_arm64_task_h__arm64_group_others["task.arm64_group_others"]
    n_headers_proc_sec_h__proc_sec_exec["proc_sec.proc_sec_exec"]
    n_arch_arm64_clone_c__arm64_wait4(["arm64_wait4"])
    n_arch_arm64_task_h__arm64_reap["task.arm64_reap"]
    n_arch_arm64_clone_c__arm64_kill(["arm64_kill"])
    n_arch_arm64_task_h__arm64_alive["task.arm64_alive"]
    n_arch_arm64_task_h__arm64_end_group["task.arm64_end_group"]
    n_arch_arm64_clone_c__arm64_futex(["arm64_futex"])
    n_arch_arm64_task_h__arm64_futex_wake["task.arm64_futex_wake"]
    n_arch_arm64_clone_c__arm64_clone --> n_arch_arm64_clone_c__arm64_exe_path
    n_arch_arm64_clone_c__arm64_exec --> n_arch_arm64_clone_c__arm64_exe_path
    n_arch_arm64_clone_c__arm64_group_pid -.-> n_arch_arm64_task_h__task_group
    n_arch_arm64_clone_c__arm64_parent_pid -.-> n_arch_arm64_task_h__task_group
    n_arch_arm64_clone_c__arm64_exe_path -.-> n_arch_arm64_task_h__task_group
    n_arch_arm64_clone_c__arm64_clone -.-> n_arch_arm64_task_h__arm64_slot_cancel
    n_arch_arm64_clone_c__arm64_clone -.-> n_arch_arm64_task_h__arm64_slot_new
    n_arch_arm64_clone_c__arm64_clone -.-> n_arch_arm64_task_h__arm64_slot_start
    n_arch_arm64_clone_c__arm64_clone -.-> n_arch_arm64_task_h__task_group
    n_arch_arm64_clone_c__arm64_clone -.-> n_headers_proc_sec_h__proc_sec_inherit
    n_arch_arm64_clone_c__arm64_exec -.-> n_arch_arm64_task_h__arm64_group_others
    n_arch_arm64_clone_c__arm64_exec -.-> n_headers_proc_sec_h__proc_sec_exec
    n_arch_arm64_clone_c__arm64_wait4 -.-> n_arch_arm64_task_h__arm64_reap
    n_arch_arm64_clone_c__arm64_kill -.-> n_arch_arm64_task_h__arm64_alive
    n_arch_arm64_clone_c__arm64_kill -.-> n_arch_arm64_task_h__arm64_end_group
    n_arch_arm64_clone_c__arm64_kill -.-> n_arch_arm64_task_h__task_group
    n_arch_arm64_clone_c__arm64_futex -.-> n_arch_arm64_task_h__arm64_futex_wake
```

## Functions

<a id="arm64_group_pid"></a>

### `arm64_group_pid`

`function` | [arch/arm64/clone.c:56](../../arch/arm64/clone.c#L56)

```c
long arm64_group_pid(void)
```

Docstring: Identity as programs see it: the shell's slot is 1.

**Returns:** `long`

> **Inherited:** Documentation from [`arm64_group_pid`](#arm64_group_pid) (arch/arm64/user.h:132).

*Calls:* [`task_group`](arch.arm64.task.h.md#task_group)

---

<a id="arm64_thread_id"></a>

### `arm64_thread_id`

`function` | [arch/arm64/clone.c:60](../../arch/arm64/clone.c#L60)

```c
long arm64_thread_id(void)
```

**Returns:** `long`

---

<a id="arm64_parent_pid"></a>

### `arm64_parent_pid`

`function` | [arch/arm64/clone.c:64](../../arch/arm64/clone.c#L64)

```c
long arm64_parent_pid(void)
```

**Returns:** `long`

*Calls:* [`task_group`](arch.arm64.task.h.md#task_group)

---

<a id="arm64_clear_tid"></a>

### `arm64_clear_tid`

`function` | [arch/arm64/clone.c:70](../../arch/arm64/clone.c#L70)

```c
void arm64_clear_tid(unsigned long addr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |

---

<a id="arm64_exe_path"></a>

### `arm64_exe_path`

`function` `const` | [arch/arm64/clone.c:74](../../arch/arm64/clone.c#L74)

```c
const char *arm64_exe_path(void)
```

Docstring: Path of the running program (/proc/self/exe).

**Returns:** `char *`

> **Inherited:** Documentation from [`arm64_exe_path`](#arm64_exe_path) (arch/arm64/user.h:137).

*Calls:* [`task_group`](arch.arm64.task.h.md#task_group)

*Called by:* [`arm64_clone`](#arm64_clone), [`arm64_exec`](#arm64_exec)

---

<a id="arm64_clone"></a>

### `arm64_clone`

`function` | [arch/arm64/clone.c:98](../../arch/arm64/clone.c#L98)

```c
long arm64_clone(const arm64_frame_t *f, unsigned long flags, unsigned long stack, unsigned long parent_tid, unsigned long tls, unsigned long child_tid)
```

Docstring: Linux process calls (clone.c).

Program pointers have been checked; path, argv and envp are kernel copies.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |
| `flags` | `unsigned long` |  |  |
| `stack` | `unsigned long` |  |  |
| `parent_tid` | `unsigned long` |  |  |
| `tls` | `unsigned long` |  |  |
| `child_tid` | `unsigned long` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`arm64_clone`](#arm64_clone) (arch/arm64/user.h:125).

*Calls:* [`arm64_exe_path`](#arm64_exe_path), [`arm64_slot_cancel`](arch.arm64.task.h.md#arm64_slot_cancel), [`arm64_slot_new`](arch.arm64.task.h.md#arm64_slot_new), [`arm64_slot_start`](arch.arm64.task.h.md#arm64_slot_start), [`task_group`](arch.arm64.task.h.md#task_group), [`proc_sec_inherit`](headers.proc_sec.h.md#proc_sec_inherit)

---

<a id="arm64_program_begin"></a>

### `arm64_program_begin`

`function` | [arch/arm64/clone.c:155](../../arch/arm64/clone.c#L155)

```c
void arm64_program_begin(const char *name)
```

Docstring: Around a foreground program: its task state, and at its end the wait for its threads.

Returns the final exit code.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

> **Inherited:** Documentation from [`arm64_program_begin`](#arm64_program_begin) (arch/arm64/user.h:79).

---

<a id="arm64_exec"></a>

### `arm64_exec`

`function` | [arch/arm64/clone.c:191](../../arch/arm64/clone.c#L191)

```c
long arm64_exec(arm64_frame_t *f, const char *path, int argc, char **argv, char **envp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |
| `path` | `char *` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |
| `envp` | `char **` |  |  |

**Returns:** `long`

*Calls:* [`arm64_exe_path`](#arm64_exe_path), [`arm64_group_others`](arch.arm64.task.h.md#arm64_group_others), [`proc_sec_exec`](headers.proc_sec.h.md#proc_sec_exec)

---

<a id="arm64_wait4"></a>

### `arm64_wait4`

`function` | [arch/arm64/clone.c:241](../../arch/arm64/clone.c#L241)

```c
long arm64_wait4(long pid, int *status, long options)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `long` |  |  |
| `status` | `int *` |  |  |
| `options` | `long` |  |  |

**Returns:** `long`

*Calls:* [`arm64_reap`](arch.arm64.task.h.md#arm64_reap)

---

<a id="arm64_kill"></a>

### `arm64_kill`

`function` | [arch/arm64/clone.c:256](../../arch/arm64/clone.c#L256)

```c
long arm64_kill(long pid, long sig)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `long` |  |  |
| `sig` | `long` |  |  |

**Returns:** `long`

*Calls:* [`arm64_alive`](arch.arm64.task.h.md#arm64_alive), [`arm64_end_group`](arch.arm64.task.h.md#arm64_end_group), [`task_group`](arch.arm64.task.h.md#task_group)

---

<a id="arm64_futex"></a>

### `arm64_futex`

`function` | [arch/arm64/clone.c:292](../../arch/arm64/clone.c#L292)

```c
long arm64_futex(const unsigned long *a)
```

Docstring: futex(addr, op, value, timeout, -, mask).

The timeout is relative for WAIT and a moment for WAIT_BITSET.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `unsigned long *` |  |  |

**Returns:** `long`

*Calls:* [`arm64_futex_wake`](arch.arm64.task.h.md#arm64_futex_wake)

---

## Macros

<a id="e_noent"></a>

### `E_NOENT`

`macro` | [arch/arm64/clone.c:15](../../arch/arm64/clone.c#L15)

```c
#define E_NOENT
```

---

<a id="e_srch"></a>

### `E_SRCH`

`macro` | [arch/arm64/clone.c:16](../../arch/arm64/clone.c#L16)

```c
#define E_SRCH
```

---

<a id="e_noexec"></a>

### `E_NOEXEC`

`macro` | [arch/arm64/clone.c:17](../../arch/arm64/clone.c#L17)

```c
#define E_NOEXEC
```

---

<a id="e_child"></a>

### `E_CHILD`

`macro` | [arch/arm64/clone.c:18](../../arch/arm64/clone.c#L18)

```c
#define E_CHILD
```

---

<a id="e_again"></a>

### `E_AGAIN`

`macro` | [arch/arm64/clone.c:19](../../arch/arm64/clone.c#L19)

```c
#define E_AGAIN
```

---

<a id="e_nomem"></a>

### `E_NOMEM`

`macro` | [arch/arm64/clone.c:20](../../arch/arm64/clone.c#L20)

```c
#define E_NOMEM
```

---

<a id="e_inval"></a>

### `E_INVAL`

`macro` | [arch/arm64/clone.c:21](../../arch/arm64/clone.c#L21)

```c
#define E_INVAL
```

---

<a id="e_nosys"></a>

### `E_NOSYS`

`macro` | [arch/arm64/clone.c:22](../../arch/arm64/clone.c#L22)

```c
#define E_NOSYS
```

---

<a id="e_timedout"></a>

### `E_TIMEDOUT`

`macro` | [arch/arm64/clone.c:23](../../arch/arm64/clone.c#L23)

```c
#define E_TIMEDOUT
```

---

<a id="clone_signal_mask"></a>

### `CLONE_SIGNAL_MASK`

`macro` | [arch/arm64/clone.c:25](../../arch/arm64/clone.c#L25)

```c
#define CLONE_SIGNAL_MASK
```

---

<a id="clone_fs"></a>

### `CLONE_FS`

`macro` | [arch/arm64/clone.c:26](../../arch/arm64/clone.c#L26)

```c
#define CLONE_FS
```

---

<a id="clone_sighand"></a>

### `CLONE_SIGHAND`

`macro` | [arch/arm64/clone.c:27](../../arch/arm64/clone.c#L27)

```c
#define CLONE_SIGHAND
```

---

<a id="clone_vfork"></a>

### `CLONE_VFORK`

`macro` | [arch/arm64/clone.c:28](../../arch/arm64/clone.c#L28)

```c
#define CLONE_VFORK
```

---

<a id="clone_thread"></a>

### `CLONE_THREAD`

`macro` | [arch/arm64/clone.c:29](../../arch/arm64/clone.c#L29)

```c
#define CLONE_THREAD
```

---

<a id="clone_sysvsem"></a>

### `CLONE_SYSVSEM`

`macro` | [arch/arm64/clone.c:30](../../arch/arm64/clone.c#L30)

```c
#define CLONE_SYSVSEM
```

---

<a id="clone_settls"></a>

### `CLONE_SETTLS`

`macro` | [arch/arm64/clone.c:31](../../arch/arm64/clone.c#L31)

```c
#define CLONE_SETTLS
```

---

<a id="clone_parent_settid"></a>

### `CLONE_PARENT_SETTID`

`macro` | [arch/arm64/clone.c:32](../../arch/arm64/clone.c#L32)

```c
#define CLONE_PARENT_SETTID
```

---

<a id="clone_child_cleartid"></a>

### `CLONE_CHILD_CLEARTID`

`macro` | [arch/arm64/clone.c:33](../../arch/arm64/clone.c#L33)

```c
#define CLONE_CHILD_CLEARTID
```

---

<a id="clone_detached"></a>

### `CLONE_DETACHED`

`macro` | [arch/arm64/clone.c:34](../../arch/arm64/clone.c#L34)

```c
#define CLONE_DETACHED
```

---

<a id="clone_child_settid"></a>

### `CLONE_CHILD_SETTID`

`macro` | [arch/arm64/clone.c:35](../../arch/arm64/clone.c#L35)

```c
#define CLONE_CHILD_SETTID
```

---

<a id="clone_known"></a>

### `CLONE_KNOWN`

`macro` | [arch/arm64/clone.c:36](../../arch/arm64/clone.c#L36)

```c
#define CLONE_KNOWN
```

---

<a id="clone_thread_needs"></a>

### `CLONE_THREAD_NEEDS`

`macro` | [arch/arm64/clone.c:39](../../arch/arm64/clone.c#L39)

```c
#define CLONE_THREAD_NEEDS
```

---

<a id="wnohang"></a>

### `WNOHANG`

`macro` | [arch/arm64/clone.c:41](../../arch/arm64/clone.c#L41)

```c
#define WNOHANG
```

---

<a id="wuntraced"></a>

### `WUNTRACED`

`macro` | [arch/arm64/clone.c:42](../../arch/arm64/clone.c#L42)

```c
#define WUNTRACED
```

---

<a id="sig_chld"></a>

### `SIG_CHLD`

`macro` | [arch/arm64/clone.c:43](../../arch/arm64/clone.c#L43)

```c
#define SIG_CHLD
```

---

<a id="sig_cont"></a>

### `SIG_CONT`

`macro` | [arch/arm64/clone.c:44](../../arch/arm64/clone.c#L44)

```c
#define SIG_CONT
```

---

<a id="sig_urg"></a>

### `SIG_URG`

`macro` | [arch/arm64/clone.c:45](../../arch/arm64/clone.c#L45)

```c
#define SIG_URG
```

---

<a id="sig_winch"></a>

### `SIG_WINCH`

`macro` | [arch/arm64/clone.c:46](../../arch/arm64/clone.c#L46)

```c
#define SIG_WINCH
```

---

<a id="sig_max"></a>

### `SIG_MAX`

`macro` | [arch/arm64/clone.c:47](../../arch/arm64/clone.c#L47)

```c
#define SIG_MAX
```

---

<a id="tick_us"></a>

### `TICK_US`

`macro` | [arch/arm64/clone.c:48](../../arch/arm64/clone.c#L48)

```c
#define TICK_US
```

---

<a id="no_deadline"></a>

### `NO_DEADLINE`

`macro` | [arch/arm64/clone.c:49](../../arch/arm64/clone.c#L49)

```c
#define NO_DEADLINE
```

---

<a id="proc_self_exe"></a>

### `PROC_SELF_EXE`

`macro` | [arch/arm64/clone.c:50](../../arch/arm64/clone.c#L50)

```c
#define PROC_SELF_EXE
```

---

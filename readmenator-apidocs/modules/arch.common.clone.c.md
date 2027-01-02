# `arch/common/clone.c`

> Source: [arch/common/clone.c:1](../../arch/common/clone.c#L1) | language `c` | coverage 17.4% | [API index](../index.md)

Docstring: Linux process calls of the device-tree ports: clone, execve, wait4,

## Contents

- **Functions:** [`proc_group_of`](#proc_group_of), [`port_group_pid`](#port_group_pid), [`port_thread_id`](#port_thread_id), [`port_parent_pid`](#port_parent_pid), [`port_clear_tid`](#port_clear_tid), [`port_exe_path`](#port_exe_path), [`port_clone`](#port_clone), [`port_program_begin`](#port_program_begin), [`port_exec`](#port_exec), [`port_waitid`](#port_waitid), [`port_wait4`](#port_wait4), [`port_kill`](#port_kill), [`port_futex`](#port_futex)
- **Macros:** [`E_NOENT`](#e_noent), [`E_SRCH`](#e_srch), [`E_NOEXEC`](#e_noexec), [`E_CHILD`](#e_child), [`E_AGAIN`](#e_again), [`E_NOMEM`](#e_nomem), [`E_INVAL`](#e_inval), [`E_NOSYS`](#e_nosys), [`E_TIMEDOUT`](#e_timedout), [`CLONE_SIGNAL_MASK`](#clone_signal_mask), [`CLONE_FS`](#clone_fs), [`CLONE_SIGHAND`](#clone_sighand), [`CLONE_VFORK`](#clone_vfork), [`CLONE_THREAD`](#clone_thread), [`CLONE_SYSVSEM`](#clone_sysvsem), [`CLONE_SETTLS`](#clone_settls), [`CLONE_PARENT_SETTID`](#clone_parent_settid), [`CLONE_CHILD_CLEARTID`](#clone_child_cleartid), [`CLONE_DETACHED`](#clone_detached), [`CLONE_CHILD_SETTID`](#clone_child_settid), [`CLONE_KNOWN`](#clone_known), [`CLONE_THREAD_NEEDS`](#clone_thread_needs), [`WNOHANG`](#wnohang), [`WUNTRACED`](#wuntraced), [`SIG_CHLD`](#sig_chld), [`SIG_CONT`](#sig_cont), [`SIG_URG`](#sig_urg), [`SIG_WINCH`](#sig_winch), [`SIG_MAX`](#sig_max), [`TICK_US`](#tick_us), [`NO_DEADLINE`](#no_deadline), [`PROC_SELF_EXE`](#proc_self_exe)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_common_clone_c__port_clone(["port_clone"])
    n_arch_common_clone_c__port_exe_path(["port_exe_path"])
    n_arch_common_clone_c__port_exec(["port_exec"])
    n_arch_common_clone_c__port_group_pid(["port_group_pid"])
    n_arch_common_task_h__task_group["task.task_group"]
    n_arch_common_clone_c__port_parent_pid(["port_parent_pid"])
    n_arch_common_task_h__port_slot_cancel["task.port_slot_cancel"]
    n_arch_common_task_h__port_slot_new["task.port_slot_new"]
    n_arch_common_task_h__port_slot_start["task.port_slot_start"]
    n_headers_proc_sec_h__proc_sec_inherit["proc_sec.proc_sec_inherit"]
    n_arch_common_task_h__port_group_others["task.port_group_others"]
    n_headers_proc_sec_h__proc_sec_exec["proc_sec.proc_sec_exec"]
    n_headers_proc_sec_h__proc_sec_set_args["proc_sec.proc_sec_set_args"]
    n_arch_common_clone_c__port_waitid(["port_waitid"])
    n_arch_common_task_h__port_reap["task.port_reap"]
    n_arch_common_clone_c__port_wait4(["port_wait4"])
    n_arch_common_clone_c__port_kill(["port_kill"])
    n_arch_common_task_h__port_alive["task.port_alive"]
    n_arch_common_task_h__port_end_group["task.port_end_group"]
    n_arch_common_clone_c__port_futex(["port_futex"])
    n_arch_common_task_h__port_futex_wake["task.port_futex_wake"]
    n_arch_common_clone_c__port_clone --> n_arch_common_clone_c__port_exe_path
    n_arch_common_clone_c__port_exec --> n_arch_common_clone_c__port_exe_path
    n_arch_common_clone_c__port_group_pid -.-> n_arch_common_task_h__task_group
    n_arch_common_clone_c__port_parent_pid -.-> n_arch_common_task_h__task_group
    n_arch_common_clone_c__port_exe_path -.-> n_arch_common_task_h__task_group
    n_arch_common_clone_c__port_clone -.-> n_arch_common_task_h__port_slot_cancel
    n_arch_common_clone_c__port_clone -.-> n_arch_common_task_h__port_slot_new
    n_arch_common_clone_c__port_clone -.-> n_arch_common_task_h__port_slot_start
    n_arch_common_clone_c__port_clone -.-> n_arch_common_task_h__task_group
    n_arch_common_clone_c__port_clone -.-> n_headers_proc_sec_h__proc_sec_inherit
    n_arch_common_clone_c__port_exec -.-> n_arch_common_task_h__port_group_others
    n_arch_common_clone_c__port_exec -.-> n_headers_proc_sec_h__proc_sec_exec
    n_arch_common_clone_c__port_exec -.-> n_headers_proc_sec_h__proc_sec_set_args
    n_arch_common_clone_c__port_waitid -.-> n_arch_common_task_h__port_reap
    n_arch_common_clone_c__port_waitid -.-> n_arch_common_task_h__task_group
    n_arch_common_clone_c__port_wait4 -.-> n_arch_common_task_h__port_reap
    n_arch_common_clone_c__port_kill -.-> n_arch_common_task_h__port_alive
    n_arch_common_clone_c__port_kill -.-> n_arch_common_task_h__port_end_group
    n_arch_common_clone_c__port_kill -.-> n_arch_common_task_h__task_group
    n_arch_common_clone_c__port_futex -.-> n_arch_common_task_h__port_futex_wake
```

## Functions

<a id="proc_group_of"></a>

### `proc_group_of`

`function` | [arch/common/clone.c:55](../../arch/common/clone.c#L55)

```c
int proc_group_of(int pid)
```

First thread of pid's process; a slot that is no thread answers itself.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`proc_group_of`](#proc_group_of) (headers/sched.h:490).

---

<a id="port_group_pid"></a>

### `port_group_pid`

`function` | [arch/common/clone.c:59](../../arch/common/clone.c#L59)

```c
long port_group_pid(void)
```

Docstring: Identity as programs see it: the shell's slot is 1.

**Returns:** `long`

> **Inherited:** Documentation from [`port_group_pid`](#port_group_pid) (arch/common/user.h:144).

*Calls:* [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_thread_id"></a>

### `port_thread_id`

`function` | [arch/common/clone.c:63](../../arch/common/clone.c#L63)

```c
long port_thread_id(void)
```

**Returns:** `long`

---

<a id="port_parent_pid"></a>

### `port_parent_pid`

`function` | [arch/common/clone.c:67](../../arch/common/clone.c#L67)

```c
long port_parent_pid(void)
```

**Returns:** `long`

*Calls:* [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_clear_tid"></a>

### `port_clear_tid`

`function` | [arch/common/clone.c:73](../../arch/common/clone.c#L73)

```c
void port_clear_tid(unsigned long addr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |

---

<a id="port_exe_path"></a>

### `port_exe_path`

`function` `const` | [arch/common/clone.c:77](../../arch/common/clone.c#L77)

```c
const char *port_exe_path(void)
```

Docstring: Path of the running program (/proc/self/exe).

**Returns:** `char *`

> **Inherited:** Documentation from [`port_exe_path`](#port_exe_path) (arch/common/user.h:149).

*Calls:* [`task_group`](arch.common.task.h.md#task_group)

*Called by:* [`port_clone`](#port_clone), [`port_exec`](#port_exec)

---

<a id="port_clone"></a>

### `port_clone`

`function` | [arch/common/clone.c:101](../../arch/common/clone.c#L101)

```c
long port_clone(const port_frame_t *f, unsigned long flags, unsigned long stack, unsigned long parent_tid, unsigned long tls, unsigned long child_tid)
```

Docstring: Linux process calls (clone.c).

Program pointers have been checked; path, argv and envp are kernel copies.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `flags` | `unsigned long` |  |  |
| `stack` | `unsigned long` |  |  |
| `parent_tid` | `unsigned long` |  |  |
| `tls` | `unsigned long` |  |  |
| `child_tid` | `unsigned long` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`port_clone`](#port_clone) (arch/common/user.h:137).

*Calls:* [`port_exe_path`](#port_exe_path), [`port_slot_cancel`](arch.common.task.h.md#port_slot_cancel), [`port_slot_new`](arch.common.task.h.md#port_slot_new), [`port_slot_start`](arch.common.task.h.md#port_slot_start), [`task_group`](arch.common.task.h.md#task_group), [`proc_sec_inherit`](headers.proc_sec.h.md#proc_sec_inherit)

---

<a id="port_program_begin"></a>

### `port_program_begin`

`function` | [arch/common/clone.c:158](../../arch/common/clone.c#L158)

```c
void port_program_begin(const char *name)
```

Docstring: Around a foreground program: its task state, and at its end the wait for its threads.

Returns the final exit code.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

> **Inherited:** Documentation from [`port_program_begin`](#port_program_begin) (arch/common/user.h:79).

---

<a id="port_exec"></a>

### `port_exec`

`function` | [arch/common/clone.c:194](../../arch/common/clone.c#L194)

```c
long port_exec(port_frame_t *f, const char *path, int argc, char **argv, char **envp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `path` | `char *` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |
| `envp` | `char **` |  |  |

**Returns:** `long`

*Calls:* [`port_exe_path`](#port_exe_path), [`port_group_others`](arch.common.task.h.md#port_group_others), [`proc_sec_exec`](headers.proc_sec.h.md#proc_sec_exec), [`proc_sec_set_args`](headers.proc_sec.h.md#proc_sec_set_args)

---

<a id="port_waitid"></a>

### `port_waitid`

`function` | [arch/common/clone.c:269](../../arch/common/clone.c#L269)

```c
long port_waitid(int idtype, long id, int options, int *pid_out, int *code_out, int *exited_out, int *uid_out)
```

Docstring: waitid core for the ports: WNOWAIT peek, P_PID/P_PGID/P_ALL, and exited-only reporting (the ports have no stopped state).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idtype` | `int` |  |  |
| `id` | `long` |  |  |
| `options` | `int` |  |  |
| `pid_out` | `int *` |  |  |
| `code_out` | `int *` |  |  |
| `exited_out` | `int *` |  |  |
| `uid_out` | `int *` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`port_waitid`](#port_waitid) (arch/common/task.h:73).

*Calls:* [`port_reap`](arch.common.task.h.md#port_reap), [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_wait4"></a>

### `port_wait4`

`function` | [arch/common/clone.c:301](../../arch/common/clone.c#L301)

```c
long port_wait4(long pid, int *status, long options)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `long` |  |  |
| `status` | `int *` |  |  |
| `options` | `long` |  |  |

**Returns:** `long`

*Calls:* [`port_reap`](arch.common.task.h.md#port_reap)

---

<a id="port_kill"></a>

### `port_kill`

`function` | [arch/common/clone.c:316](../../arch/common/clone.c#L316)

```c
long port_kill(long pid, long sig)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `long` |  |  |
| `sig` | `long` |  |  |

**Returns:** `long`

*Calls:* [`port_alive`](arch.common.task.h.md#port_alive), [`port_end_group`](arch.common.task.h.md#port_end_group), [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_futex"></a>

### `port_futex`

`function` | [arch/common/clone.c:352](../../arch/common/clone.c#L352)

```c
long port_futex(const unsigned long *a)
```

Docstring: futex(addr, op, value, timeout, -, mask).

The timeout is relative for WAIT and a moment for WAIT_BITSET.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `unsigned long *` |  |  |

**Returns:** `long`

*Calls:* [`port_futex_wake`](arch.common.task.h.md#port_futex_wake)

---

## Macros

<a id="e_noent"></a>

### `E_NOENT`

`macro` | [arch/common/clone.c:14](../../arch/common/clone.c#L14)

```c
#define E_NOENT
```

---

<a id="e_srch"></a>

### `E_SRCH`

`macro` | [arch/common/clone.c:15](../../arch/common/clone.c#L15)

```c
#define E_SRCH
```

---

<a id="e_noexec"></a>

### `E_NOEXEC`

`macro` | [arch/common/clone.c:16](../../arch/common/clone.c#L16)

```c
#define E_NOEXEC
```

---

<a id="e_child"></a>

### `E_CHILD`

`macro` | [arch/common/clone.c:17](../../arch/common/clone.c#L17)

```c
#define E_CHILD
```

---

<a id="e_again"></a>

### `E_AGAIN`

`macro` | [arch/common/clone.c:18](../../arch/common/clone.c#L18)

```c
#define E_AGAIN
```

---

<a id="e_nomem"></a>

### `E_NOMEM`

`macro` | [arch/common/clone.c:19](../../arch/common/clone.c#L19)

```c
#define E_NOMEM
```

---

<a id="e_inval"></a>

### `E_INVAL`

`macro` | [arch/common/clone.c:20](../../arch/common/clone.c#L20)

```c
#define E_INVAL
```

---

<a id="e_nosys"></a>

### `E_NOSYS`

`macro` | [arch/common/clone.c:21](../../arch/common/clone.c#L21)

```c
#define E_NOSYS
```

---

<a id="e_timedout"></a>

### `E_TIMEDOUT`

`macro` | [arch/common/clone.c:22](../../arch/common/clone.c#L22)

```c
#define E_TIMEDOUT
```

---

<a id="clone_signal_mask"></a>

### `CLONE_SIGNAL_MASK`

`macro` | [arch/common/clone.c:24](../../arch/common/clone.c#L24)

```c
#define CLONE_SIGNAL_MASK
```

---

<a id="clone_fs"></a>

### `CLONE_FS`

`macro` | [arch/common/clone.c:25](../../arch/common/clone.c#L25)

```c
#define CLONE_FS
```

---

<a id="clone_sighand"></a>

### `CLONE_SIGHAND`

`macro` | [arch/common/clone.c:26](../../arch/common/clone.c#L26)

```c
#define CLONE_SIGHAND
```

---

<a id="clone_vfork"></a>

### `CLONE_VFORK`

`macro` | [arch/common/clone.c:27](../../arch/common/clone.c#L27)

```c
#define CLONE_VFORK
```

---

<a id="clone_thread"></a>

### `CLONE_THREAD`

`macro` | [arch/common/clone.c:28](../../arch/common/clone.c#L28)

```c
#define CLONE_THREAD
```

---

<a id="clone_sysvsem"></a>

### `CLONE_SYSVSEM`

`macro` | [arch/common/clone.c:29](../../arch/common/clone.c#L29)

```c
#define CLONE_SYSVSEM
```

---

<a id="clone_settls"></a>

### `CLONE_SETTLS`

`macro` | [arch/common/clone.c:30](../../arch/common/clone.c#L30)

```c
#define CLONE_SETTLS
```

---

<a id="clone_parent_settid"></a>

### `CLONE_PARENT_SETTID`

`macro` | [arch/common/clone.c:31](../../arch/common/clone.c#L31)

```c
#define CLONE_PARENT_SETTID
```

---

<a id="clone_child_cleartid"></a>

### `CLONE_CHILD_CLEARTID`

`macro` | [arch/common/clone.c:32](../../arch/common/clone.c#L32)

```c
#define CLONE_CHILD_CLEARTID
```

---

<a id="clone_detached"></a>

### `CLONE_DETACHED`

`macro` | [arch/common/clone.c:33](../../arch/common/clone.c#L33)

```c
#define CLONE_DETACHED
```

---

<a id="clone_child_settid"></a>

### `CLONE_CHILD_SETTID`

`macro` | [arch/common/clone.c:34](../../arch/common/clone.c#L34)

```c
#define CLONE_CHILD_SETTID
```

---

<a id="clone_known"></a>

### `CLONE_KNOWN`

`macro` | [arch/common/clone.c:35](../../arch/common/clone.c#L35)

```c
#define CLONE_KNOWN
```

---

<a id="clone_thread_needs"></a>

### `CLONE_THREAD_NEEDS`

`macro` | [arch/common/clone.c:38](../../arch/common/clone.c#L38)

```c
#define CLONE_THREAD_NEEDS
```

---

<a id="wnohang"></a>

### `WNOHANG`

`macro` | [arch/common/clone.c:40](../../arch/common/clone.c#L40)

```c
#define WNOHANG
```

---

<a id="wuntraced"></a>

### `WUNTRACED`

`macro` | [arch/common/clone.c:41](../../arch/common/clone.c#L41)

```c
#define WUNTRACED
```

---

<a id="sig_chld"></a>

### `SIG_CHLD`

`macro` | [arch/common/clone.c:42](../../arch/common/clone.c#L42)

```c
#define SIG_CHLD
```

---

<a id="sig_cont"></a>

### `SIG_CONT`

`macro` | [arch/common/clone.c:43](../../arch/common/clone.c#L43)

```c
#define SIG_CONT
```

---

<a id="sig_urg"></a>

### `SIG_URG`

`macro` | [arch/common/clone.c:44](../../arch/common/clone.c#L44)

```c
#define SIG_URG
```

---

<a id="sig_winch"></a>

### `SIG_WINCH`

`macro` | [arch/common/clone.c:45](../../arch/common/clone.c#L45)

```c
#define SIG_WINCH
```

---

<a id="sig_max"></a>

### `SIG_MAX`

`macro` | [arch/common/clone.c:46](../../arch/common/clone.c#L46)

```c
#define SIG_MAX
```

---

<a id="tick_us"></a>

### `TICK_US`

`macro` | [arch/common/clone.c:47](../../arch/common/clone.c#L47)

```c
#define TICK_US
```

---

<a id="no_deadline"></a>

### `NO_DEADLINE`

`macro` | [arch/common/clone.c:48](../../arch/common/clone.c#L48)

```c
#define NO_DEADLINE
```

---

<a id="proc_self_exe"></a>

### `PROC_SELF_EXE`

`macro` | [arch/common/clone.c:49](../../arch/common/clone.c#L49)

```c
#define PROC_SELF_EXE
```

---

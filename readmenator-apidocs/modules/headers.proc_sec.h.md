# `headers/proc_sec.h`

> Source: [headers/proc_sec.h:1](../../headers/proc_sec.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

Docstring: proc_sec.h -- per-process security state behind the Linux

## Contents

- **Functions:** [`proc_sec_inherit`](#proc_sec_inherit), [`proc_sec_release`](#proc_sec_release), [`proc_sec_exec`](#proc_sec_exec), [`proc_sec_set_exe`](#proc_sec_set_exe), [`proc_sec_exe`](#proc_sec_exe), [`proc_sec_set_args`](#proc_sec_set_args), [`proc_sec_args`](#proc_sec_args), [`it`](#it), [`proc_sec_filter`](#proc_sec_filter), [`proc_sec_prctl`](#proc_sec_prctl), [`proc_sec_seccomp`](#proc_sec_seccomp)
- **Macros:** [`SECCOMP_FILTERS_MAX`](#seccomp_filters_max), [`SECCOMP_KILL_EXIT`](#seccomp_kill_exit), [`PROC_SEC_ARGS_MAX`](#proc_sec_args_max)

## Functions

<a id="proc_sec_inherit"></a>

### `proc_sec_inherit`

`function` | [headers/proc_sec.h:23](../../headers/proc_sec.h#L23)

```c
void proc_sec_inherit(int child, int parent);
```

Lifecycle (callers hold sched_lock where noted in sched.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `child` | `int` |  |  |
| `parent` | `int` |  |  |

*Called by:* [`port_clone`](arch.common.clone.c.md#port_clone), [`do_fork_ex`](kernel.sched.c.md#do_fork_ex), [`do_thread_spawn`](kernel.sched.c.md#do_thread_spawn)

---

<a id="proc_sec_release"></a>

### `proc_sec_release`

`function` | [headers/proc_sec.h:24](../../headers/proc_sec.h#L24)

```c
void proc_sec_release(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`ETREL_CHILD_STACK_SZ`](kernel.exec.c.md#etrel_child_stack_sz)

---

<a id="proc_sec_exec"></a>

### `proc_sec_exec`

`function` | [headers/proc_sec.h:25](../../headers/proc_sec.h#L25)

```c
void proc_sec_exec(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`port_exec`](arch.common.clone.c.md#port_exec), [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="proc_sec_set_exe"></a>

### `proc_sec_set_exe`

`function` | [headers/proc_sec.h:26](../../headers/proc_sec.h#L26)

```c
void proc_sec_set_exe(int pid, const char *resolved);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `resolved` | `char *` |  |  |

*Called by:* [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="proc_sec_exe"></a>

### `proc_sec_exe`

`function` `const` | [headers/proc_sec.h:28](../../headers/proc_sec.h#L28)

```c
const char *proc_sec_exe(int pid);
```

Resolved image path of pid ("" when unknown).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `char *`

*Called by:* [`PROC_SELF_EXE`](kernel.syscalls.c.md#proc_self_exe), [`sys_linux_execve`](kernel.syscalls_proc.c.md#sys_linux_execve)

---

<a id="proc_sec_set_args"></a>

### `proc_sec_set_args`

`function` | [headers/proc_sec.h:34](../../headers/proc_sec.h#L34)

```c
void proc_sec_set_args(int pid, int argc, char *const *argv);
```

Keep a copy of a new image's argv (kernel strings).

Without memory for it the process runs and its cmdline reads empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char *const *` |  |  |

*Called by:* [`port_exec`](arch.common.clone.c.md#port_exec), [`proc_spawn_elf`](arch.common.task.c.md#proc_spawn_elf), [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="proc_sec_args"></a>

### `proc_sec_args`

`function` | [headers/proc_sec.h:36](../../headers/proc_sec.h#L36)

```c
unsigned proc_sec_args(int pid, char *out, unsigned cap);
```

Copy pid's argv, each string NUL-terminated, into out; the length.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `unsigned` |  |  |

**Returns:** `unsigned`

---

<a id="it"></a>

### `it`

`function` | [headers/proc_sec.h:39](../../headers/proc_sec.h#L39)

```c
* the syscall must answer in *ret when a filter decided it (ERRNO, TRACE, * USER_NOTIF);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `USER_NOTIF` |  |  |  |

**Returns:** `* the syscall must answer in *ret when a filter decided`

---

<a id="proc_sec_filter"></a>

### `proc_sec_filter`

`function` | [headers/proc_sec.h:42](../../headers/proc_sec.h#L42)

```c
int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret);
```

Run the caller's filters for syscall n.

Returns 1 and stores the value the syscall must answer in *ret when a filter decided it (ERRNO, TRACE, USER_NOTIF); kills the caller for KILL and TRAP; returns 0 to let the syscall run.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `long` |  |  |
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |
| `ret` | `long *` |  |  |

**Returns:** `int`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="proc_sec_prctl"></a>

### `proc_sec_prctl`

`function` | [headers/proc_sec.h:44](../../headers/proc_sec.h#L44)

```c
long proc_sec_prctl(long option, long a2, long a3, long a4, long a5);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `option` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="proc_sec_seccomp"></a>

### `proc_sec_seccomp`

`function` | [headers/proc_sec.h:45](../../headers/proc_sec.h#L45)

```c
long proc_sec_seccomp(long op, long flags, long uargs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `op` | `long` |  |  |
| `flags` | `long` |  |  |
| `uargs` | `long` |  |  |

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

## Macros

<a id="seccomp_filters_max"></a>

### `SECCOMP_FILTERS_MAX`

`macro` | [headers/proc_sec.h:16](../../headers/proc_sec.h#L16)

```c
#define SECCOMP_FILTERS_MAX
```

Stacked filters per process and instructions per filter.

---

<a id="seccomp_kill_exit"></a>

### `SECCOMP_KILL_EXIT`

`macro` | [headers/proc_sec.h:20](../../headers/proc_sec.h#L20)

```c
#define SECCOMP_KILL_EXIT
```

Exit code of a process or thread a filter kills: a death by SIGSYS (31), recorded negative like every MiniOS signal death, so wait4 reports WIFSIGNALED with WTERMSIG == SIGSYS.

---

<a id="proc_sec_args_max"></a>

### `PROC_SEC_ARGS_MAX`

`macro` | [headers/proc_sec.h:31](../../headers/proc_sec.h#L31)

```c
#define PROC_SEC_ARGS_MAX
```

Bytes of argv kept for /proc/<pid>/cmdline.

---

# `arch/common/task.h`

> Source: [arch/common/task.h:1](../../arch/common/task.h#L1) | language `h` | coverage 62.5% | [API index](../index.md)

Docstring: State of the task slots, shared by task.c (turns, ends) and clone.c (Linux process calls).

## Contents

- **Structs:** [`task_t`](#task_t)
- **Functions:** [`task_group`](#task_group), [`port_alive`](#port_alive), [`port_slot_new`](#port_slot_new), [`port_slot_cancel`](#port_slot_cancel), [`port_slot_start`](#port_slot_start), [`port_reap`](#port_reap), [`port_waitid`](#port_waitid), [`port_end_group`](#port_end_group), [`port_futex_wake`](#port_futex_wake), [`port_group_others`](#port_group_others)
- **Macros:** [`FIRST_TASK`](#first_task), [`KSTACK_BYTES`](#kstack_bytes), [`KILL_MARK`](#kill_mark), [`KILL_CODE`](#kill_code)
- **Variables:** [`port_tasks`](#port_tasks)

## Structs

<a id="task_t"></a>

### `task_t`

`struct` | [arch/common/task.h:17](../../arch/common/task.h#L17)

```c
typedef struct
```

---

## Functions

<a id="task_group"></a>

### `task_group`

`function` `inline` `static` | [arch/common/task.h:56](../../arch/common/task.h#L56)

```c
static inline int task_group(void)
```

**Returns:** `int`

*Called by:* [`port_clone`](arch.common.clone.c.md#port_clone), [`port_exe_path`](arch.common.clone.c.md#port_exe_path), [`port_group_pid`](arch.common.clone.c.md#port_group_pid), [`port_kill`](arch.common.clone.c.md#port_kill), [`port_parent_pid`](arch.common.clone.c.md#port_parent_pid), [`port_waitid`](arch.common.clone.c.md#port_waitid), [`port_cwd_changed`](arch.common.task.c.md#port_cwd_changed), [`port_graphics_claim`](arch.common.task.c.md#port_graphics_claim), [`port_graphics_mine`](arch.common.task.c.md#port_graphics_mine), [`port_graphics_release`](arch.common.task.c.md#port_graphics_release), [`port_group_others`](arch.common.task.c.md#port_group_others), [`port_reap`](arch.common.task.c.md#port_reap) and 3 more

---

<a id="port_alive"></a>

### `port_alive`

`function` | [arch/common/task.h:61](../../arch/common/task.h#L61)

```c
int port_alive(int pid);
```

Docstring: 1 while the slot holds a task that has not ended.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`port_kill`](arch.common.clone.c.md#port_kill)

---

<a id="port_slot_new"></a>

### `port_slot_new`

`function` | [arch/common/task.h:65](../../arch/common/task.h#L65)

```c
int port_slot_new(const char *name);
```

Docstring: Reserve a slot with a kernel stack that starts in port_task_first; space and descriptors are the caller's to add, then port_slot_start.

Negative errno when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`port_clone`](arch.common.clone.c.md#port_clone)

---

<a id="port_slot_cancel"></a>

### `port_slot_cancel`

`function` | [arch/common/task.h:66](../../arch/common/task.h#L66)

```c
void port_slot_cancel(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`port_clone`](arch.common.clone.c.md#port_clone)

---

<a id="port_slot_start"></a>

### `port_slot_start`

`function` | [arch/common/task.h:67](../../arch/common/task.h#L67)

```c
void port_slot_start(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`port_clone`](arch.common.clone.c.md#port_clone)

---

<a id="port_reap"></a>

### `port_reap`

`function` | [arch/common/task.h:70](../../arch/common/task.h#L70)

```c
int port_reap(int pid, int forked, int *code, int *exited);
```

Docstring: Collect an ended child of the current program: pid or -1 for any; forked selects whose child it is. -1 when none has ended.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `forked` | `int` |  |  |
| `code` | `int *` |  |  |
| `exited` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`port_wait4`](arch.common.clone.c.md#port_wait4), [`port_waitid`](arch.common.clone.c.md#port_waitid)

---

<a id="port_waitid"></a>

### `port_waitid`

`function` | [arch/common/task.h:73](../../arch/common/task.h#L73)

```c
long port_waitid(int idtype, long id, int options, int *pid_out, int *code_out, int *exited_out, int *uid_out);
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

---

<a id="port_end_group"></a>

### `port_end_group`

`function` | [arch/common/task.h:76](../../arch/common/task.h#L76)

```c
void port_end_group(int group, int code, int exited);
```

Docstring: End every thread of a program, but not the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `group` | `int` |  |  |
| `code` | `int` |  |  |
| `exited` | `int` |  |  |

*Called by:* [`port_kill`](arch.common.clone.c.md#port_kill)

---

<a id="port_futex_wake"></a>

### `port_futex_wake`

`function` | [arch/common/task.h:78](../../arch/common/task.h#L78)

```c
int port_futex_wake(unsigned long addr, int most);
```

Docstring: Wake futex waiters of the current space; how many woke.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `most` | `int` |  |  |

**Returns:** `int`

*Called by:* [`port_futex`](arch.common.clone.c.md#port_futex)

---

<a id="port_group_others"></a>

### `port_group_others`

`function` | [arch/common/task.h:80](../../arch/common/task.h#L80)

```c
int port_group_others(void);
```

Docstring: Highest number of threads of the group besides the caller.

**Returns:** `int`

*Called by:* [`port_exec`](arch.common.clone.c.md#port_exec)

---

## Macros

<a id="first_task"></a>

### `FIRST_TASK`

`macro` | [arch/common/task.h:11](../../arch/common/task.h#L11)

```c
#define FIRST_TASK
```

Docstring: Slot 1 stays empty: the shell's slot calls its program 1.

---

<a id="kstack_bytes"></a>

### `KSTACK_BYTES`

`macro` | [arch/common/task.h:12](../../arch/common/task.h#L12)

```c
#define KSTACK_BYTES
```

---

<a id="kill_mark"></a>

### `KILL_MARK`

`macro` | [arch/common/task.h:14](../../arch/common/task.h#L14)

```c
#define KILL_MARK
```

Docstring: In kill_code: somebody chose an exit code, which may be 0.

---

<a id="kill_code"></a>

### `KILL_CODE`

`macro` | [arch/common/task.h:15](../../arch/common/task.h#L15)

```c
#define KILL_CODE(k)
```

*Called by:* [`port_task_first`](arch.common.task.c.md#port_task_first), [`port_task_wait`](arch.common.task.c.md#port_task_wait), [`yield`](arch.common.task.c.md#yield)

---

## Variables

<a id="port_tasks"></a>

### `port_tasks`

`variable` `extern` | [arch/common/task.h:54](../../arch/common/task.h#L54)

```c
extern task_t port_tasks[MAX_PROCS];
```

---

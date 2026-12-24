# `arch/arm64/task.h`

> Source: [arch/arm64/task.h:1](../../arch/arm64/task.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

Docstring: State of the task slots, shared by task.c (turns, ends) and clone.c (Linux process calls).

## Contents

- **Structs:** [`task_t`](#task_t)
- **Functions:** [`task_group`](#task_group), [`arm64_alive`](#arm64_alive), [`arm64_slot_new`](#arm64_slot_new), [`arm64_slot_cancel`](#arm64_slot_cancel), [`arm64_slot_start`](#arm64_slot_start), [`arm64_reap`](#arm64_reap), [`arm64_end_group`](#arm64_end_group), [`arm64_futex_wake`](#arm64_futex_wake), [`arm64_group_others`](#arm64_group_others)
- **Macros:** [`FIRST_TASK`](#first_task), [`KSTACK_BYTES`](#kstack_bytes), [`KILL_MARK`](#kill_mark), [`KILL_CODE`](#kill_code)
- **Variables:** [`arm64_tasks`](#arm64_tasks)

## Structs

<a id="task_t"></a>

### `task_t`

`struct` | [arch/arm64/task.h:17](../../arch/arm64/task.h#L17)

```c
typedef struct
```

---

## Functions

<a id="task_group"></a>

### `task_group`

`function` `inline` `static` | [arch/arm64/task.h:56](../../arch/arm64/task.h#L56)

```c
static inline int task_group(void)
```

**Returns:** `int`

*Called by:* [`arm64_clone`](arch.arm64.clone.c.md#arm64_clone), [`arm64_exe_path`](arch.arm64.clone.c.md#arm64_exe_path), [`arm64_group_pid`](arch.arm64.clone.c.md#arm64_group_pid), [`arm64_kill`](arch.arm64.clone.c.md#arm64_kill), [`arm64_parent_pid`](arch.arm64.clone.c.md#arm64_parent_pid), [`arm64_cwd_changed`](arch.arm64.task.c.md#arm64_cwd_changed), [`arm64_graphics_claim`](arch.arm64.task.c.md#arm64_graphics_claim), [`arm64_graphics_mine`](arch.arm64.task.c.md#arm64_graphics_mine), [`arm64_graphics_release`](arch.arm64.task.c.md#arm64_graphics_release), [`arm64_group_others`](arch.arm64.task.c.md#arm64_group_others), [`arm64_reap`](arch.arm64.task.c.md#arm64_reap), [`arm64_task_exit`](arch.arm64.task.c.md#arm64_task_exit) and 2 more

---

<a id="arm64_alive"></a>

### `arm64_alive`

`function` | [arch/arm64/task.h:61](../../arch/arm64/task.h#L61)

```c
int arm64_alive(int pid);
```

Docstring: 1 while the slot holds a task that has not ended.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`arm64_kill`](arch.arm64.clone.c.md#arm64_kill)

---

<a id="arm64_slot_new"></a>

### `arm64_slot_new`

`function` | [arch/arm64/task.h:65](../../arch/arm64/task.h#L65)

```c
int arm64_slot_new(const char *name);
```

Docstring: Reserve a slot with a kernel stack that starts in arm64_task_first; space and descriptors are the caller's to add, then arm64_slot_start.

Negative errno when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`arm64_clone`](arch.arm64.clone.c.md#arm64_clone)

---

<a id="arm64_slot_cancel"></a>

### `arm64_slot_cancel`

`function` | [arch/arm64/task.h:66](../../arch/arm64/task.h#L66)

```c
void arm64_slot_cancel(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`arm64_clone`](arch.arm64.clone.c.md#arm64_clone)

---

<a id="arm64_slot_start"></a>

### `arm64_slot_start`

`function` | [arch/arm64/task.h:67](../../arch/arm64/task.h#L67)

```c
void arm64_slot_start(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`arm64_clone`](arch.arm64.clone.c.md#arm64_clone)

---

<a id="arm64_reap"></a>

### `arm64_reap`

`function` | [arch/arm64/task.h:70](../../arch/arm64/task.h#L70)

```c
int arm64_reap(int pid, int forked, int *code, int *exited);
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

*Called by:* [`arm64_wait4`](arch.arm64.clone.c.md#arm64_wait4)

---

<a id="arm64_end_group"></a>

### `arm64_end_group`

`function` | [arch/arm64/task.h:72](../../arch/arm64/task.h#L72)

```c
void arm64_end_group(int group, int code, int exited);
```

Docstring: End every thread of a program, but not the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `group` | `int` |  |  |
| `code` | `int` |  |  |
| `exited` | `int` |  |  |

*Called by:* [`arm64_kill`](arch.arm64.clone.c.md#arm64_kill)

---

<a id="arm64_futex_wake"></a>

### `arm64_futex_wake`

`function` | [arch/arm64/task.h:74](../../arch/arm64/task.h#L74)

```c
int arm64_futex_wake(unsigned long addr, int most);
```

Docstring: Wake futex waiters of the current space; how many woke.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `most` | `int` |  |  |

**Returns:** `int`

*Called by:* [`arm64_futex`](arch.arm64.clone.c.md#arm64_futex)

---

<a id="arm64_group_others"></a>

### `arm64_group_others`

`function` | [arch/arm64/task.h:76](../../arch/arm64/task.h#L76)

```c
int arm64_group_others(void);
```

Docstring: Highest number of threads of the group besides the caller.

**Returns:** `int`

*Called by:* [`arm64_exec`](arch.arm64.clone.c.md#arm64_exec)

---

## Macros

<a id="first_task"></a>

### `FIRST_TASK`

`macro` | [arch/arm64/task.h:11](../../arch/arm64/task.h#L11)

```c
#define FIRST_TASK
```

Docstring: Slot 1 stays empty: the shell's slot calls its program 1.

---

<a id="kstack_bytes"></a>

### `KSTACK_BYTES`

`macro` | [arch/arm64/task.h:12](../../arch/arm64/task.h#L12)

```c
#define KSTACK_BYTES
```

---

<a id="kill_mark"></a>

### `KILL_MARK`

`macro` | [arch/arm64/task.h:14](../../arch/arm64/task.h#L14)

```c
#define KILL_MARK
```

Docstring: In kill_code: somebody chose an exit code, which may be 0.

---

<a id="kill_code"></a>

### `KILL_CODE`

`macro` | [arch/arm64/task.h:15](../../arch/arm64/task.h#L15)

```c
#define KILL_CODE(k)
```

*Called by:* [`arm64_task_first`](arch.arm64.task.c.md#arm64_task_first), [`arm64_task_wait`](arch.arm64.task.c.md#arm64_task_wait), [`yield`](arch.arm64.task.c.md#yield)

---

## Variables

<a id="arm64_tasks"></a>

### `arm64_tasks`

`variable` `extern` | [arch/arm64/task.h:54](../../arch/arm64/task.h#L54)

```c
extern task_t arm64_tasks[MAX_PROCS];
```

---

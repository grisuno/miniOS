# `headers/pledge.h`

> Source: [headers/pledge.h:1](../../headers/pledge.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

Docstring: pledge.h -- the native sandbox: promises and unveiled paths

## Contents

- **Functions:** [`pledge_inherit`](#pledge_inherit), [`pledge_release`](#pledge_release), [`pledge_exec`](#pledge_exec), [`pledge_check`](#pledge_check), [`pledge_active`](#pledge_active), [`unveil_check`](#unveil_check), [`sys_pledge`](#sys_pledge), [`sys_unveil`](#sys_unveil)
- **Macros:** [`UNVEIL_R`](#unveil_r), [`UNVEIL_W`](#unveil_w), [`UNVEIL_X`](#unveil_x), [`UNVEIL_C`](#unveil_c), [`PLEDGE_STRING_MAX`](#pledge_string_max), [`UNVEIL_MAX`](#unveil_max)

## Functions

<a id="pledge_inherit"></a>

### `pledge_inherit`

`function` | [headers/pledge.h:24](../../headers/pledge.h#L24)

```c
void pledge_inherit(int child, int parent);
```

Lifecycle, called by proc_sec.c with the hooks of the same name.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `child` | `int` |  |  |
| `parent` | `int` |  |  |

*Called by:* [`proc_spawn_elf`](arch.common.task.c.md#proc_spawn_elf), [`proc_sec_inherit`](kernel.proc_sec.c.md#proc_sec_inherit)

---

<a id="pledge_release"></a>

### `pledge_release`

`function` | [headers/pledge.h:25](../../headers/pledge.h#L25)

```c
void pledge_release(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`proc_sec_release`](kernel.proc_sec.c.md#proc_sec_release)

---

<a id="pledge_exec"></a>

### `pledge_exec`

`function` | [headers/pledge.h:26](../../headers/pledge.h#L26)

```c
void pledge_exec(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`proc_spawn_elf`](arch.common.task.c.md#proc_spawn_elf), [`proc_sec_exec`](kernel.proc_sec.c.md#proc_sec_exec)

---

<a id="pledge_check"></a>

### `pledge_check`

`function` | [headers/pledge.h:31](../../headers/pledge.h#L31)

```c
int pledge_check(long n, long a1, long a2, long a3, long *ret);
```

Judge system call n of the current program before it runs.

Returns 0 to let it run, 1 with the answer in *ret when it was refused and the program promised "error"; otherwise a refusal ends the program.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `long` |  |  |
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `ret` | `long *` |  |  |

**Returns:** `int`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="pledge_active"></a>

### `pledge_active`

`function` | [headers/pledge.h:34](../../headers/pledge.h#L34)

```c
int pledge_active(void);
```

1 when the current program is under pledge or unveil.

Kernel objects are refused to it: they call the kernel directly, where no promise holds.

**Returns:** `int`

---

<a id="unveil_check"></a>

### `unveil_check`

`function` | [headers/pledge.h:37](../../headers/pledge.h#L37)

```c
long unveil_check(const char *resolved, unsigned want);
```

0 when the current program may use a resolved path for all of want, else -ENOENT (not unveiled) or -EACCES (unveiled for less).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resolved` | `char *` |  |  |
| `want` | `unsigned` |  |  |

**Returns:** `long`

*Called by:* [`sys_minios_dir_list`](kernel.syscalls_desktop.c.md#sys_minios_dir_list), [`sys_linux_execve`](kernel.syscalls_proc.c.md#sys_linux_execve)

---

<a id="sys_pledge"></a>

### `sys_pledge`

`function` | [headers/pledge.h:40](../../headers/pledge.h#L40)

```c
long sys_pledge(long promises, long execpromises);
```

The two system calls; arguments are program pointers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `promises` | `long` |  |  |
| `execpromises` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_unveil"></a>

### `sys_unveil`

`function` | [headers/pledge.h:41](../../headers/pledge.h#L41)

```c
long sys_unveil(long path, long permissions);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `long` |  |  |
| `permissions` | `long` |  |  |

**Returns:** `long`

---

## Macros

<a id="unveil_r"></a>

### `UNVEIL_R`

`macro` | [headers/pledge.h:13](../../headers/pledge.h#L13)

```c
#define UNVEIL_R
```

What a path is wanted for, and what unveil granted.

---

<a id="unveil_w"></a>

### `UNVEIL_W`

`macro` | [headers/pledge.h:14](../../headers/pledge.h#L14)

```c
#define UNVEIL_W
```

---

<a id="unveil_x"></a>

### `UNVEIL_X`

`macro` | [headers/pledge.h:15](../../headers/pledge.h#L15)

```c
#define UNVEIL_X
```

---

<a id="unveil_c"></a>

### `UNVEIL_C`

`macro` | [headers/pledge.h:16](../../headers/pledge.h#L16)

```c
#define UNVEIL_C
```

---

<a id="pledge_string_max"></a>

### `PLEDGE_STRING_MAX`

`macro` | [headers/pledge.h:19](../../headers/pledge.h#L19)

```c
#define PLEDGE_STRING_MAX
```

Longest promise string accepted, with its NUL.

---

<a id="unveil_max"></a>

### `UNVEIL_MAX`

`macro` | [headers/pledge.h:21](../../headers/pledge.h#L21)

```c
#define UNVEIL_MAX
```

Paths one process may unveil.

---

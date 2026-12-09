# `progs/src/sh.c`

> Source: [progs/src/sh.c:1](../../progs/src/sh.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`sh_note`](#sh_note)
- **Functions:** [`in`](#in), [`sh_entry`](#sh_entry)
- **Macros:** [`SH_SYS_ioctl`](#sh_sys_ioctl), [`SH_SYS_read`](#sh_sys_read), [`SH_SYS_write`](#sh_sys_write), [`SH_SYS_fork`](#sh_sys_fork), [`SH_SYS_execve`](#sh_sys_execve), [`SH_SYS_nanosleep`](#sh_sys_nanosleep), [`SH_SYS_exit`](#sh_sys_exit), [`SH_SYS_wait4`](#sh_sys_wait4), [`SH_MAX_ARGS`](#sh_max_args)

## Structs

<a id="sh_note"></a>

### `sh_note`

`struct` | [progs/src/sh.c:14](../../progs/src/sh.c#L14)

```c
struct sh_note
```

---

## Functions

<a id="in"></a>

### `in`

`function` | [progs/src/sh.c:6](../../progs/src/sh.c#L6)

```c
* Unix shell to land in (docs/spec/users.md);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `docs/spec/users.` |  |  |

**Returns:** `* Unix shell to land`

---

<a id="sh_entry"></a>

### `sh_entry`

`function` | [progs/src/sh.c:114](../../progs/src/sh.c#L114)

```c
void sh_entry(long argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `long` |  |  |
| `argv` | `char **` |  |  |

---

## Macros

<a id="sh_sys_ioctl"></a>

### `SH_SYS_ioctl`

`macro` | [progs/src/sh.c:40](../../progs/src/sh.c#L40)

```c
#define SH_SYS_ioctl
```

---

<a id="sh_sys_read"></a>

### `SH_SYS_read`

`macro` | [progs/src/sh.c:41](../../progs/src/sh.c#L41)

```c
#define SH_SYS_read
```

---

<a id="sh_sys_write"></a>

### `SH_SYS_write`

`macro` | [progs/src/sh.c:42](../../progs/src/sh.c#L42)

```c
#define SH_SYS_write
```

---

<a id="sh_sys_fork"></a>

### `SH_SYS_fork`

`macro` | [progs/src/sh.c:43](../../progs/src/sh.c#L43)

```c
#define SH_SYS_fork
```

---

<a id="sh_sys_execve"></a>

### `SH_SYS_execve`

`macro` | [progs/src/sh.c:44](../../progs/src/sh.c#L44)

```c
#define SH_SYS_execve
```

---

<a id="sh_sys_nanosleep"></a>

### `SH_SYS_nanosleep`

`macro` | [progs/src/sh.c:45](../../progs/src/sh.c#L45)

```c
#define SH_SYS_nanosleep
```

---

<a id="sh_sys_exit"></a>

### `SH_SYS_exit`

`macro` | [progs/src/sh.c:46](../../progs/src/sh.c#L46)

```c
#define SH_SYS_exit
```

---

<a id="sh_sys_wait4"></a>

### `SH_SYS_wait4`

`macro` | [progs/src/sh.c:47](../../progs/src/sh.c#L47)

```c
#define SH_SYS_wait4
```

---

<a id="sh_max_args"></a>

### `SH_MAX_ARGS`

`macro` | [progs/src/sh.c:49](../../progs/src/sh.c#L49)

```c
#define SH_MAX_ARGS
```

---

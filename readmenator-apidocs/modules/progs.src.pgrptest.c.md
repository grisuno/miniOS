# `progs/src/pgrptest.c`

> Source: [progs/src/pgrptest.c:1](../../progs/src/pgrptest.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`kill`](#kill), [`_start`](#_start)
- **Macros:** [`SYS_write`](#sys_write), [`SYS_getpid`](#sys_getpid), [`SYS_fork`](#sys_fork), [`SYS_exit`](#sys_exit), [`SYS_wait4`](#sys_wait4), [`SYS_kill`](#sys_kill), [`SYS_setpgid`](#sys_setpgid), [`SYS_getpgrp`](#sys_getpgrp), [`SYS_setsid`](#sys_setsid), [`SYS_getpgid`](#sys_getpgid), [`SYS_getsid`](#sys_getsid)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_pgrptest_c___start(["_start"])
    n_progs_src_pgrptest_c__kill(["kill"])
    n_progs_src_pgrptest_c___start --> n_progs_src_pgrptest_c__kill
```

## Functions

<a id="kill"></a>

### `kill`

`function` | [progs/src/pgrptest.c:9](../../progs/src/pgrptest.c#L9)

```c
* its own group with kill(-pgrp, 0), a dead group with -ESRCH and rejects * a negative pgid with...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pgrp` |  |  |  |
| `0` |  |  |  |

**Returns:** `* its own group with`

*Called by:* [`_start`](#_start)

---

<a id="_start"></a>

### `_start`

`function` | [progs/src/pgrptest.c:54](../../progs/src/pgrptest.c#L54)

```c
void _start(void)
```

*Calls:* [`kill`](#kill)

---

## Macros

<a id="sys_write"></a>

### `SYS_write`

`macro` | [progs/src/pgrptest.c:27](../../progs/src/pgrptest.c#L27)

```c
#define SYS_write
```

---

<a id="sys_getpid"></a>

### `SYS_getpid`

`macro` | [progs/src/pgrptest.c:28](../../progs/src/pgrptest.c#L28)

```c
#define SYS_getpid
```

---

<a id="sys_fork"></a>

### `SYS_fork`

`macro` | [progs/src/pgrptest.c:29](../../progs/src/pgrptest.c#L29)

```c
#define SYS_fork
```

---

<a id="sys_exit"></a>

### `SYS_exit`

`macro` | [progs/src/pgrptest.c:30](../../progs/src/pgrptest.c#L30)

```c
#define SYS_exit
```

---

<a id="sys_wait4"></a>

### `SYS_wait4`

`macro` | [progs/src/pgrptest.c:31](../../progs/src/pgrptest.c#L31)

```c
#define SYS_wait4
```

---

<a id="sys_kill"></a>

### `SYS_kill`

`macro` | [progs/src/pgrptest.c:32](../../progs/src/pgrptest.c#L32)

```c
#define SYS_kill
```

---

<a id="sys_setpgid"></a>

### `SYS_setpgid`

`macro` | [progs/src/pgrptest.c:33](../../progs/src/pgrptest.c#L33)

```c
#define SYS_setpgid
```

---

<a id="sys_getpgrp"></a>

### `SYS_getpgrp`

`macro` | [progs/src/pgrptest.c:34](../../progs/src/pgrptest.c#L34)

```c
#define SYS_getpgrp
```

---

<a id="sys_setsid"></a>

### `SYS_setsid`

`macro` | [progs/src/pgrptest.c:35](../../progs/src/pgrptest.c#L35)

```c
#define SYS_setsid
```

---

<a id="sys_getpgid"></a>

### `SYS_getpgid`

`macro` | [progs/src/pgrptest.c:36](../../progs/src/pgrptest.c#L36)

```c
#define SYS_getpgid
```

---

<a id="sys_getsid"></a>

### `SYS_getsid`

`macro` | [progs/src/pgrptest.c:37](../../progs/src/pgrptest.c#L37)

```c
#define SYS_getsid
```

---

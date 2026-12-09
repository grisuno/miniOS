# `progs/src/idtest.c`

> Source: [progs/src/idtest.c:1](../../progs/src/idtest.c#L1) | language `c` | coverage 5.6% | [API index](../index.md)

## Contents

- **Functions:** [`id_entry`](#id_entry), [`__attribute__`](#__attribute__)
- **Macros:** [`ID_SYS_write`](#id_sys_write), [`ID_SYS_getpid`](#id_sys_getpid), [`ID_SYS_fork`](#id_sys_fork), [`ID_SYS_execve`](#id_sys_execve), [`ID_SYS_exit`](#id_sys_exit), [`ID_SYS_wait4`](#id_sys_wait4), [`ID_SYS_chmod`](#id_sys_chmod), [`ID_SYS_chown`](#id_sys_chown), [`ID_SYS_getuid`](#id_sys_getuid), [`ID_SYS_getgid`](#id_sys_getgid), [`ID_SYS_setuid`](#id_sys_setuid), [`ID_SYS_geteuid`](#id_sys_geteuid), [`ID_SYS_getegid`](#id_sys_getegid), [`ID_SYS_setresuid`](#id_sys_setresuid), [`ID_TEST_ID`](#id_test_id)

## Functions

<a id="id_entry"></a>

### `id_entry`

`function` | [progs/src/idtest.c:134](../../progs/src/idtest.c#L134)

```c
void id_entry(long argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `long` |  |  |
| `argv` | `char **` |  |  |

---

<a id="__attribute__"></a>

### `__attribute__`

`function` | [progs/src/idtest.c:141](../../progs/src/idtest.c#L141)

```c
__attribute__((naked)) void _start(void)
```

Exported IDTR for APs to load during SMP bring-up.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `naked` |  |  |  |

> **Inherited:** Documentation from [`__attribute__`](#__attribute__) (headers/sched.h:415).

---

## Macros

<a id="id_sys_write"></a>

### `ID_SYS_write`

`macro` | [progs/src/idtest.c:24](../../progs/src/idtest.c#L24)

```c
#define ID_SYS_write
```

---

<a id="id_sys_getpid"></a>

### `ID_SYS_getpid`

`macro` | [progs/src/idtest.c:25](../../progs/src/idtest.c#L25)

```c
#define ID_SYS_getpid
```

---

<a id="id_sys_fork"></a>

### `ID_SYS_fork`

`macro` | [progs/src/idtest.c:26](../../progs/src/idtest.c#L26)

```c
#define ID_SYS_fork
```

---

<a id="id_sys_execve"></a>

### `ID_SYS_execve`

`macro` | [progs/src/idtest.c:27](../../progs/src/idtest.c#L27)

```c
#define ID_SYS_execve
```

---

<a id="id_sys_exit"></a>

### `ID_SYS_exit`

`macro` | [progs/src/idtest.c:28](../../progs/src/idtest.c#L28)

```c
#define ID_SYS_exit
```

---

<a id="id_sys_wait4"></a>

### `ID_SYS_wait4`

`macro` | [progs/src/idtest.c:29](../../progs/src/idtest.c#L29)

```c
#define ID_SYS_wait4
```

---

<a id="id_sys_chmod"></a>

### `ID_SYS_chmod`

`macro` | [progs/src/idtest.c:30](../../progs/src/idtest.c#L30)

```c
#define ID_SYS_chmod
```

---

<a id="id_sys_chown"></a>

### `ID_SYS_chown`

`macro` | [progs/src/idtest.c:31](../../progs/src/idtest.c#L31)

```c
#define ID_SYS_chown
```

---

<a id="id_sys_getuid"></a>

### `ID_SYS_getuid`

`macro` | [progs/src/idtest.c:32](../../progs/src/idtest.c#L32)

```c
#define ID_SYS_getuid
```

---

<a id="id_sys_getgid"></a>

### `ID_SYS_getgid`

`macro` | [progs/src/idtest.c:33](../../progs/src/idtest.c#L33)

```c
#define ID_SYS_getgid
```

---

<a id="id_sys_setuid"></a>

### `ID_SYS_setuid`

`macro` | [progs/src/idtest.c:34](../../progs/src/idtest.c#L34)

```c
#define ID_SYS_setuid
```

---

<a id="id_sys_geteuid"></a>

### `ID_SYS_geteuid`

`macro` | [progs/src/idtest.c:35](../../progs/src/idtest.c#L35)

```c
#define ID_SYS_geteuid
```

---

<a id="id_sys_getegid"></a>

### `ID_SYS_getegid`

`macro` | [progs/src/idtest.c:36](../../progs/src/idtest.c#L36)

```c
#define ID_SYS_getegid
```

---

<a id="id_sys_setresuid"></a>

### `ID_SYS_setresuid`

`macro` | [progs/src/idtest.c:37](../../progs/src/idtest.c#L37)

```c
#define ID_SYS_setresuid
```

---

<a id="id_test_id"></a>

### `ID_TEST_ID`

`macro` | [progs/src/idtest.c:39](../../progs/src/idtest.c#L39)

```c
#define ID_TEST_ID
```

---

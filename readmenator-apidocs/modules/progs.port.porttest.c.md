# `progs/port/porttest.c`

> Source: [progs/port/porttest.c:1](../../progs/port/porttest.c#L1) | language `c` | coverage 5.3% | [API index](../index.md)

Docstring: porttest -- checks the program environment of a device-tree port from inside

## Contents

- **Functions:** [`__attribute__`](#__attribute__)
- **Macros:** [`SYS_getcwd`](#sys_getcwd), [`SYS_mkdirat`](#sys_mkdirat), [`SYS_unlinkat`](#sys_unlinkat), [`SYS_openat`](#sys_openat), [`SYS_close`](#sys_close), [`SYS_lseek`](#sys_lseek), [`SYS_read`](#sys_read), [`SYS_write`](#sys_write), [`SYS_exit`](#sys_exit), [`SYS_clock_gettime`](#sys_clock_gettime), [`SYS_uname`](#sys_uname), [`SYS_brk`](#sys_brk), [`SYS_munmap`](#sys_munmap), [`SYS_mmap`](#sys_mmap), [`SYS_mprotect`](#sys_mprotect), [`SYS_getrandom`](#sys_getrandom), [`SYS_nanosleep`](#sys_nanosleep), [`SYS_getpid`](#sys_getpid), [`SYS_nosuch`](#sys_nosuch), [`KEEP_ROUNDS`](#keep_rounds), [`KEEP_WORDS`](#keep_words), [`CHILD_OUTPUT`](#child_output), [`CALL_SPAWN`](#call_spawn), [`AT_FDCWD`](#at_fdcwd), [`EFAULT`](#efault), [`EACCES`](#eacces), [`ENOSYS`](#enosys), [`KERNEL_ADDRESS`](#kernel_address), [`KERNEL_ADDRESS`](#kernel_address), [`PAGE`](#page), [`BIG`](#big), [`TEST_FILE`](#test_file), [`TEST_FILE_DIGITS`](#test_file_digits), [`ILLEGAL_INSTRUCTION`](#illegal_instruction), [`ILLEGAL_INSTRUCTION`](#illegal_instruction), [`call3`](#call3)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_port_porttest_c____attribute__(["__attribute__"])
    n_progs_port_porttest_c__call3(["call3"])
    n_progs_port_porttest_c____attribute__ --> n_progs_port_porttest_c__call3
```

## Functions

<a id="__attribute__"></a>

### `__attribute__`

`function` | [progs/port/porttest.c:239](../../progs/port/porttest.c#L239)

```c
__attribute__((used)) static void start(long *sp)
```

Exported IDTR for APs to load during SMP bring-up.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `used` |  |  |  |

> **Inherited:** Documentation from [`__attribute__`](#__attribute__) (headers/sched.h:445).

*Calls:* [`call3`](#call3)

---

## Macros

<a id="sys_getcwd"></a>

### `SYS_getcwd`

`macro` | [progs/port/porttest.c:15](../../progs/port/porttest.c#L15)

```c
#define SYS_getcwd
```

---

<a id="sys_mkdirat"></a>

### `SYS_mkdirat`

`macro` | [progs/port/porttest.c:16](../../progs/port/porttest.c#L16)

```c
#define SYS_mkdirat
```

---

<a id="sys_unlinkat"></a>

### `SYS_unlinkat`

`macro` | [progs/port/porttest.c:17](../../progs/port/porttest.c#L17)

```c
#define SYS_unlinkat
```

---

<a id="sys_openat"></a>

### `SYS_openat`

`macro` | [progs/port/porttest.c:18](../../progs/port/porttest.c#L18)

```c
#define SYS_openat
```

---

<a id="sys_close"></a>

### `SYS_close`

`macro` | [progs/port/porttest.c:19](../../progs/port/porttest.c#L19)

```c
#define SYS_close
```

---

<a id="sys_lseek"></a>

### `SYS_lseek`

`macro` | [progs/port/porttest.c:20](../../progs/port/porttest.c#L20)

```c
#define SYS_lseek
```

---

<a id="sys_read"></a>

### `SYS_read`

`macro` | [progs/port/porttest.c:21](../../progs/port/porttest.c#L21)

```c
#define SYS_read
```

---

<a id="sys_write"></a>

### `SYS_write`

`macro` | [progs/port/porttest.c:22](../../progs/port/porttest.c#L22)

```c
#define SYS_write
```

---

<a id="sys_exit"></a>

### `SYS_exit`

`macro` | [progs/port/porttest.c:23](../../progs/port/porttest.c#L23)

```c
#define SYS_exit
```

---

<a id="sys_clock_gettime"></a>

### `SYS_clock_gettime`

`macro` | [progs/port/porttest.c:24](../../progs/port/porttest.c#L24)

```c
#define SYS_clock_gettime
```

---

<a id="sys_uname"></a>

### `SYS_uname`

`macro` | [progs/port/porttest.c:25](../../progs/port/porttest.c#L25)

```c
#define SYS_uname
```

---

<a id="sys_brk"></a>

### `SYS_brk`

`macro` | [progs/port/porttest.c:26](../../progs/port/porttest.c#L26)

```c
#define SYS_brk
```

---

<a id="sys_munmap"></a>

### `SYS_munmap`

`macro` | [progs/port/porttest.c:27](../../progs/port/porttest.c#L27)

```c
#define SYS_munmap
```

---

<a id="sys_mmap"></a>

### `SYS_mmap`

`macro` | [progs/port/porttest.c:28](../../progs/port/porttest.c#L28)

```c
#define SYS_mmap
```

---

<a id="sys_mprotect"></a>

### `SYS_mprotect`

`macro` | [progs/port/porttest.c:29](../../progs/port/porttest.c#L29)

```c
#define SYS_mprotect
```

---

<a id="sys_getrandom"></a>

### `SYS_getrandom`

`macro` | [progs/port/porttest.c:30](../../progs/port/porttest.c#L30)

```c
#define SYS_getrandom
```

---

<a id="sys_nanosleep"></a>

### `SYS_nanosleep`

`macro` | [progs/port/porttest.c:31](../../progs/port/porttest.c#L31)

```c
#define SYS_nanosleep
```

---

<a id="sys_getpid"></a>

### `SYS_getpid`

`macro` | [progs/port/porttest.c:32](../../progs/port/porttest.c#L32)

```c
#define SYS_getpid
```

---

<a id="sys_nosuch"></a>

### `SYS_nosuch`

`macro` | [progs/port/porttest.c:33](../../progs/port/porttest.c#L33)

```c
#define SYS_nosuch
```

---

<a id="keep_rounds"></a>

### `KEEP_ROUNDS`

`macro` | [progs/port/porttest.c:34](../../progs/port/porttest.c#L34)

```c
#define KEEP_ROUNDS
```

---

<a id="keep_words"></a>

### `KEEP_WORDS`

`macro` | [progs/port/porttest.c:35](../../progs/port/porttest.c#L35)

```c
#define KEEP_WORDS
```

---

<a id="child_output"></a>

### `CHILD_OUTPUT`

`macro` | [progs/port/porttest.c:36](../../progs/port/porttest.c#L36)

```c
#define CHILD_OUTPUT
```

---

<a id="call_spawn"></a>

### `CALL_SPAWN`

`macro` | [progs/port/porttest.c:37](../../progs/port/porttest.c#L37)

```c
#define CALL_SPAWN
```

---

<a id="at_fdcwd"></a>

### `AT_FDCWD`

`macro` | [progs/port/porttest.c:38](../../progs/port/porttest.c#L38)

```c
#define AT_FDCWD
```

---

<a id="efault"></a>

### `EFAULT`

`macro` | [progs/port/porttest.c:39](../../progs/port/porttest.c#L39)

```c
#define EFAULT
```

---

<a id="eacces"></a>

### `EACCES`

`macro` | [progs/port/porttest.c:40](../../progs/port/porttest.c#L40)

```c
#define EACCES
```

---

<a id="enosys"></a>

### `ENOSYS`

`macro` | [progs/port/porttest.c:41](../../progs/port/porttest.c#L41)

```c
#define ENOSYS
```

---

<a id="kernel_address"></a>

### `KERNEL_ADDRESS`

`macro` | [progs/port/porttest.c:43](../../progs/port/porttest.c#L43)

```c
#define KERNEL_ADDRESS
```

---

<a id="kernel_address"></a>

### `KERNEL_ADDRESS`

`macro` | [progs/port/porttest.c:45](../../progs/port/porttest.c#L45)

```c
#define KERNEL_ADDRESS
```

---

<a id="page"></a>

### `PAGE`

`macro` | [progs/port/porttest.c:47](../../progs/port/porttest.c#L47)

```c
#define PAGE
```

---

<a id="big"></a>

### `BIG`

`macro` | [progs/port/porttest.c:48](../../progs/port/porttest.c#L48)

```c
#define BIG
```

---

<a id="test_file"></a>

### `TEST_FILE`

`macro` | [progs/port/porttest.c:49](../../progs/port/porttest.c#L49)

```c
#define TEST_FILE
```

---

<a id="test_file_digits"></a>

### `TEST_FILE_DIGITS`

`macro` | [progs/port/porttest.c:50](../../progs/port/porttest.c#L50)

```c
#define TEST_FILE_DIGITS
```

---

<a id="illegal_instruction"></a>

### `ILLEGAL_INSTRUCTION`

`macro` | [progs/port/porttest.c:64](../../progs/port/porttest.c#L64)

```c
#define ILLEGAL_INSTRUCTION
```

---

<a id="illegal_instruction"></a>

### `ILLEGAL_INSTRUCTION`

`macro` | [progs/port/porttest.c:78](../../progs/port/porttest.c#L78)

```c
#define ILLEGAL_INSTRUCTION
```

---

<a id="call3"></a>

### `call3`

`macro` | [progs/port/porttest.c:81](../../progs/port/porttest.c#L81)

```c
#define call3(n, a, b, c)
```

*Called by:* [`__attribute__`](#__attribute__)

---

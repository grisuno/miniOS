# `progs/arm64/a64test.c`

> Source: [progs/arm64/a64test.c:1](../../progs/arm64/a64test.c#L1) | language `c` | coverage 5.7% | [API index](../index.md)

Docstring: a64test -- checks the arm64 program environment from inside

## Contents

- **Functions:** [`__attribute__`](#__attribute__)
- **Macros:** [`SYS_getcwd`](#sys_getcwd), [`SYS_mkdirat`](#sys_mkdirat), [`SYS_unlinkat`](#sys_unlinkat), [`SYS_openat`](#sys_openat), [`SYS_close`](#sys_close), [`SYS_lseek`](#sys_lseek), [`SYS_read`](#sys_read), [`SYS_write`](#sys_write), [`SYS_exit`](#sys_exit), [`SYS_clock_gettime`](#sys_clock_gettime), [`SYS_uname`](#sys_uname), [`SYS_brk`](#sys_brk), [`SYS_munmap`](#sys_munmap), [`SYS_mmap`](#sys_mmap), [`SYS_mprotect`](#sys_mprotect), [`SYS_getrandom`](#sys_getrandom), [`SYS_nanosleep`](#sys_nanosleep), [`SYS_getpid`](#sys_getpid), [`SYS_nosuch`](#sys_nosuch), [`KEEP_ROUNDS`](#keep_rounds), [`KEEP_WORDS`](#keep_words), [`CHILD_OUTPUT`](#child_output), [`CALL_SPAWN`](#call_spawn), [`AT_FDCWD`](#at_fdcwd), [`EFAULT`](#efault), [`EACCES`](#eacces), [`ENOSYS`](#enosys), [`KERNEL_ADDRESS`](#kernel_address), [`PAGE`](#page), [`BIG`](#big), [`TEST_FILE`](#test_file), [`TEST_FILE_DIGITS`](#test_file_digits), [`call3`](#call3)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_arm64_a64test_c____attribute__(["__attribute__"])
    n_progs_arm64_a64test_c__call3(["call3"])
    n_progs_arm64_a64test_c____attribute__ --> n_progs_arm64_a64test_c__call3
```

## Functions

<a id="__attribute__"></a>

### `__attribute__`

`function` | [progs/arm64/a64test.c:216](../../progs/arm64/a64test.c#L216)

```c
__attribute__((used)) static void start(long *sp)
```

Exported IDTR for APs to load during SMP bring-up.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `used` |  |  |  |

> **Inherited:** Documentation from [`__attribute__`](#__attribute__) (headers/sched.h:413).

*Calls:* [`call3`](#call3)

---

## Macros

<a id="sys_getcwd"></a>

### `SYS_getcwd`

`macro` | [progs/arm64/a64test.c:14](../../progs/arm64/a64test.c#L14)

```c
#define SYS_getcwd
```

---

<a id="sys_mkdirat"></a>

### `SYS_mkdirat`

`macro` | [progs/arm64/a64test.c:15](../../progs/arm64/a64test.c#L15)

```c
#define SYS_mkdirat
```

---

<a id="sys_unlinkat"></a>

### `SYS_unlinkat`

`macro` | [progs/arm64/a64test.c:16](../../progs/arm64/a64test.c#L16)

```c
#define SYS_unlinkat
```

---

<a id="sys_openat"></a>

### `SYS_openat`

`macro` | [progs/arm64/a64test.c:17](../../progs/arm64/a64test.c#L17)

```c
#define SYS_openat
```

---

<a id="sys_close"></a>

### `SYS_close`

`macro` | [progs/arm64/a64test.c:18](../../progs/arm64/a64test.c#L18)

```c
#define SYS_close
```

---

<a id="sys_lseek"></a>

### `SYS_lseek`

`macro` | [progs/arm64/a64test.c:19](../../progs/arm64/a64test.c#L19)

```c
#define SYS_lseek
```

---

<a id="sys_read"></a>

### `SYS_read`

`macro` | [progs/arm64/a64test.c:20](../../progs/arm64/a64test.c#L20)

```c
#define SYS_read
```

---

<a id="sys_write"></a>

### `SYS_write`

`macro` | [progs/arm64/a64test.c:21](../../progs/arm64/a64test.c#L21)

```c
#define SYS_write
```

---

<a id="sys_exit"></a>

### `SYS_exit`

`macro` | [progs/arm64/a64test.c:22](../../progs/arm64/a64test.c#L22)

```c
#define SYS_exit
```

---

<a id="sys_clock_gettime"></a>

### `SYS_clock_gettime`

`macro` | [progs/arm64/a64test.c:23](../../progs/arm64/a64test.c#L23)

```c
#define SYS_clock_gettime
```

---

<a id="sys_uname"></a>

### `SYS_uname`

`macro` | [progs/arm64/a64test.c:24](../../progs/arm64/a64test.c#L24)

```c
#define SYS_uname
```

---

<a id="sys_brk"></a>

### `SYS_brk`

`macro` | [progs/arm64/a64test.c:25](../../progs/arm64/a64test.c#L25)

```c
#define SYS_brk
```

---

<a id="sys_munmap"></a>

### `SYS_munmap`

`macro` | [progs/arm64/a64test.c:26](../../progs/arm64/a64test.c#L26)

```c
#define SYS_munmap
```

---

<a id="sys_mmap"></a>

### `SYS_mmap`

`macro` | [progs/arm64/a64test.c:27](../../progs/arm64/a64test.c#L27)

```c
#define SYS_mmap
```

---

<a id="sys_mprotect"></a>

### `SYS_mprotect`

`macro` | [progs/arm64/a64test.c:28](../../progs/arm64/a64test.c#L28)

```c
#define SYS_mprotect
```

---

<a id="sys_getrandom"></a>

### `SYS_getrandom`

`macro` | [progs/arm64/a64test.c:29](../../progs/arm64/a64test.c#L29)

```c
#define SYS_getrandom
```

---

<a id="sys_nanosleep"></a>

### `SYS_nanosleep`

`macro` | [progs/arm64/a64test.c:30](../../progs/arm64/a64test.c#L30)

```c
#define SYS_nanosleep
```

---

<a id="sys_getpid"></a>

### `SYS_getpid`

`macro` | [progs/arm64/a64test.c:31](../../progs/arm64/a64test.c#L31)

```c
#define SYS_getpid
```

---

<a id="sys_nosuch"></a>

### `SYS_nosuch`

`macro` | [progs/arm64/a64test.c:32](../../progs/arm64/a64test.c#L32)

```c
#define SYS_nosuch
```

---

<a id="keep_rounds"></a>

### `KEEP_ROUNDS`

`macro` | [progs/arm64/a64test.c:33](../../progs/arm64/a64test.c#L33)

```c
#define KEEP_ROUNDS
```

---

<a id="keep_words"></a>

### `KEEP_WORDS`

`macro` | [progs/arm64/a64test.c:34](../../progs/arm64/a64test.c#L34)

```c
#define KEEP_WORDS
```

---

<a id="child_output"></a>

### `CHILD_OUTPUT`

`macro` | [progs/arm64/a64test.c:35](../../progs/arm64/a64test.c#L35)

```c
#define CHILD_OUTPUT
```

---

<a id="call_spawn"></a>

### `CALL_SPAWN`

`macro` | [progs/arm64/a64test.c:36](../../progs/arm64/a64test.c#L36)

```c
#define CALL_SPAWN
```

---

<a id="at_fdcwd"></a>

### `AT_FDCWD`

`macro` | [progs/arm64/a64test.c:37](../../progs/arm64/a64test.c#L37)

```c
#define AT_FDCWD
```

---

<a id="efault"></a>

### `EFAULT`

`macro` | [progs/arm64/a64test.c:38](../../progs/arm64/a64test.c#L38)

```c
#define EFAULT
```

---

<a id="eacces"></a>

### `EACCES`

`macro` | [progs/arm64/a64test.c:39](../../progs/arm64/a64test.c#L39)

```c
#define EACCES
```

---

<a id="enosys"></a>

### `ENOSYS`

`macro` | [progs/arm64/a64test.c:40](../../progs/arm64/a64test.c#L40)

```c
#define ENOSYS
```

---

<a id="kernel_address"></a>

### `KERNEL_ADDRESS`

`macro` | [progs/arm64/a64test.c:41](../../progs/arm64/a64test.c#L41)

```c
#define KERNEL_ADDRESS
```

---

<a id="page"></a>

### `PAGE`

`macro` | [progs/arm64/a64test.c:42](../../progs/arm64/a64test.c#L42)

```c
#define PAGE
```

---

<a id="big"></a>

### `BIG`

`macro` | [progs/arm64/a64test.c:43](../../progs/arm64/a64test.c#L43)

```c
#define BIG
```

---

<a id="test_file"></a>

### `TEST_FILE`

`macro` | [progs/arm64/a64test.c:44](../../progs/arm64/a64test.c#L44)

```c
#define TEST_FILE
```

---

<a id="test_file_digits"></a>

### `TEST_FILE_DIGITS`

`macro` | [progs/arm64/a64test.c:45](../../progs/arm64/a64test.c#L45)

```c
#define TEST_FILE_DIGITS
```

---

<a id="call3"></a>

### `call3`

`macro` | [progs/arm64/a64test.c:58](../../progs/arm64/a64test.c#L58)

```c
#define call3(n, a, b, c)
```

*Called by:* [`__attribute__`](#__attribute__)

---

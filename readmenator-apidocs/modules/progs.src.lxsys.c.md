# `progs/src/lxsys.c`

> Source: [progs/src/lxsys.c:1](../../progs/src/lxsys.c#L1) | language `c` | coverage 7.1% | [API index](../index.md)

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`LXSYS_DIR`](#lxsys_dir), [`LXSYS_FILE_A`](#lxsys_file_a), [`LXSYS_FILE_B`](#lxsys_file_b), [`LXSYS_ALT_SZ`](#lxsys_alt_sz), [`LXSYS_MSG`](#lxsys_msg), [`LXSYS_MSG_LEN`](#lxsys_msg_len), [`SYS_pidfd_open`](#sys_pidfd_open), [`SYS_pidfd_send_signal`](#sys_pidfd_send_signal), [`SYS_faccessat2`](#sys_faccessat2), [`SYS_copy_file_range`](#sys_copy_file_range), [`P_PIDFD`](#p_pidfd)

## Functions

<a id="main"></a>

### `main`

`function` | [progs/src/lxsys.c:470](../../progs/src/lxsys.c#L470)

```c
int main(void)
```

**Returns:** `int`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [progs/src/lxsys.c:10](../../progs/src/lxsys.c#L10)

```c
#define _GNU_SOURCE
```

lxsys.c - Linux syscall completion probe (docs/spec/kernel.md).

Exercises the syscalls added to close the measured gap: positional file
I/O, truncate, stat/statx/statfs/fstatfs, metadata updates, copy and
advice, recvmsg/accept4, sigaltstack, ppoll/epoll, getrusage/sysinfo,
waitid, pidfd, chdir and restart_syscall. Each check prints
"lxsys: <name> ok" or FAIL; the run ends with "lxsys: all ok" or the
failure count.

---

<a id="lxsys_dir"></a>

### `LXSYS_DIR`

`macro` | [progs/src/lxsys.c:32](../../progs/src/lxsys.c#L32)

```c
#define LXSYS_DIR
```

---

<a id="lxsys_file_a"></a>

### `LXSYS_FILE_A`

`macro` | [progs/src/lxsys.c:33](../../progs/src/lxsys.c#L33)

```c
#define LXSYS_FILE_A
```

---

<a id="lxsys_file_b"></a>

### `LXSYS_FILE_B`

`macro` | [progs/src/lxsys.c:34](../../progs/src/lxsys.c#L34)

```c
#define LXSYS_FILE_B
```

---

<a id="lxsys_alt_sz"></a>

### `LXSYS_ALT_SZ`

`macro` | [progs/src/lxsys.c:35](../../progs/src/lxsys.c#L35)

```c
#define LXSYS_ALT_SZ
```

---

<a id="lxsys_msg"></a>

### `LXSYS_MSG`

`macro` | [progs/src/lxsys.c:36](../../progs/src/lxsys.c#L36)

```c
#define LXSYS_MSG
```

---

<a id="lxsys_msg_len"></a>

### `LXSYS_MSG_LEN`

`macro` | [progs/src/lxsys.c:37](../../progs/src/lxsys.c#L37)

```c
#define LXSYS_MSG_LEN
```

---

<a id="sys_pidfd_open"></a>

### `SYS_pidfd_open`

`macro` | [progs/src/lxsys.c:40](../../progs/src/lxsys.c#L40)

```c
#define SYS_pidfd_open
```

---

<a id="sys_pidfd_send_signal"></a>

### `SYS_pidfd_send_signal`

`macro` | [progs/src/lxsys.c:43](../../progs/src/lxsys.c#L43)

```c
#define SYS_pidfd_send_signal
```

---

<a id="sys_faccessat2"></a>

### `SYS_faccessat2`

`macro` | [progs/src/lxsys.c:46](../../progs/src/lxsys.c#L46)

```c
#define SYS_faccessat2
```

---

<a id="sys_copy_file_range"></a>

### `SYS_copy_file_range`

`macro` | [progs/src/lxsys.c:49](../../progs/src/lxsys.c#L49)

```c
#define SYS_copy_file_range
```

---

<a id="p_pidfd"></a>

### `P_PIDFD`

`macro` | [progs/src/lxsys.c:52](../../progs/src/lxsys.c#L52)

```c
#define P_PIDFD
```

---

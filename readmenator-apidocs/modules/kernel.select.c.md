# `kernel/select.c`

> Source: [kernel/select.c:1](../../kernel/select.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.

## Contents

- **Macros:** [`SELECT_EINVAL`](#select_einval), [`SELECT_ENOMEM`](#select_enomem), [`SELECT_EBADF`](#select_ebadf), [`SELECT_NFDS_MAX`](#select_nfds_max), [`SELECT_TIMEVAL_BYTES`](#select_timeval_bytes), [`SELECT_TIMESPEC_BYTES`](#select_timespec_bytes), [`SELECT_TIMEOUT_MS_MAX`](#select_timeout_ms_max)

## Macros

<a id="select_einval"></a>

### `SELECT_EINVAL`

`macro` | [kernel/select.c:12](../../kernel/select.c#L12)

```c
#define SELECT_EINVAL
```

---

<a id="select_enomem"></a>

### `SELECT_ENOMEM`

`macro` | [kernel/select.c:13](../../kernel/select.c#L13)

```c
#define SELECT_ENOMEM
```

---

<a id="select_ebadf"></a>

### `SELECT_EBADF`

`macro` | [kernel/select.c:14](../../kernel/select.c#L14)

```c
#define SELECT_EBADF
```

---

<a id="select_nfds_max"></a>

### `SELECT_NFDS_MAX`

`macro` | [kernel/select.c:24](../../kernel/select.c#L24)

```c
#define SELECT_NFDS_MAX
```

---

<a id="select_timeval_bytes"></a>

### `SELECT_TIMEVAL_BYTES`

`macro` | [kernel/select.c:25](../../kernel/select.c#L25)

```c
#define SELECT_TIMEVAL_BYTES
```

---

<a id="select_timespec_bytes"></a>

### `SELECT_TIMESPEC_BYTES`

`macro` | [kernel/select.c:26](../../kernel/select.c#L26)

```c
#define SELECT_TIMESPEC_BYTES
```

---

<a id="select_timeout_ms_max"></a>

### `SELECT_TIMEOUT_MS_MAX`

`macro` | [kernel/select.c:29](../../kernel/select.c#L29)

```c
#define SELECT_TIMEOUT_MS_MAX
```

One day in milliseconds: Linux caps a select timeout to ~24 days; the exact ceiling does not matter, only that the unsigned math cannot wrap.

---

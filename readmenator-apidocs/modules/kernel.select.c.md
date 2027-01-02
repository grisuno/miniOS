# `kernel/select.c`

> Source: [kernel/select.c:1](../../kernel/select.c#L1) | language `c` | coverage 18.6% | [API index](../index.md)

Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.

## Contents

- **Structs:** [`epoll_item`](#epoll_item), [`epoll_state`](#epoll_state), [`linux_epoll_event`](#linux_epoll_event)
- **Functions:** [`sys_linux_epoll_create1`](#sys_linux_epoll_create1), [`epoll_release`](#epoll_release), [`epoll_poll_revents`](#epoll_poll_revents), [`sys_linux_epoll_ctl`](#sys_linux_epoll_ctl), [`sys_linux_epoll_wait`](#sys_linux_epoll_wait), [`sys_linux_epoll_pwait`](#sys_linux_epoll_pwait), [`sys_linux_ppoll`](#sys_linux_ppoll)
- **Macros:** [`SELECT_EINVAL`](#select_einval), [`SELECT_ENOMEM`](#select_enomem), [`SELECT_EBADF`](#select_ebadf), [`SELECT_NFDS_MAX`](#select_nfds_max), [`SELECT_TIMEVAL_BYTES`](#select_timeval_bytes), [`SELECT_TIMESPEC_BYTES`](#select_timespec_bytes), [`SELECT_TIMEOUT_MS_MAX`](#select_timeout_ms_max), [`EPOLL_MAX_ITEMS`](#epoll_max_items), [`EPOLL_MAX_EVENTS`](#epoll_max_events), [`EPOLL_EVENT_BYTES`](#epoll_event_bytes), [`EPOLL_CTL_ADD`](#epoll_ctl_add), [`EPOLL_CTL_DEL`](#epoll_ctl_del), [`EPOLL_CTL_MOD`](#epoll_ctl_mod), [`EPOLL_CLOEXEC`](#epoll_cloexec), [`EPOLLIN`](#epollin), [`EPOLLPRI`](#epollpri), [`EPOLLOUT`](#epollout), [`EPOLLERR`](#epollerr), [`EPOLLHUP`](#epollhup), [`EPOLLNVAL`](#epollnval), [`EPOLLRDNORM`](#epollrdnorm), [`EPOLLRDBAND`](#epollrdband), [`EPOLLWRNORM`](#epollwrnorm), [`EPOLLWRBAND`](#epollwrband), [`EPOLLMSG`](#epollmsg), [`EPOLLRDHUP`](#epollrdhup), [`EPOLLWAKEUP`](#epollwakeup), [`EPOLLEXCLUSIVE`](#epollexclusive), [`EPOLLONESHOT`](#epolloneshot), [`EPOLLET`](#epollet), [`EPOLL_VALID_MASK`](#epoll_valid_mask), [`EPOLL_ERR_MASK`](#epoll_err_mask)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class epoll_item
    <<struct>> epoll_item
    class epoll_state
    <<struct>> epoll_state
    class linux_epoll_event
    <<struct>> linux_epoll_event
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_select_c__sys_linux_epoll_create1(["sys_linux_epoll_create1"])
    n_headers_spinlock_h__spin_init["spinlock.spin_init"]
    n_kernel_select_c__epoll_poll_revents(["epoll_poll_revents"])
    n_headers_net_h__net_fd_revents["net.net_fd_revents"]
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_kernel_select_c__sys_linux_epoll_ctl(["sys_linux_epoll_ctl"])
    n_headers_sanitize_h__SANITIZE_RANGE["sanitize.SANITIZE_RANGE"]
    n_kernel_select_c__sys_linux_epoll_wait(["sys_linux_epoll_wait"])
    n_kernel_select_c__sys_linux_epoll_pwait(["sys_linux_epoll_pwait"])
    n_headers_sched_h__signal_blocked_set["sched.signal_blocked_set"]
    n_kernel_select_c__sys_linux_ppoll(["sys_linux_ppoll"])
    n_headers_net_h__net_sys_poll["net.net_sys_poll"]
    n_kernel_select_c__sys_linux_epoll_create1 -.-> n_headers_spinlock_h__spin_init
    n_kernel_select_c__epoll_poll_revents -.-> n_headers_net_h__net_fd_revents
    n_kernel_select_c__epoll_poll_revents -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_select_c__epoll_poll_revents -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_select_c__sys_linux_epoll_ctl -.-> n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_select_c__sys_linux_epoll_wait -.-> n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_select_c__sys_linux_epoll_pwait -.-> n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_select_c__sys_linux_epoll_pwait -.-> n_headers_sched_h__signal_blocked_set
    n_kernel_select_c__sys_linux_ppoll -.-> n_headers_net_h__net_sys_poll
    n_kernel_select_c__sys_linux_ppoll -.-> n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_select_c__sys_linux_ppoll -.-> n_headers_sched_h__signal_blocked_set
```

## Structs

<a id="epoll_item"></a>

### `epoll_item`

`struct` | [kernel/select.c:152](../../kernel/select.c#L152)

```c
struct epoll_item
```

---

<a id="epoll_state"></a>

### `epoll_state`

`struct` | [kernel/select.c:164](../../kernel/select.c#L164)

```c
struct epoll_state
```

---

<a id="linux_epoll_event"></a>

### `linux_epoll_event`

`struct` | [kernel/select.c:170](../../kernel/select.c#L170)

```c
struct linux_epoll_event
```

---

## Functions

<a id="sys_linux_epoll_create1"></a>

### `sys_linux_epoll_create1`

`function` | [kernel/select.c:214](../../kernel/select.c#L214)

```c
long sys_linux_epoll_create1(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: Create one epoll instance descriptor, close-on-exec when EPOLL_CLOEXEC is set.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`spin_init`](headers.spinlock.h.md#spin_init)

---

<a id="epoll_release"></a>

### `epoll_release`

`function` | [kernel/select.c:241](../../kernel/select.c#L241)

```c
void epoll_release(struct epoll_state *st)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `struct epoll_state *` |  |  |

---

<a id="epoll_poll_revents"></a>

### `epoll_poll_revents`

`function` | [kernel/select.c:433](../../kernel/select.c#L433)

```c
int epoll_poll_revents(KFILE *f)
```

Docstring: Readiness of the epoll descriptor itself for poll/epoll: translated from each live item's epoll event mask, never hardcoded to POLLIN.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `int`

*Calls:* [`net_fd_revents`](headers.net.h.md#net_fd_revents), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="sys_linux_epoll_ctl"></a>

### `sys_linux_epoll_ctl`

`function` | [kernel/select.c:468](../../kernel/select.c#L468)

```c
long sys_linux_epoll_ctl(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: epoll_ctl(233): validate and copy one epoll_event then call the instance mutator.

DEL ignores the event pointer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range)

---

<a id="sys_linux_epoll_wait"></a>

### `sys_linux_epoll_wait`

`function` | [kernel/select.c:492](../../kernel/select.c#L492)

```c
long sys_linux_epoll_wait(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: epoll_wait(232): wait for ready events on an epoll fd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range)

---

<a id="sys_linux_epoll_pwait"></a>

### `sys_linux_epoll_pwait`

`function` | [kernel/select.c:504](../../kernel/select.c#L504)

```c
long sys_linux_epoll_pwait(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: epoll_pwait(281): epoll_wait with a temporary signal mask.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`signal_blocked_set`](headers.sched.h.md#signal_blocked_set)

---

<a id="sys_linux_ppoll"></a>

### `sys_linux_ppoll`

`function` | [kernel/select.c:530](../../kernel/select.c#L530)

```c
long sys_linux_ppoll(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: ppoll(271): poll(2) with a timespec timeout and optional temporary signal mask.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`net_sys_poll`](headers.net.h.md#net_sys_poll), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`signal_blocked_set`](headers.sched.h.md#signal_blocked_set)

---

## Macros

<a id="select_einval"></a>

### `SELECT_EINVAL`

`macro` | [kernel/select.c:14](../../kernel/select.c#L14)

```c
#define SELECT_EINVAL
```

---

<a id="select_enomem"></a>

### `SELECT_ENOMEM`

`macro` | [kernel/select.c:15](../../kernel/select.c#L15)

```c
#define SELECT_ENOMEM
```

---

<a id="select_ebadf"></a>

### `SELECT_EBADF`

`macro` | [kernel/select.c:16](../../kernel/select.c#L16)

```c
#define SELECT_EBADF
```

---

<a id="select_nfds_max"></a>

### `SELECT_NFDS_MAX`

`macro` | [kernel/select.c:26](../../kernel/select.c#L26)

```c
#define SELECT_NFDS_MAX
```

---

<a id="select_timeval_bytes"></a>

### `SELECT_TIMEVAL_BYTES`

`macro` | [kernel/select.c:27](../../kernel/select.c#L27)

```c
#define SELECT_TIMEVAL_BYTES
```

---

<a id="select_timespec_bytes"></a>

### `SELECT_TIMESPEC_BYTES`

`macro` | [kernel/select.c:28](../../kernel/select.c#L28)

```c
#define SELECT_TIMESPEC_BYTES
```

---

<a id="select_timeout_ms_max"></a>

### `SELECT_TIMEOUT_MS_MAX`

`macro` | [kernel/select.c:31](../../kernel/select.c#L31)

```c
#define SELECT_TIMEOUT_MS_MAX
```

One day in milliseconds: Linux caps a select timeout to ~24 days; the exact ceiling does not matter, only that the unsigned math cannot wrap.

---

<a id="epoll_max_items"></a>

### `EPOLL_MAX_ITEMS`

`macro` | [kernel/select.c:122](../../kernel/select.c#L122)

```c
#define EPOLL_MAX_ITEMS
```

---

<a id="epoll_max_events"></a>

### `EPOLL_MAX_EVENTS`

`macro` | [kernel/select.c:123](../../kernel/select.c#L123)

```c
#define EPOLL_MAX_EVENTS
```

---

<a id="epoll_event_bytes"></a>

### `EPOLL_EVENT_BYTES`

`macro` | [kernel/select.c:124](../../kernel/select.c#L124)

```c
#define EPOLL_EVENT_BYTES
```

---

<a id="epoll_ctl_add"></a>

### `EPOLL_CTL_ADD`

`macro` | [kernel/select.c:125](../../kernel/select.c#L125)

```c
#define EPOLL_CTL_ADD
```

---

<a id="epoll_ctl_del"></a>

### `EPOLL_CTL_DEL`

`macro` | [kernel/select.c:126](../../kernel/select.c#L126)

```c
#define EPOLL_CTL_DEL
```

---

<a id="epoll_ctl_mod"></a>

### `EPOLL_CTL_MOD`

`macro` | [kernel/select.c:127](../../kernel/select.c#L127)

```c
#define EPOLL_CTL_MOD
```

---

<a id="epoll_cloexec"></a>

### `EPOLL_CLOEXEC`

`macro` | [kernel/select.c:128](../../kernel/select.c#L128)

```c
#define EPOLL_CLOEXEC
```

---

<a id="epollin"></a>

### `EPOLLIN`

`macro` | [kernel/select.c:129](../../kernel/select.c#L129)

```c
#define EPOLLIN
```

---

<a id="epollpri"></a>

### `EPOLLPRI`

`macro` | [kernel/select.c:130](../../kernel/select.c#L130)

```c
#define EPOLLPRI
```

---

<a id="epollout"></a>

### `EPOLLOUT`

`macro` | [kernel/select.c:131](../../kernel/select.c#L131)

```c
#define EPOLLOUT
```

---

<a id="epollerr"></a>

### `EPOLLERR`

`macro` | [kernel/select.c:132](../../kernel/select.c#L132)

```c
#define EPOLLERR
```

---

<a id="epollhup"></a>

### `EPOLLHUP`

`macro` | [kernel/select.c:133](../../kernel/select.c#L133)

```c
#define EPOLLHUP
```

---

<a id="epollnval"></a>

### `EPOLLNVAL`

`macro` | [kernel/select.c:134](../../kernel/select.c#L134)

```c
#define EPOLLNVAL
```

---

<a id="epollrdnorm"></a>

### `EPOLLRDNORM`

`macro` | [kernel/select.c:135](../../kernel/select.c#L135)

```c
#define EPOLLRDNORM
```

---

<a id="epollrdband"></a>

### `EPOLLRDBAND`

`macro` | [kernel/select.c:136](../../kernel/select.c#L136)

```c
#define EPOLLRDBAND
```

---

<a id="epollwrnorm"></a>

### `EPOLLWRNORM`

`macro` | [kernel/select.c:137](../../kernel/select.c#L137)

```c
#define EPOLLWRNORM
```

---

<a id="epollwrband"></a>

### `EPOLLWRBAND`

`macro` | [kernel/select.c:138](../../kernel/select.c#L138)

```c
#define EPOLLWRBAND
```

---

<a id="epollmsg"></a>

### `EPOLLMSG`

`macro` | [kernel/select.c:139](../../kernel/select.c#L139)

```c
#define EPOLLMSG
```

---

<a id="epollrdhup"></a>

### `EPOLLRDHUP`

`macro` | [kernel/select.c:140](../../kernel/select.c#L140)

```c
#define EPOLLRDHUP
```

---

<a id="epollwakeup"></a>

### `EPOLLWAKEUP`

`macro` | [kernel/select.c:141](../../kernel/select.c#L141)

```c
#define EPOLLWAKEUP
```

---

<a id="epollexclusive"></a>

### `EPOLLEXCLUSIVE`

`macro` | [kernel/select.c:142](../../kernel/select.c#L142)

```c
#define EPOLLEXCLUSIVE
```

---

<a id="epolloneshot"></a>

### `EPOLLONESHOT`

`macro` | [kernel/select.c:143](../../kernel/select.c#L143)

```c
#define EPOLLONESHOT
```

---

<a id="epollet"></a>

### `EPOLLET`

`macro` | [kernel/select.c:144](../../kernel/select.c#L144)

```c
#define EPOLLET
```

---

<a id="epoll_valid_mask"></a>

### `EPOLL_VALID_MASK`

`macro` | [kernel/select.c:145](../../kernel/select.c#L145)

```c
#define EPOLL_VALID_MASK
```

---

<a id="epoll_err_mask"></a>

### `EPOLL_ERR_MASK`

`macro` | [kernel/select.c:150](../../kernel/select.c#L150)

```c
#define EPOLL_ERR_MASK
```

---

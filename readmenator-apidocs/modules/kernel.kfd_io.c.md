# `kernel/kfd_io.c`

> Source: [kernel/kfd_io.c:1](../../kernel/kfd_io.c#L1) | language `c` | coverage 80.0% | [API index](../index.md)

Docstring: Linux read, write and poll on an open description, for every

## Contents

- **Functions:** [`kfile_user_read`](#kfile_user_read), [`kfile_user_write`](#kfile_user_write), [`kfile_revents`](#kfile_revents)
- **Macros:** [`LINUX_EVENTFD_WORD`](#linux_eventfd_word)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_kfd_io_c__kfile_user_read(["kfile_user_read"])
    n_headers_kernel_h__kpipe_empty_wopen["kernel.kpipe_empty_wopen"]
    n_headers_sched_h__io_event_nap["sched.io_event_nap"]
    n_headers_sched_h__io_event_seq["sched.io_event_seq"]
    n_headers_sched_h__signal_pending_current["sched.signal_pending_current"]
    n_kernel_kfd_io_c__kfile_user_write(["kfile_user_write"])
    n_headers_kernel_h__kevent_write["kernel.kevent_write"]
    n_kernel_kfd_io_c__kfile_revents(["kfile_revents"])
    n_headers_pty_h__pty_poll["pty.pty_poll"]
    n_kernel_kfd_io_c__kfile_user_read -.-> n_headers_kernel_h__kpipe_empty_wopen
    n_kernel_kfd_io_c__kfile_user_read -.-> n_headers_sched_h__io_event_nap
    n_kernel_kfd_io_c__kfile_user_read -.-> n_headers_sched_h__io_event_seq
    n_kernel_kfd_io_c__kfile_user_read -.-> n_headers_sched_h__signal_pending_current
    n_kernel_kfd_io_c__kfile_user_write -.-> n_headers_kernel_h__kevent_write
    n_kernel_kfd_io_c__kfile_user_write -.-> n_headers_sched_h__io_event_nap
    n_kernel_kfd_io_c__kfile_user_write -.-> n_headers_sched_h__io_event_seq
    n_kernel_kfd_io_c__kfile_user_write -.-> n_headers_sched_h__signal_pending_current
    n_kernel_kfd_io_c__kfile_revents -.-> n_headers_pty_h__pty_poll
```

## Functions

<a id="kfile_user_read"></a>

### `kfile_user_read`

`function` | [kernel/kfd_io.c:18](../../kernel/kfd_io.c#L18)

```c
long kfile_user_read(KFILE *f, char *buf, long cnt)
```

Linux read on a description: an eventfd takes its counter, a pipe read end blocks (yielding) while empty with the writer open unless O_NONBLOCK (-EAGAIN), and reports EOF once the writer closed; every other file reads through kfread.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `buf` | `char *` |  |  |
| `cnt` | `long` |  |  |

**Returns:** `long`

*Calls:* [`kpipe_empty_wopen`](headers.kernel.h.md#kpipe_empty_wopen), [`io_event_nap`](headers.sched.h.md#io_event_nap), [`io_event_seq`](headers.sched.h.md#io_event_seq), [`signal_pending_current`](headers.sched.h.md#signal_pending_current)

---

<a id="kfile_user_write"></a>

### `kfile_user_write`

`function` | [kernel/kfd_io.c:52](../../kernel/kfd_io.c#L52)

```c
long kfile_user_write(KFILE *f, const char *buf, long cnt)
```

Linux write on a description: an eventfd adds to its counter, a pipe write end blocks (yielding) while full unless O_NONBLOCK and answers -EPIPE once the reader closed; every other file writes through kfwrite.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `buf` | `char *` |  |  |
| `cnt` | `long` |  |  |

**Returns:** `long`

*Calls:* [`kevent_write`](headers.kernel.h.md#kevent_write), [`io_event_nap`](headers.sched.h.md#io_event_nap), [`io_event_seq`](headers.sched.h.md#io_event_seq), [`signal_pending_current`](headers.sched.h.md#signal_pending_current)

---

<a id="kfile_revents"></a>

### `kfile_revents`

`function` | [kernel/kfd_io.c:86](../../kernel/kfd_io.c#L86)

```c
int kfile_revents(KFILE *f)
```

Docstring: poll(2) readiness of an open description.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `int`

*Calls:* [`pty_poll`](headers.pty.h.md#pty_poll)

---

## Macros

<a id="linux_eventfd_word"></a>

### `LINUX_EVENTFD_WORD`

`macro` | [kernel/kfd_io.c:12](../../kernel/kfd_io.c#L12)

```c
#define LINUX_EVENTFD_WORD
```

---

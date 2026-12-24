# `kernel/pty.c`

> Source: [kernel/pty.c:1](../../kernel/pty.c#L1) | language `c` | coverage 56.5% | [API index](../index.md)

Docstring: kernel/pty.c -- pseudo-terminal pairs (/dev/ptmx, /dev/pts/N).

## Contents

- **Structs:** [`pty_pair`](#pty_pair)
- **Type Aliases:** [`in_use`](#in_use)
- **Functions:** [`pointer`](#pointer), [`pty_init`](#pty_init), [`pty_kfopen`](#pty_kfopen), [`pty_is_pty`](#pty_is_pty), [`pty_is_master`](#pty_is_master), [`pty_read`](#pty_read), [`pty_write`](#pty_write), [`pty_poll`](#pty_poll), [`pty_readable`](#pty_readable), [`pty_at_eof`](#pty_at_eof), [`pty_release`](#pty_release)
- **Macros:** [`PTY_TCGETS`](#pty_tcgets), [`PTY_TCSETS`](#pty_tcsets), [`PTY_TCSETSW`](#pty_tcsetsw), [`PTY_TCSETSF`](#pty_tcsetsf), [`PTY_TCGETS2`](#pty_tcgets2), [`PTY_TCSETS2`](#pty_tcsets2), [`PTY_TCSETSW2`](#pty_tcsetsw2), [`PTY_TCSETSF2`](#pty_tcsetsf2), [`PTY_TERMIOS2_LEN`](#pty_termios2_len)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class in_use
    <<type_alias>> in_use
    class pty_pair
    <<struct>> pty_pair
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_pty_c__pointer(["pointer"])
    n_headers_pipe_h__pipe_ring_write["pipe.pipe_ring_write"]
    n_kernel_pty_c__pty_kfopen(["pty_kfopen"])
    n_headers_pipe_h__pipe_ring_init["pipe.pipe_ring_init"]
    n_headers_tty_h__tty_init["tty.tty_init"]
    n_kernel_pty_c__pty_read(["pty_read"])
    n_headers_sched_h__yield["sched.yield"]
    n_headers_spinlock_h__spin_lock["spinlock.spin_lock"]
    n_headers_spinlock_h__spin_unlock["spinlock.spin_unlock"]
    n_headers_tty_h__tty_eof["tty.tty_eof"]
    n_headers_tty_h__tty_take["tty.tty_take"]
    n_kernel_pty_c__pty_write(["pty_write"])
    n_headers_tty_h__tty_feed["tty.tty_feed"]
    n_kernel_pty_c__pty_poll(["pty_poll"])
    n_headers_pipe_h__pipe_ring_space["pipe.pipe_ring_space"]
    n_headers_tty_h__tty_ready["tty.tty_ready"]
    n_kernel_pty_c__pty_readable(["pty_readable"])
    n_kernel_pty_c__pty_at_eof(["pty_at_eof"])
    n_kernel_pty_c__pointer -.-> n_headers_pipe_h__pipe_ring_write
    n_kernel_pty_c__pty_kfopen -.-> n_headers_pipe_h__pipe_ring_init
    n_kernel_pty_c__pty_kfopen -.-> n_headers_tty_h__tty_init
    n_kernel_pty_c__pty_read -.-> n_headers_sched_h__yield
    n_kernel_pty_c__pty_read -.-> n_headers_spinlock_h__spin_lock
    n_kernel_pty_c__pty_read -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_pty_c__pty_read -.-> n_headers_tty_h__tty_eof
    n_kernel_pty_c__pty_read -.-> n_headers_tty_h__tty_take
    n_kernel_pty_c__pty_write -.-> n_headers_pipe_h__pipe_ring_write
    n_kernel_pty_c__pty_write -.-> n_headers_sched_h__yield
    n_kernel_pty_c__pty_write -.-> n_headers_spinlock_h__spin_lock
    n_kernel_pty_c__pty_write -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_pty_c__pty_write -.-> n_headers_tty_h__tty_feed
    n_kernel_pty_c__pty_poll -.-> n_headers_pipe_h__pipe_ring_space
    n_kernel_pty_c__pty_poll -.-> n_headers_spinlock_h__spin_lock
    n_kernel_pty_c__pty_poll -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_pty_c__pty_poll -.-> n_headers_tty_h__tty_eof
    n_kernel_pty_c__pty_poll -.-> n_headers_tty_h__tty_ready
    n_kernel_pty_c__pty_readable -.-> n_headers_spinlock_h__spin_lock
    n_kernel_pty_c__pty_readable -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_pty_c__pty_readable -.-> n_headers_tty_h__tty_ready
    n_kernel_pty_c__pty_at_eof -.-> n_headers_spinlock_h__spin_lock
    n_kernel_pty_c__pty_at_eof -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_pty_c__pty_at_eof -.-> n_headers_tty_h__tty_eof
```

## Structs

<a id="pty_pair"></a>

### `pty_pair`

`struct` | [kernel/pty.c:21](../../kernel/pty.c#L21)

```c
typedef struct pty_pair
```

Docstring: One pair: the slave discipline, the output ring the master reads, openness of each end and the foreground group ISIG signals go to.

---

## Type Aliases

<a id="in_use"></a>

### `in_use`

`type_alias` | [kernel/pty.c:21](../../kernel/pty.c#L21)

```c
typedef struct pty_pair { int in_use;
```

Docstring: One pair: the slave discipline, the output ring the master reads, openness of each end and the foreground group ISIG signals go to.

---

## Functions

<a id="pointer"></a>

### `pointer`

`function` | [kernel/pty.c:52](../../kernel/pty.c#L52)

```c
* context pointer (the console installs its own single sink the same way). */ static void pty_put...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `way` | `the console installs its own single sink the same` |  |  |

**Returns:** `* context`

*Calls:* [`pipe_ring_write`](headers.pipe.h.md#pipe_ring_write)

---

<a id="pty_init"></a>

### `pty_init`

`function` | [kernel/pty.c:74](../../kernel/pty.c#L74)

```c
void pty_init(void)
```

Docstring: Reserve the pair table.

Called once at boot.

> **Inherited:** Documentation from [`pty_init`](#pty_init) (headers/pty.h:41).

---

<a id="pty_kfopen"></a>

### `pty_kfopen`

`function` | [kernel/pty.c:114](../../kernel/pty.c#L114)

```c
int pty_kfopen(const char *path, struct kfile **out)
```

Docstring: Open hook for kfopen.

Returns 1 when path belongs to the pty namespace, storing the new handle in *out (null with kerrno set on failure); 0 when the path is an ordinary filesystem name.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `out` | `struct kfile **` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pty_kfopen`](#pty_kfopen) (headers/pty.h:46).

*Calls:* [`pipe_ring_init`](headers.pipe.h.md#pipe_ring_init), [`tty_init`](headers.tty.h.md#tty_init)

---

<a id="pty_is_pty"></a>

### `pty_is_pty`

`function` | [kernel/pty.c:170](../../kernel/pty.c#L170)

```c
int pty_is_pty(const struct kfile *f)
```

Docstring: 1 when the handle is a pty end (either side).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pty_is_pty`](#pty_is_pty) (headers/pty.h:49).

---

<a id="pty_is_master"></a>

### `pty_is_master`

`function` | [kernel/pty.c:175](../../kernel/pty.c#L175)

```c
int pty_is_master(const struct kfile *f)
```

Docstring: 1 when the handle is the master end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pty_is_master`](#pty_is_master) (headers/pty.h:52).

---

<a id="pty_read"></a>

### `pty_read`

`function` | [kernel/pty.c:180](../../kernel/pty.c#L180)

```c
unsigned long pty_read(struct kfile *f, void *buf, unsigned long n)
```

Docstring: Read from a pty end.

Master: slave output bytes, 0 at EOF once the slave is closed. Slave: line-discipline input. Blocks yielding while empty, returns 0 at EOF, and with O_NONBLOCK returns 0 with kerrno EAGAIN when nothing is ready. Never negative: the syscall layer turns the would-block case into -EAGAIN.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |
| `buf` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`pty_read`](#pty_read) (headers/pty.h:59).

*Calls:* [`yield`](headers.sched.h.md#yield), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`tty_eof`](headers.tty.h.md#tty_eof), [`tty_take`](headers.tty.h.md#tty_take)

---

<a id="pty_write"></a>

### `pty_write`

`function` | [kernel/pty.c:230](../../kernel/pty.c#L230)

```c
unsigned long pty_write(struct kfile *f, const void *buf, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |
| `buf` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `unsigned long`

*Calls:* [`pipe_ring_write`](headers.pipe.h.md#pipe_ring_write), [`yield`](headers.sched.h.md#yield), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`tty_feed`](headers.tty.h.md#tty_feed)

*Called by:* [`kfwrite`](fs.kfile.c.md#kfwrite)

---

<a id="pty_poll"></a>

### `pty_poll`

`function` | [kernel/pty.c:275](../../kernel/pty.c#L275)

```c
int pty_poll(struct kfile *f)
```

Docstring: poll(2) revents for a pty end: POLLIN when readable, POLLOUT when writable, POLLHUP once the peer end is closed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pty_poll`](#pty_poll) (headers/pty.h:70).

*Calls:* [`pipe_ring_space`](headers.pipe.h.md#pipe_ring_space), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`tty_eof`](headers.tty.h.md#tty_eof), [`tty_ready`](headers.tty.h.md#tty_ready)

---

<a id="pty_readable"></a>

### `pty_readable`

`function` | [kernel/pty.c:298](../../kernel/pty.c#L298)

```c
int pty_readable(const struct kfile *f)
```

Docstring: Bytes a read would return now (FIONREAD).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pty_readable`](#pty_readable) (headers/pty.h:79).

*Calls:* [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`tty_ready`](headers.tty.h.md#tty_ready)

---

<a id="pty_at_eof"></a>

### `pty_at_eof`

`function` | [kernel/pty.c:310](../../kernel/pty.c#L310)

```c
int pty_at_eof(const struct kfile *f)
```

Docstring: 1 when a read would report end of file (no more bytes can ever arrive): the peer end is closed and the buffer drained.

The syscall layer tells a would-block zero (nonblocking, peer still open) from EOF with this.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pty_at_eof`](#pty_at_eof) (headers/pty.h:85).

*Calls:* [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`tty_eof`](headers.tty.h.md#tty_eof)

---

<a id="pty_release"></a>

### `pty_release`

`function` | [kernel/pty.c:409](../../kernel/pty.c#L409)

```c
void pty_release(struct kfile *f)
```

Docstring: Release one end; the last end frees the pair.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

> **Inherited:** Documentation from [`pty_release`](#pty_release) (headers/pty.h:88).

*Calls:* [`pipe_ring_close_reader`](headers.pipe.h.md#pipe_ring_close_reader), [`pipe_ring_close_writer`](headers.pipe.h.md#pipe_ring_close_writer), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock)

---

## Macros

<a id="pty_tcgets"></a>

### `PTY_TCGETS`

`macro` | [kernel/pty.c:329](../../kernel/pty.c#L329)

```c
#define PTY_TCGETS
```

glibc's tcgetattr/tcsetattr speak the termios2 variants first (TCGETS2 and friends); the console path answers them too.

The extra bytes over the classic block (speeds, padding) are zeroed on get and ignored on set.

---

<a id="pty_tcsets"></a>

### `PTY_TCSETS`

`macro` | [kernel/pty.c:330](../../kernel/pty.c#L330)

```c
#define PTY_TCSETS
```

---

<a id="pty_tcsetsw"></a>

### `PTY_TCSETSW`

`macro` | [kernel/pty.c:331](../../kernel/pty.c#L331)

```c
#define PTY_TCSETSW
```

---

<a id="pty_tcsetsf"></a>

### `PTY_TCSETSF`

`macro` | [kernel/pty.c:332](../../kernel/pty.c#L332)

```c
#define PTY_TCSETSF
```

---

<a id="pty_tcgets2"></a>

### `PTY_TCGETS2`

`macro` | [kernel/pty.c:333](../../kernel/pty.c#L333)

```c
#define PTY_TCGETS2
```

---

<a id="pty_tcsets2"></a>

### `PTY_TCSETS2`

`macro` | [kernel/pty.c:334](../../kernel/pty.c#L334)

```c
#define PTY_TCSETS2
```

---

<a id="pty_tcsetsw2"></a>

### `PTY_TCSETSW2`

`macro` | [kernel/pty.c:335](../../kernel/pty.c#L335)

```c
#define PTY_TCSETSW2
```

---

<a id="pty_tcsetsf2"></a>

### `PTY_TCSETSF2`

`macro` | [kernel/pty.c:336](../../kernel/pty.c#L336)

```c
#define PTY_TCSETSF2
```

---

<a id="pty_termios2_len"></a>

### `PTY_TERMIOS2_LEN`

`macro` | [kernel/pty.c:337](../../kernel/pty.c#L337)

```c
#define PTY_TERMIOS2_LEN
```

*Calls:* [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`tty_get_attrs`](headers.tty.h.md#tty_get_attrs), [`tty_reset_input`](headers.tty.h.md#tty_reset_input), [`tty_set_attrs`](headers.tty.h.md#tty_set_attrs)

---

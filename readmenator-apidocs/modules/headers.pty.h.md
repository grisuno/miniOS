# `headers/pty.h`

> Source: [headers/pty.h:1](../../headers/pty.h#L1) | language `h` | coverage 85.0% | [API index](../index.md)

Docstring: Pseudo-terminal pair contract (/dev/ptmx, /dev/pts/N), the

## Contents

- **Structs:** [`kfile`](#kfile)
- **Functions:** [`pty_init`](#pty_init), [`pty_kfopen`](#pty_kfopen), [`pty_is_pty`](#pty_is_pty), [`pty_is_master`](#pty_is_master), [`pty_read`](#pty_read), [`fits`](#fits), [`pty_poll`](#pty_poll), [`needs`](#needs), [`pty_readable`](#pty_readable), [`pty_at_eof`](#pty_at_eof), [`pty_release`](#pty_release)
- **Macros:** [`PTY_PAIRS`](#pty_pairs), [`PTY_CAP`](#pty_cap), [`PTY_PATH_MASTER`](#pty_path_master), [`PTY_PATH_SLAVE`](#pty_path_slave), [`PTY_INDEX_MAX`](#pty_index_max), [`PTY_DEF_COLS`](#pty_def_cols), [`PTY_DEF_ROWS`](#pty_def_rows)

## Structs

<a id="kfile"></a>

### `kfile`

`struct` | [headers/pty.h:18](../../headers/pty.h#L18)

```c
struct kfile;
```

Forward declaration: KFILE carries a tag in kernel.h so this contract stays usable without pulling the whole kernel header in.

---

## Functions

<a id="pty_init"></a>

### `pty_init`

`function` | [headers/pty.h:41](../../headers/pty.h#L41)

```c
void pty_init(void);
```

Docstring: Reserve the pair table.

Called once at boot.

*Called by:* [`__attribute__`](kernel.c.md#__attribute__)

---

<a id="pty_kfopen"></a>

### `pty_kfopen`

`function` | [headers/pty.h:46](../../headers/pty.h#L46)

```c
int pty_kfopen(const char *path, struct kfile **out);
```

Docstring: Open hook for kfopen.

Returns 1 when path belongs to the pty namespace, storing the new handle in *out (null with kerrno set on failure); 0 when the path is an ordinary filesystem name.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `out` | `struct kfile **` |  |  |

**Returns:** `int`

*Called by:* [`kfopen`](fs.kfile.c.md#kfopen)

---

<a id="pty_is_pty"></a>

### `pty_is_pty`

`function` | [headers/pty.h:49](../../headers/pty.h#L49)

```c
int pty_is_pty(const struct kfile *f);
```

Docstring: 1 when the handle is a pty end (either side).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

---

<a id="pty_is_master"></a>

### `pty_is_master`

`function` | [headers/pty.h:52](../../headers/pty.h#L52)

```c
int pty_is_master(const struct kfile *f);
```

Docstring: 1 when the handle is the master end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

---

<a id="pty_read"></a>

### `pty_read`

`function` | [headers/pty.h:59](../../headers/pty.h#L59)

```c
unsigned long pty_read(struct kfile *f, void *buf, unsigned long n);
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

*Called by:* [`kfgetc`](fs.kfile.c.md#kfgetc), [`kfread`](fs.kfile.c.md#kfread)

---

<a id="fits"></a>

### `fits`

`function` | [headers/pty.h:64](../../headers/pty.h#L64)

```c
* in which case it stores what fits (0 with kerrno EAGAIN, or EPIPE when * the peer end is closed). */ unsigned long pty_write(struct kfile *f, const void *buf, unsigned long n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `EAGAIN` | `0 with kerrno` |  |  |
| `closed` | `or EPIPE when * the peer end is` |  |  |

**Returns:** `* in which case it stores what`

---

<a id="pty_poll"></a>

### `pty_poll`

`function` | [headers/pty.h:70](../../headers/pty.h#L70)

```c
int pty_poll(struct kfile *f);
```

Docstring: poll(2) revents for a pty end: POLLIN when readable, POLLOUT when writable, POLLHUP once the peer end is closed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

*Called by:* [`kfile_revents`](kernel.kfd_io.c.md#kfile_revents)

---

<a id="needs"></a>

### `needs`

`function` | [headers/pty.h:74](../../headers/pty.h#L74)

```c
* the master requests a multiplexer needs (TIOCGPTN, TIOCSPTLCK, * TIOCGWINSZ, FIONREAD). Returns 0, or a negative Linux errno. */ long pty_ioctl(struct kfile *f, unsigned long req, unsigned long arg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `TIOCGWINSZ` |  |  |  |

**Returns:** `* the master requests a multiplexer`

---

<a id="pty_readable"></a>

### `pty_readable`

`function` | [headers/pty.h:79](../../headers/pty.h#L79)

```c
int pty_readable(const struct kfile *f);
```

Docstring: Bytes a read would return now (FIONREAD).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

*Called by:* [`LINUX_IOCTL_INT`](kernel.syscalls.c.md#linux_ioctl_int)

---

<a id="pty_at_eof"></a>

### `pty_at_eof`

`function` | [headers/pty.h:85](../../headers/pty.h#L85)

```c
int pty_at_eof(const struct kfile *f);
```

Docstring: 1 when a read would report end of file (no more bytes can ever arrive): the peer end is closed and the buffer drained.

The syscall layer tells a would-block zero (nonblocking, peer still open) from EOF with this.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

**Returns:** `int`

---

<a id="pty_release"></a>

### `pty_release`

`function` | [headers/pty.h:88](../../headers/pty.h#L88)

```c
void pty_release(struct kfile *f);
```

Docstring: Release one end; the last end frees the pair.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `struct kfile *` |  |  |

*Called by:* [`kfclose`](fs.kfile.c.md#kfclose)

---

## Macros

<a id="pty_pairs"></a>

### `PTY_PAIRS`

`macro` | [headers/pty.h:22](../../headers/pty.h#L22)

```c
#define PTY_PAIRS
```

Docstring: Pairs the table can hold at once (each is a slave tty plus a 4 KB output ring, allocated on first open and freed with the last end).

---

<a id="pty_cap"></a>

### `PTY_CAP`

`macro` | [headers/pty.h:25](../../headers/pty.h#L25)

```c
#define PTY_CAP
```

Docstring: Slave output ring capacity, one pipe ring's worth.

---

<a id="pty_path_master"></a>

### `PTY_PATH_MASTER`

`macro` | [headers/pty.h:28](../../headers/pty.h#L28)

```c
#define PTY_PATH_MASTER
```

Docstring: Master device path.

---

<a id="pty_path_slave"></a>

### `PTY_PATH_SLAVE`

`macro` | [headers/pty.h:31](../../headers/pty.h#L31)

```c
#define PTY_PATH_SLAVE
```

Docstring: Slave device path prefix, followed by the pair index.

---

<a id="pty_index_max"></a>

### `PTY_INDEX_MAX`

`macro` | [headers/pty.h:34](../../headers/pty.h#L34)

```c
#define PTY_INDEX_MAX
```

Docstring: Largest slave index the path parser accepts as one digit.

---

<a id="pty_def_cols"></a>

### `PTY_DEF_COLS`

`macro` | [headers/pty.h:37](../../headers/pty.h#L37)

```c
#define PTY_DEF_COLS
```

Docstring: Slave window size before anyone sets one (a classic 80x24).

---

<a id="pty_def_rows"></a>

### `PTY_DEF_ROWS`

`macro` | [headers/pty.h:38](../../headers/pty.h#L38)

```c
#define PTY_DEF_ROWS
```

---

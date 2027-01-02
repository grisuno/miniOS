# `fs/kfile.c`

> Source: [fs/kfile.c:1](../../fs/kfile.c#L1) | language `c` | coverage 43.2% | [API index](../index.md)

================================================================

## Contents

- **Functions:** [`kfile_stdin`](#kfile_stdin), [`kfile_stdout`](#kfile_stdout), [`kfile_stderr`](#kfile_stderr), [`recovery`](#recovery), [`kpipe_pair`](#kpipe_pair), [`kpipe_state`](#kpipe_state), [`kevent_create`](#kevent_create), [`kevent_read`](#kevent_read), [`kevent_readable`](#kevent_readable), [`kevent_writable`](#kevent_writable), [`kpipe_is_write_end`](#kpipe_is_write_end), [`kfopen_dir`](#kfopen_dir), [`kfopen`](#kfopen), [`directory`](#directory), [`kfile_load_persistent`](#kfile_load_persistent), [`kfile_save_persistent`](#kfile_save_persistent), [`kfclose`](#kfclose), [`kfgetc`](#kfgetc), [`kfgets`](#kfgets), [`kfungetc`](#kfungetc), [`kfread`](#kfread), [`kfwrite`](#kfwrite), [`kfseek`](#kfseek), [`kftell`](#kftell), [`kfile_pread`](#kfile_pread), [`kfile_pwrite`](#kfile_pwrite), [`kfile_truncate`](#kfile_truncate), [`kfflush`](#kfflush), [`kfputs`](#kfputs), [`kfputc`](#kfputc), [`krewind`](#krewind), [`kfile_getdents64`](#kfile_getdents64)
- **Macros:** [`LINUX_DT_DIR`](#linux_dt_dir), [`LINUX_DT_REG`](#linux_dt_reg), [`GETDENTS64_NAME_OFF`](#getdents64_name_off), [`GETDENTS64_ALIGN`](#getdents64_align)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fs_kfile_c__kfclose(["kfclose"])
    n_fs_kfile_c__kfflush(["kfflush"])
    n_fs_kfile_c__kfgets(["kfgets"])
    n_fs_kfile_c__kfgetc(["kfgetc"])
    n_fs_kfile_c__kfread(["kfread"])
    n_fs_kfile_c__kfwrite(["kfwrite"])
    n_fs_kfile_c__kfile_pread(["kfile_pread"])
    n_fs_kfile_c__kfile_pwrite(["kfile_pwrite"])
    n_fs_kfile_c__kfile_truncate(["kfile_truncate"])
    n_fs_kfile_c__kfputs(["kfputs"])
    n_fs_kfile_c__kfputc(["kfputc"])
    n_fs_kfile_c__krewind(["krewind"])
    n_fs_kfile_c__kfseek(["kfseek"])
    n_fs_kfile_c__kpipe_pair(["kpipe_pair"])
    n_headers_pipe_h__pipe_ring_init["pipe.pipe_ring_init"]
    n_fs_kfile_c__kpipe_state(["kpipe_state"])
    n_headers_pipe_h__pipe_ring_avail["pipe.pipe_ring_avail"]
    n_headers_pipe_h__pipe_ring_ropen["pipe.pipe_ring_ropen"]
    n_headers_pipe_h__pipe_ring_space["pipe.pipe_ring_space"]
    n_fs_kfile_c__kevent_read(["kevent_read"])
    n_headers_sched_h__io_event_post["sched.io_event_post"]
    n_fs_kfile_c__kfopen(["kfopen"])
    n_headers_minifs_h__minifs_access_ino["minifs.minifs_access_ino"]
    n_headers_minifs_h__minifs_create["minifs.minifs_create"]
    n_headers_minifs_h__minifs_is_mounted["minifs.minifs_is_mounted"]
    n_headers_minifs_h__minifs_resolve_path["minifs.minifs_resolve_path"]
    n_headers_minifs_h__minifs_stat["minifs.minifs_stat"]
    n_headers_minifs_h__minifs_truncate["minifs.minifs_truncate"]
    n_headers_procfs_h__procfs_kfopen["procfs.procfs_kfopen"]
    n_headers_pty_h__pty_kfopen["pty.pty_kfopen"]
    n_fs_kfile_c__kfclose --> n_fs_kfile_c__kfflush
    n_fs_kfile_c__kfgets --> n_fs_kfile_c__kfgetc
    n_fs_kfile_c__kfread --> n_fs_kfile_c__kfflush
    n_fs_kfile_c__kfread --> n_fs_kfile_c__kfgetc
    n_fs_kfile_c__kfwrite --> n_fs_kfile_c__kfflush
    n_fs_kfile_c__kfile_pread --> n_fs_kfile_c__kfflush
    n_fs_kfile_c__kfile_pwrite --> n_fs_kfile_c__kfflush
    n_fs_kfile_c__kfile_truncate --> n_fs_kfile_c__kfflush
    n_fs_kfile_c__kfputs --> n_fs_kfile_c__kfwrite
    n_fs_kfile_c__kfputc --> n_fs_kfile_c__kfwrite
    n_fs_kfile_c__krewind --> n_fs_kfile_c__kfseek
    n_fs_kfile_c__kpipe_pair -.-> n_headers_pipe_h__pipe_ring_init
    n_fs_kfile_c__kpipe_state -.-> n_headers_pipe_h__pipe_ring_avail
    n_fs_kfile_c__kpipe_state -.-> n_headers_pipe_h__pipe_ring_ropen
    n_fs_kfile_c__kpipe_state -.-> n_headers_pipe_h__pipe_ring_space
    n_fs_kfile_c__kevent_read -.-> n_headers_sched_h__io_event_post
    n_fs_kfile_c__kfopen -.-> n_headers_minifs_h__minifs_access_ino
    n_fs_kfile_c__kfopen -.-> n_headers_minifs_h__minifs_create
    n_fs_kfile_c__kfopen -.-> n_headers_minifs_h__minifs_is_mounted
    n_fs_kfile_c__kfopen -.-> n_headers_minifs_h__minifs_resolve_path
    n_fs_kfile_c__kfopen -.-> n_headers_minifs_h__minifs_stat
    n_fs_kfile_c__kfopen -.-> n_headers_minifs_h__minifs_truncate
    n_fs_kfile_c__kfopen -.-> n_headers_procfs_h__procfs_kfopen
    n_fs_kfile_c__kfopen -.-> n_headers_pty_h__pty_kfopen
```

## Functions

<a id="kfile_stdin"></a>

### `kfile_stdin`

`function` | [fs/kfile.c:19](../../fs/kfile.c#L19)

```c
KFILE *kfile_stdin(void)
```

**Returns:** `KFILE *`

---

<a id="kfile_stdout"></a>

### `kfile_stdout`

`function` | [fs/kfile.c:20](../../fs/kfile.c#L20)

```c
KFILE *kfile_stdout(void)
```

**Returns:** `KFILE *`

---

<a id="kfile_stderr"></a>

### `kfile_stderr`

`function` | [fs/kfile.c:21](../../fs/kfile.c#L21)

```c
KFILE *kfile_stderr(void)
```

**Returns:** `KFILE *`

---

<a id="recovery"></a>

### `recovery`

`function` | [fs/kfile.c:32](../../fs/kfile.c#L32)

```c
* halts the machine with no recovery (the DOOM ABI-drift black screen), * so every public KFILE ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `screen` | `the DOOM ABI-drift black` |  |  |

**Returns:** `* halts the machine with no`

---

<a id="kpipe_pair"></a>

### `kpipe_pair`

`function` | [fs/kfile.c:82](../../fs/kfile.c#L82)

```c
int kpipe_pair(KFILE **rend_out, KFILE **wend_out)
```

Docstring: Create a connected pipe pair sharing one ring.

The read end drains, the write end appends; the ring (and its refcount) dies with the last closed end. Fail-closed: any allocation failure frees what was taken and returns -1 with both outs zeroed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rend_out` | `KFILE **` |  |  |
| `wend_out` | `KFILE **` |  |  |

**Returns:** `int`

*Calls:* [`pipe_ring_init`](headers.pipe.h.md#pipe_ring_init)

---

<a id="kpipe_state"></a>

### `kpipe_state`

`function` | [fs/kfile.c:134](../../fs/kfile.c#L134)

```c
int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen)
```

Docstring: Snapshot a pipe's ring under fs_lock (see kernel.h).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `avail` | `unsigned *` |  |  |
| `space` | `unsigned *` |  |  |
| `wopen` | `int *` |  |  |
| `ropen` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`pipe_ring_avail`](headers.pipe.h.md#pipe_ring_avail), [`pipe_ring_ropen`](headers.pipe.h.md#pipe_ring_ropen), [`pipe_ring_space`](headers.pipe.h.md#pipe_ring_space)

---

<a id="kevent_create"></a>

### `kevent_create`

`function` | [fs/kfile.c:152](../../fs/kfile.c#L152)

```c
KFILE *kevent_create(unsigned long long initval, int semaphore)
```

Docstring: New eventfd description with counter initval.

NULL on OOM or an initial value past KEVENT_MAX.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `initval` | `unsigned long long` |  |  |
| `semaphore` | `int` |  |  |

**Returns:** `KFILE *`

---

<a id="kevent_read"></a>

### `kevent_read`

`function` | [fs/kfile.c:167](../../fs/kfile.c#L167)

```c
long kevent_read(KFILE *f, unsigned long long *out)
```

Docstring: Take the counter (or 1 in semaphore mode). -EAGAIN at 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `out` | `unsigned long long *` |  |  |

**Returns:** `long`

*Calls:* [`io_event_post`](headers.sched.h.md#io_event_post)

---

<a id="kevent_readable"></a>

### `kevent_readable`

`function` | [fs/kfile.c:205](../../fs/kfile.c#L205)

```c
int kevent_readable(KFILE *f)
```

Docstring: 1 when a read would not block.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `int`

---

<a id="kevent_writable"></a>

### `kevent_writable`

`function` | [fs/kfile.c:210](../../fs/kfile.c#L210)

```c
int kevent_writable(KFILE *f)
```

Docstring: 1 when a write of 1 would not block.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `int`

---

<a id="kpipe_is_write_end"></a>

### `kpipe_is_write_end`

`function` | [fs/kfile.c:215](../../fs/kfile.c#L215)

```c
int kpipe_is_write_end(KFILE *f)
```

Docstring: True when f is the write end of a pipe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `int`

---

<a id="kfopen_dir"></a>

### `kfopen_dir`

`function` | [fs/kfile.c:249](../../fs/kfile.c#L249)

```c
KFILE *kfopen_dir(const char *resolved)
```

Directory open for getdents64 (kernel/syscalls.c 217): kfopen refuses directories, so open(2) on one lands here.

The handle stores the resolved path (with the trailing slash the listing walks) and the next-entry index; everything else is enumerated on demand.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resolved` | `char *` |  |  |

**Returns:** `KFILE *`

---

<a id="kfopen"></a>

### `kfopen`

`function` | [fs/kfile.c:270](../../fs/kfile.c#L270)

```c
KFILE *kfopen(const char *path, const char *mode)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `mode` | `char *` |  |  |

**Returns:** `KFILE *`

*Calls:* [`minifs_access_ino`](headers.minifs.h.md#minifs_access_ino), [`minifs_create`](headers.minifs.h.md#minifs_create), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path), [`minifs_stat`](headers.minifs.h.md#minifs_stat), [`minifs_truncate`](headers.minifs.h.md#minifs_truncate), [`procfs_kfopen`](headers.procfs.h.md#procfs_kfopen), [`pty_kfopen`](headers.pty.h.md#pty_kfopen)

---

<a id="directory"></a>

### `directory`

`function` | [fs/kfile.c:397](../../fs/kfile.c#L397)

```c
* empty directory by a directory (-20/-21 for a kind mismatch, -39 for a * non-empty directory)....
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mismatch` | `-20/-21 for a kind` |  |  |
| `directory` | `-39 for a * non-empty` |  |  |

**Returns:** `* empty`

*Calls:* [`fs_rename`](headers.kernel.h.md#fs_rename), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_rename`](headers.minifs.h.md#minifs_rename), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path)

---

<a id="kfile_load_persistent"></a>

### `kfile_load_persistent`

`function` | [fs/kfile.c:453](../../fs/kfile.c#L453)

```c
int kfile_load_persistent(const char *path, char *buf, unsigned cap)
```

Docstring: Read a whole small file from MiniFS, never from a ramdisk file of the same name.

Returns its length, -1 when it is missing, larger than cap or unreadable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `buf` | `char *` |  |  |
| `cap` | `unsigned` |  |  |

**Returns:** `int`

*Calls:* [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_read`](headers.minifs.h.md#minifs_read), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path), [`minifs_stat`](headers.minifs.h.md#minifs_stat)

---

<a id="kfile_save_persistent"></a>

### `kfile_save_persistent`

`function` | [fs/kfile.c:470](../../fs/kfile.c#L470)

```c
int kfile_save_persistent(const char *path, const char *tmp, const char *buf, unsigned len)
```

Docstring: Replace a small MiniFS file whole: the new text is written beside it and renamed over it, so a power cut leaves the old file, the new one, or the complete temporary.

Returns 0, or -1 with the old file untouched.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `tmp` | `char *` |  |  |
| `buf` | `char *` |  |  |
| `len` | `unsigned` |  |  |

**Returns:** `int`

*Calls:* [`minifs_create`](headers.minifs.h.md#minifs_create), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_rename`](headers.minifs.h.md#minifs_rename), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path), [`minifs_sync`](headers.minifs.h.md#minifs_sync), [`minifs_truncate`](headers.minifs.h.md#minifs_truncate), [`minifs_write`](headers.minifs.h.md#minifs_write)

---

<a id="kfclose"></a>

### `kfclose`

`function` | [fs/kfile.c:486](../../fs/kfile.c#L486)

```c
int kfclose(KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `int`

*Calls:* [`kfflush`](#kfflush), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_sync`](headers.minifs.h.md#minifs_sync), [`pipe_ring_close_reader`](headers.pipe.h.md#pipe_ring_close_reader), [`pipe_ring_close_writer`](headers.pipe.h.md#pipe_ring_close_writer), [`pty_release`](headers.pty.h.md#pty_release), [`io_event_post`](headers.sched.h.md#io_event_post)

---

<a id="kfgetc"></a>

### `kfgetc`

`function` | [fs/kfile.c:547](../../fs/kfile.c#L547)

```c
int kfgetc(KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `int`

*Calls:* [`minifs_read`](headers.minifs.h.md#minifs_read), [`pty_read`](headers.pty.h.md#pty_read), [`io_event_post`](headers.sched.h.md#io_event_post)

*Called by:* [`kfgets`](#kfgets), [`kfread`](#kfread)

---

<a id="kfgets"></a>

### `kfgets`

`function` | [fs/kfile.c:595](../../fs/kfile.c#L595)

```c
char *kfgets(char *buf, int size, KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `char *` |  |  |
| `size` | `int` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `char *`

*Calls:* [`kfgetc`](#kfgetc)

---

<a id="kfungetc"></a>

### `kfungetc`

`function` | [fs/kfile.c:609](../../fs/kfile.c#L609)

```c
int kfungetc(int c, KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `int` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `int`

---

<a id="kfread"></a>

### `kfread`

`function` | [fs/kfile.c:616](../../fs/kfile.c#L616)

```c
unsigned long kfread(void *ptr, unsigned long size, unsigned long n, KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ptr` | `void *` |  |  |
| `size` | `unsigned long` |  |  |
| `n` | `unsigned long` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `unsigned long`

*Calls:* [`kfflush`](#kfflush), [`kfgetc`](#kfgetc), [`minifs_read`](headers.minifs.h.md#minifs_read), [`pty_read`](headers.pty.h.md#pty_read), [`io_event_post`](headers.sched.h.md#io_event_post)

---

<a id="kfwrite"></a>

### `kfwrite`

`function` | [fs/kfile.c:672](../../fs/kfile.c#L672)

```c
unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long n, KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ptr` | `void *` |  |  |
| `size` | `unsigned long` |  |  |
| `n` | `unsigned long` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `unsigned long`

*Calls:* [`kfflush`](#kfflush), [`pipe_ring_write`](headers.pipe.h.md#pipe_ring_write), [`io_event_post`](headers.sched.h.md#io_event_post), [`pty_write`](kernel.pty.c.md#pty_write)

*Called by:* [`kfputc`](#kfputc), [`kfputs`](#kfputs)

---

<a id="kfseek"></a>

### `kfseek`

`function` | [fs/kfile.c:745](../../fs/kfile.c#L745)

```c
int kfseek(KFILE *f, long offset, int whence)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `offset` | `long` |  |  |
| `whence` | `int` |  |  |

**Returns:** `int`

*Called by:* [`krewind`](#krewind)

---

<a id="kftell"></a>

### `kftell`

`function` | [fs/kfile.c:766](../../fs/kfile.c#L766)

```c
long kftell(KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `long`

---

<a id="kfile_pread"></a>

### `kfile_pread`

`function` | [fs/kfile.c:777](../../fs/kfile.c#L777)

```c
long kfile_pread(KFILE *f, char *buf, long cnt, unsigned long long off)
```

Docstring: Positional read without moving the file offset.

Pipes, ttys, eventfds, console and directories are ESPIPE/EISDIR; regular files flush pending buffered writes first so the answer is coherent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `buf` | `char *` |  |  |
| `cnt` | `long` |  |  |
| `off` | `unsigned long long` |  |  |

**Returns:** `long`

*Calls:* [`kfflush`](#kfflush), [`minifs_read`](headers.minifs.h.md#minifs_read)

---

<a id="kfile_pwrite"></a>

### `kfile_pwrite`

`function` | [fs/kfile.c:824](../../fs/kfile.c#L824)

```c
long kfile_pwrite(KFILE *f, const char *buf, long cnt, unsigned long long off)
```

Docstring: Positional write without moving the file offset.

Buffered writes are flushed first, the backing store is extended when needed, and the write-buffer base is re-anchored at the unchanged file offset.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `buf` | `char *` |  |  |
| `cnt` | `long` |  |  |
| `off` | `unsigned long long` |  |  |

**Returns:** `long`

*Calls:* [`kfflush`](#kfflush), [`minifs_write`](headers.minifs.h.md#minifs_write)

---

<a id="kfile_truncate"></a>

### `kfile_truncate`

`function` | [fs/kfile.c:860](../../fs/kfile.c#L860)

```c
long kfile_truncate(KFILE *f, unsigned long long size)
```

Docstring: Truncate or extend one open regular description.

Pending buffered writes are flushed first; the file offset is left alone.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `size` | `unsigned long long` |  |  |

**Returns:** `long`

*Calls:* [`kfflush`](#kfflush), [`minifs_truncate`](headers.minifs.h.md#minifs_truncate)

---

<a id="kfflush"></a>

### `kfflush`

`function` | [fs/kfile.c:885](../../fs/kfile.c#L885)

```c
int kfflush(KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

**Returns:** `int`

*Calls:* [`minifs_write`](headers.minifs.h.md#minifs_write)

*Called by:* [`kfclose`](#kfclose), [`kfile_pread`](#kfile_pread), [`kfile_pwrite`](#kfile_pwrite), [`kfile_truncate`](#kfile_truncate), [`kfread`](#kfread), [`kfwrite`](#kfwrite)

---

<a id="kfputs"></a>

### `kfputs`

`function` | [fs/kfile.c:913](../../fs/kfile.c#L913)

```c
int kfputs(const char *s, KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `int`

*Calls:* [`kfwrite`](#kfwrite)

---

<a id="kfputc"></a>

### `kfputc`

`function` | [fs/kfile.c:919](../../fs/kfile.c#L919)

```c
int kfputc(int c, KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `int` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `int`

*Calls:* [`kfwrite`](#kfwrite)

---

<a id="krewind"></a>

### `krewind`

`function` | [fs/kfile.c:924](../../fs/kfile.c#L924)

```c
void krewind(KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

*Calls:* [`kfseek`](#kfseek)

---

<a id="kfile_getdents64"></a>

### `kfile_getdents64`

`function` | [fs/kfile.c:964](../../fs/kfile.c#L964)

```c
long kfile_getdents64(KFILE *f, char *out, unsigned long cap)
```

Docstring: Fill out with Linux linux_dirent64 records from a directory handle, resuming where the last call stopped.

Returns the bytes used, 0 at the end. The caller has validated out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `unsigned long` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`kfile_getdents64`](#kfile_getdents64) (headers/kernel.h:473).

*Calls:* [`minifs_dir_read`](headers.minifs.h.md#minifs_dir_read), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path), [`minifs_stat`](headers.minifs.h.md#minifs_stat), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

## Macros

<a id="linux_dt_dir"></a>

### `LINUX_DT_DIR`

`macro` | [fs/kfile.c:935](../../fs/kfile.c#L935)

```c
#define LINUX_DT_DIR
```

getdents64 (217).

Directory enumeration for readdir(3)/os.scandir: the fd must be a directory handle from open(2) on a directory, the listing is the MiniFS directory followed by the ramdisk children of the same path (the DIR_LIST order), and the handle's dir_off makes calls resumable: an entry that does not fit stays for the next call instead of being dropped. Records are Linux struct linux_dirent64 (d_ino, d_off, d_reclen, d_type, NUL-terminated name). "." and ".." are not synthesized, which readdir consumers skip and CPython's scandir filters anyway.

---

<a id="linux_dt_reg"></a>

### `LINUX_DT_REG`

`macro` | [fs/kfile.c:936](../../fs/kfile.c#L936)

```c
#define LINUX_DT_REG
```

---

<a id="getdents64_name_off"></a>

### `GETDENTS64_NAME_OFF`

`macro` | [fs/kfile.c:937](../../fs/kfile.c#L937)

```c
#define GETDENTS64_NAME_OFF
```

---

<a id="getdents64_align"></a>

### `GETDENTS64_ALIGN`

`macro` | [fs/kfile.c:938](../../fs/kfile.c#L938)

```c
#define GETDENTS64_ALIGN
```

---

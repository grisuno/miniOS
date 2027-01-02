# `headers/exec_image.h`

> Source: [headers/exec_image.h:1](../../headers/exec_image.h#L1) | language `h` | coverage 62.5% | [API index](../index.md)

Docstring: exec_image.h -- the image half of execve (kernel/exec_image.c,

## Contents

- **Structs:** [`exec_image_t`](#exec_image_t)
- **Functions:** [`exec_image_open`](#exec_image_open), [`exec_image_map`](#exec_image_map), [`exec_image_close`](#exec_image_close), [`exec_image_bind`](#exec_image_bind), [`exec_image_inherit`](#exec_image_inherit), [`exec_image_release`](#exec_image_release)

## Structs

<a id="exec_image_t"></a>

### `exec_image_t`

`struct` | [headers/exec_image.h:13](../../headers/exec_image.h#L13)

```c
typedef struct
```

---

## Functions

<a id="exec_image_open"></a>

### `exec_image_open`

`function` | [headers/exec_image.h:27](../../headers/exec_image.h#L27)

```c
int exec_image_open(const char *path, exec_image_t *img);
```

Find or read the image at path.

Call with interrupts on: it may wait for the disk. 0, or a negative errno with nothing held.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `img` | `exec_image_t *` |  |  |

**Returns:** `int`

*Called by:* [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="exec_image_map"></a>

### `exec_image_map`

`function` | [headers/exec_image.h:30](../../headers/exec_image.h#L30)

```c
int exec_image_map(exec_image_t *img);
```

Build the window.

0, or a negative errno; close the image either way.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `exec_image_t *` |  |  |

**Returns:** `int`

*Called by:* [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="exec_image_close"></a>

### `exec_image_close`

`function` | [headers/exec_image.h:33](../../headers/exec_image.h#L33)

```c
void exec_image_close(exec_image_t *img, int keep_window);
```

Free the file bytes; on failure (keep_window 0) the window too.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `exec_image_t *` |  |  |
| `keep_window` | `int` |  |  |

*Called by:* [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="exec_image_bind"></a>

### `exec_image_bind`

`function` | [headers/exec_image.h:36](../../headers/exec_image.h#L36)

```c
void exec_image_bind(int pid, const exec_image_t *img);
```

Which processes run from a kept window.

The last one to leave frees it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `img` | `exec_image_t *` |  |  |

*Called by:* [`do_execve`](kernel.sched.c.md#do_execve)

---

<a id="exec_image_inherit"></a>

### `exec_image_inherit`

`function` | [headers/exec_image.h:37](../../headers/exec_image.h#L37)

```c
void exec_image_inherit(int child, int parent);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `child` | `int` |  |  |
| `parent` | `int` |  |  |

*Called by:* [`do_fork_ex`](kernel.sched.c.md#do_fork_ex)

---

<a id="exec_image_release"></a>

### `exec_image_release`

`function` | [headers/exec_image.h:38](../../headers/exec_image.h#L38)

```c
void exec_image_release(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

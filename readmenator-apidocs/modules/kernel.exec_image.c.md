# `kernel/exec_image.c`

> Source: [kernel/exec_image.c:1](../../kernel/exec_image.c#L1) | language `c` | coverage 35.7% | [API index](../index.md)

Docstring: exec_image.c -- program windows shared between processes.

## Contents

- **Structs:** [`kept_t`](#kept_t)
- **Functions:** [`exec_image_open`](#exec_image_open), [`exec_image_map`](#exec_image_map), [`exec_image_close`](#exec_image_close), [`exec_image_release`](#exec_image_release), [`exec_image_bind`](#exec_image_bind), [`exec_image_inherit`](#exec_image_inherit)
- **Macros:** [`EXEC_IMAGES`](#exec_images), [`EXEC_IMAGE_NONE`](#exec_image_none), [`ERR_NOENT`](#err_noent), [`ERR_NOEXEC`](#err_noexec), [`ERR_NOMEM`](#err_nomem), [`ELF_IDENT_BYTES`](#elf_ident_bytes)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_exec_image_c__exec_image_bind(["exec_image_bind"])
    n_kernel_exec_image_c__exec_image_release(["exec_image_release"])
    n_kernel_exec_image_c__exec_image_inherit(["exec_image_inherit"])
    n_kernel_exec_image_c__exec_image_open(["exec_image_open"])
    n_headers_minifs_h__minifs_access_ino["minifs.minifs_access_ino"]
    n_headers_minifs_h__minifs_content_version["minifs.minifs_content_version"]
    n_headers_spawn_h__spawn_load_image["spawn.spawn_load_image"]
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_kernel_exec_image_c__exec_image_close(["exec_image_close"])
    n_headers_sched_h__pt_free_user["sched.pt_free_user"]
    n_kernel_exec_image_c__exec_image_bind --> n_kernel_exec_image_c__exec_image_release
    n_kernel_exec_image_c__exec_image_inherit --> n_kernel_exec_image_c__exec_image_release
    n_kernel_exec_image_c__exec_image_open -.-> n_headers_minifs_h__minifs_access_ino
    n_kernel_exec_image_c__exec_image_open -.-> n_headers_minifs_h__minifs_content_version
    n_kernel_exec_image_c__exec_image_open -.-> n_headers_spawn_h__spawn_load_image
    n_kernel_exec_image_c__exec_image_open -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_exec_image_c__exec_image_open -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_exec_image_c__exec_image_close -.-> n_headers_sched_h__pt_free_user
    n_kernel_exec_image_c__exec_image_inherit -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_exec_image_c__exec_image_inherit -.-> n_headers_spinlock_h__spin_unlock_irqrestore
```

## Structs

<a id="kept_t"></a>

### `kept_t`

`struct` | [kernel/exec_image.c:27](../../kernel/exec_image.c#L27)

```c
typedef struct
```

---

## Functions

<a id="exec_image_open"></a>

### `exec_image_open`

`function` | [kernel/exec_image.c:74](../../kernel/exec_image.c#L74)

```c
int exec_image_open(const char *path, exec_image_t *img)
```

Find or read the image at path.

Call with interrupts on: it may wait for the disk. 0, or a negative errno with nothing held.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `img` | `exec_image_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`exec_image_open`](#exec_image_open) (headers/exec_image.h:27).

*Calls:* [`minifs_access_ino`](headers.minifs.h.md#minifs_access_ino), [`minifs_content_version`](headers.minifs.h.md#minifs_content_version), [`spawn_load_image`](headers.spawn.h.md#spawn_load_image), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="exec_image_map"></a>

### `exec_image_map`

`function` | [kernel/exec_image.c:124](../../kernel/exec_image.c#L124)

```c
int exec_image_map(exec_image_t *img)
```

Build the window.

0, or a negative errno; close the image either way.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `exec_image_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`exec_image_map`](#exec_image_map) (headers/exec_image.h:30).

---

<a id="exec_image_close"></a>

### `exec_image_close`

`function` | [kernel/exec_image.c:141](../../kernel/exec_image.c#L141)

```c
void exec_image_close(exec_image_t *img, int keep_window)
```

Free the file bytes; on failure (keep_window 0) the window too.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `exec_image_t *` |  |  |
| `keep_window` | `int` |  |  |

> **Inherited:** Documentation from [`exec_image_close`](#exec_image_close) (headers/exec_image.h:33).

*Calls:* [`pt_free_user`](headers.sched.h.md#pt_free_user)

---

<a id="exec_image_release"></a>

### `exec_image_release`

`function` | [kernel/exec_image.c:151](../../kernel/exec_image.c#L151)

```c
void exec_image_release(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`exec_image_bind`](#exec_image_bind), [`exec_image_inherit`](#exec_image_inherit)

---

<a id="exec_image_bind"></a>

### `exec_image_bind`

`function` | [kernel/exec_image.c:157](../../kernel/exec_image.c#L157)

```c
void exec_image_bind(int pid, const exec_image_t *img)
```

Which processes run from a kept window.

The last one to leave frees it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `img` | `exec_image_t *` |  |  |

> **Inherited:** Documentation from [`exec_image_bind`](#exec_image_bind) (headers/exec_image.h:36).

*Calls:* [`exec_image_release`](#exec_image_release)

---

<a id="exec_image_inherit"></a>

### `exec_image_inherit`

`function` | [kernel/exec_image.c:162](../../kernel/exec_image.c#L162)

```c
void exec_image_inherit(int child, int parent)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `child` | `int` |  |  |
| `parent` | `int` |  |  |

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore), [`exec_image_release`](#exec_image_release)

---

## Macros

<a id="exec_images"></a>

### `EXEC_IMAGES`

`macro` | [kernel/exec_image.c:20](../../kernel/exec_image.c#L20)

```c
#define EXEC_IMAGES
```

---

<a id="exec_image_none"></a>

### `EXEC_IMAGE_NONE`

`macro` | [kernel/exec_image.c:21](../../kernel/exec_image.c#L21)

```c
#define EXEC_IMAGE_NONE
```

---

<a id="err_noent"></a>

### `ERR_NOENT`

`macro` | [kernel/exec_image.c:22](../../kernel/exec_image.c#L22)

```c
#define ERR_NOENT
```

---

<a id="err_noexec"></a>

### `ERR_NOEXEC`

`macro` | [kernel/exec_image.c:23](../../kernel/exec_image.c#L23)

```c
#define ERR_NOEXEC
```

---

<a id="err_nomem"></a>

### `ERR_NOMEM`

`macro` | [kernel/exec_image.c:24](../../kernel/exec_image.c#L24)

```c
#define ERR_NOMEM
```

---

<a id="elf_ident_bytes"></a>

### `ELF_IDENT_BYTES`

`macro` | [kernel/exec_image.c:25](../../kernel/exec_image.c#L25)

```c
#define ELF_IDENT_BYTES
```

---

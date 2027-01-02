# `headers/procfs.h`

> Source: [headers/procfs.h:1](../../headers/procfs.h#L1) | language `h` | coverage 83.3% | [API index](../index.md)

Docstring: procfs.h -- the read-only /proc files (fs/procfs.c,

## Contents

- **Functions:** [`set`](#set), [`procfs_kfopen`](#procfs_kfopen), [`arch_proc_maps`](#arch_proc_maps)
- **Macros:** [`PROC_MAPS_LINE`](#proc_maps_line), [`VMA_WALK_DEPTH`](#vma_walk_depth)

## Functions

<a id="set"></a>

### `set`

`function` | [headers/procfs.h:17](../../headers/procfs.h#L17)

```c
* 0 there and kerrno set (ENOENT, EACCES, ENOMEM);
```

**Returns:** `* 0 there and kerrno`

---

<a id="procfs_kfopen"></a>

### `procfs_kfopen`

`function` | [headers/procfs.h:18](../../headers/procfs.h#L18)

```c
int procfs_kfopen(const char *path, int reading, KFILE **out);
```

1 when path names something under /proc/, with the open file in *out, or 0 there and kerrno set (ENOENT, EACCES, ENOMEM); 0 for any other path.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `reading` | `int` |  |  |
| `out` | `KFILE **` |  |  |

**Returns:** `int`

*Called by:* [`kfopen`](fs.kfile.c.md#kfopen)

---

<a id="arch_proc_maps"></a>

### `arch_proc_maps`

`function` | [headers/procfs.h:21](../../headers/procfs.h#L21)

```c
unsigned arch_proc_maps(char *buf, unsigned cap);
```

The caller's own memory map as text; its length, 0 when unavailable.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `char *` |  |  |
| `cap` | `unsigned` |  |  |

**Returns:** `unsigned`

---

## Macros

<a id="proc_maps_line"></a>

### `PROC_MAPS_LINE`

`macro` | [headers/procfs.h:11](../../headers/procfs.h#L11)

```c
#define PROC_MAPS_LINE
```

Longest line of a maps file, terminator included.

---

<a id="vma_walk_depth"></a>

### `VMA_WALK_DEPTH`

`macro` | [headers/procfs.h:14](../../headers/procfs.h#L14)

```c
#define VMA_WALK_DEPTH
```

Pending nodes of an in-order walk: a red-black tree of VMA_MAX nodes is at most twice its binary logarithm deep.

---

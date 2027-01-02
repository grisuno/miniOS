# `fs/procfs.c`

> Source: [fs/procfs.c:1](../../fs/procfs.c#L1) | language `c` | coverage 23.1% | [API index](../index.md)

Docstring: procfs.c -- the /proc files Linux programs read about

## Contents

- **Structs:** [`proc_text_t`](#proc_text_t), [`proc_entry_t`](#proc_entry_t), [`proc_facts_t`](#proc_facts_t)
- **Functions:** [`procfs_kfopen`](#procfs_kfopen)
- **Macros:** [`PROCFS_ROOT`](#procfs_root), [`PROCFS_SELF`](#procfs_self), [`PROCFS_FILE_MAX`](#procfs_file_max), [`PROCFS_PAGE`](#procfs_page), [`PROCFS_KB`](#procfs_kb), [`PROCFS_USEC`](#procfs_usec), [`PROCFS_USEC_CENTI`](#procfs_usec_centi), [`PROCFS_DECIMAL`](#procfs_decimal)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class proc_text_t
    <<struct>> proc_text_t
    class proc_entry_t
    <<struct>> proc_entry_t
    class proc_facts_t
    <<struct>> proc_facts_t
```

## Structs

<a id="proc_text_t"></a>

### `proc_text_t`

`struct` | [fs/procfs.c:22](../../fs/procfs.c#L22)

```c
typedef struct
```

---

<a id="proc_entry_t"></a>

### `proc_entry_t`

`struct` | [fs/procfs.c:30](../../fs/procfs.c#L30)

```c
typedef struct
```

---

<a id="proc_facts_t"></a>

### `proc_facts_t`

`struct` | [fs/procfs.c:37](../../fs/procfs.c#L37)

```c
typedef struct
```

Docstring: What the per-process files report, copied under sched_lock.

---

## Functions

<a id="procfs_kfopen"></a>

### `procfs_kfopen`

`function` | [fs/procfs.c:240](../../fs/procfs.c#L240)

```c
int procfs_kfopen(const char *path, int reading, KFILE **out)
```

1 when path names something under /proc/, with the open file in *out, or 0 there and kerrno set (ENOENT, EACCES, ENOMEM); 0 for any other path.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `reading` | `int` |  |  |
| `out` | `KFILE **` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`procfs_kfopen`](#procfs_kfopen) (headers/procfs.h:18).

---

## Macros

<a id="procfs_root"></a>

### `PROCFS_ROOT`

`macro` | [fs/procfs.c:13](../../fs/procfs.c#L13)

```c
#define PROCFS_ROOT
```

---

<a id="procfs_self"></a>

### `PROCFS_SELF`

`macro` | [fs/procfs.c:14](../../fs/procfs.c#L14)

```c
#define PROCFS_SELF
```

---

<a id="procfs_file_max"></a>

### `PROCFS_FILE_MAX`

`macro` | [fs/procfs.c:15](../../fs/procfs.c#L15)

```c
#define PROCFS_FILE_MAX
```

---

<a id="procfs_page"></a>

### `PROCFS_PAGE`

`macro` | [fs/procfs.c:16](../../fs/procfs.c#L16)

```c
#define PROCFS_PAGE
```

---

<a id="procfs_kb"></a>

### `PROCFS_KB`

`macro` | [fs/procfs.c:17](../../fs/procfs.c#L17)

```c
#define PROCFS_KB
```

---

<a id="procfs_usec"></a>

### `PROCFS_USEC`

`macro` | [fs/procfs.c:18](../../fs/procfs.c#L18)

```c
#define PROCFS_USEC
```

---

<a id="procfs_usec_centi"></a>

### `PROCFS_USEC_CENTI`

`macro` | [fs/procfs.c:19](../../fs/procfs.c#L19)

```c
#define PROCFS_USEC_CENTI
```

---

<a id="procfs_decimal"></a>

### `PROCFS_DECIMAL`

`macro` | [fs/procfs.c:20](../../fs/procfs.c#L20)

```c
#define PROCFS_DECIMAL
```

---

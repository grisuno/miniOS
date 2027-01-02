# `progs/src/bsdsec.c`

> Source: [progs/src/bsdsec.c:1](../../progs/src/bsdsec.c#L1) | language `c` | coverage 8.3% | [API index](../index.md)

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`SELF`](#self), [`FILE_IN`](#file_in), [`FILE_NEW`](#file_new), [`FILE_LIKE`](#file_like), [`UNCLASSIFIED_CALL`](#unclassified_call), [`PAGE`](#page), [`FILE_MODE`](#file_mode), [`DIR_MODE`](#dir_mode), [`EXIT_RAN`](#exit_ran)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_bsdsec_c__main(["main"])
    n_progs_bsdsec_h__unveil["bsdsec.unveil"]
    n_tools_mkfs_minifs_py__MiniFS_write_file["mkfs.minifs.MiniFS.write_file"]
    n_progs_src_bsdsec_c__main -.-> n_progs_bsdsec_h__unveil
    n_progs_src_bsdsec_c__main -.-> n_tools_mkfs_minifs_py__MiniFS_write_file
```

## Functions

<a id="main"></a>

### `main`

`function` | [progs/src/bsdsec.c:258](../../progs/src/bsdsec.c#L258)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`unveil`](progs.bsdsec.h.md#unveil), [`MiniFS.write_file`](tools.mkfs.minifs.py.md#minifs-write_file)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [progs/src/bsdsec.c:12](../../progs/src/bsdsec.c#L12)

```c
#define _GNU_SOURCE
```

Docstring: bsdsec.c -- pledge and unveil probe (docs/spec/philosophy.md).

Every check runs in a child of its own, because neither call can be undone.
Prints "bsdsec: <check> ok" or "FAIL" with what happened, then "bsdsec: all
ok". A check that must end the program expects death by SIGABRT. The same
source runs on every architecture. Exit code 0 when all pass. It forks: start
it with mrun.

"bsdsec violate" breaks its own promise at once, to see a foreground program
end; "read", "ran" and "regrow" are what the exec checks turn into.

---

<a id="self"></a>

### `SELF`

`macro` | [progs/src/bsdsec.c:28](../../progs/src/bsdsec.c#L28)

```c
#define SELF
```

---

<a id="file_in"></a>

### `FILE_IN`

`macro` | [progs/src/bsdsec.c:29](../../progs/src/bsdsec.c#L29)

```c
#define FILE_IN
```

---

<a id="file_new"></a>

### `FILE_NEW`

`macro` | [progs/src/bsdsec.c:30](../../progs/src/bsdsec.c#L30)

```c
#define FILE_NEW
```

---

<a id="file_like"></a>

### `FILE_LIKE`

`macro` | [progs/src/bsdsec.c:31](../../progs/src/bsdsec.c#L31)

```c
#define FILE_LIKE
```

---

<a id="unclassified_call"></a>

### `UNCLASSIFIED_CALL`

`macro` | [progs/src/bsdsec.c:32](../../progs/src/bsdsec.c#L32)

```c
#define UNCLASSIFIED_CALL
```

---

<a id="page"></a>

### `PAGE`

`macro` | [progs/src/bsdsec.c:33](../../progs/src/bsdsec.c#L33)

```c
#define PAGE
```

---

<a id="file_mode"></a>

### `FILE_MODE`

`macro` | [progs/src/bsdsec.c:34](../../progs/src/bsdsec.c#L34)

```c
#define FILE_MODE
```

---

<a id="dir_mode"></a>

### `DIR_MODE`

`macro` | [progs/src/bsdsec.c:35](../../progs/src/bsdsec.c#L35)

```c
#define DIR_MODE
```

---

<a id="exit_ran"></a>

### `EXIT_RAN`

`macro` | [progs/src/bsdsec.c:36](../../progs/src/bsdsec.c#L36)

```c
#define EXIT_RAN
```

---

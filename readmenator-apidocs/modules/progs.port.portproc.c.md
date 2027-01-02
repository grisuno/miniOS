# `progs/port/portproc.c`

> Source: [progs/port/portproc.c:1](../../progs/port/portproc.c#L1) | language `c` | coverage 9.1% | [API index](../index.md)

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`OWN_AUDIT_ARCH`](#own_audit_arch), [`OWN_AUDIT_ARCH`](#own_audit_arch), [`THREADS`](#threads), [`ROUNDS`](#rounds), [`BIG_BYTES`](#big_bytes), [`FORK_ROUNDS`](#fork_rounds), [`EXIT_CHILD`](#exit_child), [`SHORT_MS`](#short_ms)
- **Variables:** [`environ`](#environ)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_port_portproc_c__main(["main"])
    n_progs_src_thdemo_c__threads["thdemo.threads"]
    n_progs_port_portproc_c__main -.-> n_progs_src_thdemo_c__threads
```

## Functions

<a id="main"></a>

### `main`

`function` | [progs/port/portproc.c:322](../../progs/port/portproc.c#L322)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`threads`](progs.src.thdemo.c.md#threads)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [progs/port/portproc.c:8](../../progs/port/portproc.c#L8)

```c
#define _GNU_SOURCE
```

Docstring: Self test of processes and threads for the device-tree ports, built on the C library so that it asks for them the way real programs do.

portproc              run every check; exit code is the number of failures
    portproc threads N    N threads that never end (for kill and Ctrl+C)
    portproc MODE ...     what the checks run in a child

---

<a id="own_audit_arch"></a>

### `OWN_AUDIT_ARCH`

`macro` | [progs/port/portproc.c:32](../../progs/port/portproc.c#L32)

```c
#define OWN_AUDIT_ARCH
```

---

<a id="own_audit_arch"></a>

### `OWN_AUDIT_ARCH`

`macro` | [progs/port/portproc.c:34](../../progs/port/portproc.c#L34)

```c
#define OWN_AUDIT_ARCH
```

---

<a id="threads"></a>

### `THREADS`

`macro` | [progs/port/portproc.c:37](../../progs/port/portproc.c#L37)

```c
#define THREADS
```

---

<a id="rounds"></a>

### `ROUNDS`

`macro` | [progs/port/portproc.c:38](../../progs/port/portproc.c#L38)

```c
#define ROUNDS
```

---

<a id="big_bytes"></a>

### `BIG_BYTES`

`macro` | [progs/port/portproc.c:39](../../progs/port/portproc.c#L39)

```c
#define BIG_BYTES
```

---

<a id="fork_rounds"></a>

### `FORK_ROUNDS`

`macro` | [progs/port/portproc.c:40](../../progs/port/portproc.c#L40)

```c
#define FORK_ROUNDS
```

---

<a id="exit_child"></a>

### `EXIT_CHILD`

`macro` | [progs/port/portproc.c:41](../../progs/port/portproc.c#L41)

```c
#define EXIT_CHILD
```

---

<a id="short_ms"></a>

### `SHORT_MS`

`macro` | [progs/port/portproc.c:42](../../progs/port/portproc.c#L42)

```c
#define SHORT_MS
```

---

## Variables

<a id="environ"></a>

### `environ`

`variable` `extern` | [progs/port/portproc.c:44](../../progs/port/portproc.c#L44)

```c
extern char **environ;
```

---

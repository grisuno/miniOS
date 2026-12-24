# `progs/arm64/a64proc.c`

> Source: [progs/arm64/a64proc.c:1](../../progs/arm64/a64proc.c#L1) | language `c` | coverage 11.1% | [API index](../index.md)

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`THREADS`](#threads), [`ROUNDS`](#rounds), [`BIG_BYTES`](#big_bytes), [`FORK_ROUNDS`](#fork_rounds), [`EXIT_CHILD`](#exit_child), [`SHORT_MS`](#short_ms)
- **Variables:** [`environ`](#environ)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_arm64_a64proc_c__main(["main"])
    n_progs_src_thdemo_c__threads["thdemo.threads"]
    n_progs_arm64_a64proc_c__main -.-> n_progs_src_thdemo_c__threads
```

## Functions

<a id="main"></a>

### `main`

`function` | [progs/arm64/a64proc.c:316](../../progs/arm64/a64proc.c#L316)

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

`macro` | [progs/arm64/a64proc.c:8](../../progs/arm64/a64proc.c#L8)

```c
#define _GNU_SOURCE
```

Docstring: Self test of processes and threads for the AArch64 port, built on the C library so that it asks for them the way real programs do.

a64proc              run every check; exit code is the number of failures
    a64proc threads N    N threads that never end (for kill and Ctrl+C)
    a64proc MODE ...     what the checks run in a child

---

<a id="threads"></a>

### `THREADS`

`macro` | [progs/arm64/a64proc.c:31](../../progs/arm64/a64proc.c#L31)

```c
#define THREADS
```

---

<a id="rounds"></a>

### `ROUNDS`

`macro` | [progs/arm64/a64proc.c:32](../../progs/arm64/a64proc.c#L32)

```c
#define ROUNDS
```

---

<a id="big_bytes"></a>

### `BIG_BYTES`

`macro` | [progs/arm64/a64proc.c:33](../../progs/arm64/a64proc.c#L33)

```c
#define BIG_BYTES
```

---

<a id="fork_rounds"></a>

### `FORK_ROUNDS`

`macro` | [progs/arm64/a64proc.c:34](../../progs/arm64/a64proc.c#L34)

```c
#define FORK_ROUNDS
```

---

<a id="exit_child"></a>

### `EXIT_CHILD`

`macro` | [progs/arm64/a64proc.c:35](../../progs/arm64/a64proc.c#L35)

```c
#define EXIT_CHILD
```

---

<a id="short_ms"></a>

### `SHORT_MS`

`macro` | [progs/arm64/a64proc.c:36](../../progs/arm64/a64proc.c#L36)

```c
#define SHORT_MS
```

---

## Variables

<a id="environ"></a>

### `environ`

`variable` `extern` | [progs/arm64/a64proc.c:38](../../progs/arm64/a64proc.c#L38)

```c
extern char **environ;
```

---

# `progs/src/lxpty.c`

> Source: [progs/src/lxpty.c:1](../../progs/src/lxpty.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`CHECK`](#check)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_lxpty_c__main(["main"])
    n_progs_src_lxpty_c__CHECK(["CHECK"])
    n_arch_common_libc_string_h__memcmp["string.memcmp"]
    n_arch_common_libc_string_h__memset["string.memset"]
    n_progs_src_lxpty_c__main --> n_progs_src_lxpty_c__CHECK
    n_progs_src_lxpty_c__main -.-> n_arch_common_libc_string_h__memcmp
    n_progs_src_lxpty_c__main -.-> n_arch_common_libc_string_h__memset
```

## Functions

<a id="main"></a>

### `main`

`function` | [progs/src/lxpty.c:32](../../progs/src/lxpty.c#L32)

```c
int main(void)
```

**Returns:** `int`

*Calls:* [`memcmp`](arch.common.libc.string.h.md#memcmp), [`memset`](arch.common.libc.string.h.md#memset), [`CHECK`](#check)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [progs/src/lxpty.c:10](../../progs/src/lxpty.c#L10)

```c
#define _GNU_SOURCE
```

lxpty.c - pseudo-terminal probe (docs/spec/users.md, "Pseudo-terminals").

Exercises the pty pair through the ordinary glibc path a real program
takes: posix_openpt, grantpt, unlockpt, ptsname, open on the slave,
isatty, termios (raw and canonical), a master-to-slave roundtrip,
slave-to-master output, echo, window size, and EOF after the master
closes. Prints "lxpty: <check> ok" or "lxpty: <check> FAIL <detail>",
then "PASS: lxpty-ok" with exit 0 or "lxpty: <n> failed" with exit 1.

---

<a id="check"></a>

### `CHECK`

`macro` | [progs/src/lxpty.c:23](../../progs/src/lxpty.c#L23)

```c
#define CHECK(cond, what)
```

*Called by:* [`main`](#main)

---

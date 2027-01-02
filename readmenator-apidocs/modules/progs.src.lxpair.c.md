# `progs/src/lxpair.c`

> Source: [progs/src/lxpair.c:1](../../progs/src/lxpair.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Functions:** [`main`](#main)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`CHECK`](#check)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_lxpair_c__main(["main"])
    n_progs_src_lxpair_c__CHECK(["CHECK"])
    n_arch_common_libc_string_h__memcmp["string.memcmp"]
    n_progs_src_lxpair_c__main --> n_progs_src_lxpair_c__CHECK
    n_progs_src_lxpair_c__main -.-> n_arch_common_libc_string_h__memcmp
```

## Functions

<a id="main"></a>

### `main`

`function` | [progs/src/lxpair.c:35](../../progs/src/lxpair.c#L35)

```c
int main(void)
```

**Returns:** `int`

*Calls:* [`memcmp`](arch.common.libc.string.h.md#memcmp), [`CHECK`](#check)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [progs/src/lxpair.c:15](../../progs/src/lxpair.c#L15)

```c
#define _GNU_SOURCE
```

lxpair.c - AF_UNIX socket pair probe (docs/spec/network.md, "socketpair".

Exercises what static glibc needs from socketpair(2) through the
ordinary libc wrappers: a stream pair with a roundtrip in both
directions, poll(POLLIN) readiness, EAGAIN on a non-blocking empty
read, EOF and EPIPE after the peer closes (send with MSG_NOSIGNAL),
a datagram pair keeping message boundaries and truncating like Linux,
and the refused family. No host fixture is needed: the pair is local.

Usage: lxpair
Prints "lxpair: <check> ok" or "lxpair: <check> FAIL <detail>", then
"PASS: lxpair-ok" with exit 0, or "lxpair: <n> failed" with exit 1.

---

<a id="check"></a>

### `CHECK`

`macro` | [progs/src/lxpair.c:26](../../progs/src/lxpair.c#L26)

```c
#define CHECK(cond, what)
```

*Called by:* [`main`](#main)

---

# `headers/pledge_calls.h`

> Source: [headers/pledge_calls.h:1](../../headers/pledge_calls.h#L1) | language `h` | coverage 4.0% | [API index](../index.md)

Docstring: pledge_calls.h -- which promise each system call needs, for the

## Contents

- **Structs:** [`pledge_call_t`](#pledge_call_t)
- **Macros:** [`NATIVE`](#native), [`NATIVE`](#native), [`P_SOCKET`](#p_socket), [`NR_OPEN`](#nr_open), [`NR_OPENAT`](#nr_openat), [`NR_MMAP`](#nr_mmap), [`NR_MPROTECT`](#nr_mprotect), [`NR_IOCTL`](#nr_ioctl), [`NR_SOCKET`](#nr_socket), [`NR_CLONE`](#nr_clone), [`NR_KILL`](#nr_kill), [`NR_TGKILL`](#nr_tgkill), [`NR_TKILL`](#nr_tkill), [`NR_OPEN`](#nr_open), [`NR_OPENAT`](#nr_openat), [`NR_MMAP`](#nr_mmap), [`NR_MPROTECT`](#nr_mprotect), [`NR_IOCTL`](#nr_ioctl), [`NR_SOCKET`](#nr_socket), [`NR_CLONE`](#nr_clone), [`NR_KILL`](#nr_kill), [`NR_TGKILL`](#nr_tgkill), [`NR_TKILL`](#nr_tkill)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_pledge_calls_h__P_SOCKET(["P_SOCKET"])
    n_headers_pledge_calls_h__NATIVE(["NATIVE"])
    n_headers_pledge_calls_h__P_SOCKET --> n_headers_pledge_calls_h__NATIVE
```

## Structs

<a id="pledge_call_t"></a>

### `pledge_call_t`

`struct` | [headers/pledge_calls.h:15](../../headers/pledge_calls.h#L15)

```c
typedef struct
```

---

## Macros

<a id="native"></a>

### `NATIVE`

`macro` | [headers/pledge_calls.h:22](../../headers/pledge_calls.h#L22)

```c
#define NATIVE(n)
```

*Called by:* [`P_SOCKET`](#p_socket)

---

<a id="native"></a>

### `NATIVE`

`macro` | [headers/pledge_calls.h:24](../../headers/pledge_calls.h#L24)

```c
#define NATIVE(n)
```

---

<a id="p_socket"></a>

### `P_SOCKET`

`macro` | [headers/pledge_calls.h:27](../../headers/pledge_calls.h#L27)

```c
#define P_SOCKET
```

*Calls:* [`NATIVE`](#native)

---

<a id="nr_open"></a>

### `NR_OPEN`

`macro` | [headers/pledge_calls.h:195](../../headers/pledge_calls.h#L195)

```c
#define NR_OPEN
```

---

<a id="nr_openat"></a>

### `NR_OPENAT`

`macro` | [headers/pledge_calls.h:196](../../headers/pledge_calls.h#L196)

```c
#define NR_OPENAT
```

---

<a id="nr_mmap"></a>

### `NR_MMAP`

`macro` | [headers/pledge_calls.h:197](../../headers/pledge_calls.h#L197)

```c
#define NR_MMAP
```

---

<a id="nr_mprotect"></a>

### `NR_MPROTECT`

`macro` | [headers/pledge_calls.h:198](../../headers/pledge_calls.h#L198)

```c
#define NR_MPROTECT
```

---

<a id="nr_ioctl"></a>

### `NR_IOCTL`

`macro` | [headers/pledge_calls.h:199](../../headers/pledge_calls.h#L199)

```c
#define NR_IOCTL
```

---

<a id="nr_socket"></a>

### `NR_SOCKET`

`macro` | [headers/pledge_calls.h:200](../../headers/pledge_calls.h#L200)

```c
#define NR_SOCKET
```

---

<a id="nr_clone"></a>

### `NR_CLONE`

`macro` | [headers/pledge_calls.h:201](../../headers/pledge_calls.h#L201)

```c
#define NR_CLONE
```

---

<a id="nr_kill"></a>

### `NR_KILL`

`macro` | [headers/pledge_calls.h:202](../../headers/pledge_calls.h#L202)

```c
#define NR_KILL
```

---

<a id="nr_tgkill"></a>

### `NR_TGKILL`

`macro` | [headers/pledge_calls.h:203](../../headers/pledge_calls.h#L203)

```c
#define NR_TGKILL
```

---

<a id="nr_tkill"></a>

### `NR_TKILL`

`macro` | [headers/pledge_calls.h:204](../../headers/pledge_calls.h#L204)

```c
#define NR_TKILL
```

---

<a id="nr_open"></a>

### `NR_OPEN`

`macro` | [headers/pledge_calls.h:206](../../headers/pledge_calls.h#L206)

```c
#define NR_OPEN
```

---

<a id="nr_openat"></a>

### `NR_OPENAT`

`macro` | [headers/pledge_calls.h:207](../../headers/pledge_calls.h#L207)

```c
#define NR_OPENAT
```

---

<a id="nr_mmap"></a>

### `NR_MMAP`

`macro` | [headers/pledge_calls.h:208](../../headers/pledge_calls.h#L208)

```c
#define NR_MMAP
```

---

<a id="nr_mprotect"></a>

### `NR_MPROTECT`

`macro` | [headers/pledge_calls.h:209](../../headers/pledge_calls.h#L209)

```c
#define NR_MPROTECT
```

---

<a id="nr_ioctl"></a>

### `NR_IOCTL`

`macro` | [headers/pledge_calls.h:210](../../headers/pledge_calls.h#L210)

```c
#define NR_IOCTL
```

---

<a id="nr_socket"></a>

### `NR_SOCKET`

`macro` | [headers/pledge_calls.h:211](../../headers/pledge_calls.h#L211)

```c
#define NR_SOCKET
```

---

<a id="nr_clone"></a>

### `NR_CLONE`

`macro` | [headers/pledge_calls.h:212](../../headers/pledge_calls.h#L212)

```c
#define NR_CLONE
```

---

<a id="nr_kill"></a>

### `NR_KILL`

`macro` | [headers/pledge_calls.h:213](../../headers/pledge_calls.h#L213)

```c
#define NR_KILL
```

---

<a id="nr_tgkill"></a>

### `NR_TGKILL`

`macro` | [headers/pledge_calls.h:214](../../headers/pledge_calls.h#L214)

```c
#define NR_TGKILL
```

---

<a id="nr_tkill"></a>

### `NR_TKILL`

`macro` | [headers/pledge_calls.h:215](../../headers/pledge_calls.h#L215)

```c
#define NR_TKILL
```

---

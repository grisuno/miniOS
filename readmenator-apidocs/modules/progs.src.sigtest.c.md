# `progs/src/sigtest.c`

> Source: [progs/src/sigtest.c:1](../../progs/src/sigtest.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`sg_ksa`](#sg_ksa)
- **Functions:** [`_start`](#_start)
- **Macros:** [`SG_SYS_read`](#sg_sys_read), [`SG_SYS_write`](#sg_sys_write), [`SG_SYS_rt_sigaction`](#sg_sys_rt_sigaction), [`SG_SYS_rt_sigprocmask`](#sg_sys_rt_sigprocmask), [`SG_SYS_yield`](#sg_sys_yield), [`SG_SYS_getpid`](#sg_sys_getpid), [`SG_SYS_fork`](#sg_sys_fork), [`SG_SYS_exit`](#sg_sys_exit), [`SG_SYS_wait4`](#sg_sys_wait4), [`SG_SYS_kill`](#sg_sys_kill), [`SG_SIGUSR1`](#sg_sigusr1), [`SG_SIGTERM`](#sg_sigterm), [`SG_SIGCONT`](#sg_sigcont), [`SG_SIGSTOP`](#sg_sigstop), [`SG_SIGKILL`](#sg_sigkill), [`SG_WUNTRACED`](#sg_wuntraced), [`SG_WCONTINUED`](#sg_wcontinued), [`SG_SIG_BLOCK`](#sg_sig_block), [`SG_SIG_UNBLOCK`](#sg_sig_unblock), [`SG_SA_RESTORER`](#sg_sa_restorer)

## Structs

<a id="sg_ksa"></a>

### `sg_ksa`

`struct` | [progs/src/sigtest.c:48](../../progs/src/sigtest.c#L48)

```c
struct sg_ksa
```

---

## Functions

<a id="_start"></a>

### `_start`

`function` | [progs/src/sigtest.c:80](../../progs/src/sigtest.c#L80)

```c
void _start(void)
```

---

## Macros

<a id="sg_sys_read"></a>

### `SG_SYS_read`

`macro` | [progs/src/sigtest.c:27](../../progs/src/sigtest.c#L27)

```c
#define SG_SYS_read
```

---

<a id="sg_sys_write"></a>

### `SG_SYS_write`

`macro` | [progs/src/sigtest.c:28](../../progs/src/sigtest.c#L28)

```c
#define SG_SYS_write
```

---

<a id="sg_sys_rt_sigaction"></a>

### `SG_SYS_rt_sigaction`

`macro` | [progs/src/sigtest.c:29](../../progs/src/sigtest.c#L29)

```c
#define SG_SYS_rt_sigaction
```

---

<a id="sg_sys_rt_sigprocmask"></a>

### `SG_SYS_rt_sigprocmask`

`macro` | [progs/src/sigtest.c:30](../../progs/src/sigtest.c#L30)

```c
#define SG_SYS_rt_sigprocmask
```

---

<a id="sg_sys_yield"></a>

### `SG_SYS_yield`

`macro` | [progs/src/sigtest.c:31](../../progs/src/sigtest.c#L31)

```c
#define SG_SYS_yield
```

---

<a id="sg_sys_getpid"></a>

### `SG_SYS_getpid`

`macro` | [progs/src/sigtest.c:32](../../progs/src/sigtest.c#L32)

```c
#define SG_SYS_getpid
```

---

<a id="sg_sys_fork"></a>

### `SG_SYS_fork`

`macro` | [progs/src/sigtest.c:33](../../progs/src/sigtest.c#L33)

```c
#define SG_SYS_fork
```

---

<a id="sg_sys_exit"></a>

### `SG_SYS_exit`

`macro` | [progs/src/sigtest.c:34](../../progs/src/sigtest.c#L34)

```c
#define SG_SYS_exit
```

---

<a id="sg_sys_wait4"></a>

### `SG_SYS_wait4`

`macro` | [progs/src/sigtest.c:35](../../progs/src/sigtest.c#L35)

```c
#define SG_SYS_wait4
```

---

<a id="sg_sys_kill"></a>

### `SG_SYS_kill`

`macro` | [progs/src/sigtest.c:36](../../progs/src/sigtest.c#L36)

```c
#define SG_SYS_kill
```

---

<a id="sg_sigusr1"></a>

### `SG_SIGUSR1`

`macro` | [progs/src/sigtest.c:37](../../progs/src/sigtest.c#L37)

```c
#define SG_SIGUSR1
```

---

<a id="sg_sigterm"></a>

### `SG_SIGTERM`

`macro` | [progs/src/sigtest.c:38](../../progs/src/sigtest.c#L38)

```c
#define SG_SIGTERM
```

---

<a id="sg_sigcont"></a>

### `SG_SIGCONT`

`macro` | [progs/src/sigtest.c:39](../../progs/src/sigtest.c#L39)

```c
#define SG_SIGCONT
```

---

<a id="sg_sigstop"></a>

### `SG_SIGSTOP`

`macro` | [progs/src/sigtest.c:40](../../progs/src/sigtest.c#L40)

```c
#define SG_SIGSTOP
```

---

<a id="sg_sigkill"></a>

### `SG_SIGKILL`

`macro` | [progs/src/sigtest.c:41](../../progs/src/sigtest.c#L41)

```c
#define SG_SIGKILL
```

---

<a id="sg_wuntraced"></a>

### `SG_WUNTRACED`

`macro` | [progs/src/sigtest.c:42](../../progs/src/sigtest.c#L42)

```c
#define SG_WUNTRACED
```

---

<a id="sg_wcontinued"></a>

### `SG_WCONTINUED`

`macro` | [progs/src/sigtest.c:43](../../progs/src/sigtest.c#L43)

```c
#define SG_WCONTINUED
```

---

<a id="sg_sig_block"></a>

### `SG_SIG_BLOCK`

`macro` | [progs/src/sigtest.c:44](../../progs/src/sigtest.c#L44)

```c
#define SG_SIG_BLOCK
```

---

<a id="sg_sig_unblock"></a>

### `SG_SIG_UNBLOCK`

`macro` | [progs/src/sigtest.c:45](../../progs/src/sigtest.c#L45)

```c
#define SG_SIG_UNBLOCK
```

---

<a id="sg_sa_restorer"></a>

### `SG_SA_RESTORER`

`macro` | [progs/src/sigtest.c:46](../../progs/src/sigtest.c#L46)

```c
#define SG_SA_RESTORER
```

---

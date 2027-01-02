# `kernel/pledge.c`

> Source: [kernel/pledge.c:1](../../kernel/pledge.c#L1) | language `c` | coverage 15.7% | [API index](../index.md)

Docstring: pledge.c -- promises and unveiled paths (headers/pledge.h,

## Contents

- **Structs:** [`pledge_state_t`](#pledge_state_t)
- **Functions:** [`pledge_inherit`](#pledge_inherit), [`pledge_release`](#pledge_release), [`pledge_exec`](#pledge_exec), [`pledge_check`](#pledge_check), [`pledge_active`](#pledge_active), [`unveil_check`](#unveil_check), [`sys_pledge`](#sys_pledge), [`sys_unveil`](#sys_unveil)
- **Macros:** [`P_STDIO`](#p_stdio), [`P_RPATH`](#p_rpath), [`P_WPATH`](#p_wpath), [`P_CPATH`](#p_cpath), [`P_FATTR`](#p_fattr), [`P_CHOWN`](#p_chown), [`P_INET`](#p_inet), [`P_UNIX`](#p_unix), [`P_DNS`](#p_dns), [`P_PROC`](#p_proc), [`P_EXEC`](#p_exec), [`P_TTY`](#p_tty), [`P_ID`](#p_id), [`P_PROT_EXEC`](#p_prot_exec), [`P_VIDEO`](#p_video), [`P_AUDIO`](#p_audio), [`P_UNVEIL`](#p_unveil), [`P_ERROR`](#p_error), [`PLEDGE_ALWAYS`](#pledge_always), [`ERR_PERM`](#err_perm), [`ERR_NOENT`](#err_noent), [`ERR_2BIG`](#err_2big), [`ERR_NOMEM`](#err_nomem), [`ERR_ACCES`](#err_acces), [`ERR_INVAL`](#err_inval), [`ERR_NAMETOOLONG`](#err_nametoolong), [`ERR_NOSYS`](#err_nosys), [`PLEDGE_KILL_EXIT`](#pledge_kill_exit), [`OPEN_WRITE`](#open_write), [`OPEN_CREATE`](#open_create), [`PROTECT_EXEC`](#protect_exec), [`CLONE_THREAD_FLAG`](#clone_thread_flag), [`DOMAIN_UNIX`](#domain_unix), [`IOCTL_TCSETS`](#ioctl_tcsets), [`IOCTL_TCSETSF`](#ioctl_tcsetsf), [`IOCTL_TIOCSPGRP`](#ioctl_tiocspgrp), [`IOCTL_TIOCSTI`](#ioctl_tiocsti), [`IOCTL_TIOCSWINSZ`](#ioctl_tiocswinsz), [`IOCTL_TCSETS2`](#ioctl_tcsets2), [`IOCTL_TCSETSF2`](#ioctl_tcsetsf2), [`PROMISE_WORDS`](#promise_words)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_pledge_c__pledge_inherit(["pledge_inherit"])
    n_headers_sched_h__proc_group_of["sched.proc_group_of"]
    n_kernel_pledge_c__pledge_check(["pledge_check"])
    n_headers_sched_h__do_group_exit["sched.do_group_exit"]
    n_headers_syscalls_proc_h__do_proc_exit["syscalls_proc.do_proc_exit"]
    n_kernel_pledge_c__pledge_active(["pledge_active"])
    n_kernel_pledge_c__unveil_check(["unveil_check"])
    n_drivers_kbd_c__bare["kbd.bare"]
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_kernel_pledge_c__sys_pledge(["sys_pledge"])
    n_kernel_pledge_c__sys_unveil(["sys_unveil"])
    n_headers_sanitize_h__SANITIZE_STR["sanitize.SANITIZE_STR"]
    n_kernel_pledge_c__pledge_inherit -.-> n_headers_sched_h__proc_group_of
    n_kernel_pledge_c__pledge_check -.-> n_headers_sched_h__do_group_exit
    n_kernel_pledge_c__pledge_check -.-> n_headers_sched_h__proc_group_of
    n_kernel_pledge_c__pledge_check -.-> n_headers_syscalls_proc_h__do_proc_exit
    n_kernel_pledge_c__pledge_active -.-> n_headers_sched_h__proc_group_of
    n_kernel_pledge_c__unveil_check -.-> n_drivers_kbd_c__bare
    n_kernel_pledge_c__unveil_check -.-> n_headers_sched_h__proc_group_of
    n_kernel_pledge_c__unveil_check -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_pledge_c__unveil_check -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_pledge_c__sys_pledge -.-> n_headers_sched_h__proc_group_of
    n_kernel_pledge_c__sys_pledge -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_pledge_c__sys_pledge -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_pledge_c__sys_unveil -.-> n_headers_sanitize_h__SANITIZE_STR
    n_kernel_pledge_c__sys_unveil -.-> n_headers_sched_h__proc_group_of
    n_kernel_pledge_c__sys_unveil -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_pledge_c__sys_unveil -.-> n_headers_spinlock_h__spin_unlock_irqrestore
```

## Structs

<a id="pledge_state_t"></a>

### `pledge_state_t`

`struct` | [kernel/pledge.c:85](../../kernel/pledge.c#L85)

```c
typedef struct
```

---

## Functions

<a id="pledge_inherit"></a>

### `pledge_inherit`

`function` | [kernel/pledge.c:129](../../kernel/pledge.c#L129)

```c
void pledge_inherit(int child, int parent)
```

Lifecycle, called by proc_sec.c with the hooks of the same name.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `child` | `int` |  |  |
| `parent` | `int` |  |  |

> **Inherited:** Documentation from [`pledge_inherit`](#pledge_inherit) (headers/pledge.h:24).

*Calls:* [`proc_group_of`](headers.sched.h.md#proc_group_of)

---

<a id="pledge_release"></a>

### `pledge_release`

`function` | [kernel/pledge.c:135](../../kernel/pledge.c#L135)

```c
void pledge_release(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="pledge_exec"></a>

### `pledge_exec`

`function` | [kernel/pledge.c:139](../../kernel/pledge.c#L139)

```c
void pledge_exec(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="pledge_check"></a>

### `pledge_check`

`function` | [kernel/pledge.c:208](../../kernel/pledge.c#L208)

```c
int pledge_check(long n, long a1, long a2, long a3, long *ret)
```

Judge system call n of the current program before it runs.

Returns 0 to let it run, 1 with the answer in *ret when it was refused and the program promised "error"; otherwise a refusal ends the program.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `long` |  |  |
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `ret` | `long *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pledge_check`](#pledge_check) (headers/pledge.h:31).

*Calls:* [`do_group_exit`](headers.sched.h.md#do_group_exit), [`proc_group_of`](headers.sched.h.md#proc_group_of), [`do_proc_exit`](headers.syscalls_proc.h.md#do_proc_exit)

---

<a id="pledge_active"></a>

### `pledge_active`

`function` | [kernel/pledge.c:243](../../kernel/pledge.c#L243)

```c
int pledge_active(void)
```

1 when the current program is under pledge or unveil.

Kernel objects are refused to it: they call the kernel directly, where no promise holds.

**Returns:** `int`

> **Inherited:** Documentation from [`pledge_active`](#pledge_active) (headers/pledge.h:34).

*Calls:* [`proc_group_of`](headers.sched.h.md#proc_group_of)

---

<a id="unveil_check"></a>

### `unveil_check`

`function` | [kernel/pledge.c:250](../../kernel/pledge.c#L250)

```c
long unveil_check(const char *resolved, unsigned want)
```

0 when the current program may use a resolved path for all of want, else -ENOENT (not unveiled) or -EACCES (unveiled for less).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resolved` | `char *` |  |  |
| `want` | `unsigned` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`unveil_check`](#unveil_check) (headers/pledge.h:37).

*Calls:* [`bare`](drivers.kbd.c.md#bare), [`proc_group_of`](headers.sched.h.md#proc_group_of), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="sys_pledge"></a>

### `sys_pledge`

`function` | [kernel/pledge.c:295](../../kernel/pledge.c#L295)

```c
long sys_pledge(long promises, long execpromises)
```

The two system calls; arguments are program pointers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `promises` | `long` |  |  |
| `execpromises` | `long` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`sys_pledge`](#sys_pledge) (headers/pledge.h:40).

*Calls:* [`proc_group_of`](headers.sched.h.md#proc_group_of), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="sys_unveil"></a>

### `sys_unveil`

`function` | [kernel/pledge.c:351](../../kernel/pledge.c#L351)

```c
long sys_unveil(long upath, long permissions)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `upath` | `long` |  |  |
| `permissions` | `long` |  |  |

**Returns:** `long`

*Calls:* [`SANITIZE_STR`](headers.sanitize.h.md#sanitize_str), [`proc_group_of`](headers.sched.h.md#proc_group_of), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

## Macros

<a id="p_stdio"></a>

### `P_STDIO`

`macro` | [kernel/pledge.c:15](../../kernel/pledge.c#L15)

```c
#define P_STDIO
```

---

<a id="p_rpath"></a>

### `P_RPATH`

`macro` | [kernel/pledge.c:16](../../kernel/pledge.c#L16)

```c
#define P_RPATH
```

---

<a id="p_wpath"></a>

### `P_WPATH`

`macro` | [kernel/pledge.c:17](../../kernel/pledge.c#L17)

```c
#define P_WPATH
```

---

<a id="p_cpath"></a>

### `P_CPATH`

`macro` | [kernel/pledge.c:18](../../kernel/pledge.c#L18)

```c
#define P_CPATH
```

---

<a id="p_fattr"></a>

### `P_FATTR`

`macro` | [kernel/pledge.c:19](../../kernel/pledge.c#L19)

```c
#define P_FATTR
```

---

<a id="p_chown"></a>

### `P_CHOWN`

`macro` | [kernel/pledge.c:20](../../kernel/pledge.c#L20)

```c
#define P_CHOWN
```

---

<a id="p_inet"></a>

### `P_INET`

`macro` | [kernel/pledge.c:21](../../kernel/pledge.c#L21)

```c
#define P_INET
```

---

<a id="p_unix"></a>

### `P_UNIX`

`macro` | [kernel/pledge.c:22](../../kernel/pledge.c#L22)

```c
#define P_UNIX
```

---

<a id="p_dns"></a>

### `P_DNS`

`macro` | [kernel/pledge.c:23](../../kernel/pledge.c#L23)

```c
#define P_DNS
```

---

<a id="p_proc"></a>

### `P_PROC`

`macro` | [kernel/pledge.c:24](../../kernel/pledge.c#L24)

```c
#define P_PROC
```

---

<a id="p_exec"></a>

### `P_EXEC`

`macro` | [kernel/pledge.c:25](../../kernel/pledge.c#L25)

```c
#define P_EXEC
```

---

<a id="p_tty"></a>

### `P_TTY`

`macro` | [kernel/pledge.c:26](../../kernel/pledge.c#L26)

```c
#define P_TTY
```

---

<a id="p_id"></a>

### `P_ID`

`macro` | [kernel/pledge.c:27](../../kernel/pledge.c#L27)

```c
#define P_ID
```

---

<a id="p_prot_exec"></a>

### `P_PROT_EXEC`

`macro` | [kernel/pledge.c:28](../../kernel/pledge.c#L28)

```c
#define P_PROT_EXEC
```

---

<a id="p_video"></a>

### `P_VIDEO`

`macro` | [kernel/pledge.c:29](../../kernel/pledge.c#L29)

```c
#define P_VIDEO
```

---

<a id="p_audio"></a>

### `P_AUDIO`

`macro` | [kernel/pledge.c:30](../../kernel/pledge.c#L30)

```c
#define P_AUDIO
```

---

<a id="p_unveil"></a>

### `P_UNVEIL`

`macro` | [kernel/pledge.c:31](../../kernel/pledge.c#L31)

```c
#define P_UNVEIL
```

---

<a id="p_error"></a>

### `P_ERROR`

`macro` | [kernel/pledge.c:32](../../kernel/pledge.c#L32)

```c
#define P_ERROR
```

---

<a id="pledge_always"></a>

### `PLEDGE_ALWAYS`

`macro` | [kernel/pledge.c:33](../../kernel/pledge.c#L33)

```c
#define PLEDGE_ALWAYS
```

---

<a id="err_perm"></a>

### `ERR_PERM`

`macro` | [kernel/pledge.c:37](../../kernel/pledge.c#L37)

```c
#define ERR_PERM
```

---

<a id="err_noent"></a>

### `ERR_NOENT`

`macro` | [kernel/pledge.c:38](../../kernel/pledge.c#L38)

```c
#define ERR_NOENT
```

---

<a id="err_2big"></a>

### `ERR_2BIG`

`macro` | [kernel/pledge.c:39](../../kernel/pledge.c#L39)

```c
#define ERR_2BIG
```

---

<a id="err_nomem"></a>

### `ERR_NOMEM`

`macro` | [kernel/pledge.c:40](../../kernel/pledge.c#L40)

```c
#define ERR_NOMEM
```

---

<a id="err_acces"></a>

### `ERR_ACCES`

`macro` | [kernel/pledge.c:41](../../kernel/pledge.c#L41)

```c
#define ERR_ACCES
```

---

<a id="err_inval"></a>

### `ERR_INVAL`

`macro` | [kernel/pledge.c:42](../../kernel/pledge.c#L42)

```c
#define ERR_INVAL
```

---

<a id="err_nametoolong"></a>

### `ERR_NAMETOOLONG`

`macro` | [kernel/pledge.c:43](../../kernel/pledge.c#L43)

```c
#define ERR_NAMETOOLONG
```

---

<a id="err_nosys"></a>

### `ERR_NOSYS`

`macro` | [kernel/pledge.c:44](../../kernel/pledge.c#L44)

```c
#define ERR_NOSYS
```

---

<a id="pledge_kill_exit"></a>

### `PLEDGE_KILL_EXIT`

`macro` | [kernel/pledge.c:47](../../kernel/pledge.c#L47)

```c
#define PLEDGE_KILL_EXIT
```

Recorded like every death by signal: negative, SIGABRT.

---

<a id="open_write"></a>

### `OPEN_WRITE`

`macro` | [kernel/pledge.c:49](../../kernel/pledge.c#L49)

```c
#define OPEN_WRITE
```

---

<a id="open_create"></a>

### `OPEN_CREATE`

`macro` | [kernel/pledge.c:50](../../kernel/pledge.c#L50)

```c
#define OPEN_CREATE
```

---

<a id="protect_exec"></a>

### `PROTECT_EXEC`

`macro` | [kernel/pledge.c:51](../../kernel/pledge.c#L51)

```c
#define PROTECT_EXEC
```

---

<a id="clone_thread_flag"></a>

### `CLONE_THREAD_FLAG`

`macro` | [kernel/pledge.c:52](../../kernel/pledge.c#L52)

```c
#define CLONE_THREAD_FLAG
```

---

<a id="domain_unix"></a>

### `DOMAIN_UNIX`

`macro` | [kernel/pledge.c:53](../../kernel/pledge.c#L53)

```c
#define DOMAIN_UNIX
```

---

<a id="ioctl_tcsets"></a>

### `IOCTL_TCSETS`

`macro` | [kernel/pledge.c:56](../../kernel/pledge.c#L56)

```c
#define IOCTL_TCSETS
```

Terminal requests that change something: TCSETS..TCSETSF, TIOCSPGRP, TIOCSTI, TIOCSWINSZ and the TCSETS2 family.

---

<a id="ioctl_tcsetsf"></a>

### `IOCTL_TCSETSF`

`macro` | [kernel/pledge.c:57](../../kernel/pledge.c#L57)

```c
#define IOCTL_TCSETSF
```

---

<a id="ioctl_tiocspgrp"></a>

### `IOCTL_TIOCSPGRP`

`macro` | [kernel/pledge.c:58](../../kernel/pledge.c#L58)

```c
#define IOCTL_TIOCSPGRP
```

---

<a id="ioctl_tiocsti"></a>

### `IOCTL_TIOCSTI`

`macro` | [kernel/pledge.c:59](../../kernel/pledge.c#L59)

```c
#define IOCTL_TIOCSTI
```

---

<a id="ioctl_tiocswinsz"></a>

### `IOCTL_TIOCSWINSZ`

`macro` | [kernel/pledge.c:60](../../kernel/pledge.c#L60)

```c
#define IOCTL_TIOCSWINSZ
```

---

<a id="ioctl_tcsets2"></a>

### `IOCTL_TCSETS2`

`macro` | [kernel/pledge.c:61](../../kernel/pledge.c#L61)

```c
#define IOCTL_TCSETS2
```

---

<a id="ioctl_tcsetsf2"></a>

### `IOCTL_TCSETSF2`

`macro` | [kernel/pledge.c:62](../../kernel/pledge.c#L62)

```c
#define IOCTL_TCSETSF2
```

---

<a id="promise_words"></a>

### `PROMISE_WORDS`

`macro` | [kernel/pledge.c:74](../../kernel/pledge.c#L74)

```c
#define PROMISE_WORDS
```

---

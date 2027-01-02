# `kernel/proc_sec.c`

> Source: [kernel/proc_sec.c:1](../../kernel/proc_sec.c#L1) | language `c` | coverage 18.5% | [API index](../index.md)

Docstring: proc_sec.c -- per-process security state: the Linux seccomp

## Contents

- **Structs:** [`sec_filter`](#sec_filter), [`sec_args_t`](#sec_args_t)
- **Type Aliases:** [`ref`](#ref)
- **Functions:** [`proc_sec_set_args`](#proc_sec_set_args), [`proc_sec_args`](#proc_sec_args), [`proc_sec_inherit`](#proc_sec_inherit), [`proc_sec_release`](#proc_sec_release), [`proc_sec_exec`](#proc_sec_exec), [`proc_sec_set_exe`](#proc_sec_set_exe), [`proc_sec_exe`](#proc_sec_exe), [`seccomp_deny_one`](#seccomp_deny_one), [`seccomp_allow_one`](#seccomp_allow_one), [`seccomp_deny_all`](#seccomp_deny_all), [`seccomp_denied`](#seccomp_denied), [`seccomp_mask_word`](#seccomp_mask_word), [`proc_sec_filter`](#proc_sec_filter), [`proc_sec_prctl`](#proc_sec_prctl), [`proc_sec_seccomp`](#proc_sec_seccomp)
- **Macros:** [`LINUX_PR_GET_DUMPABLE`](#linux_pr_get_dumpable), [`LINUX_PR_SET_DUMPABLE`](#linux_pr_set_dumpable), [`LINUX_PR_SET_NAME`](#linux_pr_set_name), [`LINUX_PR_GET_NAME`](#linux_pr_get_name), [`LINUX_PR_GET_SECCOMP`](#linux_pr_get_seccomp), [`LINUX_PR_SET_SECCOMP`](#linux_pr_set_seccomp), [`LINUX_PR_SET_NO_NEW_PRIVS`](#linux_pr_set_no_new_privs), [`LINUX_PR_GET_NO_NEW_PRIVS`](#linux_pr_get_no_new_privs), [`LINUX_SECCOMP_MODE_DISABLED`](#linux_seccomp_mode_disabled), [`LINUX_SECCOMP_MODE_STRICT`](#linux_seccomp_mode_strict), [`LINUX_SECCOMP_MODE_FILTER`](#linux_seccomp_mode_filter), [`LINUX_SECCOMP_SET_MODE_STRICT`](#linux_seccomp_set_mode_strict), [`LINUX_SECCOMP_SET_MODE_FILTER`](#linux_seccomp_set_mode_filter), [`LINUX_SECCOMP_GET_ACTION_AVAIL`](#linux_seccomp_get_action_avail), [`SEC_AUDIT_ARCH`](#sec_audit_arch), [`SEC_AUDIT_ARCH`](#sec_audit_arch), [`LINUX_NR_READ`](#linux_nr_read), [`LINUX_NR_WRITE`](#linux_nr_write), [`LINUX_NR_RT_SIGRETURN`](#linux_nr_rt_sigreturn), [`LINUX_NR_EXIT`](#linux_nr_exit), [`SEC_AUDIT_ARCH`](#sec_audit_arch), [`LINUX_NR_READ`](#linux_nr_read), [`LINUX_NR_WRITE`](#linux_nr_write), [`LINUX_NR_RT_SIGRETURN`](#linux_nr_rt_sigreturn), [`LINUX_NR_EXIT`](#linux_nr_exit), [`LINUX_ERRNO_MAX`](#linux_errno_max), [`LINUX_TASK_COMM_LEN`](#linux_task_comm_len), [`SOCK_FPROG_SIZE`](#sock_fprog_size), [`SOCK_FPROG_FILTER_OFF`](#sock_fprog_filter_off), [`ERR_ENOMEM`](#err_enomem), [`ERR_EACCES`](#err_eacces), [`ERR_EINVAL`](#err_einval), [`ERR_ENOSYS`](#err_enosys), [`ERR_EOPNOTSUPP`](#err_eopnotsupp), [`SEC_STRICT_LEN`](#sec_strict_len)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ref
    <<type_alias>> ref
    class sec_filter
    <<struct>> sec_filter
    class sec_args_t
    <<struct>> sec_args_t
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_proc_sec_c__proc_sec_inherit(["proc_sec_inherit"])
    n_kernel_proc_sec_c__proc_sec_release(["proc_sec_release"])
    n_kernel_proc_sec_c__proc_sec_args(["proc_sec_args"])
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_headers_pledge_h__pledge_inherit["pledge.pledge_inherit"]
    n_headers_pledge_h__pledge_release["pledge.pledge_release"]
    n_kernel_proc_sec_c__proc_sec_exec(["proc_sec_exec"])
    n_headers_pledge_h__pledge_exec["pledge.pledge_exec"]
    n_headers_sched_h__proc_group_of["sched.proc_group_of"]
    n_kernel_proc_sec_c__proc_sec_filter(["proc_sec_filter"])
    n_headers_sched_h__syscall_frame_current["sched.syscall_frame_current"]
    n_headers_seccomp_bpf_h__sbpf_action_rank["seccomp_bpf.sbpf_action_rank"]
    n_headers_seccomp_bpf_h__sbpf_run["seccomp_bpf.sbpf_run"]
    n_kernel_proc_sec_c__proc_sec_prctl(["proc_sec_prctl"])
    n_headers_sanitize_h__SANITIZE_RANGE["sanitize.SANITIZE_RANGE"]
    n_headers_sched_h__proc_get["sched.proc_get"]
    n_kernel_proc_sec_c__proc_sec_seccomp(["proc_sec_seccomp"])
    n_kernel_proc_sec_c__proc_sec_inherit --> n_kernel_proc_sec_c__proc_sec_release
    n_kernel_proc_sec_c__proc_sec_args -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_proc_sec_c__proc_sec_args -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_proc_sec_c__proc_sec_inherit -.-> n_headers_pledge_h__pledge_inherit
    n_kernel_proc_sec_c__proc_sec_release -.-> n_headers_pledge_h__pledge_release
    n_kernel_proc_sec_c__proc_sec_exec -.-> n_headers_pledge_h__pledge_exec
    n_kernel_proc_sec_c__proc_sec_exec -.-> n_headers_sched_h__proc_group_of
    n_kernel_proc_sec_c__proc_sec_filter -.-> n_headers_sched_h__syscall_frame_current
    n_kernel_proc_sec_c__proc_sec_filter -.-> n_headers_seccomp_bpf_h__sbpf_action_rank
    n_kernel_proc_sec_c__proc_sec_filter -.-> n_headers_seccomp_bpf_h__sbpf_run
    n_kernel_proc_sec_c__proc_sec_prctl -.-> n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_proc_sec_c__proc_sec_prctl -.-> n_headers_sched_h__proc_get
    n_kernel_proc_sec_c__proc_sec_seccomp -.-> n_headers_sanitize_h__SANITIZE_RANGE
```

## Structs

<a id="sec_filter"></a>

### `sec_filter`

`struct` | [kernel/proc_sec.c:63](../../kernel/proc_sec.c#L63)

```c
typedef struct sec_filter
```

---

<a id="sec_args_t"></a>

### `sec_args_t`

`struct` | [kernel/proc_sec.c:80](../../kernel/proc_sec.c#L80)

```c
typedef struct
```

argv of the running image, shared by the processes forked from it.

---

## Type Aliases

<a id="ref"></a>

### `ref`

`type_alias` | [kernel/proc_sec.c:62](../../kernel/proc_sec.c#L62)

```c
typedef struct sec_filter { int ref;
```

define ERR_ENOMEM  (-12) define ERR_EACCES  (-13) define ERR_EINVAL  (-22) define ERR_ENOSYS  (-38) define ERR_EOPNOTSUPP (-95)

---

## Functions

<a id="proc_sec_set_args"></a>

### `proc_sec_set_args`

`function` | [kernel/proc_sec.c:135](../../kernel/proc_sec.c#L135)

```c
void proc_sec_set_args(int pid, int argc, char *const *argv)
```

Keep a copy of a new image's argv (kernel strings).

Without memory for it the process runs and its cmdline reads empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char *const *` |  |  |

> **Inherited:** Documentation from [`proc_sec_set_args`](#proc_sec_set_args) (headers/proc_sec.h:34).

---

<a id="proc_sec_args"></a>

### `proc_sec_args`

`function` | [kernel/proc_sec.c:157](../../kernel/proc_sec.c#L157)

```c
unsigned proc_sec_args(int pid, char *out, unsigned cap)
```

Copy pid's argv, each string NUL-terminated, into out; the length.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `unsigned` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`proc_sec_args`](#proc_sec_args) (headers/proc_sec.h:36).

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="proc_sec_inherit"></a>

### `proc_sec_inherit`

`function` | [kernel/proc_sec.c:170](../../kernel/proc_sec.c#L170)

```c
void proc_sec_inherit(int child, int parent)
```

Lifecycle (callers hold sched_lock where noted in sched.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `child` | `int` |  |  |
| `parent` | `int` |  |  |

> **Inherited:** Documentation from [`proc_sec_inherit`](#proc_sec_inherit) (headers/proc_sec.h:23).

*Calls:* [`pledge_inherit`](headers.pledge.h.md#pledge_inherit), [`proc_sec_release`](#proc_sec_release)

---

<a id="proc_sec_release"></a>

### `proc_sec_release`

`function` | [kernel/proc_sec.c:187](../../kernel/proc_sec.c#L187)

```c
void proc_sec_release(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Calls:* [`pledge_release`](headers.pledge.h.md#pledge_release)

*Called by:* [`proc_sec_inherit`](#proc_sec_inherit)

---

<a id="proc_sec_exec"></a>

### `proc_sec_exec`

`function` | [kernel/proc_sec.c:204](../../kernel/proc_sec.c#L204)

```c
void proc_sec_exec(int pid)
```

execve keeps the filters and no_new_privs (Linux) and makes the fresh image dumpable again.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Calls:* [`pledge_exec`](headers.pledge.h.md#pledge_exec), [`proc_group_of`](headers.sched.h.md#proc_group_of)

---

<a id="proc_sec_set_exe"></a>

### `proc_sec_set_exe`

`function` | [kernel/proc_sec.c:210](../../kernel/proc_sec.c#L210)

```c
void proc_sec_set_exe(int pid, const char *resolved)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `resolved` | `char *` |  |  |

---

<a id="proc_sec_exe"></a>

### `proc_sec_exe`

`function` `const` | [kernel/proc_sec.c:216](../../kernel/proc_sec.c#L216)

```c
const char *proc_sec_exe(int pid)
```

Resolved image path of pid ("" when unknown).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`proc_sec_exe`](#proc_sec_exe) (headers/proc_sec.h:28).

---

<a id="seccomp_deny_one"></a>

### `seccomp_deny_one`

`function` | [kernel/proc_sec.c:228](../../kernel/proc_sec.c#L228)

```c
int seccomp_deny_one(int pid, int n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

---

<a id="seccomp_allow_one"></a>

### `seccomp_allow_one`

`function` | [kernel/proc_sec.c:237](../../kernel/proc_sec.c#L237)

```c
int seccomp_allow_one(int pid, int n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

---

<a id="seccomp_deny_all"></a>

### `seccomp_deny_all`

`function` | [kernel/proc_sec.c:246](../../kernel/proc_sec.c#L246)

```c
int seccomp_deny_all(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="seccomp_denied"></a>

### `seccomp_denied`

`function` | [kernel/proc_sec.c:252](../../kernel/proc_sec.c#L252)

```c
int seccomp_denied(int pid, int n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

---

<a id="seccomp_mask_word"></a>

### `seccomp_mask_word`

`function` | [kernel/proc_sec.c:260](../../kernel/proc_sec.c#L260)

```c
unsigned long seccomp_mask_word(int pid, int word)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `word` | `int` |  |  |

**Returns:** `unsigned long`

---

<a id="proc_sec_filter"></a>

### `proc_sec_filter`

`function` | [kernel/proc_sec.c:272](../../kernel/proc_sec.c#L272)

```c
int proc_sec_filter(long n, long a1, long a2, long a3, long a4, long a5, long a6, long *ret)
```

Run the caller's filters for syscall n.

Returns 1 and stores the value the syscall must answer in *ret when a filter decided it (ERRNO, TRACE, USER_NOTIF); kills the caller for KILL and TRAP; returns 0 to let the syscall run.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `long` |  |  |
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |
| `ret` | `long *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`proc_sec_filter`](#proc_sec_filter) (headers/proc_sec.h:42).

*Calls:* [`syscall_frame_current`](headers.sched.h.md#syscall_frame_current), [`sbpf_action_rank`](headers.seccomp_bpf.h.md#sbpf_action_rank), [`sbpf_run`](headers.seccomp_bpf.h.md#sbpf_run)

---

<a id="proc_sec_prctl"></a>

### `proc_sec_prctl`

`function` | [kernel/proc_sec.c:371](../../kernel/proc_sec.c#L371)

```c
long proc_sec_prctl(long option, long a2, long a3, long a4, long a5)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `option` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |

**Returns:** `long`

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`proc_get`](headers.sched.h.md#proc_get)

---

<a id="proc_sec_seccomp"></a>

### `proc_sec_seccomp`

`function` | [kernel/proc_sec.c:426](../../kernel/proc_sec.c#L426)

```c
long proc_sec_seccomp(long op, long flags, long uargs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `op` | `long` |  |  |
| `flags` | `long` |  |  |
| `uargs` | `long` |  |  |

**Returns:** `long`

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range)

---

## Macros

<a id="linux_pr_get_dumpable"></a>

### `LINUX_PR_GET_DUMPABLE`

`macro` | [kernel/proc_sec.c:19](../../kernel/proc_sec.c#L19)

```c
#define LINUX_PR_GET_DUMPABLE
```

---

<a id="linux_pr_set_dumpable"></a>

### `LINUX_PR_SET_DUMPABLE`

`macro` | [kernel/proc_sec.c:20](../../kernel/proc_sec.c#L20)

```c
#define LINUX_PR_SET_DUMPABLE
```

---

<a id="linux_pr_set_name"></a>

### `LINUX_PR_SET_NAME`

`macro` | [kernel/proc_sec.c:21](../../kernel/proc_sec.c#L21)

```c
#define LINUX_PR_SET_NAME
```

---

<a id="linux_pr_get_name"></a>

### `LINUX_PR_GET_NAME`

`macro` | [kernel/proc_sec.c:22](../../kernel/proc_sec.c#L22)

```c
#define LINUX_PR_GET_NAME
```

---

<a id="linux_pr_get_seccomp"></a>

### `LINUX_PR_GET_SECCOMP`

`macro` | [kernel/proc_sec.c:23](../../kernel/proc_sec.c#L23)

```c
#define LINUX_PR_GET_SECCOMP
```

---

<a id="linux_pr_set_seccomp"></a>

### `LINUX_PR_SET_SECCOMP`

`macro` | [kernel/proc_sec.c:24](../../kernel/proc_sec.c#L24)

```c
#define LINUX_PR_SET_SECCOMP
```

---

<a id="linux_pr_set_no_new_privs"></a>

### `LINUX_PR_SET_NO_NEW_PRIVS`

`macro` | [kernel/proc_sec.c:25](../../kernel/proc_sec.c#L25)

```c
#define LINUX_PR_SET_NO_NEW_PRIVS
```

---

<a id="linux_pr_get_no_new_privs"></a>

### `LINUX_PR_GET_NO_NEW_PRIVS`

`macro` | [kernel/proc_sec.c:26](../../kernel/proc_sec.c#L26)

```c
#define LINUX_PR_GET_NO_NEW_PRIVS
```

---

<a id="linux_seccomp_mode_disabled"></a>

### `LINUX_SECCOMP_MODE_DISABLED`

`macro` | [kernel/proc_sec.c:27](../../kernel/proc_sec.c#L27)

```c
#define LINUX_SECCOMP_MODE_DISABLED
```

---

<a id="linux_seccomp_mode_strict"></a>

### `LINUX_SECCOMP_MODE_STRICT`

`macro` | [kernel/proc_sec.c:28](../../kernel/proc_sec.c#L28)

```c
#define LINUX_SECCOMP_MODE_STRICT
```

---

<a id="linux_seccomp_mode_filter"></a>

### `LINUX_SECCOMP_MODE_FILTER`

`macro` | [kernel/proc_sec.c:29](../../kernel/proc_sec.c#L29)

```c
#define LINUX_SECCOMP_MODE_FILTER
```

---

<a id="linux_seccomp_set_mode_strict"></a>

### `LINUX_SECCOMP_SET_MODE_STRICT`

`macro` | [kernel/proc_sec.c:30](../../kernel/proc_sec.c#L30)

```c
#define LINUX_SECCOMP_SET_MODE_STRICT
```

---

<a id="linux_seccomp_set_mode_filter"></a>

### `LINUX_SECCOMP_SET_MODE_FILTER`

`macro` | [kernel/proc_sec.c:31](../../kernel/proc_sec.c#L31)

```c
#define LINUX_SECCOMP_SET_MODE_FILTER
```

---

<a id="linux_seccomp_get_action_avail"></a>

### `LINUX_SECCOMP_GET_ACTION_AVAIL`

`macro` | [kernel/proc_sec.c:32](../../kernel/proc_sec.c#L32)

```c
#define LINUX_SECCOMP_GET_ACTION_AVAIL
```

---

<a id="sec_audit_arch"></a>

### `SEC_AUDIT_ARCH`

`macro` | [kernel/proc_sec.c:36](../../kernel/proc_sec.c#L36)

```c
#define SEC_AUDIT_ARCH
```

---

<a id="sec_audit_arch"></a>

### `SEC_AUDIT_ARCH`

`macro` | [kernel/proc_sec.c:38](../../kernel/proc_sec.c#L38)

```c
#define SEC_AUDIT_ARCH
```

---

<a id="linux_nr_read"></a>

### `LINUX_NR_READ`

`macro` | [kernel/proc_sec.c:40](../../kernel/proc_sec.c#L40)

```c
#define LINUX_NR_READ
```

---

<a id="linux_nr_write"></a>

### `LINUX_NR_WRITE`

`macro` | [kernel/proc_sec.c:41](../../kernel/proc_sec.c#L41)

```c
#define LINUX_NR_WRITE
```

---

<a id="linux_nr_rt_sigreturn"></a>

### `LINUX_NR_RT_SIGRETURN`

`macro` | [kernel/proc_sec.c:42](../../kernel/proc_sec.c#L42)

```c
#define LINUX_NR_RT_SIGRETURN
```

---

<a id="linux_nr_exit"></a>

### `LINUX_NR_EXIT`

`macro` | [kernel/proc_sec.c:43](../../kernel/proc_sec.c#L43)

```c
#define LINUX_NR_EXIT
```

---

<a id="sec_audit_arch"></a>

### `SEC_AUDIT_ARCH`

`macro` | [kernel/proc_sec.c:45](../../kernel/proc_sec.c#L45)

```c
#define SEC_AUDIT_ARCH
```

---

<a id="linux_nr_read"></a>

### `LINUX_NR_READ`

`macro` | [kernel/proc_sec.c:46](../../kernel/proc_sec.c#L46)

```c
#define LINUX_NR_READ
```

---

<a id="linux_nr_write"></a>

### `LINUX_NR_WRITE`

`macro` | [kernel/proc_sec.c:47](../../kernel/proc_sec.c#L47)

```c
#define LINUX_NR_WRITE
```

---

<a id="linux_nr_rt_sigreturn"></a>

### `LINUX_NR_RT_SIGRETURN`

`macro` | [kernel/proc_sec.c:48](../../kernel/proc_sec.c#L48)

```c
#define LINUX_NR_RT_SIGRETURN
```

---

<a id="linux_nr_exit"></a>

### `LINUX_NR_EXIT`

`macro` | [kernel/proc_sec.c:49](../../kernel/proc_sec.c#L49)

```c
#define LINUX_NR_EXIT
```

---

<a id="linux_errno_max"></a>

### `LINUX_ERRNO_MAX`

`macro` | [kernel/proc_sec.c:51](../../kernel/proc_sec.c#L51)

```c
#define LINUX_ERRNO_MAX
```

---

<a id="linux_task_comm_len"></a>

### `LINUX_TASK_COMM_LEN`

`macro` | [kernel/proc_sec.c:52](../../kernel/proc_sec.c#L52)

```c
#define LINUX_TASK_COMM_LEN
```

---

<a id="sock_fprog_size"></a>

### `SOCK_FPROG_SIZE`

`macro` | [kernel/proc_sec.c:54](../../kernel/proc_sec.c#L54)

```c
#define SOCK_FPROG_SIZE
```

struct sock_fprog: u16 len, 6 bytes padding, struct sock_filter *.

---

<a id="sock_fprog_filter_off"></a>

### `SOCK_FPROG_FILTER_OFF`

`macro` | [kernel/proc_sec.c:55](../../kernel/proc_sec.c#L55)

```c
#define SOCK_FPROG_FILTER_OFF
```

---

<a id="err_enomem"></a>

### `ERR_ENOMEM`

`macro` | [kernel/proc_sec.c:57](../../kernel/proc_sec.c#L57)

```c
#define ERR_ENOMEM
```

---

<a id="err_eacces"></a>

### `ERR_EACCES`

`macro` | [kernel/proc_sec.c:58](../../kernel/proc_sec.c#L58)

```c
#define ERR_EACCES
```

---

<a id="err_einval"></a>

### `ERR_EINVAL`

`macro` | [kernel/proc_sec.c:59](../../kernel/proc_sec.c#L59)

```c
#define ERR_EINVAL
```

---

<a id="err_enosys"></a>

### `ERR_ENOSYS`

`macro` | [kernel/proc_sec.c:60](../../kernel/proc_sec.c#L60)

```c
#define ERR_ENOSYS
```

---

<a id="err_eopnotsupp"></a>

### `ERR_EOPNOTSUPP`

`macro` | [kernel/proc_sec.c:61](../../kernel/proc_sec.c#L61)

```c
#define ERR_EOPNOTSUPP
```

---

<a id="sec_strict_len"></a>

### `SEC_STRICT_LEN`

`macro` | [kernel/proc_sec.c:100](../../kernel/proc_sec.c#L100)

```c
#define SEC_STRICT_LEN
```

---

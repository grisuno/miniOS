# `kernel/signal.c`

> Source: [kernel/signal.c:1](../../kernel/signal.c#L1) | language `c` | coverage 63.6% | [API index](../index.md)

Docstring: signal.c -- per-process signal state and Linux ABI delivery.

## Contents

- **Structs:** [`sig_shared`](#sig_shared), [`sigstate`](#sigstate)
- **Type Aliases:** [`refcount`](#refcount)
- **Functions:** [`sigstate_release`](#sigstate_release), [`sigstate_fork`](#sigstate_fork), [`sigstate_share`](#sigstate_share), [`sigstate_exec`](#sigstate_exec), [`signal_send`](#signal_send), [`signal_send_pgrp`](#signal_send_pgrp), [`signal_pending_locked`](#signal_pending_locked), [`signal_pending_current`](#signal_pending_current), [`sys_linux_sigaltstack`](#sys_linux_sigaltstack), [`signal_deliver_at_return`](#signal_deliver_at_return), [`sys_linux_sigaction`](#sys_linux_sigaction), [`sys_linux_sigprocmask`](#sys_linux_sigprocmask), [`signal_blocked_set`](#signal_blocked_set), [`sys_linux_sigreturn`](#sys_linux_sigreturn)
- **Macros:** [`SIGSTATE_EFAULT`](#sigstate_efault), [`SIGSTATE_EINVAL`](#sigstate_einval), [`SIGSTATE_ESRCH`](#sigstate_esrch), [`SIGSTATE_ENOMEM`](#sigstate_enomem)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class refcount
    <<type_alias>> refcount
    class sig_shared
    <<struct>> sig_shared
    class sigstate
    <<struct>> sigstate
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_signal_c__signal_send_pgrp(["signal_send_pgrp"])
    n_kernel_signal_c__signal_send(["signal_send"])
    n_kernel_signal_c__signal_pending_current(["signal_pending_current"])
    n_kernel_signal_c__signal_pending_locked(["signal_pending_locked"])
    n_headers_ksignal_h__signal_bit["ksignal.signal_bit"]
    n_headers_ksignal_h__signal_default_action["ksignal.signal_default_action"]
    n_headers_sched_h__do_kill_code["sched.do_kill_code"]
    n_headers_sched_h__io_event_post["sched.io_event_post"]
    n_headers_sched_h__proc_get["sched.proc_get"]
    n_headers_sched_h__signal_notify_locked["sched.signal_notify_locked"]
    n_headers_sched_h__wake_child_waiters_locked["sched.wake_child_waiters_locked"]
    n_headers_spinlock_h__spin_lock["spinlock.spin_lock"]
    n_headers_spinlock_h__spin_unlock["spinlock.spin_unlock"]
    n_headers_ksignal_h__signal_next_pending["ksignal.signal_next_pending"]
    n_kernel_signal_c__sys_linux_sigaltstack(["sys_linux_sigaltstack"])
    n_kernel_signal_c__signal_deliver_at_return(["signal_deliver_at_return"])
    n_headers_ksignal_h__signal_handler_mask["ksignal.signal_handler_mask"]
    n_kernel_signal_c__signal_send_pgrp --> n_kernel_signal_c__signal_send
    n_kernel_signal_c__signal_pending_current --> n_kernel_signal_c__signal_pending_locked
    n_kernel_signal_c__signal_send -.-> n_headers_ksignal_h__signal_bit
    n_kernel_signal_c__signal_send -.-> n_headers_ksignal_h__signal_default_action
    n_kernel_signal_c__signal_send -.-> n_headers_sched_h__do_kill_code
    n_kernel_signal_c__signal_send -.-> n_headers_sched_h__io_event_post
    n_kernel_signal_c__signal_send -.-> n_headers_sched_h__proc_get
    n_kernel_signal_c__signal_send -.-> n_headers_sched_h__signal_notify_locked
    n_kernel_signal_c__signal_send -.-> n_headers_sched_h__wake_child_waiters_locked
    n_kernel_signal_c__signal_send -.-> n_headers_spinlock_h__spin_lock
    n_kernel_signal_c__signal_send -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_signal_c__signal_send_pgrp -.-> n_headers_spinlock_h__spin_lock
    n_kernel_signal_c__signal_send_pgrp -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_signal_c__signal_pending_locked -.-> n_headers_ksignal_h__signal_default_action
    n_kernel_signal_c__signal_pending_locked -.-> n_headers_ksignal_h__signal_next_pending
    n_kernel_signal_c__signal_pending_current -.-> n_headers_sched_h__proc_get
    n_kernel_signal_c__signal_pending_current -.-> n_headers_spinlock_h__spin_lock
    n_kernel_signal_c__signal_pending_current -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_signal_c__sys_linux_sigaltstack -.-> n_headers_sched_h__proc_get
    n_kernel_signal_c__sys_linux_sigaltstack -.-> n_headers_spinlock_h__spin_lock
    n_kernel_signal_c__sys_linux_sigaltstack -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_signal_c__signal_deliver_at_return -.-> n_headers_ksignal_h__signal_default_action
    n_kernel_signal_c__signal_deliver_at_return -.-> n_headers_ksignal_h__signal_handler_mask
    n_kernel_signal_c__signal_deliver_at_return -.-> n_headers_ksignal_h__signal_next_pending
```

## Structs

<a id="sig_shared"></a>

### `sig_shared`

`struct` | [kernel/signal.c:25](../../kernel/signal.c#L25)

```c
typedef struct sig_shared
```

---

<a id="sigstate"></a>

### `sigstate`

`struct` | [kernel/signal.c:33](../../kernel/signal.c#L33)

```c
struct sigstate
```

---

## Type Aliases

<a id="refcount"></a>

### `refcount`

`type_alias` | [kernel/signal.c:24](../../kernel/signal.c#L24)

```c
typedef struct sig_shared { int refcount;
```

include "kernel.h" include "sched.h" include "ksignal.h" include "sanitize.h"

---

## Functions

<a id="sigstate_release"></a>

### `sigstate_release`

`function` | [kernel/signal.c:71](../../kernel/signal.c#L71)

```c
void sigstate_release(struct sigstate *st)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `struct sigstate *` |  |  |

---

<a id="sigstate_fork"></a>

### `sigstate_fork`

`function` | [kernel/signal.c:78](../../kernel/signal.c#L78)

```c
struct sigstate *sigstate_fork(struct sigstate *parent)
```

Fork: pending, blocked and every action copied, no sharing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `struct sigstate *` |  |  |

**Returns:** `sigstate *`

---

<a id="sigstate_share"></a>

### `sigstate_share`

`function` | [kernel/signal.c:98](../../kernel/signal.c#L98)

```c
struct sigstate *sigstate_share(struct sigstate *parent)
```

CLONE_SIGHAND thread: the action table is shared, pending and blocked start as the creator's copy and diverge per thread.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `struct sigstate *` |  |  |

**Returns:** `sigstate *`

---

<a id="sigstate_exec"></a>

### `sigstate_exec`

`function` | [kernel/signal.c:113](../../kernel/signal.c#L113)

```c
void sigstate_exec(struct sigstate *st)
```

execve: handled dispositions reset to default, ignored ones stay ignored; the blocked mask and pending set survive (POSIX/Linux).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `struct sigstate *` |  |  |

---

<a id="signal_send"></a>

### `signal_send`

`function` | [kernel/signal.c:180](../../kernel/signal.c#L180)

```c
int signal_send(int pid, int sig)
```

Send sig to pid.

Returns 0, or a negative errno. A signal with a user handler is queued and delivered on the target's next syscall return; a default terminating signal ends the target now; ignored and stop/continue defaults are no-ops (job control is a later slice).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `sig` | `int` |  |  |

**Returns:** `int`

*Calls:* [`signal_bit`](headers.ksignal.h.md#signal_bit), [`signal_default_action`](headers.ksignal.h.md#signal_default_action), [`do_kill_code`](headers.sched.h.md#do_kill_code), [`io_event_post`](headers.sched.h.md#io_event_post), [`proc_get`](headers.sched.h.md#proc_get), [`signal_notify_locked`](headers.sched.h.md#signal_notify_locked), [`wake_child_waiters_locked`](headers.sched.h.md#wake_child_waiters_locked), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock)

*Called by:* [`signal_send_pgrp`](#signal_send_pgrp)

---

<a id="signal_send_pgrp"></a>

### `signal_send_pgrp`

`function` | [kernel/signal.c:233](../../kernel/signal.c#L233)

```c
int signal_send_pgrp(int pgid, int sig)
```

Send sig to every live member of process group pgid (kill(-pgid)).

Group 0 names the pid-0 shell's descendants; pid 0 itself runs kernel code and is never signalable, so it is skipped. Members are collected under sched_lock and signalled one by one, since signal_send takes the lock itself.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pgid` | `int` |  |  |
| `sig` | `int` |  |  |

**Returns:** `int`

*Calls:* [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`signal_send`](#signal_send)

---

<a id="signal_pending_locked"></a>

### `signal_pending_locked`

`function` | [kernel/signal.c:254](../../kernel/signal.c#L254)

```c
int signal_pending_locked(const proc_t *cur)
```

The signal a blocking syscall should return -EINTR for: the lowest pending, unblocked one that will have an effect (a user handler, or a default terminate/stop).

A default-ignored pending signal (SIGCHLD) is consumed at the syscall return without interrupting the wait.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cur` | `proc_t *` |  |  |

**Returns:** `int`

*Calls:* [`signal_default_action`](headers.ksignal.h.md#signal_default_action), [`signal_next_pending`](headers.ksignal.h.md#signal_next_pending)

*Called by:* [`signal_pending_current`](#signal_pending_current)

---

<a id="signal_pending_current"></a>

### `signal_pending_current`

`function` | [kernel/signal.c:266](../../kernel/signal.c#L266)

```c
int signal_pending_current(void)
```

**Returns:** `int`

*Calls:* [`proc_get`](headers.sched.h.md#proc_get), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`signal_pending_locked`](#signal_pending_locked)

---

<a id="sys_linux_sigaltstack"></a>

### `sys_linux_sigaltstack`

`function` | [kernel/signal.c:286](../../kernel/signal.c#L286)

```c
long sys_linux_sigaltstack(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: sigaltstack(131): query or replace one thread's alternate signal stack enforcing SS_DISABLE, size and SS_ONSTACK rules.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`proc_get`](headers.sched.h.md#proc_get), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock)

---

<a id="signal_deliver_at_return"></a>

### `signal_deliver_at_return`

`function` | [kernel/signal.c:412](../../kernel/signal.c#L412)

```c
void signal_deliver_at_return(void)
```

Deliver one pending signal to the caller before it returns to ring 3.

Called from ksyscall; does nothing outside a ring-3 syscall or when nothing is pending and unblocked.

*Calls:* [`signal_default_action`](headers.ksignal.h.md#signal_default_action), [`signal_handler_mask`](headers.ksignal.h.md#signal_handler_mask), [`signal_next_pending`](headers.ksignal.h.md#signal_next_pending), [`signal_set_del`](headers.ksignal.h.md#signal_set_del), [`proc_get`](headers.sched.h.md#proc_get), [`syscall_frame_current`](headers.sched.h.md#syscall_frame_current), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock)

---

<a id="sys_linux_sigaction"></a>

### `sys_linux_sigaction`

`function` | [kernel/signal.c:460](../../kernel/signal.c#L460)

```c
long sys_linux_sigaction(long a1, long a2, long a3, long a4, long a5, long a6)
```

rt_sigaction (13): install or read one disposition. sigsetsize must be 8 (one 64-bit word).

A user handler requires SA_RESTORER and a restorer inside the user window: MiniOS has no vDSO trampoline.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`signal_set_normalize`](headers.ksignal.h.md#signal_set_normalize), [`proc_get`](headers.sched.h.md#proc_get), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock)

---

<a id="sys_linux_sigprocmask"></a>

### `sys_linux_sigprocmask`

`function` | [kernel/signal.c:506](../../kernel/signal.c#L506)

```c
long sys_linux_sigprocmask(long a1, long a2, long a3, long a4, long a5, long a6)
```

rt_sigprocmask (14): how is BLOCK/UNBLOCK/SETMASK over the caller's blocked set; KILL and STOP never block. sigsetsize must be 8.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`signal_set_normalize`](headers.ksignal.h.md#signal_set_normalize), [`proc_get`](headers.sched.h.md#proc_get), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock)

---

<a id="signal_blocked_set"></a>

### `signal_blocked_set`

`function` | [kernel/signal.c:538](../../kernel/signal.c#L538)

```c
int signal_blocked_set(uint64_t mask, uint64_t *oldmask)
```

Docstring: Replace the caller's blocked signal mask atomically for ppoll/epoll_pwait; returns the previous mask through oldmask.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mask` | `uint64_t` |  |  |
| `oldmask` | `uint64_t *` |  |  |

**Returns:** `int`

*Calls:* [`signal_set_normalize`](headers.ksignal.h.md#signal_set_normalize), [`proc_get`](headers.sched.h.md#proc_get), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock)

---

<a id="sys_linux_sigreturn"></a>

### `sys_linux_sigreturn`

`function` | [kernel/signal.c:562](../../kernel/signal.c#L562)

```c
long sys_linux_sigreturn(long a1, long a2, long a3, long a4, long a5, long a6)
```

rt_sigreturn (15): the restorer calls it with rsp just past the pretcode word, so the frame starts at rsp - 8.

Restores the saved registers, rflags, blocked mask and stack pointer; the saved rax is this syscall's return value, so the asm exit puts it back in rax. A frame with an unrunnable rip or rsp is a forced SIGSEGV, like Linux. rcx and r11 are not restorable (the syscall ABI clobbers them); the FPU image is restored from the frame's own fxsave slot after validating MXCSR.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`arch_fpu_restore`](headers.arch.x86.cpu_ops.h.md#arch_fpu_restore), [`signal_rflags_restore`](headers.ksignal.h.md#signal_rflags_restore), [`signal_set_normalize`](headers.ksignal.h.md#signal_set_normalize), [`proc_get`](headers.sched.h.md#proc_get), [`syscall_frame_current`](headers.sched.h.md#syscall_frame_current)

---

## Macros

<a id="sigstate_efault"></a>

### `SIGSTATE_EFAULT`

`macro` | [kernel/signal.c:40](../../kernel/signal.c#L40)

```c
#define SIGSTATE_EFAULT
```

---

<a id="sigstate_einval"></a>

### `SIGSTATE_EINVAL`

`macro` | [kernel/signal.c:41](../../kernel/signal.c#L41)

```c
#define SIGSTATE_EINVAL
```

---

<a id="sigstate_esrch"></a>

### `SIGSTATE_ESRCH`

`macro` | [kernel/signal.c:42](../../kernel/signal.c#L42)

```c
#define SIGSTATE_ESRCH
```

---

<a id="sigstate_enomem"></a>

### `SIGSTATE_ENOMEM`

`macro` | [kernel/signal.c:43](../../kernel/signal.c#L43)

```c
#define SIGSTATE_ENOMEM
```

---

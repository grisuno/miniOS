# `kernel/syscalls_proc.c`

> Source: [kernel/syscalls_proc.c:1](../../kernel/syscalls_proc.c#L1) | language `c` | coverage 28.9% | [API index](../index.md)

syscalls_proc.c - Process-management syscall handlers.

## Contents

- **Functions:** [`state`](#state), [`sys_minios_clone`](#sys_minios_clone), [`sys_minios_thread_spawn`](#sys_minios_thread_spawn), [`sys_minios_seccomp`](#sys_minios_seccomp), [`sys_minios_nice`](#sys_minios_nice), [`sys_linux_yield`](#sys_linux_yield), [`sys_linux_getpid`](#sys_linux_getpid), [`sys_linux_getppid`](#sys_linux_getppid), [`sys_linux_clone`](#sys_linux_clone), [`sys_linux_fork`](#sys_linux_fork), [`sys_linux_vfork`](#sys_linux_vfork), [`sys_linux_execve`](#sys_linux_execve), [`sys_linux_exit`](#sys_linux_exit), [`kill`](#kill), [`sys_linux_wait4`](#sys_linux_wait4), [`sys_linux_getrusage`](#sys_linux_getrusage), [`sys_linux_waitid`](#sys_linux_waitid), [`linux_signal_fatal`](#linux_signal_fatal), [`sig`](#sig), [`sys_linux_setpgid`](#sys_linux_setpgid), [`sys_linux_getpgrp`](#sys_linux_getpgrp), [`sys_linux_getpgid`](#sys_linux_getpgid), [`sys_linux_setsid`](#sys_linux_setsid), [`sys_linux_getsid`](#sys_linux_getsid), [`sys_linux_gettid`](#sys_linux_gettid)
- **Macros:** [`LINUX_WNOHANG`](#linux_wnohang), [`LINUX_SIGKILL`](#linux_sigkill), [`LINUX_STATUS_SHIFT`](#linux_status_shift), [`LINUX_STATUS_CODE`](#linux_status_code), [`LINUX_ECHILD`](#linux_echild), [`LINUX_EINVAL`](#linux_einval), [`LINUX_ESRCH`](#linux_esrch), [`LINUX_RUSAGE_BYTES`](#linux_rusage_bytes), [`LINUX_RUSAGE_WORDS`](#linux_rusage_words), [`LINUX_SIGINFO_BYTES`](#linux_siginfo_bytes), [`LINUX_TICK_HZ`](#linux_tick_hz), [`LINUX_SIGCHLD_NR`](#linux_sigchld_nr)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_syscalls_proc_c__sys_minios_clone(["sys_minios_clone"])
    n_headers_sched_h__do_clone["sched.do_clone"]
    n_kernel_syscalls_proc_c__sys_minios_thread_spawn(["sys_minios_thread_spawn"])
    n_headers_sched_h__do_thread_spawn["sched.do_thread_spawn"]
    n_kernel_syscalls_proc_c__sys_minios_seccomp(["sys_minios_seccomp"])
    n_headers_sched_h__seccomp_allow_one["sched.seccomp_allow_one"]
    n_headers_sched_h__seccomp_deny_all["sched.seccomp_deny_all"]
    n_headers_sched_h__seccomp_deny_one["sched.seccomp_deny_one"]
    n_kernel_syscalls_proc_c__sys_linux_yield(["sys_linux_yield"])
    n_headers_sched_h__yield["sched.yield"]
    n_kernel_syscalls_proc_c__sys_linux_getpid(["sys_linux_getpid"])
    n_headers_sched_h__proc_get["sched.proc_get"]
    n_kernel_syscalls_proc_c__sys_linux_getppid(["sys_linux_getppid"])
    n_kernel_syscalls_proc_c__sys_linux_clone(["sys_linux_clone"])
    n_headers_sched_h__do_linux_clone["sched.do_linux_clone"]
    n_kernel_syscalls_proc_c__sys_linux_fork(["sys_linux_fork"])
    n_headers_sched_h__do_fork["sched.do_fork"]
    n_kernel_syscalls_proc_c__sys_linux_execve(["sys_linux_execve"])
    n_headers_pledge_h__unveil_check["pledge.unveil_check"]
    n_headers_proc_sec_h__proc_sec_exe["proc_sec.proc_sec_exe"]
    n_headers_sanitize_h__SANITIZE_STR["sanitize.SANITIZE_STR"]
    n_headers_sched_h__do_execve["sched.do_execve"]
    n_kernel_syscalls_proc_c__sys_linux_exit(["sys_linux_exit"])
    n_headers_syscalls_proc_h__do_proc_exit["syscalls_proc.do_proc_exit"]
    n_kernel_syscalls_proc_c__sys_linux_wait4(["sys_linux_wait4"])
    n_headers_sched_h__do_waitpid_linux["sched.do_waitpid_linux"]
    n_kernel_syscalls_proc_c__sys_linux_getrusage(["sys_linux_getrusage"])
    n_kernel_syscalls_proc_c__sys_linux_waitid(["sys_linux_waitid"])
    n_headers_sched_h__do_waitid_linux["sched.do_waitid_linux"]
    n_kernel_syscalls_proc_c__sig(["sig"])
    n_headers_sched_h__do_getpgid["sched.do_getpgid"]
    n_headers_sched_h__signal_send["sched.signal_send"]
    n_headers_sched_h__signal_send_pgrp["sched.signal_send_pgrp"]
    n_headers_syscalls_proc_h__sys_linux_kill["syscalls_proc.sys_linux_kill"]
    n_kernel_syscalls_proc_c__sys_linux_setpgid(["sys_linux_setpgid"])
    n_headers_sched_h__do_setpgid["sched.do_setpgid"]
    n_kernel_syscalls_proc_c__sys_minios_clone -.-> n_headers_sched_h__do_clone
    n_kernel_syscalls_proc_c__sys_minios_thread_spawn -.-> n_headers_sched_h__do_thread_spawn
    n_kernel_syscalls_proc_c__sys_minios_seccomp -.-> n_headers_sched_h__seccomp_allow_one
    n_kernel_syscalls_proc_c__sys_minios_seccomp -.-> n_headers_sched_h__seccomp_deny_all
    n_kernel_syscalls_proc_c__sys_minios_seccomp -.-> n_headers_sched_h__seccomp_deny_one
    n_kernel_syscalls_proc_c__sys_linux_yield -.-> n_headers_sched_h__yield
    n_kernel_syscalls_proc_c__sys_linux_getpid -.-> n_headers_sched_h__proc_get
    n_kernel_syscalls_proc_c__sys_linux_getppid -.-> n_headers_sched_h__proc_get
    n_kernel_syscalls_proc_c__sys_linux_clone -.-> n_headers_sched_h__do_linux_clone
    n_kernel_syscalls_proc_c__sys_linux_fork -.-> n_headers_sched_h__do_fork
    n_kernel_syscalls_proc_c__sys_linux_execve -.-> n_headers_pledge_h__unveil_check
    n_kernel_syscalls_proc_c__sys_linux_execve -.-> n_headers_proc_sec_h__proc_sec_exe
    n_kernel_syscalls_proc_c__sys_linux_execve -.-> n_headers_sanitize_h__SANITIZE_STR
    n_kernel_syscalls_proc_c__sys_linux_execve -.-> n_headers_sched_h__do_execve
    n_kernel_syscalls_proc_c__sys_linux_exit -.-> n_headers_syscalls_proc_h__do_proc_exit
    n_kernel_syscalls_proc_c__sys_linux_wait4 -.-> n_headers_sched_h__do_waitpid_linux
    n_kernel_syscalls_proc_c__sys_linux_getrusage -.-> n_headers_sched_h__proc_get
    n_kernel_syscalls_proc_c__sys_linux_waitid -.-> n_headers_sched_h__do_waitid_linux
    n_kernel_syscalls_proc_c__sig -.-> n_headers_sched_h__do_getpgid
    n_kernel_syscalls_proc_c__sig -.-> n_headers_sched_h__proc_get
    n_kernel_syscalls_proc_c__sig -.-> n_headers_sched_h__signal_send
    n_kernel_syscalls_proc_c__sig -.-> n_headers_sched_h__signal_send_pgrp
    n_kernel_syscalls_proc_c__sig -.-> n_headers_syscalls_proc_h__sys_linux_kill
    n_kernel_syscalls_proc_c__sys_linux_setpgid -.-> n_headers_sched_h__do_setpgid
```

## Functions

<a id="state"></a>

### `state`

`function` | [kernel/syscalls_proc.c:5](../../kernel/syscalls_proc.c#L5)

```c
* touches only scheduler state (current_pid, procs[], do_* / * seccomp_* / yield) plus the kernel-wide user_range_ok validator, so * this TU includes only kernel.h and sched.h. The dispatch tables in
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `procs` |  |  |  |
| `yield` | `do_* / * seccomp_* /` |  |  |

**Returns:** `* touches only scheduler`

---

<a id="sys_minios_clone"></a>

### `sys_minios_clone`

`function` | [kernel/syscalls_proc.c:20](../../kernel/syscalls_proc.c#L20)

```c
long sys_minios_clone(long flags, long newsp, long a3, long a4, long a5, long a6)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `long` |  |  |
| `newsp` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

*Calls:* [`do_clone`](headers.sched.h.md#do_clone)

---

<a id="sys_minios_thread_spawn"></a>

### `sys_minios_thread_spawn`

`function` | [kernel/syscalls_proc.c:26](../../kernel/syscalls_proc.c#L26)

```c
long sys_minios_thread_spawn(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`do_thread_spawn`](headers.sched.h.md#do_thread_spawn)

---

<a id="sys_minios_seccomp"></a>

### `sys_minios_seccomp`

`function` | [kernel/syscalls_proc.c:39](../../kernel/syscalls_proc.c#L39)

```c
long sys_minios_seccomp(long a1, long a2, long a3, long a4, long a5, long a6)
```

Seccomp-basic (238): a1 = op (1 deny-one, 2 allow-one, 3 deny-all), a2 = syscall number (ops 1-2).

Applies to current_pid only; the 200..343 MiniOS window is filterable, Linux numbers never are.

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

*Calls:* [`seccomp_allow_one`](headers.sched.h.md#seccomp_allow_one), [`seccomp_deny_all`](headers.sched.h.md#seccomp_deny_all), [`seccomp_deny_one`](headers.sched.h.md#seccomp_deny_one)

---

<a id="sys_minios_nice"></a>

### `sys_minios_nice`

`function` | [kernel/syscalls_proc.c:49](../../kernel/syscalls_proc.c#L49)

```c
long sys_minios_nice(long a1, long a2, long a3, long a4, long a5, long a6)
```

Nice (239): a1 = new nice when a2 != 0, else query.

Clamped NICE_MIN..NICE_MAX.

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

---

<a id="sys_linux_yield"></a>

### `sys_linux_yield`

`function` | [kernel/syscalls_proc.c:62](../../kernel/syscalls_proc.c#L62)

```c
long sys_linux_yield(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`yield`](headers.sched.h.md#yield)

---

<a id="sys_linux_getpid"></a>

### `sys_linux_getpid`

`function` | [kernel/syscalls_proc.c:71](../../kernel/syscalls_proc.c#L71)

```c
long sys_linux_getpid(long a1, long a2, long a3, long a4, long a5, long a6)
```

getpid answers the thread group: a CLONE_THREAD member reports its leader, a process its own pid.

The pid-0 exec frame (a foreground `run`) and threads it created keep answering 1, the value programs saw before there were real pids.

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

*Calls:* [`proc_get`](headers.sched.h.md#proc_get)

---

<a id="sys_linux_getppid"></a>

### `sys_linux_getppid`

`function` | [kernel/syscalls_proc.c:79](../../kernel/syscalls_proc.c#L79)

```c
long sys_linux_getppid(long a1, long a2, long a3, long a4, long a5, long a6)
```

getppid (110): the parent process, 0 when that is the shell.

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

*Calls:* [`proc_get`](headers.sched.h.md#proc_get)

---

<a id="sys_linux_clone"></a>

### `sys_linux_clone`

`function` | [kernel/syscalls_proc.c:87](../../kernel/syscalls_proc.c#L87)

```c
long sys_linux_clone(long a1, long a2, long a3, long a4, long a5, long a6)
```

Linux clone(2): (flags, newsp, parent_tid, child_tid, tls).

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

*Calls:* [`do_linux_clone`](headers.sched.h.md#do_linux_clone)

---

<a id="sys_linux_fork"></a>

### `sys_linux_fork`

`function` | [kernel/syscalls_proc.c:93](../../kernel/syscalls_proc.c#L93)

```c
long sys_linux_fork(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`do_fork`](headers.sched.h.md#do_fork)

---

<a id="sys_linux_vfork"></a>

### `sys_linux_vfork`

`function` | [kernel/syscalls_proc.c:98](../../kernel/syscalls_proc.c#L98)

```c
long sys_linux_vfork(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

---

<a id="sys_linux_execve"></a>

### `sys_linux_execve`

`function` | [kernel/syscalls_proc.c:103](../../kernel/syscalls_proc.c#L103)

```c
long sys_linux_execve(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`unveil_check`](headers.pledge.h.md#unveil_check), [`proc_sec_exe`](headers.proc_sec.h.md#proc_sec_exe), [`SANITIZE_STR`](headers.sanitize.h.md#sanitize_str), [`do_execve`](headers.sched.h.md#do_execve)

---

<a id="sys_linux_exit"></a>

### `sys_linux_exit`

`function` | [kernel/syscalls_proc.c:190](../../kernel/syscalls_proc.c#L190)

```c
long sys_linux_exit(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`do_proc_exit`](headers.syscalls_proc.h.md#do_proc_exit)

---

<a id="kill"></a>

### `kill`

`function` | [kernel/syscalls_proc.c:198](../../kernel/syscalls_proc.c#L198)

```c
* historic kill (SIGKILL), -N is signal N (a seccomp kill is -SIGSYS). */ #define LINUX_WNOHANG ...
```

**Returns:** `* historic`

---

<a id="sys_linux_wait4"></a>

### `sys_linux_wait4`

`function` | [kernel/syscalls_proc.c:234](../../kernel/syscalls_proc.c#L234)

```c
long sys_linux_wait4(long a1, long a2, long a3, long a4, long a5, long a6)
```

wait4(pid, status, options, rusage): returns the reaped child's pid and stores the Linux status word; WNOHANG returns 0 while nothing has exited; -ECHILD with no matching child.

The optional rusage pointer gets the reaped child's CPU time.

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

*Calls:* [`do_waitpid_linux`](headers.sched.h.md#do_waitpid_linux)

---

<a id="sys_linux_getrusage"></a>

### `sys_linux_getrusage`

`function` | [kernel/syscalls_proc.c:267](../../kernel/syscalls_proc.c#L267)

```c
long sys_linux_getrusage(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: getrusage(98): own or children CPU time from scheduler tick accounting; unsupported metrics remain zero, never invented.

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

*Calls:* [`proc_get`](headers.sched.h.md#proc_get)

---

<a id="sys_linux_waitid"></a>

### `sys_linux_waitid`

`function` | [kernel/syscalls_proc.c:287](../../kernel/syscalls_proc.c#L287)

```c
long sys_linux_waitid(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: waitid(247): extended wait reporting a siginfo_t, including WNOWAIT peek and P_PGID/P_PIDFD selection.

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

*Calls:* [`do_waitid_linux`](headers.sched.h.md#do_waitid_linux)

---

<a id="linux_signal_fatal"></a>

### `linux_signal_fatal`

`function` | [kernel/syscalls_proc.c:365](../../kernel/syscalls_proc.c#L365)

```c
int linux_signal_fatal(long sig)
```

Signals whose default action terminates the process, for the legacy pid-0 tgkill unwind path.

Processes with a pid use signal_send's default-action table (kernel/signal.c), which also covers real-time signals and user handlers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sig` | `long` |  |  |

**Returns:** `int`

---

<a id="sig"></a>

### `sig`

`function` | [kernel/syscalls_proc.c:377](../../kernel/syscalls_proc.c#L377)

```c
* signal ends it as killed by sig (wait4 reports WTERMSIG), and an * ignored default is a no-op....
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `WTERMSIG` | `wait4 reports` |  |  |

**Returns:** `*`

*Calls:* [`do_getpgid`](headers.sched.h.md#do_getpgid), [`proc_get`](headers.sched.h.md#proc_get), [`signal_send`](headers.sched.h.md#signal_send), [`signal_send_pgrp`](headers.sched.h.md#signal_send_pgrp), [`sys_linux_kill`](headers.syscalls_proc.h.md#sys_linux_kill)

---

<a id="sys_linux_setpgid"></a>

### `sys_linux_setpgid`

`function` | [kernel/syscalls_proc.c:400](../../kernel/syscalls_proc.c#L400)

```c
long sys_linux_setpgid(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`do_setpgid`](headers.sched.h.md#do_setpgid)

---

<a id="sys_linux_getpgrp"></a>

### `sys_linux_getpgrp`

`function` | [kernel/syscalls_proc.c:405](../../kernel/syscalls_proc.c#L405)

```c
long sys_linux_getpgrp(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`do_getpgid`](headers.sched.h.md#do_getpgid)

---

<a id="sys_linux_getpgid"></a>

### `sys_linux_getpgid`

`function` | [kernel/syscalls_proc.c:410](../../kernel/syscalls_proc.c#L410)

```c
long sys_linux_getpgid(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`do_getpgid`](headers.sched.h.md#do_getpgid)

---

<a id="sys_linux_setsid"></a>

### `sys_linux_setsid`

`function` | [kernel/syscalls_proc.c:415](../../kernel/syscalls_proc.c#L415)

```c
long sys_linux_setsid(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`do_setsid`](headers.sched.h.md#do_setsid)

---

<a id="sys_linux_getsid"></a>

### `sys_linux_getsid`

`function` | [kernel/syscalls_proc.c:420](../../kernel/syscalls_proc.c#L420)

```c
long sys_linux_getsid(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

*Calls:* [`do_getsid`](headers.sched.h.md#do_getsid)

---

<a id="sys_linux_gettid"></a>

### `sys_linux_gettid`

`function` | [kernel/syscalls_proc.c:425](../../kernel/syscalls_proc.c#L425)

```c
long sys_linux_gettid(long a1, long a2, long a3, long a4, long a5, long a6)
```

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

---

## Macros

<a id="linux_wnohang"></a>

### `LINUX_WNOHANG`

`macro` | [kernel/syscalls_proc.c:199](../../kernel/syscalls_proc.c#L199)

```c
#define LINUX_WNOHANG
```

Linux wait status words (docs/spec/smp-sched.md): a normal exit carries its code in bits 8..15, a death by signal the signal number in bits 0..6.

MiniOS records a signal death as a negative exit code: -1 is the historic kill (SIGKILL), -N is signal N (a seccomp kill is -SIGSYS).

---

<a id="linux_sigkill"></a>

### `LINUX_SIGKILL`

`macro` | [kernel/syscalls_proc.c:200](../../kernel/syscalls_proc.c#L200)

```c
#define LINUX_SIGKILL
```

---

<a id="linux_status_shift"></a>

### `LINUX_STATUS_SHIFT`

`macro` | [kernel/syscalls_proc.c:201](../../kernel/syscalls_proc.c#L201)

```c
#define LINUX_STATUS_SHIFT
```

---

<a id="linux_status_code"></a>

### `LINUX_STATUS_CODE`

`macro` | [kernel/syscalls_proc.c:202](../../kernel/syscalls_proc.c#L202)

```c
#define LINUX_STATUS_CODE
```

---

<a id="linux_echild"></a>

### `LINUX_ECHILD`

`macro` | [kernel/syscalls_proc.c:203](../../kernel/syscalls_proc.c#L203)

```c
#define LINUX_ECHILD
```

---

<a id="linux_einval"></a>

### `LINUX_EINVAL`

`macro` | [kernel/syscalls_proc.c:204](../../kernel/syscalls_proc.c#L204)

```c
#define LINUX_EINVAL
```

---

<a id="linux_esrch"></a>

### `LINUX_ESRCH`

`macro` | [kernel/syscalls_proc.c:205](../../kernel/syscalls_proc.c#L205)

```c
#define LINUX_ESRCH
```

---

<a id="linux_rusage_bytes"></a>

### `LINUX_RUSAGE_BYTES`

`macro` | [kernel/syscalls_proc.c:216](../../kernel/syscalls_proc.c#L216)

```c
#define LINUX_RUSAGE_BYTES
```

---

<a id="linux_rusage_words"></a>

### `LINUX_RUSAGE_WORDS`

`macro` | [kernel/syscalls_proc.c:217](../../kernel/syscalls_proc.c#L217)

```c
#define LINUX_RUSAGE_WORDS
```

---

<a id="linux_siginfo_bytes"></a>

### `LINUX_SIGINFO_BYTES`

`macro` | [kernel/syscalls_proc.c:218](../../kernel/syscalls_proc.c#L218)

```c
#define LINUX_SIGINFO_BYTES
```

---

<a id="linux_tick_hz"></a>

### `LINUX_TICK_HZ`

`macro` | [kernel/syscalls_proc.c:219](../../kernel/syscalls_proc.c#L219)

```c
#define LINUX_TICK_HZ
```

---

<a id="linux_sigchld_nr"></a>

### `LINUX_SIGCHLD_NR`

`macro` | [kernel/syscalls_proc.c:220](../../kernel/syscalls_proc.c#L220)

```c
#define LINUX_SIGCHLD_NR
```

---

# `arch/arm64/linux_sys.c`

> Source: [arch/arm64/linux_sys.c:1](../../arch/arm64/linux_sys.c#L1) | language `c` | coverage 12.9% | [API index](../index.md)

Docstring: Linux system calls of the AArch64 port.

Process calls are in

## Contents

- **Structs:** [`ufd_t`](#ufd_t), [`files_t`](#files_t)
- **Functions:** [`arm64_files_new`](#arm64_files_new), [`arm64_files_fork`](#arm64_files_fork), [`arm64_files_share`](#arm64_files_share), [`arm64_files_drop`](#arm64_files_drop), [`arm64_files_exec`](#arm64_files_exec), [`arm64_syscall_start`](#arm64_syscall_start), [`arm64_syscall_finish`](#arm64_syscall_finish), [`arm64_user_out_ok`](#arm64_user_out_ok), [`kfd_poll_revents`](#kfd_poll_revents), [`arm64_syscall`](#arm64_syscall)
- **Macros:** [`E_NOENT`](#e_noent), [`E_BADF`](#e_badf), [`E_AGAIN`](#e_again), [`E_NOMEM`](#e_nomem), [`E_ACCES`](#e_acces), [`E_NOTDIR`](#e_notdir), [`E_ISDIR`](#e_isdir), [`E_INVAL`](#e_inval), [`E_MFILE`](#e_mfile), [`E_NOTTY`](#e_notty), [`E_SPIPE`](#e_spipe), [`E_ROFS`](#e_rofs), [`E_RANGE`](#e_range), [`E_NAMETOOLONG`](#e_nametoolong), [`E_NOSYS`](#e_nosys), [`E_NOTEMPTY`](#e_notempty), [`AT_FDCWD`](#at_fdcwd), [`AT_REMOVEDIR`](#at_removedir), [`AT_EMPTY_PATH`](#at_empty_path), [`O_WRONLY`](#o_wronly), [`O_RDWR`](#o_rdwr), [`O_CREAT`](#o_creat), [`O_APPEND`](#o_append), [`UFD_MAX`](#ufd_max), [`SOCKETS`](#sockets), [`POLL_MAX`](#poll_max), [`O_CLOEXEC`](#o_cloexec), [`O_NONBLOCK`](#o_nonblock), [`FD_CLOEXEC`](#fd_cloexec), [`EFD_SEMAPHORE`](#efd_semaphore), [`IOV_MAX`](#iov_max), [`DENTS_MAX`](#dents_max), [`STAT_BYTES`](#stat_bytes), [`STAT_BLOCK`](#stat_block), [`S_IFCHR_TTY`](#s_ifchr_tty), [`S_IFIFO_PIPE`](#s_ififo_pipe), [`S_IFREG_DEFAULT`](#s_ifreg_default), [`S_IFREG_EXEC`](#s_ifreg_exec), [`S_IFDIR_DEFAULT`](#s_ifdir_default), [`UTS_FIELD`](#uts_field), [`TERMIOS_BYTES`](#termios_bytes), [`TCGETS`](#tcgets), [`TCSETS`](#tcsets), [`TCSETSF`](#tcsetsf), [`TCGETS2`](#tcgets2), [`TCSETS2`](#tcsets2), [`TCSETSF2`](#tcsetsf2), [`TERMIOS2_BYTES`](#termios2_bytes), [`TERMIOS2_SPEED_AT`](#termios2_speed_at), [`TERMINAL_SPEED`](#terminal_speed), [`TIOCGWINSZ`](#tiocgwinsz), [`F_DUPFD`](#f_dupfd), [`F_GETFD`](#f_getfd), [`F_SETFD`](#f_setfd), [`F_GETFL`](#f_getfl), [`F_SETFL`](#f_setfl), [`F_DUPFD_CLOEXEC`](#f_dupfd_cloexec), [`MAP_FIXED`](#map_fixed), [`MAP_ANONYMOUS`](#map_anonymous), [`CLOCK_REALTIME`](#clock_realtime), [`CLOCK_REALTIME_COARSE`](#clock_realtime_coarse), [`CLOCK_MAX`](#clock_max), [`NS_PER_US`](#ns_per_us), [`US_PER_S`](#us_per_s), [`RLIMIT_DATA`](#rlimit_data), [`RLIMIT_STACK`](#rlimit_stack), [`RLIMIT_CORE`](#rlimit_core), [`MADV_DONTNEED`](#madv_dontneed), [`CLOSE_RANGE_CLOEXEC`](#close_range_cloexec), [`RLIMIT_NOFILE`](#rlimit_nofile), [`RLIMIT_STACK_BYTES`](#rlimit_stack_bytes), [`POLL_IN`](#poll_in), [`POLL_OUT`](#poll_out), [`POLL_NVAL`](#poll_nval), [`CLONE_PARENT_TID`](#clone_parent_tid), [`CLONE_CHILD_TID`](#clone_child_tid), [`SPAWN_ARGS_MAX`](#spawn_args_max), [`SPAWN_TEXT_MAX`](#spawn_text_max), [`GAME_BUFFER_BYTES`](#game_buffer_bytes), [`ufd`](#ufd)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ufd_t
    <<struct>> ufd_t
    class files_t
    <<struct>> files_t
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_arm64_linux_sys_c__arm64_syscall_finish(["arm64_syscall_finish"])
    n_arch_arm64_linux_sys_c__arm64_files_drop(["arm64_files_drop"])
    n_arch_arm64_linux_sys_c__arm64_files_exec(["arm64_files_exec"])
    n_headers_net_h__net_sys_fcntl["net.net_sys_fcntl"]
    n_arch_arm64_linux_sys_c__arm64_syscall_start(["arm64_syscall_start"])
    n_headers_tty_h__tty_get_attrs["tty.tty_get_attrs"]
    n_headers_tty_h__tty_reset_input["tty.tty_reset_input"]
    n_headers_tty_h__tty_set_attrs["tty.tty_set_attrs"]
    n_arch_arm64_linux_sys_c__kfd_poll_revents(["kfd_poll_revents"])
    n_headers_tty_h__tty_ready["tty.tty_ready"]
    n_arch_arm64_linux_sys_c__arm64_syscall(["arm64_syscall"])
    n_arch_arm64_user_c__arm64_user_discard["user.arm64_user_discard"]
    n_arch_arm64_user_h__arm64_clear_tid["user.arm64_clear_tid"]
    n_arch_arm64_user_h__arm64_futex["user.arm64_futex"]
    n_arch_arm64_user_h__arm64_group_pid["user.arm64_group_pid"]
    n_arch_arm64_user_h__arm64_kill["user.arm64_kill"]
    n_arch_arm64_user_h__arm64_parent_pid["user.arm64_parent_pid"]
    n_arch_arm64_user_h__arm64_task_exit["user.arm64_task_exit"]
    n_arch_arm64_user_h__arm64_thread_id["user.arm64_thread_id"]
    n_arch_arm64_user_h__arm64_user_brk["user.arm64_user_brk"]
    n_arch_arm64_user_h__arm64_user_protect["user.arm64_user_protect"]
    n_arch_arm64_user_h__arm64_user_unmap["user.arm64_user_unmap"]
    n_headers_proc_sec_h__proc_sec_filter["proc_sec.proc_sec_filter"]
    n_headers_proc_sec_h__proc_sec_prctl["proc_sec.proc_sec_prctl"]
    n_headers_proc_sec_h__proc_sec_seccomp["proc_sec.proc_sec_seccomp"]
    n_headers_sched_h__do_setpgid["sched.do_setpgid"]
    n_headers_sched_h__yield["sched.yield"]
    n_arch_arm64_linux_sys_c__arm64_syscall_finish --> n_arch_arm64_linux_sys_c__arm64_files_drop
    n_arch_arm64_linux_sys_c__arm64_files_exec -.-> n_headers_net_h__net_sys_fcntl
    n_arch_arm64_linux_sys_c__arm64_syscall_start -.-> n_headers_tty_h__tty_get_attrs
    n_arch_arm64_linux_sys_c__arm64_syscall_start -.-> n_headers_tty_h__tty_reset_input
    n_arch_arm64_linux_sys_c__arm64_syscall_finish -.-> n_headers_tty_h__tty_reset_input
    n_arch_arm64_linux_sys_c__arm64_syscall_finish -.-> n_headers_tty_h__tty_set_attrs
    n_arch_arm64_linux_sys_c__kfd_poll_revents -.-> n_headers_tty_h__tty_ready
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_c__arm64_user_discard
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_clear_tid
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_futex
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_group_pid
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_kill
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_parent_pid
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_task_exit
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_thread_id
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_user_brk
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_user_protect
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_arch_arm64_user_h__arm64_user_unmap
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_headers_proc_sec_h__proc_sec_filter
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_headers_proc_sec_h__proc_sec_prctl
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_headers_proc_sec_h__proc_sec_seccomp
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_headers_sched_h__do_setpgid
    n_arch_arm64_linux_sys_c__arm64_syscall -.-> n_headers_sched_h__yield
```

## Structs

<a id="ufd_t"></a>

### `ufd_t`

`struct` | [arch/arm64/linux_sys.c:110](../../arch/arm64/linux_sys.c#L110)

```c
typedef struct
```

Docstring: A descriptor is the terminal or an open file; f->ref counts the descriptors that share the file.

---

<a id="files_t"></a>

### `files_t`

`struct` | [arch/arm64/linux_sys.c:116](../../arch/arm64/linux_sys.c#L116)

```c
typedef struct
```

Docstring: Descriptors of a program.

Its threads use the same table.

---

## Functions

<a id="arm64_files_new"></a>

### `arm64_files_new`

`function` | [arch/arm64/linux_sys.c:196](../../arch/arm64/linux_sys.c#L196)

```c
int arm64_files_new(int pid)
```

Docstring: Descriptor table of a task: a new one, a copy of the current one or the same one.

0 without memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_files_new`](#arm64_files_new) (arch/arm64/user.h:95).

---

<a id="arm64_files_fork"></a>

### `arm64_files_fork`

`function` | [arch/arm64/linux_sys.c:203](../../arch/arm64/linux_sys.c#L203)

```c
int arm64_files_fork(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="arm64_files_share"></a>

### `arm64_files_share`

`function` | [arch/arm64/linux_sys.c:218](../../arch/arm64/linux_sys.c#L218)

```c
void arm64_files_share(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="arm64_files_drop"></a>

### `arm64_files_drop`

`function` | [arch/arm64/linux_sys.c:223](../../arch/arm64/linux_sys.c#L223)

```c
void arm64_files_drop(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`arm64_syscall_finish`](#arm64_syscall_finish)

---

<a id="arm64_files_exec"></a>

### `arm64_files_exec`

`function` | [arch/arm64/linux_sys.c:236](../../arch/arm64/linux_sys.c#L236)

```c
void arm64_files_exec(void)
```

Docstring: Close what execve closes.

> **Inherited:** Documentation from [`arm64_files_exec`](#arm64_files_exec) (arch/arm64/user.h:100).

*Calls:* [`net_sys_fcntl`](headers.net.h.md#net_sys_fcntl)

---

<a id="arm64_syscall_start"></a>

### `arm64_syscall_start`

`function` | [arch/arm64/linux_sys.c:267](../../arch/arm64/linux_sys.c#L267)

```c
void arm64_syscall_start(int terminal)
```

Docstring: A foreground program starts with the terminal as a Linux login leaves it: line editing, echo and Ctrl+C.

The shell's own mode returns afterwards.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminal` | `int` |  |  |

*Calls:* [`tty_get_attrs`](headers.tty.h.md#tty_get_attrs), [`tty_reset_input`](headers.tty.h.md#tty_reset_input)

---

<a id="arm64_syscall_finish"></a>

### `arm64_syscall_finish`

`function` | [arch/arm64/linux_sys.c:278](../../arch/arm64/linux_sys.c#L278)

```c
void arm64_syscall_finish(int terminal)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminal` | `int` |  |  |

*Calls:* [`arm64_files_drop`](#arm64_files_drop), [`tty_reset_input`](headers.tty.h.md#tty_reset_input), [`tty_set_attrs`](headers.tty.h.md#tty_set_attrs)

---

<a id="arm64_user_out_ok"></a>

### `arm64_user_out_ok`

`function` | [arch/arm64/linux_sys.c:293](../../arch/arm64/linux_sys.c#L293)

```c
int arm64_user_out_ok(unsigned long p, unsigned long len)
```

Docstring: 1 when the program may write there; the pages exist then.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_user_out_ok`](#arm64_user_out_ok) (arch/arm64/user.h:102).

---

<a id="kfd_poll_revents"></a>

### `kfd_poll_revents`

`function` | [arch/arm64/linux_sys.c:984](../../arch/arm64/linux_sys.c#L984)

```c
int kfd_poll_revents(int fd)
```

Docstring: Readiness of a descriptor for net_sys_poll.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

**Returns:** `int`

*Calls:* [`tty_ready`](headers.tty.h.md#tty_ready)

---

<a id="arm64_syscall"></a>

### `arm64_syscall`

`function` | [arch/arm64/linux_sys.c:1034](../../arch/arm64/linux_sys.c#L1034)

```c
long arm64_syscall(arm64_frame_t *fr)
```

Docstring: Dispatch the system call in f (number x8, arguments x0..x5).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fr` | `arm64_frame_t *` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`arm64_syscall`](#arm64_syscall) (arch/arm64/user.h:87).

*Calls:* [`arm64_user_discard`](arch.arm64.user.c.md#arm64_user_discard), [`arm64_clear_tid`](arch.arm64.user.h.md#arm64_clear_tid), [`arm64_futex`](arch.arm64.user.h.md#arm64_futex), [`arm64_group_pid`](arch.arm64.user.h.md#arm64_group_pid), [`arm64_kill`](arch.arm64.user.h.md#arm64_kill), [`arm64_parent_pid`](arch.arm64.user.h.md#arm64_parent_pid), [`arm64_task_exit`](arch.arm64.user.h.md#arm64_task_exit), [`arm64_thread_id`](arch.arm64.user.h.md#arm64_thread_id), [`arm64_user_brk`](arch.arm64.user.h.md#arm64_user_brk), [`arm64_user_protect`](arch.arm64.user.h.md#arm64_user_protect), [`arm64_user_unmap`](arch.arm64.user.h.md#arm64_user_unmap), [`proc_sec_filter`](headers.proc_sec.h.md#proc_sec_filter) and 4 more

---

## Macros

<a id="e_noent"></a>

### `E_NOENT`

`macro` | [arch/arm64/linux_sys.c:23](../../arch/arm64/linux_sys.c#L23)

```c
#define E_NOENT
```

---

<a id="e_badf"></a>

### `E_BADF`

`macro` | [arch/arm64/linux_sys.c:24](../../arch/arm64/linux_sys.c#L24)

```c
#define E_BADF
```

---

<a id="e_again"></a>

### `E_AGAIN`

`macro` | [arch/arm64/linux_sys.c:25](../../arch/arm64/linux_sys.c#L25)

```c
#define E_AGAIN
```

---

<a id="e_nomem"></a>

### `E_NOMEM`

`macro` | [arch/arm64/linux_sys.c:26](../../arch/arm64/linux_sys.c#L26)

```c
#define E_NOMEM
```

---

<a id="e_acces"></a>

### `E_ACCES`

`macro` | [arch/arm64/linux_sys.c:27](../../arch/arm64/linux_sys.c#L27)

```c
#define E_ACCES
```

---

<a id="e_notdir"></a>

### `E_NOTDIR`

`macro` | [arch/arm64/linux_sys.c:28](../../arch/arm64/linux_sys.c#L28)

```c
#define E_NOTDIR
```

---

<a id="e_isdir"></a>

### `E_ISDIR`

`macro` | [arch/arm64/linux_sys.c:29](../../arch/arm64/linux_sys.c#L29)

```c
#define E_ISDIR
```

---

<a id="e_inval"></a>

### `E_INVAL`

`macro` | [arch/arm64/linux_sys.c:30](../../arch/arm64/linux_sys.c#L30)

```c
#define E_INVAL
```

---

<a id="e_mfile"></a>

### `E_MFILE`

`macro` | [arch/arm64/linux_sys.c:31](../../arch/arm64/linux_sys.c#L31)

```c
#define E_MFILE
```

---

<a id="e_notty"></a>

### `E_NOTTY`

`macro` | [arch/arm64/linux_sys.c:32](../../arch/arm64/linux_sys.c#L32)

```c
#define E_NOTTY
```

---

<a id="e_spipe"></a>

### `E_SPIPE`

`macro` | [arch/arm64/linux_sys.c:33](../../arch/arm64/linux_sys.c#L33)

```c
#define E_SPIPE
```

---

<a id="e_rofs"></a>

### `E_ROFS`

`macro` | [arch/arm64/linux_sys.c:34](../../arch/arm64/linux_sys.c#L34)

```c
#define E_ROFS
```

---

<a id="e_range"></a>

### `E_RANGE`

`macro` | [arch/arm64/linux_sys.c:35](../../arch/arm64/linux_sys.c#L35)

```c
#define E_RANGE
```

---

<a id="e_nametoolong"></a>

### `E_NAMETOOLONG`

`macro` | [arch/arm64/linux_sys.c:36](../../arch/arm64/linux_sys.c#L36)

```c
#define E_NAMETOOLONG
```

---

<a id="e_nosys"></a>

### `E_NOSYS`

`macro` | [arch/arm64/linux_sys.c:37](../../arch/arm64/linux_sys.c#L37)

```c
#define E_NOSYS
```

---

<a id="e_notempty"></a>

### `E_NOTEMPTY`

`macro` | [arch/arm64/linux_sys.c:38](../../arch/arm64/linux_sys.c#L38)

```c
#define E_NOTEMPTY
```

---

<a id="at_fdcwd"></a>

### `AT_FDCWD`

`macro` | [arch/arm64/linux_sys.c:40](../../arch/arm64/linux_sys.c#L40)

```c
#define AT_FDCWD
```

---

<a id="at_removedir"></a>

### `AT_REMOVEDIR`

`macro` | [arch/arm64/linux_sys.c:41](../../arch/arm64/linux_sys.c#L41)

```c
#define AT_REMOVEDIR
```

---

<a id="at_empty_path"></a>

### `AT_EMPTY_PATH`

`macro` | [arch/arm64/linux_sys.c:42](../../arch/arm64/linux_sys.c#L42)

```c
#define AT_EMPTY_PATH
```

---

<a id="o_wronly"></a>

### `O_WRONLY`

`macro` | [arch/arm64/linux_sys.c:43](../../arch/arm64/linux_sys.c#L43)

```c
#define O_WRONLY
```

---

<a id="o_rdwr"></a>

### `O_RDWR`

`macro` | [arch/arm64/linux_sys.c:44](../../arch/arm64/linux_sys.c#L44)

```c
#define O_RDWR
```

---

<a id="o_creat"></a>

### `O_CREAT`

`macro` | [arch/arm64/linux_sys.c:45](../../arch/arm64/linux_sys.c#L45)

```c
#define O_CREAT
```

---

<a id="o_append"></a>

### `O_APPEND`

`macro` | [arch/arm64/linux_sys.c:46](../../arch/arm64/linux_sys.c#L46)

```c
#define O_APPEND
```

---

<a id="ufd_max"></a>

### `UFD_MAX`

`macro` | [arch/arm64/linux_sys.c:49](../../arch/arm64/linux_sys.c#L49)

```c
#define UFD_MAX
```

Docstring: Files are numbered below NET_FD_BASE, where sockets begin.

---

<a id="sockets"></a>

### `SOCKETS`

`macro` | [arch/arm64/linux_sys.c:50](../../arch/arm64/linux_sys.c#L50)

```c
#define SOCKETS
```

---

<a id="poll_max"></a>

### `POLL_MAX`

`macro` | [arch/arm64/linux_sys.c:51](../../arch/arm64/linux_sys.c#L51)

```c
#define POLL_MAX
```

---

<a id="o_cloexec"></a>

### `O_CLOEXEC`

`macro` | [arch/arm64/linux_sys.c:52](../../arch/arm64/linux_sys.c#L52)

```c
#define O_CLOEXEC
```

---

<a id="o_nonblock"></a>

### `O_NONBLOCK`

`macro` | [arch/arm64/linux_sys.c:53](../../arch/arm64/linux_sys.c#L53)

```c
#define O_NONBLOCK
```

---

<a id="fd_cloexec"></a>

### `FD_CLOEXEC`

`macro` | [arch/arm64/linux_sys.c:54](../../arch/arm64/linux_sys.c#L54)

```c
#define FD_CLOEXEC
```

---

<a id="efd_semaphore"></a>

### `EFD_SEMAPHORE`

`macro` | [arch/arm64/linux_sys.c:55](../../arch/arm64/linux_sys.c#L55)

```c
#define EFD_SEMAPHORE
```

---

<a id="iov_max"></a>

### `IOV_MAX`

`macro` | [arch/arm64/linux_sys.c:56](../../arch/arm64/linux_sys.c#L56)

```c
#define IOV_MAX
```

---

<a id="dents_max"></a>

### `DENTS_MAX`

`macro` | [arch/arm64/linux_sys.c:57](../../arch/arm64/linux_sys.c#L57)

```c
#define DENTS_MAX
```

---

<a id="stat_bytes"></a>

### `STAT_BYTES`

`macro` | [arch/arm64/linux_sys.c:58](../../arch/arm64/linux_sys.c#L58)

```c
#define STAT_BYTES
```

---

<a id="stat_block"></a>

### `STAT_BLOCK`

`macro` | [arch/arm64/linux_sys.c:59](../../arch/arm64/linux_sys.c#L59)

```c
#define STAT_BLOCK
```

---

<a id="s_ifchr_tty"></a>

### `S_IFCHR_TTY`

`macro` | [arch/arm64/linux_sys.c:60](../../arch/arm64/linux_sys.c#L60)

```c
#define S_IFCHR_TTY
```

---

<a id="s_ififo_pipe"></a>

### `S_IFIFO_PIPE`

`macro` | [arch/arm64/linux_sys.c:61](../../arch/arm64/linux_sys.c#L61)

```c
#define S_IFIFO_PIPE
```

---

<a id="s_ifreg_default"></a>

### `S_IFREG_DEFAULT`

`macro` | [arch/arm64/linux_sys.c:62](../../arch/arm64/linux_sys.c#L62)

```c
#define S_IFREG_DEFAULT
```

---

<a id="s_ifreg_exec"></a>

### `S_IFREG_EXEC`

`macro` | [arch/arm64/linux_sys.c:63](../../arch/arm64/linux_sys.c#L63)

```c
#define S_IFREG_EXEC
```

---

<a id="s_ifdir_default"></a>

### `S_IFDIR_DEFAULT`

`macro` | [arch/arm64/linux_sys.c:64](../../arch/arm64/linux_sys.c#L64)

```c
#define S_IFDIR_DEFAULT
```

---

<a id="uts_field"></a>

### `UTS_FIELD`

`macro` | [arch/arm64/linux_sys.c:65](../../arch/arm64/linux_sys.c#L65)

```c
#define UTS_FIELD
```

---

<a id="termios_bytes"></a>

### `TERMIOS_BYTES`

`macro` | [arch/arm64/linux_sys.c:66](../../arch/arm64/linux_sys.c#L66)

```c
#define TERMIOS_BYTES
```

---

<a id="tcgets"></a>

### `TCGETS`

`macro` | [arch/arm64/linux_sys.c:67](../../arch/arm64/linux_sys.c#L67)

```c
#define TCGETS
```

---

<a id="tcsets"></a>

### `TCSETS`

`macro` | [arch/arm64/linux_sys.c:68](../../arch/arm64/linux_sys.c#L68)

```c
#define TCSETS
```

---

<a id="tcsetsf"></a>

### `TCSETSF`

`macro` | [arch/arm64/linux_sys.c:69](../../arch/arm64/linux_sys.c#L69)

```c
#define TCSETSF
```

---

<a id="tcgets2"></a>

### `TCGETS2`

`macro` | [arch/arm64/linux_sys.c:71](../../arch/arm64/linux_sys.c#L71)

```c
#define TCGETS2
```

Docstring: The requests newer C libraries use: termios with two speeds.

---

<a id="tcsets2"></a>

### `TCSETS2`

`macro` | [arch/arm64/linux_sys.c:72](../../arch/arm64/linux_sys.c#L72)

```c
#define TCSETS2
```

---

<a id="tcsetsf2"></a>

### `TCSETSF2`

`macro` | [arch/arm64/linux_sys.c:73](../../arch/arm64/linux_sys.c#L73)

```c
#define TCSETSF2
```

---

<a id="termios2_bytes"></a>

### `TERMIOS2_BYTES`

`macro` | [arch/arm64/linux_sys.c:74](../../arch/arm64/linux_sys.c#L74)

```c
#define TERMIOS2_BYTES
```

---

<a id="termios2_speed_at"></a>

### `TERMIOS2_SPEED_AT`

`macro` | [arch/arm64/linux_sys.c:75](../../arch/arm64/linux_sys.c#L75)

```c
#define TERMIOS2_SPEED_AT
```

---

<a id="terminal_speed"></a>

### `TERMINAL_SPEED`

`macro` | [arch/arm64/linux_sys.c:76](../../arch/arm64/linux_sys.c#L76)

```c
#define TERMINAL_SPEED
```

---

<a id="tiocgwinsz"></a>

### `TIOCGWINSZ`

`macro` | [arch/arm64/linux_sys.c:77](../../arch/arm64/linux_sys.c#L77)

```c
#define TIOCGWINSZ
```

---

<a id="f_dupfd"></a>

### `F_DUPFD`

`macro` | [arch/arm64/linux_sys.c:78](../../arch/arm64/linux_sys.c#L78)

```c
#define F_DUPFD
```

---

<a id="f_getfd"></a>

### `F_GETFD`

`macro` | [arch/arm64/linux_sys.c:79](../../arch/arm64/linux_sys.c#L79)

```c
#define F_GETFD
```

---

<a id="f_setfd"></a>

### `F_SETFD`

`macro` | [arch/arm64/linux_sys.c:80](../../arch/arm64/linux_sys.c#L80)

```c
#define F_SETFD
```

---

<a id="f_getfl"></a>

### `F_GETFL`

`macro` | [arch/arm64/linux_sys.c:81](../../arch/arm64/linux_sys.c#L81)

```c
#define F_GETFL
```

---

<a id="f_setfl"></a>

### `F_SETFL`

`macro` | [arch/arm64/linux_sys.c:82](../../arch/arm64/linux_sys.c#L82)

```c
#define F_SETFL
```

---

<a id="f_dupfd_cloexec"></a>

### `F_DUPFD_CLOEXEC`

`macro` | [arch/arm64/linux_sys.c:83](../../arch/arm64/linux_sys.c#L83)

```c
#define F_DUPFD_CLOEXEC
```

---

<a id="map_fixed"></a>

### `MAP_FIXED`

`macro` | [arch/arm64/linux_sys.c:84](../../arch/arm64/linux_sys.c#L84)

```c
#define MAP_FIXED
```

---

<a id="map_anonymous"></a>

### `MAP_ANONYMOUS`

`macro` | [arch/arm64/linux_sys.c:85](../../arch/arm64/linux_sys.c#L85)

```c
#define MAP_ANONYMOUS
```

---

<a id="clock_realtime"></a>

### `CLOCK_REALTIME`

`macro` | [arch/arm64/linux_sys.c:86](../../arch/arm64/linux_sys.c#L86)

```c
#define CLOCK_REALTIME
```

---

<a id="clock_realtime_coarse"></a>

### `CLOCK_REALTIME_COARSE`

`macro` | [arch/arm64/linux_sys.c:87](../../arch/arm64/linux_sys.c#L87)

```c
#define CLOCK_REALTIME_COARSE
```

---

<a id="clock_max"></a>

### `CLOCK_MAX`

`macro` | [arch/arm64/linux_sys.c:88](../../arch/arm64/linux_sys.c#L88)

```c
#define CLOCK_MAX
```

---

<a id="ns_per_us"></a>

### `NS_PER_US`

`macro` | [arch/arm64/linux_sys.c:89](../../arch/arm64/linux_sys.c#L89)

```c
#define NS_PER_US
```

---

<a id="us_per_s"></a>

### `US_PER_S`

`macro` | [arch/arm64/linux_sys.c:90](../../arch/arm64/linux_sys.c#L90)

```c
#define US_PER_S
```

---

<a id="rlimit_data"></a>

### `RLIMIT_DATA`

`macro` | [arch/arm64/linux_sys.c:91](../../arch/arm64/linux_sys.c#L91)

```c
#define RLIMIT_DATA
```

---

<a id="rlimit_stack"></a>

### `RLIMIT_STACK`

`macro` | [arch/arm64/linux_sys.c:92](../../arch/arm64/linux_sys.c#L92)

```c
#define RLIMIT_STACK
```

---

<a id="rlimit_core"></a>

### `RLIMIT_CORE`

`macro` | [arch/arm64/linux_sys.c:93](../../arch/arm64/linux_sys.c#L93)

```c
#define RLIMIT_CORE
```

---

<a id="madv_dontneed"></a>

### `MADV_DONTNEED`

`macro` | [arch/arm64/linux_sys.c:94](../../arch/arm64/linux_sys.c#L94)

```c
#define MADV_DONTNEED
```

---

<a id="close_range_cloexec"></a>

### `CLOSE_RANGE_CLOEXEC`

`macro` | [arch/arm64/linux_sys.c:95](../../arch/arm64/linux_sys.c#L95)

```c
#define CLOSE_RANGE_CLOEXEC
```

---

<a id="rlimit_nofile"></a>

### `RLIMIT_NOFILE`

`macro` | [arch/arm64/linux_sys.c:96](../../arch/arm64/linux_sys.c#L96)

```c
#define RLIMIT_NOFILE
```

---

<a id="rlimit_stack_bytes"></a>

### `RLIMIT_STACK_BYTES`

`macro` | [arch/arm64/linux_sys.c:97](../../arch/arm64/linux_sys.c#L97)

```c
#define RLIMIT_STACK_BYTES
```

---

<a id="poll_in"></a>

### `POLL_IN`

`macro` | [arch/arm64/linux_sys.c:98](../../arch/arm64/linux_sys.c#L98)

```c
#define POLL_IN
```

---

<a id="poll_out"></a>

### `POLL_OUT`

`macro` | [arch/arm64/linux_sys.c:99](../../arch/arm64/linux_sys.c#L99)

```c
#define POLL_OUT
```

---

<a id="poll_nval"></a>

### `POLL_NVAL`

`macro` | [arch/arm64/linux_sys.c:100](../../arch/arm64/linux_sys.c#L100)

```c
#define POLL_NVAL
```

---

<a id="clone_parent_tid"></a>

### `CLONE_PARENT_TID`

`macro` | [arch/arm64/linux_sys.c:102](../../arch/arm64/linux_sys.c#L102)

```c
#define CLONE_PARENT_TID
```

Docstring: clone flags that name a place for the thread id.

---

<a id="clone_child_tid"></a>

### `CLONE_CHILD_TID`

`macro` | [arch/arm64/linux_sys.c:103](../../arch/arm64/linux_sys.c#L103)

```c
#define CLONE_CHILD_TID
```

---

<a id="spawn_args_max"></a>

### `SPAWN_ARGS_MAX`

`macro` | [arch/arm64/linux_sys.c:104](../../arch/arm64/linux_sys.c#L104)

```c
#define SPAWN_ARGS_MAX
```

---

<a id="spawn_text_max"></a>

### `SPAWN_TEXT_MAX`

`macro` | [arch/arm64/linux_sys.c:105](../../arch/arm64/linux_sys.c#L105)

```c
#define SPAWN_TEXT_MAX
```

---

<a id="game_buffer_bytes"></a>

### `GAME_BUFFER_BYTES`

`macro` | [arch/arm64/linux_sys.c:106](../../arch/arm64/linux_sys.c#L106)

```c
#define GAME_BUFFER_BYTES
```

---

<a id="ufd"></a>

### `ufd`

`macro` | [arch/arm64/linux_sys.c:124](../../arch/arm64/linux_sys.c#L124)

```c
#define ufd
```

---

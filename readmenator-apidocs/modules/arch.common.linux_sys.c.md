# `arch/common/linux_sys.c`

> Source: [arch/common/linux_sys.c:1](../../arch/common/linux_sys.c#L1) | language `c` | coverage 12.8% | [API index](../index.md)

Docstring: Linux system calls of the device-tree ports.

Process calls are in

## Contents

- **Structs:** [`ufd_t`](#ufd_t), [`files_t`](#files_t), [`port_statfs`](#port_statfs), [`port_statx_ts`](#port_statx_ts), [`port_statx`](#port_statx), [`port_sysinfo`](#port_sysinfo), [`port_timespec`](#port_timespec)
- **Functions:** [`kfd_get`](#kfd_get), [`kfd_same_file`](#kfd_same_file), [`kfd_claim_file`](#kfd_claim_file), [`port_files_new`](#port_files_new), [`port_files_fork`](#port_files_fork), [`port_files_share`](#port_files_share), [`port_files_drop`](#port_files_drop), [`port_files_exec`](#port_files_exec), [`port_syscall_start`](#port_syscall_start), [`port_syscall_finish`](#port_syscall_finish), [`port_user_out_ok`](#port_user_out_ok), [`kfd_poll_revents`](#kfd_poll_revents), [`port_syscall`](#port_syscall)
- **Macros:** [`E_NOENT`](#e_noent), [`E_SRCH`](#e_srch), [`E_CHILD`](#e_child), [`E_BADF`](#e_badf), [`E_AGAIN`](#e_again), [`E_NOMEM`](#e_nomem), [`E_ACCES`](#e_acces), [`E_NOTDIR`](#e_notdir), [`E_ISDIR`](#e_isdir), [`E_INVAL`](#e_inval), [`E_MFILE`](#e_mfile), [`E_NOTTY`](#e_notty), [`E_SPIPE`](#e_spipe), [`E_ROFS`](#e_rofs), [`E_RANGE`](#e_range), [`E_NAMETOOLONG`](#e_nametoolong), [`E_NOSYS`](#e_nosys), [`E_NOTEMPTY`](#e_notempty), [`E_IO`](#e_io), [`E_OPNOTSUPP`](#e_opnotsupp), [`AT_FDCWD`](#at_fdcwd), [`AT_REMOVEDIR`](#at_removedir), [`AT_EMPTY_PATH`](#at_empty_path), [`O_WRONLY`](#o_wronly), [`O_RDWR`](#o_rdwr), [`O_CREAT`](#o_creat), [`O_APPEND`](#o_append), [`UFD_MAX`](#ufd_max), [`SOCKETS`](#sockets), [`POLL_MAX`](#poll_max), [`O_CLOEXEC`](#o_cloexec), [`O_NONBLOCK`](#o_nonblock), [`FD_CLOEXEC`](#fd_cloexec), [`EFD_SEMAPHORE`](#efd_semaphore), [`IOV_MAX`](#iov_max), [`DENTS_MAX`](#dents_max), [`STAT_BYTES`](#stat_bytes), [`STAT_BLOCK`](#stat_block), [`S_IFCHR_TTY`](#s_ifchr_tty), [`S_IFIFO_PIPE`](#s_ififo_pipe), [`S_IFREG_DEFAULT`](#s_ifreg_default), [`S_IFREG_EXEC`](#s_ifreg_exec), [`S_IFDIR_DEFAULT`](#s_ifdir_default), [`UTS_FIELD`](#uts_field), [`TERMIOS_BYTES`](#termios_bytes), [`TCGETS`](#tcgets), [`TCSETS`](#tcsets), [`TCSETSF`](#tcsetsf), [`TCGETS2`](#tcgets2), [`TCSETS2`](#tcsets2), [`TCSETSF2`](#tcsetsf2), [`TERMIOS2_BYTES`](#termios2_bytes), [`TERMIOS2_SPEED_AT`](#termios2_speed_at), [`TERMINAL_SPEED`](#terminal_speed), [`TIOCGWINSZ`](#tiocgwinsz), [`F_DUPFD`](#f_dupfd), [`F_GETFD`](#f_getfd), [`F_SETFD`](#f_setfd), [`F_GETFL`](#f_getfl), [`F_SETFL`](#f_setfl), [`F_DUPFD_CLOEXEC`](#f_dupfd_cloexec), [`MAP_FIXED`](#map_fixed), [`MAP_ANONYMOUS`](#map_anonymous), [`CLOCK_REALTIME`](#clock_realtime), [`CLOCK_REALTIME_COARSE`](#clock_realtime_coarse), [`CLOCK_MAX`](#clock_max), [`NS_PER_US`](#ns_per_us), [`US_PER_S`](#us_per_s), [`RLIMIT_DATA`](#rlimit_data), [`RLIMIT_STACK`](#rlimit_stack), [`RLIMIT_CORE`](#rlimit_core), [`MADV_DONTNEED`](#madv_dontneed), [`CLOSE_RANGE_CLOEXEC`](#close_range_cloexec), [`RLIMIT_NOFILE`](#rlimit_nofile), [`RLIMIT_STACK_BYTES`](#rlimit_stack_bytes), [`POLL_IN`](#poll_in), [`POLL_OUT`](#poll_out), [`POLL_NVAL`](#poll_nval), [`CLONE_PARENT_TID`](#clone_parent_tid), [`CLONE_CHILD_TID`](#clone_child_tid), [`SPAWN_ARGS_MAX`](#spawn_args_max), [`SPAWN_TEXT_MAX`](#spawn_text_max), [`GAME_BUFFER_BYTES`](#game_buffer_bytes), [`ufd`](#ufd), [`PORT_UTIME_NOW`](#port_utime_now), [`PORT_UTIME_OMIT`](#port_utime_omit), [`PORT_STATFS_BYTES`](#port_statfs_bytes), [`PORT_STATX_BYTES`](#port_statx_bytes), [`PORT_RUSAGE_BYTES`](#port_rusage_bytes), [`PORT_SYSINFO_BYTES`](#port_sysinfo_bytes), [`PORT_SIGINFO_BYTES`](#port_siginfo_bytes), [`PORT_AT_SYMLINK_NOFOLLOW`](#port_at_symlink_nofollow), [`PORT_AT_EACCESS`](#port_at_eaccess), [`PORT_PIDFD_NONBLOCK`](#port_pidfd_nonblock), [`PORT_RAMFS_MAGIC`](#port_ramfs_magic), [`PORT_RLIMIT_HZ`](#port_rlimit_hz)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ufd_t
    <<struct>> ufd_t
    class files_t
    <<struct>> files_t
    class port_statfs
    <<struct>> port_statfs
    class port_statx_ts
    <<struct>> port_statx_ts
    class port_statx
    <<struct>> port_statx
    class port_sysinfo
    <<struct>> port_sysinfo
    class port_timespec
    <<struct>> port_timespec
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_common_linux_sys_c__port_syscall_finish(["port_syscall_finish"])
    n_arch_common_linux_sys_c__port_files_drop(["port_files_drop"])
    n_arch_common_linux_sys_c__port_files_exec(["port_files_exec"])
    n_headers_net_h__net_sys_fcntl["net.net_sys_fcntl"]
    n_arch_common_linux_sys_c__port_syscall_start(["port_syscall_start"])
    n_headers_tty_h__tty_get_attrs["tty.tty_get_attrs"]
    n_headers_tty_h__tty_reset_input["tty.tty_reset_input"]
    n_headers_tty_h__tty_set_attrs["tty.tty_set_attrs"]
    n_arch_common_linux_sys_c__kfd_poll_revents(["kfd_poll_revents"])
    n_headers_sched_h__proc_get["sched.proc_get"]
    n_headers_tty_h__tty_ready["tty.tty_ready"]
    n_arch_common_linux_sys_c__port_syscall(["port_syscall"])
    n_arch_common_user_c__port_user_discard["user.port_user_discard"]
    n_arch_common_user_h__port_clear_tid["user.port_clear_tid"]
    n_arch_common_user_h__port_futex["user.port_futex"]
    n_arch_common_user_h__port_group_pid["user.port_group_pid"]
    n_arch_common_user_h__port_kill["user.port_kill"]
    n_arch_common_user_h__port_parent_pid["user.port_parent_pid"]
    n_arch_common_user_h__port_task_exit["user.port_task_exit"]
    n_arch_common_user_h__port_thread_id["user.port_thread_id"]
    n_arch_common_user_h__port_user_brk["user.port_user_brk"]
    n_arch_common_user_h__port_user_protect["user.port_user_protect"]
    n_arch_common_user_h__port_user_unmap["user.port_user_unmap"]
    n_headers_net_h__net_sys_recvmsg["net.net_sys_recvmsg"]
    n_headers_pledge_h__pledge_check["pledge.pledge_check"]
    n_headers_proc_sec_h__proc_sec_filter["proc_sec.proc_sec_filter"]
    n_headers_proc_sec_h__proc_sec_prctl["proc_sec.proc_sec_prctl"]
    n_headers_proc_sec_h__proc_sec_seccomp["proc_sec.proc_sec_seccomp"]
    n_arch_common_linux_sys_c__port_syscall_finish --> n_arch_common_linux_sys_c__port_files_drop
    n_arch_common_linux_sys_c__port_files_exec -.-> n_headers_net_h__net_sys_fcntl
    n_arch_common_linux_sys_c__port_syscall_start -.-> n_headers_tty_h__tty_get_attrs
    n_arch_common_linux_sys_c__port_syscall_start -.-> n_headers_tty_h__tty_reset_input
    n_arch_common_linux_sys_c__port_syscall_finish -.-> n_headers_tty_h__tty_reset_input
    n_arch_common_linux_sys_c__port_syscall_finish -.-> n_headers_tty_h__tty_set_attrs
    n_arch_common_linux_sys_c__kfd_poll_revents -.-> n_headers_sched_h__proc_get
    n_arch_common_linux_sys_c__kfd_poll_revents -.-> n_headers_tty_h__tty_ready
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_c__port_user_discard
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_clear_tid
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_futex
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_group_pid
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_kill
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_parent_pid
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_task_exit
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_thread_id
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_user_brk
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_user_protect
    n_arch_common_linux_sys_c__port_syscall -.-> n_arch_common_user_h__port_user_unmap
    n_arch_common_linux_sys_c__port_syscall -.-> n_headers_net_h__net_sys_recvmsg
    n_arch_common_linux_sys_c__port_syscall -.-> n_headers_pledge_h__pledge_check
    n_arch_common_linux_sys_c__port_syscall -.-> n_headers_proc_sec_h__proc_sec_filter
    n_arch_common_linux_sys_c__port_syscall -.-> n_headers_proc_sec_h__proc_sec_prctl
    n_arch_common_linux_sys_c__port_syscall -.-> n_headers_proc_sec_h__proc_sec_seccomp
```

## Structs

<a id="ufd_t"></a>

### `ufd_t`

`struct` | [arch/common/linux_sys.c:116](../../arch/common/linux_sys.c#L116)

```c
typedef struct
```

Docstring: A descriptor is the terminal or an open file; f->ref counts the descriptors that share the file.

---

<a id="files_t"></a>

### `files_t`

`struct` | [arch/common/linux_sys.c:122](../../arch/common/linux_sys.c#L122)

```c
typedef struct
```

Docstring: Descriptors of a program.

Its threads use the same table.

---

<a id="port_statfs"></a>

### `port_statfs`

`struct` | [arch/common/linux_sys.c:511](../../arch/common/linux_sys.c#L511)

```c
struct port_statfs
```

---

<a id="port_statx_ts"></a>

### `port_statx_ts`

`struct` | [arch/common/linux_sys.c:526](../../arch/common/linux_sys.c#L526)

```c
struct port_statx_ts
```

---

<a id="port_statx"></a>

### `port_statx`

`struct` | [arch/common/linux_sys.c:532](../../arch/common/linux_sys.c#L532)

```c
struct port_statx
```

---

<a id="port_sysinfo"></a>

### `port_sysinfo`

`struct` | [arch/common/linux_sys.c:559](../../arch/common/linux_sys.c#L559)

```c
struct port_sysinfo
```

---

<a id="port_timespec"></a>

### `port_timespec`

`struct` | [arch/common/linux_sys.c:575](../../arch/common/linux_sys.c#L575)

```c
struct port_timespec
```

---

## Functions

<a id="kfd_get"></a>

### `kfd_get`

`function` | [arch/common/linux_sys.c:179](../../arch/common/linux_sys.c#L179)

```c
KFILE *kfd_get(int fd)
```

Docstring: Borrow the KFILE behind fd with one extra reference.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

**Returns:** `KFILE *`

---

<a id="kfd_same_file"></a>

### `kfd_same_file`

`function` | [arch/common/linux_sys.c:187](../../arch/common/linux_sys.c#L187)

```c
int kfd_same_file(int fd, KFILE *f)
```

Docstring: 1 when fd still maps to f in the current descriptor table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `int`

---

<a id="kfd_claim_file"></a>

### `kfd_claim_file`

`function` | [arch/common/linux_sys.c:194](../../arch/common/linux_sys.c#L194)

```c
long kfd_claim_file(KFILE *f, int cloexec)
```

Docstring: Install a kernel-created description (epoll, pidfd) as a descriptor, honoring close-on-exec.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |
| `cloexec` | `int` |  |  |

**Returns:** `long`

---

<a id="port_files_new"></a>

### `port_files_new`

`function` | [arch/common/linux_sys.c:232](../../arch/common/linux_sys.c#L232)

```c
int port_files_new(int pid)
```

Docstring: Descriptor table of a task: a new one, a copy of the current one or the same one.

0 without memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_files_new`](#port_files_new) (arch/common/user.h:107).

---

<a id="port_files_fork"></a>

### `port_files_fork`

`function` | [arch/common/linux_sys.c:239](../../arch/common/linux_sys.c#L239)

```c
int port_files_fork(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="port_files_share"></a>

### `port_files_share`

`function` | [arch/common/linux_sys.c:254](../../arch/common/linux_sys.c#L254)

```c
void port_files_share(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="port_files_drop"></a>

### `port_files_drop`

`function` | [arch/common/linux_sys.c:259](../../arch/common/linux_sys.c#L259)

```c
void port_files_drop(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`port_syscall_finish`](#port_syscall_finish)

---

<a id="port_files_exec"></a>

### `port_files_exec`

`function` | [arch/common/linux_sys.c:272](../../arch/common/linux_sys.c#L272)

```c
void port_files_exec(void)
```

Docstring: Close what execve closes.

> **Inherited:** Documentation from [`port_files_exec`](#port_files_exec) (arch/common/user.h:112).

*Calls:* [`net_sys_fcntl`](headers.net.h.md#net_sys_fcntl)

---

<a id="port_syscall_start"></a>

### `port_syscall_start`

`function` | [arch/common/linux_sys.c:303](../../arch/common/linux_sys.c#L303)

```c
void port_syscall_start(int terminal)
```

Docstring: A foreground program starts with the terminal as a Linux login leaves it: line editing, echo and Ctrl+C.

The shell's own mode returns afterwards.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminal` | `int` |  |  |

*Calls:* [`tty_get_attrs`](headers.tty.h.md#tty_get_attrs), [`tty_reset_input`](headers.tty.h.md#tty_reset_input)

---

<a id="port_syscall_finish"></a>

### `port_syscall_finish`

`function` | [arch/common/linux_sys.c:314](../../arch/common/linux_sys.c#L314)

```c
void port_syscall_finish(int terminal)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminal` | `int` |  |  |

*Calls:* [`port_files_drop`](#port_files_drop), [`tty_reset_input`](headers.tty.h.md#tty_reset_input), [`tty_set_attrs`](headers.tty.h.md#tty_set_attrs)

---

<a id="port_user_out_ok"></a>

### `port_user_out_ok`

`function` | [arch/common/linux_sys.c:329](../../arch/common/linux_sys.c#L329)

```c
int port_user_out_ok(unsigned long p, unsigned long len)
```

Docstring: 1 when the program may write there; the pages exist then.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_user_out_ok`](#port_user_out_ok) (arch/common/user.h:114).

---

<a id="kfd_poll_revents"></a>

### `kfd_poll_revents`

`function` | [arch/common/linux_sys.c:1638](../../arch/common/linux_sys.c#L1638)

```c
int kfd_poll_revents(int fd)
```

Docstring: Readiness of a descriptor for net_sys_poll.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

**Returns:** `int`

*Calls:* [`proc_get`](headers.sched.h.md#proc_get), [`tty_ready`](headers.tty.h.md#tty_ready)

---

<a id="port_syscall"></a>

### `port_syscall`

`function` | [arch/common/linux_sys.c:1699](../../arch/common/linux_sys.c#L1699)

```c
long port_syscall(port_frame_t *fr)
```

Docstring: Dispatch the system call in f (PORT_NR_ARG, PORT_ARGS).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fr` | `port_frame_t *` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`port_syscall`](#port_syscall) (arch/common/user.h:99).

*Calls:* [`port_user_discard`](arch.common.user.c.md#port_user_discard), [`port_clear_tid`](arch.common.user.h.md#port_clear_tid), [`port_futex`](arch.common.user.h.md#port_futex), [`port_group_pid`](arch.common.user.h.md#port_group_pid), [`port_kill`](arch.common.user.h.md#port_kill), [`port_parent_pid`](arch.common.user.h.md#port_parent_pid), [`port_task_exit`](arch.common.user.h.md#port_task_exit), [`port_thread_id`](arch.common.user.h.md#port_thread_id), [`port_user_brk`](arch.common.user.h.md#port_user_brk), [`port_user_protect`](arch.common.user.h.md#port_user_protect), [`port_user_unmap`](arch.common.user.h.md#port_user_unmap), [`net_sys_recvmsg`](headers.net.h.md#net_sys_recvmsg) and 6 more

---

## Macros

<a id="e_noent"></a>

### `E_NOENT`

`macro` | [arch/common/linux_sys.c:25](../../arch/common/linux_sys.c#L25)

```c
#define E_NOENT
```

---

<a id="e_srch"></a>

### `E_SRCH`

`macro` | [arch/common/linux_sys.c:26](../../arch/common/linux_sys.c#L26)

```c
#define E_SRCH
```

---

<a id="e_child"></a>

### `E_CHILD`

`macro` | [arch/common/linux_sys.c:27](../../arch/common/linux_sys.c#L27)

```c
#define E_CHILD
```

---

<a id="e_badf"></a>

### `E_BADF`

`macro` | [arch/common/linux_sys.c:28](../../arch/common/linux_sys.c#L28)

```c
#define E_BADF
```

---

<a id="e_again"></a>

### `E_AGAIN`

`macro` | [arch/common/linux_sys.c:29](../../arch/common/linux_sys.c#L29)

```c
#define E_AGAIN
```

---

<a id="e_nomem"></a>

### `E_NOMEM`

`macro` | [arch/common/linux_sys.c:30](../../arch/common/linux_sys.c#L30)

```c
#define E_NOMEM
```

---

<a id="e_acces"></a>

### `E_ACCES`

`macro` | [arch/common/linux_sys.c:31](../../arch/common/linux_sys.c#L31)

```c
#define E_ACCES
```

---

<a id="e_notdir"></a>

### `E_NOTDIR`

`macro` | [arch/common/linux_sys.c:32](../../arch/common/linux_sys.c#L32)

```c
#define E_NOTDIR
```

---

<a id="e_isdir"></a>

### `E_ISDIR`

`macro` | [arch/common/linux_sys.c:33](../../arch/common/linux_sys.c#L33)

```c
#define E_ISDIR
```

---

<a id="e_inval"></a>

### `E_INVAL`

`macro` | [arch/common/linux_sys.c:34](../../arch/common/linux_sys.c#L34)

```c
#define E_INVAL
```

---

<a id="e_mfile"></a>

### `E_MFILE`

`macro` | [arch/common/linux_sys.c:35](../../arch/common/linux_sys.c#L35)

```c
#define E_MFILE
```

---

<a id="e_notty"></a>

### `E_NOTTY`

`macro` | [arch/common/linux_sys.c:36](../../arch/common/linux_sys.c#L36)

```c
#define E_NOTTY
```

---

<a id="e_spipe"></a>

### `E_SPIPE`

`macro` | [arch/common/linux_sys.c:37](../../arch/common/linux_sys.c#L37)

```c
#define E_SPIPE
```

---

<a id="e_rofs"></a>

### `E_ROFS`

`macro` | [arch/common/linux_sys.c:38](../../arch/common/linux_sys.c#L38)

```c
#define E_ROFS
```

---

<a id="e_range"></a>

### `E_RANGE`

`macro` | [arch/common/linux_sys.c:39](../../arch/common/linux_sys.c#L39)

```c
#define E_RANGE
```

---

<a id="e_nametoolong"></a>

### `E_NAMETOOLONG`

`macro` | [arch/common/linux_sys.c:40](../../arch/common/linux_sys.c#L40)

```c
#define E_NAMETOOLONG
```

---

<a id="e_nosys"></a>

### `E_NOSYS`

`macro` | [arch/common/linux_sys.c:41](../../arch/common/linux_sys.c#L41)

```c
#define E_NOSYS
```

---

<a id="e_notempty"></a>

### `E_NOTEMPTY`

`macro` | [arch/common/linux_sys.c:42](../../arch/common/linux_sys.c#L42)

```c
#define E_NOTEMPTY
```

---

<a id="e_io"></a>

### `E_IO`

`macro` | [arch/common/linux_sys.c:43](../../arch/common/linux_sys.c#L43)

```c
#define E_IO
```

---

<a id="e_opnotsupp"></a>

### `E_OPNOTSUPP`

`macro` | [arch/common/linux_sys.c:44](../../arch/common/linux_sys.c#L44)

```c
#define E_OPNOTSUPP
```

---

<a id="at_fdcwd"></a>

### `AT_FDCWD`

`macro` | [arch/common/linux_sys.c:46](../../arch/common/linux_sys.c#L46)

```c
#define AT_FDCWD
```

---

<a id="at_removedir"></a>

### `AT_REMOVEDIR`

`macro` | [arch/common/linux_sys.c:47](../../arch/common/linux_sys.c#L47)

```c
#define AT_REMOVEDIR
```

---

<a id="at_empty_path"></a>

### `AT_EMPTY_PATH`

`macro` | [arch/common/linux_sys.c:48](../../arch/common/linux_sys.c#L48)

```c
#define AT_EMPTY_PATH
```

---

<a id="o_wronly"></a>

### `O_WRONLY`

`macro` | [arch/common/linux_sys.c:49](../../arch/common/linux_sys.c#L49)

```c
#define O_WRONLY
```

---

<a id="o_rdwr"></a>

### `O_RDWR`

`macro` | [arch/common/linux_sys.c:50](../../arch/common/linux_sys.c#L50)

```c
#define O_RDWR
```

---

<a id="o_creat"></a>

### `O_CREAT`

`macro` | [arch/common/linux_sys.c:51](../../arch/common/linux_sys.c#L51)

```c
#define O_CREAT
```

---

<a id="o_append"></a>

### `O_APPEND`

`macro` | [arch/common/linux_sys.c:52](../../arch/common/linux_sys.c#L52)

```c
#define O_APPEND
```

---

<a id="ufd_max"></a>

### `UFD_MAX`

`macro` | [arch/common/linux_sys.c:55](../../arch/common/linux_sys.c#L55)

```c
#define UFD_MAX
```

Docstring: Files are numbered below NET_FD_BASE, where sockets begin.

---

<a id="sockets"></a>

### `SOCKETS`

`macro` | [arch/common/linux_sys.c:56](../../arch/common/linux_sys.c#L56)

```c
#define SOCKETS
```

---

<a id="poll_max"></a>

### `POLL_MAX`

`macro` | [arch/common/linux_sys.c:57](../../arch/common/linux_sys.c#L57)

```c
#define POLL_MAX
```

---

<a id="o_cloexec"></a>

### `O_CLOEXEC`

`macro` | [arch/common/linux_sys.c:58](../../arch/common/linux_sys.c#L58)

```c
#define O_CLOEXEC
```

---

<a id="o_nonblock"></a>

### `O_NONBLOCK`

`macro` | [arch/common/linux_sys.c:59](../../arch/common/linux_sys.c#L59)

```c
#define O_NONBLOCK
```

---

<a id="fd_cloexec"></a>

### `FD_CLOEXEC`

`macro` | [arch/common/linux_sys.c:60](../../arch/common/linux_sys.c#L60)

```c
#define FD_CLOEXEC
```

---

<a id="efd_semaphore"></a>

### `EFD_SEMAPHORE`

`macro` | [arch/common/linux_sys.c:61](../../arch/common/linux_sys.c#L61)

```c
#define EFD_SEMAPHORE
```

---

<a id="iov_max"></a>

### `IOV_MAX`

`macro` | [arch/common/linux_sys.c:62](../../arch/common/linux_sys.c#L62)

```c
#define IOV_MAX
```

---

<a id="dents_max"></a>

### `DENTS_MAX`

`macro` | [arch/common/linux_sys.c:63](../../arch/common/linux_sys.c#L63)

```c
#define DENTS_MAX
```

---

<a id="stat_bytes"></a>

### `STAT_BYTES`

`macro` | [arch/common/linux_sys.c:64](../../arch/common/linux_sys.c#L64)

```c
#define STAT_BYTES
```

---

<a id="stat_block"></a>

### `STAT_BLOCK`

`macro` | [arch/common/linux_sys.c:65](../../arch/common/linux_sys.c#L65)

```c
#define STAT_BLOCK
```

---

<a id="s_ifchr_tty"></a>

### `S_IFCHR_TTY`

`macro` | [arch/common/linux_sys.c:66](../../arch/common/linux_sys.c#L66)

```c
#define S_IFCHR_TTY
```

---

<a id="s_ififo_pipe"></a>

### `S_IFIFO_PIPE`

`macro` | [arch/common/linux_sys.c:67](../../arch/common/linux_sys.c#L67)

```c
#define S_IFIFO_PIPE
```

---

<a id="s_ifreg_default"></a>

### `S_IFREG_DEFAULT`

`macro` | [arch/common/linux_sys.c:68](../../arch/common/linux_sys.c#L68)

```c
#define S_IFREG_DEFAULT
```

---

<a id="s_ifreg_exec"></a>

### `S_IFREG_EXEC`

`macro` | [arch/common/linux_sys.c:69](../../arch/common/linux_sys.c#L69)

```c
#define S_IFREG_EXEC
```

---

<a id="s_ifdir_default"></a>

### `S_IFDIR_DEFAULT`

`macro` | [arch/common/linux_sys.c:70](../../arch/common/linux_sys.c#L70)

```c
#define S_IFDIR_DEFAULT
```

---

<a id="uts_field"></a>

### `UTS_FIELD`

`macro` | [arch/common/linux_sys.c:71](../../arch/common/linux_sys.c#L71)

```c
#define UTS_FIELD
```

---

<a id="termios_bytes"></a>

### `TERMIOS_BYTES`

`macro` | [arch/common/linux_sys.c:72](../../arch/common/linux_sys.c#L72)

```c
#define TERMIOS_BYTES
```

---

<a id="tcgets"></a>

### `TCGETS`

`macro` | [arch/common/linux_sys.c:73](../../arch/common/linux_sys.c#L73)

```c
#define TCGETS
```

---

<a id="tcsets"></a>

### `TCSETS`

`macro` | [arch/common/linux_sys.c:74](../../arch/common/linux_sys.c#L74)

```c
#define TCSETS
```

---

<a id="tcsetsf"></a>

### `TCSETSF`

`macro` | [arch/common/linux_sys.c:75](../../arch/common/linux_sys.c#L75)

```c
#define TCSETSF
```

---

<a id="tcgets2"></a>

### `TCGETS2`

`macro` | [arch/common/linux_sys.c:77](../../arch/common/linux_sys.c#L77)

```c
#define TCGETS2
```

Docstring: The requests newer C libraries use: termios with two speeds.

---

<a id="tcsets2"></a>

### `TCSETS2`

`macro` | [arch/common/linux_sys.c:78](../../arch/common/linux_sys.c#L78)

```c
#define TCSETS2
```

---

<a id="tcsetsf2"></a>

### `TCSETSF2`

`macro` | [arch/common/linux_sys.c:79](../../arch/common/linux_sys.c#L79)

```c
#define TCSETSF2
```

---

<a id="termios2_bytes"></a>

### `TERMIOS2_BYTES`

`macro` | [arch/common/linux_sys.c:80](../../arch/common/linux_sys.c#L80)

```c
#define TERMIOS2_BYTES
```

---

<a id="termios2_speed_at"></a>

### `TERMIOS2_SPEED_AT`

`macro` | [arch/common/linux_sys.c:81](../../arch/common/linux_sys.c#L81)

```c
#define TERMIOS2_SPEED_AT
```

---

<a id="terminal_speed"></a>

### `TERMINAL_SPEED`

`macro` | [arch/common/linux_sys.c:82](../../arch/common/linux_sys.c#L82)

```c
#define TERMINAL_SPEED
```

---

<a id="tiocgwinsz"></a>

### `TIOCGWINSZ`

`macro` | [arch/common/linux_sys.c:83](../../arch/common/linux_sys.c#L83)

```c
#define TIOCGWINSZ
```

---

<a id="f_dupfd"></a>

### `F_DUPFD`

`macro` | [arch/common/linux_sys.c:84](../../arch/common/linux_sys.c#L84)

```c
#define F_DUPFD
```

---

<a id="f_getfd"></a>

### `F_GETFD`

`macro` | [arch/common/linux_sys.c:85](../../arch/common/linux_sys.c#L85)

```c
#define F_GETFD
```

---

<a id="f_setfd"></a>

### `F_SETFD`

`macro` | [arch/common/linux_sys.c:86](../../arch/common/linux_sys.c#L86)

```c
#define F_SETFD
```

---

<a id="f_getfl"></a>

### `F_GETFL`

`macro` | [arch/common/linux_sys.c:87](../../arch/common/linux_sys.c#L87)

```c
#define F_GETFL
```

---

<a id="f_setfl"></a>

### `F_SETFL`

`macro` | [arch/common/linux_sys.c:88](../../arch/common/linux_sys.c#L88)

```c
#define F_SETFL
```

---

<a id="f_dupfd_cloexec"></a>

### `F_DUPFD_CLOEXEC`

`macro` | [arch/common/linux_sys.c:89](../../arch/common/linux_sys.c#L89)

```c
#define F_DUPFD_CLOEXEC
```

---

<a id="map_fixed"></a>

### `MAP_FIXED`

`macro` | [arch/common/linux_sys.c:90](../../arch/common/linux_sys.c#L90)

```c
#define MAP_FIXED
```

---

<a id="map_anonymous"></a>

### `MAP_ANONYMOUS`

`macro` | [arch/common/linux_sys.c:91](../../arch/common/linux_sys.c#L91)

```c
#define MAP_ANONYMOUS
```

---

<a id="clock_realtime"></a>

### `CLOCK_REALTIME`

`macro` | [arch/common/linux_sys.c:92](../../arch/common/linux_sys.c#L92)

```c
#define CLOCK_REALTIME
```

---

<a id="clock_realtime_coarse"></a>

### `CLOCK_REALTIME_COARSE`

`macro` | [arch/common/linux_sys.c:93](../../arch/common/linux_sys.c#L93)

```c
#define CLOCK_REALTIME_COARSE
```

---

<a id="clock_max"></a>

### `CLOCK_MAX`

`macro` | [arch/common/linux_sys.c:94](../../arch/common/linux_sys.c#L94)

```c
#define CLOCK_MAX
```

---

<a id="ns_per_us"></a>

### `NS_PER_US`

`macro` | [arch/common/linux_sys.c:95](../../arch/common/linux_sys.c#L95)

```c
#define NS_PER_US
```

---

<a id="us_per_s"></a>

### `US_PER_S`

`macro` | [arch/common/linux_sys.c:96](../../arch/common/linux_sys.c#L96)

```c
#define US_PER_S
```

---

<a id="rlimit_data"></a>

### `RLIMIT_DATA`

`macro` | [arch/common/linux_sys.c:97](../../arch/common/linux_sys.c#L97)

```c
#define RLIMIT_DATA
```

---

<a id="rlimit_stack"></a>

### `RLIMIT_STACK`

`macro` | [arch/common/linux_sys.c:98](../../arch/common/linux_sys.c#L98)

```c
#define RLIMIT_STACK
```

---

<a id="rlimit_core"></a>

### `RLIMIT_CORE`

`macro` | [arch/common/linux_sys.c:99](../../arch/common/linux_sys.c#L99)

```c
#define RLIMIT_CORE
```

---

<a id="madv_dontneed"></a>

### `MADV_DONTNEED`

`macro` | [arch/common/linux_sys.c:100](../../arch/common/linux_sys.c#L100)

```c
#define MADV_DONTNEED
```

---

<a id="close_range_cloexec"></a>

### `CLOSE_RANGE_CLOEXEC`

`macro` | [arch/common/linux_sys.c:101](../../arch/common/linux_sys.c#L101)

```c
#define CLOSE_RANGE_CLOEXEC
```

---

<a id="rlimit_nofile"></a>

### `RLIMIT_NOFILE`

`macro` | [arch/common/linux_sys.c:102](../../arch/common/linux_sys.c#L102)

```c
#define RLIMIT_NOFILE
```

---

<a id="rlimit_stack_bytes"></a>

### `RLIMIT_STACK_BYTES`

`macro` | [arch/common/linux_sys.c:103](../../arch/common/linux_sys.c#L103)

```c
#define RLIMIT_STACK_BYTES
```

---

<a id="poll_in"></a>

### `POLL_IN`

`macro` | [arch/common/linux_sys.c:104](../../arch/common/linux_sys.c#L104)

```c
#define POLL_IN
```

---

<a id="poll_out"></a>

### `POLL_OUT`

`macro` | [arch/common/linux_sys.c:105](../../arch/common/linux_sys.c#L105)

```c
#define POLL_OUT
```

---

<a id="poll_nval"></a>

### `POLL_NVAL`

`macro` | [arch/common/linux_sys.c:106](../../arch/common/linux_sys.c#L106)

```c
#define POLL_NVAL
```

---

<a id="clone_parent_tid"></a>

### `CLONE_PARENT_TID`

`macro` | [arch/common/linux_sys.c:108](../../arch/common/linux_sys.c#L108)

```c
#define CLONE_PARENT_TID
```

Docstring: clone flags that name a place for the thread id.

---

<a id="clone_child_tid"></a>

### `CLONE_CHILD_TID`

`macro` | [arch/common/linux_sys.c:109](../../arch/common/linux_sys.c#L109)

```c
#define CLONE_CHILD_TID
```

---

<a id="spawn_args_max"></a>

### `SPAWN_ARGS_MAX`

`macro` | [arch/common/linux_sys.c:110](../../arch/common/linux_sys.c#L110)

```c
#define SPAWN_ARGS_MAX
```

---

<a id="spawn_text_max"></a>

### `SPAWN_TEXT_MAX`

`macro` | [arch/common/linux_sys.c:111](../../arch/common/linux_sys.c#L111)

```c
#define SPAWN_TEXT_MAX
```

---

<a id="game_buffer_bytes"></a>

### `GAME_BUFFER_BYTES`

`macro` | [arch/common/linux_sys.c:112](../../arch/common/linux_sys.c#L112)

```c
#define GAME_BUFFER_BYTES
```

---

<a id="ufd"></a>

### `ufd`

`macro` | [arch/common/linux_sys.c:130](../../arch/common/linux_sys.c#L130)

```c
#define ufd
```

---

<a id="port_utime_now"></a>

### `PORT_UTIME_NOW`

`macro` | [arch/common/linux_sys.c:498](../../arch/common/linux_sys.c#L498)

```c
#define PORT_UTIME_NOW
```

---

<a id="port_utime_omit"></a>

### `PORT_UTIME_OMIT`

`macro` | [arch/common/linux_sys.c:499](../../arch/common/linux_sys.c#L499)

```c
#define PORT_UTIME_OMIT
```

---

<a id="port_statfs_bytes"></a>

### `PORT_STATFS_BYTES`

`macro` | [arch/common/linux_sys.c:500](../../arch/common/linux_sys.c#L500)

```c
#define PORT_STATFS_BYTES
```

---

<a id="port_statx_bytes"></a>

### `PORT_STATX_BYTES`

`macro` | [arch/common/linux_sys.c:501](../../arch/common/linux_sys.c#L501)

```c
#define PORT_STATX_BYTES
```

---

<a id="port_rusage_bytes"></a>

### `PORT_RUSAGE_BYTES`

`macro` | [arch/common/linux_sys.c:502](../../arch/common/linux_sys.c#L502)

```c
#define PORT_RUSAGE_BYTES
```

---

<a id="port_sysinfo_bytes"></a>

### `PORT_SYSINFO_BYTES`

`macro` | [arch/common/linux_sys.c:503](../../arch/common/linux_sys.c#L503)

```c
#define PORT_SYSINFO_BYTES
```

---

<a id="port_siginfo_bytes"></a>

### `PORT_SIGINFO_BYTES`

`macro` | [arch/common/linux_sys.c:504](../../arch/common/linux_sys.c#L504)

```c
#define PORT_SIGINFO_BYTES
```

---

<a id="port_at_symlink_nofollow"></a>

### `PORT_AT_SYMLINK_NOFOLLOW`

`macro` | [arch/common/linux_sys.c:505](../../arch/common/linux_sys.c#L505)

```c
#define PORT_AT_SYMLINK_NOFOLLOW
```

---

<a id="port_at_eaccess"></a>

### `PORT_AT_EACCESS`

`macro` | [arch/common/linux_sys.c:506](../../arch/common/linux_sys.c#L506)

```c
#define PORT_AT_EACCESS
```

---

<a id="port_pidfd_nonblock"></a>

### `PORT_PIDFD_NONBLOCK`

`macro` | [arch/common/linux_sys.c:507](../../arch/common/linux_sys.c#L507)

```c
#define PORT_PIDFD_NONBLOCK
```

---

<a id="port_ramfs_magic"></a>

### `PORT_RAMFS_MAGIC`

`macro` | [arch/common/linux_sys.c:508](../../arch/common/linux_sys.c#L508)

```c
#define PORT_RAMFS_MAGIC
```

---

<a id="port_rlimit_hz"></a>

### `PORT_RLIMIT_HZ`

`macro` | [arch/common/linux_sys.c:509](../../arch/common/linux_sys.c#L509)

```c
#define PORT_RLIMIT_HZ
```

---

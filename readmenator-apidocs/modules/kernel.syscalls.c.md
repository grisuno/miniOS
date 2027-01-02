# `kernel/syscalls.c`

> Source: [kernel/syscalls.c:1](../../kernel/syscalls.c#L1) | language `c` | coverage 14.8% | [API index](../index.md)

syscalls.c - Linux x86-64 syscall dispatcher and SYS_SPAWN.

## Contents

- **Structs:** [`minios_syscall_entry_t`](#minios_syscall_entry_t), [`kiovec`](#kiovec), [`linux_timespec`](#linux_timespec), [`linux_statx_ts`](#linux_statx_ts), [`linux_statx_buf`](#linux_statx_buf), [`linux_statfs_buf`](#linux_statfs_buf), [`linux_sysinfo_buf`](#linux_sysinfo_buf), [`sc_extra_name`](#sc_extra_name), [`sc_record`](#sc_record), [`sc_log`](#sc_log)
- **Functions:** [`kfd_view_root`](#kfd_view_root), [`kfd_get`](#kfd_get), [`kfd_put`](#kfd_put), [`kfd_same_file`](#kfd_same_file), [`untouched`](#untouched), [`NULL`](#null), [`kfd_view_cloexec`](#kfd_view_cloexec), [`by`](#by), [`wall_us_now`](#wall_us_now), [`syscall_trace_enabled`](#syscall_trace_enabled), [`syscall_trace_set`](#syscall_trace_set), [`syscall_trace_verbose_enabled`](#syscall_trace_verbose_enabled), [`syscall_trace_verbose_set`](#syscall_trace_verbose_set), [`syscall_trace_shown`](#syscall_trace_shown), [`unchanged`](#unchanged), [`EAGAIN`](#eagain), [`EOF`](#eof), [`cwd`](#cwd), [`kfd_poll_revents`](#kfd_poll_revents), [`split`](#split), [`first`](#first), [`node`](#node), [`FIONREAD`](#fionread), [`clock`](#clock), [`clock_gettime`](#clock_gettime), [`long`](#long), [`syscall_name`](#syscall_name), [`sc_record_dump`](#sc_record_dump), [`ksyscall`](#ksyscall), [`user_range_ok`](#user_range_ok), [`Discipline`](#discipline), [`products`](#products), [`readlink`](#readlink), [`proc_spawn_elf`](#proc_spawn_elf)
- **Macros:** [`MINIOS_SYSCALL_BASE`](#minios_syscall_base), [`MINIOS_SYSCALL_COUNT`](#minios_syscall_count), [`SYSCALL_TRACE`](#syscall_trace), [`SYS_NOISY_TIME`](#sys_noisy_time), [`SYS_NOISY_KBD`](#sys_noisy_kbd), [`SYS_NOISY_MOUSE`](#sys_noisy_mouse), [`SYS_NOISY_GETC_RAW`](#sys_noisy_getc_raw), [`CONSOLE_WRITE_CHUNK`](#console_write_chunk), [`LINUX_AT_FDCWD`](#linux_at_fdcwd), [`LINUX_O_RDONLY`](#linux_o_rdonly), [`LINUX_O_WRONLY`](#linux_o_wronly), [`LINUX_O_RDWR`](#linux_o_rdwr), [`LINUX_O_APPEND`](#linux_o_append), [`LINUX_O_NONBLOCK`](#linux_o_nonblock), [`LINUX_O_DIRECT`](#linux_o_direct), [`LINUX_O_CLOEXEC`](#linux_o_cloexec), [`LINUX_FD_CLOEXEC`](#linux_fd_cloexec), [`LINUX_F_DUPFD`](#linux_f_dupfd), [`LINUX_F_GETFD`](#linux_f_getfd), [`LINUX_F_SETFD`](#linux_f_setfd), [`LINUX_F_GETFL`](#linux_f_getfl), [`LINUX_F_SETFL`](#linux_f_setfl), [`LINUX_F_DUPFD_CLOEXEC`](#linux_f_dupfd_cloexec), [`LINUX_CLOSE_RANGE_UNSHARE`](#linux_close_range_unshare), [`LINUX_CLOSE_RANGE_CLOEXEC`](#linux_close_range_cloexec), [`LINUX_EFD_SEMAPHORE`](#linux_efd_semaphore), [`LINUX_EFD_NONBLOCK`](#linux_efd_nonblock), [`LINUX_EFD_CLOEXEC`](#linux_efd_cloexec), [`FD_STD_COUNT`](#fd_std_count), [`LINUX_MAP_SHARED`](#linux_map_shared), [`LINUX_MAP_PRIVATE`](#linux_map_private), [`LINUX_MAP_FIXED`](#linux_map_fixed), [`LINUX_MAP_ANONYMOUS`](#linux_map_anonymous), [`LINUX_MREMAP_MAYMOVE`](#linux_mremap_maymove), [`LINUX_MREMAP_FIXED`](#linux_mremap_fixed), [`LINUX_TCGETS`](#linux_tcgets), [`LINUX_TCSETS`](#linux_tcsets), [`LINUX_TCSETSW`](#linux_tcsetsw), [`LINUX_TCSETSF`](#linux_tcsetsf), [`LINUX_TIOCGWINSZ`](#linux_tiocgwinsz), [`LINUX_FIONREAD`](#linux_fionread), [`LINUX_FIONBIO`](#linux_fionbio), [`LINUX_FIONCLEX`](#linux_fionclex), [`LINUX_FIOCLEX`](#linux_fioclex), [`LINUX_TCGETS2`](#linux_tcgets2), [`LINUX_TCSETS2`](#linux_tcsets2), [`LINUX_TCSETSW2`](#linux_tcsetsw2), [`LINUX_TCSETSF2`](#linux_tcsetsf2), [`LINUX_ENOTTY`](#linux_enotty), [`LINUX_WINSIZE_LEN`](#linux_winsize_len), [`LINUX_TERMIOS_LEN`](#linux_termios_len), [`LINUX_TERMIOS2_LEN`](#linux_termios2_len), [`LINUX_IOCTL_INT`](#linux_ioctl_int), [`LINUX_RLIMIT_CPU`](#linux_rlimit_cpu), [`LINUX_RLIMIT_STACK`](#linux_rlimit_stack), [`LINUX_RLIMIT_NOFILE`](#linux_rlimit_nofile), [`LINUX_RLIMIT_AS`](#linux_rlimit_as), [`LINUX_RLIMIT_NLIMITS`](#linux_rlimit_nlimits), [`LINUX_RLIM_INFINITY`](#linux_rlim_infinity), [`LINUX_RLIMIT_PAIR`](#linux_rlimit_pair), [`LINUX_RLIMIT_TICKS_PER_S`](#linux_rlimit_ticks_per_s), [`LINUX_CPUMASK_BYTES`](#linux_cpumask_bytes), [`LINUX_CLOCK_REALTIME`](#linux_clock_realtime), [`LINUX_CLOCK_MONOTONIC`](#linux_clock_monotonic), [`LINUX_CLOCK_BOOTTIME`](#linux_clock_boottime), [`LINUX_TIMER_ABSTIME`](#linux_timer_abstime), [`LINUX_NS_PER_US`](#linux_ns_per_us), [`LINUX_US_PER_S`](#linux_us_per_s), [`LINUX_NS_PER_S`](#linux_ns_per_s), [`LINUX_SLEEP_MAX_S`](#linux_sleep_max_s), [`NAP_TICK_US`](#nap_tick_us), [`PROC_SELF_EXE`](#proc_self_exe), [`LINUX_STAT_BYTES`](#linux_stat_bytes), [`LINUX_STAT_WORDS`](#linux_stat_words), [`LINUX_STATX_BYTES`](#linux_statx_bytes), [`LINUX_STATFS_BYTES`](#linux_statfs_bytes), [`LINUX_STAT_BLOCK`](#linux_stat_block), [`LINUX_STAT_BLKSIZE`](#linux_stat_blksize), [`LINUX_STATX_BASIC_STATS`](#linux_statx_basic_stats), [`LINUX_STATX_SYNC_MASK`](#linux_statx_sync_mask), [`LINUX_AT_EACCESS`](#linux_at_eaccess), [`LINUX_AT_EMPTY_PATH`](#linux_at_empty_path), [`LINUX_AT_SYMLINK_NOFOLLOW`](#linux_at_symlink_nofollow), [`LINUX_UTIME_NOW`](#linux_utime_now), [`LINUX_UTIME_OMIT`](#linux_utime_omit), [`LINUX_RAMFS_MAGIC`](#linux_ramfs_magic), [`LINUX_ADVICE_MAX`](#linux_advice_max), [`LINUX_S_IFCHR_DEV`](#linux_s_ifchr_dev), [`LINUX_S_IFDIR_MODE`](#linux_s_ifdir_mode), [`LINUX_S_IFREG_MODE`](#linux_s_ifreg_mode), [`LINUX_S_IFLNK_MODE`](#linux_s_iflnk_mode), [`LINUX_S_IFSOCK_MODE`](#linux_s_ifsock_mode), [`LINUX_S_IFIFO_MODE`](#linux_s_ififo_mode), [`LINUX_S_IFCHR_MODE`](#linux_s_ifchr_mode), [`LINUX_PIDFD_NONBLOCK`](#linux_pidfd_nonblock), [`LINUX_PIDFD_SIGNAL_THREAD`](#linux_pidfd_signal_thread), [`LINUX_PIDFD_SIGNAL_TGROUP`](#linux_pidfd_signal_tgroup), [`LINUX_SYSINFO_BYTES`](#linux_sysinfo_bytes), [`LINUX_SIGINFO_BYTES`](#linux_siginfo_bytes), [`LINUX_SYSCALL_COUNT`](#linux_syscall_count), [`SC_EXTRA_COUNT`](#sc_extra_count), [`TRACE_HINT_NONE`](#trace_hint_none), [`TRACE_HINT_PATH`](#trace_hint_path), [`SC_RECORD_LEN`](#sc_record_len)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class minios_syscall_entry_t
    <<struct>> minios_syscall_entry_t
    class kiovec
    <<struct>> kiovec
    class linux_timespec
    <<struct>> linux_timespec
    class linux_statx_ts
    <<struct>> linux_statx_ts
    class linux_statx_buf
    <<struct>> linux_statx_buf
    class linux_statfs_buf
    <<struct>> linux_statfs_buf
    class linux_sysinfo_buf
    <<struct>> linux_sysinfo_buf
    class sc_extra_name
    <<struct>> sc_extra_name
    class sc_record
    <<struct>> sc_record
    class sc_log
    <<struct>> sc_log
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_syscalls_c__untouched(["untouched"])
    n_kernel_syscalls_c__kfd_view_root(["kfd_view_root"])
    n_kernel_syscalls_c__LINUX_AT_FDCWD(["LINUX_AT_FDCWD"])
    n_kernel_syscalls_c__kfd_get(["kfd_get"])
    n_kernel_syscalls_c__kfd_put(["kfd_put"])
    n_kernel_syscalls_c__kfd_poll_revents(["kfd_poll_revents"])
    n_kernel_syscalls_c__FIONREAD(["FIONREAD"])
    n_kernel_syscalls_c__ksyscall(["ksyscall"])
    n_kernel_syscalls_c__sc_record(["sc_record"])
    n_kernel_syscalls_c__syscall_name(["syscall_name"])
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_kernel_syscalls_c__kfd_same_file(["kfd_same_file"])
    n_headers_sched_h__kfd_view_copy["sched.kfd_view_copy"]
    n_kernel_syscalls_c__NULL(["NULL"])
    n_headers_sched_h__kfd_view_release["sched.kfd_view_release"]
    n_kernel_syscalls_c__kfd_view_cloexec(["kfd_view_cloexec"])
    n_kernel_syscalls_c__wall_us_now(["wall_us_now"])
    n_headers_ktime_h__wall_us_from_parts["ktime.wall_us_from_parts"]
    n_kernel_syscalls_c__untouched --> n_kernel_syscalls_c__kfd_view_root
    n_kernel_syscalls_c__LINUX_AT_FDCWD --> n_kernel_syscalls_c__kfd_get
    n_kernel_syscalls_c__LINUX_AT_FDCWD --> n_kernel_syscalls_c__kfd_put
    n_kernel_syscalls_c__kfd_poll_revents --> n_kernel_syscalls_c__kfd_get
    n_kernel_syscalls_c__kfd_poll_revents --> n_kernel_syscalls_c__kfd_put
    n_kernel_syscalls_c__FIONREAD --> n_kernel_syscalls_c__kfd_get
    n_kernel_syscalls_c__FIONREAD --> n_kernel_syscalls_c__kfd_put
    n_kernel_syscalls_c__ksyscall --> n_kernel_syscalls_c__sc_record
    n_kernel_syscalls_c__ksyscall --> n_kernel_syscalls_c__syscall_name
    n_kernel_syscalls_c__kfd_get -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_syscalls_c__kfd_get -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_syscalls_c__kfd_put -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_syscalls_c__kfd_put -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_syscalls_c__kfd_same_file -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_syscalls_c__kfd_same_file -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_syscalls_c__untouched -.-> n_headers_sched_h__kfd_view_copy
    n_kernel_syscalls_c__untouched -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_syscalls_c__untouched -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_syscalls_c__NULL -.-> n_headers_sched_h__kfd_view_release
    n_kernel_syscalls_c__NULL -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_syscalls_c__NULL -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_syscalls_c__kfd_view_cloexec -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_syscalls_c__kfd_view_cloexec -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_syscalls_c__wall_us_now -.-> n_headers_ktime_h__wall_us_from_parts
```

## Structs

<a id="minios_syscall_entry_t"></a>

### `minios_syscall_entry_t`

`struct` | [kernel/syscalls.c:255](../../kernel/syscalls.c#L255)

```c
typedef struct
```

---

<a id="kiovec"></a>

### `kiovec`

`struct` `const` | [kernel/syscalls.c:691](../../kernel/syscalls.c#L691)

```c
struct kiovec { const char *iov_base; unsigned long iov_len; };
```

---

<a id="linux_timespec"></a>

### `linux_timespec`

`struct` | [kernel/syscalls.c:2964](../../kernel/syscalls.c#L2964)

```c
struct linux_timespec
```

---

<a id="linux_statx_ts"></a>

### `linux_statx_ts`

`struct` | [kernel/syscalls.c:2969](../../kernel/syscalls.c#L2969)

```c
struct linux_statx_ts
```

---

<a id="linux_statx_buf"></a>

### `linux_statx_buf`

`struct` | [kernel/syscalls.c:2975](../../kernel/syscalls.c#L2975)

```c
struct linux_statx_buf
```

---

<a id="linux_statfs_buf"></a>

### `linux_statfs_buf`

`struct` | [kernel/syscalls.c:3002](../../kernel/syscalls.c#L3002)

```c
struct linux_statfs_buf
```

---

<a id="linux_sysinfo_buf"></a>

### `linux_sysinfo_buf`

`struct` | [kernel/syscalls.c:3634](../../kernel/syscalls.c#L3634)

```c
struct linux_sysinfo_buf
```

---

<a id="sc_extra_name"></a>

### `sc_extra_name`

`struct` `const` | [kernel/syscalls.c:3872](../../kernel/syscalls.c#L3872)

```c
struct sc_extra_name { long n; const char *name; };
```

strace-style name resolver: Linux table first, then the MiniOS window, then the out-of-table Linux numbers the dispatcher answers (openat, newfstatat, clock_gettime, ...).

The tail is a data table, not a switch: a `case N:` ladder would trip tools/check_abi_numbers.py (its CASE_RE parses every `case N:` in this file as a dispatch site) and forces a comment per number to satisfy Rule C. Unknown numbers stay numeric so a new stub never prints a wrong name.

---

<a id="sc_record"></a>

### `sc_record`

`struct` | [kernel/syscalls.c:3957](../../kernel/syscalls.c#L3957)

```c
struct sc_record { long n, a1, a2, a3, ret; };
```

Syscall flight recorder: each process's last SC_RECORD_LEN syscalls (number, first three arguments, result), written on every call with no I/O so it never perturbs timing the way tracing does.

Per process, so a busy poll loop elsewhere cannot flush a dying worker's history; kept after exit until the slot is reused. The exception dump prints the * faulting process's log and `sclog <pid>` any process's. Heap-owned. define SC_RECORD_LEN 32

---

<a id="sc_log"></a>

### `sc_log`

`struct` | [kernel/syscalls.c:3958](../../kernel/syscalls.c#L3958)

```c
struct sc_log { unsigned long next; struct sc_record r[SC_RECORD_LEN]; };
```

---

## Functions

<a id="kfd_view_root"></a>

### `kfd_view_root`

`function` | [kernel/syscalls.c:75](../../kernel/syscalls.c#L75)

```c
kfd_view_t *kfd_view_root(void)
```

Docstring: Static root view (shell pid 0, pids without their own): entries are the historical shared table, never freed.

**Returns:** `kfd_view_t *`

*Called by:* [`untouched`](#untouched)

---

<a id="kfd_get"></a>

### `kfd_get`

`function` | [kernel/syscalls.c:94](../../kernel/syscalls.c#L94)

```c
KFILE *kfd_get(int fd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

**Returns:** `KFILE *`

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

*Called by:* [`FIONREAD`](#fionread), [`LINUX_AT_FDCWD`](#linux_at_fdcwd), [`kfd_poll_revents`](#kfd_poll_revents)

---

<a id="kfd_put"></a>

### `kfd_put`

`function` | [kernel/syscalls.c:107](../../kernel/syscalls.c#L107)

```c
void kfd_put(KFILE *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `KFILE *` |  |  |

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

*Called by:* [`FIONREAD`](#fionread), [`LINUX_AT_FDCWD`](#linux_at_fdcwd), [`kfd_poll_revents`](#kfd_poll_revents)

---

<a id="kfd_same_file"></a>

### `kfd_same_file`

`function` | [kernel/syscalls.c:120](../../kernel/syscalls.c#L120)

```c
int kfd_same_file(int fd, KFILE *f)
```

Docstring: 1 when fd still maps to f in the caller's view; epoll uses this under its own lock to detect close or descriptor reuse.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `f` | `KFILE *` |  |  |

**Returns:** `int`

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="untouched"></a>

### `untouched`

`function` | [kernel/syscalls.c:156](../../kernel/syscalls.c#L156)

```c
* child untouched (caller refuses fail-closed). */ int kfd_view_copy(proc_t *child, proc_t *parent)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closed` | `caller refuses fail-` |  |  |

**Returns:** `* child`

*Calls:* [`kfd_view_copy`](headers.sched.h.md#kfd_view_copy), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore), [`kfd_view_root`](#kfd_view_root)

---

<a id="null"></a>

### `NULL`

`function` | [kernel/syscalls.c:183](../../kernel/syscalls.c#L183)

```c
* on NULL (already released or never owned). */ void kfd_view_release(proc_t *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `owned` | `already released or never` |  |  |

**Returns:** `* on`

*Calls:* [`kfd_view_release`](headers.sched.h.md#kfd_view_release), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="kfd_view_cloexec"></a>

### `kfd_view_cloexec`

`function` | [kernel/syscalls.c:214](../../kernel/syscalls.c#L214)

```c
void kfd_view_cloexec(void)
```

Docstring: Close every CLOEXEC fd in the caller's own view (execve: the image is replaced, marked descriptors must not survive).

Runs on the live view entries with the same ref discipline as close.

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="by"></a>

### `by`

`function` | [kernel/syscalls.c:242](../../kernel/syscalls.c#L242)

```c
* is indexed by (syscall_number - 200). New syscalls are added by: * 1. Adding a MINIOS_SYS_* constant to progs/minios_abi.h * 2. Implementing a static long sys_*(long a1, ..., long a6) function here
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_number` |  |  |  |

**Returns:** `* is indexed`

---

<a id="wall_us_now"></a>

### `wall_us_now`

`function` | [kernel/syscalls.c:273](../../kernel/syscalls.c#L273)

```c
unsigned long wall_us_now(void)
```

wall_us_now: RTC-anchored wall clock in microseconds (Phase 0.2/0.3).

The RTC gives whole seconds; the fraction is the free-running ktime_us rebased at every RTC second edge, so successive reads order correctly across the edge. Shared by gettimeofday (96), clock_gettime (228) and the shell [`clock`](#clock) builtin: one source, never three disagreeing clocks. On RTC failure the base stays 0 and time reads as small uptime-like values; callers that need an epoch treat 0 as "no clock".

**Returns:** `unsigned long`

*Calls:* [`wall_us_from_parts`](headers.ktime.h.md#wall_us_from_parts), [`rtc_wall_seconds`](headers.rtc.h.md#rtc_wall_seconds)

---

<a id="syscall_trace_enabled"></a>

### `syscall_trace_enabled`

`function` | [kernel/syscalls.c:703](../../kernel/syscalls.c#L703)

```c
long syscall_trace_enabled(void)
```

**Returns:** `long`

---

<a id="syscall_trace_set"></a>

### `syscall_trace_set`

`function` | [kernel/syscalls.c:704](../../kernel/syscalls.c#L704)

```c
void syscall_trace_set(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="syscall_trace_verbose_enabled"></a>

### `syscall_trace_verbose_enabled`

`function` | [kernel/syscalls.c:705](../../kernel/syscalls.c#L705)

```c
long syscall_trace_verbose_enabled(void)
```

**Returns:** `long`

---

<a id="syscall_trace_verbose_set"></a>

### `syscall_trace_verbose_set`

`function` | [kernel/syscalls.c:706](../../kernel/syscalls.c#L706)

```c
void syscall_trace_verbose_set(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="syscall_trace_shown"></a>

### `syscall_trace_shown`

`function` | [kernel/syscalls.c:707](../../kernel/syscalls.c#L707)

```c
unsigned long syscall_trace_shown(void)
```

**Returns:** `unsigned long`

---

<a id="unchanged"></a>

### `unchanged`

`function` | [kernel/syscalls.c:722](../../kernel/syscalls.c#L722)

```c
* unchanged (same code, same order of checks). Numbers >= 200 that * overlap real Linux ABIs stay in the switch as documented * fall-throughs, as do out-of-range numbers (e.g. 334) and the * default E
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `same` |  |  |
| `checks` | `same order of` |  |  |

**Returns:** `*`

---

<a id="eagain"></a>

### `EAGAIN`

`function` | [kernel/syscalls.c:748](../../kernel/syscalls.c#L748)

```c
* writer open is EAGAIN (-11, retry);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `-11` |  |  |  |

**Returns:** `* writer is`

---

<a id="eof"></a>

### `EOF`

`function` | [kernel/syscalls.c:749](../../kernel/syscalls.c#L749)

```c
* is EOF (0). */ KFILE *o = kfd_get(0);
```

========================================================================= Simple FILE interface (for libc compat) ========================================================================= Contract: KFILE wraps either a ramdisk file, a MiniFS file, or a VFS-backed file.

Exactly one of {rf, vfs, minifs_ino} is active per open file.

rf:          non-NULL when backed by ramdisk.  NULL otherwise.
  pos:         current file position.  Updated by read/write/seek.
  wbuf/wsize:  write buffer for created files.  Flushed on close.
               NULL when reading or when backed by MiniFS/VFS.
  mode:        0=read, 1=write (truncate), 2=append.
  is_console:  1 for stdin/stdout/stderr.  Routed to console I/O.
  minifs_ino:  >= 0 when backed by MiniFS.  -1 when ramdisk or VFS.
  minifs_size: cached file size for MiniFS files.
  vfs:         non-NULL when backed by VFS driver.  When non-NULL,
               dispatch goes through vfs->ops instead of ramdisk/MiniFS.

Invariants:
  1. kfopen returns a valid KFILE on success, NULL on failure.
  2. Every successful kfopen must be paired with exactly one kfclose.
  3. After kfclose, the KFILE is invalid and must not be reused.
  4. wbuf is allocated on write-mode open, freed on kfclose.
  5. For VFS-backed files, pos tracks the logical offset, not the
     driver's internal position (driver maintains its own state).
  6. ref counts table membership plus live users: kfopen sets 1,
     kfd_get adds one per snapshot, kfd_put drops one and frees
     through kfclose at zero. Direct kernel users (never in the
     table) keep the plain open/close pairing; only the syscall
     layer uses get/put, so a close racing a read can never free
     under it. The table itself mutates only under fd_lock.
=========================================================================

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `0` |  |  |  |

**Returns:** `* is`

> **Inherited:** Documentation from [`EOF`](#eof) (headers/kernel.h:425).

---

<a id="cwd"></a>

### `cwd`

`function` | [kernel/syscalls.c:960](../../kernel/syscalls.c#L960)

```c
* ENAMETOOLONG instead of silently resolving against the cwd (the bug * that broke shutil.rmtree's fd-based walks). */ #define LINUX_AT_FDCWD (-100) static int resolve_at_path(long dirfd, const char *path, char *out, unsigned out_sz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `walks` | `the bug * that broke shutil.rmtree's fd-based` |  |  |

**Returns:** `* ENAMETOOLONG instead of silently resolving against the`

---

<a id="kfd_poll_revents"></a>

### `kfd_poll_revents`

`function` | [kernel/syscalls.c:1240](../../kernel/syscalls.c#L1240)

```c
int kfd_poll_revents(int fd)
```

Docstring: poll(2) readiness of a non-socket descriptor (pipes, eventfds, files, console), masked by nothing: the caller keeps the requested bits plus POLLERR/POLLHUP/POLLNVAL.

POLLNVAL for a closed fd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |

**Returns:** `int`

*Calls:* [`proc_get`](headers.sched.h.md#proc_get), [`kfd_get`](#kfd_get), [`kfd_put`](#kfd_put)

---

<a id="split"></a>

### `split`

`function` | [kernel/syscalls.c:1552](../../kernel/syscalls.c#L1552)

```c
* hold a split (the mapping is restored untouched). */ static long sys_linux_munmap(long a1, long...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `untouched` | `the mapping is restored` |  |  |

**Returns:** `* hold a`

*Calls:* [`ALIGN_UP`](headers.kernel.h.md#align_up), [`mm_anon_release`](headers.kernel.h.md#mm_anon_release), [`mm_file_range_release`](headers.kernel.h.md#mm_file_range_release), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="first"></a>

### `first`

`function` | [kernel/syscalls.c:1626](../../kernel/syscalls.c#L1626)

```c
* passes under mm_lock: validate every page first (present, user, * private), then apply, so a h...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `private` |  |  |  |

**Returns:** `* passes under mm_lock: validate every page`

---

<a id="node"></a>

### `node`

`function` | [kernel/syscalls.c:1748](../../kernel/syscalls.c#L1748)

```c
* mapping is one exact live VMA node (what mmap inserts);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `inserts` | `what mmap` |  |  |

**Returns:** `* mapping is one exact live VMA`

*Calls:* [`ALIGN_UP`](headers.kernel.h.md#align_up), [`mm_anon_release`](headers.kernel.h.md#mm_anon_release), [`mm_file_range_release`](headers.kernel.h.md#mm_file_range_release), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="fionread"></a>

### `FIONREAD`

`function` | [kernel/syscalls.c:2057](../../kernel/syscalls.c#L2057)

```c
* descriptor answers FIONREAD (bytes readable now), FIONBIO (O_NONBLOCK), * FIOCLEX/FIONCLEX (FD...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `now` | `bytes readable` |  |  |

**Returns:** `* descriptor answers`

*Calls:* [`net_sys_ioctl`](headers.net.h.md#net_sys_ioctl), [`net_sys_is_socket`](headers.net.h.md#net_sys_is_socket), [`net_sys_is_unix`](headers.net.h.md#net_sys_is_unix), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`tty_get_attrs`](headers.tty.h.md#tty_get_attrs), [`tty_reset_input`](headers.tty.h.md#tty_reset_input), [`tty_set_attrs`](headers.tty.h.md#tty_set_attrs), [`kfd_get`](#kfd_get), [`kfd_put`](#kfd_put)

---

<a id="clock"></a>

### `clock`

`function` | [kernel/syscalls.c:2344](../../kernel/syscalls.c#L2344)

```c
* clock (the monotonic TSC clock times it, as Linux does: glibc sends * every nanosleep here as a relative CLOCK_REALTIME sleep);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `the monotonic TSC clock times` |  |  |
| `sleep` | `as Linux does: glibc sends * every nanosleep here as a relative CLOCK_REALTIME` |  |  |

**Returns:** `*`

*Called by:* [`shell_exec_builtin`](kernel.shell.c.md#shell_exec_builtin)

---

<a id="clock_gettime"></a>

### `clock_gettime`

`function` | [kernel/syscalls.c:2348](../../kernel/syscalls.c#L2348)

```c
* clock_gettime(1) reads. */ static long sys_linux_clock_nanosleep(long a1, long a2, long a3, lon...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `1` |  |  |  |

**Returns:** `*`

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range)

*Called by:* [`main`](progs.src.lxsel.c.md#main)

---

<a id="long"></a>

### `long`

`function` | [kernel/syscalls.c:2350](../../kernel/syscalls.c#L2350)

```c
unsigned long (*now)(void);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `now` |  |  |  |

**Returns:** `unsigned`

---

<a id="syscall_name"></a>

### `syscall_name`

`function` `const` | [kernel/syscalls.c:3896](../../kernel/syscalls.c#L3896)

```c
const char *syscall_name(long n)
```

define SC_EXTRA_COUNT (sizeof(sc_extra_names) / sizeof(sc_extra_names[0]))

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `long` |  |  |

**Returns:** `char *`

*Called by:* [`ksyscall`](#ksyscall)

---

<a id="sc_record_dump"></a>

### `sc_record_dump`

`function` | [kernel/syscalls.c:3991](../../kernel/syscalls.c#L3991)

```c
void sc_record_dump(int pid)
```

Serial-only, safe from the exception path: pid's log, oldest first.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="ksyscall"></a>

### `ksyscall`

`function` | [kernel/syscalls.c:4009](../../kernel/syscalls.c#L4009)

```c
long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6)
```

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

**Returns:** `long`

*Calls:* [`signal_deliver_at_return`](headers.sched.h.md#signal_deliver_at_return), [`sc_record`](#sc_record), [`syscall_name`](#syscall_name), [`d`](progs.doomgeneric.p_local.h.md#d)

---

<a id="user_range_ok"></a>

### `user_range_ok`

`function` | [kernel/syscalls.c:4053](../../kernel/syscalls.c#L4053)

```c
int user_range_ok(unsigned long p, unsigned long len)
```

========== User-pointer validation (kernel.c) ==========

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`user_range_ok`](#user_range_ok) (headers/kernel.h:698).

---

<a id="discipline"></a>

### `Discipline`

`function` | [kernel/syscalls.c:4066](../../kernel/syscalls.c#L4066)

```c
* * Discipline (audit 2026-09, kept as comment, not a deprecation: both * primitives are legitimate): user_range_ok is ONLY for exact-size * buffers (sizeof(int), 144-byte stat, fixed PCM length);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `audit` |  |  |  |
| `comment` | `kept as` |  |  |
| `legitimate` | `not a deprecation: both * primitives are` |  |  |

**Returns:** `user_range_ok is ONLY for exact-size * buffers (sizeof(int), 144-byte stat, fixed PCM length)`

---

<a id="products"></a>

### `products`

`function` | [kernel/syscalls.c:4070](../../kernel/syscalls.c#L4070)

```c
* products (writev cnt*sizeof, poll a2*8, spawn (argc+1)*sizeof) are * pre-bounded against (END-...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sizeof` | `writev cnt*` |  |  |
| `a2` | `poll *8` |  |  |
| `sizeof` | `spawn (argc+1)*` |  |  |

**Returns:** `*`

---

<a id="readlink"></a>

### `readlink`

`function` | [kernel/syscalls.c:4256](../../kernel/syscalls.c#L4256)

```c
* readlink (89). */ return readlink_path((const char *)a2, (char *)a3, a4);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `89` |  |  |  |

**Returns:** `*`

---

<a id="proc_spawn_elf"></a>

### `proc_spawn_elf`

`function` | [kernel/syscalls.c:4395](../../kernel/syscalls.c#L4395)

```c
* proc_spawn_elf (the same path mrun uses) and the caller blocks in * do_waitpid, so the parent address space is left intact. */ #include "spawn.h" static int k_syscall_spawn(const char *path, const c
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `uses` | `the same path mrun` |  |  |

**Returns:** `*`

---

## Macros

<a id="minios_syscall_base"></a>

### `MINIOS_SYSCALL_BASE`

`macro` | [kernel/syscalls.c:260](../../kernel/syscalls.c#L260)

```c
#define MINIOS_SYSCALL_BASE
```

---

<a id="minios_syscall_count"></a>

### `MINIOS_SYSCALL_COUNT`

`macro` | [kernel/syscalls.c:261](../../kernel/syscalls.c#L261)

```c
#define MINIOS_SYSCALL_COUNT
```

---

<a id="syscall_trace"></a>

### `SYSCALL_TRACE`

`macro` | [kernel/syscalls.c:693](../../kernel/syscalls.c#L693)

```c
#define SYSCALL_TRACE
```

---

<a id="sys_noisy_time"></a>

### `SYS_NOISY_TIME`

`macro` | [kernel/syscalls.c:713](../../kernel/syscalls.c#L713)

```c
#define SYS_NOISY_TIME
```

Syscall numbers that are poll/clock reads: tracing them floods the console (SYS_TIME is called inside every pacing spin loop), which made `trace on` turn an interactive program into a 100 ms-per-syscall crawl.

Other syscalls are traced one-to-one so a short program's full dialogue stays visible.

---

<a id="sys_noisy_kbd"></a>

### `SYS_NOISY_KBD`

`macro` | [kernel/syscalls.c:714](../../kernel/syscalls.c#L714)

```c
#define SYS_NOISY_KBD
```

---

<a id="sys_noisy_mouse"></a>

### `SYS_NOISY_MOUSE`

`macro` | [kernel/syscalls.c:715](../../kernel/syscalls.c#L715)

```c
#define SYS_NOISY_MOUSE
```

---

<a id="sys_noisy_getc_raw"></a>

### `SYS_NOISY_GETC_RAW`

`macro` | [kernel/syscalls.c:716](../../kernel/syscalls.c#L716)

```c
#define SYS_NOISY_GETC_RAW
```

---

<a id="console_write_chunk"></a>

### `CONSOLE_WRITE_CHUNK`

`macro` | [kernel/syscalls.c:779](../../kernel/syscalls.c#L779)

```c
#define CONSOLE_WRITE_CHUNK
```

Docstring: Bytes printed per console turn: a full text row, and under one tick of a 115200 baud UART.

---

<a id="linux_at_fdcwd"></a>

### `LINUX_AT_FDCWD`

`macro` | [kernel/syscalls.c:962](../../kernel/syscalls.c#L962)

```c
#define LINUX_AT_FDCWD
```

Resolve an *at(2) relative name against an open directory fd.

Absolute paths and AT_FDCWD pass through; a relative name with a directory fd becomes <dir_path>/<name>. Returns 0 when the fd is not a directory or the joined path does not fit, which callers report as ENOTDIR/ ENAMETOOLONG instead of silently resolving against the cwd (the bug that broke shutil.rmtree's fd-based walks).

*Calls:* [`kfd_get`](#kfd_get), [`kfd_put`](#kfd_put)

---

<a id="linux_o_rdonly"></a>

### `LINUX_O_RDONLY`

`macro` | [kernel/syscalls.c:997](../../kernel/syscalls.c#L997)

```c
#define LINUX_O_RDONLY
```

Linux descriptor-flag ABI values (docs/spec/smp-sched.md, Linux process, thread and descriptor ABI).

Named, never bare.

---

<a id="linux_o_wronly"></a>

### `LINUX_O_WRONLY`

`macro` | [kernel/syscalls.c:998](../../kernel/syscalls.c#L998)

```c
#define LINUX_O_WRONLY
```

---

<a id="linux_o_rdwr"></a>

### `LINUX_O_RDWR`

`macro` | [kernel/syscalls.c:999](../../kernel/syscalls.c#L999)

```c
#define LINUX_O_RDWR
```

---

<a id="linux_o_append"></a>

### `LINUX_O_APPEND`

`macro` | [kernel/syscalls.c:1000](../../kernel/syscalls.c#L1000)

```c
#define LINUX_O_APPEND
```

---

<a id="linux_o_nonblock"></a>

### `LINUX_O_NONBLOCK`

`macro` | [kernel/syscalls.c:1001](../../kernel/syscalls.c#L1001)

```c
#define LINUX_O_NONBLOCK
```

---

<a id="linux_o_direct"></a>

### `LINUX_O_DIRECT`

`macro` | [kernel/syscalls.c:1002](../../kernel/syscalls.c#L1002)

```c
#define LINUX_O_DIRECT
```

---

<a id="linux_o_cloexec"></a>

### `LINUX_O_CLOEXEC`

`macro` | [kernel/syscalls.c:1003](../../kernel/syscalls.c#L1003)

```c
#define LINUX_O_CLOEXEC
```

---

<a id="linux_fd_cloexec"></a>

### `LINUX_FD_CLOEXEC`

`macro` | [kernel/syscalls.c:1004](../../kernel/syscalls.c#L1004)

```c
#define LINUX_FD_CLOEXEC
```

---

<a id="linux_f_dupfd"></a>

### `LINUX_F_DUPFD`

`macro` | [kernel/syscalls.c:1005](../../kernel/syscalls.c#L1005)

```c
#define LINUX_F_DUPFD
```

---

<a id="linux_f_getfd"></a>

### `LINUX_F_GETFD`

`macro` | [kernel/syscalls.c:1006](../../kernel/syscalls.c#L1006)

```c
#define LINUX_F_GETFD
```

---

<a id="linux_f_setfd"></a>

### `LINUX_F_SETFD`

`macro` | [kernel/syscalls.c:1007](../../kernel/syscalls.c#L1007)

```c
#define LINUX_F_SETFD
```

---

<a id="linux_f_getfl"></a>

### `LINUX_F_GETFL`

`macro` | [kernel/syscalls.c:1008](../../kernel/syscalls.c#L1008)

```c
#define LINUX_F_GETFL
```

---

<a id="linux_f_setfl"></a>

### `LINUX_F_SETFL`

`macro` | [kernel/syscalls.c:1009](../../kernel/syscalls.c#L1009)

```c
#define LINUX_F_SETFL
```

---

<a id="linux_f_dupfd_cloexec"></a>

### `LINUX_F_DUPFD_CLOEXEC`

`macro` | [kernel/syscalls.c:1010](../../kernel/syscalls.c#L1010)

```c
#define LINUX_F_DUPFD_CLOEXEC
```

---

<a id="linux_close_range_unshare"></a>

### `LINUX_CLOSE_RANGE_UNSHARE`

`macro` | [kernel/syscalls.c:1011](../../kernel/syscalls.c#L1011)

```c
#define LINUX_CLOSE_RANGE_UNSHARE
```

---

<a id="linux_close_range_cloexec"></a>

### `LINUX_CLOSE_RANGE_CLOEXEC`

`macro` | [kernel/syscalls.c:1012](../../kernel/syscalls.c#L1012)

```c
#define LINUX_CLOSE_RANGE_CLOEXEC
```

---

<a id="linux_efd_semaphore"></a>

### `LINUX_EFD_SEMAPHORE`

`macro` | [kernel/syscalls.c:1013](../../kernel/syscalls.c#L1013)

```c
#define LINUX_EFD_SEMAPHORE
```

---

<a id="linux_efd_nonblock"></a>

### `LINUX_EFD_NONBLOCK`

`macro` | [kernel/syscalls.c:1014](../../kernel/syscalls.c#L1014)

```c
#define LINUX_EFD_NONBLOCK
```

---

<a id="linux_efd_cloexec"></a>

### `LINUX_EFD_CLOEXEC`

`macro` | [kernel/syscalls.c:1015](../../kernel/syscalls.c#L1015)

```c
#define LINUX_EFD_CLOEXEC
```

---

<a id="fd_std_count"></a>

### `FD_STD_COUNT`

`macro` | [kernel/syscalls.c:1016](../../kernel/syscalls.c#L1016)

```c
#define FD_STD_COUNT
```

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="linux_map_shared"></a>

### `LINUX_MAP_SHARED`

`macro` | [kernel/syscalls.c:1391](../../kernel/syscalls.c#L1391)

```c
#define LINUX_MAP_SHARED
```

Linux mmap(9) flags.

Named, never bare. File-backed mappings are MAP_PRIVATE over a MiniFS file at a page-aligned offset; MAP_SHARED refuses until slice 3 proves writeback ordering, and ramdisk/pipe/console fds refuse (identity without sharing).

---

<a id="linux_map_private"></a>

### `LINUX_MAP_PRIVATE`

`macro` | [kernel/syscalls.c:1392](../../kernel/syscalls.c#L1392)

```c
#define LINUX_MAP_PRIVATE
```

---

<a id="linux_map_fixed"></a>

### `LINUX_MAP_FIXED`

`macro` | [kernel/syscalls.c:1393](../../kernel/syscalls.c#L1393)

```c
#define LINUX_MAP_FIXED
```

---

<a id="linux_map_anonymous"></a>

### `LINUX_MAP_ANONYMOUS`

`macro` | [kernel/syscalls.c:1394](../../kernel/syscalls.c#L1394)

```c
#define LINUX_MAP_ANONYMOUS
```

---

<a id="linux_mremap_maymove"></a>

### `LINUX_MREMAP_MAYMOVE`

`macro` | [kernel/syscalls.c:1702](../../kernel/syscalls.c#L1702)

```c
#define LINUX_MREMAP_MAYMOVE
```

Linux mremap(25) flags.

Named, never bare: FIXED needs MAYMOVE plus the 5th-arg target, anything outside the two is EINVAL.

---

<a id="linux_mremap_fixed"></a>

### `LINUX_MREMAP_FIXED`

`macro` | [kernel/syscalls.c:1703](../../kernel/syscalls.c#L1703)

```c
#define LINUX_MREMAP_FIXED
```

---

<a id="linux_tcgets"></a>

### `LINUX_TCGETS`

`macro` | [kernel/syscalls.c:2019](../../kernel/syscalls.c#L2019)

```c
#define LINUX_TCGETS
```

---

<a id="linux_tcsets"></a>

### `LINUX_TCSETS`

`macro` | [kernel/syscalls.c:2020](../../kernel/syscalls.c#L2020)

```c
#define LINUX_TCSETS
```

---

<a id="linux_tcsetsw"></a>

### `LINUX_TCSETSW`

`macro` | [kernel/syscalls.c:2021](../../kernel/syscalls.c#L2021)

```c
#define LINUX_TCSETSW
```

---

<a id="linux_tcsetsf"></a>

### `LINUX_TCSETSF`

`macro` | [kernel/syscalls.c:2022](../../kernel/syscalls.c#L2022)

```c
#define LINUX_TCSETSF
```

---

<a id="linux_tiocgwinsz"></a>

### `LINUX_TIOCGWINSZ`

`macro` | [kernel/syscalls.c:2023](../../kernel/syscalls.c#L2023)

```c
#define LINUX_TIOCGWINSZ
```

---

<a id="linux_fionread"></a>

### `LINUX_FIONREAD`

`macro` | [kernel/syscalls.c:2024](../../kernel/syscalls.c#L2024)

```c
#define LINUX_FIONREAD
```

---

<a id="linux_fionbio"></a>

### `LINUX_FIONBIO`

`macro` | [kernel/syscalls.c:2025](../../kernel/syscalls.c#L2025)

```c
#define LINUX_FIONBIO
```

---

<a id="linux_fionclex"></a>

### `LINUX_FIONCLEX`

`macro` | [kernel/syscalls.c:2026](../../kernel/syscalls.c#L2026)

```c
#define LINUX_FIONCLEX
```

---

<a id="linux_fioclex"></a>

### `LINUX_FIOCLEX`

`macro` | [kernel/syscalls.c:2027](../../kernel/syscalls.c#L2027)

```c
#define LINUX_FIOCLEX
```

---

<a id="linux_tcgets2"></a>

### `LINUX_TCGETS2`

`macro` | [kernel/syscalls.c:2028](../../kernel/syscalls.c#L2028)

```c
#define LINUX_TCGETS2
```

---

<a id="linux_tcsets2"></a>

### `LINUX_TCSETS2`

`macro` | [kernel/syscalls.c:2029](../../kernel/syscalls.c#L2029)

```c
#define LINUX_TCSETS2
```

---

<a id="linux_tcsetsw2"></a>

### `LINUX_TCSETSW2`

`macro` | [kernel/syscalls.c:2030](../../kernel/syscalls.c#L2030)

```c
#define LINUX_TCSETSW2
```

---

<a id="linux_tcsetsf2"></a>

### `LINUX_TCSETSF2`

`macro` | [kernel/syscalls.c:2031](../../kernel/syscalls.c#L2031)

```c
#define LINUX_TCSETSF2
```

---

<a id="linux_enotty"></a>

### `LINUX_ENOTTY`

`macro` | [kernel/syscalls.c:2032](../../kernel/syscalls.c#L2032)

```c
#define LINUX_ENOTTY
```

---

<a id="linux_winsize_len"></a>

### `LINUX_WINSIZE_LEN`

`macro` | [kernel/syscalls.c:2033](../../kernel/syscalls.c#L2033)

```c
#define LINUX_WINSIZE_LEN
```

---

<a id="linux_termios_len"></a>

### `LINUX_TERMIOS_LEN`

`macro` | [kernel/syscalls.c:2034](../../kernel/syscalls.c#L2034)

```c
#define LINUX_TERMIOS_LEN
```

---

<a id="linux_termios2_len"></a>

### `LINUX_TERMIOS2_LEN`

`macro` | [kernel/syscalls.c:2035](../../kernel/syscalls.c#L2035)

```c
#define LINUX_TERMIOS2_LEN
```

---

<a id="linux_ioctl_int"></a>

### `LINUX_IOCTL_INT`

`macro` | [kernel/syscalls.c:2036](../../kernel/syscalls.c#L2036)

```c
#define LINUX_IOCTL_INT
```

*Calls:* [`pty_readable`](headers.pty.h.md#pty_readable)

---

<a id="linux_rlimit_cpu"></a>

### `LINUX_RLIMIT_CPU`

`macro` | [kernel/syscalls.c:2210](../../kernel/syscalls.c#L2210)

```c
#define LINUX_RLIMIT_CPU
```

---

<a id="linux_rlimit_stack"></a>

### `LINUX_RLIMIT_STACK`

`macro` | [kernel/syscalls.c:2211](../../kernel/syscalls.c#L2211)

```c
#define LINUX_RLIMIT_STACK
```

---

<a id="linux_rlimit_nofile"></a>

### `LINUX_RLIMIT_NOFILE`

`macro` | [kernel/syscalls.c:2212](../../kernel/syscalls.c#L2212)

```c
#define LINUX_RLIMIT_NOFILE
```

---

<a id="linux_rlimit_as"></a>

### `LINUX_RLIMIT_AS`

`macro` | [kernel/syscalls.c:2213](../../kernel/syscalls.c#L2213)

```c
#define LINUX_RLIMIT_AS
```

---

<a id="linux_rlimit_nlimits"></a>

### `LINUX_RLIMIT_NLIMITS`

`macro` | [kernel/syscalls.c:2214](../../kernel/syscalls.c#L2214)

```c
#define LINUX_RLIMIT_NLIMITS
```

---

<a id="linux_rlim_infinity"></a>

### `LINUX_RLIM_INFINITY`

`macro` | [kernel/syscalls.c:2215](../../kernel/syscalls.c#L2215)

```c
#define LINUX_RLIM_INFINITY
```

---

<a id="linux_rlimit_pair"></a>

### `LINUX_RLIMIT_PAIR`

`macro` | [kernel/syscalls.c:2216](../../kernel/syscalls.c#L2216)

```c
#define LINUX_RLIMIT_PAIR
```

---

<a id="linux_rlimit_ticks_per_s"></a>

### `LINUX_RLIMIT_TICKS_PER_S`

`macro` | [kernel/syscalls.c:2218](../../kernel/syscalls.c#L2218)

```c
#define LINUX_RLIMIT_TICKS_PER_S
```

RLIMIT_CPU is counted in scheduler ticks (the 100 Hz PIT).

---

<a id="linux_cpumask_bytes"></a>

### `LINUX_CPUMASK_BYTES`

`macro` | [kernel/syscalls.c:2219](../../kernel/syscalls.c#L2219)

```c
#define LINUX_CPUMASK_BYTES
```

---

<a id="linux_clock_realtime"></a>

### `LINUX_CLOCK_REALTIME`

`macro` | [kernel/syscalls.c:2284](../../kernel/syscalls.c#L2284)

```c
#define LINUX_CLOCK_REALTIME
```

---

<a id="linux_clock_monotonic"></a>

### `LINUX_CLOCK_MONOTONIC`

`macro` | [kernel/syscalls.c:2285](../../kernel/syscalls.c#L2285)

```c
#define LINUX_CLOCK_MONOTONIC
```

---

<a id="linux_clock_boottime"></a>

### `LINUX_CLOCK_BOOTTIME`

`macro` | [kernel/syscalls.c:2286](../../kernel/syscalls.c#L2286)

```c
#define LINUX_CLOCK_BOOTTIME
```

---

<a id="linux_timer_abstime"></a>

### `LINUX_TIMER_ABSTIME`

`macro` | [kernel/syscalls.c:2287](../../kernel/syscalls.c#L2287)

```c
#define LINUX_TIMER_ABSTIME
```

---

<a id="linux_ns_per_us"></a>

### `LINUX_NS_PER_US`

`macro` | [kernel/syscalls.c:2288](../../kernel/syscalls.c#L2288)

```c
#define LINUX_NS_PER_US
```

---

<a id="linux_us_per_s"></a>

### `LINUX_US_PER_S`

`macro` | [kernel/syscalls.c:2289](../../kernel/syscalls.c#L2289)

```c
#define LINUX_US_PER_S
```

---

<a id="linux_ns_per_s"></a>

### `LINUX_NS_PER_S`

`macro` | [kernel/syscalls.c:2290](../../kernel/syscalls.c#L2290)

```c
#define LINUX_NS_PER_S
```

---

<a id="linux_sleep_max_s"></a>

### `LINUX_SLEEP_MAX_S`

`macro` | [kernel/syscalls.c:2291](../../kernel/syscalls.c#L2291)

```c
#define LINUX_SLEEP_MAX_S
```

---

<a id="nap_tick_us"></a>

### `NAP_TICK_US`

`macro` | [kernel/syscalls.c:2307](../../kernel/syscalls.c#L2307)

```c
#define NAP_TICK_US
```

One period of the 100 Hz timer that ends a tick_nap.

*Calls:* [`signal_pending_current`](headers.sched.h.md#signal_pending_current), [`tick_nap`](headers.sched.h.md#tick_nap), [`yield`](headers.sched.h.md#yield), [`now`](headers.sync.h.md#now)

---

<a id="proc_self_exe"></a>

### `PROC_SELF_EXE`

`macro` | [kernel/syscalls.c:2510](../../kernel/syscalls.c#L2510)

```c
#define PROC_SELF_EXE
```

*Calls:* [`proc_sec_exe`](headers.proc_sec.h.md#proc_sec_exe), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`SANITIZE_STR`](headers.sanitize.h.md#sanitize_str)

---

<a id="linux_stat_bytes"></a>

### `LINUX_STAT_BYTES`

`macro` | [kernel/syscalls.c:2941](../../kernel/syscalls.c#L2941)

```c
#define LINUX_STAT_BYTES
```

---

<a id="linux_stat_words"></a>

### `LINUX_STAT_WORDS`

`macro` | [kernel/syscalls.c:2942](../../kernel/syscalls.c#L2942)

```c
#define LINUX_STAT_WORDS
```

---

<a id="linux_statx_bytes"></a>

### `LINUX_STATX_BYTES`

`macro` | [kernel/syscalls.c:2943](../../kernel/syscalls.c#L2943)

```c
#define LINUX_STATX_BYTES
```

---

<a id="linux_statfs_bytes"></a>

### `LINUX_STATFS_BYTES`

`macro` | [kernel/syscalls.c:2944](../../kernel/syscalls.c#L2944)

```c
#define LINUX_STATFS_BYTES
```

---

<a id="linux_stat_block"></a>

### `LINUX_STAT_BLOCK`

`macro` | [kernel/syscalls.c:2945](../../kernel/syscalls.c#L2945)

```c
#define LINUX_STAT_BLOCK
```

---

<a id="linux_stat_blksize"></a>

### `LINUX_STAT_BLKSIZE`

`macro` | [kernel/syscalls.c:2946](../../kernel/syscalls.c#L2946)

```c
#define LINUX_STAT_BLKSIZE
```

---

<a id="linux_statx_basic_stats"></a>

### `LINUX_STATX_BASIC_STATS`

`macro` | [kernel/syscalls.c:2947](../../kernel/syscalls.c#L2947)

```c
#define LINUX_STATX_BASIC_STATS
```

---

<a id="linux_statx_sync_mask"></a>

### `LINUX_STATX_SYNC_MASK`

`macro` | [kernel/syscalls.c:2948](../../kernel/syscalls.c#L2948)

```c
#define LINUX_STATX_SYNC_MASK
```

---

<a id="linux_at_eaccess"></a>

### `LINUX_AT_EACCESS`

`macro` | [kernel/syscalls.c:2949](../../kernel/syscalls.c#L2949)

```c
#define LINUX_AT_EACCESS
```

---

<a id="linux_at_empty_path"></a>

### `LINUX_AT_EMPTY_PATH`

`macro` | [kernel/syscalls.c:2950](../../kernel/syscalls.c#L2950)

```c
#define LINUX_AT_EMPTY_PATH
```

---

<a id="linux_at_symlink_nofollow"></a>

### `LINUX_AT_SYMLINK_NOFOLLOW`

`macro` | [kernel/syscalls.c:2951](../../kernel/syscalls.c#L2951)

```c
#define LINUX_AT_SYMLINK_NOFOLLOW
```

---

<a id="linux_utime_now"></a>

### `LINUX_UTIME_NOW`

`macro` | [kernel/syscalls.c:2952](../../kernel/syscalls.c#L2952)

```c
#define LINUX_UTIME_NOW
```

---

<a id="linux_utime_omit"></a>

### `LINUX_UTIME_OMIT`

`macro` | [kernel/syscalls.c:2953](../../kernel/syscalls.c#L2953)

```c
#define LINUX_UTIME_OMIT
```

---

<a id="linux_ramfs_magic"></a>

### `LINUX_RAMFS_MAGIC`

`macro` | [kernel/syscalls.c:2954](../../kernel/syscalls.c#L2954)

```c
#define LINUX_RAMFS_MAGIC
```

---

<a id="linux_advice_max"></a>

### `LINUX_ADVICE_MAX`

`macro` | [kernel/syscalls.c:2955](../../kernel/syscalls.c#L2955)

```c
#define LINUX_ADVICE_MAX
```

---

<a id="linux_s_ifchr_dev"></a>

### `LINUX_S_IFCHR_DEV`

`macro` | [kernel/syscalls.c:2956](../../kernel/syscalls.c#L2956)

```c
#define LINUX_S_IFCHR_DEV
```

---

<a id="linux_s_ifdir_mode"></a>

### `LINUX_S_IFDIR_MODE`

`macro` | [kernel/syscalls.c:2957](../../kernel/syscalls.c#L2957)

```c
#define LINUX_S_IFDIR_MODE
```

---

<a id="linux_s_ifreg_mode"></a>

### `LINUX_S_IFREG_MODE`

`macro` | [kernel/syscalls.c:2958](../../kernel/syscalls.c#L2958)

```c
#define LINUX_S_IFREG_MODE
```

---

<a id="linux_s_iflnk_mode"></a>

### `LINUX_S_IFLNK_MODE`

`macro` | [kernel/syscalls.c:2959](../../kernel/syscalls.c#L2959)

```c
#define LINUX_S_IFLNK_MODE
```

---

<a id="linux_s_ifsock_mode"></a>

### `LINUX_S_IFSOCK_MODE`

`macro` | [kernel/syscalls.c:2960](../../kernel/syscalls.c#L2960)

```c
#define LINUX_S_IFSOCK_MODE
```

---

<a id="linux_s_ififo_mode"></a>

### `LINUX_S_IFIFO_MODE`

`macro` | [kernel/syscalls.c:2961](../../kernel/syscalls.c#L2961)

```c
#define LINUX_S_IFIFO_MODE
```

---

<a id="linux_s_ifchr_mode"></a>

### `LINUX_S_IFCHR_MODE`

`macro` | [kernel/syscalls.c:2962](../../kernel/syscalls.c#L2962)

```c
#define LINUX_S_IFCHR_MODE
```

---

<a id="linux_pidfd_nonblock"></a>

### `LINUX_PIDFD_NONBLOCK`

`macro` | [kernel/syscalls.c:3628](../../kernel/syscalls.c#L3628)

```c
#define LINUX_PIDFD_NONBLOCK
```

---

<a id="linux_pidfd_signal_thread"></a>

### `LINUX_PIDFD_SIGNAL_THREAD`

`macro` | [kernel/syscalls.c:3629](../../kernel/syscalls.c#L3629)

```c
#define LINUX_PIDFD_SIGNAL_THREAD
```

---

<a id="linux_pidfd_signal_tgroup"></a>

### `LINUX_PIDFD_SIGNAL_TGROUP`

`macro` | [kernel/syscalls.c:3630](../../kernel/syscalls.c#L3630)

```c
#define LINUX_PIDFD_SIGNAL_TGROUP
```

---

<a id="linux_sysinfo_bytes"></a>

### `LINUX_SYSINFO_BYTES`

`macro` | [kernel/syscalls.c:3631](../../kernel/syscalls.c#L3631)

```c
#define LINUX_SYSINFO_BYTES
```

---

<a id="linux_siginfo_bytes"></a>

### `LINUX_SIGINFO_BYTES`

`macro` | [kernel/syscalls.c:3632](../../kernel/syscalls.c#L3632)

```c
#define LINUX_SIGINFO_BYTES
```

---

<a id="linux_syscall_count"></a>

### `LINUX_SYSCALL_COUNT`

`macro` | [kernel/syscalls.c:3749](../../kernel/syscalls.c#L3749)

```c
#define LINUX_SYSCALL_COUNT
```

---

<a id="sc_extra_count"></a>

### `SC_EXTRA_COUNT`

`macro` | [kernel/syscalls.c:3895](../../kernel/syscalls.c#L3895)

```c
#define SC_EXTRA_COUNT
```

---

<a id="trace_hint_none"></a>

### `TRACE_HINT_NONE`

`macro` | [kernel/syscalls.c:3917](../../kernel/syscalls.c#L3917)

```c
#define TRACE_HINT_NONE
```

Verbose-tracer hint, split in two halves so a traced line never interleaves with the program's own output.

The snapshot runs BEFORE dispatch (the only moment user memory may be read: a path argument is copied, at most 48 bytes, only after user_str_ok, non-printables folded to '?', "<bad-ptr>" when it does not validate). The print runs AFTER dispatch returns, so `syscall write(...) "..." = N` lands as one atomic line after the program's bytes instead of wrapping them. Scalar hints (code=/addr=/len=/fd/pid=) need no snapshot and print post-hoc.

---

<a id="trace_hint_path"></a>

### `TRACE_HINT_PATH`

`macro` | [kernel/syscalls.c:3918](../../kernel/syscalls.c#L3918)

```c
#define TRACE_HINT_PATH
```

---

<a id="sc_record_len"></a>

### `SC_RECORD_LEN`

`macro` | [kernel/syscalls.c:3956](../../kernel/syscalls.c#L3956)

```c
#define SC_RECORD_LEN
```

Syscall flight recorder: each process's last SC_RECORD_LEN syscalls (number, first three arguments, result), written on every call with no I/O so it never perturbs timing the way tracing does.

Per process, so a busy poll loop elsewhere cannot flush a dying worker's history; kept after exit until the slot is reused. The exception dump prints the faulting process's log and `sclog <pid>` any process's. Heap-owned.

---

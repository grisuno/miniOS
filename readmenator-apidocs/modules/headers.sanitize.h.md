# `headers/sanitize.h`

> Source: [headers/sanitize.h:1](../../headers/sanitize.h#L1) | language `h` | coverage 20.0% | [API index](../index.md)

Docstring: sanitize.h -- Single choke point for syscall argument checks.

## Contents

- **Macros:** [`SANITIZE_LEN_NEG`](#sanitize_len_neg), [`SANITIZE_RANGE`](#sanitize_range), [`SANITIZE_STR`](#sanitize_str), [`SANITIZE_COPY_IN`](#sanitize_copy_in)

## Macros

<a id="sanitize_len_neg"></a>

### `SANITIZE_LEN_NEG`

`macro` | [headers/sanitize.h:32](../../headers/sanitize.h#L32)

```c
#define SANITIZE_LEN_NEG(var)
```

*Called by:* [`sys_minios_clip_get`](kernel.syscalls_desktop.c.md#sys_minios_clip_get), [`sys_minios_clip_set`](kernel.syscalls_desktop.c.md#sys_minios_clip_set), [`sys_minios_setting`](kernel.syscalls_desktop.c.md#sys_minios_setting)

---

<a id="sanitize_range"></a>

### `SANITIZE_RANGE`

`macro` | [headers/sanitize.h:37](../../headers/sanitize.h#L37)

```c
#define SANITIZE_RANGE(ptr, len)
```

*Called by:* [`proc_sec_prctl`](kernel.proc_sec.c.md#proc_sec_prctl), [`proc_sec_seccomp`](kernel.proc_sec.c.md#proc_sec_seccomp), [`sys_linux_epoll_ctl`](kernel.select.c.md#sys_linux_epoll_ctl), [`sys_linux_epoll_pwait`](kernel.select.c.md#sys_linux_epoll_pwait), [`sys_linux_epoll_wait`](kernel.select.c.md#sys_linux_epoll_wait), [`sys_linux_ppoll`](kernel.select.c.md#sys_linux_ppoll), [`FIONREAD`](kernel.syscalls.c.md#fionread), [`PROC_SELF_EXE`](kernel.syscalls.c.md#proc_self_exe), [`clock_gettime`](kernel.syscalls.c.md#clock_gettime), [`node`](kernel.syscalls.c.md#node), [`DOOM_FRAME`](kernel.syscalls_desktop.c.md#doom_frame), [`sys_minios_clip_get`](kernel.syscalls_desktop.c.md#sys_minios_clip_get) and 9 more

---

<a id="sanitize_str"></a>

### `SANITIZE_STR`

`macro` | [headers/sanitize.h:43](../../headers/sanitize.h#L43)

```c
#define SANITIZE_STR(ptr, maxlen)
```

*Called by:* [`sys_unveil`](kernel.pledge.c.md#sys_unveil), [`PROC_SELF_EXE`](kernel.syscalls.c.md#proc_self_exe), [`sys_minios_dir_list`](kernel.syscalls_desktop.c.md#sys_minios_dir_list), [`sys_minios_dns`](kernel.syscalls_desktop.c.md#sys_minios_dns), [`sys_minios_gfx_title`](kernel.syscalls_desktop.c.md#sys_minios_gfx_title), [`sys_minios_setting`](kernel.syscalls_desktop.c.md#sys_minios_setting), [`sys_linux_execve`](kernel.syscalls_proc.c.md#sys_linux_execve)

---

<a id="sanitize_copy_in"></a>

### `SANITIZE_COPY_IN`

`macro` | [headers/sanitize.h:49](../../headers/sanitize.h#L49)

```c
#define SANITIZE_COPY_IN(kbuf, uptr, count, elemsz)
```

---

# `kernel/shell.c`

> Source: [kernel/shell.c:1](../../kernel/shell.c#L1) | language `c` | coverage 29.5% | [API index](../index.md)

## Contents

- **Structs:** [`ShellRunDir`](#shellrundir), [`job_row`](#job_row), [`ps_row`](#ps_row)
- **Functions:** [`shell_queue_launch`](#shell_queue_launch), [`shell_readline_active`](#shell_readline_active), [`shell_focus_park`](#shell_focus_park), [`shell_focus_restore`](#shell_focus_restore), [`shell_readline_buf`](#shell_readline_buf), [`shell_login_post`](#shell_login_post), [`line`](#line), [`text`](#text), [`root`](#root), [`shell_parse`](#shell_parse), [`shell_run`](#shell_run), [`window`](#window), [`shell_read_elf_bytes`](#shell_read_elf_bytes), [`code`](#code), [`this`](#this), [`flows`](#flows), [`shell_run_any`](#shell_run_any), [`context`](#context), [`tree`](#tree), [`VMA`](#vma), [`to`](#to), [`shell_parse_long`](#shell_parse_long), [`shell_parse_pid`](#shell_parse_pid), [`shell_exec_builtin`](#shell_exec_builtin), [`terminal`](#terminal), [`driver`](#driver), [`frame`](#frame), [`stdout`](#stdout)
- **Macros:** [`CLOCK_PROBE_US`](#clock_probe_us), [`CLOCK_HZ_MIN`](#clock_hz_min), [`CLOCK_HZ_MAX`](#clock_hz_max), [`XXH_STATIC_LINKING_ONLY`](#xxh_static_linking_only), [`SHELL_CVM_INTERP`](#shell_cvm_interp), [`SHELL_RUN_DIRS`](#shell_run_dirs), [`SHELL_HIST_MAX`](#shell_hist_max), [`SHELL_BUILTIN_COUNT`](#shell_builtin_count), [`HTTPD_REQ_CAP`](#httpd_req_cap), [`HTTPD_IO_CHUNK`](#httpd_io_chunk), [`SHELL_LS_CAP`](#shell_ls_cap), [`PIPE_HOP_MAX`](#pipe_hop_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ShellRunDir
    <<struct>> ShellRunDir
    class job_row
    <<struct>> job_row
    class ps_row
    <<struct>> ps_row
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_shell_c__shell_run(["shell_run"])
    n_kernel_shell_c__shell_exec_builtin(["shell_exec_builtin"])
    n_kernel_shell_c__shell_parse(["shell_parse"])
    n_kernel_shell_c__VMA(["VMA"])
    n_kernel_shell_c__shell_parse_pid(["shell_parse_pid"])
    n_kernel_shell_c__to(["to"])
    n_kernel_shell_c__shell_parse_long(["shell_parse_long"])
    n_kernel_shell_c__shell_focus_restore(["shell_focus_restore"])
    n_headers_vga_fb_h__vga_fb_text_cursor["vga_fb.vga_fb_text_cursor"]
    n_headers_kernel_h__desktop_launch["kernel.desktop_launch"]
    n_headers_sched_h__shell_reap_nb["sched.shell_reap_nb"]
    n_kernel_shell_c__shell_read_elf_bytes(["shell_read_elf_bytes"])
    n_headers_minifs_h__minifs_is_mounted["minifs.minifs_is_mounted"]
    n_headers_minifs_h__minifs_read["minifs.minifs_read"]
    n_headers_minifs_h__minifs_resolve_path["minifs.minifs_resolve_path"]
    n_headers_minifs_h__minifs_stat["minifs.minifs_stat"]
    n_kernel_shell_c__code(["code"])
    n_headers_sched_h__proc_get["sched.proc_get"]
    n_headers_spinlock_h__spin_lock["spinlock.spin_lock"]
    n_headers_spinlock_h__spin_unlock["spinlock.spin_unlock"]
    n_kernel_shell_c__flows(["flows"])
    n_headers_minifs_h__minifs_unlink["minifs.minifs_unlink"]
    n_progs_doomgeneric_p_local_h__d["p_local.d"]
    n_kernel_shell_c__HTTPD_IO_CHUNK(["HTTPD_IO_CHUNK"])
    n_headers_httpd_h__httpd_ctype["httpd.httpd_ctype"]
    n_headers_httpd_h__httpd_header["httpd.httpd_header"]
    n_headers_net_h__net_recv_timeout["net.net_recv_timeout"]
    n_headers_net_h__net_send["net.net_send"]
    n_kernel_shell_c__shell_run --> n_kernel_shell_c__shell_exec_builtin
    n_kernel_shell_c__shell_run --> n_kernel_shell_c__shell_parse
    n_kernel_shell_c__VMA --> n_kernel_shell_c__shell_parse_pid
    n_kernel_shell_c__to --> n_kernel_shell_c__shell_exec_builtin
    n_kernel_shell_c__shell_parse_pid --> n_kernel_shell_c__shell_parse_long
    n_kernel_shell_c__shell_focus_restore -.-> n_headers_vga_fb_h__vga_fb_text_cursor
    n_kernel_shell_c__shell_run -.-> n_headers_kernel_h__desktop_launch
    n_kernel_shell_c__shell_run -.-> n_headers_sched_h__shell_reap_nb
    n_kernel_shell_c__shell_read_elf_bytes -.-> n_headers_minifs_h__minifs_is_mounted
    n_kernel_shell_c__shell_read_elf_bytes -.-> n_headers_minifs_h__minifs_read
    n_kernel_shell_c__shell_read_elf_bytes -.-> n_headers_minifs_h__minifs_resolve_path
    n_kernel_shell_c__shell_read_elf_bytes -.-> n_headers_minifs_h__minifs_stat
    n_kernel_shell_c__code -.-> n_headers_sched_h__proc_get
    n_kernel_shell_c__code -.-> n_headers_spinlock_h__spin_lock
    n_kernel_shell_c__code -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_shell_c__flows -.-> n_headers_minifs_h__minifs_is_mounted
    n_kernel_shell_c__flows -.-> n_headers_minifs_h__minifs_unlink
    n_kernel_shell_c__VMA -.-> n_headers_spinlock_h__spin_lock
    n_kernel_shell_c__VMA -.-> n_headers_spinlock_h__spin_unlock
    n_kernel_shell_c__VMA -.-> n_progs_doomgeneric_p_local_h__d
    n_kernel_shell_c__HTTPD_IO_CHUNK -.-> n_headers_httpd_h__httpd_ctype
    n_kernel_shell_c__HTTPD_IO_CHUNK -.-> n_headers_httpd_h__httpd_header
    n_kernel_shell_c__HTTPD_IO_CHUNK -.-> n_headers_net_h__net_recv_timeout
    n_kernel_shell_c__HTTPD_IO_CHUNK -.-> n_headers_net_h__net_send
```

## Structs

<a id="shellrundir"></a>

### `ShellRunDir`

`struct` | [kernel/shell.c:73](../../kernel/shell.c#L73)

```c
typedef struct
```

Runnable-file lookup: a bare name is mapped to a toolchain directory by its suffix, so `ld.o` finds objects/ld.o, `fib.elf` finds bin/fib.elf and `w1.cvm` finds cvm/w1.cvm.

A bare name with no recognised suffix (cp, freedom, ...) resolves through bin/, the command path. Every candidate is checked for existence before it is run, so a name can never be truncated into a path it does not own.

---

<a id="job_row"></a>

### `job_row`

`struct` | [kernel/shell.c:2235](../../kernel/shell.c#L2235)

```c
struct job_row { int pid; int state; char name[32]; };
```

---

<a id="ps_row"></a>

### `ps_row`

`struct` | [kernel/shell.c:3989](../../kernel/shell.c#L3989)

```c
struct ps_row { int pid; int ppid; int state; int code; char name[32]; };
```

---

## Functions

<a id="shell_queue_launch"></a>

### `shell_queue_launch`

`function` | [kernel/shell.c:99](../../kernel/shell.c#L99)

```c
void shell_queue_launch(const char *cmd)
```

Queue a desktop-icon command to run after the current user program exits.

Overwrites any earlier pending launch; safe to call from the ISR (it only copies into a kernel buffer).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cmd` | `char *` |  |  |

---

<a id="shell_readline_active"></a>

### `shell_readline_active`

`function` | [kernel/shell.c:127](../../kernel/shell.c#L127)

```c
int shell_readline_active(void)
```

Shell side of window focus: park/restore the half-typed input line so it travels with its window.

Implemented in shell.c, called from vga_fb.c.

**Returns:** `int`

> **Inherited:** Documentation from [`shell_readline_active`](#shell_readline_active) (headers/kernel.h:691).

---

<a id="shell_focus_park"></a>

### `shell_focus_park`

`function` | [kernel/shell.c:128](../../kernel/shell.c#L128)

```c
void shell_focus_park(void)
```

---

<a id="shell_focus_restore"></a>

### `shell_focus_restore`

`function` | [kernel/shell.c:133](../../kernel/shell.c#L133)

```c
void shell_focus_restore(void)
```

*Calls:* [`vga_fb_text_cursor`](headers.vga_fb.h.md#vga_fb_text_cursor)

---

<a id="shell_readline_buf"></a>

### `shell_readline_buf`

`function` | [kernel/shell.c:196](../../kernel/shell.c#L196)

```c
void shell_readline_buf(char *buf, int size)
```

Read one line into buf (at most size-1 chars).

Echoes input and honours backspace. Shared by the shell prompt and the editor.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `char *` |  |  |
| `size` | `int` |  |  |

---

<a id="shell_login_post"></a>

### `shell_login_post`

`function` | [kernel/shell.c:241](../../kernel/shell.c#L241)

```c
int shell_login_post(const cred_t *c)
```

Post a login-session request the native shell picks up when it regains control: it swaps in c's identity until [`exit`](progs.src.ftest.c.md#exit).

0 accepted, -1 when a request is pending or a session is already active.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`shell_login_post`](#shell_login_post) (headers/shell.h:40).

---

<a id="line"></a>

### `line`

`function` | [kernel/shell.c:489](../../kernel/shell.c#L489)

```c
* to the live line (handled by the caller resetting shell_hist_idx). */ static void shell_hist_na...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `shell_hist_idx` | `handled by the caller resetting` |  |  |

**Returns:** `* to the live`

---

<a id="text"></a>

### `text`

`function` | [kernel/shell.c:637](../../kernel/shell.c#L637)

```c
* swallowed the sequence as plain text ("5~" in the * line) and the history was unreachable from the * prompt. */ console_getc();
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `"5~" in the *` |  |  |

**Returns:** `* swallowed the sequence as plain`

---

<a id="root"></a>

### `root`

`function` | [kernel/shell.c:708](../../kernel/shell.c#L708)

```c
* MiniFS root (where the big ELFs live under bare names), * and only the highest-priority non-empty tier is kept. An * explicit path or an argument word keeps every match, so * navigating to data file
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `names` | `where the big ELFs live under bare` |  |  |

**Returns:** `* MiniFS`

---

<a id="shell_parse"></a>

### `shell_parse`

`function` | [kernel/shell.c:874](../../kernel/shell.c#L874)

```c
int shell_parse(char *line, char **argv, int max_args)
```

Docstring: Splits a line into words in place and returns how many.

Blanks inside double or single quotes do not split, the quotes themselves are dropped, and a quoted part may sit anywhere in a word. An apostrophe with no partner on the line is an ordinary character; a double quote with none runs to the end of the line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `argv` | `char **` |  |  |
| `max_args` | `int` |  |  |

**Returns:** `int`

*Called by:* [`shell_run`](#shell_run)

---

<a id="shell_run"></a>

### `shell_run`

`function` | [kernel/shell.c:954](../../kernel/shell.c#L954)

```c
void shell_run(void)
```

*Calls:* [`desktop_launch`](headers.kernel.h.md#desktop_launch), [`shell_reap_nb`](headers.sched.h.md#shell_reap_nb), [`shell_exec_builtin`](#shell_exec_builtin), [`shell_parse`](#shell_parse)

---

<a id="window"></a>

### `window`

`function` | [kernel/shell.c:1446](../../kernel/shell.c#L1446)

```c
* window (proc_spawn_elf) and waits for all of them. The 100 Hz timer * preempts the BSP across the READY set, so small programs overlap in * time instead of running one after another. ET_REL is refus
```

**Returns:** `*`

---

<a id="shell_read_elf_bytes"></a>

### `shell_read_elf_bytes`

`function` | [kernel/shell.c:1453](../../kernel/shell.c#L1453)

```c
int shell_read_elf_bytes(const char *name, unsigned char **out, unsigned *out_size)
```

---- Multitask run (mrun): concurrent isolated ELFs ----

`mrun a.elf b.elf ...` loads each ET_EXEC/ET_DYN into its own user
window (proc_spawn_elf) and waits for all of them. The 100 Hz timer
preempts the BSP across the READY set, so small programs overlap in
time instead of running one after another. ET_REL is refused (ring-0
extensions are not multitask-safe); `.cvm` keeps the `run` path.
Best-effort limits of this revision: no mmap/VMA isolation between
the children (programs that mmap concurrently share the global VMA
tree) and one shared fd table; exit codes print per program.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `out` | `unsigned char **` |  |  |
| `out_size` | `unsigned *` |  |  |

**Returns:** `int`

*Calls:* [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_read`](headers.minifs.h.md#minifs_read), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path), [`minifs_stat`](headers.minifs.h.md#minifs_stat)

---

<a id="code"></a>

### `code`

`function` | [kernel/shell.c:1518](../../kernel/shell.c#L1518)

```c
* the last exit code (130 when interrupted). */ /* 1 when pid is alive and stopped (job control),...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `interrupted` | `130 when` |  |  |

**Returns:** `* the last exit`

*Calls:* [`proc_get`](headers.sched.h.md#proc_get), [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock)

---

<a id="this"></a>

### `this`

`function` | [kernel/shell.c:1681](../../kernel/shell.c#L1681)

```c
* boot into the tiled Wayland desktop: every NK app started after * this (paint, vedit, file, nuklear, doomedit, piano) runs as a * Wayland client (pixels to its pid-unique mailbox, input from its * .
```

**Returns:** `* boot into the tiled Wayland desktop: every NK app started after *`

---

<a id="flows"></a>

### `flows`

`function` | [kernel/shell.c:1727](../../kernel/shell.c#L1727)

```c
* and external flows (make wl) set it themselves. */ static void desktop_unflag(const char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wl` | `make` |  |  |

**Returns:** `* and external`

*Calls:* [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_unlink`](headers.minifs.h.md#minifs_unlink)

---

<a id="shell_run_any"></a>

### `shell_run_any`

`function` | [kernel/shell.c:1816](../../kernel/shell.c#L1816)

```c
int shell_run_any(const char *name, int argc, char **argv)
```

Unified dispatcher used by `run` and by bare commands: a registered program wins, then the runnable-file resolver. argv[0] is the command/program name as typed.

Returns the exit code, or -1 when the name cannot be run.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

---

<a id="context"></a>

### `context`

`function` | [kernel/shell.c:1843](../../kernel/shell.c#L1843)

```c
* ISR context (which corrupts the running program's state) or * nesting a second foreground run inside the wait. */ shell_queue_launch(cmd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `state` | `which corrupts the running program's` |  |  |

**Returns:** `* ISR`

---

<a id="tree"></a>

### `tree`

`function` | [kernel/shell.c:2220](../../kernel/shell.c#L2220)

```c
* tree (mmap-heavy jobs stay best-effort), legacy blocking `run` ignores * Ctrl+C (it never poll...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `effort` | `mmap-heavy jobs stay best-` |  |  |

**Returns:** `*`

---

<a id="vma"></a>

### `VMA`

`function` | [kernel/shell.c:2364](../../kernel/shell.c#L2364)

```c
* plus the live VMA (mmap) tree. The walk is bounded (64-deep explicit * stack, 128 regions prin...
```

**Returns:** `* plus the live`

*Calls:* [`spin_lock`](headers.spinlock.h.md#spin_lock), [`spin_unlock`](headers.spinlock.h.md#spin_unlock), [`shell_parse_pid`](#shell_parse_pid), [`d`](progs.doomgeneric.p_local.h.md#d)

---

<a id="to"></a>

### `to`

`function` | [kernel/shell.c:2438](../../kernel/shell.c#L2438)

```c
* actually trap to (brk/mmap/munmap/mprotect) and says so up front. */ static void shell_cmd_trac...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mprotect` | `brk/mmap/munmap/` |  |  |

**Returns:** `* actually trap`

*Calls:* [`shell_exec_builtin`](#shell_exec_builtin)

---

<a id="shell_parse_long"></a>

### `shell_parse_long`

`function` | [kernel/shell.c:2523](../../kernel/shell.c#L2523)

```c
int shell_parse_long(const char *s, long *out)
```

Strict signed decimal twin of shell_parse_u64: optional sign, at least one digit, whole string consumed, overflow fail-closed.

The bound comes from the compiler's __LONG_MAX__ (freestanding-safe, no libc header needed); a negative sign allows one extra unit of magnitude for LONG_MIN. Shared through shell.h so the editor's line numbers use the same choke point instead of a second copy.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `out` | `long *` |  |  |

**Returns:** `int`

*Called by:* [`shell_parse_pid`](#shell_parse_pid)

---

<a id="shell_parse_pid"></a>

### `shell_parse_pid`

`function` | [kernel/shell.c:2544](../../kernel/shell.c#L2544)

```c
int shell_parse_pid(const char *s, int min_pid, int *out)
```

Bounded pid parse shared by wait/kill/vmmap: one range check instead of three open-coded copies. min_pid is 1 for job commands (pid 0 is the shell view, never a job) and 0 for inspectors like vmmap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `min_pid` | `int` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`shell_parse_long`](#shell_parse_long)

*Called by:* [`VMA`](#vma)

---

<a id="shell_exec_builtin"></a>

### `shell_exec_builtin`

`function` | [kernel/shell.c:3062](../../kernel/shell.c#L3062)

```c
void shell_exec_builtin(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

*Calls:* [`acpi_report`](headers.acpi_hw.h.md#acpi_report), [`shell_cmd_edit`](headers.editor.h.md#shell_cmd_edit), [`fs_rename`](headers.kernel.h.md#fs_rename), [`vfs_list`](headers.kernel.h.md#vfs_list), [`vfs_mount_driver`](headers.kernel.h.md#vfs_mount_driver), [`vfs_readdir`](headers.kernel.h.md#vfs_readdir), [`console_stdin_active`](headers.kernel.console_in.h.md#console_stdin_active), [`minifs_chmod`](headers.minifs.h.md#minifs_chmod), [`minifs_dir_read`](headers.minifs.h.md#minifs_dir_read), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_read`](headers.minifs.h.md#minifs_read), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path) and 6 more

*Called by:* [`shell_run`](#shell_run), [`to`](#to)

---

<a id="terminal"></a>

### `terminal`

`function` | [kernel/shell.c:3142](../../kernel/shell.c#L3142)

```c
* sequence clears serial consoles and is swallowed without * garbage by the framebuffer terminal (vedit pattern). */ if (vga_fb_active) term_clear();
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pattern` | `vedit` |  |  |

**Returns:** `* sequence clears serial consoles and is swallowed without * garbage by the framebuffer`

---

<a id="driver"></a>

### `driver`

`function` | [kernel/shell.c:3533](../../kernel/shell.c#L3533)

```c
* stream through the fat: VFS driver ("img:fatpath" per open, * registered at boot beside mem:), 4 KB heap chunks so a hostile * size can never drive an oversized alloc. Bad magic, missing files * and overlong names are diagnostics. */ else if (kstrcmp(argv[0], "fat") == 0)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `open` | `"img:fatpath" per` |  |  |
| `mem` | `* registered at boot beside :` |  |  |

**Returns:** `* stream through the fat: VFS`

---

<a id="frame"></a>

### `frame`

`function` | [kernel/shell.c:3991](../../kernel/shell.c#L3991)

```c
* not live in this frame (stack discipline, CLAUDE.md). */ struct ps_row *snap = (struct ps_row *)kmalloc(sizeof(struct ps_row) * MAX_PROCS);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `discipline` | `stack` |  |  |
| `md` | `CLAUDE.` |  |  |

**Returns:** `* not live in this`

---

<a id="stdout"></a>

### `stdout`

`function` | [kernel/shell.c:4368](../../kernel/shell.c#L4368)

```c
* the pipe exactly like stdout (`2>` is an alias of `>`). * Per-stage `exit code:` lines report to the console, never into the * pipe (shell_report suspends the capture), so `run x | cat` shows the *
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `of` | `` `2>` is an alias `>` `` |  |  |

**Returns:** `* the pipe exactly like`

---

## Macros

<a id="clock_probe_us"></a>

### `CLOCK_PROBE_US`

`macro` | [kernel/shell.c:33](../../kernel/shell.c#L33)

```c
#define CLOCK_PROBE_US
```

[`clock`](kernel.syscalls.c.md#clock) counts ticks for this long and accepts this rate around 100 Hz.

---

<a id="clock_hz_min"></a>

### `CLOCK_HZ_MIN`

`macro` | [kernel/shell.c:34](../../kernel/shell.c#L34)

```c
#define CLOCK_HZ_MIN
```

---

<a id="clock_hz_max"></a>

### `CLOCK_HZ_MAX`

`macro` | [kernel/shell.c:35](../../kernel/shell.c#L35)

```c
#define CLOCK_HZ_MAX
```

---

<a id="xxh_static_linking_only"></a>

### `XXH_STATIC_LINKING_ONLY`

`macro` | [kernel/shell.c:37](../../kernel/shell.c#L37)

```c
#define XXH_STATIC_LINKING_ONLY
```

---

<a id="shell_cvm_interp"></a>

### `SHELL_CVM_INTERP`

`macro` | [kernel/shell.c:65](../../kernel/shell.c#L65)

```c
#define SHELL_CVM_INTERP
```

The CVM interpreter ships on the ramdisk as objects/cvm.o and is loaded on demand the first time a .cvm module is run.

---

<a id="shell_run_dirs"></a>

### `SHELL_RUN_DIRS`

`macro` | [kernel/shell.c:84](../../kernel/shell.c#L84)

```c
#define SHELL_RUN_DIRS
```

---

<a id="shell_hist_max"></a>

### `SHELL_HIST_MAX`

`macro` | [kernel/shell.c:110](../../kernel/shell.c#L110)

```c
#define SHELL_HIST_MAX
```

---

<a id="shell_builtin_count"></a>

### `SHELL_BUILTIN_COUNT`

`macro` | [kernel/shell.c:275](../../kernel/shell.c#L275)

```c
#define SHELL_BUILTIN_COUNT
```

---

<a id="httpd_req_cap"></a>

### `HTTPD_REQ_CAP`

`macro` | [kernel/shell.c:2720](../../kernel/shell.c#L2720)

```c
#define HTTPD_REQ_CAP
```

---

<a id="httpd_io_chunk"></a>

### `HTTPD_IO_CHUNK`

`macro` | [kernel/shell.c:2721](../../kernel/shell.c#L2721)

```c
#define HTTPD_IO_CHUNK
```

*Calls:* [`httpd_ctype`](headers.httpd.h.md#httpd_ctype), [`httpd_header`](headers.httpd.h.md#httpd_header), [`net_recv_timeout`](headers.net.h.md#net_recv_timeout), [`net_send`](headers.net.h.md#net_send)

---

<a id="shell_ls_cap"></a>

### `SHELL_LS_CAP`

`macro` | [kernel/shell.c:2978](../../kernel/shell.c#L2978)

```c
#define SHELL_LS_CAP
```

List one directory from a cross-filesystem VFS driver (fat:, ext4:) to the console: same "drv:/img:path" addressing as the cat twin, served by the readdir verb so the builtin never names the backing driver.

Shared by the fat and ext4 builtins.

*Calls:* [`vfs_readdir`](headers.kernel.h.md#vfs_readdir)

---

<a id="pipe_hop_max"></a>

### `PIPE_HOP_MAX`

`macro` | [kernel/shell.c:4378](../../kernel/shell.c#L4378)

```c
#define PIPE_HOP_MAX
```

---

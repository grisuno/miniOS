# `arch/arm64/user.h`

> Source: [arch/arm64/user.h:1](../../arch/arm64/user.h#L1) | language `h` | coverage 45.7% | [API index](../index.md)

Docstring: EL0 programs: address spaces (user.c), system calls

## Contents

- **Type Aliases:** [`uspace_t`](#uspace_t)
- **Functions:** [`arm64_user_tables`](#arm64_user_tables), [`arm64_space_shell`](#arm64_space_shell), [`arm64_space_new`](#arm64_space_new), [`arm64_space_current`](#arm64_space_current), [`arm64_space_use`](#arm64_space_use), [`arm64_space_share`](#arm64_space_share), [`arm64_space_delete`](#arm64_space_delete), [`arm64_space_fork`](#arm64_space_fork), [`arm64_space_empty_shell`](#arm64_space_empty_shell), [`arm64_user_stack`](#arm64_user_stack), [`arm64_user_brk`](#arm64_user_brk), [`arm64_user_map`](#arm64_user_map), [`arm64_user_unmap`](#arm64_user_unmap), [`arm64_user_protect`](#arm64_user_protect), [`memory`](#memory), [`arm64_user_mark_file`](#arm64_user_mark_file), [`arm64_user_data_max`](#arm64_user_data_max), [`arm64_user_writable`](#arm64_user_writable), [`arm64_user_poke`](#arm64_user_poke), [`arm64_user_exit`](#arm64_user_exit), [`arm64_task_exit`](#arm64_task_exit), [`arm64_desktop_turn`](#arm64_desktop_turn), [`arm64_check_interrupt`](#arm64_check_interrupt), [`arm64_terminal_signal`](#arm64_terminal_signal), [`arm64_program_begin`](#arm64_program_begin), [`arm64_program_end`](#arm64_program_end), [`arm64_user_owns`](#arm64_user_owns), [`arm64_syscall`](#arm64_syscall), [`arm64_syscall_start`](#arm64_syscall_start), [`arm64_syscall_finish`](#arm64_syscall_finish), [`arm64_files_new`](#arm64_files_new), [`arm64_files_fork`](#arm64_files_fork), [`arm64_files_share`](#arm64_files_share), [`arm64_files_drop`](#arm64_files_drop), [`arm64_files_exec`](#arm64_files_exec), [`arm64_user_out_ok`](#arm64_user_out_ok), [`arm64_tasks_init`](#arm64_tasks_init), [`arm64_task_alone`](#arm64_task_alone), [`arm64_task_wait`](#arm64_task_wait), [`arm64_task_has_terminal`](#arm64_task_has_terminal), [`it`](#it), [`arm64_graphics_claim`](#arm64_graphics_claim), [`arm64_graphics_release`](#arm64_graphics_release), [`arm64_switch`](#arm64_switch), [`arm64_task_first`](#arm64_task_first), [`arm64_clone`](#arm64_clone), [`arm64_exec`](#arm64_exec), [`arm64_wait4`](#arm64_wait4), [`arm64_futex`](#arm64_futex), [`arm64_kill`](#arm64_kill), [`arm64_group_pid`](#arm64_group_pid), [`arm64_thread_id`](#arm64_thread_id), [`arm64_parent_pid`](#arm64_parent_pid), [`arm64_clear_tid`](#arm64_clear_tid), [`arm64_exe_path`](#arm64_exe_path), [`arm64_cwd_changed`](#arm64_cwd_changed), [`arm64_user_enter`](#arm64_user_enter), [`arm64_user_resume`](#arm64_user_resume), [`arm64_user_leave`](#arm64_user_leave)
- **Macros:** [`UPAGE`](#upage), [`UPAGE_UP`](#upage_up), [`UPROT_READ`](#uprot_read), [`UPROT_WRITE`](#uprot_write), [`UPROT_EXEC`](#uprot_exec), [`UEXIT_INTERRUPT`](#uexit_interrupt), [`UEXIT_ILLEGAL`](#uexit_illegal), [`UEXIT_NO_MEMORY`](#uexit_no_memory), [`UEXIT_FAULT`](#uexit_fault)
- **Variables:** [`arm64_user_ksp`](#arm64_user_ksp)

## Type Aliases

<a id="uspace_t"></a>

### `uspace_t`

`type_alias` | [arch/arm64/user.h:29](../../arch/arm64/user.h#L29)

```c
typedef struct uspace uspace_t;
```

Docstring: Address spaces.

One is in use at a time; every call below and the ELF loader act on that one. arm64_space_new returns 0 without memory.

---

## Functions

<a id="arm64_user_tables"></a>

### `arm64_user_tables`

`function` | [arch/arm64/user.h:25](../../arch/arm64/user.h#L25)

```c
void arm64_user_tables(unsigned long *l1);
```

Docstring: Hook the program windows into the boot page table; runs before the MMU is on. l1 maps one gigabyte per entry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l1` | `unsigned long *` |  |  |

*Called by:* [`arm64_memory_init`](arch.arm64.platform.c.md#arm64_memory_init)

---

<a id="arm64_space_shell"></a>

### `arm64_space_shell`

`function` | [arch/arm64/user.h:30](../../arch/arm64/user.h#L30)

```c
uspace_t *arm64_space_shell(void);
```

**Returns:** `uspace_t *`

---

<a id="arm64_space_new"></a>

### `arm64_space_new`

`function` | [arch/arm64/user.h:31](../../arch/arm64/user.h#L31)

```c
uspace_t *arm64_space_new(void);
```

**Returns:** `uspace_t *`

---

<a id="arm64_space_current"></a>

### `arm64_space_current`

`function` | [arch/arm64/user.h:32](../../arch/arm64/user.h#L32)

```c
uspace_t *arm64_space_current(void);
```

**Returns:** `uspace_t *`

---

<a id="arm64_space_use"></a>

### `arm64_space_use`

`function` | [arch/arm64/user.h:33](../../arch/arm64/user.h#L33)

```c
void arm64_space_use(uspace_t *sp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

---

<a id="arm64_space_share"></a>

### `arm64_space_share`

`function` | [arch/arm64/user.h:35](../../arch/arm64/user.h#L35)

```c
uspace_t *arm64_space_share(uspace_t *sp);
```

Docstring: One more user of a space, and one less: the last frees it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

**Returns:** `uspace_t *`

---

<a id="arm64_space_delete"></a>

### `arm64_space_delete`

`function` | [arch/arm64/user.h:36](../../arch/arm64/user.h#L36)

```c
void arm64_space_delete(uspace_t *sp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

---

<a id="arm64_space_fork"></a>

### `arm64_space_fork`

`function` | [arch/arm64/user.h:38](../../arch/arm64/user.h#L38)

```c
uspace_t *arm64_space_fork(void);
```

Docstring: Copy of the space in use; 0 without memory.

**Returns:** `uspace_t *`

---

<a id="arm64_space_empty_shell"></a>

### `arm64_space_empty_shell`

`function` | [arch/arm64/user.h:40](../../arch/arm64/user.h#L40)

```c
void arm64_space_empty_shell(void);
```

Docstring: Free the memory in the shell's space, which nobody uses.

---

<a id="arm64_user_stack"></a>

### `arm64_user_stack`

`function` | [arch/arm64/user.h:43](../../arch/arm64/user.h#L43)

```c
unsigned long arm64_user_stack(int argc, char **argv, char **envp);
```

Docstring: Entry stack of the loaded program; 0 after printing why not. envp 0 gives the environment of a login.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |
| `envp` | `char **` |  |  |

**Returns:** `unsigned long`

---

<a id="arm64_user_brk"></a>

### `arm64_user_brk`

`function` | [arch/arm64/user.h:47](../../arch/arm64/user.h#L47)

```c
long arm64_user_brk(unsigned long end);
```

Docstring: Address-space calls.

Addresses are page aligned and results negative Linux errno values on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `end` | `unsigned long` |  |  |

**Returns:** `long`

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_user_map"></a>

### `arm64_user_map`

`function` | [arch/arm64/user.h:48](../../arch/arm64/user.h#L48)

```c
long arm64_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |
| `prot` | `unsigned` |  |  |
| `fixed` | `int` |  |  |

**Returns:** `long`

---

<a id="arm64_user_unmap"></a>

### `arm64_user_unmap`

`function` | [arch/arm64/user.h:49](../../arch/arm64/user.h#L49)

```c
long arm64_user_unmap(unsigned long addr, unsigned long len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `long`

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_user_protect"></a>

### `arm64_user_protect`

`function` | [arch/arm64/user.h:50](../../arch/arm64/user.h#L50)

```c
long arm64_user_protect(unsigned long addr, unsigned long len, unsigned prot);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |
| `prot` | `unsigned` |  |  |

**Returns:** `long`

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="memory"></a>

### `memory`

`function` | [arch/arm64/user.h:52](../../arch/arm64/user.h#L52)

```c
* limit writable memory (0 for none). */ long arm64_user_discard(unsigned long addr, unsigned long len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `none` | `0 for` |  |  |

**Returns:** `* limit writable`

---

<a id="arm64_user_mark_file"></a>

### `arm64_user_mark_file`

`function` | [arch/arm64/user.h:54](../../arch/arm64/user.h#L54)

```c
void arm64_user_mark_file(unsigned long addr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |

---

<a id="arm64_user_data_max"></a>

### `arm64_user_data_max`

`function` | [arch/arm64/user.h:55](../../arch/arm64/user.h#L55)

```c
void arm64_user_data_max(unsigned long bytes);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `unsigned long` |  |  |

---

<a id="arm64_user_writable"></a>

### `arm64_user_writable`

`function` | [arch/arm64/user.h:57](../../arch/arm64/user.h#L57)

```c
int arm64_user_writable(unsigned long p, unsigned long len);
```

Docstring: 1 when every page of the range may be written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="arm64_user_poke"></a>

### `arm64_user_poke`

`function` | [arch/arm64/user.h:59](../../arch/arm64/user.h#L59)

```c
int arm64_user_poke(unsigned long va, const void *src, unsigned long len);
```

Docstring: Copy into program memory whatever its protection.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |
| `src` | `void *` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="arm64_user_exit"></a>

### `arm64_user_exit`

`function` | [arch/arm64/user.h:63](../../arch/arm64/user.h#L63)

```c
void arm64_user_exit(int code) __attribute__((noreturn));
```

Docstring: End the running program, all its threads; does not return.

Callable from its system calls and from an interrupt that arrived while it was running.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

*Called by:* [`arm64_fault`](arch.arm64.platform.c.md#arm64_fault), [`do_group_exit`](arch.arm64.process.c.md#do_group_exit), [`do_proc_exit`](arch.arm64.process.c.md#do_proc_exit)

---

<a id="arm64_task_exit"></a>

### `arm64_task_exit`

`function` | [arch/arm64/user.h:67](../../arch/arm64/user.h#L67)

```c
void arm64_task_exit(int code, int whole_program) __attribute__((noreturn));
```

Docstring: The same for exit (every thread or only the caller): its parent sees an exit code, not a signal.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |
| `whole_program` | `int` |  |  |

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_desktop_turn"></a>

### `arm64_desktop_turn`

`function` | [arch/arm64/user.h:71](../../arch/arm64/user.h#L71)

```c
void arm64_desktop_turn(void);
```

Docstring: Run the desktop (clock, pointer, dock) when it is due.

The shell does while it waits for a key; while a program runs in its place nobody else would. Called where no kernel lock is held.

*Called by:* [`arm64_user_sync`](arch.arm64.user.c.md#arm64_user_sync)

---

<a id="arm64_check_interrupt"></a>

### `arm64_check_interrupt`

`function` | [arch/arm64/user.h:74](../../arch/arm64/user.h#L74)

```c
void arm64_check_interrupt(void);
```

Docstring: End the foreground program and what it forked when Ctrl+C is waiting on its terminal.

*Called by:* [`arm64_user_irq`](arch.arm64.user.c.md#arm64_user_irq)

---

<a id="arm64_terminal_signal"></a>

### `arm64_terminal_signal`

`function` | [arch/arm64/user.h:76](../../arch/arm64/user.h#L76)

```c
void arm64_terminal_signal(int group, int sig);
```

Docstring: The same from the terminal, while a program reads it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `group` | `int` |  |  |
| `sig` | `int` |  |  |

---

<a id="arm64_program_begin"></a>

### `arm64_program_begin`

`function` | [arch/arm64/user.h:79](../../arch/arm64/user.h#L79)

```c
void arm64_program_begin(const char *name);
```

Docstring: Around a foreground program: its task state, and at its end the wait for its threads.

Returns the final exit code.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

*Called by:* [`k_exec_user`](arch.arm64.user.c.md#k_exec_user)

---

<a id="arm64_program_end"></a>

### `arm64_program_end`

`function` | [arch/arm64/user.h:80](../../arch/arm64/user.h#L80)

```c
int arm64_program_end(int code);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

**Returns:** `int`

*Called by:* [`k_exec_user`](arch.arm64.user.c.md#k_exec_user)

---

<a id="arm64_user_owns"></a>

### `arm64_user_owns`

`function` | [arch/arm64/user.h:84](../../arch/arm64/user.h#L84)

```c
int arm64_user_owns(unsigned long va);
```

Docstring: 1 when va belongs to the running program: a kernel fault there is the program's fault.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |

**Returns:** `int`

*Called by:* [`arm64_fault`](arch.arm64.platform.c.md#arm64_fault)

---

<a id="arm64_syscall"></a>

### `arm64_syscall`

`function` | [arch/arm64/user.h:87](../../arch/arm64/user.h#L87)

```c
long arm64_syscall(arm64_frame_t *f);
```

Docstring: Dispatch the system call in f (number x8, arguments x0..x5).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |

**Returns:** `long`

*Called by:* [`arm64_user_sync`](arch.arm64.user.c.md#arm64_user_sync)

---

<a id="arm64_syscall_start"></a>

### `arm64_syscall_start`

`function` | [arch/arm64/user.h:91](../../arch/arm64/user.h#L91)

```c
void arm64_syscall_start(int terminal);
```

Docstring: Descriptor table and working directory of the current program.

With terminal set it also gets the terminal in line mode, given back at the end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminal` | `int` |  |  |

*Called by:* [`k_exec_user`](arch.arm64.user.c.md#k_exec_user)

---

<a id="arm64_syscall_finish"></a>

### `arm64_syscall_finish`

`function` | [arch/arm64/user.h:92](../../arch/arm64/user.h#L92)

```c
void arm64_syscall_finish(int terminal);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminal` | `int` |  |  |

*Called by:* [`k_exec_user`](arch.arm64.user.c.md#k_exec_user)

---

<a id="arm64_files_new"></a>

### `arm64_files_new`

`function` | [arch/arm64/user.h:95](../../arch/arm64/user.h#L95)

```c
int arm64_files_new(int pid);
```

Docstring: Descriptor table of a task: a new one, a copy of the current one or the same one.

0 without memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="arm64_files_fork"></a>

### `arm64_files_fork`

`function` | [arch/arm64/user.h:96](../../arch/arm64/user.h#L96)

```c
int arm64_files_fork(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="arm64_files_share"></a>

### `arm64_files_share`

`function` | [arch/arm64/user.h:97](../../arch/arm64/user.h#L97)

```c
void arm64_files_share(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="arm64_files_drop"></a>

### `arm64_files_drop`

`function` | [arch/arm64/user.h:98](../../arch/arm64/user.h#L98)

```c
void arm64_files_drop(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="arm64_files_exec"></a>

### `arm64_files_exec`

`function` | [arch/arm64/user.h:100](../../arch/arm64/user.h#L100)

```c
void arm64_files_exec(void);
```

Docstring: Close what execve closes.

---

<a id="arm64_user_out_ok"></a>

### `arm64_user_out_ok`

`function` | [arch/arm64/user.h:102](../../arch/arm64/user.h#L102)

```c
int arm64_user_out_ok(unsigned long p, unsigned long len);
```

Docstring: 1 when the program may write there; the pages exist then.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="arm64_tasks_init"></a>

### `arm64_tasks_init`

`function` | [arch/arm64/user.h:107](../../arch/arm64/user.h#L107)

```c
void arm64_tasks_init(void);
```

Docstring: Turns (task.c).

The kernel is never interrupted to run another program: that happens where it waits, in yield, and on the tick while a program computes. arm64_task_alone is 1 when nobody else can run.

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main)

---

<a id="arm64_task_alone"></a>

### `arm64_task_alone`

`function` | [arch/arm64/user.h:108](../../arch/arm64/user.h#L108)

```c
int arm64_task_alone(void);
```

**Returns:** `int`

---

<a id="arm64_task_wait"></a>

### `arm64_task_wait`

`function` | [arch/arm64/user.h:110](../../arch/arm64/user.h#L110)

```c
int arm64_task_wait(int pid, const char *redirect);
```

Docstring: Wait for a child started with proc_spawn_elf; its exit code.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `redirect` | `char *` |  |  |

**Returns:** `int`

---

<a id="arm64_task_has_terminal"></a>

### `arm64_task_has_terminal`

`function` | [arch/arm64/user.h:112](../../arch/arm64/user.h#L112)

```c
int arm64_task_has_terminal(void);
```

Docstring: 1 when the current program may read the terminal.

**Returns:** `int`

---

<a id="it"></a>

### `it`

`function` | [arch/arm64/user.h:114](../../arch/arm64/user.h#L114)

```c
* claim it (0 when another has it), give it back. */ int arm64_graphics_mine(void);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `0 when another has` |  |  |

**Returns:** `* claim`

---

<a id="arm64_graphics_claim"></a>

### `arm64_graphics_claim`

`function` | [arch/arm64/user.h:116](../../arch/arm64/user.h#L116)

```c
int arm64_graphics_claim(void);
```

**Returns:** `int`

---

<a id="arm64_graphics_release"></a>

### `arm64_graphics_release`

`function` | [arch/arm64/user.h:117](../../arch/arm64/user.h#L117)

```c
void arm64_graphics_release(void);
```

---

<a id="arm64_switch"></a>

### `arm64_switch`

`function` | [arch/arm64/user.h:119](../../arch/arm64/user.h#L119)

```c
void arm64_switch(unsigned long *save, unsigned long next);
```

Docstring: start.S: store the current stack in *save, continue on next.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `save` | `unsigned long *` |  |  |
| `next` | `unsigned long` |  |  |

---

<a id="arm64_task_first"></a>

### `arm64_task_first`

`function` | [arch/arm64/user.h:120](../../arch/arm64/user.h#L120)

```c
void arm64_task_first(void);
```

---

<a id="arm64_clone"></a>

### `arm64_clone`

`function` | [arch/arm64/user.h:125](../../arch/arm64/user.h#L125)

```c
long arm64_clone(const arm64_frame_t *f, unsigned long flags, unsigned long stack, unsigned long parent_tid, unsigned long tls, unsigned long child_tid);
```

Docstring: Linux process calls (clone.c).

Program pointers have been checked; path, argv and envp are kernel copies.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |
| `flags` | `unsigned long` |  |  |
| `stack` | `unsigned long` |  |  |
| `parent_tid` | `unsigned long` |  |  |
| `tls` | `unsigned long` |  |  |
| `child_tid` | `unsigned long` |  |  |

**Returns:** `long`

---

<a id="arm64_exec"></a>

### `arm64_exec`

`function` | [arch/arm64/user.h:127](../../arch/arm64/user.h#L127)

```c
long arm64_exec(arm64_frame_t *f, const char *path, int argc, char **argv, char **envp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `arm64_frame_t *` |  |  |
| `path` | `char *` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |
| `envp` | `char **` |  |  |

**Returns:** `long`

---

<a id="arm64_wait4"></a>

### `arm64_wait4`

`function` | [arch/arm64/user.h:128](../../arch/arm64/user.h#L128)

```c
long arm64_wait4(long pid, int *status, long options);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `long` |  |  |
| `status` | `int *` |  |  |
| `options` | `long` |  |  |

**Returns:** `long`

---

<a id="arm64_futex"></a>

### `arm64_futex`

`function` | [arch/arm64/user.h:129](../../arch/arm64/user.h#L129)

```c
long arm64_futex(const unsigned long *a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `unsigned long *` |  |  |

**Returns:** `long`

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_kill"></a>

### `arm64_kill`

`function` | [arch/arm64/user.h:130](../../arch/arm64/user.h#L130)

```c
long arm64_kill(long pid, long sig);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `long` |  |  |
| `sig` | `long` |  |  |

**Returns:** `long`

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_group_pid"></a>

### `arm64_group_pid`

`function` | [arch/arm64/user.h:132](../../arch/arm64/user.h#L132)

```c
long arm64_group_pid(void);
```

Docstring: Identity as programs see it: the shell's slot is 1.

**Returns:** `long`

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_thread_id"></a>

### `arm64_thread_id`

`function` | [arch/arm64/user.h:133](../../arch/arm64/user.h#L133)

```c
long arm64_thread_id(void);
```

**Returns:** `long`

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_parent_pid"></a>

### `arm64_parent_pid`

`function` | [arch/arm64/user.h:134](../../arch/arm64/user.h#L134)

```c
long arm64_parent_pid(void);
```

**Returns:** `long`

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_clear_tid"></a>

### `arm64_clear_tid`

`function` | [arch/arm64/user.h:135](../../arch/arm64/user.h#L135)

```c
void arm64_clear_tid(unsigned long addr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |

*Called by:* [`arm64_syscall`](arch.arm64.linux_sys.c.md#arm64_syscall)

---

<a id="arm64_exe_path"></a>

### `arm64_exe_path`

`function` `const` | [arch/arm64/user.h:137](../../arch/arm64/user.h#L137)

```c
const char *arm64_exe_path(void);
```

Docstring: Path of the running program (/proc/self/exe).

**Returns:** `char *`

---

<a id="arm64_cwd_changed"></a>

### `arm64_cwd_changed`

`function` | [arch/arm64/user.h:139](../../arch/arm64/user.h#L139)

```c
void arm64_cwd_changed(void);
```

Docstring: Every thread has the working directory of the caller.

---

<a id="arm64_user_enter"></a>

### `arm64_user_enter`

`function` | [arch/arm64/user.h:142](../../arch/arm64/user.h#L142)

```c
long arm64_user_enter(unsigned long entry, unsigned long sp);
```

Docstring: start.S: enter EL0, and unwind to the matching enter.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `entry` | `unsigned long` |  |  |
| `sp` | `unsigned long` |  |  |

**Returns:** `long`

*Called by:* [`k_exec_user`](arch.arm64.user.c.md#k_exec_user)

---

<a id="arm64_user_resume"></a>

### `arm64_user_resume`

`function` | [arch/arm64/user.h:143](../../arch/arm64/user.h#L143)

```c
long arm64_user_resume(const void *frame, unsigned long sp, unsigned long tls);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame` | `void *` |  |  |
| `sp` | `unsigned long` |  |  |
| `tls` | `unsigned long` |  |  |

**Returns:** `long`

---

<a id="arm64_user_leave"></a>

### `arm64_user_leave`

`function` | [arch/arm64/user.h:144](../../arch/arm64/user.h#L144)

```c
void arm64_user_leave(long code) __attribute__((noreturn));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `long` |  |  |

---

## Macros

<a id="upage"></a>

### `UPAGE`

`macro` | [arch/arm64/user.h:9](../../arch/arm64/user.h#L9)

```c
#define UPAGE
```

---

<a id="upage_up"></a>

### `UPAGE_UP`

`macro` | [arch/arm64/user.h:10](../../arch/arm64/user.h#L10)

```c
#define UPAGE_UP(v)
```

*Called by:* [`arm64_user_brk`](arch.arm64.user.c.md#arm64_user_brk), [`arm64_user_discard`](arch.arm64.user.c.md#arm64_user_discard), [`arm64_user_map`](arch.arm64.user.c.md#arm64_user_map), [`arm64_user_protect`](arch.arm64.user.c.md#arm64_user_protect), [`arm64_user_unmap`](arch.arm64.user.c.md#arm64_user_unmap)

---

<a id="uprot_read"></a>

### `UPROT_READ`

`macro` | [arch/arm64/user.h:12](../../arch/arm64/user.h#L12)

```c
#define UPROT_READ
```

---

<a id="uprot_write"></a>

### `UPROT_WRITE`

`macro` | [arch/arm64/user.h:13](../../arch/arm64/user.h#L13)

```c
#define UPROT_WRITE
```

---

<a id="uprot_exec"></a>

### `UPROT_EXEC`

`macro` | [arch/arm64/user.h:14](../../arch/arm64/user.h#L14)

```c
#define UPROT_EXEC
```

---

<a id="uexit_interrupt"></a>

### `UEXIT_INTERRUPT`

`macro` | [arch/arm64/user.h:18](../../arch/arm64/user.h#L18)

```c
#define UEXIT_INTERRUPT
```

Docstring: Exit codes for a program the kernel ends, as a shell reports them: 128 plus the signal Linux would have sent.

---

<a id="uexit_illegal"></a>

### `UEXIT_ILLEGAL`

`macro` | [arch/arm64/user.h:19](../../arch/arm64/user.h#L19)

```c
#define UEXIT_ILLEGAL
```

---

<a id="uexit_no_memory"></a>

### `UEXIT_NO_MEMORY`

`macro` | [arch/arm64/user.h:20](../../arch/arm64/user.h#L20)

```c
#define UEXIT_NO_MEMORY
```

---

<a id="uexit_fault"></a>

### `UEXIT_FAULT`

`macro` | [arch/arm64/user.h:21](../../arch/arm64/user.h#L21)

```c
#define UEXIT_FAULT
```

---

## Variables

<a id="arm64_user_ksp"></a>

### `arm64_user_ksp`

`variable` `extern` | [arch/arm64/user.h:121](../../arch/arm64/user.h#L121)

```c
extern unsigned long arm64_user_ksp;
```

---

# `arch/common/user.h`

> Source: [arch/common/user.h:1](../../arch/common/user.h#L1) | language `h` | coverage 45.3% | [API index](../index.md)

Docstring: Programs: address spaces (user.c), system calls

## Contents

- **Type Aliases:** [`uspace_t`](#uspace_t)
- **Functions:** [`port_user_tables`](#port_user_tables), [`port_space_shell`](#port_space_shell), [`port_space_new`](#port_space_new), [`port_space_current`](#port_space_current), [`port_space_use`](#port_space_use), [`port_space_share`](#port_space_share), [`port_space_delete`](#port_space_delete), [`port_space_fork`](#port_space_fork), [`port_space_empty_shell`](#port_space_empty_shell), [`port_user_stack`](#port_user_stack), [`port_user_brk`](#port_user_brk), [`port_user_map`](#port_user_map), [`port_user_unmap`](#port_user_unmap), [`port_user_protect`](#port_user_protect), [`memory`](#memory), [`port_user_mark_file`](#port_user_mark_file), [`port_user_data_max`](#port_user_data_max), [`port_user_writable`](#port_user_writable), [`port_user_poke`](#port_user_poke), [`port_user_exit`](#port_user_exit), [`port_task_exit`](#port_task_exit), [`port_desktop_turn`](#port_desktop_turn), [`port_check_interrupt`](#port_check_interrupt), [`port_terminal_signal`](#port_terminal_signal), [`port_program_begin`](#port_program_begin), [`port_program_end`](#port_program_end), [`port_user_owns`](#port_user_owns), [`call`](#call), [`port_user_call`](#port_user_call), [`port_user_touch`](#port_user_touch), [`port_user_fault`](#port_user_fault), [`port_user_irq`](#port_user_irq), [`port_syscall`](#port_syscall), [`port_syscall_start`](#port_syscall_start), [`port_syscall_finish`](#port_syscall_finish), [`port_files_new`](#port_files_new), [`port_files_fork`](#port_files_fork), [`port_files_share`](#port_files_share), [`port_files_drop`](#port_files_drop), [`port_files_exec`](#port_files_exec), [`port_user_out_ok`](#port_user_out_ok), [`port_tasks_init`](#port_tasks_init), [`port_task_alone`](#port_task_alone), [`port_task_wait`](#port_task_wait), [`port_task_has_terminal`](#port_task_has_terminal), [`it`](#it), [`port_graphics_claim`](#port_graphics_claim), [`port_graphics_release`](#port_graphics_release), [`port_switch`](#port_switch), [`port_task_first`](#port_task_first), [`port_clone`](#port_clone), [`port_exec`](#port_exec), [`port_wait4`](#port_wait4), [`port_futex`](#port_futex), [`port_kill`](#port_kill), [`port_group_pid`](#port_group_pid), [`port_thread_id`](#port_thread_id), [`port_parent_pid`](#port_parent_pid), [`port_clear_tid`](#port_clear_tid), [`port_exe_path`](#port_exe_path), [`port_cwd_changed`](#port_cwd_changed), [`port_user_enter`](#port_user_enter), [`port_user_resume`](#port_user_resume), [`port_user_leave`](#port_user_leave)
- **Macros:** [`UPAGE`](#upage), [`UPAGE_UP`](#upage_up), [`UPROT_READ`](#uprot_read), [`UPROT_WRITE`](#uprot_write), [`UPROT_EXEC`](#uprot_exec), [`UEXIT_INTERRUPT`](#uexit_interrupt), [`UEXIT_ILLEGAL`](#uexit_illegal), [`UEXIT_NO_MEMORY`](#uexit_no_memory), [`UEXIT_FAULT`](#uexit_fault)
- **Variables:** [`port_user_ksp`](#port_user_ksp)

## Type Aliases

<a id="uspace_t"></a>

### `uspace_t`

`type_alias` | [arch/common/user.h:29](../../arch/common/user.h#L29)

```c
typedef struct uspace uspace_t;
```

Docstring: Address spaces.

One is in use at a time; every call below and the ELF loader act on that one. port_space_new returns 0 without memory.

---

## Functions

<a id="port_user_tables"></a>

### `port_user_tables`

`function` | [arch/common/user.h:25](../../arch/common/user.h#L25)

```c
void port_user_tables(unsigned long *l1);
```

Docstring: Hook the program windows into the boot page table; runs before the MMU is on. l1 maps one gigabyte per entry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l1` | `unsigned long *` |  |  |

*Called by:* [`port_memory_init`](arch.common.memory.c.md#port_memory_init)

---

<a id="port_space_shell"></a>

### `port_space_shell`

`function` | [arch/common/user.h:30](../../arch/common/user.h#L30)

```c
uspace_t *port_space_shell(void);
```

**Returns:** `uspace_t *`

---

<a id="port_space_new"></a>

### `port_space_new`

`function` | [arch/common/user.h:31](../../arch/common/user.h#L31)

```c
uspace_t *port_space_new(void);
```

**Returns:** `uspace_t *`

---

<a id="port_space_current"></a>

### `port_space_current`

`function` | [arch/common/user.h:32](../../arch/common/user.h#L32)

```c
uspace_t *port_space_current(void);
```

**Returns:** `uspace_t *`

---

<a id="port_space_use"></a>

### `port_space_use`

`function` | [arch/common/user.h:33](../../arch/common/user.h#L33)

```c
void port_space_use(uspace_t *sp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

---

<a id="port_space_share"></a>

### `port_space_share`

`function` | [arch/common/user.h:35](../../arch/common/user.h#L35)

```c
uspace_t *port_space_share(uspace_t *sp);
```

Docstring: One more user of a space, and one less: the last frees it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

**Returns:** `uspace_t *`

---

<a id="port_space_delete"></a>

### `port_space_delete`

`function` | [arch/common/user.h:36](../../arch/common/user.h#L36)

```c
void port_space_delete(uspace_t *sp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sp` | `uspace_t *` |  |  |

---

<a id="port_space_fork"></a>

### `port_space_fork`

`function` | [arch/common/user.h:38](../../arch/common/user.h#L38)

```c
uspace_t *port_space_fork(void);
```

Docstring: Copy of the space in use; 0 without memory.

**Returns:** `uspace_t *`

---

<a id="port_space_empty_shell"></a>

### `port_space_empty_shell`

`function` | [arch/common/user.h:40](../../arch/common/user.h#L40)

```c
void port_space_empty_shell(void);
```

Docstring: Free the memory in the shell's space, which nobody uses.

---

<a id="port_user_stack"></a>

### `port_user_stack`

`function` | [arch/common/user.h:43](../../arch/common/user.h#L43)

```c
unsigned long port_user_stack(int argc, char **argv, char **envp);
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

<a id="port_user_brk"></a>

### `port_user_brk`

`function` | [arch/common/user.h:47](../../arch/common/user.h#L47)

```c
long port_user_brk(unsigned long end);
```

Docstring: Address-space calls.

Addresses are page aligned and results negative Linux errno values on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `end` | `unsigned long` |  |  |

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_user_map"></a>

### `port_user_map`

`function` | [arch/common/user.h:48](../../arch/common/user.h#L48)

```c
long port_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed);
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

<a id="port_user_unmap"></a>

### `port_user_unmap`

`function` | [arch/common/user.h:49](../../arch/common/user.h#L49)

```c
long port_user_unmap(unsigned long addr, unsigned long len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_user_protect"></a>

### `port_user_protect`

`function` | [arch/common/user.h:50](../../arch/common/user.h#L50)

```c
long port_user_protect(unsigned long addr, unsigned long len, unsigned prot);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |
| `prot` | `unsigned` |  |  |

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="memory"></a>

### `memory`

`function` | [arch/common/user.h:52](../../arch/common/user.h#L52)

```c
* limit writable memory (0 for none). */ long port_user_discard(unsigned long addr, unsigned long len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `none` | `0 for` |  |  |

**Returns:** `* limit writable`

---

<a id="port_user_mark_file"></a>

### `port_user_mark_file`

`function` | [arch/common/user.h:54](../../arch/common/user.h#L54)

```c
void port_user_mark_file(unsigned long addr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |

---

<a id="port_user_data_max"></a>

### `port_user_data_max`

`function` | [arch/common/user.h:55](../../arch/common/user.h#L55)

```c
void port_user_data_max(unsigned long bytes);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `unsigned long` |  |  |

---

<a id="port_user_writable"></a>

### `port_user_writable`

`function` | [arch/common/user.h:57](../../arch/common/user.h#L57)

```c
int port_user_writable(unsigned long p, unsigned long len);
```

Docstring: 1 when every page of the range may be written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="port_user_poke"></a>

### `port_user_poke`

`function` | [arch/common/user.h:59](../../arch/common/user.h#L59)

```c
int port_user_poke(unsigned long va, const void *src, unsigned long len);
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

<a id="port_user_exit"></a>

### `port_user_exit`

`function` | [arch/common/user.h:63](../../arch/common/user.h#L63)

```c
void port_user_exit(int code) __attribute__((noreturn));
```

Docstring: End the running program, all its threads; does not return.

Callable from its system calls and from an interrupt that arrived while it was running.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

*Called by:* [`port_fault`](arch.arm64.platform.c.md#port_fault), [`do_group_exit`](arch.common.process.c.md#do_group_exit), [`do_proc_exit`](arch.common.process.c.md#do_proc_exit), [`port_user_fault`](arch.common.user.c.md#port_user_fault), [`port_kernel_trap`](arch.riscv64.platform.c.md#port_kernel_trap)

---

<a id="port_task_exit"></a>

### `port_task_exit`

`function` | [arch/common/user.h:67](../../arch/common/user.h#L67)

```c
void port_task_exit(int code, int whole_program) __attribute__((noreturn));
```

Docstring: The same for exit (every thread or only the caller): its parent sees an exit code, not a signal.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |
| `whole_program` | `int` |  |  |

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_desktop_turn"></a>

### `port_desktop_turn`

`function` | [arch/common/user.h:71](../../arch/common/user.h#L71)

```c
void port_desktop_turn(void);
```

Docstring: Run the desktop (clock, pointer, dock) when it is due.

The shell does while it waits for a key; while a program runs in its place nobody else would. Called where no kernel lock is held.

*Called by:* [`port_user_call`](arch.common.user.c.md#port_user_call)

---

<a id="port_check_interrupt"></a>

### `port_check_interrupt`

`function` | [arch/common/user.h:74](../../arch/common/user.h#L74)

```c
void port_check_interrupt(void);
```

Docstring: End the foreground program and what it forked when Ctrl+C is waiting on its terminal.

*Called by:* [`port_user_irq`](arch.common.user.c.md#port_user_irq)

---

<a id="port_terminal_signal"></a>

### `port_terminal_signal`

`function` | [arch/common/user.h:76](../../arch/common/user.h#L76)

```c
void port_terminal_signal(int group, int sig);
```

Docstring: The same from the terminal, while a program reads it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `group` | `int` |  |  |
| `sig` | `int` |  |  |

---

<a id="port_program_begin"></a>

### `port_program_begin`

`function` | [arch/common/user.h:79](../../arch/common/user.h#L79)

```c
void port_program_begin(const char *name);
```

Docstring: Around a foreground program: its task state, and at its end the wait for its threads.

Returns the final exit code.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

*Called by:* [`k_exec_user`](arch.common.user.c.md#k_exec_user)

---

<a id="port_program_end"></a>

### `port_program_end`

`function` | [arch/common/user.h:80](../../arch/common/user.h#L80)

```c
int port_program_end(int code);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

**Returns:** `int`

*Called by:* [`k_exec_user`](arch.common.user.c.md#k_exec_user)

---

<a id="port_user_owns"></a>

### `port_user_owns`

`function` | [arch/common/user.h:84](../../arch/common/user.h#L84)

```c
int port_user_owns(unsigned long va);
```

Docstring: 1 when va belongs to the running program: a kernel fault there is the program's fault.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |

**Returns:** `int`

*Called by:* [`port_fault`](arch.arm64.platform.c.md#port_fault), [`port_kernel_trap`](arch.riscv64.platform.c.md#port_kernel_trap)

---

<a id="call"></a>

### `call`

`function` | [arch/common/user.h:87](../../arch/common/user.h#L87)

```c
* call (interrupts are masked again on return);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `return` | `interrupts are masked again on` |  |  |

**Returns:** `*`

---

<a id="port_user_call"></a>

### `port_user_call`

`function` | [arch/common/user.h:90](../../arch/common/user.h#L90)

```c
void port_user_call(port_frame_t *f);
```

Docstring: What the trap handler of a port calls for a program: a system call (interrupts are masked again on return); a page fault that needed one of UPROT_*; anything else, which ends the program with an exit code. cause is the processor's number for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

*Called by:* [`port_user_sync`](arch.arm64.platform.c.md#port_user_sync), [`port_program_trap`](arch.riscv64.platform.c.md#port_program_trap)

---

<a id="port_user_touch"></a>

### `port_user_touch`

`function` | [arch/common/user.h:91](../../arch/common/user.h#L91)

```c
void port_user_touch(port_frame_t *f, unsigned long cause, unsigned long addr, unsigned need);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `cause` | `unsigned long` |  |  |
| `addr` | `unsigned long` |  |  |
| `need` | `unsigned` |  |  |

*Called by:* [`port_user_sync`](arch.arm64.platform.c.md#port_user_sync), [`port_program_trap`](arch.riscv64.platform.c.md#port_program_trap)

---

<a id="port_user_fault"></a>

### `port_user_fault`

`function` | [arch/common/user.h:92](../../arch/common/user.h#L92)

```c
void port_user_fault(const port_frame_t *f, unsigned long cause, unsigned long addr, int code) __attribute__((noreturn));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `cause` | `unsigned long` |  |  |
| `addr` | `unsigned long` |  |  |
| `code` | `int` |  |  |

*Called by:* [`port_user_sync`](arch.arm64.platform.c.md#port_user_sync), [`port_program_trap`](arch.riscv64.platform.c.md#port_program_trap)

---

<a id="port_user_irq"></a>

### `port_user_irq`

`function` | [arch/common/user.h:96](../../arch/common/user.h#L96)

```c
void port_user_irq(port_frame_t *f);
```

Docstring: Interrupt taken while a program computed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

*Called by:* [`port_program_trap`](arch.riscv64.platform.c.md#port_program_trap)

---

<a id="port_syscall"></a>

### `port_syscall`

`function` | [arch/common/user.h:99](../../arch/common/user.h#L99)

```c
long port_syscall(port_frame_t *f);
```

Docstring: Dispatch the system call in f (PORT_NR_ARG, PORT_ARGS).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |

**Returns:** `long`

*Called by:* [`port_user_call`](arch.common.user.c.md#port_user_call)

---

<a id="port_syscall_start"></a>

### `port_syscall_start`

`function` | [arch/common/user.h:103](../../arch/common/user.h#L103)

```c
void port_syscall_start(int terminal);
```

Docstring: Descriptor table and working directory of the current program.

With terminal set it also gets the terminal in line mode, given back at the end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminal` | `int` |  |  |

*Called by:* [`k_exec_user`](arch.common.user.c.md#k_exec_user)

---

<a id="port_syscall_finish"></a>

### `port_syscall_finish`

`function` | [arch/common/user.h:104](../../arch/common/user.h#L104)

```c
void port_syscall_finish(int terminal);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminal` | `int` |  |  |

*Called by:* [`k_exec_user`](arch.common.user.c.md#k_exec_user)

---

<a id="port_files_new"></a>

### `port_files_new`

`function` | [arch/common/user.h:107](../../arch/common/user.h#L107)

```c
int port_files_new(int pid);
```

Docstring: Descriptor table of a task: a new one, a copy of the current one or the same one.

0 without memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="port_files_fork"></a>

### `port_files_fork`

`function` | [arch/common/user.h:108](../../arch/common/user.h#L108)

```c
int port_files_fork(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="port_files_share"></a>

### `port_files_share`

`function` | [arch/common/user.h:109](../../arch/common/user.h#L109)

```c
void port_files_share(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="port_files_drop"></a>

### `port_files_drop`

`function` | [arch/common/user.h:110](../../arch/common/user.h#L110)

```c
void port_files_drop(int pid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

---

<a id="port_files_exec"></a>

### `port_files_exec`

`function` | [arch/common/user.h:112](../../arch/common/user.h#L112)

```c
void port_files_exec(void);
```

Docstring: Close what execve closes.

---

<a id="port_user_out_ok"></a>

### `port_user_out_ok`

`function` | [arch/common/user.h:114](../../arch/common/user.h#L114)

```c
int port_user_out_ok(unsigned long p, unsigned long len);
```

Docstring: 1 when the program may write there; the pages exist then.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned long` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="port_tasks_init"></a>

### `port_tasks_init`

`function` | [arch/common/user.h:119](../../arch/common/user.h#L119)

```c
void port_tasks_init(void);
```

Docstring: Turns (task.c).

The kernel is never interrupted to run another program: that happens where it waits, in yield, and on the tick while a program computes. port_task_alone is 1 when nobody else can run.

*Called by:* [`port_main`](arch.common.main.c.md#port_main)

---

<a id="port_task_alone"></a>

### `port_task_alone`

`function` | [arch/common/user.h:120](../../arch/common/user.h#L120)

```c
int port_task_alone(void);
```

**Returns:** `int`

---

<a id="port_task_wait"></a>

### `port_task_wait`

`function` | [arch/common/user.h:122](../../arch/common/user.h#L122)

```c
int port_task_wait(int pid, const char *redirect);
```

Docstring: Wait for a child started with proc_spawn_elf; its exit code.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `redirect` | `char *` |  |  |

**Returns:** `int`

---

<a id="port_task_has_terminal"></a>

### `port_task_has_terminal`

`function` | [arch/common/user.h:124](../../arch/common/user.h#L124)

```c
int port_task_has_terminal(void);
```

Docstring: 1 when the current program may read the terminal.

**Returns:** `int`

---

<a id="it"></a>

### `it`

`function` | [arch/common/user.h:126](../../arch/common/user.h#L126)

```c
* claim it (0 when another has it), give it back. */ int port_graphics_mine(void);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `0 when another has` |  |  |

**Returns:** `* claim`

---

<a id="port_graphics_claim"></a>

### `port_graphics_claim`

`function` | [arch/common/user.h:128](../../arch/common/user.h#L128)

```c
int port_graphics_claim(void);
```

**Returns:** `int`

---

<a id="port_graphics_release"></a>

### `port_graphics_release`

`function` | [arch/common/user.h:129](../../arch/common/user.h#L129)

```c
void port_graphics_release(void);
```

---

<a id="port_switch"></a>

### `port_switch`

`function` | [arch/common/user.h:131](../../arch/common/user.h#L131)

```c
void port_switch(unsigned long *save, unsigned long next);
```

Docstring: start.S: store the current stack in *save, continue on next.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `save` | `unsigned long *` |  |  |
| `next` | `unsigned long` |  |  |

---

<a id="port_task_first"></a>

### `port_task_first`

`function` | [arch/common/user.h:132](../../arch/common/user.h#L132)

```c
void port_task_first(void);
```

---

<a id="port_clone"></a>

### `port_clone`

`function` | [arch/common/user.h:137](../../arch/common/user.h#L137)

```c
long port_clone(const port_frame_t *f, unsigned long flags, unsigned long stack, unsigned long parent_tid, unsigned long tls, unsigned long child_tid);
```

Docstring: Linux process calls (clone.c).

Program pointers have been checked; path, argv and envp are kernel copies.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `flags` | `unsigned long` |  |  |
| `stack` | `unsigned long` |  |  |
| `parent_tid` | `unsigned long` |  |  |
| `tls` | `unsigned long` |  |  |
| `child_tid` | `unsigned long` |  |  |

**Returns:** `long`

---

<a id="port_exec"></a>

### `port_exec`

`function` | [arch/common/user.h:139](../../arch/common/user.h#L139)

```c
long port_exec(port_frame_t *f, const char *path, int argc, char **argv, char **envp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `port_frame_t *` |  |  |
| `path` | `char *` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |
| `envp` | `char **` |  |  |

**Returns:** `long`

---

<a id="port_wait4"></a>

### `port_wait4`

`function` | [arch/common/user.h:140](../../arch/common/user.h#L140)

```c
long port_wait4(long pid, int *status, long options);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `long` |  |  |
| `status` | `int *` |  |  |
| `options` | `long` |  |  |

**Returns:** `long`

---

<a id="port_futex"></a>

### `port_futex`

`function` | [arch/common/user.h:141](../../arch/common/user.h#L141)

```c
long port_futex(const unsigned long *a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `unsigned long *` |  |  |

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_kill"></a>

### `port_kill`

`function` | [arch/common/user.h:142](../../arch/common/user.h#L142)

```c
long port_kill(long pid, long sig);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `long` |  |  |
| `sig` | `long` |  |  |

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_group_pid"></a>

### `port_group_pid`

`function` | [arch/common/user.h:144](../../arch/common/user.h#L144)

```c
long port_group_pid(void);
```

Docstring: Identity as programs see it: the shell's slot is 1.

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_thread_id"></a>

### `port_thread_id`

`function` | [arch/common/user.h:145](../../arch/common/user.h#L145)

```c
long port_thread_id(void);
```

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_parent_pid"></a>

### `port_parent_pid`

`function` | [arch/common/user.h:146](../../arch/common/user.h#L146)

```c
long port_parent_pid(void);
```

**Returns:** `long`

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_clear_tid"></a>

### `port_clear_tid`

`function` | [arch/common/user.h:147](../../arch/common/user.h#L147)

```c
void port_clear_tid(unsigned long addr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |

*Called by:* [`port_syscall`](arch.common.linux_sys.c.md#port_syscall)

---

<a id="port_exe_path"></a>

### `port_exe_path`

`function` `const` | [arch/common/user.h:149](../../arch/common/user.h#L149)

```c
const char *port_exe_path(void);
```

Docstring: Path of the running program (/proc/self/exe).

**Returns:** `char *`

---

<a id="port_cwd_changed"></a>

### `port_cwd_changed`

`function` | [arch/common/user.h:151](../../arch/common/user.h#L151)

```c
void port_cwd_changed(void);
```

Docstring: Every thread has the working directory of the caller.

---

<a id="port_user_enter"></a>

### `port_user_enter`

`function` | [arch/common/user.h:154](../../arch/common/user.h#L154)

```c
long port_user_enter(unsigned long entry, unsigned long sp);
```

Docstring: start.S: enter a program, and unwind to the matching enter.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `entry` | `unsigned long` |  |  |
| `sp` | `unsigned long` |  |  |

**Returns:** `long`

*Called by:* [`k_exec_user`](arch.common.user.c.md#k_exec_user)

---

<a id="port_user_resume"></a>

### `port_user_resume`

`function` | [arch/common/user.h:155](../../arch/common/user.h#L155)

```c
long port_user_resume(const void *frame, unsigned long sp, unsigned long tls);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame` | `void *` |  |  |
| `sp` | `unsigned long` |  |  |
| `tls` | `unsigned long` |  |  |

**Returns:** `long`

---

<a id="port_user_leave"></a>

### `port_user_leave`

`function` | [arch/common/user.h:156](../../arch/common/user.h#L156)

```c
void port_user_leave(long code) __attribute__((noreturn));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `long` |  |  |

---

## Macros

<a id="upage"></a>

### `UPAGE`

`macro` | [arch/common/user.h:9](../../arch/common/user.h#L9)

```c
#define UPAGE
```

---

<a id="upage_up"></a>

### `UPAGE_UP`

`macro` | [arch/common/user.h:10](../../arch/common/user.h#L10)

```c
#define UPAGE_UP(v)
```

*Called by:* [`port_user_brk`](arch.common.user.c.md#port_user_brk), [`port_user_discard`](arch.common.user.c.md#port_user_discard), [`port_user_map`](arch.common.user.c.md#port_user_map), [`port_user_protect`](arch.common.user.c.md#port_user_protect), [`port_user_unmap`](arch.common.user.c.md#port_user_unmap)

---

<a id="uprot_read"></a>

### `UPROT_READ`

`macro` | [arch/common/user.h:12](../../arch/common/user.h#L12)

```c
#define UPROT_READ
```

---

<a id="uprot_write"></a>

### `UPROT_WRITE`

`macro` | [arch/common/user.h:13](../../arch/common/user.h#L13)

```c
#define UPROT_WRITE
```

---

<a id="uprot_exec"></a>

### `UPROT_EXEC`

`macro` | [arch/common/user.h:14](../../arch/common/user.h#L14)

```c
#define UPROT_EXEC
```

---

<a id="uexit_interrupt"></a>

### `UEXIT_INTERRUPT`

`macro` | [arch/common/user.h:18](../../arch/common/user.h#L18)

```c
#define UEXIT_INTERRUPT
```

Docstring: Exit codes for a program the kernel ends, as a shell reports them: 128 plus the signal Linux would have sent.

---

<a id="uexit_illegal"></a>

### `UEXIT_ILLEGAL`

`macro` | [arch/common/user.h:19](../../arch/common/user.h#L19)

```c
#define UEXIT_ILLEGAL
```

---

<a id="uexit_no_memory"></a>

### `UEXIT_NO_MEMORY`

`macro` | [arch/common/user.h:20](../../arch/common/user.h#L20)

```c
#define UEXIT_NO_MEMORY
```

---

<a id="uexit_fault"></a>

### `UEXIT_FAULT`

`macro` | [arch/common/user.h:21](../../arch/common/user.h#L21)

```c
#define UEXIT_FAULT
```

---

## Variables

<a id="port_user_ksp"></a>

### `port_user_ksp`

`variable` `extern` | [arch/common/user.h:133](../../arch/common/user.h#L133)

```c
extern unsigned long port_user_ksp;
```

---

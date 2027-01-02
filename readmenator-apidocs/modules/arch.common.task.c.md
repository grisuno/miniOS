# `arch/common/task.c`

> Source: [arch/common/task.c:1](../../arch/common/task.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

Docstring: Several user programs in turns, on one processor.

## Contents

- **Functions:** [`vga_mode_set`](#vga_mode_set), [`vga_mode_is_active`](#vga_mode_is_active), [`port_alive`](#port_alive), [`port_graphics_mine`](#port_graphics_mine), [`port_graphics_claim`](#port_graphics_claim), [`port_graphics_release`](#port_graphics_release), [`port_tasks_init`](#port_tasks_init), [`proc_get`](#proc_get), [`port_task_alone`](#port_task_alone), [`yield`](#yield), [`schedule`](#schedule), [`port_desktop_turn`](#port_desktop_turn), [`idle_rest`](#idle_rest), [`arch_wait`](#arch_wait), [`port_group_others`](#port_group_others), [`port_end_group`](#port_end_group), [`port_user_exit`](#port_user_exit), [`port_task_exit`](#port_task_exit), [`port_futex_wake`](#port_futex_wake), [`port_check_interrupt`](#port_check_interrupt), [`port_terminal_signal`](#port_terminal_signal), [`port_program_end`](#port_program_end), [`port_cwd_changed`](#port_cwd_changed), [`port_task_first`](#port_task_first), [`port_slot_new`](#port_slot_new), [`port_slot_cancel`](#port_slot_cancel), [`port_slot_start`](#port_slot_start), [`proc_spawn_elf`](#proc_spawn_elf), [`port_reap`](#port_reap), [`shell_nchildren`](#shell_nchildren), [`shell_reap_nb`](#shell_reap_nb), [`shell_reap_one`](#shell_reap_one), [`do_kill`](#do_kill), [`do_setpgid`](#do_setpgid), [`signal_send_pgrp`](#signal_send_pgrp), [`port_task_has_terminal`](#port_task_has_terminal), [`port_task_wait`](#port_task_wait), [`spawn_execute`](#spawn_execute), [`io_event_seq`](#io_event_seq), [`io_event_post`](#io_event_post), [`io_event_nap`](#io_event_nap), [`tick_nap`](#tick_nap), [`arch_proc_maps`](#arch_proc_maps)
- **Macros:** [`KSTACK_ALIGN`](#kstack_align), [`KSTACK_MARK`](#kstack_mark), [`EXIT_KILLED`](#exit_killed), [`E_PERM`](#e_perm), [`E_SRCH`](#e_srch), [`E_AGAIN`](#e_again), [`E_NOMEM`](#e_nomem), [`KEY_CTRL_C`](#key_ctrl_c), [`SHELL_NAME`](#shell_name), [`tasks`](#tasks)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_common_task_c__port_graphics_claim(["port_graphics_claim"])
    n_arch_common_task_c__port_alive(["port_alive"])
    n_arch_common_task_c__port_graphics_mine(["port_graphics_mine"])
    n_arch_common_task_c__port_graphics_release(["port_graphics_release"])
    n_arch_common_task_c__vga_mode_set(["vga_mode_set"])
    n_arch_common_task_c__yield(["yield"])
    n_arch_common_task_c__port_user_exit(["port_user_exit"])
    n_arch_common_task_c__schedule(["schedule"])
    n_arch_common_task_c__idle_rest(["idle_rest"])
    n_arch_common_task_c__arch_wait(["arch_wait"])
    n_arch_common_task_c__port_desktop_turn(["port_desktop_turn"])
    n_arch_common_task_c__port_group_others(["port_group_others"])
    n_arch_common_task_c__port_end_group(["port_end_group"])
    n_arch_common_task_c__port_task_exit(["port_task_exit"])
    n_arch_common_task_c__port_check_interrupt(["port_check_interrupt"])
    n_arch_common_task_c__port_terminal_signal(["port_terminal_signal"])
    n_arch_common_task_c__port_cwd_changed(["port_cwd_changed"])
    n_arch_common_task_c__port_task_first(["port_task_first"])
    n_arch_common_task_c__proc_spawn_elf(["proc_spawn_elf"])
    n_arch_common_task_c__port_slot_cancel(["port_slot_cancel"])
    n_arch_common_task_c__port_slot_new(["port_slot_new"])
    n_arch_common_task_c__port_slot_start(["port_slot_start"])
    n_arch_common_task_c__shell_reap_nb(["shell_reap_nb"])
    n_arch_common_task_c__port_reap(["port_reap"])
    n_arch_common_task_c__shell_reap_one(["shell_reap_one"])
    n_arch_common_task_c__port_graphics_claim --> n_arch_common_task_c__port_alive
    n_arch_common_task_c__port_graphics_claim --> n_arch_common_task_c__port_graphics_mine
    n_arch_common_task_c__port_graphics_release --> n_arch_common_task_c__port_alive
    n_arch_common_task_c__port_graphics_release --> n_arch_common_task_c__port_graphics_mine
    n_arch_common_task_c__port_graphics_release --> n_arch_common_task_c__vga_mode_set
    n_arch_common_task_c__yield --> n_arch_common_task_c__port_user_exit
    n_arch_common_task_c__schedule --> n_arch_common_task_c__yield
    n_arch_common_task_c__idle_rest --> n_arch_common_task_c__arch_wait
    n_arch_common_task_c__arch_wait --> n_arch_common_task_c__port_desktop_turn
    n_arch_common_task_c__arch_wait --> n_arch_common_task_c__yield
    n_arch_common_task_c__port_group_others --> n_arch_common_task_c__port_alive
    n_arch_common_task_c__port_end_group --> n_arch_common_task_c__port_alive
    n_arch_common_task_c__port_user_exit --> n_arch_common_task_c__port_end_group
    n_arch_common_task_c__port_task_exit --> n_arch_common_task_c__port_end_group
    n_arch_common_task_c__port_check_interrupt --> n_arch_common_task_c__port_desktop_turn
    n_arch_common_task_c__port_check_interrupt --> n_arch_common_task_c__port_user_exit
    n_arch_common_task_c__port_terminal_signal --> n_arch_common_task_c__port_user_exit
    n_arch_common_task_c__port_cwd_changed --> n_arch_common_task_c__port_alive
    n_arch_common_task_c__port_task_first --> n_arch_common_task_c__yield
    n_arch_common_task_c__proc_spawn_elf --> n_arch_common_task_c__port_slot_cancel
    n_arch_common_task_c__proc_spawn_elf --> n_arch_common_task_c__port_slot_new
    n_arch_common_task_c__proc_spawn_elf --> n_arch_common_task_c__port_slot_start
    n_arch_common_task_c__shell_reap_nb --> n_arch_common_task_c__port_reap
    n_arch_common_task_c__shell_reap_one --> n_arch_common_task_c__port_reap
```

## Functions

<a id="vga_mode_set"></a>

### `vga_mode_set`

`function` | [arch/common/task.c:37](../../arch/common/task.c#L37)

```c
void vga_mode_set(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

*Called by:* [`port_graphics_release`](#port_graphics_release)

---

<a id="vga_mode_is_active"></a>

### `vga_mode_is_active`

`function` | [arch/common/task.c:38](../../arch/common/task.c#L38)

```c
int vga_mode_is_active(void)
```

**Returns:** `int`

---

<a id="port_alive"></a>

### `port_alive`

`function` | [arch/common/task.c:40](../../arch/common/task.c#L40)

```c
int port_alive(int pid)
```

Docstring: 1 while the slot holds a task that has not ended.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_alive`](#port_alive) (arch/common/task.h:61).

*Called by:* [`do_setpgid`](#do_setpgid), [`port_cwd_changed`](#port_cwd_changed), [`port_end_group`](#port_end_group), [`port_graphics_claim`](#port_graphics_claim), [`port_graphics_release`](#port_graphics_release), [`port_group_others`](#port_group_others), [`signal_send_pgrp`](#signal_send_pgrp)

---

<a id="port_graphics_mine"></a>

### `port_graphics_mine`

`function` | [arch/common/task.c:45](../../arch/common/task.c#L45)

```c
int port_graphics_mine(void)
```

Docstring: The window belongs to a program, whichever thread asks.

**Returns:** `int`

*Calls:* [`task_group`](arch.common.task.h.md#task_group)

*Called by:* [`port_graphics_claim`](#port_graphics_claim), [`port_graphics_release`](#port_graphics_release)

---

<a id="port_graphics_claim"></a>

### `port_graphics_claim`

`function` | [arch/common/task.c:49](../../arch/common/task.c#L49)

```c
int port_graphics_claim(void)
```

**Returns:** `int`

*Calls:* [`port_alive`](#port_alive), [`port_graphics_mine`](#port_graphics_mine), [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_graphics_release"></a>

### `port_graphics_release`

`function` | [arch/common/task.c:61](../../arch/common/task.c#L61)

```c
void port_graphics_release(void)
```

*Calls:* [`port_alive`](#port_alive), [`port_graphics_mine`](#port_graphics_mine), [`vga_mode_set`](#vga_mode_set), [`task_group`](arch.common.task.h.md#task_group), [`kbd_flush_all`](headers.drivers.kbd.h.md#kbd_flush_all), [`kbd_raw_mode_set`](headers.drivers.kbd.h.md#kbd_raw_mode_set), [`vga_fb_set_gfx_mode`](headers.vga_fb.h.md#vga_fb_set_gfx_mode)

---

<a id="port_tasks_init"></a>

### `port_tasks_init`

`function` | [arch/common/task.c:76](../../arch/common/task.c#L76)

```c
void port_tasks_init(void)
```

Docstring: Turns (task.c).

The kernel is never interrupted to run another program: that happens where it waits, in yield, and on the tick while a program computes. port_task_alone is 1 when nobody else can run.

> **Inherited:** Documentation from [`port_tasks_init`](#port_tasks_init) (arch/common/user.h:119).

---

<a id="proc_get"></a>

### `proc_get`

`function` | [arch/common/task.c:88](../../arch/common/task.c#L88)

```c
proc_t *proc_get(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `proc_t *`

---

<a id="port_task_alone"></a>

### `port_task_alone`

`function` | [arch/common/task.c:114](../../arch/common/task.c#L114)

```c
int port_task_alone(void)
```

**Returns:** `int`

---

<a id="yield"></a>

### `yield`

`function` | [arch/common/task.c:120](../../arch/common/task.c#L120)

```c
void yield(void)
```

Docstring: Give the others a turn.

A program that was ended meanwhile does not come back from here.

*Calls:* [`port_user_exit`](#port_user_exit), [`KILL_CODE`](arch.common.task.h.md#kill_code)

*Called by:* [`arch_wait`](#arch_wait), [`io_event_nap`](#io_event_nap), [`port_task_first`](#port_task_first), [`port_task_wait`](#port_task_wait), [`schedule`](#schedule), [`tick_nap`](#tick_nap)

---

<a id="schedule"></a>

### `schedule`

`function` | [arch/common/task.c:150](../../arch/common/task.c#L150)

```c
void schedule(void)
```

*Calls:* [`yield`](#yield)

---

<a id="port_desktop_turn"></a>

### `port_desktop_turn`

`function` | [arch/common/task.c:154](../../arch/common/task.c#L154)

```c
void port_desktop_turn(void)
```

Docstring: Run the desktop (clock, pointer, dock) when it is due.

The shell does while it waits for a key; while a program runs in its place nobody else would. Called where no kernel lock is held.

> **Inherited:** Documentation from [`port_desktop_turn`](#port_desktop_turn) (arch/common/user.h:71).

*Calls:* [`vga_fb_poll_tick`](headers.vga_fb.h.md#vga_fb_poll_tick)

*Called by:* [`arch_wait`](#arch_wait), [`port_check_interrupt`](#port_check_interrupt)

---

<a id="idle_rest"></a>

### `idle_rest`

`function` | [arch/common/task.c:165](../../arch/common/task.c#L165)

```c
int idle_rest(int (*pending)(void))
```

Docstring: Turn waiting kernel loops into turns for others.

The shell polls the keyboard and draws the desktop between turns, so it keeps the processor for a round of polls first.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `void` | `int (*pending)( )` |  |  |

**Returns:** `int`

*Calls:* [`arch_wait`](#arch_wait)

---

<a id="arch_wait"></a>

### `arch_wait`

`function` | [arch/common/task.c:171](../../arch/common/task.c#L171)

```c
void arch_wait(void)
```

Docstring: One round of a loop that waits for input or a device; the kernel is not preempted here, so this is where others run (arch/arm64/task.c).

> **Inherited:** Documentation from [`arch_wait`](#arch_wait) (headers/arch/arm64/cpu_ops.h:16).

*Calls:* [`port_desktop_turn`](#port_desktop_turn), [`yield`](#yield)

*Called by:* [`idle_rest`](#idle_rest)

---

<a id="port_group_others"></a>

### `port_group_others`

`function` | [arch/common/task.c:181](../../arch/common/task.c#L181)

```c
int port_group_others(void)
```

Docstring: Highest number of threads of the group besides the caller.

**Returns:** `int`

> **Inherited:** Documentation from [`port_group_others`](#port_group_others) (arch/common/task.h:80).

*Calls:* [`port_alive`](#port_alive), [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_end_group"></a>

### `port_end_group`

`function` | [arch/common/task.c:188](../../arch/common/task.c#L188)

```c
void port_end_group(int group, int code, int exited)
```

Docstring: End every thread of a program, but not the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `group` | `int` |  |  |
| `code` | `int` |  |  |
| `exited` | `int` |  |  |

> **Inherited:** Documentation from [`port_end_group`](#port_end_group) (arch/common/task.h:76).

*Calls:* [`port_alive`](#port_alive)

*Called by:* [`port_task_exit`](#port_task_exit), [`port_user_exit`](#port_user_exit)

---

<a id="port_user_exit"></a>

### `port_user_exit`

`function` | [arch/common/task.c:198](../../arch/common/task.c#L198)

```c
void port_user_exit(int code)
```

Docstring: End the running program, all its threads; does not return.

Callable from its system calls and from an interrupt that arrived while it was running.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

> **Inherited:** Documentation from [`port_user_exit`](#port_user_exit) (arch/common/user.h:63).

*Calls:* [`port_end_group`](#port_end_group), [`task_group`](arch.common.task.h.md#task_group)

*Called by:* [`port_check_interrupt`](#port_check_interrupt), [`port_terminal_signal`](#port_terminal_signal), [`yield`](#yield)

---

<a id="port_task_exit"></a>

### `port_task_exit`

`function` | [arch/common/task.c:204](../../arch/common/task.c#L204)

```c
void port_task_exit(int code, int whole_program)
```

Docstring: The same for exit (every thread or only the caller): its parent sees an exit code, not a signal.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |
| `whole_program` | `int` |  |  |

> **Inherited:** Documentation from [`port_task_exit`](#port_task_exit) (arch/common/user.h:67).

*Calls:* [`port_end_group`](#port_end_group), [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_futex_wake"></a>

### `port_futex_wake`

`function` | [arch/common/task.c:211](../../arch/common/task.c#L211)

```c
int port_futex_wake(unsigned long addr, int most)
```

Docstring: Wake futex waiters of the current space; how many woke.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `most` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_futex_wake`](#port_futex_wake) (arch/common/task.h:78).

---

<a id="port_check_interrupt"></a>

### `port_check_interrupt`

`function` | [arch/common/task.c:245](../../arch/common/task.c#L245)

```c
void port_check_interrupt(void)
```

Docstring: End the foreground program and what it forked when Ctrl+C is waiting on its terminal.

> **Inherited:** Documentation from [`port_check_interrupt`](#port_check_interrupt) (arch/common/user.h:74).

*Calls:* [`port_desktop_turn`](#port_desktop_turn), [`port_user_exit`](#port_user_exit)

---

<a id="port_terminal_signal"></a>

### `port_terminal_signal`

`function` | [arch/common/task.c:252](../../arch/common/task.c#L252)

```c
void port_terminal_signal(int group, int sig)
```

Docstring: The same from the terminal, while a program reads it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `group` | `int` |  |  |
| `sig` | `int` |  |  |

> **Inherited:** Documentation from [`port_terminal_signal`](#port_terminal_signal) (arch/common/user.h:76).

*Calls:* [`port_user_exit`](#port_user_exit)

---

<a id="port_program_end"></a>

### `port_program_end`

`function` | [arch/common/task.c:293](../../arch/common/task.c#L293)

```c
int port_program_end(int code)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

**Returns:** `int`

---

<a id="port_cwd_changed"></a>

### `port_cwd_changed`

`function` | [arch/common/task.c:304](../../arch/common/task.c#L304)

```c
void port_cwd_changed(void)
```

Docstring: Every thread has the working directory of the caller.

> **Inherited:** Documentation from [`port_cwd_changed`](#port_cwd_changed) (arch/common/user.h:151).

*Calls:* [`port_alive`](#port_alive), [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_task_first"></a>

### `port_task_first`

`function` | [arch/common/task.c:313](../../arch/common/task.c#L313)

```c
void port_task_first(void)
```

Docstring: First thing a new task's kernel stack runs.

Never returns: the slot waits as a zombie until its parent collects the exit code, or until the next look for a free slot when it has none.

*Calls:* [`yield`](#yield), [`KILL_CODE`](arch.common.task.h.md#kill_code)

---

<a id="port_slot_new"></a>

### `port_slot_new`

`function` | [arch/common/task.c:367](../../arch/common/task.c#L367)

```c
int port_slot_new(const char *name)
```

Docstring: Reserve a slot with a kernel stack that starts in port_task_first; space and descriptors are the caller's to add, then port_slot_start.

Negative errno when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_slot_new`](#port_slot_new) (arch/common/task.h:65).

*Called by:* [`proc_spawn_elf`](#proc_spawn_elf)

---

<a id="port_slot_cancel"></a>

### `port_slot_cancel`

`function` | [arch/common/task.c:402](../../arch/common/task.c#L402)

```c
void port_slot_cancel(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`proc_spawn_elf`](#proc_spawn_elf)

---

<a id="port_slot_start"></a>

### `port_slot_start`

`function` | [arch/common/task.c:408](../../arch/common/task.c#L408)

```c
void port_slot_start(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`proc_spawn_elf`](#proc_spawn_elf)

---

<a id="proc_spawn_elf"></a>

### `proc_spawn_elf`

`function` | [arch/common/task.c:412](../../arch/common/task.c#L412)

```c
int proc_spawn_elf(const char *name, void *data, unsigned size, int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `data` | `void *` |  |  |
| `size` | `unsigned` |  |  |
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`port_slot_cancel`](#port_slot_cancel), [`port_slot_new`](#port_slot_new), [`port_slot_start`](#port_slot_start), [`pledge_exec`](headers.pledge.h.md#pledge_exec), [`pledge_inherit`](headers.pledge.h.md#pledge_inherit), [`proc_sec_set_args`](headers.proc_sec.h.md#proc_sec_set_args)

*Called by:* [`spawn_execute`](#spawn_execute)

---

<a id="port_reap"></a>

### `port_reap`

`function` | [arch/common/task.c:441](../../arch/common/task.c#L441)

```c
int port_reap(int pid, int forked, int *code, int *exited)
```

Docstring: Collect an ended child of the current program: pid or -1 for any; forked selects whose child it is. -1 when none has ended.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `forked` | `int` |  |  |
| `code` | `int *` |  |  |
| `exited` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`port_reap`](#port_reap) (arch/common/task.h:70).

*Calls:* [`task_group`](arch.common.task.h.md#task_group)

*Called by:* [`port_task_wait`](#port_task_wait), [`shell_reap_nb`](#shell_reap_nb), [`shell_reap_one`](#shell_reap_one)

---

<a id="shell_nchildren"></a>

### `shell_nchildren`

`function` | [arch/common/task.c:455](../../arch/common/task.c#L455)

```c
int shell_nchildren(void)
```

**Returns:** `int`

---

<a id="shell_reap_nb"></a>

### `shell_reap_nb`

`function` | [arch/common/task.c:464](../../arch/common/task.c#L464)

```c
int shell_reap_nb(int *pid_out, int *code_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid_out` | `int *` |  |  |
| `code_out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`port_reap`](#port_reap)

---

<a id="shell_reap_one"></a>

### `shell_reap_one`

`function` | [arch/common/task.c:472](../../arch/common/task.c#L472)

```c
int shell_reap_one(int pid, int *code_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `code_out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`port_reap`](#port_reap)

---

<a id="do_kill"></a>

### `do_kill`

`function` | [arch/common/task.c:487](../../arch/common/task.c#L487)

```c
int do_kill(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

---

<a id="do_setpgid"></a>

### `do_setpgid`

`function` | [arch/common/task.c:491](../../arch/common/task.c#L491)

```c
int do_setpgid(int pid, int pgid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `pgid` | `int` |  |  |

**Returns:** `int`

*Calls:* [`port_alive`](#port_alive)

---

<a id="signal_send_pgrp"></a>

### `signal_send_pgrp`

`function` | [arch/common/task.c:499](../../arch/common/task.c#L499)

```c
int signal_send_pgrp(int pgid, int sig)
```

Docstring: Only signals that end a program exist here; stopping one does not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pgid` | `int` |  |  |
| `sig` | `int` |  |  |

**Returns:** `int`

*Calls:* [`port_alive`](#port_alive)

---

<a id="port_task_has_terminal"></a>

### `port_task_has_terminal`

`function` | [arch/common/task.c:509](../../arch/common/task.c#L509)

```c
int port_task_has_terminal(void)
```

Docstring: 1 when the current program may read the terminal.

**Returns:** `int`

> **Inherited:** Documentation from [`port_task_has_terminal`](#port_task_has_terminal) (arch/common/user.h:124).

*Calls:* [`task_group`](arch.common.task.h.md#task_group)

---

<a id="port_task_wait"></a>

### `port_task_wait`

`function` | [arch/common/task.c:517](../../arch/common/task.c#L517)

```c
int port_task_wait(int pid, const char *redirect)
```

Docstring: Wait for a child, its output going to a file when redirect names one.

Ctrl+C and the window's close button end the child, not the caller. A caller that is itself ended stays until the child and the file are done.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `redirect` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`port_reap`](#port_reap), [`yield`](#yield), [`KILL_CODE`](arch.common.task.h.md#kill_code), [`vga_fb_wait_tick`](headers.vga_fb.h.md#vga_fb_wait_tick), [`wm_clear_close`](headers.vga_fb.h.md#wm_clear_close), [`wm_close_pending`](headers.vga_fb.h.md#wm_close_pending)

*Called by:* [`spawn_execute`](#spawn_execute)

---

<a id="spawn_execute"></a>

### `spawn_execute`

`function` | [arch/common/task.c:544](../../arch/common/task.c#L544)

```c
int spawn_execute(const char *resolved, const char *redirect, unsigned char *data, unsigned data_size, int argc, char **kargv, const char **uargv_fallback)
```

Docstring: Run a loaded image as a child of the caller and wait for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resolved` | `char *` |  |  |
| `redirect` | `char *` |  |  |
| `data` | `unsigned char *` |  |  |
| `data_size` | `unsigned` |  |  |
| `argc` | `int` |  |  |
| `kargv` | `char **` |  |  |
| `uargv_fallback` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`port_task_wait`](#port_task_wait), [`proc_spawn_elf`](#proc_spawn_elf)

---

<a id="io_event_seq"></a>

### `io_event_seq`

`function` | [arch/common/task.c:554](../../arch/common/task.c#L554)

```c
unsigned io_event_seq(void)
```

Docstring: The naps of sched.h.

This port has one processor and its yield already sleeps to the next interrupt when nothing is ready, so a nap is a yield and posting has nobody to wake.

**Returns:** `unsigned`

---

<a id="io_event_post"></a>

### `io_event_post`

`function` | [arch/common/task.c:558](../../arch/common/task.c#L558)

```c
void io_event_post(void)
```

---

<a id="io_event_nap"></a>

### `io_event_nap`

`function` | [arch/common/task.c:560](../../arch/common/task.c#L560)

```c
void io_event_nap(unsigned seq)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `seq` | `unsigned` |  |  |

*Calls:* [`yield`](#yield)

---

<a id="tick_nap"></a>

### `tick_nap`

`function` | [arch/common/task.c:565](../../arch/common/task.c#L565)

```c
void tick_nap(void)
```

Sleep to the next timer tick, whatever is posted meanwhile.

> **Inherited:** Documentation from [`tick_nap`](#tick_nap) (headers/sched.h:187).

*Calls:* [`yield`](#yield)

---

<a id="arch_proc_maps"></a>

### `arch_proc_maps`

`function` | [arch/common/task.c:570](../../arch/common/task.c#L570)

```c
unsigned arch_proc_maps(char *buf, unsigned cap)
```

Docstring: Regions are not listed here; the file reads empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `char *` |  |  |
| `cap` | `unsigned` |  |  |

**Returns:** `unsigned`

---

## Macros

<a id="kstack_align"></a>

### `KSTACK_ALIGN`

`macro` | [arch/common/task.c:21](../../arch/common/task.c#L21)

```c
#define KSTACK_ALIGN
```

---

<a id="kstack_mark"></a>

### `KSTACK_MARK`

`macro` | [arch/common/task.c:24](../../arch/common/task.c#L24)

```c
#define KSTACK_MARK
```

Docstring: Written at the far end of a kernel stack; found changed, the stack overflowed.

---

<a id="exit_killed"></a>

### `EXIT_KILLED`

`macro` | [arch/common/task.c:25](../../arch/common/task.c#L25)

```c
#define EXIT_KILLED
```

---

<a id="e_perm"></a>

### `E_PERM`

`macro` | [arch/common/task.c:26](../../arch/common/task.c#L26)

```c
#define E_PERM
```

---

<a id="e_srch"></a>

### `E_SRCH`

`macro` | [arch/common/task.c:27](../../arch/common/task.c#L27)

```c
#define E_SRCH
```

---

<a id="e_again"></a>

### `E_AGAIN`

`macro` | [arch/common/task.c:28](../../arch/common/task.c#L28)

```c
#define E_AGAIN
```

---

<a id="e_nomem"></a>

### `E_NOMEM`

`macro` | [arch/common/task.c:29](../../arch/common/task.c#L29)

```c
#define E_NOMEM
```

---

<a id="key_ctrl_c"></a>

### `KEY_CTRL_C`

`macro` | [arch/common/task.c:30](../../arch/common/task.c#L30)

```c
#define KEY_CTRL_C
```

---

<a id="shell_name"></a>

### `SHELL_NAME`

`macro` | [arch/common/task.c:31](../../arch/common/task.c#L31)

```c
#define SHELL_NAME
```

---

<a id="tasks"></a>

### `tasks`

`macro` | [arch/common/task.c:34](../../arch/common/task.c#L34)

```c
#define tasks
```

---

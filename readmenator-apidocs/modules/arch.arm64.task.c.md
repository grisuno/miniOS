# `arch/arm64/task.c`

> Source: [arch/arm64/task.c:1](../../arch/arm64/task.c#L1) | language `c` | coverage 47.9% | [API index](../index.md)

Docstring: Several EL0 programs in turns, on one processor.

## Contents

- **Functions:** [`vga_mode_set`](#vga_mode_set), [`vga_mode_is_active`](#vga_mode_is_active), [`arm64_alive`](#arm64_alive), [`arm64_graphics_mine`](#arm64_graphics_mine), [`arm64_graphics_claim`](#arm64_graphics_claim), [`arm64_graphics_release`](#arm64_graphics_release), [`arm64_tasks_init`](#arm64_tasks_init), [`proc_get`](#proc_get), [`arm64_task_alone`](#arm64_task_alone), [`yield`](#yield), [`schedule`](#schedule), [`arm64_desktop_turn`](#arm64_desktop_turn), [`arch_wait`](#arch_wait), [`arm64_group_others`](#arm64_group_others), [`arm64_end_group`](#arm64_end_group), [`arm64_user_exit`](#arm64_user_exit), [`arm64_task_exit`](#arm64_task_exit), [`arm64_futex_wake`](#arm64_futex_wake), [`arm64_check_interrupt`](#arm64_check_interrupt), [`arm64_terminal_signal`](#arm64_terminal_signal), [`arm64_program_end`](#arm64_program_end), [`arm64_cwd_changed`](#arm64_cwd_changed), [`arm64_task_first`](#arm64_task_first), [`arm64_slot_new`](#arm64_slot_new), [`arm64_slot_cancel`](#arm64_slot_cancel), [`arm64_slot_start`](#arm64_slot_start), [`proc_spawn_elf`](#proc_spawn_elf), [`arm64_reap`](#arm64_reap), [`shell_nchildren`](#shell_nchildren), [`shell_reap_nb`](#shell_reap_nb), [`shell_reap_one`](#shell_reap_one), [`do_kill`](#do_kill), [`do_setpgid`](#do_setpgid), [`signal_send_pgrp`](#signal_send_pgrp), [`arm64_task_has_terminal`](#arm64_task_has_terminal), [`arm64_task_wait`](#arm64_task_wait), [`spawn_execute`](#spawn_execute)
- **Macros:** [`KSTACK_ALIGN`](#kstack_align), [`KSTACK_MARK`](#kstack_mark), [`EXIT_KILLED`](#exit_killed), [`E_PERM`](#e_perm), [`E_SRCH`](#e_srch), [`E_AGAIN`](#e_again), [`E_NOMEM`](#e_nomem), [`KEY_CTRL_C`](#key_ctrl_c), [`SHELL_NAME`](#shell_name), [`tasks`](#tasks)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_arm64_task_c__arm64_graphics_claim(["arm64_graphics_claim"])
    n_arch_arm64_task_c__arm64_alive(["arm64_alive"])
    n_arch_arm64_task_c__arm64_graphics_mine(["arm64_graphics_mine"])
    n_arch_arm64_task_c__arm64_graphics_release(["arm64_graphics_release"])
    n_arch_arm64_task_c__vga_mode_set(["vga_mode_set"])
    n_arch_arm64_task_c__yield(["yield"])
    n_arch_arm64_task_c__arm64_user_exit(["arm64_user_exit"])
    n_arch_arm64_task_c__schedule(["schedule"])
    n_arch_arm64_task_c__arch_wait(["arch_wait"])
    n_arch_arm64_task_c__arm64_desktop_turn(["arm64_desktop_turn"])
    n_arch_arm64_task_c__arm64_group_others(["arm64_group_others"])
    n_arch_arm64_task_c__arm64_end_group(["arm64_end_group"])
    n_arch_arm64_task_c__arm64_task_exit(["arm64_task_exit"])
    n_arch_arm64_task_c__arm64_check_interrupt(["arm64_check_interrupt"])
    n_arch_arm64_task_c__arm64_terminal_signal(["arm64_terminal_signal"])
    n_arch_arm64_task_c__arm64_cwd_changed(["arm64_cwd_changed"])
    n_arch_arm64_task_c__arm64_task_first(["arm64_task_first"])
    n_arch_arm64_task_c__proc_spawn_elf(["proc_spawn_elf"])
    n_arch_arm64_task_c__arm64_slot_cancel(["arm64_slot_cancel"])
    n_arch_arm64_task_c__arm64_slot_new(["arm64_slot_new"])
    n_arch_arm64_task_c__arm64_slot_start(["arm64_slot_start"])
    n_arch_arm64_task_c__shell_reap_nb(["shell_reap_nb"])
    n_arch_arm64_task_c__arm64_reap(["arm64_reap"])
    n_arch_arm64_task_c__shell_reap_one(["shell_reap_one"])
    n_arch_arm64_task_c__do_setpgid(["do_setpgid"])
    n_arch_arm64_task_c__arm64_graphics_claim --> n_arch_arm64_task_c__arm64_alive
    n_arch_arm64_task_c__arm64_graphics_claim --> n_arch_arm64_task_c__arm64_graphics_mine
    n_arch_arm64_task_c__arm64_graphics_release --> n_arch_arm64_task_c__arm64_alive
    n_arch_arm64_task_c__arm64_graphics_release --> n_arch_arm64_task_c__arm64_graphics_mine
    n_arch_arm64_task_c__arm64_graphics_release --> n_arch_arm64_task_c__vga_mode_set
    n_arch_arm64_task_c__yield --> n_arch_arm64_task_c__arm64_user_exit
    n_arch_arm64_task_c__schedule --> n_arch_arm64_task_c__yield
    n_arch_arm64_task_c__arch_wait --> n_arch_arm64_task_c__arm64_desktop_turn
    n_arch_arm64_task_c__arch_wait --> n_arch_arm64_task_c__yield
    n_arch_arm64_task_c__arm64_group_others --> n_arch_arm64_task_c__arm64_alive
    n_arch_arm64_task_c__arm64_end_group --> n_arch_arm64_task_c__arm64_alive
    n_arch_arm64_task_c__arm64_user_exit --> n_arch_arm64_task_c__arm64_end_group
    n_arch_arm64_task_c__arm64_task_exit --> n_arch_arm64_task_c__arm64_end_group
    n_arch_arm64_task_c__arm64_check_interrupt --> n_arch_arm64_task_c__arm64_desktop_turn
    n_arch_arm64_task_c__arm64_check_interrupt --> n_arch_arm64_task_c__arm64_user_exit
    n_arch_arm64_task_c__arm64_terminal_signal --> n_arch_arm64_task_c__arm64_user_exit
    n_arch_arm64_task_c__arm64_cwd_changed --> n_arch_arm64_task_c__arm64_alive
    n_arch_arm64_task_c__arm64_task_first --> n_arch_arm64_task_c__yield
    n_arch_arm64_task_c__proc_spawn_elf --> n_arch_arm64_task_c__arm64_slot_cancel
    n_arch_arm64_task_c__proc_spawn_elf --> n_arch_arm64_task_c__arm64_slot_new
    n_arch_arm64_task_c__proc_spawn_elf --> n_arch_arm64_task_c__arm64_slot_start
    n_arch_arm64_task_c__shell_reap_nb --> n_arch_arm64_task_c__arm64_reap
    n_arch_arm64_task_c__shell_reap_one --> n_arch_arm64_task_c__arm64_reap
    n_arch_arm64_task_c__do_setpgid --> n_arch_arm64_task_c__arm64_alive
```

## Functions

<a id="vga_mode_set"></a>

### `vga_mode_set`

`function` | [arch/arm64/task.c:37](../../arch/arm64/task.c#L37)

```c
void vga_mode_set(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

*Called by:* [`arm64_graphics_release`](#arm64_graphics_release)

---

<a id="vga_mode_is_active"></a>

### `vga_mode_is_active`

`function` | [arch/arm64/task.c:38](../../arch/arm64/task.c#L38)

```c
int vga_mode_is_active(void)
```

**Returns:** `int`

---

<a id="arm64_alive"></a>

### `arm64_alive`

`function` | [arch/arm64/task.c:40](../../arch/arm64/task.c#L40)

```c
int arm64_alive(int pid)
```

Docstring: 1 while the slot holds a task that has not ended.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_alive`](#arm64_alive) (arch/arm64/task.h:61).

*Called by:* [`arm64_cwd_changed`](#arm64_cwd_changed), [`arm64_end_group`](#arm64_end_group), [`arm64_graphics_claim`](#arm64_graphics_claim), [`arm64_graphics_release`](#arm64_graphics_release), [`arm64_group_others`](#arm64_group_others), [`do_setpgid`](#do_setpgid), [`signal_send_pgrp`](#signal_send_pgrp)

---

<a id="arm64_graphics_mine"></a>

### `arm64_graphics_mine`

`function` | [arch/arm64/task.c:45](../../arch/arm64/task.c#L45)

```c
int arm64_graphics_mine(void)
```

Docstring: The window belongs to a program, whichever thread asks.

**Returns:** `int`

*Calls:* [`task_group`](arch.arm64.task.h.md#task_group)

*Called by:* [`arm64_graphics_claim`](#arm64_graphics_claim), [`arm64_graphics_release`](#arm64_graphics_release)

---

<a id="arm64_graphics_claim"></a>

### `arm64_graphics_claim`

`function` | [arch/arm64/task.c:49](../../arch/arm64/task.c#L49)

```c
int arm64_graphics_claim(void)
```

**Returns:** `int`

*Calls:* [`arm64_alive`](#arm64_alive), [`arm64_graphics_mine`](#arm64_graphics_mine), [`task_group`](arch.arm64.task.h.md#task_group)

---

<a id="arm64_graphics_release"></a>

### `arm64_graphics_release`

`function` | [arch/arm64/task.c:61](../../arch/arm64/task.c#L61)

```c
void arm64_graphics_release(void)
```

*Calls:* [`arm64_alive`](#arm64_alive), [`arm64_graphics_mine`](#arm64_graphics_mine), [`vga_mode_set`](#vga_mode_set), [`task_group`](arch.arm64.task.h.md#task_group), [`kbd_flush_all`](headers.drivers.kbd.h.md#kbd_flush_all), [`kbd_raw_mode_set`](headers.drivers.kbd.h.md#kbd_raw_mode_set), [`vga_fb_set_gfx_mode`](headers.vga_fb.h.md#vga_fb_set_gfx_mode)

---

<a id="arm64_tasks_init"></a>

### `arm64_tasks_init`

`function` | [arch/arm64/task.c:76](../../arch/arm64/task.c#L76)

```c
void arm64_tasks_init(void)
```

Docstring: Turns (task.c).

The kernel is never interrupted to run another program: that happens where it waits, in yield, and on the tick while a program computes. arm64_task_alone is 1 when nobody else can run.

> **Inherited:** Documentation from [`arm64_tasks_init`](#arm64_tasks_init) (arch/arm64/user.h:107).

---

<a id="proc_get"></a>

### `proc_get`

`function` | [arch/arm64/task.c:88](../../arch/arm64/task.c#L88)

```c
proc_t *proc_get(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

**Returns:** `proc_t *`

---

<a id="arm64_task_alone"></a>

### `arm64_task_alone`

`function` | [arch/arm64/task.c:114](../../arch/arm64/task.c#L114)

```c
int arm64_task_alone(void)
```

**Returns:** `int`

---

<a id="yield"></a>

### `yield`

`function` | [arch/arm64/task.c:120](../../arch/arm64/task.c#L120)

```c
void yield(void)
```

Docstring: Give the others a turn.

A program that was ended meanwhile does not come back from here.

*Calls:* [`arm64_user_exit`](#arm64_user_exit), [`KILL_CODE`](arch.arm64.task.h.md#kill_code), [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

*Called by:* [`arch_wait`](#arch_wait), [`arm64_task_first`](#arm64_task_first), [`arm64_task_wait`](#arm64_task_wait), [`schedule`](#schedule)

---

<a id="schedule"></a>

### `schedule`

`function` | [arch/arm64/task.c:150](../../arch/arm64/task.c#L150)

```c
void schedule(void)
```

*Calls:* [`yield`](#yield)

---

<a id="arm64_desktop_turn"></a>

### `arm64_desktop_turn`

`function` | [arch/arm64/task.c:154](../../arch/arm64/task.c#L154)

```c
void arm64_desktop_turn(void)
```

Docstring: Run the desktop (clock, pointer, dock) when it is due.

The shell does while it waits for a key; while a program runs in its place nobody else would. Called where no kernel lock is held.

> **Inherited:** Documentation from [`arm64_desktop_turn`](#arm64_desktop_turn) (arch/arm64/user.h:71).

*Calls:* [`vga_fb_poll_tick`](headers.vga_fb.h.md#vga_fb_poll_tick)

*Called by:* [`arch_wait`](#arch_wait), [`arm64_check_interrupt`](#arm64_check_interrupt)

---

<a id="arch_wait"></a>

### `arch_wait`

`function` | [arch/arm64/task.c:165](../../arch/arm64/task.c#L165)

```c
void arch_wait(void)
```

Docstring: Turn waiting kernel loops into turns for others.

The shell polls the keyboard and draws the desktop between turns, so it keeps the processor for a round of polls first.

*Calls:* [`arm64_desktop_turn`](#arm64_desktop_turn), [`yield`](#yield), [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

---

<a id="arm64_group_others"></a>

### `arm64_group_others`

`function` | [arch/arm64/task.c:175](../../arch/arm64/task.c#L175)

```c
int arm64_group_others(void)
```

Docstring: Highest number of threads of the group besides the caller.

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_group_others`](#arm64_group_others) (arch/arm64/task.h:76).

*Calls:* [`arm64_alive`](#arm64_alive), [`task_group`](arch.arm64.task.h.md#task_group)

---

<a id="arm64_end_group"></a>

### `arm64_end_group`

`function` | [arch/arm64/task.c:182](../../arch/arm64/task.c#L182)

```c
void arm64_end_group(int group, int code, int exited)
```

Docstring: End every thread of a program, but not the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `group` | `int` |  |  |
| `code` | `int` |  |  |
| `exited` | `int` |  |  |

> **Inherited:** Documentation from [`arm64_end_group`](#arm64_end_group) (arch/arm64/task.h:72).

*Calls:* [`arm64_alive`](#arm64_alive)

*Called by:* [`arm64_task_exit`](#arm64_task_exit), [`arm64_user_exit`](#arm64_user_exit)

---

<a id="arm64_user_exit"></a>

### `arm64_user_exit`

`function` | [arch/arm64/task.c:192](../../arch/arm64/task.c#L192)

```c
void arm64_user_exit(int code)
```

Docstring: End the running program, all its threads; does not return.

Callable from its system calls and from an interrupt that arrived while it was running.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

> **Inherited:** Documentation from [`arm64_user_exit`](#arm64_user_exit) (arch/arm64/user.h:63).

*Calls:* [`arm64_end_group`](#arm64_end_group), [`task_group`](arch.arm64.task.h.md#task_group)

*Called by:* [`arm64_check_interrupt`](#arm64_check_interrupt), [`arm64_terminal_signal`](#arm64_terminal_signal), [`yield`](#yield)

---

<a id="arm64_task_exit"></a>

### `arm64_task_exit`

`function` | [arch/arm64/task.c:198](../../arch/arm64/task.c#L198)

```c
void arm64_task_exit(int code, int whole_program)
```

Docstring: The same for exit (every thread or only the caller): its parent sees an exit code, not a signal.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |
| `whole_program` | `int` |  |  |

> **Inherited:** Documentation from [`arm64_task_exit`](#arm64_task_exit) (arch/arm64/user.h:67).

*Calls:* [`arm64_end_group`](#arm64_end_group), [`task_group`](arch.arm64.task.h.md#task_group)

---

<a id="arm64_futex_wake"></a>

### `arm64_futex_wake`

`function` | [arch/arm64/task.c:205](../../arch/arm64/task.c#L205)

```c
int arm64_futex_wake(unsigned long addr, int most)
```

Docstring: Wake futex waiters of the current space; how many woke.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `addr` | `unsigned long` |  |  |
| `most` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_futex_wake`](#arm64_futex_wake) (arch/arm64/task.h:74).

---

<a id="arm64_check_interrupt"></a>

### `arm64_check_interrupt`

`function` | [arch/arm64/task.c:239](../../arch/arm64/task.c#L239)

```c
void arm64_check_interrupt(void)
```

Docstring: End the foreground program and what it forked when Ctrl+C is waiting on its terminal.

> **Inherited:** Documentation from [`arm64_check_interrupt`](#arm64_check_interrupt) (arch/arm64/user.h:74).

*Calls:* [`arm64_desktop_turn`](#arm64_desktop_turn), [`arm64_user_exit`](#arm64_user_exit)

---

<a id="arm64_terminal_signal"></a>

### `arm64_terminal_signal`

`function` | [arch/arm64/task.c:246](../../arch/arm64/task.c#L246)

```c
void arm64_terminal_signal(int group, int sig)
```

Docstring: The same from the terminal, while a program reads it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `group` | `int` |  |  |
| `sig` | `int` |  |  |

> **Inherited:** Documentation from [`arm64_terminal_signal`](#arm64_terminal_signal) (arch/arm64/user.h:76).

*Calls:* [`arm64_user_exit`](#arm64_user_exit)

---

<a id="arm64_program_end"></a>

### `arm64_program_end`

`function` | [arch/arm64/task.c:287](../../arch/arm64/task.c#L287)

```c
int arm64_program_end(int code)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

**Returns:** `int`

---

<a id="arm64_cwd_changed"></a>

### `arm64_cwd_changed`

`function` | [arch/arm64/task.c:298](../../arch/arm64/task.c#L298)

```c
void arm64_cwd_changed(void)
```

Docstring: Every thread has the working directory of the caller.

> **Inherited:** Documentation from [`arm64_cwd_changed`](#arm64_cwd_changed) (arch/arm64/user.h:139).

*Calls:* [`arm64_alive`](#arm64_alive), [`task_group`](arch.arm64.task.h.md#task_group)

---

<a id="arm64_task_first"></a>

### `arm64_task_first`

`function` | [arch/arm64/task.c:307](../../arch/arm64/task.c#L307)

```c
void arm64_task_first(void)
```

Docstring: First thing a new task's kernel stack runs.

Never returns: the slot waits as a zombie until its parent collects the exit code, or until the next look for a free slot when it has none.

*Calls:* [`yield`](#yield), [`KILL_CODE`](arch.arm64.task.h.md#kill_code)

---

<a id="arm64_slot_new"></a>

### `arm64_slot_new`

`function` | [arch/arm64/task.c:349](../../arch/arm64/task.c#L349)

```c
int arm64_slot_new(const char *name)
```

Docstring: Reserve a slot with a kernel stack that starts in arm64_task_first; space and descriptors are the caller's to add, then arm64_slot_start.

Negative errno when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_slot_new`](#arm64_slot_new) (arch/arm64/task.h:65).

*Called by:* [`proc_spawn_elf`](#proc_spawn_elf)

---

<a id="arm64_slot_cancel"></a>

### `arm64_slot_cancel`

`function` | [arch/arm64/task.c:382](../../arch/arm64/task.c#L382)

```c
void arm64_slot_cancel(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`proc_spawn_elf`](#proc_spawn_elf)

---

<a id="arm64_slot_start"></a>

### `arm64_slot_start`

`function` | [arch/arm64/task.c:388](../../arch/arm64/task.c#L388)

```c
void arm64_slot_start(int pid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |

*Called by:* [`proc_spawn_elf`](#proc_spawn_elf)

---

<a id="proc_spawn_elf"></a>

### `proc_spawn_elf`

`function` | [arch/arm64/task.c:392](../../arch/arm64/task.c#L392)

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

*Calls:* [`arm64_slot_cancel`](#arm64_slot_cancel), [`arm64_slot_new`](#arm64_slot_new), [`arm64_slot_start`](#arm64_slot_start)

*Called by:* [`spawn_execute`](#spawn_execute)

---

<a id="arm64_reap"></a>

### `arm64_reap`

`function` | [arch/arm64/task.c:418](../../arch/arm64/task.c#L418)

```c
int arm64_reap(int pid, int forked, int *code, int *exited)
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

> **Inherited:** Documentation from [`arm64_reap`](#arm64_reap) (arch/arm64/task.h:70).

*Calls:* [`task_group`](arch.arm64.task.h.md#task_group)

*Called by:* [`arm64_task_wait`](#arm64_task_wait), [`shell_reap_nb`](#shell_reap_nb), [`shell_reap_one`](#shell_reap_one)

---

<a id="shell_nchildren"></a>

### `shell_nchildren`

`function` | [arch/arm64/task.c:432](../../arch/arm64/task.c#L432)

```c
int shell_nchildren(void)
```

**Returns:** `int`

---

<a id="shell_reap_nb"></a>

### `shell_reap_nb`

`function` | [arch/arm64/task.c:441](../../arch/arm64/task.c#L441)

```c
int shell_reap_nb(int *pid_out, int *code_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid_out` | `int *` |  |  |
| `code_out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`arm64_reap`](#arm64_reap)

---

<a id="shell_reap_one"></a>

### `shell_reap_one`

`function` | [arch/arm64/task.c:449](../../arch/arm64/task.c#L449)

```c
int shell_reap_one(int pid, int *code_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `code_out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`arm64_reap`](#arm64_reap)

---

<a id="do_kill"></a>

### `do_kill`

`function` | [arch/arm64/task.c:464](../../arch/arm64/task.c#L464)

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

`function` | [arch/arm64/task.c:468](../../arch/arm64/task.c#L468)

```c
int do_setpgid(int pid, int pgid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `pgid` | `int` |  |  |

**Returns:** `int`

*Calls:* [`arm64_alive`](#arm64_alive)

---

<a id="signal_send_pgrp"></a>

### `signal_send_pgrp`

`function` | [arch/arm64/task.c:476](../../arch/arm64/task.c#L476)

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

*Calls:* [`arm64_alive`](#arm64_alive)

---

<a id="arm64_task_has_terminal"></a>

### `arm64_task_has_terminal`

`function` | [arch/arm64/task.c:486](../../arch/arm64/task.c#L486)

```c
int arm64_task_has_terminal(void)
```

Docstring: 1 when the current program may read the terminal.

**Returns:** `int`

> **Inherited:** Documentation from [`arm64_task_has_terminal`](#arm64_task_has_terminal) (arch/arm64/user.h:112).

*Calls:* [`task_group`](arch.arm64.task.h.md#task_group)

---

<a id="arm64_task_wait"></a>

### `arm64_task_wait`

`function` | [arch/arm64/task.c:494](../../arch/arm64/task.c#L494)

```c
int arm64_task_wait(int pid, const char *redirect)
```

Docstring: Wait for a child, its output going to a file when redirect names one.

Ctrl+C and the window's close button end the child, not the caller. A caller that is itself ended stays until the child and the file are done.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pid` | `int` |  |  |
| `redirect` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`arm64_reap`](#arm64_reap), [`yield`](#yield), [`KILL_CODE`](arch.arm64.task.h.md#kill_code), [`vga_fb_wait_tick`](headers.vga_fb.h.md#vga_fb_wait_tick), [`wm_clear_close`](headers.vga_fb.h.md#wm_clear_close), [`wm_close_pending`](headers.vga_fb.h.md#wm_close_pending)

*Called by:* [`spawn_execute`](#spawn_execute)

---

<a id="spawn_execute"></a>

### `spawn_execute`

`function` | [arch/arm64/task.c:521](../../arch/arm64/task.c#L521)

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

*Calls:* [`arm64_task_wait`](#arm64_task_wait), [`proc_spawn_elf`](#proc_spawn_elf)

---

## Macros

<a id="kstack_align"></a>

### `KSTACK_ALIGN`

`macro` | [arch/arm64/task.c:21](../../arch/arm64/task.c#L21)

```c
#define KSTACK_ALIGN
```

---

<a id="kstack_mark"></a>

### `KSTACK_MARK`

`macro` | [arch/arm64/task.c:24](../../arch/arm64/task.c#L24)

```c
#define KSTACK_MARK
```

Docstring: Written at the far end of a kernel stack; found changed, the stack overflowed.

---

<a id="exit_killed"></a>

### `EXIT_KILLED`

`macro` | [arch/arm64/task.c:25](../../arch/arm64/task.c#L25)

```c
#define EXIT_KILLED
```

---

<a id="e_perm"></a>

### `E_PERM`

`macro` | [arch/arm64/task.c:26](../../arch/arm64/task.c#L26)

```c
#define E_PERM
```

---

<a id="e_srch"></a>

### `E_SRCH`

`macro` | [arch/arm64/task.c:27](../../arch/arm64/task.c#L27)

```c
#define E_SRCH
```

---

<a id="e_again"></a>

### `E_AGAIN`

`macro` | [arch/arm64/task.c:28](../../arch/arm64/task.c#L28)

```c
#define E_AGAIN
```

---

<a id="e_nomem"></a>

### `E_NOMEM`

`macro` | [arch/arm64/task.c:29](../../arch/arm64/task.c#L29)

```c
#define E_NOMEM
```

---

<a id="key_ctrl_c"></a>

### `KEY_CTRL_C`

`macro` | [arch/arm64/task.c:30](../../arch/arm64/task.c#L30)

```c
#define KEY_CTRL_C
```

---

<a id="shell_name"></a>

### `SHELL_NAME`

`macro` | [arch/arm64/task.c:31](../../arch/arm64/task.c#L31)

```c
#define SHELL_NAME
```

---

<a id="tasks"></a>

### `tasks`

`macro` | [arch/arm64/task.c:34](../../arch/arm64/task.c#L34)

```c
#define tasks
```

---

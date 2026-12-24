# `headers/spinlock.h`

> Source: [headers/spinlock.h:1](../../headers/spinlock.h#L1) | language `h` | coverage 68.4% | [API index](../index.md)

spinlock.h -- Lightweight spinlock for MiniOS kernel.

## Contents

- **Structs:** [`spinlock_t`](#spinlock_t)
- **Type Aliases:** [`irqflags_t`](#irqflags_t)
- **Functions:** [`spin_init`](#spin_init), [`spin_save_irq`](#spin_save_irq), [`spin_restore_irq`](#spin_restore_irq), [`spin_lock`](#spin_lock), [`spin_unlock`](#spin_unlock), [`spin_lock_irqsave`](#spin_lock_irqsave), [`spin_unlock_irqrestore`](#spin_unlock_irqrestore), [`spin_unlock_keep_irq`](#spin_unlock_keep_irq), [`spin_trylock`](#spin_trylock), [`spin_save_irq`](#spin_save_irq), [`spin_restore_irq`](#spin_restore_irq), [`spin_lock`](#spin_lock), [`spin_unlock`](#spin_unlock), [`spin_unlock_keep_irq`](#spin_unlock_keep_irq), [`spin_unlock_irqrestore`](#spin_unlock_irqrestore)
- **Macros:** [`SPINLOCK_INIT`](#spinlock_init)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class spinlock_t
    <<struct>> spinlock_t
    class irqflags_t
    <<type_alias>> irqflags_t
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_spinlock_h__spin_unlock_irqrestore_150(["spin_unlock_irqrestore"])
    n_headers_spinlock_h__spin_restore_irq(["spin_restore_irq"])
    n_headers_spinlock_h__spin_lock(["spin_lock"])
    n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax["cpu_ops.arch_cpu_relax"]
    n_headers_spinlock_h__spin_lock_irqsave(["spin_lock_irqsave"])
    n_headers_spinlock_h__spin_lock_107(["spin_lock"])
    n_headers_spinlock_h__spin_unlock_irqrestore_150 --> n_headers_spinlock_h__spin_restore_irq
    n_headers_spinlock_h__spin_lock -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
    n_headers_spinlock_h__spin_lock_irqsave -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
    n_headers_spinlock_h__spin_lock_107 -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
```

## Structs

<a id="spinlock_t"></a>

### `spinlock_t`

`struct` | [headers/spinlock.h:40](../../headers/spinlock.h#L40)

```c
typedef struct
```

---

## Type Aliases

<a id="irqflags_t"></a>

### `irqflags_t`

`type_alias` | [headers/spinlock.h:43](../../headers/spinlock.h#L43)

```c
typedef unsigned long irqflags_t;
```

---

## Functions

<a id="spin_init"></a>

### `spin_init`

`function` `inline` `static` | [headers/spinlock.h:48](../../headers/spinlock.h#L48)

```c
static inline void spin_init(spinlock_t *lock)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |

*Called by:* [`futex_init`](kernel.futex.c.md#futex_init), [`rq_init`](kernel.percpu_rq.c.md#rq_init), [`rcu_init`](kernel.rcu.c.md#rcu_init), [`mutex_init`](kernel.sync.c.md#mutex_init), [`rwlock_init`](kernel.sync.c.md#rwlock_init), [`sem_init`](kernel.sync.c.md#sem_init), [`wq_init`](kernel.sync.c.md#wq_init)

---

<a id="spin_save_irq"></a>

### `spin_save_irq`

`function` `inline` `static` | [headers/spinlock.h:58](../../headers/spinlock.h#L58)

```c
static inline irqflags_t spin_save_irq(void)
```

Host unit-test variants (tests/test_sync.c, `make test-sync`): cli/sti and pushf/popf are privileged and fault in userspace, so the host build spins on the GCC atomics only and treats interrupt state as a dummy value.

Kernel builds never define SYNC_HOST_TEST and always take the real path in the #else branch below.

**Returns:** `irqflags_t`

*Called by:* [`vnet_send`](arch.arm64.net_mmio.c.md#vnet_send), [`console_turn_begin`](kernel.console.c.md#console_turn_begin), [`ldso_bind_into`](kernel.loader.c.md#ldso_bind_into), [`load_exec_elf`](kernel.loader.c.md#load_exec_elf), [`load_exec_elf_into`](kernel.loader.c.md#load_exec_elf_into), [`time`](kernel.loader.c.md#time), [`mm_copy_user_page`](kernel.mm.paging.c.md#mm_copy_user_page), [`do_execve`](kernel.sched.c.md#do_execve), [`do_fork_ex`](kernel.sched.c.md#do_fork_ex), [`isr_dispatch`](kernel.sched.c.md#isr_dispatch), [`proc_spawn_elf`](kernel.sched.c.md#proc_spawn_elf), [`sys_minios_mouse`](kernel.syscalls_desktop.c.md#sys_minios_mouse) and 2 more

---

<a id="spin_restore_irq"></a>

### `spin_restore_irq`

`function` `inline` `static` | [headers/spinlock.h:59](../../headers/spinlock.h#L59)

```c
static inline void spin_restore_irq(irqflags_t flags)
```

Restore RFLAGS (including IF) from a saved value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `irqflags_t` |  |  |

> **Inherited:** Documentation from [`spin_restore_irq`](#spin_restore_irq) (headers/spinlock.h:99).

*Called by:* [`vnet_send`](arch.arm64.net_mmio.c.md#vnet_send), [`spin_unlock_irqrestore`](#spin_unlock_irqrestore), [`console_turn_end`](kernel.console.c.md#console_turn_end), [`ldso_bind_into`](kernel.loader.c.md#ldso_bind_into), [`load_exec_elf`](kernel.loader.c.md#load_exec_elf), [`load_exec_elf_into`](kernel.loader.c.md#load_exec_elf_into), [`time`](kernel.loader.c.md#time), [`mm_copy_user_page`](kernel.mm.paging.c.md#mm_copy_user_page), [`do_execve`](kernel.sched.c.md#do_execve), [`do_fork_ex`](kernel.sched.c.md#do_fork_ex), [`isr_dispatch`](kernel.sched.c.md#isr_dispatch), [`proc_spawn_elf`](kernel.sched.c.md#proc_spawn_elf) and 3 more

---

<a id="spin_lock"></a>

### `spin_lock`

`function` `inline` `static` | [headers/spinlock.h:60](../../headers/spinlock.h#L60)

```c
static inline void spin_lock(spinlock_t *lock)
```

Acquire the lock and disable interrupts.

Interrupts are disabled before the CAS loop to prevent ISR re-entry. The memory clobber ensures the compiler does not reorder across the lock. Use this from ISR context or when a single-level lock is sufficient.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |

> **Inherited:** Documentation from [`spin_lock`](#spin_lock) (headers/spinlock.h:107).

*Calls:* [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

*Called by:* [`PTY_TERMIOS2_LEN`](kernel.pty.c.md#pty_termios2_len), [`pty_at_eof`](kernel.pty.c.md#pty_at_eof), [`pty_poll`](kernel.pty.c.md#pty_poll), [`pty_read`](kernel.pty.c.md#pty_read), [`pty_readable`](kernel.pty.c.md#pty_readable), [`pty_release`](kernel.pty.c.md#pty_release), [`pty_write`](kernel.pty.c.md#pty_write), [`do_exit`](kernel.sched.c.md#do_exit), [`do_getpgid`](kernel.sched.c.md#do_getpgid), [`do_getsid`](kernel.sched.c.md#do_getsid), [`do_kill_code`](kernel.sched.c.md#do_kill_code), [`do_setpgid`](kernel.sched.c.md#do_setpgid) and 18 more

---

<a id="spin_unlock"></a>

### `spin_unlock`

`function` `inline` `static` | [headers/spinlock.h:66](../../headers/spinlock.h#L66)

```c
static inline void spin_unlock(spinlock_t *lock)
```

Release the lock and re-enable interrupts.

The release uses __sync_lock_release which is a store-release with the correct memory ordering.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |

> **Inherited:** Documentation from [`spin_unlock`](#spin_unlock) (headers/spinlock.h:118).

*Called by:* [`rq_steal_once`](kernel.percpu_rq.c.md#rq_steal_once), [`PTY_TERMIOS2_LEN`](kernel.pty.c.md#pty_termios2_len), [`pty_at_eof`](kernel.pty.c.md#pty_at_eof), [`pty_poll`](kernel.pty.c.md#pty_poll), [`pty_read`](kernel.pty.c.md#pty_read), [`pty_readable`](kernel.pty.c.md#pty_readable), [`pty_release`](kernel.pty.c.md#pty_release), [`pty_write`](kernel.pty.c.md#pty_write), [`do_exit`](kernel.sched.c.md#do_exit), [`do_getpgid`](kernel.sched.c.md#do_getpgid), [`do_getsid`](kernel.sched.c.md#do_getsid), [`do_kill_code`](kernel.sched.c.md#do_kill_code) and 19 more

---

<a id="spin_lock_irqsave"></a>

### `spin_lock_irqsave`

`function` `inline` `static` | [headers/spinlock.h:70](../../headers/spinlock.h#L70)

```c
static inline void spin_lock_irqsave(spinlock_t *lock, irqflags_t *flags)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |
| `flags` | `irqflags_t *` |  |  |

*Calls:* [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

*Called by:* [`ahci_read_sectors`](drivers.ahci.c.md#ahci_read_sectors), [`ahci_write_sectors`](drivers.ahci.c.md#ahci_write_sectors), [`BLOCK_CMD_SECTORS`](drivers.block.c.md#block_cmd_sectors), [`block_read`](drivers.block.c.md#block_read), [`block_write_multi`](drivers.block.c.md#block_write_multi), [`nvme_read_sectors`](drivers.nvme.c.md#nvme_read_sectors), [`nvme_write_sectors`](drivers.nvme.c.md#nvme_write_sectors), [`pcm2_close`](drivers.pcm2.c.md#pcm2_close), [`pcm2_irq`](drivers.pcm2.c.md#pcm2_irq), [`pcm2_open`](drivers.pcm2.c.md#pcm2_open), [`pcm2_poll`](drivers.pcm2.c.md#pcm2_poll), [`pcm2_write`](drivers.pcm2.c.md#pcm2_write) and 67 more

---

<a id="spin_unlock_irqrestore"></a>

### `spin_unlock_irqrestore`

`function` `inline` `static` | [headers/spinlock.h:77](../../headers/spinlock.h#L77)

```c
static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)
```

Release the lock and restore the saved interrupt state.

If the caller's interrupts were enabled before spin_lock_irqsave, they are re-enabled here.  If they were disabled, they stay disabled.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |
| `flags` | `irqflags_t` |  |  |

> **Inherited:** Documentation from [`spin_unlock_irqrestore`](#spin_unlock_irqrestore) (headers/spinlock.h:150).

*Called by:* [`ahci_read_sectors`](drivers.ahci.c.md#ahci_read_sectors), [`ahci_write_sectors`](drivers.ahci.c.md#ahci_write_sectors), [`BLOCK_CMD_SECTORS`](drivers.block.c.md#block_cmd_sectors), [`block_read`](drivers.block.c.md#block_read), [`block_write_multi`](drivers.block.c.md#block_write_multi), [`nvme_read_sectors`](drivers.nvme.c.md#nvme_read_sectors), [`nvme_write_sectors`](drivers.nvme.c.md#nvme_write_sectors), [`pcm2_close`](drivers.pcm2.c.md#pcm2_close), [`pcm2_irq`](drivers.pcm2.c.md#pcm2_irq), [`pcm2_open`](drivers.pcm2.c.md#pcm2_open), [`pcm2_poll`](drivers.pcm2.c.md#pcm2_poll), [`pcm2_write`](drivers.pcm2.c.md#pcm2_write) and 67 more

---

<a id="spin_unlock_keep_irq"></a>

### `spin_unlock_keep_irq`

`function` `inline` `static` | [headers/spinlock.h:82](../../headers/spinlock.h#L82)

```c
static inline void spin_unlock_keep_irq(spinlock_t *lock)
```

Release the lock WITHOUT touching interrupts (IF stays as-is).

For context-switch paths: the lock was acquired with interrupts off and they must stay off across the switch, because a timer tick landing between the release and switch_to would park the half-switched state over the incoming thread's ctx.  The incoming context's own rflags decide IF after the switch.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |

> **Inherited:** Documentation from [`spin_unlock_keep_irq`](#spin_unlock_keep_irq) (headers/spinlock.h:130).

*Called by:* [`console_flush`](kernel.console.c.md#console_flush), [`console_turn_end`](kernel.console.c.md#console_turn_end), [`vga_putc`](kernel.console.c.md#vga_putc), [`schedule`](kernel.sched.c.md#schedule)

---

<a id="spin_trylock"></a>

### `spin_trylock`

`function` `inline` `static` | [headers/spinlock.h:86](../../headers/spinlock.h#L86)

```c
static inline int spin_trylock(spinlock_t *lock)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |

**Returns:** `int`

*Called by:* [`console_flush`](kernel.console.c.md#console_flush), [`console_turn_begin`](kernel.console.c.md#console_turn_begin), [`vga_putc`](kernel.console.c.md#vga_putc), [`rq_steal_once`](kernel.percpu_rq.c.md#rq_steal_once)

---

<a id="spin_save_irq"></a>

### `spin_save_irq`

`function` `inline` `static` | [headers/spinlock.h:94](../../headers/spinlock.h#L94)

```c
static inline irqflags_t spin_save_irq(void)
```

Read RFLAGS and disable interrupts.

**Returns:** `irqflags_t`

---

<a id="spin_restore_irq"></a>

### `spin_restore_irq`

`function` `inline` `static` | [headers/spinlock.h:99](../../headers/spinlock.h#L99)

```c
static inline void spin_restore_irq(irqflags_t flags)
```

Restore RFLAGS (including IF) from a saved value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `irqflags_t` |  |  |

---

<a id="spin_lock"></a>

### `spin_lock`

`function` `inline` `static` | [headers/spinlock.h:107](../../headers/spinlock.h#L107)

```c
static inline void spin_lock(spinlock_t *lock)
```

Acquire the lock and disable interrupts.

Interrupts are disabled before the CAS loop to prevent ISR re-entry. The memory clobber ensures the compiler does not reorder across the lock. Use this from ISR context or when a single-level lock is sufficient.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |

*Calls:* [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

---

<a id="spin_unlock"></a>

### `spin_unlock`

`function` `inline` `static` | [headers/spinlock.h:118](../../headers/spinlock.h#L118)

```c
static inline void spin_unlock(spinlock_t *lock)
```

Release the lock and re-enable interrupts.

The release uses __sync_lock_release which is a store-release with the correct memory ordering.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |

---

<a id="spin_unlock_keep_irq"></a>

### `spin_unlock_keep_irq`

`function` `inline` `static` | [headers/spinlock.h:130](../../headers/spinlock.h#L130)

```c
static inline void spin_unlock_keep_irq(spinlock_t *lock)
```

Release the lock WITHOUT touching interrupts (IF stays as-is).

For context-switch paths: the lock was acquired with interrupts off and they must stay off across the switch, because a timer tick landing between the release and switch_to would park the half-switched state over the incoming thread's ctx.  The incoming context's own rflags decide IF after the switch.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |

---

<a id="spin_unlock_irqrestore"></a>

### `spin_unlock_irqrestore`

`function` `inline` `static` | [headers/spinlock.h:150](../../headers/spinlock.h#L150)

```c
static inline void spin_unlock_irqrestore(spinlock_t *lock, irqflags_t flags)
```

Release the lock and restore the saved interrupt state.

If the caller's interrupts were enabled before spin_lock_irqsave, they are re-enabled here.  If they were disabled, they stay disabled.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lock` | `spinlock_t *` |  |  |
| `flags` | `irqflags_t` |  |  |

*Calls:* [`spin_restore_irq`](#spin_restore_irq)

---

## Macros

<a id="spinlock_init"></a>

### `SPINLOCK_INIT`

`macro` | [headers/spinlock.h:46](../../headers/spinlock.h#L46)

```c
#define SPINLOCK_INIT
```

---

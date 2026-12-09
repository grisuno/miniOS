# `kernel/spawn.c`

> Source: [kernel/spawn.c:1](../../kernel/spawn.c#L1) | language `c` | coverage 88.9% | [API index](../index.md)

## Contents

- **Functions:** [`spawn_backup`](#spawn_backup), [`spawn_restore`](#spawn_restore), [`spawn_free_argv`](#spawn_free_argv), [`spawn_copy_argv`](#spawn_copy_argv), [`spawn_validate_argv`](#spawn_validate_argv), [`spawn_load_image`](#spawn_load_image), [`spawn_image_owner`](#spawn_image_owner), [`spawn_execute`](#spawn_execute)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_spawn_c__spawn_backup(["spawn_backup"])
    n_headers_arch_x86_msr_h__rdmsr["msr.rdmsr"]
    n_headers_arena_h__kmalloc["arena.kmalloc"]
    n_kernel_spawn_c__spawn_restore(["spawn_restore"])
    n_headers_arch_x86_msr_h__wrmsr["msr.wrmsr"]
    n_headers_arena_h__kfree["arena.kfree"]
    n_headers_sched_h__kfd_view_root["sched.kfd_view_root"]
    n_headers_sched_h__mm_view_claim_current["sched.mm_view_claim_current"]
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_kernel_spawn_c__spawn_free_argv(["spawn_free_argv"])
    n_kernel_spawn_c__spawn_copy_argv(["spawn_copy_argv"])
    n_headers_arena_h__arena_alloc["arena.arena_alloc"]
    n_headers_arena_h__arena_bytes_for["arena.arena_bytes_for"]
    n_headers_arena_h__arena_init["arena.arena_init"]
    n_kernel_spawn_c__spawn_validate_argv(["spawn_validate_argv"])
    n_headers_kernel_h__user_str_ok["kernel.user_str_ok"]
    n_kernel_spawn_c__spawn_load_image(["spawn_load_image"])
    n_headers_minifs_h__minifs_access_ino["minifs.minifs_access_ino"]
    n_headers_minifs_h__minifs_is_mounted["minifs.minifs_is_mounted"]
    n_headers_minifs_h__minifs_read["minifs.minifs_read"]
    n_headers_minifs_h__minifs_resolve_path["minifs.minifs_resolve_path"]
    n_headers_minifs_h__minifs_stat["minifs.minifs_stat"]
    n_kernel_spawn_c__spawn_image_owner(["spawn_image_owner"])
    n_kernel_spawn_c__spawn_backup -.-> n_headers_arch_x86_msr_h__rdmsr
    n_kernel_spawn_c__spawn_backup -.-> n_headers_arena_h__kmalloc
    n_kernel_spawn_c__spawn_restore -.-> n_headers_arch_x86_msr_h__wrmsr
    n_kernel_spawn_c__spawn_restore -.-> n_headers_arena_h__kfree
    n_kernel_spawn_c__spawn_restore -.-> n_headers_sched_h__kfd_view_root
    n_kernel_spawn_c__spawn_restore -.-> n_headers_sched_h__mm_view_claim_current
    n_kernel_spawn_c__spawn_restore -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_spawn_c__spawn_restore -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_spawn_c__spawn_free_argv -.-> n_headers_arena_h__kfree
    n_kernel_spawn_c__spawn_copy_argv -.-> n_headers_arena_h__arena_alloc
    n_kernel_spawn_c__spawn_copy_argv -.-> n_headers_arena_h__arena_bytes_for
    n_kernel_spawn_c__spawn_copy_argv -.-> n_headers_arena_h__arena_init
    n_kernel_spawn_c__spawn_copy_argv -.-> n_headers_arena_h__kfree
    n_kernel_spawn_c__spawn_copy_argv -.-> n_headers_arena_h__kmalloc
    n_kernel_spawn_c__spawn_validate_argv -.-> n_headers_kernel_h__user_str_ok
    n_kernel_spawn_c__spawn_load_image -.-> n_headers_arena_h__kmalloc
    n_kernel_spawn_c__spawn_load_image -.-> n_headers_minifs_h__minifs_access_ino
    n_kernel_spawn_c__spawn_load_image -.-> n_headers_minifs_h__minifs_is_mounted
    n_kernel_spawn_c__spawn_load_image -.-> n_headers_minifs_h__minifs_read
    n_kernel_spawn_c__spawn_load_image -.-> n_headers_minifs_h__minifs_resolve_path
    n_kernel_spawn_c__spawn_load_image -.-> n_headers_minifs_h__minifs_stat
    n_kernel_spawn_c__spawn_image_owner -.-> n_headers_minifs_h__minifs_is_mounted
    n_kernel_spawn_c__spawn_image_owner -.-> n_headers_minifs_h__minifs_resolve_path
    n_kernel_spawn_c__spawn_image_owner -.-> n_headers_minifs_h__minifs_stat
```

## Functions

<a id="spawn_backup"></a>

### `spawn_backup`

`function` | [kernel/spawn.c:12](../../kernel/spawn.c#L12)

```c
int spawn_backup(spawn_ctx_t *ctx)
```

Docstring: Save the caller shared-window view into ctx.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `spawn_ctx_t *` |  |  |

**Returns:** `int`

*Calls:* [`rdmsr`](headers.arch.x86.msr.h.md#rdmsr), [`kmalloc`](headers.arena.h.md#kmalloc)

---

<a id="spawn_restore"></a>

### `spawn_restore`

`function` | [kernel/spawn.c:39](../../kernel/spawn.c#L39)

```c
void spawn_restore(spawn_ctx_t *ctx)
```

Docstring: Restore a view previously saved by spawn_backup.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `spawn_ctx_t *` |  |  |

*Calls:* [`wrmsr`](headers.arch.x86.msr.h.md#wrmsr), [`kfree`](headers.arena.h.md#kfree), [`kfd_view_root`](headers.sched.h.md#kfd_view_root), [`mm_view_claim_current`](headers.sched.h.md#mm_view_claim_current), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="spawn_free_argv"></a>

### `spawn_free_argv`

`function` | [kernel/spawn.c:88](../../kernel/spawn.c#L88)

```c
void spawn_free_argv(char **kargv, int argc)
```

Docstring: Release a copy produced by spawn_copy_argv.

The copy is one arena block holding the pointer vector plus every word, so one kfree releases the whole scope; argc only sizes the legacy contract.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kargv` | `char **` |  |  |
| `argc` | `int` |  |  |

*Calls:* [`kfree`](headers.arena.h.md#kfree)

---

<a id="spawn_copy_argv"></a>

### `spawn_copy_argv`

`function` | [kernel/spawn.c:100](../../kernel/spawn.c#L100)

```c
char **spawn_copy_argv(int argc, const char **uargv)
```

Docstring: Copy user argv into kernel memory, zero terminated.

One kmalloc serves the pointer vector plus every word through a bump arena, so a Ctrl+R / Ctrl+L spawn costs a single heap block and frees it with a single kfree instead of argc+1 round trips that fragment the heap and leak one word per missed free. Fail-closed with 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `uargv` | `char **` |  |  |

**Returns:** `char **`

*Calls:* [`arena_alloc`](headers.arena.h.md#arena_alloc), [`arena_bytes_for`](headers.arena.h.md#arena_bytes_for), [`arena_init`](headers.arena.h.md#arena_init), [`kfree`](headers.arena.h.md#kfree), [`kmalloc`](headers.arena.h.md#kmalloc)

---

<a id="spawn_validate_argv"></a>

### `spawn_validate_argv`

`function` | [kernel/spawn.c:144](../../kernel/spawn.c#L144)

```c
int spawn_validate_argv(int argc, const char **uargv)
```

Docstring: Validate user argv words against the user window.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `uargv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`user_str_ok`](headers.kernel.h.md#user_str_ok)

---

<a id="spawn_load_image"></a>

### `spawn_load_image`

`function` | [kernel/spawn.c:162](../../kernel/spawn.c#L162)

```c
unsigned char *spawn_load_image(const char *resolved, unsigned *size_out)
```

Docstring: Snapshot a resolved path into a kernel buffer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resolved` | `char *` |  |  |
| `size_out` | `unsigned *` |  |  |

**Returns:** `unsigned char *`

*Calls:* [`kmalloc`](headers.arena.h.md#kmalloc), [`minifs_access_ino`](headers.minifs.h.md#minifs_access_ino), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_read`](headers.minifs.h.md#minifs_read), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path), [`minifs_stat`](headers.minifs.h.md#minifs_stat)

---

<a id="spawn_image_owner"></a>

### `spawn_image_owner`

`function` | [kernel/spawn.c:201](../../kernel/spawn.c#L201)

```c
int spawn_image_owner(const char *resolved, uint32_t *uid, uint32_t *gid, uint32_t *mode)
```

Docstring: Owner and mode of an executable image.

MiniFS reports the recorded uid/gid/mode (the setid bits live there); a ramdisk-packed image has no owner record and answers root 0755. Returns 1 when the stat answered and 0 when the path carries no owner information.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resolved` | `char *` |  |  |
| `uid` | `uint32_t *` |  |  |
| `gid` | `uint32_t *` |  |  |
| `mode` | `uint32_t *` |  |  |

**Returns:** `int`

*Calls:* [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path), [`minifs_stat`](headers.minifs.h.md#minifs_stat)

---

<a id="spawn_execute"></a>

### `spawn_execute`

`function` | [kernel/spawn.c:303](../../kernel/spawn.c#L303)

```c
int spawn_execute(const char *resolved, const char *redirect, unsigned char *data, unsigned data_size, int argc, char **kargv, const char **uargv_fallback)
```

Docstring: Run a loaded image by ELF type, return child status.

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

---

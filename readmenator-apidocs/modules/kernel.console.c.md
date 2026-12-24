# `kernel/console.c`

> Source: [kernel/console.c:1](../../kernel/console.c#L1) | language `c` | coverage 34.5% | [API index](../index.md)

console.c -- Execution-context output: text console, capture, libc names.

## Contents

- **Functions:** [`vga_get_x`](#vga_get_x), [`vga_get_y`](#vga_get_y), [`vga_set_xy`](#vga_set_xy), [`vga_get_color`](#vga_get_color), [`vga_clear`](#vga_clear), [`vga_set_cursor`](#vga_set_cursor), [`vga_scroll`](#vga_scroll), [`vga_newline`](#vga_newline), [`vga_cursor_enable`](#vga_cursor_enable), [`redirect_active`](#redirect_active), [`redirect_suspend`](#redirect_suspend), [`redirect_resume`](#redirect_resume), [`redirect_begin`](#redirect_begin), [`redirect_commit`](#redirect_commit), [`redirect_pending`](#redirect_pending), [`redirect_take_into`](#redirect_take_into), [`redirect_discard`](#redirect_discard), [`console_turn_begin`](#console_turn_begin), [`console_turn_end`](#console_turn_end), [`console_flush`](#console_flush), [`vga_putc`](#vga_putc), [`vga_puts`](#vga_puts), [`register_libc_symbols`](#register_libc_symbols)
- **Macros:** [`XXH_STATIC_LINKING_ONLY`](#xxh_static_linking_only), [`REDIR_INITIAL_CAP`](#redir_initial_cap), [`REDIR_MAX_BYTES`](#redir_max_bytes), [`CONSOLE_TURN_SPINS`](#console_turn_spins), [`VGA_LINE_MAX`](#vga_line_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_console_c__vga_clear(["vga_clear"])
    n_kernel_console_c__vga_set_cursor(["vga_set_cursor"])
    n_kernel_console_c__vga_newline(["vga_newline"])
    n_kernel_console_c__vga_scroll(["vga_scroll"])
    n_kernel_console_c__vga_putc(["vga_putc"])
    n_kernel_console_c__vga_puts(["vga_puts"])
    n_kernel_console_c__console_turn_begin(["console_turn_begin"])
    n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax["cpu_ops.arch_cpu_relax"]
    n_headers_spinlock_h__spin_save_irq["spinlock.spin_save_irq"]
    n_headers_spinlock_h__spin_trylock["spinlock.spin_trylock"]
    n_kernel_console_c__console_turn_end(["console_turn_end"])
    n_headers_spinlock_h__spin_restore_irq["spinlock.spin_restore_irq"]
    n_headers_spinlock_h__spin_unlock_keep_irq["spinlock.spin_unlock_keep_irq"]
    n_kernel_console_c__console_flush(["console_flush"])
    n_headers_vga_fb_h__vga_fb_term_flush["vga_fb.vga_fb_term_flush"]
    n_kernel_vga_fb_c__vga_fb_term_stale["vga_fb.vga_fb_term_stale"]
    n_headers_vga_fb_h__vga_fb_putc_term["vga_fb.vga_fb_putc_term"]
    n_kernel_console_c__vga_clear --> n_kernel_console_c__vga_set_cursor
    n_kernel_console_c__vga_newline --> n_kernel_console_c__vga_scroll
    n_kernel_console_c__vga_putc --> n_kernel_console_c__vga_newline
    n_kernel_console_c__vga_putc --> n_kernel_console_c__vga_set_cursor
    n_kernel_console_c__vga_puts --> n_kernel_console_c__vga_putc
    n_kernel_console_c__console_turn_begin -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
    n_kernel_console_c__console_turn_begin -.-> n_headers_spinlock_h__spin_save_irq
    n_kernel_console_c__console_turn_begin -.-> n_headers_spinlock_h__spin_trylock
    n_kernel_console_c__console_turn_end -.-> n_headers_spinlock_h__spin_restore_irq
    n_kernel_console_c__console_turn_end -.-> n_headers_spinlock_h__spin_unlock_keep_irq
    n_kernel_console_c__console_flush -.-> n_headers_spinlock_h__spin_trylock
    n_kernel_console_c__console_flush -.-> n_headers_spinlock_h__spin_unlock_keep_irq
    n_kernel_console_c__console_flush -.-> n_headers_vga_fb_h__vga_fb_term_flush
    n_kernel_console_c__console_flush -.-> n_kernel_vga_fb_c__vga_fb_term_stale
    n_kernel_console_c__vga_putc -.-> n_headers_spinlock_h__spin_trylock
    n_kernel_console_c__vga_putc -.-> n_headers_spinlock_h__spin_unlock_keep_irq
    n_kernel_console_c__vga_putc -.-> n_headers_vga_fb_h__vga_fb_putc_term
```

## Functions

<a id="vga_get_x"></a>

### `vga_get_x`

`function` | [kernel/console.c:18](../../kernel/console.c#L18)

```c
int vga_get_x(void)
```

VGA state getters (kernel/console.c, for scrollback renderer)

**Returns:** `int`

> **Inherited:** Documentation from [`vga_get_x`](#vga_get_x) (headers/kernel.h:57).

---

<a id="vga_get_y"></a>

### `vga_get_y`

`function` | [kernel/console.c:19](../../kernel/console.c#L19)

```c
int vga_get_y(void)
```

**Returns:** `int`

---

<a id="vga_set_xy"></a>

### `vga_set_xy`

`function` | [kernel/console.c:20](../../kernel/console.c#L20)

```c
void vga_set_xy(int x, int y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |

---

<a id="vga_get_color"></a>

### `vga_get_color`

`function` | [kernel/console.c:21](../../kernel/console.c#L21)

```c
char vga_get_color(void)
```

**Returns:** `char`

---

<a id="vga_clear"></a>

### `vga_clear`

`function` | [kernel/console.c:25](../../kernel/console.c#L25)

```c
void vga_clear(void)
```

*Calls:* [`vga_set_cursor`](#vga_set_cursor)

---

<a id="vga_set_cursor"></a>

### `vga_set_cursor`

`function` | [kernel/console.c:36](../../kernel/console.c#L36)

```c
void vga_set_cursor(int x, int y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |

*Called by:* [`vga_clear`](#vga_clear), [`vga_putc`](#vga_putc)

---

<a id="vga_scroll"></a>

### `vga_scroll`

`function` | [kernel/console.c:41](../../kernel/console.c#L41)

```c
void vga_scroll(void)
```

*Called by:* [`vga_newline`](#vga_newline)

---

<a id="vga_newline"></a>

### `vga_newline`

`function` | [kernel/console.c:60](../../kernel/console.c#L60)

```c
void vga_newline(void)
```

*Calls:* [`vga_scroll`](#vga_scroll)

*Called by:* [`vga_putc`](#vga_putc)

---

<a id="vga_cursor_enable"></a>

### `vga_cursor_enable`

`function` | [kernel/console.c:66](../../kernel/console.c#L66)

```c
void vga_cursor_enable(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="redirect_active"></a>

### `redirect_active`

`function` | [kernel/console.c:102](../../kernel/console.c#L102)

```c
int redirect_active(void)
```

**Returns:** `int`

---

<a id="redirect_suspend"></a>

### `redirect_suspend`

`function` | [kernel/console.c:111](../../kernel/console.c#L111)

```c
int redirect_suspend(void)
```

**Returns:** `int`

---

<a id="redirect_resume"></a>

### `redirect_resume`

`function` | [kernel/console.c:117](../../kernel/console.c#L117)

```c
void redirect_resume(int was)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `was` | `int` |  |  |

---

<a id="redirect_begin"></a>

### `redirect_begin`

`function` | [kernel/console.c:121](../../kernel/console.c#L121)

```c
int redirect_begin(void)
```

**Returns:** `int`

---

<a id="redirect_commit"></a>

### `redirect_commit`

`function` | [kernel/console.c:129](../../kernel/console.c#L129)

```c
int redirect_commit(const char *path, int append_mode)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `append_mode` | `int` |  |  |

**Returns:** `int`

---

<a id="redirect_pending"></a>

### `redirect_pending`

`function` | [kernel/console.c:167](../../kernel/console.c#L167)

```c
unsigned long redirect_pending(void)
```

Docstring: Bytes waiting in the capture, 0 when idle or overflowed.

Lets a caller size one arena block for the whole capture instead of taking a throwaway heap copy first.

**Returns:** `unsigned long`

---

<a id="redirect_take_into"></a>

### `redirect_take_into`

`function` | [kernel/console.c:178](../../kernel/console.c#L178)

```c
unsigned long redirect_take_into(char *dst, unsigned long cap, unsigned long *len_out)
```

Docstring: Drain the capture into the caller's arena memory instead of a fresh heap block.

Copies at most cap bytes, deactivates the capture and resets the ring exactly like redirect_take, but the caller owns dst so a pipeline stage assembles its output with one kmalloc instead of three. Reports the copied count in len_out; 0 with len 0 on empty capture or overflow.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `cap` | `unsigned long` |  |  |
| `len_out` | `unsigned long *` |  |  |

**Returns:** `unsigned long`

---

<a id="redirect_discard"></a>

### `redirect_discard`

`function` | [kernel/console.c:198](../../kernel/console.c#L198)

```c
void redirect_discard(void)
```

Docstring: Drop the capture without any allocation.

The ring keeps its backing block for the next Ctrl+R / Ctrl+L build, so repeated toolchain runs reuse one persistent bump buffer instead of churning the heap.

---

<a id="console_turn_begin"></a>

### `console_turn_begin`

`function` | [kernel/console.c:211](../../kernel/console.c#L211)

```c
void console_turn_begin(console_turn_t *turn)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `turn` | `console_turn_t *` |  |  |

*Calls:* [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax), [`spin_save_irq`](headers.spinlock.h.md#spin_save_irq), [`spin_trylock`](headers.spinlock.h.md#spin_trylock)

---

<a id="console_turn_end"></a>

### `console_turn_end`

`function` | [kernel/console.c:221](../../kernel/console.c#L221)

```c
void console_turn_end(const console_turn_t *turn)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `turn` | `console_turn_t *` |  |  |

*Calls:* [`spin_restore_irq`](headers.spinlock.h.md#spin_restore_irq), [`spin_unlock_keep_irq`](headers.spinlock.h.md#spin_unlock_keep_irq)

---

<a id="console_flush"></a>

### `console_flush`

`function` | [kernel/console.c:243](../../kernel/console.c#L243)

```c
void console_flush(int now)
```

Docstring: Paint terminal text that is still waiting. now 0 respects the repaint rate; 1 is for a reader about to wait for a key.

Skipped while a character is being printed: the next call paints it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `now` | `int` |  |  |

*Calls:* [`spin_trylock`](headers.spinlock.h.md#spin_trylock), [`spin_unlock_keep_irq`](headers.spinlock.h.md#spin_unlock_keep_irq), [`vga_fb_term_flush`](headers.vga_fb.h.md#vga_fb_term_flush), [`vga_fb_term_stale`](kernel.vga_fb.c.md#vga_fb_term_stale)

---

<a id="vga_putc"></a>

### `vga_putc`

`function` | [kernel/console.c:252](../../kernel/console.c#L252)

```c
void vga_putc(char c)
```

Docstring: Print one character.

The lock is taken without touching the interrupt state, so it is released the same way: turning interrupts on here let another process print in the middle of a console turn.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

*Calls:* [`spin_trylock`](headers.spinlock.h.md#spin_trylock), [`spin_unlock_keep_irq`](headers.spinlock.h.md#spin_unlock_keep_irq), [`vga_fb_putc_term`](headers.vga_fb.h.md#vga_fb_putc_term), [`vga_newline`](#vga_newline), [`vga_set_cursor`](#vga_set_cursor)

*Called by:* [`vga_puts`](#vga_puts)

---

<a id="vga_puts"></a>

### `vga_puts`

`function` | [kernel/console.c:298](../../kernel/console.c#L298)

```c
void vga_puts(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

*Calls:* [`vga_putc`](#vga_putc)

---

<a id="register_libc_symbols"></a>

### `register_libc_symbols`

`function` | [kernel/console.c:302](../../kernel/console.c#L302)

```c
void register_libc_symbols(void)
```

Libc name table for ET_REL programs (kernel/console.c).

Called once from kmain; the table itself lives in kernel/symtab.c.

> **Inherited:** Documentation from [`register_libc_symbols`](#register_libc_symbols) (headers/kernel.h:627).

---

## Macros

<a id="xxh_static_linking_only"></a>

### `XXH_STATIC_LINKING_ONLY`

`macro` | [kernel/console.c:4](../../kernel/console.c#L4)

```c
#define XXH_STATIC_LINKING_ONLY
```

---

<a id="redir_initial_cap"></a>

### `REDIR_INITIAL_CAP`

`macro` | [kernel/console.c:78](../../kernel/console.c#L78)

```c
#define REDIR_INITIAL_CAP
```

---

<a id="redir_max_bytes"></a>

### `REDIR_MAX_BYTES`

`macro` | [kernel/console.c:79](../../kernel/console.c#L79)

```c
#define REDIR_MAX_BYTES
```

---

<a id="console_turn_spins"></a>

### `CONSOLE_TURN_SPINS`

`macro` | [kernel/console.c:209](../../kernel/console.c#L209)

```c
#define CONSOLE_TURN_SPINS
```

Docstring: Attempts before printing without the turn: tens of milliseconds, longer than any legitimate holder needs.

---

<a id="vga_line_max"></a>

### `VGA_LINE_MAX`

`macro` | [kernel/console.c:229](../../kernel/console.c#L229)

```c
#define VGA_LINE_MAX
```

Text-mode console line buffer.

The framebuffer terminal owns its own history; this is the text-mode half of the same history, so the boot log (printed before the desktop comes up) is still reachable with PageUp.

---

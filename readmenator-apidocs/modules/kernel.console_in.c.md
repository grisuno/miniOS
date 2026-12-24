# `kernel/console_in.c`

> Source: [kernel/console_in.c:1](../../kernel/console_in.c#L1) | language `c` | coverage 70.0% | [API index](../index.md)

Docstring: Console input device (kernel/console_in.c).

## Contents

- **Functions:** [`console_stdin_push`](#console_stdin_push), [`console_stdin_clear`](#console_stdin_clear), [`console_stdin_active`](#console_stdin_active), [`console_ungetc`](#console_ungetc), [`ESC`](#esc), [`console_history_page`](#console_history_page), [`console_getc`](#console_getc), [`console_tty_read`](#console_tty_read), [`console_peek`](#console_peek), [`console_raw_try`](#console_raw_try), [`console_raw_get`](#console_raw_get), [`console_job_try`](#console_job_try), [`console_job_get`](#console_job_get)
- **Macros:** [`PB_LEN`](#pb_len), [`MAX_SEQ_POLL`](#max_seq_poll), [`SB_LEN`](#sb_len), [`SB_PGUP`](#sb_pgup), [`SB_PGDN`](#sb_pgdn), [`SB_EXIT`](#sb_exit)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_console_in_c__console_stdin_push(["console_stdin_push"])
    n_kernel_console_in_c__console_stdin_clear(["console_stdin_clear"])
    n_kernel_console_in_c__console_getc(["console_getc"])
    n_kernel_console_in_c__console_history_page(["console_history_page"])
    n_kernel_console_in_c__console_tty_read(["console_tty_read"])
    n_kernel_console_in_c__console_stdin_active(["console_stdin_active"])
    n_kernel_console_in_c__console_job_get(["console_job_get"])
    n_kernel_console_in_c__console_job_try(["console_job_try"])
    n_kernel_console_in_c__MAX_SEQ_POLL(["MAX_SEQ_POLL"])
    n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax["cpu_ops.arch_cpu_relax"]
    n_headers_vga_fb_h__vga_fb_history_page["vga_fb.vga_fb_history_page"]
    n_headers_tty_h__tty_eof["tty.tty_eof"]
    n_headers_tty_h__tty_feed["tty.tty_feed"]
    n_headers_tty_h__tty_ready["tty.tty_ready"]
    n_headers_tty_h__tty_take["tty.tty_take"]
    n_headers_drivers_kbd_h__kbd_read["kbd.kbd_read"]
    n_kernel_console_in_c__console_stdin_push --> n_kernel_console_in_c__console_stdin_clear
    n_kernel_console_in_c__console_getc --> n_kernel_console_in_c__console_history_page
    n_kernel_console_in_c__console_tty_read --> n_kernel_console_in_c__console_getc
    n_kernel_console_in_c__console_tty_read --> n_kernel_console_in_c__console_stdin_active
    n_kernel_console_in_c__console_job_get --> n_kernel_console_in_c__console_job_try
    n_kernel_console_in_c__MAX_SEQ_POLL -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
    n_kernel_console_in_c__console_history_page -.-> n_headers_vga_fb_h__vga_fb_history_page
    n_kernel_console_in_c__console_tty_read -.-> n_headers_tty_h__tty_eof
    n_kernel_console_in_c__console_tty_read -.-> n_headers_tty_h__tty_feed
    n_kernel_console_in_c__console_tty_read -.-> n_headers_tty_h__tty_ready
    n_kernel_console_in_c__console_tty_read -.-> n_headers_tty_h__tty_take
    n_kernel_console_in_c__console_job_try -.-> n_headers_drivers_kbd_h__kbd_read
```

## Functions

<a id="console_stdin_push"></a>

### `console_stdin_push`

`function` | [kernel/console_in.c:34](../../kernel/console_in.c#L34)

```c
int console_stdin_push(const char *data, unsigned long len)
```

Docstring: Install a pipeline stdin buffer (see header).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `char *` |  |  |
| `len` | `unsigned long` |  |  |

**Returns:** `int`

*Calls:* [`console_stdin_clear`](#console_stdin_clear)

---

<a id="console_stdin_clear"></a>

### `console_stdin_clear`

`function` | [kernel/console_in.c:48](../../kernel/console_in.c#L48)

```c
void console_stdin_clear(void)
```

Docstring: Release the pipeline stdin buffer, back to live console.

*Called by:* [`console_stdin_push`](#console_stdin_push)

---

<a id="console_stdin_active"></a>

### `console_stdin_active`

`function` | [kernel/console_in.c:58](../../kernel/console_in.c#L58)

```c
int console_stdin_active(void)
```

Docstring: True while a pipeline stdin buffer is installed (drained or not).

Lets sys_read tell piped EOF from a live block.

**Returns:** `int`

*Called by:* [`console_tty_read`](#console_tty_read)

---

<a id="console_ungetc"></a>

### `console_ungetc`

`function` | [kernel/console_in.c:87](../../kernel/console_in.c#L87)

```c
void console_ungetc(unsigned char c)
```

Docstring: Push one byte back into the console FIFO; the next console_getc/console_peek serves it first.

Drops the byte when full.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `unsigned char` |  |  |

---

<a id="esc"></a>

### `ESC`

`function` | [kernel/console_in.c:163](../../kernel/console_in.c#L163)

```c
* The bound keeps a bare ESC (never completed into a sequence) from * hanging the reader. */ #de...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sequence` | `never completed into a` |  |  |

**Returns:** `* The bound keeps a bare`

---

<a id="console_history_page"></a>

### `console_history_page`

`function` | [kernel/console_in.c:210](../../kernel/console_in.c#L210)

```c
void console_history_page(int dir)
```

Docstring: Page the console history by one screen (dir -1 up, +1 down).

The framebuffer terminal keeps its own logical ring, the text-mode console the legacy VGA scrollback ring; this picks the one that is up and is the single entry point for the page keys.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `int` |  |  |

*Calls:* [`vga_fb_history_page`](headers.vga_fb.h.md#vga_fb_history_page)

*Called by:* [`console_getc`](#console_getc)

---

<a id="console_getc"></a>

### `console_getc`

`function` | [kernel/console_in.c:223](../../kernel/console_in.c#L223)

```c
int console_getc(void)
```

Docstring: Blocking read from either the PS/2 keyboard or COM1 serial line.

Recognises the PageUp/PageDown escape sequences and detours into the scrollback view; the view re-injects any terminating key into the pushback FIFO, so once it returns console_getc() simply serves the FIFO again.

**Returns:** `int`

*Calls:* [`console_history_page`](#console_history_page)

*Called by:* [`console_tty_read`](#console_tty_read)

---

<a id="console_tty_read"></a>

### `console_tty_read`

`function` | [kernel/console_in.c:254](../../kernel/console_in.c#L254)

```c
long console_tty_read(char *buf, unsigned cnt)
```

Docstring: fd-0 console read through the terminal line discipline.

Raw mode (ICANON clear, the default) keeps the historical contract: fill up to cnt bytes, echo per the termios flags, stop after a newline. Canonical mode blocks until the discipline completes a line (erase/kill/word-erase/eof editing), then delivers it; a ^D on an empty line reports EOF as a zero-length read.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `char *` |  |  |
| `cnt` | `unsigned` |  |  |

**Returns:** `long`

*Calls:* [`tty_eof`](headers.tty.h.md#tty_eof), [`tty_feed`](headers.tty.h.md#tty_feed), [`tty_ready`](headers.tty.h.md#tty_ready), [`tty_take`](headers.tty.h.md#tty_take), [`console_getc`](#console_getc), [`console_stdin_active`](#console_stdin_active)

---

<a id="console_peek"></a>

### `console_peek`

`function` | [kernel/console_in.c:288](../../kernel/console_in.c#L288)

```c
int console_peek(void)
```

Docstring: Next buffered byte without consuming it, or -1 when nothing is available right now.

Used to tell an ESC prefix from a complete escape sequence, which always arrives in one burst. Global so SYS_SPAWN waits in spawn.c can poll for Ctrl+C exactly like the shell foreground wait does.

**Returns:** `int`

---

<a id="console_raw_try"></a>

### `console_raw_try`

`function` | [kernel/console_in.c:301](../../kernel/console_in.c#L301)

```c
int console_raw_try(void)
```

Docstring: Raw console multiplexer for the GETC_RAW syscall.

The same serial + PS/2 sources console_getc funnels, but without the line buffering, echo or scrollback detour: a ring-3 fullscreen program reads keystrokes byte by byte. Blocking spins with a pause (and the desktop tick, as the shell idle loop does); the try variant returns -1 when nothing is available so user space can implement its own timeout.

**Returns:** `int`

---

<a id="console_raw_get"></a>

### `console_raw_get`

`function` | [kernel/console_in.c:305](../../kernel/console_in.c#L305)

```c
int console_raw_get(void)
```

**Returns:** `int`

---

<a id="console_job_try"></a>

### `console_job_try`

`function` | [kernel/console_in.c:312](../../kernel/console_in.c#L312)

```c
int console_job_try(void)
```

Docstring: GETC_RAW source for ring-3 background jobs.

Serves the USB path too, so a ring-3 program that owns the keyboard on modern hardware is not handed a dead 8042.

**Returns:** `int`

*Calls:* [`kbd_read`](headers.drivers.kbd.h.md#kbd_read)

*Called by:* [`console_job_get`](#console_job_get)

---

<a id="console_job_get"></a>

### `console_job_get`

`function` | [kernel/console_in.c:322](../../kernel/console_in.c#L322)

```c
int console_job_get(void)
```

Docstring: Blocking PS/2-only GETC_RAW source for background jobs.

**Returns:** `int`

*Calls:* [`console_job_try`](#console_job_try)

---

## Macros

<a id="pb_len"></a>

### `PB_LEN`

`macro` | [kernel/console_in.c:20](../../kernel/console_in.c#L20)

```c
#define PB_LEN
```

---

<a id="max_seq_poll"></a>

### `MAX_SEQ_POLL`

`macro` | [kernel/console_in.c:165](../../kernel/console_in.c#L165)

```c
#define MAX_SEQ_POLL
```

Docstring: Poll for the next raw byte with a bounded spin, so a multi-byte escape sequence arriving over the serial line (byte by byte) is read as a unit.

Returns the byte, or -1 after MAX_SEQ_POLL polls. The bound keeps a bare ESC (never completed into a sequence) from hanging the reader.

*Calls:* [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax)

---

<a id="sb_len"></a>

### `SB_LEN`

`macro` | [kernel/console_in.c:336](../../kernel/console_in.c#L336)

```c
#define SB_LEN
```

Docstring: Scrollback view.

Renders a 25-row window over (scrollback ring + live screen) into the VGA framebuffer and to the serial console, hides the cursor, and lets the user page up/down through history. PageDown at the bottom, or any other key, exits; the exit key is re-injected into the pushback FIFO so the readline that was waiting for input receives it as if scrollback never happened.

---

<a id="sb_pgup"></a>

### `SB_PGUP`

`macro` | [kernel/console_in.c:359](../../kernel/console_in.c#L359)

```c
#define SB_PGUP
```

---

<a id="sb_pgdn"></a>

### `SB_PGDN`

`macro` | [kernel/console_in.c:360](../../kernel/console_in.c#L360)

```c
#define SB_PGDN
```

---

<a id="sb_exit"></a>

### `SB_EXIT`

`macro` | [kernel/console_in.c:361](../../kernel/console_in.c#L361)

```c
#define SB_EXIT
```

---

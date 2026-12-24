# `headers/tty.h`

> Source: [headers/tty.h:1](../../headers/tty.h#L1) | language `h` | coverage 7.9% | [API index](../index.md)

Terminal line discipline and termios state (docs/spec/users.md).

## Contents

- **Structs:** [`tty`](#tty)
- **Type Aliases:** [`iflag`](#iflag)
- **Functions:** [`programs`](#programs), [`tty_init`](#tty_init), [`tty_reset_input`](#tty_reset_input), [`tty_feed`](#tty_feed), [`tty_ready`](#tty_ready), [`tty_take`](#tty_take), [`tty_eof`](#tty_eof), [`tty_get_attrs`](#tty_get_attrs), [`tty_set_attrs`](#tty_set_attrs)
- **Macros:** [`TTY_NCCS`](#tty_nccs), [`TTY_LINE_MAX`](#tty_line_max), [`TTY_ATTRS_LEN`](#tty_attrs_len), [`TTY_ICRNL`](#tty_icrnl), [`TTY_SIGINT`](#tty_sigint), [`TTY_SIGQUIT`](#tty_sigquit), [`TTY_SIGTSTP`](#tty_sigtstp), [`TTY_ISIG`](#tty_isig), [`TTY_ICANON`](#tty_icanon), [`TTY_ECHO`](#tty_echo), [`TTY_ECHOE`](#tty_echoe), [`TTY_ECHOK`](#tty_echok), [`TTY_ECHONL`](#tty_echonl), [`TTY_ECHOCTL`](#tty_echoctl), [`TTY_VINTR`](#tty_vintr), [`TTY_VQUIT`](#tty_vquit), [`TTY_VERASE`](#tty_verase), [`TTY_VKILL`](#tty_vkill), [`TTY_VEOF`](#tty_veof), [`TTY_VTIME`](#tty_vtime), [`TTY_VMIN`](#tty_vmin), [`TTY_VSTART`](#tty_vstart), [`TTY_VSTOP`](#tty_vstop), [`TTY_VSUSP`](#tty_vsusp), [`TTY_VEOL`](#tty_veol), [`TTY_VWERASE`](#tty_vwerase)
- **Variables:** [`console_tty`](#console_tty)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class iflag
    <<type_alias>> iflag
    class tty
    <<struct>> tty
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_tty_h__TTY_VWERASE(["TTY_VWERASE"])
    n_progs_doomgeneric_r_main_h__void["r_main.void"]
    n_headers_tty_h__tty_init(["tty_init"])
    n_headers_tty_h__TTY_VWERASE -.-> n_progs_doomgeneric_r_main_h__void
    n_headers_tty_h__tty_init -.-> n_progs_doomgeneric_r_main_h__void
```

## Structs

<a id="tty"></a>

### `tty`

`struct` | [headers/tty.h:45](../../headers/tty.h#L45)

```c
typedef struct tty
```

---

## Type Aliases

<a id="iflag"></a>

### `iflag`

`type_alias` | [headers/tty.h:44](../../headers/tty.h#L44)

```c
typedef struct tty { unsigned iflag;
```

define TTY_VINTR 0 define TTY_VQUIT 1 define TTY_VERASE 2 define TTY_VKILL 3 define TTY_VEOF 4 define TTY_VTIME 5 define TTY_VMIN 6 define TTY_VSTART 8 define TTY_VSTOP 9 define TTY_VSUSP 10 define TTY_VEOL 11 define TTY_VWERASE 14

---

## Functions

<a id="programs"></a>

### `programs`

`function` | [headers/tty.h:6](../../headers/tty.h#L6)

```c
* programs (glibc, libc-less ones with raw syscalls) share one ABI: * [0..3] c_iflag [4..7] c_oflag [8..11] c_cflag [12..15] c_lflag * [16] c_line [17..35] c_cc[NCCS] * Only the flags the MiniOS conso
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscalls` | `libc-less ones with raw` |  |  |

**Returns:** `*`

---

<a id="tty_init"></a>

### `tty_init`

`function` | [headers/tty.h:66](../../headers/tty.h#L66)

```c
void tty_init(tty_t *t, void (*putc)(int));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `int` | `void (*putc)( )` |  |  |

*Calls:* [`void`](progs.doomgeneric.r_main.h.md#void)

*Called by:* [`arm64_main`](arch.arm64.main.c.md#arm64_main), [`__attribute__`](kernel.c.md#__attribute__), [`pty_kfopen`](kernel.pty.c.md#pty_kfopen)

---

<a id="tty_reset_input"></a>

### `tty_reset_input`

`function` | [headers/tty.h:67](../../headers/tty.h#L67)

```c
void tty_reset_input(tty_t *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |

*Called by:* [`arm64_syscall_finish`](arch.arm64.linux_sys.c.md#arm64_syscall_finish), [`arm64_syscall_start`](arch.arm64.linux_sys.c.md#arm64_syscall_start), [`PTY_TERMIOS2_LEN`](kernel.pty.c.md#pty_termios2_len), [`FIONREAD`](kernel.syscalls.c.md#fionread)

---

<a id="tty_feed"></a>

### `tty_feed`

`function` | [headers/tty.h:68](../../headers/tty.h#L68)

```c
void tty_feed(tty_t *t, int c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `c` | `int` |  |  |

*Called by:* [`console_tty_read`](kernel.console_in.c.md#console_tty_read), [`pty_write`](kernel.pty.c.md#pty_write)

---

<a id="tty_ready"></a>

### `tty_ready`

`function` | [headers/tty.h:69](../../headers/tty.h#L69)

```c
unsigned tty_ready(const tty_t *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |

**Returns:** `unsigned`

*Called by:* [`kfd_poll_revents`](arch.arm64.linux_sys.c.md#kfd_poll_revents), [`console_tty_read`](kernel.console_in.c.md#console_tty_read), [`pty_poll`](kernel.pty.c.md#pty_poll), [`pty_readable`](kernel.pty.c.md#pty_readable)

---

<a id="tty_take"></a>

### `tty_take`

`function` | [headers/tty.h:70](../../headers/tty.h#L70)

```c
unsigned tty_take(tty_t *t, char *buf, unsigned n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `buf` | `char *` |  |  |
| `n` | `unsigned` |  |  |

**Returns:** `unsigned`

*Called by:* [`console_tty_read`](kernel.console_in.c.md#console_tty_read), [`pty_read`](kernel.pty.c.md#pty_read)

---

<a id="tty_eof"></a>

### `tty_eof`

`function` | [headers/tty.h:71](../../headers/tty.h#L71)

```c
int tty_eof(tty_t *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |

**Returns:** `int`

*Called by:* [`console_tty_read`](kernel.console_in.c.md#console_tty_read), [`pty_at_eof`](kernel.pty.c.md#pty_at_eof), [`pty_poll`](kernel.pty.c.md#pty_poll), [`pty_read`](kernel.pty.c.md#pty_read)

---

<a id="tty_get_attrs"></a>

### `tty_get_attrs`

`function` | [headers/tty.h:72](../../headers/tty.h#L72)

```c
int tty_get_attrs(const tty_t *t, unsigned char *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `out` | `unsigned char *` |  |  |

**Returns:** `int`

*Called by:* [`arm64_syscall_start`](arch.arm64.linux_sys.c.md#arm64_syscall_start), [`PTY_TERMIOS2_LEN`](kernel.pty.c.md#pty_termios2_len), [`FIONREAD`](kernel.syscalls.c.md#fionread)

---

<a id="tty_set_attrs"></a>

### `tty_set_attrs`

`function` | [headers/tty.h:73](../../headers/tty.h#L73)

```c
int tty_set_attrs(tty_t *t, const unsigned char *in);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `in` | `unsigned char *` |  |  |

**Returns:** `int`

*Called by:* [`arm64_syscall_finish`](arch.arm64.linux_sys.c.md#arm64_syscall_finish), [`PTY_TERMIOS2_LEN`](kernel.pty.c.md#pty_termios2_len), [`FIONREAD`](kernel.syscalls.c.md#fionread)

---

## Macros

<a id="tty_nccs"></a>

### `TTY_NCCS`

`macro` | [headers/tty.h:12](../../headers/tty.h#L12)

```c
#define TTY_NCCS
```

---

<a id="tty_line_max"></a>

### `TTY_LINE_MAX`

`macro` | [headers/tty.h:13](../../headers/tty.h#L13)

```c
#define TTY_LINE_MAX
```

---

<a id="tty_attrs_len"></a>

### `TTY_ATTRS_LEN`

`macro` | [headers/tty.h:14](../../headers/tty.h#L14)

```c
#define TTY_ATTRS_LEN
```

---

<a id="tty_icrnl"></a>

### `TTY_ICRNL`

`macro` | [headers/tty.h:16](../../headers/tty.h#L16)

```c
#define TTY_ICRNL
```

---

<a id="tty_sigint"></a>

### `TTY_SIGINT`

`macro` | [headers/tty.h:20](../../headers/tty.h#L20)

```c
#define TTY_SIGINT
```

Signal numbers the ISIG characters raise (Linux numbering); the tty names them so the discipline stays free of kernel signal headers.

---

<a id="tty_sigquit"></a>

### `TTY_SIGQUIT`

`macro` | [headers/tty.h:21](../../headers/tty.h#L21)

```c
#define TTY_SIGQUIT
```

---

<a id="tty_sigtstp"></a>

### `TTY_SIGTSTP`

`macro` | [headers/tty.h:22](../../headers/tty.h#L22)

```c
#define TTY_SIGTSTP
```

---

<a id="tty_isig"></a>

### `TTY_ISIG`

`macro` | [headers/tty.h:24](../../headers/tty.h#L24)

```c
#define TTY_ISIG
```

---

<a id="tty_icanon"></a>

### `TTY_ICANON`

`macro` | [headers/tty.h:25](../../headers/tty.h#L25)

```c
#define TTY_ICANON
```

---

<a id="tty_echo"></a>

### `TTY_ECHO`

`macro` | [headers/tty.h:26](../../headers/tty.h#L26)

```c
#define TTY_ECHO
```

---

<a id="tty_echoe"></a>

### `TTY_ECHOE`

`macro` | [headers/tty.h:27](../../headers/tty.h#L27)

```c
#define TTY_ECHOE
```

---

<a id="tty_echok"></a>

### `TTY_ECHOK`

`macro` | [headers/tty.h:28](../../headers/tty.h#L28)

```c
#define TTY_ECHOK
```

---

<a id="tty_echonl"></a>

### `TTY_ECHONL`

`macro` | [headers/tty.h:29](../../headers/tty.h#L29)

```c
#define TTY_ECHONL
```

---

<a id="tty_echoctl"></a>

### `TTY_ECHOCTL`

`macro` | [headers/tty.h:30](../../headers/tty.h#L30)

```c
#define TTY_ECHOCTL
```

---

<a id="tty_vintr"></a>

### `TTY_VINTR`

`macro` | [headers/tty.h:32](../../headers/tty.h#L32)

```c
#define TTY_VINTR
```

---

<a id="tty_vquit"></a>

### `TTY_VQUIT`

`macro` | [headers/tty.h:33](../../headers/tty.h#L33)

```c
#define TTY_VQUIT
```

---

<a id="tty_verase"></a>

### `TTY_VERASE`

`macro` | [headers/tty.h:34](../../headers/tty.h#L34)

```c
#define TTY_VERASE
```

---

<a id="tty_vkill"></a>

### `TTY_VKILL`

`macro` | [headers/tty.h:35](../../headers/tty.h#L35)

```c
#define TTY_VKILL
```

---

<a id="tty_veof"></a>

### `TTY_VEOF`

`macro` | [headers/tty.h:36](../../headers/tty.h#L36)

```c
#define TTY_VEOF
```

---

<a id="tty_vtime"></a>

### `TTY_VTIME`

`macro` | [headers/tty.h:37](../../headers/tty.h#L37)

```c
#define TTY_VTIME
```

---

<a id="tty_vmin"></a>

### `TTY_VMIN`

`macro` | [headers/tty.h:38](../../headers/tty.h#L38)

```c
#define TTY_VMIN
```

---

<a id="tty_vstart"></a>

### `TTY_VSTART`

`macro` | [headers/tty.h:39](../../headers/tty.h#L39)

```c
#define TTY_VSTART
```

---

<a id="tty_vstop"></a>

### `TTY_VSTOP`

`macro` | [headers/tty.h:40](../../headers/tty.h#L40)

```c
#define TTY_VSTOP
```

---

<a id="tty_vsusp"></a>

### `TTY_VSUSP`

`macro` | [headers/tty.h:41](../../headers/tty.h#L41)

```c
#define TTY_VSUSP
```

---

<a id="tty_veol"></a>

### `TTY_VEOL`

`macro` | [headers/tty.h:42](../../headers/tty.h#L42)

```c
#define TTY_VEOL
```

---

<a id="tty_vwerase"></a>

### `TTY_VWERASE`

`macro` | [headers/tty.h:43](../../headers/tty.h#L43)

```c
#define TTY_VWERASE
```

*Calls:* [`void`](progs.doomgeneric.r_main.h.md#void)

---

## Variables

<a id="console_tty"></a>

### `console_tty`

`variable` `extern` | [headers/tty.h:64](../../headers/tty.h#L64)

```c
extern tty_t console_tty;
```

---

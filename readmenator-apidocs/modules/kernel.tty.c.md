# `kernel/tty.c`

> Source: [kernel/tty.c:1](../../kernel/tty.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`tty_init`](#tty_init), [`tty_reset_input`](#tty_reset_input), [`tty_feed`](#tty_feed), [`tty_ready`](#tty_ready), [`tty_take`](#tty_take), [`tty_eof`](#tty_eof), [`tty_get_attrs`](#tty_get_attrs), [`tty_set_attrs`](#tty_set_attrs)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_tty_c__tty_init(["tty_init"])
    n_progs_doomgeneric_r_main_h__void["r_main.void"]
    n_kernel_tty_c__tty_init -.-> n_progs_doomgeneric_r_main_h__void
```

## Functions

<a id="tty_init"></a>

### `tty_init`

`function` | [kernel/tty.c:33](../../kernel/tty.c#L33)

```c
void tty_init(tty_t *t, void (*putc)(int))
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `int` | `void (*putc)( )` |  |  |

*Calls:* [`void`](progs.doomgeneric.r_main.h.md#void)

---

<a id="tty_reset_input"></a>

### `tty_reset_input`

`function` | [kernel/tty.c:51](../../kernel/tty.c#L51)

```c
void tty_reset_input(tty_t *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |

---

<a id="tty_feed"></a>

### `tty_feed`

`function` | [kernel/tty.c:87](../../kernel/tty.c#L87)

```c
void tty_feed(tty_t *t, int c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `c` | `int` |  |  |

---

<a id="tty_ready"></a>

### `tty_ready`

`function` | [kernel/tty.c:142](../../kernel/tty.c#L142)

```c
unsigned tty_ready(const tty_t *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |

**Returns:** `unsigned`

---

<a id="tty_take"></a>

### `tty_take`

`function` | [kernel/tty.c:146](../../kernel/tty.c#L146)

```c
unsigned tty_take(tty_t *t, char *buf, unsigned n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `buf` | `char *` |  |  |
| `n` | `unsigned` |  |  |

**Returns:** `unsigned`

---

<a id="tty_eof"></a>

### `tty_eof`

`function` | [kernel/tty.c:155](../../kernel/tty.c#L155)

```c
int tty_eof(tty_t *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |

**Returns:** `int`

---

<a id="tty_get_attrs"></a>

### `tty_get_attrs`

`function` | [kernel/tty.c:161](../../kernel/tty.c#L161)

```c
int tty_get_attrs(const tty_t *t, unsigned char *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `out` | `unsigned char *` |  |  |

**Returns:** `int`

---

<a id="tty_set_attrs"></a>

### `tty_set_attrs`

`function` | [kernel/tty.c:174](../../kernel/tty.c#L174)

```c
int tty_set_attrs(tty_t *t, const unsigned char *in)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tty_t *` |  |  |
| `in` | `unsigned char *` |  |  |

**Returns:** `int`

---

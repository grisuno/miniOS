# `progs/src/uniq.c`

> Source: [progs/src/uniq.c:1](../../progs/src/uniq.c#L1) | language `c` | coverage 7.1% | [API index](../index.md)

uniq.c - command path uniq: uniq [-c] [-d] [file]

## Contents

- **Functions:** [`printf`](#printf), [`strcmp`](#strcmp), [`fopen`](#fopen), [`fclose`](#fclose), [`fread`](#fread), [`read`](#read), [`putchar`](#putchar), [`uniq_emit`](#uniq_emit), [`main`](#main)
- **Macros:** [`UNIQ_LINE_MAX`](#uniq_line_max), [`UNIQ_LINE_BUF`](#uniq_line_buf), [`UNIQ_CHUNK`](#uniq_chunk), [`UNIQ_FAIL`](#uniq_fail)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_uniq_c__uniq_emit(["uniq_emit"])
    n_progs_src_uniq_c__printf(["printf"])
    n_progs_src_uniq_c__main(["main"])
    n_progs_src_uniq_c__fclose(["fclose"])
    n_progs_src_uniq_c__fopen(["fopen"])
    n_progs_src_uniq_c__fread(["fread"])
    n_progs_src_uniq_c__putchar(["putchar"])
    n_progs_src_uniq_c__read(["read"])
    n_progs_src_uniq_c__strcmp(["strcmp"])
    n_progs_src_uniq_c__uniq_emit --> n_progs_src_uniq_c__printf
    n_progs_src_uniq_c__main --> n_progs_src_uniq_c__fclose
    n_progs_src_uniq_c__main --> n_progs_src_uniq_c__fopen
    n_progs_src_uniq_c__main --> n_progs_src_uniq_c__fread
    n_progs_src_uniq_c__main --> n_progs_src_uniq_c__printf
    n_progs_src_uniq_c__main --> n_progs_src_uniq_c__putchar
    n_progs_src_uniq_c__main --> n_progs_src_uniq_c__read
    n_progs_src_uniq_c__main --> n_progs_src_uniq_c__strcmp
    n_progs_src_uniq_c__main --> n_progs_src_uniq_c__uniq_emit
```

## Functions

<a id="printf"></a>

### `printf`

`function` | [progs/src/uniq.c:6](../../progs/src/uniq.c#L6)

```c
int printf();
```

**Returns:** `int`

*Called by:* [`main`](#main), [`uniq_emit`](#uniq_emit)

---

<a id="strcmp"></a>

### `strcmp`

`function` | [progs/src/uniq.c:7](../../progs/src/uniq.c#L7)

```c
int strcmp();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="fopen"></a>

### `fopen`

`function` | [progs/src/uniq.c:8](../../progs/src/uniq.c#L8)

```c
void *fopen();
```

**Returns:** `void *`

*Called by:* [`main`](#main)

---

<a id="fclose"></a>

### `fclose`

`function` | [progs/src/uniq.c:9](../../progs/src/uniq.c#L9)

```c
int fclose();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="fread"></a>

### `fread`

`function` | [progs/src/uniq.c:10](../../progs/src/uniq.c#L10)

```c
int fread();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="read"></a>

### `read`

`function` | [progs/src/uniq.c:11](../../progs/src/uniq.c#L11)

```c
int read();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="putchar"></a>

### `putchar`

`function` | [progs/src/uniq.c:12](../../progs/src/uniq.c#L12)

```c
int putchar();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="uniq_emit"></a>

### `uniq_emit`

`function` | [progs/src/uniq.c:19](../../progs/src/uniq.c#L19)

```c
void uniq_emit(char *line, int run, int count_flag, int dup_flag)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `run` | `int` |  |  |
| `count_flag` | `int` |  |  |
| `dup_flag` | `int` |  |  |

*Calls:* [`printf`](#printf)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/uniq.c:25](../../progs/src/uniq.c#L25)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`fclose`](#fclose), [`fopen`](#fopen), [`fread`](#fread), [`printf`](#printf), [`putchar`](#putchar), [`read`](#read), [`strcmp`](#strcmp), [`uniq_emit`](#uniq_emit)

---

## Macros

<a id="uniq_line_max"></a>

### `UNIQ_LINE_MAX`

`macro` | [progs/src/uniq.c:14](../../progs/src/uniq.c#L14)

```c
#define UNIQ_LINE_MAX
```

---

<a id="uniq_line_buf"></a>

### `UNIQ_LINE_BUF`

`macro` | [progs/src/uniq.c:15](../../progs/src/uniq.c#L15)

```c
#define UNIQ_LINE_BUF
```

---

<a id="uniq_chunk"></a>

### `UNIQ_CHUNK`

`macro` | [progs/src/uniq.c:16](../../progs/src/uniq.c#L16)

```c
#define UNIQ_CHUNK
```

---

<a id="uniq_fail"></a>

### `UNIQ_FAIL`

`macro` | [progs/src/uniq.c:17](../../progs/src/uniq.c#L17)

```c
#define UNIQ_FAIL
```

---

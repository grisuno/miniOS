# `progs/src/head.c`

> Source: [progs/src/head.c:1](../../progs/src/head.c#L1) | language `c` | coverage 6.7% | [API index](../index.md)

head.c - command path head: head [-n N] file...

## Contents

- **Functions:** [`printf`](#printf), [`strcmp`](#strcmp), [`fopen`](#fopen), [`fclose`](#fclose), [`fread`](#fread), [`read`](#read), [`putchar`](#putchar), [`head_parse`](#head_parse), [`head_file`](#head_file), [`main`](#main)
- **Macros:** [`HEAD_BUF_SIZE`](#head_buf_size), [`HEAD_DEFAULT_LINES`](#head_default_lines), [`HEAD_FAIL`](#head_fail), [`HEAD_MAX_LINES`](#head_max_lines)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_head_c__head_file(["head_file"])
    n_progs_src_head_c__fclose(["fclose"])
    n_progs_src_head_c__fopen(["fopen"])
    n_progs_src_head_c__fread(["fread"])
    n_progs_src_head_c__printf(["printf"])
    n_progs_src_head_c__putchar(["putchar"])
    n_progs_src_head_c__read(["read"])
    n_progs_src_head_c__main(["main"])
    n_progs_src_head_c__head_parse(["head_parse"])
    n_progs_src_head_c__strcmp(["strcmp"])
    n_progs_src_head_c__head_file --> n_progs_src_head_c__fclose
    n_progs_src_head_c__head_file --> n_progs_src_head_c__fopen
    n_progs_src_head_c__head_file --> n_progs_src_head_c__fread
    n_progs_src_head_c__head_file --> n_progs_src_head_c__printf
    n_progs_src_head_c__head_file --> n_progs_src_head_c__putchar
    n_progs_src_head_c__head_file --> n_progs_src_head_c__read
    n_progs_src_head_c__main --> n_progs_src_head_c__head_file
    n_progs_src_head_c__main --> n_progs_src_head_c__head_parse
    n_progs_src_head_c__main --> n_progs_src_head_c__printf
    n_progs_src_head_c__main --> n_progs_src_head_c__strcmp
```

## Functions

<a id="printf"></a>

### `printf`

`function` | [progs/src/head.c:7](../../progs/src/head.c#L7)

```c
int printf();
```

**Returns:** `int`

*Called by:* [`head_file`](#head_file), [`main`](#main)

---

<a id="strcmp"></a>

### `strcmp`

`function` | [progs/src/head.c:8](../../progs/src/head.c#L8)

```c
int strcmp();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="fopen"></a>

### `fopen`

`function` | [progs/src/head.c:9](../../progs/src/head.c#L9)

```c
void *fopen();
```

**Returns:** `void *`

*Called by:* [`head_file`](#head_file)

---

<a id="fclose"></a>

### `fclose`

`function` | [progs/src/head.c:10](../../progs/src/head.c#L10)

```c
int fclose();
```

**Returns:** `int`

*Called by:* [`head_file`](#head_file)

---

<a id="fread"></a>

### `fread`

`function` | [progs/src/head.c:11](../../progs/src/head.c#L11)

```c
int fread();
```

**Returns:** `int`

*Called by:* [`head_file`](#head_file)

---

<a id="read"></a>

### `read`

`function` | [progs/src/head.c:12](../../progs/src/head.c#L12)

```c
int read();
```

**Returns:** `int`

*Called by:* [`head_file`](#head_file)

---

<a id="putchar"></a>

### `putchar`

`function` | [progs/src/head.c:13](../../progs/src/head.c#L13)

```c
int putchar();
```

**Returns:** `int`

*Called by:* [`head_file`](#head_file)

---

<a id="head_parse"></a>

### `head_parse`

`function` | [progs/src/head.c:20](../../progs/src/head.c#L20)

```c
int head_parse(char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="head_file"></a>

### `head_file`

`function` | [progs/src/head.c:33](../../progs/src/head.c#L33)

```c
int head_file(char *name, int limit, int use_stdin)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `limit` | `int` |  |  |
| `use_stdin` | `int` |  |  |

**Returns:** `int`

*Calls:* [`fclose`](#fclose), [`fopen`](#fopen), [`fread`](#fread), [`printf`](#printf), [`putchar`](#putchar), [`read`](#read)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/head.c:60](../../progs/src/head.c#L60)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`head_file`](#head_file), [`head_parse`](#head_parse), [`printf`](#printf), [`strcmp`](#strcmp)

---

## Macros

<a id="head_buf_size"></a>

### `HEAD_BUF_SIZE`

`macro` | [progs/src/head.c:15](../../progs/src/head.c#L15)

```c
#define HEAD_BUF_SIZE
```

---

<a id="head_default_lines"></a>

### `HEAD_DEFAULT_LINES`

`macro` | [progs/src/head.c:16](../../progs/src/head.c#L16)

```c
#define HEAD_DEFAULT_LINES
```

---

<a id="head_fail"></a>

### `HEAD_FAIL`

`macro` | [progs/src/head.c:17](../../progs/src/head.c#L17)

```c
#define HEAD_FAIL
```

---

<a id="head_max_lines"></a>

### `HEAD_MAX_LINES`

`macro` | [progs/src/head.c:18](../../progs/src/head.c#L18)

```c
#define HEAD_MAX_LINES
```

---

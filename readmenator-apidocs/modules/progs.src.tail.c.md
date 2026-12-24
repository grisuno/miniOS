# `progs/src/tail.c`

> Source: [progs/src/tail.c:1](../../progs/src/tail.c#L1) | language `c` | coverage 4.8% | [API index](../index.md)

tail.c - command path tail: tail [-n N] file...

## Contents

- **Functions:** [`lines`](#lines), [`free`](#free), [`printf`](#printf), [`strcmp`](#strcmp), [`putchar`](#putchar), [`fopen`](#fopen), [`fclose`](#fclose), [`fread`](#fread), [`read`](#read), [`fseek`](#fseek), [`ftell`](#ftell), [`rewind`](#rewind), [`tail_parse`](#tail_parse), [`tail_file`](#tail_file), [`main`](#main)
- **Macros:** [`TAIL_DEFAULT_LINES`](#tail_default_lines), [`TAIL_FAIL`](#tail_fail), [`TAIL_MAX_LINES`](#tail_max_lines), [`TAIL_MAX_BYTES`](#tail_max_bytes), [`TAIL_SEEK_END`](#tail_seek_end)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_tail_c__tail_file(["tail_file"])
    n_progs_src_tail_c__fclose(["fclose"])
    n_progs_src_tail_c__fopen(["fopen"])
    n_progs_src_tail_c__fread(["fread"])
    n_progs_src_tail_c__free(["free"])
    n_progs_src_tail_c__fseek(["fseek"])
    n_progs_src_tail_c__ftell(["ftell"])
    n_progs_src_tail_c__printf(["printf"])
    n_progs_src_tail_c__putchar(["putchar"])
    n_progs_src_tail_c__read(["read"])
    n_progs_src_tail_c__rewind(["rewind"])
    n_progs_src_tail_c__main(["main"])
    n_progs_src_tail_c__strcmp(["strcmp"])
    n_progs_src_tail_c__tail_parse(["tail_parse"])
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__fclose
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__fopen
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__fread
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__free
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__fseek
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__ftell
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__printf
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__putchar
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__read
    n_progs_src_tail_c__tail_file --> n_progs_src_tail_c__rewind
    n_progs_src_tail_c__main --> n_progs_src_tail_c__printf
    n_progs_src_tail_c__main --> n_progs_src_tail_c__strcmp
    n_progs_src_tail_c__main --> n_progs_src_tail_c__tail_file
    n_progs_src_tail_c__main --> n_progs_src_tail_c__tail_parse
```

## Functions

<a id="lines"></a>

### `lines`

`function` | [progs/src/tail.c:2](../../progs/src/tail.c#L2)

```c
* Prints the last N lines (default 10) of each file. The file is read whole * into a heap buffer bounded by TAIL_MAX_BYTES (a larger file is rejected * rather than silently truncated), the newlines ar
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `default` |  |  |  |

**Returns:** `* Prints the last N`

---

<a id="free"></a>

### `free`

`function` | [progs/src/tail.c:9](../../progs/src/tail.c#L9)

```c
void free();
```

*Called by:* [`tail_file`](#tail_file)

---

<a id="printf"></a>

### `printf`

`function` | [progs/src/tail.c:10](../../progs/src/tail.c#L10)

```c
int printf();
```

**Returns:** `int`

*Called by:* [`main`](#main), [`tail_file`](#tail_file)

---

<a id="strcmp"></a>

### `strcmp`

`function` | [progs/src/tail.c:11](../../progs/src/tail.c#L11)

```c
int strcmp();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="putchar"></a>

### `putchar`

`function` | [progs/src/tail.c:12](../../progs/src/tail.c#L12)

```c
int putchar();
```

**Returns:** `int`

*Called by:* [`tail_file`](#tail_file)

---

<a id="fopen"></a>

### `fopen`

`function` | [progs/src/tail.c:13](../../progs/src/tail.c#L13)

```c
void *fopen();
```

**Returns:** `void *`

*Called by:* [`tail_file`](#tail_file)

---

<a id="fclose"></a>

### `fclose`

`function` | [progs/src/tail.c:14](../../progs/src/tail.c#L14)

```c
int fclose();
```

**Returns:** `int`

*Called by:* [`tail_file`](#tail_file)

---

<a id="fread"></a>

### `fread`

`function` | [progs/src/tail.c:15](../../progs/src/tail.c#L15)

```c
int fread();
```

**Returns:** `int`

*Called by:* [`tail_file`](#tail_file)

---

<a id="read"></a>

### `read`

`function` | [progs/src/tail.c:16](../../progs/src/tail.c#L16)

```c
int read();
```

**Returns:** `int`

*Called by:* [`tail_file`](#tail_file)

---

<a id="fseek"></a>

### `fseek`

`function` | [progs/src/tail.c:17](../../progs/src/tail.c#L17)

```c
int fseek();
```

**Returns:** `int`

*Called by:* [`tail_file`](#tail_file)

---

<a id="ftell"></a>

### `ftell`

`function` | [progs/src/tail.c:18](../../progs/src/tail.c#L18)

```c
int ftell();
```

**Returns:** `int`

*Called by:* [`tail_file`](#tail_file)

---

<a id="rewind"></a>

### `rewind`

`function` | [progs/src/tail.c:19](../../progs/src/tail.c#L19)

```c
void rewind();
```

*Called by:* [`tail_file`](#tail_file)

---

<a id="tail_parse"></a>

### `tail_parse`

`function` | [progs/src/tail.c:27](../../progs/src/tail.c#L27)

```c
int tail_parse(char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="tail_file"></a>

### `tail_file`

`function` | [progs/src/tail.c:40](../../progs/src/tail.c#L40)

```c
int tail_file(char *name, int limit, int use_stdin)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `limit` | `int` |  |  |
| `use_stdin` | `int` |  |  |

**Returns:** `int`

*Calls:* [`fclose`](#fclose), [`fopen`](#fopen), [`fread`](#fread), [`free`](#free), [`fseek`](#fseek), [`ftell`](#ftell), [`printf`](#printf), [`putchar`](#putchar), [`read`](#read), [`rewind`](#rewind)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/tail.c:111](../../progs/src/tail.c#L111)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`printf`](#printf), [`strcmp`](#strcmp), [`tail_file`](#tail_file), [`tail_parse`](#tail_parse)

---

## Macros

<a id="tail_default_lines"></a>

### `TAIL_DEFAULT_LINES`

`macro` | [progs/src/tail.c:21](../../progs/src/tail.c#L21)

```c
#define TAIL_DEFAULT_LINES
```

---

<a id="tail_fail"></a>

### `TAIL_FAIL`

`macro` | [progs/src/tail.c:22](../../progs/src/tail.c#L22)

```c
#define TAIL_FAIL
```

---

<a id="tail_max_lines"></a>

### `TAIL_MAX_LINES`

`macro` | [progs/src/tail.c:23](../../progs/src/tail.c#L23)

```c
#define TAIL_MAX_LINES
```

---

<a id="tail_max_bytes"></a>

### `TAIL_MAX_BYTES`

`macro` | [progs/src/tail.c:24](../../progs/src/tail.c#L24)

```c
#define TAIL_MAX_BYTES
```

---

<a id="tail_seek_end"></a>

### `TAIL_SEEK_END`

`macro` | [progs/src/tail.c:25](../../progs/src/tail.c#L25)

```c
#define TAIL_SEEK_END
```

---

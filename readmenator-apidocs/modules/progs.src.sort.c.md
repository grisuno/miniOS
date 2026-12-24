# `progs/src/sort.c`

> Source: [progs/src/sort.c:1](../../progs/src/sort.c#L1) | language `c` | coverage 11.1% | [API index](../index.md)

sort.c - command path sort: sort [-r] [-u] [-n] [file...]

## Contents

- **Functions:** [`printf`](#printf), [`strcmp`](#strcmp), [`fopen`](#fopen), [`fclose`](#fclose), [`fread`](#fread), [`read`](#read), [`putchar`](#putchar), [`malloc`](#malloc), [`free`](#free), [`sort_num`](#sort_num), [`sort_cmp`](#sort_cmp), [`sort_load`](#sort_load), [`main`](#main)
- **Macros:** [`SORT_MAX_BYTES`](#sort_max_bytes), [`SORT_MAX_LINES`](#sort_max_lines), [`SORT_CHUNK`](#sort_chunk), [`SORT_FAIL`](#sort_fail)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_sort_c__sort_cmp(["sort_cmp"])
    n_progs_src_sort_c__sort_num(["sort_num"])
    n_progs_src_sort_c__strcmp(["strcmp"])
    n_progs_src_sort_c__sort_load(["sort_load"])
    n_progs_src_sort_c__fclose(["fclose"])
    n_progs_src_sort_c__fopen(["fopen"])
    n_progs_src_sort_c__fread(["fread"])
    n_progs_src_sort_c__printf(["printf"])
    n_progs_src_sort_c__read(["read"])
    n_progs_src_sort_c__main(["main"])
    n_progs_src_sort_c__malloc(["malloc"])
    n_progs_src_sort_c__putchar(["putchar"])
    n_progs_src_sort_c__sort_cmp --> n_progs_src_sort_c__sort_num
    n_progs_src_sort_c__sort_cmp --> n_progs_src_sort_c__strcmp
    n_progs_src_sort_c__sort_load --> n_progs_src_sort_c__fclose
    n_progs_src_sort_c__sort_load --> n_progs_src_sort_c__fopen
    n_progs_src_sort_c__sort_load --> n_progs_src_sort_c__fread
    n_progs_src_sort_c__sort_load --> n_progs_src_sort_c__printf
    n_progs_src_sort_c__sort_load --> n_progs_src_sort_c__read
    n_progs_src_sort_c__main --> n_progs_src_sort_c__malloc
    n_progs_src_sort_c__main --> n_progs_src_sort_c__printf
    n_progs_src_sort_c__main --> n_progs_src_sort_c__putchar
    n_progs_src_sort_c__main --> n_progs_src_sort_c__sort_cmp
    n_progs_src_sort_c__main --> n_progs_src_sort_c__sort_load
    n_progs_src_sort_c__main --> n_progs_src_sort_c__strcmp
```

## Functions

<a id="printf"></a>

### `printf`

`function` | [progs/src/sort.c:8](../../progs/src/sort.c#L8)

```c
int printf();
```

**Returns:** `int`

*Called by:* [`main`](#main), [`sort_load`](#sort_load)

---

<a id="strcmp"></a>

### `strcmp`

`function` | [progs/src/sort.c:9](../../progs/src/sort.c#L9)

```c
int strcmp();
```

**Returns:** `int`

*Called by:* [`main`](#main), [`sort_cmp`](#sort_cmp)

---

<a id="fopen"></a>

### `fopen`

`function` | [progs/src/sort.c:10](../../progs/src/sort.c#L10)

```c
void *fopen();
```

**Returns:** `void *`

*Called by:* [`sort_load`](#sort_load)

---

<a id="fclose"></a>

### `fclose`

`function` | [progs/src/sort.c:11](../../progs/src/sort.c#L11)

```c
int fclose();
```

**Returns:** `int`

*Called by:* [`sort_load`](#sort_load)

---

<a id="fread"></a>

### `fread`

`function` | [progs/src/sort.c:12](../../progs/src/sort.c#L12)

```c
int fread();
```

**Returns:** `int`

*Called by:* [`sort_load`](#sort_load)

---

<a id="read"></a>

### `read`

`function` | [progs/src/sort.c:13](../../progs/src/sort.c#L13)

```c
int read();
```

**Returns:** `int`

*Called by:* [`sort_load`](#sort_load)

---

<a id="putchar"></a>

### `putchar`

`function` | [progs/src/sort.c:14](../../progs/src/sort.c#L14)

```c
int putchar();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="malloc"></a>

### `malloc`

`function` | [progs/src/sort.c:15](../../progs/src/sort.c#L15)

```c
void *malloc();
```

/** Docstring: Allocator names vendored code redirects to the kernel heap. ifndef ARM64_LIBC_STDLIB_H define ARM64_LIBC_STDLIB_H include <stddef.h>

**Returns:** `void *`

> **Inherited:** Documentation from [`malloc`](#malloc) (arch/arm64/libc/stdlib.h:5).

*Called by:* [`main`](#main)

---

<a id="free"></a>

### `free`

`function` | [progs/src/sort.c:16](../../progs/src/sort.c#L16)

```c
void free();
```

---

<a id="sort_num"></a>

### `sort_num`

`function` | [progs/src/sort.c:23](../../progs/src/sort.c#L23)

```c
int sort_num(char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`sort_cmp`](#sort_cmp)

---

<a id="sort_cmp"></a>

### `sort_cmp`

`function` | [progs/src/sort.c:36](../../progs/src/sort.c#L36)

```c
int sort_cmp(char *a, char *b, int numeric)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |
| `numeric` | `int` |  |  |

**Returns:** `int`

*Calls:* [`sort_num`](#sort_num), [`strcmp`](#strcmp)

*Called by:* [`main`](#main)

---

<a id="sort_load"></a>

### `sort_load`

`function` | [progs/src/sort.c:45](../../progs/src/sort.c#L45)

```c
int sort_load(char *name, int use_stdin, char *buf, int used)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `use_stdin` | `int` |  |  |
| `buf` | `char *` |  |  |
| `used` | `int` |  |  |

**Returns:** `int`

*Calls:* [`fclose`](#fclose), [`fopen`](#fopen), [`fread`](#fread), [`printf`](#printf), [`read`](#read)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/sort.c:64](../../progs/src/sort.c#L64)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`malloc`](#malloc), [`printf`](#printf), [`putchar`](#putchar), [`sort_cmp`](#sort_cmp), [`sort_load`](#sort_load), [`strcmp`](#strcmp)

---

## Macros

<a id="sort_max_bytes"></a>

### `SORT_MAX_BYTES`

`macro` | [progs/src/sort.c:18](../../progs/src/sort.c#L18)

```c
#define SORT_MAX_BYTES
```

---

<a id="sort_max_lines"></a>

### `SORT_MAX_LINES`

`macro` | [progs/src/sort.c:19](../../progs/src/sort.c#L19)

```c
#define SORT_MAX_LINES
```

---

<a id="sort_chunk"></a>

### `SORT_CHUNK`

`macro` | [progs/src/sort.c:20](../../progs/src/sort.c#L20)

```c
#define SORT_CHUNK
```

---

<a id="sort_fail"></a>

### `SORT_FAIL`

`macro` | [progs/src/sort.c:21](../../progs/src/sort.c#L21)

```c
#define SORT_FAIL
```

---

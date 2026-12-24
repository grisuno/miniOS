# `progs/src/wc.c`

> Source: [progs/src/wc.c:1](../../progs/src/wc.c#L1) | language `c` | coverage 6.2% | [API index](../index.md)

wc.c - command path line, word and byte counter: wc [-l] [-w] [-c] file...

## Contents

- **Functions:** [`printf`](#printf), [`strcmp`](#strcmp), [`fopen`](#fopen), [`fclose`](#fclose), [`fread`](#fread), [`read`](#read), [`wc_is_space`](#wc_is_space), [`wc_flag`](#wc_flag), [`wc_print`](#wc_print), [`main`](#main)
- **Macros:** [`WC_BUF_SIZE`](#wc_buf_size), [`WC_FAIL`](#wc_fail), [`WC_FLAG_LINES`](#wc_flag_lines), [`WC_FLAG_WORDS`](#wc_flag_words), [`WC_FLAG_BYTES`](#wc_flag_bytes)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_wc_c__wc_flag(["wc_flag"])
    n_progs_src_wc_c__strcmp(["strcmp"])
    n_progs_src_wc_c__wc_print(["wc_print"])
    n_progs_src_wc_c__printf(["printf"])
    n_progs_src_wc_c__main(["main"])
    n_progs_src_wc_c__fclose(["fclose"])
    n_progs_src_wc_c__fopen(["fopen"])
    n_progs_src_wc_c__fread(["fread"])
    n_progs_src_wc_c__read(["read"])
    n_progs_src_wc_c__wc_is_space(["wc_is_space"])
    n_progs_src_wc_c__wc_flag --> n_progs_src_wc_c__strcmp
    n_progs_src_wc_c__wc_print --> n_progs_src_wc_c__printf
    n_progs_src_wc_c__main --> n_progs_src_wc_c__fclose
    n_progs_src_wc_c__main --> n_progs_src_wc_c__fopen
    n_progs_src_wc_c__main --> n_progs_src_wc_c__fread
    n_progs_src_wc_c__main --> n_progs_src_wc_c__printf
    n_progs_src_wc_c__main --> n_progs_src_wc_c__read
    n_progs_src_wc_c__main --> n_progs_src_wc_c__wc_flag
    n_progs_src_wc_c__main --> n_progs_src_wc_c__wc_is_space
    n_progs_src_wc_c__main --> n_progs_src_wc_c__wc_print
```

## Functions

<a id="printf"></a>

### `printf`

`function` | [progs/src/wc.c:6](../../progs/src/wc.c#L6)

```c
int printf();
```

**Returns:** `int`

*Called by:* [`main`](#main), [`wc_print`](#wc_print)

---

<a id="strcmp"></a>

### `strcmp`

`function` | [progs/src/wc.c:7](../../progs/src/wc.c#L7)

```c
int strcmp();
```

**Returns:** `int`

*Called by:* [`wc_flag`](#wc_flag)

---

<a id="fopen"></a>

### `fopen`

`function` | [progs/src/wc.c:8](../../progs/src/wc.c#L8)

```c
void *fopen();
```

**Returns:** `void *`

*Called by:* [`main`](#main)

---

<a id="fclose"></a>

### `fclose`

`function` | [progs/src/wc.c:9](../../progs/src/wc.c#L9)

```c
int fclose();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="fread"></a>

### `fread`

`function` | [progs/src/wc.c:10](../../progs/src/wc.c#L10)

```c
int fread();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="read"></a>

### `read`

`function` | [progs/src/wc.c:11](../../progs/src/wc.c#L11)

```c
int read();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="wc_is_space"></a>

### `wc_is_space`

`function` | [progs/src/wc.c:19](../../progs/src/wc.c#L19)

```c
int wc_is_space(int c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `int` |  |  |

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="wc_flag"></a>

### `wc_flag`

`function` | [progs/src/wc.c:23](../../progs/src/wc.c#L23)

```c
int wc_flag(char *arg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `arg` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`strcmp`](#strcmp)

*Called by:* [`main`](#main)

---

<a id="wc_print"></a>

### `wc_print`

`function` | [progs/src/wc.c:30](../../progs/src/wc.c#L30)

```c
void wc_print(int flags, int lines, int words, int bytes, char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flags` | `int` |  |  |
| `lines` | `int` |  |  |
| `words` | `int` |  |  |
| `bytes` | `int` |  |  |
| `name` | `char *` |  |  |

*Calls:* [`printf`](#printf)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/wc.c:37](../../progs/src/wc.c#L37)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`fclose`](#fclose), [`fopen`](#fopen), [`fread`](#fread), [`printf`](#printf), [`read`](#read), [`wc_flag`](#wc_flag), [`wc_is_space`](#wc_is_space), [`wc_print`](#wc_print)

---

## Macros

<a id="wc_buf_size"></a>

### `WC_BUF_SIZE`

`macro` | [progs/src/wc.c:13](../../progs/src/wc.c#L13)

```c
#define WC_BUF_SIZE
```

---

<a id="wc_fail"></a>

### `WC_FAIL`

`macro` | [progs/src/wc.c:14](../../progs/src/wc.c#L14)

```c
#define WC_FAIL
```

---

<a id="wc_flag_lines"></a>

### `WC_FLAG_LINES`

`macro` | [progs/src/wc.c:15](../../progs/src/wc.c#L15)

```c
#define WC_FLAG_LINES
```

---

<a id="wc_flag_words"></a>

### `WC_FLAG_WORDS`

`macro` | [progs/src/wc.c:16](../../progs/src/wc.c#L16)

```c
#define WC_FLAG_WORDS
```

---

<a id="wc_flag_bytes"></a>

### `WC_FLAG_BYTES`

`macro` | [progs/src/wc.c:17](../../progs/src/wc.c#L17)

```c
#define WC_FLAG_BYTES
```

---

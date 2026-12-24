# `progs/src/grep.c`

> Source: [progs/src/grep.c:1](../../progs/src/grep.c#L1) | language `c` | coverage 4.5% | [API index](../index.md)

grep.c - command path fixed-string search: grep [-n] [-c] [-v] [-i] pat file...

## Contents

- **Functions:** [`substring`](#substring), [`strcmp`](#strcmp), [`strlen`](#strlen), [`fopen`](#fopen), [`fclose`](#fclose), [`fread`](#fread), [`read`](#read), [`grep_lower`](#grep_lower), [`grep_contains`](#grep_contains), [`grep_line`](#grep_line), [`main`](#main)
- **Macros:** [`GREP_LINE_MAX`](#grep_line_max), [`GREP_CHUNK`](#grep_chunk), [`GREP_OPT_N`](#grep_opt_n), [`GREP_OPT_C`](#grep_opt_c), [`GREP_OPT_V`](#grep_opt_v), [`GREP_OPT_I`](#grep_opt_i), [`GREP_MATCH`](#grep_match), [`GREP_NOMATCH`](#grep_nomatch), [`GREP_ERROR`](#grep_error), [`GREP_CASE_GAP`](#grep_case_gap)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_grep_c__grep_contains(["grep_contains"])
    n_progs_src_grep_c__grep_lower(["grep_lower"])
    n_progs_src_grep_c__strlen(["strlen"])
    n_progs_src_grep_c__grep_line(["grep_line"])
    n_progs_src_grep_c__main(["main"])
    n_progs_src_grep_c__fclose(["fclose"])
    n_progs_src_grep_c__fopen(["fopen"])
    n_progs_src_grep_c__fread(["fread"])
    n_progs_src_grep_c__read(["read"])
    n_progs_src_grep_c__grep_contains --> n_progs_src_grep_c__grep_lower
    n_progs_src_grep_c__grep_contains --> n_progs_src_grep_c__strlen
    n_progs_src_grep_c__grep_line --> n_progs_src_grep_c__grep_contains
    n_progs_src_grep_c__main --> n_progs_src_grep_c__fclose
    n_progs_src_grep_c__main --> n_progs_src_grep_c__fopen
    n_progs_src_grep_c__main --> n_progs_src_grep_c__fread
    n_progs_src_grep_c__main --> n_progs_src_grep_c__grep_line
    n_progs_src_grep_c__main --> n_progs_src_grep_c__read
```

## Functions

<a id="substring"></a>

### `substring`

`function` | [progs/src/grep.c:2](../../progs/src/grep.c#L2)

```c
* Prints each line containing the pattern as a plain substring (no regular * expressions). -n prefixes line numbers, -c prints only the match count, * -v selects the lines that do not match, -i ignore
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `expressions` | `no regular *` |  |  |

**Returns:** `* Prints each line containing the pattern as a plain`

---

<a id="strcmp"></a>

### `strcmp`

`function` | [progs/src/grep.c:11](../../progs/src/grep.c#L11)

```c
int strcmp();
```

**Returns:** `int`

---

<a id="strlen"></a>

### `strlen`

`function` | [progs/src/grep.c:12](../../progs/src/grep.c#L12)

```c
int strlen();
```

**Returns:** `int`

*Called by:* [`grep_contains`](#grep_contains)

---

<a id="fopen"></a>

### `fopen`

`function` | [progs/src/grep.c:13](../../progs/src/grep.c#L13)

```c
void *fopen();
```

**Returns:** `void *`

*Called by:* [`main`](#main)

---

<a id="fclose"></a>

### `fclose`

`function` | [progs/src/grep.c:14](../../progs/src/grep.c#L14)

```c
int fclose();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="fread"></a>

### `fread`

`function` | [progs/src/grep.c:15](../../progs/src/grep.c#L15)

```c
int fread();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="read"></a>

### `read`

`function` | [progs/src/grep.c:16](../../progs/src/grep.c#L16)

```c
int read();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="grep_lower"></a>

### `grep_lower`

`function` | [progs/src/grep.c:29](../../progs/src/grep.c#L29)

```c
int grep_lower(int c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `int` |  |  |

**Returns:** `int`

*Called by:* [`grep_contains`](#grep_contains)

---

<a id="grep_contains"></a>

### `grep_contains`

`function` | [progs/src/grep.c:34](../../progs/src/grep.c#L34)

```c
int grep_contains(char *line, char *pat, int fold)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `pat` | `char *` |  |  |
| `fold` | `int` |  |  |

**Returns:** `int`

*Calls:* [`grep_lower`](#grep_lower), [`strlen`](#strlen)

*Called by:* [`grep_line`](#grep_line)

---

<a id="grep_line"></a>

### `grep_line`

`function` | [progs/src/grep.c:55](../../progs/src/grep.c#L55)

```c
int grep_line(char *line, char *pat, int flags, char *name, int number, int multi)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `pat` | `char *` |  |  |
| `flags` | `int` |  |  |
| `name` | `char *` |  |  |
| `number` | `int` |  |  |
| `multi` | `int` |  |  |

**Returns:** `int`

*Calls:* [`grep_contains`](#grep_contains)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/grep.c:66](../../progs/src/grep.c#L66)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`fclose`](#fclose), [`fopen`](#fopen), [`fread`](#fread), [`grep_line`](#grep_line), [`read`](#read)

---

## Macros

<a id="grep_line_max"></a>

### `GREP_LINE_MAX`

`macro` | [progs/src/grep.c:18](../../progs/src/grep.c#L18)

```c
#define GREP_LINE_MAX
```

---

<a id="grep_chunk"></a>

### `GREP_CHUNK`

`macro` | [progs/src/grep.c:19](../../progs/src/grep.c#L19)

```c
#define GREP_CHUNK
```

---

<a id="grep_opt_n"></a>

### `GREP_OPT_N`

`macro` | [progs/src/grep.c:20](../../progs/src/grep.c#L20)

```c
#define GREP_OPT_N
```

---

<a id="grep_opt_c"></a>

### `GREP_OPT_C`

`macro` | [progs/src/grep.c:21](../../progs/src/grep.c#L21)

```c
#define GREP_OPT_C
```

---

<a id="grep_opt_v"></a>

### `GREP_OPT_V`

`macro` | [progs/src/grep.c:22](../../progs/src/grep.c#L22)

```c
#define GREP_OPT_V
```

---

<a id="grep_opt_i"></a>

### `GREP_OPT_I`

`macro` | [progs/src/grep.c:23](../../progs/src/grep.c#L23)

```c
#define GREP_OPT_I
```

---

<a id="grep_match"></a>

### `GREP_MATCH`

`macro` | [progs/src/grep.c:24](../../progs/src/grep.c#L24)

```c
#define GREP_MATCH
```

---

<a id="grep_nomatch"></a>

### `GREP_NOMATCH`

`macro` | [progs/src/grep.c:25](../../progs/src/grep.c#L25)

```c
#define GREP_NOMATCH
```

---

<a id="grep_error"></a>

### `GREP_ERROR`

`macro` | [progs/src/grep.c:26](../../progs/src/grep.c#L26)

```c
#define GREP_ERROR
```

---

<a id="grep_case_gap"></a>

### `GREP_CASE_GAP`

`macro` | [progs/src/grep.c:27](../../progs/src/grep.c#L27)

```c
#define GREP_CASE_GAP
```

---

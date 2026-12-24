# `progs/src/tee.c`

> Source: [progs/src/tee.c:1](../../progs/src/tee.c#L1) | language `c` | coverage 9.1% | [API index](../index.md)

tee.c - command path tee: tee [-a] file...

## Contents

- **Functions:** [`printf`](#printf), [`fopen`](#fopen), [`fclose`](#fclose), [`fwrite`](#fwrite), [`read`](#read), [`putchar`](#putchar), [`main`](#main)
- **Macros:** [`TEE_CHUNK`](#tee_chunk), [`TEE_MAX_FILES`](#tee_max_files), [`TEE_FAIL`](#tee_fail)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_tee_c__main(["main"])
    n_progs_src_tee_c__fclose(["fclose"])
    n_progs_src_tee_c__fopen(["fopen"])
    n_progs_src_tee_c__fwrite(["fwrite"])
    n_progs_src_tee_c__printf(["printf"])
    n_progs_src_tee_c__putchar(["putchar"])
    n_progs_src_tee_c__read(["read"])
    n_progs_src_tee_c__main --> n_progs_src_tee_c__fclose
    n_progs_src_tee_c__main --> n_progs_src_tee_c__fopen
    n_progs_src_tee_c__main --> n_progs_src_tee_c__fwrite
    n_progs_src_tee_c__main --> n_progs_src_tee_c__printf
    n_progs_src_tee_c__main --> n_progs_src_tee_c__putchar
    n_progs_src_tee_c__main --> n_progs_src_tee_c__read
```

## Functions

<a id="printf"></a>

### `printf`

`function` | [progs/src/tee.c:7](../../progs/src/tee.c#L7)

```c
int printf();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="fopen"></a>

### `fopen`

`function` | [progs/src/tee.c:8](../../progs/src/tee.c#L8)

```c
void *fopen();
```

**Returns:** `void *`

*Called by:* [`main`](#main)

---

<a id="fclose"></a>

### `fclose`

`function` | [progs/src/tee.c:9](../../progs/src/tee.c#L9)

```c
int fclose();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="fwrite"></a>

### `fwrite`

`function` | [progs/src/tee.c:10](../../progs/src/tee.c#L10)

```c
int fwrite();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="read"></a>

### `read`

`function` | [progs/src/tee.c:11](../../progs/src/tee.c#L11)

```c
int read();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="putchar"></a>

### `putchar`

`function` | [progs/src/tee.c:12](../../progs/src/tee.c#L12)

```c
int putchar();
```

**Returns:** `int`

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [progs/src/tee.c:18](../../progs/src/tee.c#L18)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`fclose`](#fclose), [`fopen`](#fopen), [`fwrite`](#fwrite), [`printf`](#printf), [`putchar`](#putchar), [`read`](#read)

---

## Macros

<a id="tee_chunk"></a>

### `TEE_CHUNK`

`macro` | [progs/src/tee.c:14](../../progs/src/tee.c#L14)

```c
#define TEE_CHUNK
```

---

<a id="tee_max_files"></a>

### `TEE_MAX_FILES`

`macro` | [progs/src/tee.c:15](../../progs/src/tee.c#L15)

```c
#define TEE_MAX_FILES
```

---

<a id="tee_fail"></a>

### `TEE_FAIL`

`macro` | [progs/src/tee.c:16](../../progs/src/tee.c#L16)

```c
#define TEE_FAIL
```

---

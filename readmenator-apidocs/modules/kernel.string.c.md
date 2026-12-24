# `kernel/string.c`

> Source: [kernel/string.c:1](../../kernel/string.c#L1) | language `c` | coverage 27.3% | [API index](../index.md)

string.c -- Kernel string and memory functions.

## Contents

- **Functions:** [`kstrlen`](#kstrlen), [`kstrcpy`](#kstrcpy), [`kstrncpy`](#kstrncpy), [`kstrncat`](#kstrncat), [`kstrcmp`](#kstrcmp), [`kstrncmp`](#kstrncmp), [`kstrchr`](#kstrchr), [`kstrstr`](#kstrstr), [`kmemcpy`](#kmemcpy), [`kmemset`](#kmemset), [`kmemcmp`](#kmemcmp), [`kmemmove`](#kmemmove), [`memcpy`](#memcpy), [`memmove`](#memmove), [`memset`](#memset), [`memcmp`](#memcmp), [`katol`](#katol)
- **Macros:** [`NO_LOOP_IDIOM`](#no_loop_idiom), [`NO_LOOP_IDIOM`](#no_loop_idiom), [`BULK_MIN`](#bulk_min), [`BYTE_LANES`](#byte_lanes)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_string_c__kstrstr(["kstrstr"])
    n_kernel_string_c__kstrlen(["kstrlen"])
    n_kernel_string_c__kstrncmp(["kstrncmp"])
    n_kernel_string_c__memcpy(["memcpy"])
    n_kernel_string_c__kmemcpy(["kmemcpy"])
    n_kernel_string_c__memmove(["memmove"])
    n_kernel_string_c__kmemmove(["kmemmove"])
    n_kernel_string_c__memset(["memset"])
    n_kernel_string_c__kmemset(["kmemset"])
    n_kernel_string_c__memcmp(["memcmp"])
    n_kernel_string_c__kmemcmp(["kmemcmp"])
    n_kernel_string_c__kstrstr --> n_kernel_string_c__kstrlen
    n_kernel_string_c__kstrstr --> n_kernel_string_c__kstrncmp
    n_kernel_string_c__memcpy --> n_kernel_string_c__kmemcpy
    n_kernel_string_c__memmove --> n_kernel_string_c__kmemmove
    n_kernel_string_c__memset --> n_kernel_string_c__kmemset
    n_kernel_string_c__memcmp --> n_kernel_string_c__kmemcmp
```

## Functions

<a id="kstrlen"></a>

### `kstrlen`

`function` | [kernel/string.c:17](../../kernel/string.c#L17)

```c
unsigned long kstrlen(const char *s)
```

========== String functions ==========

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`kstrlen`](#kstrlen) (headers/kernel.h:515).

*Called by:* [`kstrstr`](#kstrstr)

---

<a id="kstrcpy"></a>

### `kstrcpy`

`function` | [kernel/string.c:23](../../kernel/string.c#L23)

```c
char *kstrcpy(char *dst, const char *src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `src` | `char *` |  |  |

**Returns:** `char *`

---

<a id="kstrncpy"></a>

### `kstrncpy`

`function` | [kernel/string.c:29](../../kernel/string.c#L29)

```c
char *kstrncpy(char *dst, const char *src, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `src` | `char *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `char *`

---

<a id="kstrncat"></a>

### `kstrncat`

`function` | [kernel/string.c:35](../../kernel/string.c#L35)

```c
char *kstrncat(char *dst, const char *src, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `src` | `char *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `char *`

---

<a id="kstrcmp"></a>

### `kstrcmp`

`function` | [kernel/string.c:43](../../kernel/string.c#L43)

```c
int kstrcmp(const char *a, const char *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |

**Returns:** `int`

---

<a id="kstrncmp"></a>

### `kstrncmp`

`function` | [kernel/string.c:48](../../kernel/string.c#L48)

```c
int kstrncmp(const char *a, const char *b, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `int`

*Called by:* [`kstrstr`](#kstrstr)

---

<a id="kstrchr"></a>

### `kstrchr`

`function` | [kernel/string.c:53](../../kernel/string.c#L53)

```c
char *kstrchr(const char *s, int c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `c` | `int` |  |  |

**Returns:** `char *`

---

<a id="kstrstr"></a>

### `kstrstr`

`function` | [kernel/string.c:58](../../kernel/string.c#L58)

```c
char *kstrstr(const char *hay, const char *ndl)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hay` | `char *` |  |  |
| `ndl` | `char *` |  |  |

**Returns:** `char *`

*Calls:* [`kstrlen`](#kstrlen), [`kstrncmp`](#kstrncmp)

---

<a id="kmemcpy"></a>

### `kmemcpy`

`function` | [kernel/string.c:84](../../kernel/string.c#L84)

```c
NO_LOOP_IDIOM void *kmemcpy(void *dst, const void *src, unsigned long n)
```

Docstring: Byte copy.

Immune to loop-idiom recognition, which would turn the loop back into a call to memcpy and recurse through the wrappers below.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `NO_LOOP_IDIOM void *`

*Called by:* [`memcpy`](#memcpy)

---

<a id="kmemset"></a>

### `kmemset`

`function` | [kernel/string.c:95](../../kernel/string.c#L95)

```c
NO_LOOP_IDIOM void *kmemset(void *dst, int c, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `c` | `int` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `NO_LOOP_IDIOM void *`

*Called by:* [`memset`](#memset)

---

<a id="kmemcmp"></a>

### `kmemcmp`

`function` | [kernel/string.c:105](../../kernel/string.c#L105)

```c
int kmemcmp(const void *a, const void *b, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `void *` |  |  |
| `b` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `int`

*Called by:* [`memcmp`](#memcmp)

---

<a id="kmemmove"></a>

### `kmemmove`

`function` | [kernel/string.c:111](../../kernel/string.c#L111)

```c
NO_LOOP_IDIOM void *kmemmove(void *dst, const void *src, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `NO_LOOP_IDIOM void *`

*Called by:* [`memmove`](#memmove)

---

<a id="memcpy"></a>

### `memcpy`

`function` | [kernel/string.c:123](../../kernel/string.c#L123)

```c
void *memcpy(void *dst, const void *src, unsigned long n)
```

Docstring: ISO C entry points the compiler itself emits calls to for struct copies and large initializers, even under -ffreestanding.

Thin wrappers over the kernel primitives so the link never depends on the optimizer inlining them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `void *`

*Calls:* [`kmemcpy`](#kmemcpy)

---

<a id="memmove"></a>

### `memmove`

`function` | [kernel/string.c:127](../../kernel/string.c#L127)

```c
void *memmove(void *dst, const void *src, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `void *`

*Calls:* [`kmemmove`](#kmemmove)

---

<a id="memset"></a>

### `memset`

`function` | [kernel/string.c:131](../../kernel/string.c#L131)

```c
void *memset(void *dst, int c, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `c` | `int` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `void *`

*Calls:* [`kmemset`](#kmemset)

---

<a id="memcmp"></a>

### `memcmp`

`function` | [kernel/string.c:135](../../kernel/string.c#L135)

```c
int memcmp(const void *a, const void *b, unsigned long n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `void *` |  |  |
| `b` | `void *` |  |  |
| `n` | `unsigned long` |  |  |

**Returns:** `int`

*Calls:* [`kmemcmp`](#kmemcmp)

---

<a id="katol"></a>

### `katol`

`function` | [kernel/string.c:139](../../kernel/string.c#L139)

```c
long katol(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `long`

---

## Macros

<a id="no_loop_idiom"></a>

### `NO_LOOP_IDIOM`

`macro` | [kernel/string.c:69](../../kernel/string.c#L69)

```c
#define NO_LOOP_IDIOM
```

---

<a id="no_loop_idiom"></a>

### `NO_LOOP_IDIOM`

`macro` | [kernel/string.c:71](../../kernel/string.c#L71)

```c
#define NO_LOOP_IDIOM
```

---

<a id="bulk_min"></a>

### `BULK_MIN`

`macro` | [kernel/string.c:77](../../kernel/string.c#L77)

```c
#define BULK_MIN
```

Docstring: Size from which a copy or fill goes through the architecture's bulk primitive; below it the start-up cost of the string engine loses to the plain loop.

---

<a id="byte_lanes"></a>

### `BYTE_LANES`

`macro` | [kernel/string.c:79](../../kernel/string.c#L79)

```c
#define BYTE_LANES
```

Docstring: One in every byte: multiplying spreads a byte over a quadword.

---

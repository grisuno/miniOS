# `headers/cred.h`

> Source: [headers/cred.h:1](../../headers/cred.h#L1) | language `h` | coverage 4.8% | [API index](../index.md)

Docstring: cred.h -- Unix credentials and their transition rules.

## Contents

- **Structs:** [`cred_t`](#cred_t)
- **Functions:** [`cred_root`](#cred_root), [`cred_is_root`](#cred_is_root), [`cred_setuid`](#cred_setuid), [`cred_setgid`](#cred_setgid), [`cred_setreuid`](#cred_setreuid), [`cred_setregid`](#cred_setregid), [`cred_setresuid`](#cred_setresuid), [`cred_setresgid`](#cred_setresgid), [`cred_setfsuid`](#cred_setfsuid), [`cred_setfsgid`](#cred_setfsgid), [`cred_setgroups`](#cred_setgroups), [`cred_in_group`](#cred_in_group), [`cred_apply`](#cred_apply), [`cred_exec`](#cred_exec)
- **Macros:** [`CRED_ROOT`](#cred_root), [`CRED_ID_NONE`](#cred_id_none), [`CRED_EPERM`](#cred_eperm), [`CRED_EINVAL`](#cred_einval), [`CRED_NGROUPS_MAX`](#cred_ngroups_max)

## Structs

<a id="cred_t"></a>

### `cred_t`

`struct` | [headers/cred.h:20](../../headers/cred.h#L20)

```c
typedef struct
```

---

## Functions

<a id="cred_root"></a>

### `cred_root`

`function` | [headers/cred.h:44](../../headers/cred.h#L44)

```c
void cred_root(cred_t *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |

---

<a id="cred_is_root"></a>

### `cred_is_root`

`function` | [headers/cred.h:45](../../headers/cred.h#L45)

```c
int cred_is_root(const cred_t *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |

**Returns:** `int`

---

<a id="cred_setuid"></a>

### `cred_setuid`

`function` | [headers/cred.h:46](../../headers/cred.h#L46)

```c
int cred_setuid(cred_t *c, uint32_t uid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="cred_setgid"></a>

### `cred_setgid`

`function` | [headers/cred.h:47](../../headers/cred.h#L47)

```c
int cred_setgid(cred_t *c, uint32_t gid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `gid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="cred_setreuid"></a>

### `cred_setreuid`

`function` | [headers/cred.h:48](../../headers/cred.h#L48)

```c
int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `ruid` | `uint32_t` |  |  |
| `euid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="cred_setregid"></a>

### `cred_setregid`

`function` | [headers/cred.h:49](../../headers/cred.h#L49)

```c
int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `rgid` | `uint32_t` |  |  |
| `egid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="cred_setresuid"></a>

### `cred_setresuid`

`function` | [headers/cred.h:50](../../headers/cred.h#L50)

```c
int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `ruid` | `uint32_t` |  |  |
| `euid` | `uint32_t` |  |  |
| `suid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="cred_setresgid"></a>

### `cred_setresgid`

`function` | [headers/cred.h:51](../../headers/cred.h#L51)

```c
int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `rgid` | `uint32_t` |  |  |
| `egid` | `uint32_t` |  |  |
| `sgid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="cred_setfsuid"></a>

### `cred_setfsuid`

`function` | [headers/cred.h:52](../../headers/cred.h#L52)

```c
uint32_t cred_setfsuid(cred_t *c, uint32_t uid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `uint32_t`

---

<a id="cred_setfsgid"></a>

### `cred_setfsgid`

`function` | [headers/cred.h:53](../../headers/cred.h#L53)

```c
uint32_t cred_setfsgid(cred_t *c, uint32_t gid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `gid` | `uint32_t` |  |  |

**Returns:** `uint32_t`

---

<a id="cred_setgroups"></a>

### `cred_setgroups`

`function` | [headers/cred.h:54](../../headers/cred.h#L54)

```c
int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `n` | `uint32_t` |  |  |
| `list` | `uint32_t *` |  |  |

**Returns:** `int`

---

<a id="cred_in_group"></a>

### `cred_in_group`

`function` | [headers/cred.h:55](../../headers/cred.h#L55)

```c
int cred_in_group(const cred_t *c, uint32_t gid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `gid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="cred_apply"></a>

### `cred_apply`

`function` | [headers/cred.h:56](../../headers/cred.h#L56)

```c
int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d, uint32_t *old_id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `op` | `cred_op_t` |  |  |
| `a` | `uint32_t` |  |  |
| `b` | `uint32_t` |  |  |
| `d` | `uint32_t` |  |  |
| `old_id` | `uint32_t *` |  |  |

**Returns:** `int`

---

<a id="cred_exec"></a>

### `cred_exec`

`function` | [headers/cred.h:58](../../headers/cred.h#L58)

```c
void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid, int setuid_bit, int setgid_bit);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `file_uid` | `uint32_t` |  |  |
| `file_gid` | `uint32_t` |  |  |
| `setuid_bit` | `int` |  |  |
| `setgid_bit` | `int` |  |  |

---

## Macros

<a id="cred_root"></a>

### `CRED_ROOT`

`macro` | [headers/cred.h:14](../../headers/cred.h#L14)

```c
#define CRED_ROOT
```

---

<a id="cred_id_none"></a>

### `CRED_ID_NONE`

`macro` | [headers/cred.h:15](../../headers/cred.h#L15)

```c
#define CRED_ID_NONE
```

---

<a id="cred_eperm"></a>

### `CRED_EPERM`

`macro` | [headers/cred.h:16](../../headers/cred.h#L16)

```c
#define CRED_EPERM
```

---

<a id="cred_einval"></a>

### `CRED_EINVAL`

`macro` | [headers/cred.h:17](../../headers/cred.h#L17)

```c
#define CRED_EINVAL
```

---

<a id="cred_ngroups_max"></a>

### `CRED_NGROUPS_MAX`

`macro` | [headers/cred.h:18](../../headers/cred.h#L18)

```c
#define CRED_NGROUPS_MAX
```

---

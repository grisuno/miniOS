# `kernel/cred.c`

> Source: [kernel/cred.c:1](../../kernel/cred.c#L1) | language `c` | coverage 13.3% | [API index](../index.md)

Docstring: cred.c -- Unix credential transitions shared by the syscall

## Contents

- **Functions:** [`cred_root`](#cred_root), [`cred_is_root`](#cred_is_root), [`cred_setgroups`](#cred_setgroups), [`cred_in_group`](#cred_in_group), [`cred_setuid`](#cred_setuid), [`cred_setgid`](#cred_setgid), [`cred_setreuid`](#cred_setreuid), [`cred_setregid`](#cred_setregid), [`cred_setresuid`](#cred_setresuid), [`cred_setresgid`](#cred_setresgid), [`cred_setfsuid`](#cred_setfsuid), [`cred_setfsgid`](#cred_setfsgid), [`cred_apply`](#cred_apply), [`cred_exec`](#cred_exec)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_cred_c__cred_setgroups(["cred_setgroups"])
    n_kernel_cred_c__cred_is_root(["cred_is_root"])
    n_kernel_cred_c__cred_setuid(["cred_setuid"])
    n_kernel_cred_c__cred_setgid(["cred_setgid"])
    n_kernel_cred_c__cred_setreuid(["cred_setreuid"])
    n_kernel_cred_c__cred_setregid(["cred_setregid"])
    n_kernel_cred_c__cred_setresuid(["cred_setresuid"])
    n_kernel_cred_c__cred_setresgid(["cred_setresgid"])
    n_kernel_cred_c__cred_setfsuid(["cred_setfsuid"])
    n_kernel_cred_c__cred_setfsgid(["cred_setfsgid"])
    n_kernel_cred_c__cred_apply(["cred_apply"])
    n_kernel_cred_c__cred_setgroups --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_setuid --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_setgid --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_setreuid --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_setregid --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_setresuid --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_setresgid --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_setfsuid --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_setfsgid --> n_kernel_cred_c__cred_is_root
    n_kernel_cred_c__cred_apply --> n_kernel_cred_c__cred_setfsgid
    n_kernel_cred_c__cred_apply --> n_kernel_cred_c__cred_setfsuid
    n_kernel_cred_c__cred_apply --> n_kernel_cred_c__cred_setgid
    n_kernel_cred_c__cred_apply --> n_kernel_cred_c__cred_setregid
    n_kernel_cred_c__cred_apply --> n_kernel_cred_c__cred_setresgid
    n_kernel_cred_c__cred_apply --> n_kernel_cred_c__cred_setresuid
    n_kernel_cred_c__cred_apply --> n_kernel_cred_c__cred_setreuid
    n_kernel_cred_c__cred_apply --> n_kernel_cred_c__cred_setuid
```

## Functions

<a id="cred_root"></a>

### `cred_root`

`function` | [kernel/cred.c:11](../../kernel/cred.c#L11)

```c
void cred_root(cred_t *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |

---

<a id="cred_is_root"></a>

### `cred_is_root`

`function` | [kernel/cred.c:23](../../kernel/cred.c#L23)

```c
int cred_is_root(const cred_t *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |

**Returns:** `int`

*Called by:* [`cred_setfsgid`](#cred_setfsgid), [`cred_setfsuid`](#cred_setfsuid), [`cred_setgid`](#cred_setgid), [`cred_setgroups`](#cred_setgroups), [`cred_setregid`](#cred_setregid), [`cred_setresgid`](#cred_setresgid), [`cred_setresuid`](#cred_setresuid), [`cred_setreuid`](#cred_setreuid), [`cred_setuid`](#cred_setuid)

---

<a id="cred_setgroups"></a>

### `cred_setgroups`

`function` | [kernel/cred.c:27](../../kernel/cred.c#L27)

```c
int cred_setgroups(cred_t *c, uint32_t n, const uint32_t *list)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `n` | `uint32_t` |  |  |
| `list` | `uint32_t *` |  |  |

**Returns:** `int`

*Calls:* [`cred_is_root`](#cred_is_root)

---

<a id="cred_in_group"></a>

### `cred_in_group`

`function` | [kernel/cred.c:39](../../kernel/cred.c#L39)

```c
int cred_in_group(const cred_t *c, uint32_t gid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `gid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="cred_setuid"></a>

### `cred_setuid`

`function` | [kernel/cred.c:47](../../kernel/cred.c#L47)

```c
int cred_setuid(cred_t *c, uint32_t uid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

*Calls:* [`cred_is_root`](#cred_is_root)

*Called by:* [`cred_apply`](#cred_apply)

---

<a id="cred_setgid"></a>

### `cred_setgid`

`function` | [kernel/cred.c:63](../../kernel/cred.c#L63)

```c
int cred_setgid(cred_t *c, uint32_t gid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `gid` | `uint32_t` |  |  |

**Returns:** `int`

*Calls:* [`cred_is_root`](#cred_is_root)

*Called by:* [`cred_apply`](#cred_apply)

---

<a id="cred_setreuid"></a>

### `cred_setreuid`

`function` | [kernel/cred.c:79](../../kernel/cred.c#L79)

```c
int cred_setreuid(cred_t *c, uint32_t ruid, uint32_t euid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `ruid` | `uint32_t` |  |  |
| `euid` | `uint32_t` |  |  |

**Returns:** `int`

*Calls:* [`cred_is_root`](#cred_is_root)

*Called by:* [`cred_apply`](#cred_apply)

---

<a id="cred_setregid"></a>

### `cred_setregid`

`function` | [kernel/cred.c:92](../../kernel/cred.c#L92)

```c
int cred_setregid(cred_t *c, uint32_t rgid, uint32_t egid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `rgid` | `uint32_t` |  |  |
| `egid` | `uint32_t` |  |  |

**Returns:** `int`

*Calls:* [`cred_is_root`](#cred_is_root)

*Called by:* [`cred_apply`](#cred_apply)

---

<a id="cred_setresuid"></a>

### `cred_setresuid`

`function` | [kernel/cred.c:105](../../kernel/cred.c#L105)

```c
int cred_setresuid(cred_t *c, uint32_t ruid, uint32_t euid, uint32_t suid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `ruid` | `uint32_t` |  |  |
| `euid` | `uint32_t` |  |  |
| `suid` | `uint32_t` |  |  |

**Returns:** `int`

*Calls:* [`cred_is_root`](#cred_is_root)

*Called by:* [`cred_apply`](#cred_apply)

---

<a id="cred_setresgid"></a>

### `cred_setresgid`

`function` | [kernel/cred.c:121](../../kernel/cred.c#L121)

```c
int cred_setresgid(cred_t *c, uint32_t rgid, uint32_t egid, uint32_t sgid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `rgid` | `uint32_t` |  |  |
| `egid` | `uint32_t` |  |  |
| `sgid` | `uint32_t` |  |  |

**Returns:** `int`

*Calls:* [`cred_is_root`](#cred_is_root)

*Called by:* [`cred_apply`](#cred_apply)

---

<a id="cred_setfsuid"></a>

### `cred_setfsuid`

`function` | [kernel/cred.c:137](../../kernel/cred.c#L137)

```c
uint32_t cred_setfsuid(cred_t *c, uint32_t uid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `uint32_t`

*Calls:* [`cred_is_root`](#cred_is_root)

*Called by:* [`cred_apply`](#cred_apply)

---

<a id="cred_setfsgid"></a>

### `cred_setfsgid`

`function` | [kernel/cred.c:144](../../kernel/cred.c#L144)

```c
uint32_t cred_setfsgid(cred_t *c, uint32_t gid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `gid` | `uint32_t` |  |  |

**Returns:** `uint32_t`

*Calls:* [`cred_is_root`](#cred_is_root)

*Called by:* [`cred_apply`](#cred_apply)

---

<a id="cred_apply"></a>

### `cred_apply`

`function` | [kernel/cred.c:151](../../kernel/cred.c#L151)

```c
int cred_apply(cred_t *c, cred_op_t op, uint32_t a, uint32_t b, uint32_t d, uint32_t *old_id)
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

*Calls:* [`cred_setfsgid`](#cred_setfsgid), [`cred_setfsuid`](#cred_setfsuid), [`cred_setgid`](#cred_setgid), [`cred_setregid`](#cred_setregid), [`cred_setresgid`](#cred_setresgid), [`cred_setresuid`](#cred_setresuid), [`cred_setreuid`](#cred_setreuid), [`cred_setuid`](#cred_setuid)

---

<a id="cred_exec"></a>

### `cred_exec`

`function` | [kernel/cred.c:175](../../kernel/cred.c#L175)

```c
void cred_exec(cred_t *c, uint32_t file_uid, uint32_t file_gid, int setuid_bit, int setgid_bit)
```

Docstring: Exec-time id transition (users.md): a set-user-ID or set-group-ID image raises the effective and saved id to the file owner/group; the real ids never move, and the filesystem ids follow the effective ones so the new image opens files as its new identity.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cred_t *` |  |  |
| `file_uid` | `uint32_t` |  |  |
| `file_gid` | `uint32_t` |  |  |
| `setuid_bit` | `int` |  |  |
| `setgid_bit` | `int` |  |  |

---

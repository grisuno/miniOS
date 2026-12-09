# `headers/perm.h`

> Source: [headers/perm.h:1](../../headers/perm.h#L1) | language `h` | coverage 9.1% | [API index](../index.md)

Docstring: perm.h -- Unix permission bits, checked once.

## Contents

- **Functions:** [`decision`](#decision), [`perm_check_groups`](#perm_check_groups)
- **Macros:** [`PERM_R`](#perm_r), [`PERM_W`](#perm_w), [`PERM_X`](#perm_x), [`PERM_SHIFT_OWNER`](#perm_shift_owner), [`PERM_SHIFT_GROUP`](#perm_shift_group), [`PERM_SHIFT_OTHER`](#perm_shift_other), [`PERM_MASK`](#perm_mask), [`PERM_X_ANY`](#perm_x_any)

## Functions

<a id="decision"></a>

### `decision`

`function` | [headers/perm.h:6](../../headers/perm.h#L6)

```c
* * The VFS and the syscall handlers share this decision (docs/spec/ * users.md): owner, group, other, root bypass for read and write, and * the execute exception (root still needs one execute bit to
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `docs/spec/ * users.` |  |  |

**Returns:** `owner, group, other, root bypass for read and write, and * the execute exception (root still needs one execute bit to`

---

<a id="perm_check_groups"></a>

### `perm_check_groups`

`function` | [headers/perm.h:29](../../headers/perm.h#L29)

```c
int perm_check_groups(unsigned short mode, uint32_t file_uid, uint32_t file_gid, uint32_t uid, uint32_t gid, const uint32_t *groups, uint32_t ngroups, int want);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mode` | `unsigned short` |  |  |
| `file_uid` | `uint32_t` |  |  |
| `file_gid` | `uint32_t` |  |  |
| `uid` | `uint32_t` |  |  |
| `gid` | `uint32_t` |  |  |
| `groups` | `uint32_t *` |  |  |
| `ngroups` | `uint32_t` |  |  |
| `want` | `int` |  |  |

**Returns:** `int`

---

## Macros

<a id="perm_r"></a>

### `PERM_R`

`macro` | [headers/perm.h:15](../../headers/perm.h#L15)

```c
#define PERM_R
```

---

<a id="perm_w"></a>

### `PERM_W`

`macro` | [headers/perm.h:16](../../headers/perm.h#L16)

```c
#define PERM_W
```

---

<a id="perm_x"></a>

### `PERM_X`

`macro` | [headers/perm.h:17](../../headers/perm.h#L17)

```c
#define PERM_X
```

---

<a id="perm_shift_owner"></a>

### `PERM_SHIFT_OWNER`

`macro` | [headers/perm.h:19](../../headers/perm.h#L19)

```c
#define PERM_SHIFT_OWNER
```

---

<a id="perm_shift_group"></a>

### `PERM_SHIFT_GROUP`

`macro` | [headers/perm.h:20](../../headers/perm.h#L20)

```c
#define PERM_SHIFT_GROUP
```

---

<a id="perm_shift_other"></a>

### `PERM_SHIFT_OTHER`

`macro` | [headers/perm.h:21](../../headers/perm.h#L21)

```c
#define PERM_SHIFT_OTHER
```

---

<a id="perm_mask"></a>

### `PERM_MASK`

`macro` | [headers/perm.h:22](../../headers/perm.h#L22)

```c
#define PERM_MASK
```

---

<a id="perm_x_any"></a>

### `PERM_X_ANY`

`macro` | [headers/perm.h:23](../../headers/perm.h#L23)

```c
#define PERM_X_ANY
```

---

# `kernel/perm.c`

> Source: [kernel/perm.c:1](../../kernel/perm.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

Docstring: perm.c -- Unix permission decision shared by the VFS and the

## Contents

- **Functions:** [`perm_check_groups`](#perm_check_groups), [`perm_check`](#perm_check)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_perm_c__perm_check(["perm_check"])
    n_kernel_perm_c__perm_check_groups(["perm_check_groups"])
    n_kernel_perm_c__perm_check --> n_kernel_perm_c__perm_check_groups
```

## Functions

<a id="perm_check_groups"></a>

### `perm_check_groups`

`function` | [kernel/perm.c:17](../../kernel/perm.c#L17)

```c
int perm_check_groups(unsigned short mode, uint32_t file_uid, uint32_t file_gid, uint32_t uid, uint32_t gid, const uint32_t *groups, uint32_t ngroups, int want)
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

*Called by:* [`perm_check`](#perm_check)

---

<a id="perm_check"></a>

### `perm_check`

`function` | [kernel/perm.c:33](../../kernel/perm.c#L33)

```c
int perm_check(unsigned short mode, uint32_t file_uid, uint32_t file_gid, uint32_t uid, uint32_t gid, int want)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mode` | `unsigned short` |  |  |
| `file_uid` | `uint32_t` |  |  |
| `file_gid` | `uint32_t` |  |  |
| `uid` | `uint32_t` |  |  |
| `gid` | `uint32_t` |  |  |
| `want` | `int` |  |  |

**Returns:** `int`

*Calls:* [`perm_check_groups`](#perm_check_groups)

---

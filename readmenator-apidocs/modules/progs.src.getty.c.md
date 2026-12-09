# `progs/src/getty.c`

> Source: [progs/src/getty.c:1](../../progs/src/getty.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`gt_note`](#gt_note)
- **Functions:** [`root`](#root), [`gt_entry`](#gt_entry)
- **Macros:** [`GT_SYS_ioctl`](#gt_sys_ioctl), [`GT_SYS_read`](#gt_sys_read), [`GT_SYS_write`](#gt_sys_write), [`GT_SYS_execve`](#gt_sys_execve), [`GT_SYS_nanosleep`](#gt_sys_nanosleep), [`GT_SYS_exit`](#gt_sys_exit)

## Structs

<a id="gt_note"></a>

### `gt_note`

`struct` | [progs/src/getty.c:15](../../progs/src/getty.c#L15)

```c
struct gt_note
```

---

## Functions

<a id="root"></a>

### `root`

`function` | [progs/src/getty.c:4](../../progs/src/getty.c#L4)

```c
* * The serial console starts as root (docs/spec/users.md);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `docs/spec/users.` |  |  |

**Returns:** `* * The serial console starts as`

---

<a id="gt_entry"></a>

### `gt_entry`

`function` | [progs/src/getty.c:91](../../progs/src/getty.c#L91)

```c
void gt_entry(long argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `long` |  |  |
| `argv` | `char **` |  |  |

---

## Macros

<a id="gt_sys_ioctl"></a>

### `GT_SYS_ioctl`

`macro` | [progs/src/getty.c:41](../../progs/src/getty.c#L41)

```c
#define GT_SYS_ioctl
```

---

<a id="gt_sys_read"></a>

### `GT_SYS_read`

`macro` | [progs/src/getty.c:42](../../progs/src/getty.c#L42)

```c
#define GT_SYS_read
```

---

<a id="gt_sys_write"></a>

### `GT_SYS_write`

`macro` | [progs/src/getty.c:43](../../progs/src/getty.c#L43)

```c
#define GT_SYS_write
```

---

<a id="gt_sys_execve"></a>

### `GT_SYS_execve`

`macro` | [progs/src/getty.c:44](../../progs/src/getty.c#L44)

```c
#define GT_SYS_execve
```

---

<a id="gt_sys_nanosleep"></a>

### `GT_SYS_nanosleep`

`macro` | [progs/src/getty.c:45](../../progs/src/getty.c#L45)

```c
#define GT_SYS_nanosleep
```

---

<a id="gt_sys_exit"></a>

### `GT_SYS_exit`

`macro` | [progs/src/getty.c:46](../../progs/src/getty.c#L46)

```c
#define GT_SYS_exit
```

---

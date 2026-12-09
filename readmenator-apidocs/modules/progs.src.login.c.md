# `progs/src/login.c`

> Source: [progs/src/login.c:1](../../progs/src/login.c#L1) | language `c` | coverage 4.2% | [API index](../index.md)

## Contents

- **Structs:** [`lg_note`](#lg_note), [`lg_sha`](#lg_sha)
- **Functions:** [`lg_entry`](#lg_entry)
- **Macros:** [`LG_SYS_login`](#lg_sys_login), [`LG_SYS_ioctl`](#lg_sys_ioctl), [`LG_SYS_read`](#lg_sys_read), [`LG_SYS_write`](#lg_sys_write), [`LG_SYS_open`](#lg_sys_open), [`LG_SYS_close`](#lg_sys_close), [`LG_SYS_execve`](#lg_sys_execve), [`LG_SYS_nanosleep`](#lg_sys_nanosleep), [`LG_SYS_exit`](#lg_sys_exit), [`LG_SYS_geteuid`](#lg_sys_geteuid), [`LG_SYS_setuid`](#lg_sys_setuid), [`LG_SYS_setgid`](#lg_sys_setgid), [`LG_SYS_setgroups`](#lg_sys_setgroups), [`LG_NGROUPS`](#lg_ngroups), [`LG_ISIG`](#lg_isig), [`LG_ICANON`](#lg_icanon), [`LG_ECHO`](#lg_echo), [`LG_ECHOE`](#lg_echoe), [`LG_ECHOK`](#lg_echok), [`LG_ECHOCTL`](#lg_echoctl)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class lg_note
    <<struct>> lg_note
    class lg_sha
    <<struct>> lg_sha
```

## Structs

<a id="lg_note"></a>

### `lg_note`

`struct` | [progs/src/login.c:17](../../progs/src/login.c#L17)

```c
struct lg_note
```

---

<a id="lg_sha"></a>

### `lg_sha`

`struct` | [progs/src/login.c:59](../../progs/src/login.c#L59)

```c
struct lg_sha
```

---

## Functions

<a id="lg_entry"></a>

### `lg_entry`

`function` | [progs/src/login.c:437](../../progs/src/login.c#L437)

```c
void lg_entry(long argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `long` |  |  |
| `argv` | `char **` |  |  |

---

## Macros

<a id="lg_sys_login"></a>

### `LG_SYS_login`

`macro` | [progs/src/login.c:43](../../progs/src/login.c#L43)

```c
#define LG_SYS_login
```

---

<a id="lg_sys_ioctl"></a>

### `LG_SYS_ioctl`

`macro` | [progs/src/login.c:44](../../progs/src/login.c#L44)

```c
#define LG_SYS_ioctl
```

---

<a id="lg_sys_read"></a>

### `LG_SYS_read`

`macro` | [progs/src/login.c:45](../../progs/src/login.c#L45)

```c
#define LG_SYS_read
```

---

<a id="lg_sys_write"></a>

### `LG_SYS_write`

`macro` | [progs/src/login.c:46](../../progs/src/login.c#L46)

```c
#define LG_SYS_write
```

---

<a id="lg_sys_open"></a>

### `LG_SYS_open`

`macro` | [progs/src/login.c:47](../../progs/src/login.c#L47)

```c
#define LG_SYS_open
```

---

<a id="lg_sys_close"></a>

### `LG_SYS_close`

`macro` | [progs/src/login.c:48](../../progs/src/login.c#L48)

```c
#define LG_SYS_close
```

---

<a id="lg_sys_execve"></a>

### `LG_SYS_execve`

`macro` | [progs/src/login.c:49](../../progs/src/login.c#L49)

```c
#define LG_SYS_execve
```

---

<a id="lg_sys_nanosleep"></a>

### `LG_SYS_nanosleep`

`macro` | [progs/src/login.c:50](../../progs/src/login.c#L50)

```c
#define LG_SYS_nanosleep
```

---

<a id="lg_sys_exit"></a>

### `LG_SYS_exit`

`macro` | [progs/src/login.c:51](../../progs/src/login.c#L51)

```c
#define LG_SYS_exit
```

---

<a id="lg_sys_geteuid"></a>

### `LG_SYS_geteuid`

`macro` | [progs/src/login.c:52](../../progs/src/login.c#L52)

```c
#define LG_SYS_geteuid
```

---

<a id="lg_sys_setuid"></a>

### `LG_SYS_setuid`

`macro` | [progs/src/login.c:53](../../progs/src/login.c#L53)

```c
#define LG_SYS_setuid
```

---

<a id="lg_sys_setgid"></a>

### `LG_SYS_setgid`

`macro` | [progs/src/login.c:54](../../progs/src/login.c#L54)

```c
#define LG_SYS_setgid
```

---

<a id="lg_sys_setgroups"></a>

### `LG_SYS_setgroups`

`macro` | [progs/src/login.c:55](../../progs/src/login.c#L55)

```c
#define LG_SYS_setgroups
```

---

<a id="lg_ngroups"></a>

### `LG_NGROUPS`

`macro` | [progs/src/login.c:57](../../progs/src/login.c#L57)

```c
#define LG_NGROUPS
```

---

<a id="lg_isig"></a>

### `LG_ISIG`

`macro` | [progs/src/login.c:236](../../progs/src/login.c#L236)

```c
#define LG_ISIG
```

Terminal control: canonical mode with kernel echo for the user name, echo disabled around the password so it never reaches the screen.

The kernel discipline still does the erase editing while echo is off.

---

<a id="lg_icanon"></a>

### `LG_ICANON`

`macro` | [progs/src/login.c:237](../../progs/src/login.c#L237)

```c
#define LG_ICANON
```

---

<a id="lg_echo"></a>

### `LG_ECHO`

`macro` | [progs/src/login.c:238](../../progs/src/login.c#L238)

```c
#define LG_ECHO
```

---

<a id="lg_echoe"></a>

### `LG_ECHOE`

`macro` | [progs/src/login.c:239](../../progs/src/login.c#L239)

```c
#define LG_ECHOE
```

---

<a id="lg_echok"></a>

### `LG_ECHOK`

`macro` | [progs/src/login.c:240](../../progs/src/login.c#L240)

```c
#define LG_ECHOK
```

---

<a id="lg_echoctl"></a>

### `LG_ECHOCTL`

`macro` | [progs/src/login.c:241](../../progs/src/login.c#L241)

```c
#define LG_ECHOCTL
```

---

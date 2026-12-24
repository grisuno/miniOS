# `kernel/redirect.c`

> Source: [kernel/redirect.c:1](../../kernel/redirect.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

================================================================

## Contents

- **Functions:** [`shell_report_exit`](#shell_report_exit), [`shell_report_crash`](#shell_report_crash), [`shell_report`](#shell_report), [`shell_take_redirect`](#shell_take_redirect)
- **Macros:** [`SHELL_CODE_MEMORY_FAULT`](#shell_code_memory_fault)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_redirect_c__shell_report_crash(["shell_report_crash"])
    n_kernel_redirect_c__shell_report_exit(["shell_report_exit"])
    n_kernel_redirect_c__shell_report_crash --> n_kernel_redirect_c__shell_report_exit
```

## Functions

<a id="shell_report_exit"></a>

### `shell_report_exit`

`function` | [kernel/redirect.c:11](../../kernel/redirect.c#L11)

```c
void shell_report_exit(int code)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `int` |  |  |

*Called by:* [`shell_report_crash`](#shell_report_crash)

---

<a id="shell_report_crash"></a>

### `shell_report_crash`

`function` | [kernel/redirect.c:20](../../kernel/redirect.c#L20)

```c
void shell_report_crash(const char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

*Calls:* [`shell_report_exit`](#shell_report_exit)

---

<a id="shell_report"></a>

### `shell_report`

`function` | [kernel/redirect.c:27](../../kernel/redirect.c#L27)

```c
void shell_report(const char *what, const char *detail)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `what` | `char *` |  |  |
| `detail` | `char *` |  |  |

---

<a id="shell_take_redirect"></a>

### `shell_take_redirect`

`function` | [kernel/redirect.c:35](../../kernel/redirect.c#L35)

```c
int shell_take_redirect(int *argc, char **argv, char **path, int *append_mode)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int *` |  |  |
| `argv` | `char **` |  |  |
| `path` | `char **` |  |  |
| `append_mode` | `int *` |  |  |

**Returns:** `int`

---

## Macros

<a id="shell_code_memory_fault"></a>

### `SHELL_CODE_MEMORY_FAULT`

`macro` | [kernel/redirect.c:18](../../kernel/redirect.c#L18)

```c
#define SHELL_CODE_MEMORY_FAULT
```

Docstring: Exit code Unix shells give a program killed by SIGSEGV.

---

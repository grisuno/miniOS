# `progs/freedomui/big_stack.c`

> Source: [progs/freedomui/big_stack.c:1](../../progs/freedomui/big_stack.c#L1) | language `c` | coverage 40.0% | [API index](../index.md)

big_stack.c - run the FreeDom GUI on a Linux-sized stack

## Contents

- **Functions:** [`ui_run_browser`](#ui_run_browser), [`__wrap_ui_run_browser`](#__wrap_ui_run_browser)
- **Macros:** [`FREEDOM_GUI_STACK_BYTES`](#freedom_gui_stack_bytes), [`FREEDOM_GUI_GUARD_BYTES`](#freedom_gui_guard_bytes)

## Functions

<a id="ui_run_browser"></a>

### `ui_run_browser`

`function` | [progs/freedomui/big_stack.c:8](../../progs/freedomui/big_stack.c#L8)

```c
* ui_run_browser (-Wl,--wrap=ui_run_browser) and this file runs the real one on * a mapped stack, still on the main thread. * * The main thread matters: every page lives in a forked, re-executed worke
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Wl` |  |  |  |
| `wrap` |  | `ui_run_browser` |  |

**Returns:** `*`

---

<a id="__wrap_ui_run_browser"></a>

### `__wrap_ui_run_browser`

`function` | [progs/freedomui/big_stack.c:40](../../progs/freedomui/big_stack.c#L40)

```c
ui_status __wrap_ui_run_browser(const char *start_url)
```

Runs ui_run_browser on the large stack; falls back to the caller's own stack when it cannot be mapped or entered, so a refusal degrades to small pages instead of refusing to start.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `start_url` | `char *` |  |  |

**Returns:** `ui_status`

---

## Macros

<a id="freedom_gui_stack_bytes"></a>

### `FREEDOM_GUI_STACK_BYTES`

`macro` | [progs/freedomui/big_stack.c:21](../../progs/freedomui/big_stack.c#L21)

```c
#define FREEDOM_GUI_STACK_BYTES
```

---

<a id="freedom_gui_guard_bytes"></a>

### `FREEDOM_GUI_GUARD_BYTES`

`macro` | [progs/freedomui/big_stack.c:22](../../progs/freedomui/big_stack.c#L22)

```c
#define FREEDOM_GUI_GUARD_BYTES
```

---

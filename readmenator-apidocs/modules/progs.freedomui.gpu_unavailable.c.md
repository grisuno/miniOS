# `progs/freedomui/gpu_unavailable.c`

> Source: [progs/freedomui/gpu_unavailable.c:1](../../progs/freedomui/gpu_unavailable.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

gpu_unavailable.c - FreeDom GPU executor entry points for a build without

## Contents

- **Functions:** [`gpu_exec_run`](#gpu_exec_run), [`gpu_exec_close`](#gpu_exec_close)

## Functions

<a id="gpu_exec_run"></a>

### `gpu_exec_run`

`function` | [progs/freedomui/gpu_unavailable.c:20](../../progs/freedomui/gpu_unavailable.c#L20)

```c
int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *reply_len, size_t *reply_cap)
```

Never reached, as gpu_exec_open never returns an executor; fails if it is.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `gpu_exec *` |  |  |
| `stream` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `reply` | `uint8_t **` |  |  |
| `reply_len` | `size_t *` |  |  |
| `reply_cap` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="gpu_exec_close"></a>

### `gpu_exec_close`

`function` | [progs/freedomui/gpu_unavailable.c:32](../../progs/freedomui/gpu_unavailable.c#L32)

```c
void gpu_exec_close(gpu_exec *x)
```

Nothing was opened, so there is nothing to close.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `gpu_exec *` |  |  |

---

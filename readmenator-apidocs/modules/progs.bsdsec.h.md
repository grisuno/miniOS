# `progs/bsdsec.h`

> Source: [progs/bsdsec.h:1](../../progs/bsdsec.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

Docstring: bsdsec.h -- pledge(2) and unveil(2) for C programs

## Contents

- **Functions:** [`pledge`](#pledge), [`unveil`](#unveil)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_bsdsec_h__pledge(["pledge"])
    n_progs_minios_call_h__minios_call2["minios_call.minios_call2"]
    n_progs_bsdsec_h__unveil(["unveil"])
    n_progs_bsdsec_h__pledge -.-> n_progs_minios_call_h__minios_call2
    n_progs_bsdsec_h__unveil -.-> n_progs_minios_call_h__minios_call2
```

## Functions

<a id="pledge"></a>

### `pledge`

`function` `inline` `static` | [progs/bsdsec.h:22](../../progs/bsdsec.h#L22)

```c
static inline int pledge(const char *promises, const char *execpromises)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `promises` | `char *` |  |  |
| `execpromises` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`minios_call2`](progs.minios_call.h.md#minios_call2)

*Called by:* [`main`](progs.freedomui.freedomui_minios.c.md#main), [`main`](progs.paint.paint.c.md#main), [`main`](progs.src.freedom.c.md#main), [`main`](progs.tls_u.tls_u_main.c.md#main)

---

<a id="unveil"></a>

### `unveil`

`function` `inline` `static` | [progs/bsdsec.h:26](../../progs/bsdsec.h#L26)

```c
static inline int unveil(const char *path, const char *permissions)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `permissions` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`minios_call2`](progs.minios_call.h.md#minios_call2)

*Called by:* [`main`](progs.src.bsdsec.c.md#main)

---

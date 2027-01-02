# `progs/src/bx3d_probe.c`

> Source: [progs/src/bx3d_probe.c:1](../../progs/src/bx3d_probe.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_bx3d_probe_c__main(["main"])
    n_progs_src_bx3d_h__bx_init["bx3d.bx_init"]
    n_progs_src_bx3d_h__bx_libs["bx3d.bx_libs"]
    n_progs_src_bx3d_h__bx_parse_int["bx3d.bx_parse_int"]
    n_progs_src_bx3d_h__bx_present["bx3d.bx_present"]
    n_progs_src_bx3d_h__bx_render_view["bx3d.bx_render_view"]
    n_progs_src_bx3d_h__bx_sprites["bx3d.bx_sprites"]
    n_progs_src_bx3d_h__bx_start["bx3d.bx_start"]
    n_progs_src_bx3d_h__bx_stop["bx3d.bx_stop"]
    n_progs_src_bx3d_h__bx_text["bx3d.bx_text"]
    n_progs_src_bx3d_h__bx_views["bx3d.bx_views"]
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_init
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_libs
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_parse_int
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_present
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_render_view
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_sprites
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_start
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_stop
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_text
    n_progs_src_bx3d_probe_c__main -.-> n_progs_src_bx3d_h__bx_views
```

## Functions

<a id="main"></a>

### `main`

`function` | [progs/src/bx3d_probe.c:3](../../progs/src/bx3d_probe.c#L3)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`bx_init`](progs.src.bx3d.h.md#bx_init), [`bx_libs`](progs.src.bx3d.h.md#bx_libs), [`bx_parse_int`](progs.src.bx3d.h.md#bx_parse_int), [`bx_present`](progs.src.bx3d.h.md#bx_present), [`bx_render_view`](progs.src.bx3d.h.md#bx_render_view), [`bx_sprites`](progs.src.bx3d.h.md#bx_sprites), [`bx_start`](progs.src.bx3d.h.md#bx_start), [`bx_stop`](progs.src.bx3d.h.md#bx_stop), [`bx_text`](progs.src.bx3d.h.md#bx_text), [`bx_views`](progs.src.bx3d.h.md#bx_views)

---

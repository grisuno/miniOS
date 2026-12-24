# `kernel/mm/swap.c`

> Source: [kernel/mm/swap.c:1](../../kernel/mm/swap.c#L1) | language `c` | coverage 11.1% | [API index](../index.md)

swap.c - Swap-out/swap-in for the user window (LZ4-compressed disk swap).

## Contents

- **Functions:** [`unwired`](#unwired), [`swap_out`](#swap_out), [`swap_in`](#swap_in)
- **Macros:** [`SWAP_CHUNK_RAW`](#swap_chunk_raw), [`SWAP_CHUNK_CMP`](#swap_chunk_cmp), [`SWAP_CHUNK_SECTORS`](#swap_chunk_sectors), [`SWAP_HDR_SECTORS`](#swap_hdr_sectors), [`SWAP_MAX_SECTORS`](#swap_max_sectors), [`SWAP_MAGIC`](#swap_magic), [`MBR_SIG_OFF`](#mbr_sig_off), [`MBR_TABLE_OFF`](#mbr_table_off), [`MBR_ENTRIES`](#mbr_entries), [`MBR_ENTRY_BYTES`](#mbr_entry_bytes), [`MBR_TYPE_OFF`](#mbr_type_off), [`MBR_START_OFF`](#mbr_start_off), [`MBR_COUNT_OFF`](#mbr_count_off), [`MBR_TYPE_SWAP`](#mbr_type_swap)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_mm_swap_c__swap_out(["swap_out"])
    n_headers_block_h__block_write_sectors["block.block_write_sectors"]
    n_headers_lz4_kernel_h__LZ4_compress_default["lz4_kernel.LZ4_compress_default"]
    n_kernel_mm_swap_c__swap_in(["swap_in"])
    n_headers_block_h__block_read_sectors["block.block_read_sectors"]
    n_headers_lz4_kernel_h__LZ4_decompress_safe["lz4_kernel.LZ4_decompress_safe"]
    n_kernel_mm_swap_c__swap_out -.-> n_headers_block_h__block_write_sectors
    n_kernel_mm_swap_c__swap_out -.-> n_headers_lz4_kernel_h__LZ4_compress_default
    n_kernel_mm_swap_c__swap_in -.-> n_headers_block_h__block_read_sectors
    n_kernel_mm_swap_c__swap_in -.-> n_headers_lz4_kernel_h__LZ4_decompress_safe
```

## Functions

<a id="unwired"></a>

### `unwired`

`function` | [kernel/mm/swap.c:7](../../kernel/mm/swap.c#L7)

```c
* * Currently unwired (the isolated-window spawn path superseded the * swap-out design);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `design` | `the isolated-window spawn path superseded the * swap-out` |  |  |

**Returns:** `* * Currently`

---

<a id="swap_out"></a>

### `swap_out`

`function` | [kernel/mm/swap.c:72](../../kernel/mm/swap.c#L72)

```c
int swap_out(unsigned long window_sz)
```

========== Swap (kernel/mm/swap.c) ==========

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `window_sz` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`swap_out`](#swap_out) (headers/kernel.h:692).

*Calls:* [`block_write_sectors`](headers.block.h.md#block_write_sectors), [`LZ4_compress_default`](headers.lz4_kernel.h.md#lz4_compress_default)

---

<a id="swap_in"></a>

### `swap_in`

`function` | [kernel/mm/swap.c:123](../../kernel/mm/swap.c#L123)

```c
int swap_in(void)
```

**Returns:** `int`

*Calls:* [`block_read_sectors`](headers.block.h.md#block_read_sectors), [`LZ4_decompress_safe`](headers.lz4_kernel.h.md#lz4_decompress_safe)

---

## Macros

<a id="swap_chunk_raw"></a>

### `SWAP_CHUNK_RAW`

`macro` | [kernel/mm/swap.c:18](../../kernel/mm/swap.c#L18)

```c
#define SWAP_CHUNK_RAW
```

---

<a id="swap_chunk_cmp"></a>

### `SWAP_CHUNK_CMP`

`macro` | [kernel/mm/swap.c:19](../../kernel/mm/swap.c#L19)

```c
#define SWAP_CHUNK_CMP
```

---

<a id="swap_chunk_sectors"></a>

### `SWAP_CHUNK_SECTORS`

`macro` | [kernel/mm/swap.c:20](../../kernel/mm/swap.c#L20)

```c
#define SWAP_CHUNK_SECTORS
```

---

<a id="swap_hdr_sectors"></a>

### `SWAP_HDR_SECTORS`

`macro` | [kernel/mm/swap.c:21](../../kernel/mm/swap.c#L21)

```c
#define SWAP_HDR_SECTORS
```

---

<a id="swap_max_sectors"></a>

### `SWAP_MAX_SECTORS`

`macro` | [kernel/mm/swap.c:22](../../kernel/mm/swap.c#L22)

```c
#define SWAP_MAX_SECTORS
```

---

<a id="swap_magic"></a>

### `SWAP_MAGIC`

`macro` | [kernel/mm/swap.c:23](../../kernel/mm/swap.c#L23)

```c
#define SWAP_MAGIC
```

---

<a id="mbr_sig_off"></a>

### `MBR_SIG_OFF`

`macro` | [kernel/mm/swap.c:24](../../kernel/mm/swap.c#L24)

```c
#define MBR_SIG_OFF
```

---

<a id="mbr_table_off"></a>

### `MBR_TABLE_OFF`

`macro` | [kernel/mm/swap.c:25](../../kernel/mm/swap.c#L25)

```c
#define MBR_TABLE_OFF
```

---

<a id="mbr_entries"></a>

### `MBR_ENTRIES`

`macro` | [kernel/mm/swap.c:26](../../kernel/mm/swap.c#L26)

```c
#define MBR_ENTRIES
```

---

<a id="mbr_entry_bytes"></a>

### `MBR_ENTRY_BYTES`

`macro` | [kernel/mm/swap.c:27](../../kernel/mm/swap.c#L27)

```c
#define MBR_ENTRY_BYTES
```

---

<a id="mbr_type_off"></a>

### `MBR_TYPE_OFF`

`macro` | [kernel/mm/swap.c:28](../../kernel/mm/swap.c#L28)

```c
#define MBR_TYPE_OFF
```

---

<a id="mbr_start_off"></a>

### `MBR_START_OFF`

`macro` | [kernel/mm/swap.c:29](../../kernel/mm/swap.c#L29)

```c
#define MBR_START_OFF
```

---

<a id="mbr_count_off"></a>

### `MBR_COUNT_OFF`

`macro` | [kernel/mm/swap.c:30](../../kernel/mm/swap.c#L30)

```c
#define MBR_COUNT_OFF
```

---

<a id="mbr_type_swap"></a>

### `MBR_TYPE_SWAP`

`macro` | [kernel/mm/swap.c:31](../../kernel/mm/swap.c#L31)

```c
#define MBR_TYPE_SWAP
```

---

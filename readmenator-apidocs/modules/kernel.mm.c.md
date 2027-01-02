# `kernel/mm.c`

> Source: [kernel/mm.c:1](../../kernel/mm.c#L1) | language `c` | coverage 38.5% | [API index](../index.md)

================================================================

## Contents

- **Structs:** [`guard_head_t`](#guard_head_t)
- **Functions:** [`kallocator_init`](#kallocator_init), [`kheap_guard_scan`](#kheap_guard_scan), [`kmalloc`](#kmalloc), [`kmalloc_page`](#kmalloc_page), [`kfree`](#kfree), [`kcalloc`](#kcalloc), [`krealloc`](#krealloc), [`kmalloc_aligned`](#kmalloc_aligned), [`kfree_aligned`](#kfree_aligned)
- **Macros:** [`KMALLOC_REPORT_EVERY`](#kmalloc_report_every), [`GUARD_HEAD`](#guard_head), [`GUARD_TAIL`](#guard_tail), [`GUARD_FREED`](#guard_freed), [`GUARD_PAD`](#guard_pad), [`GUARD_SLOTS`](#guard_slots), [`GUARD_BYTES`](#guard_bytes), [`GUARD_LIVE`](#guard_live), [`CHUNK_SIZE`](#chunk_size), [`heap_new`](#heap_new), [`heap_new_page`](#heap_new_page), [`heap_drop`](#heap_drop), [`heap_new`](#heap_new), [`heap_new_page`](#heap_new_page), [`heap_drop`](#heap_drop)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_mm_c__kheap_guard_scan(["kheap_guard_scan"])
    n_kernel_mm_c__CHUNK_SIZE(["CHUNK_SIZE"])
    n_kernel_mm_c__kmalloc(["kmalloc"])
    n_kernel_mm_c__heap_new(["heap_new"])
    n_kernel_mm_c__kmalloc_page(["kmalloc_page"])
    n_kernel_mm_c__heap_new_page(["heap_new_page"])
    n_kernel_mm_c__kfree(["kfree"])
    n_kernel_mm_c__heap_drop(["heap_drop"])
    n_kernel_mm_c__kcalloc(["kcalloc"])
    n_kernel_mm_c__krealloc(["krealloc"])
    n_kernel_mm_c__kmalloc_aligned(["kmalloc_aligned"])
    n_kernel_mm_c__kfree_aligned(["kfree_aligned"])
    n_kernel_mm_c__kallocator_init(["kallocator_init"])
    n_headers_kernel_h__dlmalloc_init["kernel.dlmalloc_init"]
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave"]
    n_headers_spinlock_h__spin_unlock_irqrestore["spinlock.spin_unlock_irqrestore"]
    n_headers_kernel_h__dlmalloc_calloc["kernel.dlmalloc_calloc"]
    n_headers_kernel_h__dlmalloc_realloc["kernel.dlmalloc_realloc"]
    n_kernel_mm_c__kheap_guard_scan --> n_kernel_mm_c__CHUNK_SIZE
    n_kernel_mm_c__kmalloc --> n_kernel_mm_c__heap_new
    n_kernel_mm_c__kmalloc_page --> n_kernel_mm_c__heap_new_page
    n_kernel_mm_c__kfree --> n_kernel_mm_c__heap_drop
    n_kernel_mm_c__kcalloc --> n_kernel_mm_c__heap_new
    n_kernel_mm_c__krealloc --> n_kernel_mm_c__heap_drop
    n_kernel_mm_c__krealloc --> n_kernel_mm_c__heap_new
    n_kernel_mm_c__krealloc --> n_kernel_mm_c__kfree
    n_kernel_mm_c__krealloc --> n_kernel_mm_c__kmalloc
    n_kernel_mm_c__kmalloc_aligned --> n_kernel_mm_c__kmalloc
    n_kernel_mm_c__kfree_aligned --> n_kernel_mm_c__kfree
    n_kernel_mm_c__kallocator_init -.-> n_headers_kernel_h__dlmalloc_init
    n_kernel_mm_c__kheap_guard_scan -.-> n_headers_spinlock_h__spin_lock_irqsave
    n_kernel_mm_c__kheap_guard_scan -.-> n_headers_spinlock_h__spin_unlock_irqrestore
    n_kernel_mm_c__kcalloc -.-> n_headers_kernel_h__dlmalloc_calloc
    n_kernel_mm_c__krealloc -.-> n_headers_kernel_h__dlmalloc_realloc
```

## Structs

<a id="guard_head_t"></a>

### `guard_head_t`

`struct` | [kernel/mm.c:66](../../kernel/mm.c#L66)

```c
typedef struct
```

---

## Functions

<a id="kallocator_init"></a>

### `kallocator_init`

`function` | [kernel/mm.c:19](../../kernel/mm.c#L19)

```c
void kallocator_init(void)
```

Build the heap over [HEAP_BASE, HEAP_BASE + kheap_size): the layout maximum, never past the installed RAM (a smaller machine must not be handed memory that does not exist).

*Calls:* [`dlmalloc_init`](headers.kernel.h.md#dlmalloc_init)

---

<a id="kheap_guard_scan"></a>

### `kheap_guard_scan`

`function` | [kernel/mm.c:106](../../kernel/mm.c#L106)

```c
void kheap_guard_scan(long call)
```

Look over every live block.

Called after each system call, it names the first call that left one damaged.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `call` | `long` |  |  |

*Calls:* [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore), [`CHUNK_SIZE`](#chunk_size)

---

<a id="kmalloc"></a>

### `kmalloc`

`function` | [kernel/mm.c:224](../../kernel/mm.c#L224)

```c
void *kmalloc(unsigned long size)
```

ifdef MINIOS_LK_KERNEL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` | `unsigned long` |  |  |

**Returns:** `void *`

> **Inherited:** Documentation from [`kmalloc`](#kmalloc) (headers/leakcheck.h:79).

*Calls:* [`heap_new`](#heap_new)

*Called by:* [`kmalloc_aligned`](#kmalloc_aligned), [`krealloc`](#krealloc)

---

<a id="kmalloc_page"></a>

### `kmalloc_page`

`function` | [kernel/mm.c:239](../../kernel/mm.c#L239)

```c
void *kmalloc_page(void)
```

One page-aligned heap page (the page-table and user-page allocator's backing). memalign keeps the cost at one page plus a chunk header, where over-allocating to align cost two pages per page and halved the user memory the heap could back.

Same fault injection and reporting as kmalloc.

**Returns:** `void *`

*Calls:* [`heap_new_page`](#heap_new_page)

---

<a id="kfree"></a>

### `kfree`

`function` | [kernel/mm.c:248](../../kernel/mm.c#L248)

```c
void kfree(void *ptr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ptr` | `void *` |  |  |

*Calls:* [`heap_drop`](#heap_drop)

*Called by:* [`kfree_aligned`](#kfree_aligned), [`krealloc`](#krealloc)

---

<a id="kcalloc"></a>

### `kcalloc`

`function` | [kernel/mm.c:268](../../kernel/mm.c#L268)

```c
void *kcalloc(unsigned long nmemb, unsigned long size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nmemb` | `unsigned long` |  |  |
| `size` | `unsigned long` |  |  |

**Returns:** `void *`

*Calls:* [`dlmalloc_calloc`](headers.kernel.h.md#dlmalloc_calloc), [`heap_new`](#heap_new)

---

<a id="krealloc"></a>

### `krealloc`

`function` | [kernel/mm.c:280](../../kernel/mm.c#L280)

```c
void *krealloc(void *ptr, unsigned long size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ptr` | `void *` |  |  |
| `size` | `unsigned long` |  |  |

**Returns:** `void *`

*Calls:* [`dlmalloc_realloc`](headers.kernel.h.md#dlmalloc_realloc), [`heap_drop`](#heap_drop), [`heap_new`](#heap_new), [`kfree`](#kfree), [`kmalloc`](#kmalloc)

---

<a id="kmalloc_aligned"></a>

### `kmalloc_aligned`

`function` | [kernel/mm.c:304](../../kernel/mm.c#L304)

```c
void *kmalloc_aligned(unsigned long size, unsigned long align)
```

Docstring: Aligned allocation with a recoverable raw pointer.

Reserves size bytes at the requested power-of-two alignment and stores
the original kmalloc pointer in the word below the aligned base, so
kfree_aligned releases exactly what the allocator returned. Fail-closed
on zero size, non-power-of-two alignment and size arithmetic overflow.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` | `unsigned long` |  |  |
| `align` | `unsigned long` |  |  |

**Returns:** `void *`

*Calls:* [`kmalloc`](#kmalloc)

---

<a id="kfree_aligned"></a>

### `kfree_aligned`

`function` | [kernel/mm.c:320](../../kernel/mm.c#L320)

```c
void kfree_aligned(void *ptr)
```

Docstring: Release a kmalloc_aligned block.

A null pointer is a no-op; a pointer outside the heap halts through kfree, never silently.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ptr` | `void *` |  |  |

*Calls:* [`kfree`](#kfree)

---

## Macros

<a id="kmalloc_report_every"></a>

### `KMALLOC_REPORT_EVERY`

`macro` | [kernel/mm.c:37](../../kernel/mm.c#L37)

```c
#define KMALLOC_REPORT_EVERY
```

Heap exhaustion is reported on the serial line where it happens (the failure paths report rule): a caller turning NULL into -ENOMEM, a fork refusal or a killed process otherwise hides that the 192 MB heap ran out.

Serial only (safe from fault context); every KMALLOC_REPORT_EVERY failures after the first to keep a storm readable.

---

<a id="guard_head"></a>

### `GUARD_HEAD`

`macro` | [kernel/mm.c:59](../../kernel/mm.c#L59)

```c
#define GUARD_HEAD
```

Debug build of the heap (docs/spec/testing.md, "Heap guard"): every block carries its size and owner in front and marks at both ends, and a freed block waits in quarantine, filled with a pattern, before its memory is used again.

A write outside a block or after its release is reported on the serial line with who owned it.

---

<a id="guard_tail"></a>

### `GUARD_TAIL`

`macro` | [kernel/mm.c:60](../../kernel/mm.c#L60)

```c
#define GUARD_TAIL
```

---

<a id="guard_freed"></a>

### `GUARD_FREED`

`macro` | [kernel/mm.c:61](../../kernel/mm.c#L61)

```c
#define GUARD_FREED
```

---

<a id="guard_pad"></a>

### `GUARD_PAD`

`macro` | [kernel/mm.c:62](../../kernel/mm.c#L62)

```c
#define GUARD_PAD
```

---

<a id="guard_slots"></a>

### `GUARD_SLOTS`

`macro` | [kernel/mm.c:63](../../kernel/mm.c#L63)

```c
#define GUARD_SLOTS
```

---

<a id="guard_bytes"></a>

### `GUARD_BYTES`

`macro` | [kernel/mm.c:64](../../kernel/mm.c#L64)

```c
#define GUARD_BYTES
```

---

<a id="guard_live"></a>

### `GUARD_LIVE`

`macro` | [kernel/mm.c:75](../../kernel/mm.c#L75)

```c
#define GUARD_LIVE
```

Live blocks, for kheap_guard_scan; a block past the table goes unwatched.

---

<a id="chunk_size"></a>

### `CHUNK_SIZE`

`macro` | [kernel/mm.c:102](../../kernel/mm.c#L102)

```c
#define CHUNK_SIZE(raw)
```

*Called by:* [`kheap_guard_scan`](#kheap_guard_scan)

---

<a id="heap_new"></a>

### `heap_new`

`macro` | [kernel/mm.c:215](../../kernel/mm.c#L215)

```c
#define heap_new(size)
```

*Called by:* [`kcalloc`](#kcalloc), [`kmalloc`](#kmalloc), [`krealloc`](#krealloc)

---

<a id="heap_new_page"></a>

### `heap_new_page`

`macro` | [kernel/mm.c:216](../../kernel/mm.c#L216)

```c
#define heap_new_page()
```

*Called by:* [`kmalloc_page`](#kmalloc_page)

---

<a id="heap_drop"></a>

### `heap_drop`

`macro` | [kernel/mm.c:217](../../kernel/mm.c#L217)

```c
#define heap_drop(ptr)
```

*Called by:* [`kfree`](#kfree), [`krealloc`](#krealloc)

---

<a id="heap_new"></a>

### `heap_new`

`macro` | [kernel/mm.c:219](../../kernel/mm.c#L219)

```c
#define heap_new(size)
```

---

<a id="heap_new_page"></a>

### `heap_new_page`

`macro` | [kernel/mm.c:220](../../kernel/mm.c#L220)

```c
#define heap_new_page()
```

---

<a id="heap_drop"></a>

### `heap_drop`

`macro` | [kernel/mm.c:221](../../kernel/mm.c#L221)

```c
#define heap_drop(ptr)
```

---

# `headers/arch/x86/mmu_ops.h`

> Source: [headers/arch/x86/mmu_ops.h:1](../../headers/arch/x86/mmu_ops.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

Docstring: x86 MMU primitives behind architecture-neutral names.

## Contents

- **Functions:** [`arch_mmu_root`](#arch_mmu_root), [`arch_mmu_set_root`](#arch_mmu_set_root), [`arch_tlb_flush_page`](#arch_tlb_flush_page), [`arch_tlb_flush_all`](#arch_tlb_flush_all), [`arch_mem_fence`](#arch_mem_fence)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_headers_arch_x86_mmu_ops_h__arch_tlb_flush_all(["arch_tlb_flush_all"])
    n_headers_arch_x86_mmu_ops_h__arch_mmu_root(["arch_mmu_root"])
    n_headers_arch_x86_mmu_ops_h__arch_mmu_set_root(["arch_mmu_set_root"])
    n_headers_arch_x86_mmu_ops_h__arch_tlb_flush_all --> n_headers_arch_x86_mmu_ops_h__arch_mmu_root
    n_headers_arch_x86_mmu_ops_h__arch_tlb_flush_all --> n_headers_arch_x86_mmu_ops_h__arch_mmu_set_root
```

## Functions

<a id="arch_mmu_root"></a>

### `arch_mmu_root`

`function` `inline` `static` | [headers/arch/x86/mmu_ops.h:14](../../headers/arch/x86/mmu_ops.h#L14)

```c
static inline unsigned long arch_mmu_root(void)
```

Docstring: Return the physical address of the active page-table root.

**Returns:** `unsigned long`

*Called by:* [`arch_tlb_flush_all`](#arch_tlb_flush_all), [`CPU`](kernel.mm.cow.c.md#cpu), [`PTE`](kernel.mm.paging.c.md#pte), [`mm_copy_user_page`](kernel.mm.paging.c.md#mm_copy_user_page), [`mm_file_page_phys`](kernel.mm.paging.c.md#mm_file_page_phys)

---

<a id="arch_mmu_set_root"></a>

### `arch_mmu_set_root`

`function` `inline` `static` | [headers/arch/x86/mmu_ops.h:21](../../headers/arch/x86/mmu_ops.h#L21)

```c
static inline void arch_mmu_set_root(unsigned long root)
```

Docstring: Install a page-table root; the write also flushes the TLB.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `unsigned long` |  |  |

*Called by:* [`arch_tlb_flush_all`](#arch_tlb_flush_all), [`CPU`](kernel.mm.cow.c.md#cpu), [`mm_copy_user_page`](kernel.mm.paging.c.md#mm_copy_user_page)

---

<a id="arch_tlb_flush_page"></a>

### `arch_tlb_flush_page`

`function` `inline` `static` | [headers/arch/x86/mmu_ops.h:26](../../headers/arch/x86/mmu_ops.h#L26)

```c
static inline void arch_tlb_flush_page(unsigned long va)
```

Docstring: Flush the translation of the page holding va on this CPU.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `va` | `unsigned long` |  |  |

*Called by:* [`cow_resolve`](kernel.mm.cow.c.md#cow_resolve), [`PTE`](kernel.mm.paging.c.md#pte), [`coherent`](kernel.mm.paging.c.md#coherent), [`honest`](kernel.mm.paging.c.md#honest), [`mm_anon_fault`](kernel.mm.paging.c.md#mm_anon_fault)

---

<a id="arch_tlb_flush_all"></a>

### `arch_tlb_flush_all`

`function` `inline` `static` | [headers/arch/x86/mmu_ops.h:31](../../headers/arch/x86/mmu_ops.h#L31)

```c
static inline void arch_tlb_flush_all(void)
```

Docstring: Flush every non-global translation on this CPU.

*Calls:* [`arch_mmu_root`](#arch_mmu_root), [`arch_mmu_set_root`](#arch_mmu_set_root)

*Called by:* [`mm_setup_protections`](kernel.mm.paging.c.md#mm_setup_protections), [`mm_user_set_exec`](kernel.mm.paging.c.md#mm_user_set_exec)

---

<a id="arch_mem_fence"></a>

### `arch_mem_fence`

`function` `inline` `static` | [headers/arch/x86/mmu_ops.h:36](../../headers/arch/x86/mmu_ops.h#L36)

```c
static inline void arch_mem_fence(void)
```

Docstring: Order all earlier loads and stores before the later ones.

*Called by:* [`coherent`](kernel.mm.paging.c.md#coherent)

---

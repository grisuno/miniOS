# `arch/common/libc/stdlib.h`

> Source: [arch/common/libc/stdlib.h:1](../../arch/common/libc/stdlib.h#L1) | language `h` | coverage 28.6% | [API index](../index.md)

Docstring: Allocator names vendored code redirects to the kernel heap.

## Contents

- **Functions:** [`malloc`](#malloc), [`calloc`](#calloc), [`realloc`](#realloc), [`free`](#free), [`abort`](#abort), [`abs`](#abs)

## Functions

<a id="malloc"></a>

### `malloc`

`function` | [arch/common/libc/stdlib.h:5](../../arch/common/libc/stdlib.h#L5)

```c
void *malloc(size_t n);
```

/** Docstring: Allocator names vendored code redirects to the kernel heap. ifndef PORT_LIBC_STDLIB_H define PORT_LIBC_STDLIB_H include <stddef.h>

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `size_t` |  |  |

**Returns:** `void *`

*Called by:* [`D_FindAllIWADs`](progs.doomgeneric.d_iwad.c.md#d_findalliwads), [`STEAM_BFG_GUS_PATCHES`](progs.doomgeneric.d_iwad.c.md#steam_bfg_gus_patches), [`I_AtExit`](progs.doomgeneric.i_system.c.md#i_atexit), [`MAXARGVS`](progs.doomgeneric.m_argv.c.md#maxargvs), [`M_OEMToUTF8`](progs.doomgeneric.m_misc.c.md#m_oemtoutf8), [`M_StringJoin`](progs.doomgeneric.m_misc.c.md#m_stringjoin), [`M_StringReplace`](progs.doomgeneric.m_misc.c.md#m_stringreplace), [`P_SaveGameFile`](progs.doomgeneric.p_saveg.c.md#p_savegamefile), [`pf_clipboard_get_text`](progs.freedomui.platform_minios.c.md#pf_clipboard_get_text), [`mpng_load_file`](progs.minios_png.h.md#mpng_load_file), [`SNDDMA_Init`](progs.quake2generic.snddma_minios.c.md#snddma_init), [`main`](progs.src.pip.c.md#main)

---

<a id="calloc"></a>

### `calloc`

`function` | [arch/common/libc/stdlib.h:6](../../arch/common/libc/stdlib.h#L6)

```c
void *calloc(size_t n, size_t size);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `size_t` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `void *`

*Called by:* [`pf_display_open`](progs.freedomui.platform_minios.c.md#pf_display_open), [`pf_window_open`](progs.freedomui.platform_minios.c.md#pf_window_open), [`cvm_compile`](progs.nuklear.cvm_emit.c.md#cvm_compile)

---

<a id="realloc"></a>

### `realloc`

`function` | [arch/common/libc/stdlib.h:7](../../arch/common/libc/stdlib.h#L7)

```c
void *realloc(void *p, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `void *`

*Called by:* [`fassoc_reserve`](progs.file.file_assoc.h.md#fassoc_reserve), [`wpix_ensure`](progs.wl.wl_pixbuf.h.md#wpix_ensure), [`wpix_tmp`](progs.wl.wl_pixbuf.h.md#wpix_tmp)

---

<a id="free"></a>

### `free`

`function` | [arch/common/libc/stdlib.h:8](../../arch/common/libc/stdlib.h#L8)

```c
void free(void *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |

*Called by:* [`D_FindWADByName`](progs.doomgeneric.d_iwad.c.md#d_findwadbyname), [`STEAM_BFG_GUS_PATCHES`](progs.doomgeneric.d_iwad.c.md#steam_bfg_gus_patches), [`M_GetSaveGameDir`](progs.doomgeneric.m_config.c.md#m_getsavegamedir), [`M_OEMToUTF8`](progs.doomgeneric.m_misc.c.md#m_oemtoutf8), [`fassoc_free`](progs.file.file_assoc.h.md#fassoc_free), [`pf_clipboard_get_text`](progs.freedomui.platform_minios.c.md#pf_clipboard_get_text), [`pf_display_close`](progs.freedomui.platform_minios.c.md#pf_display_close), [`pf_window_close`](progs.freedomui.platform_minios.c.md#pf_window_close), [`main`](progs.lisp.lisp.c.md#main), [`mpng_load_file`](progs.minios_png.h.md#mpng_load_file), [`cvm_compile`](progs.nuklear.cvm_emit.c.md#cvm_compile), [`SNDDMA_Shutdown`](progs.quake2generic.snddma_minios.c.md#snddma_shutdown) and 3 more

---

<a id="abort"></a>

### `abort`

`function` | [arch/common/libc/stdlib.h:9](../../arch/common/libc/stdlib.h#L9)

```c
void abort(void);
```

*Called by:* [`process`](progs.src.lxabi.c.md#process)

---

<a id="abs"></a>

### `abs`

`function` | [arch/common/libc/stdlib.h:10](../../arch/common/libc/stdlib.h#L10)

```c
int abs(int v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `int` |  |  |

**Returns:** `int`

---

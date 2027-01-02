# `arch/common/libc/string.h`

> Source: [arch/common/libc/string.h:1](../../arch/common/libc/string.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

Docstring: Memory and string functions the kernel provides (kernel/string.c).

## Contents

- **Functions:** [`memcpy`](#memcpy), [`memmove`](#memmove), [`memset`](#memset), [`memcmp`](#memcmp), [`strlen`](#strlen)

## Functions

<a id="memcpy"></a>

### `memcpy`

`function` | [arch/common/libc/string.h:5](../../arch/common/libc/string.h#L5)

```c
void *memcpy(void *dst, const void *src, size_t n);
```

/** Docstring: Memory and string functions the kernel provides (kernel/string.c). ifndef PORT_LIBC_STRING_H define PORT_LIBC_STRING_H include <stddef.h>

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `void *`

*Called by:* [`TryRunTics`](progs.doomgeneric.d_loop.c.md#tryruntics), [`DG_DrawFrame`](progs.doomgeneric.doomgeneric_soso.c.md#dg_drawframe), [`DG_DrawFrame`](progs.doomgeneric.doomgeneric_sosox.c.md#dg_drawframe), [`wipe_initColorXForm`](progs.doomgeneric.f_wipe.c.md#wipe_initcolorxform), [`wipe_initMelt`](progs.doomgeneric.f_wipe.c.md#wipe_initmelt), [`wipe_shittyColMajorXform`](progs.doomgeneric.f_wipe.c.md#wipe_shittycolmajorxform), [`G_DoCompleted`](progs.doomgeneric.g_game.c.md#g_docompleted), [`G_PlayerReborn`](progs.doomgeneric.g_game.c.md#g_playerreborn), [`G_Ticker`](progs.doomgeneric.g_game.c.md#g_ticker), [`I_Endoom`](progs.doomgeneric.i_endoom.c.md#i_endoom), [`cht_GetParam`](progs.doomgeneric.m_cheat.c.md#cht_getparam), [`mem_fread`](progs.doomgeneric.memio.c.md#mem_fread) and 12 more

---

<a id="memmove"></a>

### `memmove`

`function` | [arch/common/libc/string.h:6](../../arch/common/libc/string.h#L6)

```c
void *memmove(void *dst, const void *src, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `src` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `void *`

---

<a id="memset"></a>

### `memset`

`function` | [arch/common/libc/string.h:7](../../arch/common/libc/string.h#L7)

```c
void *memset(void *dst, int c, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `void *` |  |  |
| `c` | `int` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `void *`

*Called by:* [`DG_Init`](progs.doomgeneric.doomgeneric_xlib.c.md#dg_init), [`G_BuildTiccmd`](progs.doomgeneric.g_game.c.md#g_buildticcmd), [`G_DoLoadLevel`](progs.doomgeneric.g_game.c.md#g_doloadlevel), [`G_PlayerFinishLevel`](progs.doomgeneric.g_game.c.md#g_playerfinishlevel), [`G_PlayerReborn`](progs.doomgeneric.g_game.c.md#g_playerreborn), [`I_Error`](progs.doomgeneric.i_system.c.md#i_error), [`MAXARGVS`](progs.doomgeneric.m_argv.c.md#maxargvs), [`M_ExtractFileBase`](progs.doomgeneric.m_misc.c.md#m_extractfilebase), [`SHA1_Final`](progs.doomgeneric.sha1.c.md#sha1_final), [`WritePCXfile`](progs.doomgeneric.v_video.c.md#writepcxfile), [`W_GenerateHashTable`](progs.doomgeneric.w_wad.c.md#w_generatehashtable), [`pf_window_close`](progs.freedomui.platform_minios.c.md#pf_window_close) and 12 more

---

<a id="memcmp"></a>

### `memcmp`

`function` | [arch/common/libc/string.h:8](../../arch/common/libc/string.h#L8)

```c
int memcmp(const void *a, const void *b, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `void *` |  |  |
| `b` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`frames`](progs.pokemon.platform_minios.c.md#frames), [`gb_platform_present_framebuffer`](progs.pokemon.platform_minios.c.md#gb_platform_present_framebuffer), [`main`](progs.src.lxpair.c.md#main), [`main`](progs.src.lxpty.c.md#main)

---

<a id="strlen"></a>

### `strlen`

`function` | [arch/common/libc/string.h:9](../../arch/common/libc/string.h#L9)

```c
size_t strlen(const char *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `size_t`

*Called by:* [`PrintDehackedBanners`](progs.doomgeneric.d_main.c.md#printdehackedbanners), [`DG_SetWindowTitle`](progs.doomgeneric.doomgeneric_xlib.c.md#dg_setwindowtitle), [`G_RecordDemo`](progs.doomgeneric.g_game.c.md#g_recorddemo), [`I_Error`](progs.doomgeneric.i_system.c.md#i_error), [`I_PrintBanner`](progs.doomgeneric.i_system.c.md#i_printbanner), [`cht_CheckCheat`](progs.doomgeneric.m_cheat.c.md#cht_checkcheat), [`M_ExtractFileBase`](progs.doomgeneric.m_misc.c.md#m_extractfilebase), [`M_OEMToUTF8`](progs.doomgeneric.m_misc.c.md#m_oemtoutf8), [`M_StrCaseStr`](progs.doomgeneric.m_misc.c.md#m_strcasestr), [`M_StringConcat`](progs.doomgeneric.m_misc.c.md#m_stringconcat), [`M_StringCopy`](progs.doomgeneric.m_misc.c.md#m_stringcopy), [`M_StringDuplicate`](progs.doomgeneric.m_misc.c.md#m_stringduplicate) and 12 more

---

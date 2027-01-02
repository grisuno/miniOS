# `progs/src/bx3d.h`

> Source: [progs/src/bx3d.h:1](../../progs/src/bx3d.h#L1) | language `h` | coverage 3.3% | [API index](../index.md)

bx3d.h - BX3D pre-rendered tile-view engine for MiniOS CVM games.

## Contents

- **Functions:** [`attribute`](#attribute), [`bx_kbd_raw`](#bx_kbd_raw), [`bx_time`](#bx_time), [`bx_wait`](#bx_wait), [`bx_vga_mode`](#bx_vga_mode), [`bx_gfx_present`](#bx_gfx_present), [`bx_gfx_zoom`](#bx_gfx_zoom), [`bx_gfx_palette`](#bx_gfx_palette), [`bx_gfx_blit`](#bx_gfx_blit), [`bx_gfx_title`](#bx_gfx_title), [`bx_pcspk_init`](#bx_pcspk_init), [`bx_pcspk_tone`](#bx_pcspk_tone), [`bx_pcspk_vol`](#bx_pcspk_vol), [`fopen`](#fopen), [`fclose`](#fclose), [`fread`](#fread), [`fseek`](#fseek), [`ftell`](#ftell), [`rewind`](#rewind), [`malloc`](#malloc), [`free`](#free), [`memcpy`](#memcpy), [`memset`](#memset), [`memcmp`](#memcmp), [`bx_rd32`](#bx_rd32), [`bx_rd16`](#bx_rd16), [`bx_init`](#bx_init), [`bx_views`](#bx_views), [`bx_libs`](#bx_libs), [`bx_views_per_lib`](#bx_views_per_lib), [`bx_sprites`](#bx_sprites), [`bx_framebuffer`](#bx_framebuffer), [`bx_palette`](#bx_palette), [`bx_meta`](#bx_meta), [`bx_start`](#bx_start), [`bx_stop`](#bx_stop), [`bx_sfx_stop`](#bx_sfx_stop), [`bx_sfx`](#bx_sfx), [`bx_sfx_poll`](#bx_sfx_poll), [`bx_sfx_active`](#bx_sfx_active), [`bx_quit`](#bx_quit), [`bx_present`](#bx_present), [`bx_now`](#bx_now), [`bx_wait_until`](#bx_wait_until), [`bx_drain_keys`](#bx_drain_keys), [`bx_poll`](#bx_poll), [`bx_down`](#bx_down), [`bx_hit`](#bx_hit), [`bx_flush_hits`](#bx_flush_hits), [`bx_clear`](#bx_clear), [`bx_fill`](#bx_fill), [`bx_render_view`](#bx_render_view), [`bx_sprite_pixels`](#bx_sprite_pixels), [`bx_draw_sprite`](#bx_draw_sprite), [`bx_text`](#bx_text), [`bx_text_centered`](#bx_text_centered), [`bx_parse_int`](#bx_parse_int)
- **Macros:** [`BX_W`](#bx_w), [`BX_CW`](#bx_cw), [`BX_CH`](#bx_ch), [`BX_CELLS`](#bx_cells), [`BX_VIEW_BYTES`](#bx_view_bytes), [`BX_GLYPHS`](#bx_glyphs), [`BX_GLYPH_BYTES`](#bx_glyph_bytes), [`BX_LIB_BYTES`](#bx_lib_bytes), [`BX_PAL_BYTES`](#bx_pal_bytes), [`BX_HDR_BYTES`](#bx_hdr_bytes), [`BX_ATTR_REV`](#bx_attr_rev), [`BX_ATTR_ALT`](#bx_attr_alt), [`BX_TRANSPARENT`](#bx_transparent), [`BX_KEY_ESC`](#bx_key_esc), [`BX_KEY_W`](#bx_key_w), [`BX_KEY_A`](#bx_key_a), [`BX_KEY_S`](#bx_key_s), [`BX_KEY_D`](#bx_key_d), [`BX_KEY_Q`](#bx_key_q), [`BX_KEY_E`](#bx_key_e), [`BX_KEY_R`](#bx_key_r), [`BX_KEY_F`](#bx_key_f), [`BX_KEY_SPACE`](#bx_key_space), [`BX_KEY_ENTER`](#bx_key_enter), [`BX_KEY_UP`](#bx_key_up), [`BX_KEY_DOWN`](#bx_key_down), [`BX_KEY_LEFT`](#bx_key_left), [`BX_KEY_RIGHT`](#bx_key_right), [`BX_KEY_1`](#bx_key_1), [`BX_KEY_2`](#bx_key_2), [`BX_KEY_3`](#bx_key_3), [`BX_KEY_4`](#bx_key_4), [`BX_KEY_5`](#bx_key_5)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_progs_src_bx3d_h__bx_init(["bx_init"])
    n_progs_src_bx3d_h__bx_rd32(["bx_rd32"])
    n_progs_src_bx3d_h__fclose(["fclose"])
    n_progs_src_bx3d_h__fopen(["fopen"])
    n_progs_src_bx3d_h__fread(["fread"])
    n_progs_src_bx3d_h__free(["free"])
    n_progs_src_bx3d_h__fseek(["fseek"])
    n_progs_src_bx3d_h__ftell(["ftell"])
    n_progs_src_bx3d_h__malloc(["malloc"])
    n_progs_src_bx3d_h__rewind(["rewind"])
    n_progs_src_bx3d_h__bx_start(["bx_start"])
    n_progs_src_bx3d_h__bx_gfx_palette(["bx_gfx_palette"])
    n_progs_src_bx3d_h__bx_gfx_title(["bx_gfx_title"])
    n_progs_src_bx3d_h__bx_gfx_zoom(["bx_gfx_zoom"])
    n_progs_src_bx3d_h__bx_kbd_raw(["bx_kbd_raw"])
    n_progs_src_bx3d_h__bx_pcspk_init(["bx_pcspk_init"])
    n_progs_src_bx3d_h__bx_vga_mode(["bx_vga_mode"])
    n_progs_src_bx3d_h__bx_stop(["bx_stop"])
    n_progs_src_bx3d_h__bx_sfx_stop(["bx_sfx_stop"])
    n_progs_src_bx3d_h__bx_pcspk_tone(["bx_pcspk_tone"])
    n_progs_src_bx3d_h__bx_sfx(["bx_sfx"])
    n_progs_src_bx3d_h__bx_now(["bx_now"])
    n_progs_src_bx3d_h__bx_sfx_poll(["bx_sfx_poll"])
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__bx_rd32
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__fclose
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__fopen
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__fread
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__free
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__fseek
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__ftell
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__malloc
    n_progs_src_bx3d_h__bx_init --> n_progs_src_bx3d_h__rewind
    n_progs_src_bx3d_h__bx_start --> n_progs_src_bx3d_h__bx_gfx_palette
    n_progs_src_bx3d_h__bx_start --> n_progs_src_bx3d_h__bx_gfx_title
    n_progs_src_bx3d_h__bx_start --> n_progs_src_bx3d_h__bx_gfx_zoom
    n_progs_src_bx3d_h__bx_start --> n_progs_src_bx3d_h__bx_kbd_raw
    n_progs_src_bx3d_h__bx_start --> n_progs_src_bx3d_h__bx_pcspk_init
    n_progs_src_bx3d_h__bx_start --> n_progs_src_bx3d_h__bx_vga_mode
    n_progs_src_bx3d_h__bx_stop --> n_progs_src_bx3d_h__bx_gfx_zoom
    n_progs_src_bx3d_h__bx_stop --> n_progs_src_bx3d_h__bx_kbd_raw
    n_progs_src_bx3d_h__bx_stop --> n_progs_src_bx3d_h__bx_sfx_stop
    n_progs_src_bx3d_h__bx_sfx_stop --> n_progs_src_bx3d_h__bx_pcspk_tone
    n_progs_src_bx3d_h__bx_sfx --> n_progs_src_bx3d_h__bx_now
    n_progs_src_bx3d_h__bx_sfx --> n_progs_src_bx3d_h__bx_pcspk_tone
    n_progs_src_bx3d_h__bx_sfx --> n_progs_src_bx3d_h__bx_sfx_stop
    n_progs_src_bx3d_h__bx_sfx_poll --> n_progs_src_bx3d_h__bx_now
    n_progs_src_bx3d_h__bx_sfx_poll --> n_progs_src_bx3d_h__bx_sfx_stop
```

## Functions

<a id="attribute"></a>

### `attribute`

`function` | [progs/src/bx3d.h:5](../../progs/src/bx3d.h#L5)

```c
* shared glyph code plus one attribute (ink colour, inverted bit, glyph * page). A view is a 40x25 cell map, so playback is a tile copy instead of * real-time 3D. The CVM host natives (bx_*) bridge gr
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `colour` | `ink` |  |  |
| `bit` | `inverted` |  |  |
| `page` | `glyph *` |  |  |

**Returns:** `* shared glyph code plus one`

---

<a id="bx_kbd_raw"></a>

### `bx_kbd_raw`

`function` | [progs/src/bx3d.h:67](../../progs/src/bx3d.h#L67)

```c
long bx_kbd_raw(long on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `long` |  |  |

**Returns:** `long`

*Called by:* [`bx_start`](#bx_start), [`bx_stop`](#bx_stop)

---

<a id="bx_time"></a>

### `bx_time`

`function` | [progs/src/bx3d.h:68](../../progs/src/bx3d.h#L68)

```c
long bx_time(void);
```

**Returns:** `long`

*Called by:* [`bx_now`](#bx_now)

---

<a id="bx_wait"></a>

### `bx_wait`

`function` | [progs/src/bx3d.h:69](../../progs/src/bx3d.h#L69)

```c
long bx_wait(long deadline_ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `deadline_ms` | `long` |  |  |

**Returns:** `long`

*Called by:* [`bx_wait_until`](#bx_wait_until)

---

<a id="bx_vga_mode"></a>

### `bx_vga_mode`

`function` | [progs/src/bx3d.h:70](../../progs/src/bx3d.h#L70)

```c
long bx_vga_mode(long on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `long` |  |  |

**Returns:** `long`

*Called by:* [`bx_start`](#bx_start)

---

<a id="bx_gfx_present"></a>

### `bx_gfx_present`

`function` | [progs/src/bx3d.h:71](../../progs/src/bx3d.h#L71)

```c
long bx_gfx_present(void);
```

**Returns:** `long`

*Called by:* [`bx_present`](#bx_present)

---

<a id="bx_gfx_zoom"></a>

### `bx_gfx_zoom`

`function` | [progs/src/bx3d.h:72](../../progs/src/bx3d.h#L72)

```c
long bx_gfx_zoom(long v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `long` |  |  |

**Returns:** `long`

*Called by:* [`bx_start`](#bx_start), [`bx_stop`](#bx_stop)

---

<a id="bx_gfx_palette"></a>

### `bx_gfx_palette`

`function` | [progs/src/bx3d.h:73](../../progs/src/bx3d.h#L73)

```c
long bx_gfx_palette(unsigned char *pal);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pal` | `unsigned char *` |  |  |

**Returns:** `long`

*Called by:* [`bx_start`](#bx_start)

---

<a id="bx_gfx_blit"></a>

### `bx_gfx_blit`

`function` | [progs/src/bx3d.h:74](../../progs/src/bx3d.h#L74)

```c
long bx_gfx_blit(unsigned char *fb);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fb` | `unsigned char *` |  |  |

**Returns:** `long`

*Called by:* [`bx_present`](#bx_present)

---

<a id="bx_gfx_title"></a>

### `bx_gfx_title`

`function` | [progs/src/bx3d.h:75](../../progs/src/bx3d.h#L75)

```c
long bx_gfx_title(char *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `char *` |  |  |

**Returns:** `long`

*Called by:* [`bx_start`](#bx_start)

---

<a id="bx_pcspk_init"></a>

### `bx_pcspk_init`

`function` | [progs/src/bx3d.h:76](../../progs/src/bx3d.h#L76)

```c
long bx_pcspk_init(void);
```

**Returns:** `long`

*Called by:* [`bx_start`](#bx_start)

---

<a id="bx_pcspk_tone"></a>

### `bx_pcspk_tone`

`function` | [progs/src/bx3d.h:77](../../progs/src/bx3d.h#L77)

```c
long bx_pcspk_tone(long f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `long` |  |  |

**Returns:** `long`

*Called by:* [`bx_sfx`](#bx_sfx), [`bx_sfx_stop`](#bx_sfx_stop), [`tr_new_game`](progs.src.trench.c.md#tr_new_game), [`tr_sfx`](progs.src.trench.c.md#tr_sfx), [`tr_sfx_poll`](progs.src.trench.c.md#tr_sfx_poll)

---

<a id="bx_pcspk_vol"></a>

### `bx_pcspk_vol`

`function` | [progs/src/bx3d.h:78](../../progs/src/bx3d.h#L78)

```c
long bx_pcspk_vol(long v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `long` |  |  |

**Returns:** `long`

---

<a id="fopen"></a>

### `fopen`

`function` | [progs/src/bx3d.h:80](../../progs/src/bx3d.h#L80)

```c
void *fopen();
```

**Returns:** `void *`

*Called by:* [`bx_init`](#bx_init)

---

<a id="fclose"></a>

### `fclose`

`function` | [progs/src/bx3d.h:81](../../progs/src/bx3d.h#L81)

```c
int fclose();
```

**Returns:** `int`

*Called by:* [`bx_init`](#bx_init)

---

<a id="fread"></a>

### `fread`

`function` | [progs/src/bx3d.h:82](../../progs/src/bx3d.h#L82)

```c
int fread();
```

**Returns:** `int`

*Called by:* [`bx_init`](#bx_init)

---

<a id="fseek"></a>

### `fseek`

`function` | [progs/src/bx3d.h:83](../../progs/src/bx3d.h#L83)

```c
int fseek();
```

**Returns:** `int`

*Called by:* [`bx_init`](#bx_init)

---

<a id="ftell"></a>

### `ftell`

`function` | [progs/src/bx3d.h:84](../../progs/src/bx3d.h#L84)

```c
long ftell();
```

**Returns:** `long`

*Called by:* [`bx_init`](#bx_init)

---

<a id="rewind"></a>

### `rewind`

`function` | [progs/src/bx3d.h:85](../../progs/src/bx3d.h#L85)

```c
void rewind();
```

*Called by:* [`bx_init`](#bx_init)

---

<a id="malloc"></a>

### `malloc`

`function` | [progs/src/bx3d.h:86](../../progs/src/bx3d.h#L86)

```c
void *malloc();
```

/** Docstring: Allocator names vendored code redirects to the kernel heap. ifndef PORT_LIBC_STDLIB_H define PORT_LIBC_STDLIB_H include <stddef.h>

**Returns:** `void *`

> **Inherited:** Documentation from [`malloc`](#malloc) (arch/common/libc/stdlib.h:5).

*Called by:* [`bx_init`](#bx_init)

---

<a id="free"></a>

### `free`

`function` | [progs/src/bx3d.h:87](../../progs/src/bx3d.h#L87)

```c
void free();
```

*Called by:* [`bx_init`](#bx_init)

---

<a id="memcpy"></a>

### `memcpy`

`function` | [progs/src/bx3d.h:88](../../progs/src/bx3d.h#L88)

```c
void *memcpy();
```

/** Docstring: Memory and string functions the kernel provides (kernel/string.c). ifndef PORT_LIBC_STRING_H define PORT_LIBC_STRING_H include <stddef.h>

**Returns:** `void *`

> **Inherited:** Documentation from [`memcpy`](#memcpy) (arch/common/libc/string.h:5).

---

<a id="memset"></a>

### `memset`

`function` | [progs/src/bx3d.h:89](../../progs/src/bx3d.h#L89)

```c
void *memset();
```

**Returns:** `void *`

*Called by:* [`bx_clear`](#bx_clear)

---

<a id="memcmp"></a>

### `memcmp`

`function` | [progs/src/bx3d.h:90](../../progs/src/bx3d.h#L90)

```c
int memcmp();
```

**Returns:** `int`

---

<a id="bx_rd32"></a>

### `bx_rd32`

`function` | [progs/src/bx3d.h:122](../../progs/src/bx3d.h#L122)

```c
unsigned int bx_rd32(unsigned char *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned char *` |  |  |

**Returns:** `unsigned int`

*Called by:* [`bx_init`](#bx_init), [`main`](progs.src.bxexplore.c.md#main)

---

<a id="bx_rd16"></a>

### `bx_rd16`

`function` | [progs/src/bx3d.h:127](../../progs/src/bx3d.h#L127)

```c
int bx_rd16(unsigned char *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `unsigned char *` |  |  |

**Returns:** `int`

*Called by:* [`bx_sprite_pixels`](#bx_sprite_pixels)

---

<a id="bx_init"></a>

### `bx_init`

`function` | [progs/src/bx3d.h:131](../../progs/src/bx3d.h#L131)

```c
int bx_init(char *path)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`bx_rd32`](#bx_rd32), [`fclose`](#fclose), [`fopen`](#fopen), [`fread`](#fread), [`free`](#free), [`fseek`](#fseek), [`ftell`](#ftell), [`malloc`](#malloc), [`rewind`](#rewind)

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bx3d_probe.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_views"></a>

### `bx_views`

`function` | [progs/src/bx3d.h:210](../../progs/src/bx3d.h#L210)

```c
int bx_views(void)
```

**Returns:** `int`

*Called by:* [`main`](progs.src.bx3d_probe.c.md#main), [`main`](progs.src.ride.c.md#main)

---

<a id="bx_libs"></a>

### `bx_libs`

`function` | [progs/src/bx3d.h:211](../../progs/src/bx3d.h#L211)

```c
int bx_libs(void)
```

**Returns:** `int`

*Called by:* [`main`](progs.src.bx3d_probe.c.md#main)

---

<a id="bx_views_per_lib"></a>

### `bx_views_per_lib`

`function` | [progs/src/bx3d.h:212](../../progs/src/bx3d.h#L212)

```c
int bx_views_per_lib(void)
```

**Returns:** `int`

---

<a id="bx_sprites"></a>

### `bx_sprites`

`function` | [progs/src/bx3d.h:213](../../progs/src/bx3d.h#L213)

```c
int bx_sprites(void)
```

**Returns:** `int`

*Called by:* [`main`](progs.src.bx3d_probe.c.md#main)

---

<a id="bx_framebuffer"></a>

### `bx_framebuffer`

`function` | [progs/src/bx3d.h:214](../../progs/src/bx3d.h#L214)

```c
unsigned char *bx_framebuffer(void)
```

**Returns:** `unsigned char *`

---

<a id="bx_palette"></a>

### `bx_palette`

`function` | [progs/src/bx3d.h:215](../../progs/src/bx3d.h#L215)

```c
unsigned char *bx_palette(void)
```

**Returns:** `unsigned char *`

---

<a id="bx_meta"></a>

### `bx_meta`

`function` | [progs/src/bx3d.h:216](../../progs/src/bx3d.h#L216)

```c
unsigned char *bx_meta(void)
```

**Returns:** `unsigned char *`

*Called by:* [`main`](progs.src.bxexplore.c.md#main)

---

<a id="bx_start"></a>

### `bx_start`

`function` | [progs/src/bx3d.h:221](../../progs/src/bx3d.h#L221)

```c
void bx_start(char *title)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `title` | `char *` |  |  |

*Calls:* [`bx_gfx_palette`](#bx_gfx_palette), [`bx_gfx_title`](#bx_gfx_title), [`bx_gfx_zoom`](#bx_gfx_zoom), [`bx_kbd_raw`](#bx_kbd_raw), [`bx_pcspk_init`](#bx_pcspk_init), [`bx_vga_mode`](#bx_vga_mode)

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bx3d_probe.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_stop"></a>

### `bx_stop`

`function` | [progs/src/bx3d.h:238](../../progs/src/bx3d.h#L238)

```c
void bx_stop(void)
```

*Calls:* [`bx_gfx_zoom`](#bx_gfx_zoom), [`bx_kbd_raw`](#bx_kbd_raw), [`bx_sfx_stop`](#bx_sfx_stop)

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bx3d_probe.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_sfx_stop"></a>

### `bx_sfx_stop`

`function` | [progs/src/bx3d.h:244](../../progs/src/bx3d.h#L244)

```c
void bx_sfx_stop(void)
```

*Calls:* [`bx_pcspk_tone`](#bx_pcspk_tone)

*Called by:* [`bob_reset`](progs.src.bob.c.md#bob_reset), [`bob_selftest`](progs.src.bob.c.md#bob_selftest), [`bx_sfx`](#bx_sfx), [`bx_sfx_poll`](#bx_sfx_poll), [`bx_stop`](#bx_stop), [`main`](progs.src.bxexplore.c.md#main)

---

<a id="bx_sfx"></a>

### `bx_sfx`

`function` | [progs/src/bx3d.h:249](../../progs/src/bx3d.h#L249)

```c
void bx_sfx(long freq, long ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `freq` | `long` |  |  |
| `ms` | `long` |  |  |

*Calls:* [`bx_now`](#bx_now), [`bx_pcspk_tone`](#bx_pcspk_tone), [`bx_sfx_stop`](#bx_sfx_stop)

*Called by:* [`bob_action`](progs.src.bob.c.md#bob_action), [`bob_pickups`](progs.src.bob.c.md#bob_pickups), [`bob_selftest`](progs.src.bob.c.md#bob_selftest), [`ex_step`](progs.src.bxexplore.c.md#ex_step)

---

<a id="bx_sfx_poll"></a>

### `bx_sfx_poll`

`function` | [progs/src/bx3d.h:258](../../progs/src/bx3d.h#L258)

```c
void bx_sfx_poll(void)
```

*Calls:* [`bx_now`](#bx_now), [`bx_sfx_stop`](#bx_sfx_stop)

*Called by:* [`bob_selftest`](progs.src.bob.c.md#bob_selftest), [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bxexplore.c.md#main)

---

<a id="bx_sfx_active"></a>

### `bx_sfx_active`

`function` | [progs/src/bx3d.h:263](../../progs/src/bx3d.h#L263)

```c
int bx_sfx_active(void)
```

**Returns:** `int`

*Called by:* [`bob_selftest`](progs.src.bob.c.md#bob_selftest)

---

<a id="bx_quit"></a>

### `bx_quit`

`function` | [progs/src/bx3d.h:265](../../progs/src/bx3d.h#L265)

```c
int bx_quit(void)
```

**Returns:** `int`

*Calls:* [`bx_hit`](#bx_hit)

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_present"></a>

### `bx_present`

`function` | [progs/src/bx3d.h:270](../../progs/src/bx3d.h#L270)

```c
void bx_present(void)
```

*Calls:* [`bx_gfx_blit`](#bx_gfx_blit), [`bx_gfx_present`](#bx_gfx_present)

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bx3d_probe.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_now"></a>

### `bx_now`

`function` | [progs/src/bx3d.h:275](../../progs/src/bx3d.h#L275)

```c
long bx_now(void)
```

**Returns:** `long`

*Calls:* [`bx_time`](#bx_time)

*Called by:* [`bob_selftest`](progs.src.bob.c.md#bob_selftest), [`main`](progs.src.bob.c.md#main), [`bx_sfx`](#bx_sfx), [`bx_sfx_poll`](#bx_sfx_poll), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main), [`tr_sfx`](progs.src.trench.c.md#tr_sfx), [`tr_sfx_poll`](progs.src.trench.c.md#tr_sfx_poll)

---

<a id="bx_wait_until"></a>

### `bx_wait_until`

`function` | [progs/src/bx3d.h:276](../../progs/src/bx3d.h#L276)

```c
long bx_wait_until(long deadline_ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `deadline_ms` | `long` |  |  |

**Returns:** `long`

*Calls:* [`bx_wait`](#bx_wait)

*Called by:* [`bob_selftest`](progs.src.bob.c.md#bob_selftest), [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_drain_keys"></a>

### `bx_drain_keys`

`function` | [progs/src/bx3d.h:278](../../progs/src/bx3d.h#L278)

```c
void bx_drain_keys(void)
```

---

<a id="bx_poll"></a>

### `bx_poll`

`function` | [progs/src/bx3d.h:287](../../progs/src/bx3d.h#L287)

```c
void bx_poll(void)
```

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_down"></a>

### `bx_down`

`function` | [progs/src/bx3d.h:324](../../progs/src/bx3d.h#L324)

```c
int bx_down(long code)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `long` |  |  |

**Returns:** `int`

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`tr_controls`](progs.src.trench.c.md#tr_controls), [`tr_held_fire`](progs.src.trench.c.md#tr_held_fire)

---

<a id="bx_hit"></a>

### `bx_hit`

`function` | [progs/src/bx3d.h:329](../../progs/src/bx3d.h#L329)

```c
int bx_hit(long code)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `long` |  |  |

**Returns:** `int`

*Called by:* [`main`](progs.src.bob.c.md#main), [`bx_quit`](#bx_quit), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_flush_hits"></a>

### `bx_flush_hits`

`function` | [progs/src/bx3d.h:335](../../progs/src/bx3d.h#L335)

```c
void bx_flush_hits(void)
```

*Called by:* [`main`](progs.src.trench.c.md#main)

---

<a id="bx_clear"></a>

### `bx_clear`

`function` | [progs/src/bx3d.h:340](../../progs/src/bx3d.h#L340)

```c
void bx_clear(int col)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `col` | `int` |  |  |

*Calls:* [`memset`](#memset)

*Called by:* [`tr_hud`](progs.src.trench.c.md#tr_hud)

---

<a id="bx_fill"></a>

### `bx_fill`

`function` | [progs/src/bx3d.h:344](../../progs/src/bx3d.h#L344)

```c
void bx_fill(int x0, int y0, int w, int h, int col)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x0` | `int` |  |  |
| `y0` | `int` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `col` | `int` |  |  |

*Called by:* [`bob_hud`](progs.src.bob.c.md#bob_hud), [`ex_hud`](progs.src.bxexplore.c.md#ex_hud), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main), [`tr_draw_bolts`](progs.src.trench.c.md#tr_draw_bolts), [`tr_draw_pods`](progs.src.trench.c.md#tr_draw_pods), [`tr_hud`](progs.src.trench.c.md#tr_hud)

---

<a id="bx_render_view"></a>

### `bx_render_view`

`function` | [progs/src/bx3d.h:357](../../progs/src/bx3d.h#L357)

```c
void bx_render_view(int view)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view` | `int` |  |  |

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bx3d_probe.c.md#main), [`main`](progs.src.bxexplore.c.md#main), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

<a id="bx_sprite_pixels"></a>

### `bx_sprite_pixels`

`function` | [progs/src/bx3d.h:427](../../progs/src/bx3d.h#L427)

```c
unsigned char *bx_sprite_pixels(int id, int *pw, int *ph)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |
| `pw` | `int *` |  |  |
| `ph` | `int *` |  |  |

**Returns:** `unsigned char *`

*Calls:* [`bx_rd16`](#bx_rd16)

*Called by:* [`bob_draw_entities`](progs.src.bob.c.md#bob_draw_entities), [`main`](progs.src.bob.c.md#main), [`bx_draw_sprite`](#bx_draw_sprite), [`ex_draw_sprites`](progs.src.bxexplore.c.md#ex_draw_sprites), [`main`](progs.src.trench.c.md#main), [`tr_draw_orbs`](progs.src.trench.c.md#tr_draw_orbs), [`tr_draw_pods`](progs.src.trench.c.md#tr_draw_pods), [`tr_draw_vent`](progs.src.trench.c.md#tr_draw_vent)

---

<a id="bx_draw_sprite"></a>

### `bx_draw_sprite`

`function` | [progs/src/bx3d.h:451](../../progs/src/bx3d.h#L451)

```c
void bx_draw_sprite(int id, int dx, int dy)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `int` |  |  |
| `dx` | `int` |  |  |
| `dy` | `int` |  |  |

*Calls:* [`bx_sprite_pixels`](#bx_sprite_pixels)

*Called by:* [`bob_draw_entities`](progs.src.bob.c.md#bob_draw_entities), [`main`](progs.src.bob.c.md#main), [`ex_draw_sprites`](progs.src.bxexplore.c.md#ex_draw_sprites), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main), [`tr_draw_orbs`](progs.src.trench.c.md#tr_draw_orbs), [`tr_draw_pods`](progs.src.trench.c.md#tr_draw_pods), [`tr_draw_vent`](progs.src.trench.c.md#tr_draw_vent)

---

<a id="bx_text"></a>

### `bx_text`

`function` | [progs/src/bx3d.h:469](../../progs/src/bx3d.h#L469)

```c
void bx_text(int x, int y, char *s, int col)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `int` |  |  |
| `y` | `int` |  |  |
| `s` | `char *` |  |  |
| `col` | `int` |  |  |

*Called by:* [`bob_hud`](progs.src.bob.c.md#bob_hud), [`bx_text_centered`](#bx_text_centered), [`main`](progs.src.bx3d_probe.c.md#main), [`ex_hud`](progs.src.bxexplore.c.md#ex_hud), [`main`](progs.src.ride.c.md#main), [`tr_hud`](progs.src.trench.c.md#tr_hud)

---

<a id="bx_text_centered"></a>

### `bx_text_centered`

`function` | [progs/src/bx3d.h:493](../../progs/src/bx3d.h#L493)

```c
void bx_text_centered(int y, char *s, int col)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `y` | `int` |  |  |
| `s` | `char *` |  |  |
| `col` | `int` |  |  |

*Calls:* [`bx_text`](#bx_text)

*Called by:* [`bob_hud`](progs.src.bob.c.md#bob_hud), [`ex_hud`](progs.src.bxexplore.c.md#ex_hud), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main), [`tr_hud`](progs.src.trench.c.md#tr_hud)

---

<a id="bx_parse_int"></a>

### `bx_parse_int`

`function` | [progs/src/bx3d.h:500](../../progs/src/bx3d.h#L500)

```c
int bx_parse_int(char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`main`](progs.src.bob.c.md#main), [`main`](progs.src.bx3d_probe.c.md#main), [`ex_parse_args`](progs.src.bxexplore.c.md#ex_parse_args), [`main`](progs.src.ride.c.md#main), [`main`](progs.src.trench.c.md#main)

---

## Macros

<a id="bx_w"></a>

### `BX_W`

`macro` | [progs/src/bx3d.h:30](../../progs/src/bx3d.h#L30)

```c
#define BX_W
```

---

<a id="bx_cw"></a>

### `BX_CW`

`macro` | [progs/src/bx3d.h:32](../../progs/src/bx3d.h#L32)

```c
#define BX_CW
```

---

<a id="bx_ch"></a>

### `BX_CH`

`macro` | [progs/src/bx3d.h:33](../../progs/src/bx3d.h#L33)

```c
#define BX_CH
```

---

<a id="bx_cells"></a>

### `BX_CELLS`

`macro` | [progs/src/bx3d.h:34](../../progs/src/bx3d.h#L34)

```c
#define BX_CELLS
```

---

<a id="bx_view_bytes"></a>

### `BX_VIEW_BYTES`

`macro` | [progs/src/bx3d.h:35](../../progs/src/bx3d.h#L35)

```c
#define BX_VIEW_BYTES
```

---

<a id="bx_glyphs"></a>

### `BX_GLYPHS`

`macro` | [progs/src/bx3d.h:36](../../progs/src/bx3d.h#L36)

```c
#define BX_GLYPHS
```

---

<a id="bx_glyph_bytes"></a>

### `BX_GLYPH_BYTES`

`macro` | [progs/src/bx3d.h:37](../../progs/src/bx3d.h#L37)

```c
#define BX_GLYPH_BYTES
```

---

<a id="bx_lib_bytes"></a>

### `BX_LIB_BYTES`

`macro` | [progs/src/bx3d.h:38](../../progs/src/bx3d.h#L38)

```c
#define BX_LIB_BYTES
```

---

<a id="bx_pal_bytes"></a>

### `BX_PAL_BYTES`

`macro` | [progs/src/bx3d.h:39](../../progs/src/bx3d.h#L39)

```c
#define BX_PAL_BYTES
```

---

<a id="bx_hdr_bytes"></a>

### `BX_HDR_BYTES`

`macro` | [progs/src/bx3d.h:40](../../progs/src/bx3d.h#L40)

```c
#define BX_HDR_BYTES
```

---

<a id="bx_attr_rev"></a>

### `BX_ATTR_REV`

`macro` | [progs/src/bx3d.h:41](../../progs/src/bx3d.h#L41)

```c
#define BX_ATTR_REV
```

---

<a id="bx_attr_alt"></a>

### `BX_ATTR_ALT`

`macro` | [progs/src/bx3d.h:42](../../progs/src/bx3d.h#L42)

```c
#define BX_ATTR_ALT
```

---

<a id="bx_transparent"></a>

### `BX_TRANSPARENT`

`macro` | [progs/src/bx3d.h:43](../../progs/src/bx3d.h#L43)

```c
#define BX_TRANSPARENT
```

---

<a id="bx_key_esc"></a>

### `BX_KEY_ESC`

`macro` | [progs/src/bx3d.h:45](../../progs/src/bx3d.h#L45)

```c
#define BX_KEY_ESC
```

---

<a id="bx_key_w"></a>

### `BX_KEY_W`

`macro` | [progs/src/bx3d.h:46](../../progs/src/bx3d.h#L46)

```c
#define BX_KEY_W
```

---

<a id="bx_key_a"></a>

### `BX_KEY_A`

`macro` | [progs/src/bx3d.h:47](../../progs/src/bx3d.h#L47)

```c
#define BX_KEY_A
```

---

<a id="bx_key_s"></a>

### `BX_KEY_S`

`macro` | [progs/src/bx3d.h:48](../../progs/src/bx3d.h#L48)

```c
#define BX_KEY_S
```

---

<a id="bx_key_d"></a>

### `BX_KEY_D`

`macro` | [progs/src/bx3d.h:49](../../progs/src/bx3d.h#L49)

```c
#define BX_KEY_D
```

---

<a id="bx_key_q"></a>

### `BX_KEY_Q`

`macro` | [progs/src/bx3d.h:50](../../progs/src/bx3d.h#L50)

```c
#define BX_KEY_Q
```

---

<a id="bx_key_e"></a>

### `BX_KEY_E`

`macro` | [progs/src/bx3d.h:51](../../progs/src/bx3d.h#L51)

```c
#define BX_KEY_E
```

---

<a id="bx_key_r"></a>

### `BX_KEY_R`

`macro` | [progs/src/bx3d.h:52](../../progs/src/bx3d.h#L52)

```c
#define BX_KEY_R
```

---

<a id="bx_key_f"></a>

### `BX_KEY_F`

`macro` | [progs/src/bx3d.h:53](../../progs/src/bx3d.h#L53)

```c
#define BX_KEY_F
```

---

<a id="bx_key_space"></a>

### `BX_KEY_SPACE`

`macro` | [progs/src/bx3d.h:54](../../progs/src/bx3d.h#L54)

```c
#define BX_KEY_SPACE
```

---

<a id="bx_key_enter"></a>

### `BX_KEY_ENTER`

`macro` | [progs/src/bx3d.h:55](../../progs/src/bx3d.h#L55)

```c
#define BX_KEY_ENTER
```

---

<a id="bx_key_up"></a>

### `BX_KEY_UP`

`macro` | [progs/src/bx3d.h:56](../../progs/src/bx3d.h#L56)

```c
#define BX_KEY_UP
```

---

<a id="bx_key_down"></a>

### `BX_KEY_DOWN`

`macro` | [progs/src/bx3d.h:57](../../progs/src/bx3d.h#L57)

```c
#define BX_KEY_DOWN
```

---

<a id="bx_key_left"></a>

### `BX_KEY_LEFT`

`macro` | [progs/src/bx3d.h:58](../../progs/src/bx3d.h#L58)

```c
#define BX_KEY_LEFT
```

---

<a id="bx_key_right"></a>

### `BX_KEY_RIGHT`

`macro` | [progs/src/bx3d.h:59](../../progs/src/bx3d.h#L59)

```c
#define BX_KEY_RIGHT
```

---

<a id="bx_key_1"></a>

### `BX_KEY_1`

`macro` | [progs/src/bx3d.h:60](../../progs/src/bx3d.h#L60)

```c
#define BX_KEY_1
```

---

<a id="bx_key_2"></a>

### `BX_KEY_2`

`macro` | [progs/src/bx3d.h:61](../../progs/src/bx3d.h#L61)

```c
#define BX_KEY_2
```

---

<a id="bx_key_3"></a>

### `BX_KEY_3`

`macro` | [progs/src/bx3d.h:62](../../progs/src/bx3d.h#L62)

```c
#define BX_KEY_3
```

---

<a id="bx_key_4"></a>

### `BX_KEY_4`

`macro` | [progs/src/bx3d.h:63](../../progs/src/bx3d.h#L63)

```c
#define BX_KEY_4
```

---

<a id="bx_key_5"></a>

### `BX_KEY_5`

`macro` | [progs/src/bx3d.h:64](../../progs/src/bx3d.h#L64)

```c
#define BX_KEY_5
```

---

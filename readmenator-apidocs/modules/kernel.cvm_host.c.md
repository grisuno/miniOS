# `kernel/cvm_host.c`

> Source: [kernel/cvm_host.c:1](../../kernel/cvm_host.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`kout_sink`](#kout_sink)
- **Functions:** [`sys_minios_kbd`](#sys_minios_kbd), [`sys_minios_kbd_raw`](#sys_minios_kbd_raw), [`sys_minios_vga_mode`](#sys_minios_vga_mode), [`sys_minios_gfx_present`](#sys_minios_gfx_present), [`sys_minios_gfx_zoom`](#sys_minios_gfx_zoom), [`sys_minios_pcspk_vol`](#sys_minios_pcspk_vol), [`pcspk_init`](#pcspk_init), [`pcspk_tone`](#pcspk_tone), [`vga_fb_set_gfx_palette`](#vga_fb_set_gfx_palette), [`cvm_main`](#cvm_main)
- **Variables:** [`gfx_win_title`](#gfx_win_title)

## Structs

<a id="kout_sink"></a>

### `kout_sink`

`struct` | [kernel/cvm_host.c:413](../../kernel/cvm_host.c#L413)

```c
typedef struct
```

Output sink for kformat: a stream (FILE*) or a bounded buffer.

The buffer form follows the C library: at most cap-1 characters plus a terminating NUL are stored, while len keeps the length the whole format would have produced (what sprintf and snprintf return).

---

## Functions

<a id="sys_minios_kbd"></a>

### `sys_minios_kbd`

`function` `extern` | [kernel/cvm_host.c:19](../../kernel/cvm_host.c#L19)

```c
extern long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_minios_kbd_raw"></a>

### `sys_minios_kbd_raw`

`function` `extern` | [kernel/cvm_host.c:20](../../kernel/cvm_host.c#L20)

```c
extern long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_minios_vga_mode"></a>

### `sys_minios_vga_mode`

`function` `extern` | [kernel/cvm_host.c:21](../../kernel/cvm_host.c#L21)

```c
extern long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_minios_gfx_present"></a>

### `sys_minios_gfx_present`

`function` `extern` | [kernel/cvm_host.c:22](../../kernel/cvm_host.c#L22)

```c
extern long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_minios_gfx_zoom"></a>

### `sys_minios_gfx_zoom`

`function` `extern` | [kernel/cvm_host.c:23](../../kernel/cvm_host.c#L23)

```c
extern long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="sys_minios_pcspk_vol"></a>

### `sys_minios_pcspk_vol`

`function` `extern` | [kernel/cvm_host.c:24](../../kernel/cvm_host.c#L24)

```c
extern long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="pcspk_init"></a>

### `pcspk_init`

`function` `extern` | [kernel/cvm_host.c:25](../../kernel/cvm_host.c#L25)

```c
extern void pcspk_init(void);
```

========== PC speaker ==========

> **Inherited:** Documentation from [`pcspk_init`](#pcspk_init) (headers/kernel.h:938).

---

<a id="pcspk_tone"></a>

### `pcspk_tone`

`function` `extern` | [kernel/cvm_host.c:26](../../kernel/cvm_host.c#L26)

```c
extern void pcspk_tone(unsigned freq);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `freq` | `unsigned` |  |  |

---

<a id="vga_fb_set_gfx_palette"></a>

### `vga_fb_set_gfx_palette`

`function` `extern` | [kernel/cvm_host.c:27](../../kernel/cvm_host.c#L27)

```c
extern void vga_fb_set_gfx_palette(const unsigned char *pal);
```

Store the graphics program's 768-byte palette (SYS_PALETTE).

In 8-bit mode it is also programmed into the DAC; in true color it is only kept so the DOOM/Nuklear blits can expand their indexed back-buffers to RGB.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pal` | `unsigned char *` |  |  |

> **Inherited:** Documentation from [`vga_fb_set_gfx_palette`](#vga_fb_set_gfx_palette) (headers/vga_fb.h:53).

---

<a id="cvm_main"></a>

### `cvm_main`

`function` | [kernel/cvm_host.c:642](../../kernel/cvm_host.c#L642)

```c
int cvm_main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

---

## Variables

<a id="gfx_win_title"></a>

### `gfx_win_title`

`variable` `const` `extern` | [kernel/cvm_host.c:28](../../kernel/cvm_host.c#L28)

```c
extern const char *gfx_win_title;
```

---

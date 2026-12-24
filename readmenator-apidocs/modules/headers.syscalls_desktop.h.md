# `headers/syscalls_desktop.h`

> Source: [headers/syscalls_desktop.h:1](../../headers/syscalls_desktop.h#L1) | language `h` | coverage 8.7% | [API index](../index.md)

Docstring: Desktop system calls shared by the architectures

## Contents

- **Functions:** [`sys_minios_time`](#sys_minios_time), [`sys_minios_kbd`](#sys_minios_kbd), [`sys_minios_palette`](#sys_minios_palette), [`sys_minios_kbd_raw`](#sys_minios_kbd_raw), [`sys_minios_vga_mode`](#sys_minios_vga_mode), [`sys_minios_doom_frame`](#sys_minios_doom_frame), [`sys_minios_gfx_zoom`](#sys_minios_gfx_zoom), [`sys_minios_fb_info`](#sys_minios_fb_info), [`sys_minios_minfo`](#sys_minios_minfo), [`sys_minios_mouse`](#sys_minios_mouse), [`sys_minios_nk_frame`](#sys_minios_nk_frame), [`sys_minios_gfx_title`](#sys_minios_gfx_title), [`sys_minios_gfx_present`](#sys_minios_gfx_present), [`sys_minios_dir_list`](#sys_minios_dir_list), [`sys_minios_clip_set`](#sys_minios_clip_set), [`sys_minios_clip_get`](#sys_minios_clip_get), [`sys_minios_setting`](#sys_minios_setting), [`sys_minios_dns`](#sys_minios_dns), [`sys_minios_rtc`](#sys_minios_rtc), [`sys_minios_pcspk_vol`](#sys_minios_pcspk_vol), [`sys_minios_getc_raw`](#sys_minios_getc_raw), [`select_common`](#select_common)

## Functions

<a id="sys_minios_time"></a>

### `sys_minios_time`

`function` | [headers/syscalls_desktop.h:7](../../headers/syscalls_desktop.h#L7)

```c
long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_kbd"></a>

### `sys_minios_kbd`

`function` | [headers/syscalls_desktop.h:8](../../headers/syscalls_desktop.h#L8)

```c
long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_palette"></a>

### `sys_minios_palette`

`function` | [headers/syscalls_desktop.h:9](../../headers/syscalls_desktop.h#L9)

```c
long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6);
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

`function` | [headers/syscalls_desktop.h:10](../../headers/syscalls_desktop.h#L10)

```c
long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6);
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

`function` | [headers/syscalls_desktop.h:11](../../headers/syscalls_desktop.h#L11)

```c
long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_doom_frame"></a>

### `sys_minios_doom_frame`

`function` | [headers/syscalls_desktop.h:12](../../headers/syscalls_desktop.h#L12)

```c
long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6);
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

`function` | [headers/syscalls_desktop.h:13](../../headers/syscalls_desktop.h#L13)

```c
long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_fb_info"></a>

### `sys_minios_fb_info`

`function` | [headers/syscalls_desktop.h:14](../../headers/syscalls_desktop.h#L14)

```c
long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_minfo"></a>

### `sys_minios_minfo`

`function` | [headers/syscalls_desktop.h:15](../../headers/syscalls_desktop.h#L15)

```c
long sys_minios_minfo(long a1, long a2, long a3, long a4, long a5, long a6);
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

*Called by:* [`view`](kernel.syscalls_desktop.c.md#view)

---

<a id="sys_minios_mouse"></a>

### `sys_minios_mouse`

`function` | [headers/syscalls_desktop.h:16](../../headers/syscalls_desktop.h#L16)

```c
long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_nk_frame"></a>

### `sys_minios_nk_frame`

`function` | [headers/syscalls_desktop.h:17](../../headers/syscalls_desktop.h#L17)

```c
long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_gfx_title"></a>

### `sys_minios_gfx_title`

`function` | [headers/syscalls_desktop.h:18](../../headers/syscalls_desktop.h#L18)

```c
long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6);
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

`function` | [headers/syscalls_desktop.h:19](../../headers/syscalls_desktop.h#L19)

```c
long sys_minios_gfx_present(long a1, long a2, long a3, long a4, long a5, long a6);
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

*Called by:* [`DOOM_FRAME`](kernel.syscalls_desktop.c.md#doom_frame)

---

<a id="sys_minios_dir_list"></a>

### `sys_minios_dir_list`

`function` | [headers/syscalls_desktop.h:20](../../headers/syscalls_desktop.h#L20)

```c
long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_clip_set"></a>

### `sys_minios_clip_set`

`function` | [headers/syscalls_desktop.h:21](../../headers/syscalls_desktop.h#L21)

```c
long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_clip_get"></a>

### `sys_minios_clip_get`

`function` | [headers/syscalls_desktop.h:22](../../headers/syscalls_desktop.h#L22)

```c
long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_setting"></a>

### `sys_minios_setting`

`function` | [headers/syscalls_desktop.h:23](../../headers/syscalls_desktop.h#L23)

```c
long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_dns"></a>

### `sys_minios_dns`

`function` | [headers/syscalls_desktop.h:24](../../headers/syscalls_desktop.h#L24)

```c
long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_rtc"></a>

### `sys_minios_rtc`

`function` | [headers/syscalls_desktop.h:25](../../headers/syscalls_desktop.h#L25)

```c
long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6);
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

`function` | [headers/syscalls_desktop.h:26](../../headers/syscalls_desktop.h#L26)

```c
long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="sys_minios_getc_raw"></a>

### `sys_minios_getc_raw`

`function` | [headers/syscalls_desktop.h:27](../../headers/syscalls_desktop.h#L27)

```c
long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6);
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

<a id="select_common"></a>

### `select_common`

`function` | [headers/syscalls_desktop.h:31](../../headers/syscalls_desktop.h#L31)

```c
long select_common(long nfds, long rp, long wp, long ep, long tp, int pselect);
```

Docstring: Linux select (pselect 0, timeval written back) and pselect6 (pselect 1); in kernel/select.c.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nfds` | `long` |  |  |
| `rp` | `long` |  |  |
| `wp` | `long` |  |  |
| `ep` | `long` |  |  |
| `tp` | `long` |  |  |
| `pselect` | `int` |  |  |

**Returns:** `long`

---

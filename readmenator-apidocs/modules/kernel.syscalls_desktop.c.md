# `kernel/syscalls_desktop.c`

> Source: [kernel/syscalls_desktop.c:1](../../kernel/syscalls_desktop.c#L1) | language `c` | coverage 24.0% | [API index](../index.md)

Docstring: Native system calls of a desktop program: display, keyboard,

## Contents

- **Functions:** [`sys_minios_time`](#sys_minios_time), [`sys_minios_kbd`](#sys_minios_kbd), [`sys_minios_palette`](#sys_minios_palette), [`sys_minios_kbd_raw`](#sys_minios_kbd_raw), [`sys_minios_vga_mode`](#sys_minios_vga_mode), [`sys_minios_doom_frame`](#sys_minios_doom_frame), [`sys_minios_gfx_zoom`](#sys_minios_gfx_zoom), [`sys_minios_fb_info`](#sys_minios_fb_info), [`boot`](#boot), [`minfo_sleep_init`](#minfo_sleep_init), [`minfo_tick_wake`](#minfo_tick_wake), [`view`](#view), [`sys_minios_mouse`](#sys_minios_mouse), [`sys_minios_nk_frame`](#sys_minios_nk_frame), [`sys_minios_gfx_title`](#sys_minios_gfx_title), [`DOOM_FRAME`](#doom_frame), [`sys_minios_dir_list`](#sys_minios_dir_list), [`sys_minios_clip_set`](#sys_minios_clip_set), [`sys_minios_clip_get`](#sys_minios_clip_get), [`sys_minios_setting`](#sys_minios_setting), [`sys_minios_dns`](#sys_minios_dns), [`sys_minios_getc_raw`](#sys_minios_getc_raw), [`sys_minios_rtc`](#sys_minios_rtc), [`sys_minios_pcspk_vol`](#sys_minios_pcspk_vol)
- **Variables:** [`gfx_zoom_2x`](#gfx_zoom_2x), [`gfx_win_title`](#gfx_win_title)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_syscalls_desktop_c__sys_minios_kbd(["sys_minios_kbd"])
    n_headers_drivers_kbd_h__kbd_available["kbd.kbd_available"]
    n_headers_drivers_kbd_h__kbd_q_empty["kbd.kbd_q_empty"]
    n_headers_drivers_kbd_h__kbd_q_pop["kbd.kbd_q_pop"]
    n_headers_drivers_kbd_h__kbd_raw_empty["kbd.kbd_raw_empty"]
    n_headers_drivers_kbd_h__kbd_raw_mode_get["kbd.kbd_raw_mode_get"]
    n_headers_drivers_kbd_h__kbd_raw_pop["kbd.kbd_raw_pop"]
    n_headers_drivers_kbd_h__kbd_sys_raw_filter["kbd.kbd_sys_raw_filter"]
    n_headers_vga_fb_h__vga_fb_ps2_owner["vga_fb.vga_fb_ps2_owner"]
    n_kernel_syscalls_desktop_c__sys_minios_palette(["sys_minios_palette"])
    n_headers_sanitize_h__SANITIZE_RANGE["sanitize.SANITIZE_RANGE"]
    n_headers_vga_fb_h__vga_fb_set_gfx_palette["vga_fb.vga_fb_set_gfx_palette"]
    n_kernel_syscalls_desktop_c__sys_minios_kbd_raw(["sys_minios_kbd_raw"])
    n_headers_drivers_kbd_h__kbd_flush_all["kbd.kbd_flush_all"]
    n_headers_drivers_kbd_h__kbd_raw_mode_set["kbd.kbd_raw_mode_set"]
    n_kernel_syscalls_desktop_c__sys_minios_vga_mode(["sys_minios_vga_mode"])
    n_headers_vga_fb_h__vga_fb_set_gfx_mode["vga_fb.vga_fb_set_gfx_mode"]
    n_kernel_syscalls_desktop_c__sys_minios_doom_frame(["sys_minios_doom_frame"])
    n_kernel_vga_fb_c__vga_fb_blit_gfx_window["vga_fb.vga_fb_blit_gfx_window"]
    n_kernel_syscalls_desktop_c__sys_minios_gfx_zoom(["sys_minios_gfx_zoom"])
    n_headers_vga_fb_h__vga_fb_gfx_set_fullscreen["vga_fb.vga_fb_gfx_set_fullscreen"]
    n_kernel_syscalls_desktop_c__sys_minios_fb_info(["sys_minios_fb_info"])
    n_kernel_syscalls_desktop_c__minfo_sleep_init(["minfo_sleep_init"])
    n_headers_sync_h__wq_init["sync.wq_init"]
    n_kernel_syscalls_desktop_c__minfo_tick_wake(["minfo_tick_wake"])
    n_headers_sync_h__wake_up_all["sync.wake_up_all"]
    n_kernel_syscalls_desktop_c__view(["view"])
    n_headers_kernel_h__dlmalloc_usage["kernel.dlmalloc_usage"]
    n_headers_minifs_h__minifs_is_mounted["minifs.minifs_is_mounted"]
    n_headers_minifs_h__minifs_usage["minifs.minifs_usage"]
    n_headers_sync_h__sleep_on["sync.sleep_on"]
    n_headers_syscalls_desktop_h__sys_minios_minfo["syscalls_desktop.sys_minios_minfo"]
    n_kernel_syscalls_desktop_c__sys_minios_kbd -.-> n_headers_drivers_kbd_h__kbd_available
    n_kernel_syscalls_desktop_c__sys_minios_kbd -.-> n_headers_drivers_kbd_h__kbd_q_empty
    n_kernel_syscalls_desktop_c__sys_minios_kbd -.-> n_headers_drivers_kbd_h__kbd_q_pop
    n_kernel_syscalls_desktop_c__sys_minios_kbd -.-> n_headers_drivers_kbd_h__kbd_raw_empty
    n_kernel_syscalls_desktop_c__sys_minios_kbd -.-> n_headers_drivers_kbd_h__kbd_raw_mode_get
    n_kernel_syscalls_desktop_c__sys_minios_kbd -.-> n_headers_drivers_kbd_h__kbd_raw_pop
    n_kernel_syscalls_desktop_c__sys_minios_kbd -.-> n_headers_drivers_kbd_h__kbd_sys_raw_filter
    n_kernel_syscalls_desktop_c__sys_minios_kbd -.-> n_headers_vga_fb_h__vga_fb_ps2_owner
    n_kernel_syscalls_desktop_c__sys_minios_palette -.-> n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_syscalls_desktop_c__sys_minios_palette -.-> n_headers_vga_fb_h__vga_fb_set_gfx_palette
    n_kernel_syscalls_desktop_c__sys_minios_kbd_raw -.-> n_headers_drivers_kbd_h__kbd_flush_all
    n_kernel_syscalls_desktop_c__sys_minios_kbd_raw -.-> n_headers_drivers_kbd_h__kbd_raw_mode_set
    n_kernel_syscalls_desktop_c__sys_minios_vga_mode -.-> n_headers_vga_fb_h__vga_fb_set_gfx_mode
    n_kernel_syscalls_desktop_c__sys_minios_doom_frame -.-> n_kernel_vga_fb_c__vga_fb_blit_gfx_window
    n_kernel_syscalls_desktop_c__sys_minios_gfx_zoom -.-> n_headers_vga_fb_h__vga_fb_gfx_set_fullscreen
    n_kernel_syscalls_desktop_c__sys_minios_fb_info -.-> n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_syscalls_desktop_c__minfo_sleep_init -.-> n_headers_sync_h__wq_init
    n_kernel_syscalls_desktop_c__minfo_tick_wake -.-> n_headers_sync_h__wake_up_all
    n_kernel_syscalls_desktop_c__view -.-> n_headers_kernel_h__dlmalloc_usage
    n_kernel_syscalls_desktop_c__view -.-> n_headers_minifs_h__minifs_is_mounted
    n_kernel_syscalls_desktop_c__view -.-> n_headers_minifs_h__minifs_usage
    n_kernel_syscalls_desktop_c__view -.-> n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_syscalls_desktop_c__view -.-> n_headers_sync_h__sleep_on
    n_kernel_syscalls_desktop_c__view -.-> n_headers_syscalls_desktop_h__sys_minios_minfo
```

## Functions

<a id="sys_minios_time"></a>

### `sys_minios_time`

`function` | [kernel/syscalls_desktop.c:35](../../kernel/syscalls_desktop.c#L35)

```c
long sys_minios_time(long a1, long a2, long a3, long a4, long a5, long a6)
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

`function` | [kernel/syscalls_desktop.c:40](../../kernel/syscalls_desktop.c#L40)

```c
long sys_minios_kbd(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`kbd_available`](headers.drivers.kbd.h.md#kbd_available), [`kbd_q_empty`](headers.drivers.kbd.h.md#kbd_q_empty), [`kbd_q_pop`](headers.drivers.kbd.h.md#kbd_q_pop), [`kbd_raw_empty`](headers.drivers.kbd.h.md#kbd_raw_empty), [`kbd_raw_mode_get`](headers.drivers.kbd.h.md#kbd_raw_mode_get), [`kbd_raw_pop`](headers.drivers.kbd.h.md#kbd_raw_pop), [`kbd_sys_raw_filter`](headers.drivers.kbd.h.md#kbd_sys_raw_filter), [`vga_fb_ps2_owner`](headers.vga_fb.h.md#vga_fb_ps2_owner)

---

<a id="sys_minios_palette"></a>

### `sys_minios_palette`

`function` | [kernel/syscalls_desktop.c:61](../../kernel/syscalls_desktop.c#L61)

```c
long sys_minios_palette(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`vga_fb_set_gfx_palette`](headers.vga_fb.h.md#vga_fb_set_gfx_palette)

---

<a id="sys_minios_kbd_raw"></a>

### `sys_minios_kbd_raw`

`function` | [kernel/syscalls_desktop.c:74](../../kernel/syscalls_desktop.c#L74)

```c
long sys_minios_kbd_raw(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`kbd_flush_all`](headers.drivers.kbd.h.md#kbd_flush_all), [`kbd_raw_mode_set`](headers.drivers.kbd.h.md#kbd_raw_mode_set)

---

<a id="sys_minios_vga_mode"></a>

### `sys_minios_vga_mode`

`function` | [kernel/syscalls_desktop.c:81](../../kernel/syscalls_desktop.c#L81)

```c
long sys_minios_vga_mode(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`vga_fb_set_gfx_mode`](headers.vga_fb.h.md#vga_fb_set_gfx_mode)

---

<a id="sys_minios_doom_frame"></a>

### `sys_minios_doom_frame`

`function` | [kernel/syscalls_desktop.c:89](../../kernel/syscalls_desktop.c#L89)

```c
long sys_minios_doom_frame(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`vga_fb_blit_gfx_window`](kernel.vga_fb.c.md#vga_fb_blit_gfx_window)

---

<a id="sys_minios_gfx_zoom"></a>

### `sys_minios_gfx_zoom`

`function` | [kernel/syscalls_desktop.c:101](../../kernel/syscalls_desktop.c#L101)

```c
long sys_minios_gfx_zoom(long a1, long a2, long a3, long a4, long a5, long a6)
```

Graphics window scale request (a1): 0 native, 1 2x nearest-neighbour zoom for the 320x200 game window, 2 true fullscreen (aspect-fit to the whole display, the WM view contract in wm_gfxview.h), 3 leave fullscreen.

Scalar only, no pointer to validate; anything else is EINVAL, and 2/3 without a graphics program are EINVAL too, so an old caller probing the call keeps its windowed behaviour.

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

*Calls:* [`vga_fb_gfx_set_fullscreen`](headers.vga_fb.h.md#vga_fb_gfx_set_fullscreen)

---

<a id="sys_minios_fb_info"></a>

### `sys_minios_fb_info`

`function` | [kernel/syscalls_desktop.c:111](../../kernel/syscalls_desktop.c#L111)

```c
long sys_minios_fb_info(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range)

---

<a id="boot"></a>

### `boot`

`function` | [kernel/syscalls_desktop.c:141](../../kernel/syscalls_desktop.c#L141)

```c
* boot (minfo_sleep_init from sched_init);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sched_init` | `minfo_sleep_init from` |  |  |

**Returns:** `*`

---

<a id="minfo_sleep_init"></a>

### `minfo_sleep_init`

`function` | [kernel/syscalls_desktop.c:148](../../kernel/syscalls_desktop.c#L148)

```c
void minfo_sleep_init(int tick_ok)
```

MINFO sleep support (kernel/syscalls.c): timed park for ring-3 monitors. sched_init passes the tick-registration result; without a registered waker sel 6 fails closed instead of hanging.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tick_ok` | `int` |  |  |

> **Inherited:** Documentation from [`minfo_sleep_init`](#minfo_sleep_init) (headers/kernel.h:65).

*Calls:* [`wq_init`](headers.sync.h.md#wq_init)

---

<a id="minfo_tick_wake"></a>

### `minfo_tick_wake`

`function` | [kernel/syscalls_desktop.c:153](../../kernel/syscalls_desktop.c#L153)

```c
void minfo_tick_wake(void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |

*Calls:* [`wake_up_all`](headers.sync.h.md#wake_up_all)

---

<a id="view"></a>

### `view`

`function` | [kernel/syscalls_desktop.c:164](../../kernel/syscalls_desktop.c#L164)

```c
* view (same as the `clear` builtin). Anything else is -EINVAL. Each * out-word is range-checked...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `builtin` | `` same as the `clear` `` |  |  |

**Returns:** `*`

*Calls:* [`dlmalloc_usage`](headers.kernel.h.md#dlmalloc_usage), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_usage`](headers.minifs.h.md#minifs_usage), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`sleep_on`](headers.sync.h.md#sleep_on), [`sys_minios_minfo`](headers.syscalls_desktop.h.md#sys_minios_minfo), [`term_clear`](headers.vga_fb.h.md#term_clear)

*Called by:* [`acpi_parse`](kernel.acpi.c.md#acpi_parse)

---

<a id="sys_minios_mouse"></a>

### `sys_minios_mouse`

`function` | [kernel/syscalls_desktop.c:256](../../kernel/syscalls_desktop.c#L256)

```c
long sys_minios_mouse(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`spin_restore_irq`](headers.spinlock.h.md#spin_restore_irq), [`spin_save_irq`](headers.spinlock.h.md#spin_save_irq), [`vga_fb_gfx_map_mouse`](headers.vga_fb.h.md#vga_fb_gfx_map_mouse), [`vga_fb_ps2_owner`](headers.vga_fb.h.md#vga_fb_ps2_owner)

---

<a id="sys_minios_nk_frame"></a>

### `sys_minios_nk_frame`

`function` | [kernel/syscalls_desktop.c:281](../../kernel/syscalls_desktop.c#L281)

```c
long sys_minios_nk_frame(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`vga_fb_blit_nk_window`](headers.vga_fb.h.md#vga_fb_blit_nk_window), [`vga_fb_gfx_origin`](headers.vga_fb.h.md#vga_fb_gfx_origin)

---

<a id="sys_minios_gfx_title"></a>

### `sys_minios_gfx_title`

`function` | [kernel/syscalls_desktop.c:294](../../kernel/syscalls_desktop.c#L294)

```c
long sys_minios_gfx_title(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`SANITIZE_STR`](headers.sanitize.h.md#sanitize_str)

---

<a id="doom_frame"></a>

### `DOOM_FRAME`

`function` | [kernel/syscalls_desktop.c:314](../../kernel/syscalls_desktop.c#L314)

```c
* DOOM_FRAME (211) and NK_FRAME (220) stay as compat aliases. */ long sys_minios_gfx_present(long...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `211` |  |  |  |

**Returns:** `*`

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`sys_minios_gfx_present`](headers.syscalls_desktop.h.md#sys_minios_gfx_present), [`vga_fb_blit_nk_rgb_window`](headers.vga_fb.h.md#vga_fb_blit_nk_rgb_window), [`vga_fb_blit_nk_window`](headers.vga_fb.h.md#vga_fb_blit_nk_window), [`vga_fb_blit_xrgb_window`](headers.vga_fb.h.md#vga_fb_blit_xrgb_window), [`vga_fb_gfx_area`](headers.vga_fb.h.md#vga_fb_gfx_area), [`vga_fb_gfx_origin`](headers.vga_fb.h.md#vga_fb_gfx_origin), [`vga_fb_blit_gfx_window`](kernel.vga_fb.c.md#vga_fb_blit_gfx_window)

---

<a id="sys_minios_dir_list"></a>

### `sys_minios_dir_list`

`function` | [kernel/syscalls_desktop.c:359](../../kernel/syscalls_desktop.c#L359)

```c
long sys_minios_dir_list(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`minifs_dir_read`](headers.minifs.h.md#minifs_dir_read), [`minifs_is_mounted`](headers.minifs.h.md#minifs_is_mounted), [`minifs_resolve_path`](headers.minifs.h.md#minifs_resolve_path), [`minifs_stat`](headers.minifs.h.md#minifs_stat), [`unveil_check`](headers.pledge.h.md#unveil_check), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`SANITIZE_STR`](headers.sanitize.h.md#sanitize_str), [`spin_lock_irqsave`](headers.spinlock.h.md#spin_lock_irqsave), [`spin_unlock_irqrestore`](headers.spinlock.h.md#spin_unlock_irqrestore)

---

<a id="sys_minios_clip_set"></a>

### `sys_minios_clip_set`

`function` | [kernel/syscalls_desktop.c:479](../../kernel/syscalls_desktop.c#L479)

```c
long sys_minios_clip_set(long a1, long a2, long a3, long a4, long a5, long a6)
```

Shared text clipboard (syscalls 249-250): SET copies len bytes in (refused past 4096, never truncated), GET copies out up to cap (refused when empty or undersize, never a partial paste).

All pointers validated at the boundary; kernel addresses fail with -EFAULT before entry.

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

*Calls:* [`SANITIZE_LEN_NEG`](headers.sanitize.h.md#sanitize_len_neg), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range)

---

<a id="sys_minios_clip_get"></a>

### `sys_minios_clip_get`

`function` | [kernel/syscalls_desktop.c:490](../../kernel/syscalls_desktop.c#L490)

```c
long sys_minios_clip_get(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`clip_get`](headers.kernel.h.md#clip_get), [`SANITIZE_LEN_NEG`](headers.sanitize.h.md#sanitize_len_neg), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range)

---

<a id="sys_minios_setting"></a>

### `sys_minios_setting`

`function` | [kernel/syscalls_desktop.c:510](../../kernel/syscalls_desktop.c#L510)

```c
long sys_minios_setting(long a1, long a2, long a3, long a4, long a5, long a6)
```

Docstring: System settings (340). a1 = MINIOS_SETTING_ROW: a2 row, a3 buffer of a4 bytes, returns the row's length or -2 past the last one. a1 = MINIOS_SETTING_SET: a2 key, a3 value; applied and saved at once.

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

*Calls:* [`SANITIZE_LEN_NEG`](headers.sanitize.h.md#sanitize_len_neg), [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range), [`SANITIZE_STR`](headers.sanitize.h.md#sanitize_str), [`settings_poll`](headers.settings.h.md#settings_poll), [`settings_set`](headers.settings.h.md#settings_set), [`settings_describe`](kernel.settings.c.md#settings_describe)

---

<a id="sys_minios_dns"></a>

### `sys_minios_dns`

`function` | [kernel/syscalls_desktop.c:539](../../kernel/syscalls_desktop.c#L539)

```c
long sys_minios_dns(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`net_sys_dns`](headers.net.h.md#net_sys_dns), [`SANITIZE_STR`](headers.sanitize.h.md#sanitize_str)

---

<a id="sys_minios_getc_raw"></a>

### `sys_minios_getc_raw`

`function` | [kernel/syscalls_desktop.c:550](../../kernel/syscalls_desktop.c#L550)

```c
long sys_minios_getc_raw(long a1, long a2, long a3, long a4, long a5, long a6)
```

Raw keystroke read for fullscreen ring-3 programs (vedit): one byte from the serial + PS/2 multiplexer with no line buffering, no echo and no scrollback detour. a1 == 0 polls (-1 when idle, so user space can bound its own escape-sequence timeout); otherwise blocks until a byte.

Bytes are the same CSI form both consoles carry, PS/2 included.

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

*Calls:* [`console_job_get`](headers.kernel.console_in.h.md#console_job_get), [`console_job_try`](headers.kernel.console_in.h.md#console_job_try), [`console_raw_get`](headers.kernel.console_in.h.md#console_raw_get), [`console_raw_try`](headers.kernel.console_in.h.md#console_raw_try), [`vga_fb_ps2_owner`](headers.vga_fb.h.md#vga_fb_ps2_owner)

---

<a id="sys_minios_rtc"></a>

### `sys_minios_rtc`

`function` | [kernel/syscalls_desktop.c:561](../../kernel/syscalls_desktop.c#L561)

```c
long sys_minios_rtc(long a1, long a2, long a3, long a4, long a5, long a6)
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

*Calls:* [`SANITIZE_RANGE`](headers.sanitize.h.md#sanitize_range)

---

<a id="sys_minios_pcspk_vol"></a>

### `sys_minios_pcspk_vol`

`function` | [kernel/syscalls_desktop.c:575](../../kernel/syscalls_desktop.c#L575)

```c
long sys_minios_pcspk_vol(long a1, long a2, long a3, long a4, long a5, long a6)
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

## Variables

<a id="gfx_zoom_2x"></a>

### `gfx_zoom_2x`

`variable` `extern` | [kernel/syscalls_desktop.c:103](../../kernel/syscalls_desktop.c#L103)

```c
extern int gfx_zoom_2x;
```

---

<a id="gfx_win_title"></a>

### `gfx_win_title`

`variable` `const` `extern` | [kernel/syscalls_desktop.c:299](../../kernel/syscalls_desktop.c#L299)

```c
extern const char *gfx_win_title;
```

---

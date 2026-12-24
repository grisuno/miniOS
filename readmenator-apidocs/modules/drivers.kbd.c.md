# `drivers/kbd.c`

> Source: [drivers/kbd.c:1](../../drivers/kbd.c#L1) | language `c` | coverage 18.2% | [API index](../index.md)

================================================================

## Contents

- **Functions:** [`kbd_get_layout`](#kbd_get_layout), [`kbd_set_layout`](#kbd_set_layout), [`kbd_toggle_layout`](#kbd_toggle_layout), [`kbd_drop_counts`](#kbd_drop_counts), [`kbd_q_push`](#kbd_q_push), [`kbd_q_empty`](#kbd_q_empty), [`kbd_q_pop`](#kbd_q_pop), [`kbd_available`](#kbd_available), [`kbd_raw_mode_get`](#kbd_raw_mode_get), [`kbd_raw_mode_set`](#kbd_raw_mode_set), [`kbd_raw_empty`](#kbd_raw_empty), [`kbd_raw_pop`](#kbd_raw_pop), [`kbd_raw_push_byte`](#kbd_raw_push_byte), [`kbd_e0_get`](#kbd_e0_get), [`kbd_e0_set`](#kbd_e0_set), [`kbd_flush_all`](#kbd_flush_all), [`kbd_raw_flush`](#kbd_raw_flush), [`paths`](#paths), [`too`](#too), [`bare`](#bare), [`key`](#key), [`kbd_read`](#kbd_read), [`kbd_reset_for_shell`](#kbd_reset_for_shell)
- **Macros:** [`kbd_shift`](#kbd_shift), [`kbd_ctrl`](#kbd_ctrl), [`kbd_alt`](#kbd_alt), [`kbd_super`](#kbd_super), [`kbd_altgr`](#kbd_altgr), [`KBD_QUEUE_LEN`](#kbd_queue_len), [`KBD_SCAN_ESC`](#kbd_scan_esc), [`KBD_SCAN_DEL`](#kbd_scan_del), [`KBD_RAW_LEN`](#kbd_raw_len)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_drivers_kbd_c__kbd_q_pop(["kbd_q_pop"])
    n_drivers_kbd_c__kbd_q_empty(["kbd_q_empty"])
    n_drivers_kbd_c__key(["key"])
    n_drivers_kbd_c__kbd_q_push(["kbd_q_push"])
    n_drivers_kbd_c__kbd_read(["kbd_read"])
    n_drivers_kbd_c__kbd_available(["kbd_available"])
    n_drivers_kbd_c__bare(["bare"])
    n_headers_drivers_kbd_h__kbd_sys_raw_filter["kbd.kbd_sys_raw_filter"]
    n_headers_startmenu_h__startmenu_is_open["startmenu.startmenu_is_open"]
    n_headers_drivers_kbd_h__kbd_feed_scancode["kbd.kbd_feed_scancode"]
    n_headers_drivers_modifiers_h__modifiers_update["modifiers.modifiers_update"]
    n_headers_vga_fb_h__vga_fb_move_terminal["vga_fb.vga_fb_move_terminal"]
    n_headers_vga_fb_h__vga_fb_toggle_fullscreen["vga_fb.vga_fb_toggle_fullscreen"]
    n_headers_wm_events_h__wm_combo_lookup_mods["wm_events.wm_combo_lookup_mods"]
    n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax["cpu_ops.arch_cpu_relax"]
    n_headers_vga_fb_h__vga_fb_ps2_owner["vga_fb.vga_fb_ps2_owner"]
    n_drivers_kbd_c__kbd_reset_for_shell(["kbd_reset_for_shell"])
    n_headers_drivers_modifiers_h__modifiers_init["modifiers.modifiers_init"]
    n_drivers_kbd_c__kbd_q_pop --> n_drivers_kbd_c__kbd_q_empty
    n_drivers_kbd_c__key --> n_drivers_kbd_c__kbd_q_push
    n_drivers_kbd_c__kbd_read --> n_drivers_kbd_c__kbd_available
    n_drivers_kbd_c__kbd_read --> n_drivers_kbd_c__kbd_q_empty
    n_drivers_kbd_c__kbd_read --> n_drivers_kbd_c__kbd_q_pop
    n_drivers_kbd_c__bare -.-> n_headers_drivers_kbd_h__kbd_sys_raw_filter
    n_drivers_kbd_c__bare -.-> n_headers_startmenu_h__startmenu_is_open
    n_drivers_kbd_c__key -.-> n_headers_drivers_kbd_h__kbd_feed_scancode
    n_drivers_kbd_c__key -.-> n_headers_drivers_modifiers_h__modifiers_update
    n_drivers_kbd_c__key -.-> n_headers_vga_fb_h__vga_fb_move_terminal
    n_drivers_kbd_c__key -.-> n_headers_vga_fb_h__vga_fb_toggle_fullscreen
    n_drivers_kbd_c__key -.-> n_headers_wm_events_h__wm_combo_lookup_mods
    n_drivers_kbd_c__kbd_read -.-> n_headers_arch_arm64_cpu_ops_h__arch_cpu_relax
    n_drivers_kbd_c__kbd_read -.-> n_headers_drivers_kbd_h__kbd_feed_scancode
    n_drivers_kbd_c__kbd_read -.-> n_headers_vga_fb_h__vga_fb_ps2_owner
    n_drivers_kbd_c__kbd_reset_for_shell -.-> n_headers_drivers_modifiers_h__modifiers_init
```

## Functions

<a id="kbd_get_layout"></a>

### `kbd_get_layout`

`function` | [drivers/kbd.c:101](../../drivers/kbd.c#L101)

```c
int kbd_get_layout(void)
```

Layout selection

**Returns:** `int`

> **Inherited:** Documentation from [`kbd_get_layout`](#kbd_get_layout) (headers/drivers/kbd.h:15).

---

<a id="kbd_set_layout"></a>

### `kbd_set_layout`

`function` | [drivers/kbd.c:102](../../drivers/kbd.c#L102)

```c
void kbd_set_layout(int layout)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `layout` | `int` |  |  |

---

<a id="kbd_toggle_layout"></a>

### `kbd_toggle_layout`

`function` | [drivers/kbd.c:106](../../drivers/kbd.c#L106)

```c
void kbd_toggle_layout(void)
```

---

<a id="kbd_drop_counts"></a>

### `kbd_drop_counts`

`function` | [drivers/kbd.c:134](../../drivers/kbd.c#L134)

```c
void kbd_drop_counts(unsigned long *cooked, unsigned long *raw)
```

Docstring: Report cooked and raw queue drop counters.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cooked` | `unsigned long *` |  |  |
| `raw` | `unsigned long *` |  |  |

---

<a id="kbd_q_push"></a>

### `kbd_q_push`

`function` | [drivers/kbd.c:148](../../drivers/kbd.c#L148)

```c
void kbd_q_push(unsigned char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `unsigned char` |  |  |

*Called by:* [`key`](#key)

---

<a id="kbd_q_empty"></a>

### `kbd_q_empty`

`function` | [drivers/kbd.c:168](../../drivers/kbd.c#L168)

```c
int kbd_q_empty(void)
```

Translated queue (shell input)

**Returns:** `int`

> **Inherited:** Documentation from [`kbd_q_empty`](#kbd_q_empty) (headers/drivers/kbd.h:27).

*Called by:* [`kbd_q_pop`](#kbd_q_pop), [`kbd_read`](#kbd_read)

---

<a id="kbd_q_pop"></a>

### `kbd_q_pop`

`function` | [drivers/kbd.c:170](../../drivers/kbd.c#L170)

```c
int kbd_q_pop(void)
```

**Returns:** `int`

*Calls:* [`kbd_q_empty`](#kbd_q_empty)

*Called by:* [`kbd_read`](#kbd_read)

---

<a id="kbd_available"></a>

### `kbd_available`

`function` | [drivers/kbd.c:177](../../drivers/kbd.c#L177)

```c
int kbd_available(void)
```

**Returns:** `int`

*Called by:* [`kbd_read`](#kbd_read)

---

<a id="kbd_raw_mode_get"></a>

### `kbd_raw_mode_get`

`function` | [drivers/kbd.c:183](../../drivers/kbd.c#L183)

```c
int kbd_raw_mode_get(void)
```

Raw queue (DOOM / SYS_KBD)

**Returns:** `int`

> **Inherited:** Documentation from [`kbd_raw_mode_get`](#kbd_raw_mode_get) (headers/drivers/kbd.h:35).

---

<a id="kbd_raw_mode_set"></a>

### `kbd_raw_mode_set`

`function` | [drivers/kbd.c:184](../../drivers/kbd.c#L184)

```c
void kbd_raw_mode_set(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

---

<a id="kbd_raw_empty"></a>

### `kbd_raw_empty`

`function` | [drivers/kbd.c:185](../../drivers/kbd.c#L185)

```c
int kbd_raw_empty(void)
```

**Returns:** `int`

---

<a id="kbd_raw_pop"></a>

### `kbd_raw_pop`

`function` | [drivers/kbd.c:186](../../drivers/kbd.c#L186)

```c
int kbd_raw_pop(void)
```

**Returns:** `int`

---

<a id="kbd_raw_push_byte"></a>

### `kbd_raw_push_byte`

`function` | [drivers/kbd.c:192](../../drivers/kbd.c#L192)

```c
void kbd_raw_push_byte(unsigned char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `unsigned char` |  |  |

---

<a id="kbd_e0_get"></a>

### `kbd_e0_get`

`function` | [drivers/kbd.c:193](../../drivers/kbd.c#L193)

```c
int kbd_e0_get(void)
```

**Returns:** `int`

---

<a id="kbd_e0_set"></a>

### `kbd_e0_set`

`function` | [drivers/kbd.c:194](../../drivers/kbd.c#L194)

```c
void kbd_e0_set(int v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `int` |  |  |

---

<a id="kbd_flush_all"></a>

### `kbd_flush_all`

`function` | [drivers/kbd.c:195](../../drivers/kbd.c#L195)

```c
void kbd_flush_all(void)
```

---

<a id="kbd_raw_flush"></a>

### `kbd_raw_flush`

`function` | [drivers/kbd.c:202](../../drivers/kbd.c#L202)

```c
void kbd_raw_flush(void)
```

Drop queued raw scancodes (shell-typed while a terminal owned PS/2) so a newly focused game never replays them as input.

Cooked shell keys stay.

---

<a id="paths"></a>

### `paths`

`function` | [drivers/kbd.c:212](../../drivers/kbd.c#L212)

```c
* keeps the modifier state in sync on both paths (the old raw branch never * tracked Alt/Super, so a modifier held across raw mode stuck forever);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Super` | `the old raw branch never * tracked Alt/` |  |  |
| `forever` | `so a modifier held across raw mode stuck` |  |  |

**Returns:** `* keeps the modifier state in sync on both`

---

<a id="too"></a>

### `too`

`function` | [drivers/kbd.c:217](../../drivers/kbd.c#L217)

```c
* too (DOOM strafes with Alt+arrows);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `arrows` | `DOOM strafes with Alt+` |  |  |

**Returns:** `*`

---

<a id="bare"></a>

### `bare`

`function` | [drivers/kbd.c:344](../../drivers/kbd.c#L344)

```c
* second byte is not a WM combo is delivered bare (keypad alias): games map * both, so play surv...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `alias` | `keypad` |  |  |

**Returns:** `games map * both, so play surv...`

*Calls:* [`kbd_sys_raw_filter`](headers.drivers.kbd.h.md#kbd_sys_raw_filter), [`startmenu_is_open`](headers.startmenu.h.md#startmenu_is_open)

---

<a id="key"></a>

### `key`

`function` | [drivers/kbd.c:381](../../drivers/kbd.c#L381)

```c
* navigation key (which is pushed to the cooked queue as an escape sequence * instead) or a key ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `instead` | `which is pushed to the cooked queue as an escape sequence *` |  |  |

**Returns:** `* navigation`

*Calls:* [`kbd_q_push`](#kbd_q_push), [`kbd_feed_scancode`](headers.drivers.kbd.h.md#kbd_feed_scancode), [`modifiers_update`](headers.drivers.modifiers.h.md#modifiers_update), [`vga_fb_move_terminal`](headers.vga_fb.h.md#vga_fb_move_terminal), [`vga_fb_toggle_fullscreen`](headers.vga_fb.h.md#vga_fb_toggle_fullscreen), [`wm_combo_lookup_mods`](headers.wm_events.h.md#wm_combo_lookup_mods)

---

<a id="kbd_read"></a>

### `kbd_read`

`function` | [drivers/kbd.c:501](../../drivers/kbd.c#L501)

```c
int kbd_read(void)
```

**Returns:** `int`

*Calls:* [`kbd_available`](#kbd_available), [`kbd_q_empty`](#kbd_q_empty), [`kbd_q_pop`](#kbd_q_pop), [`arch_cpu_relax`](headers.arch.arm64.cpu_ops.h.md#arch_cpu_relax), [`kbd_feed_scancode`](headers.drivers.kbd.h.md#kbd_feed_scancode), [`vga_fb_ps2_owner`](headers.vga_fb.h.md#vga_fb_ps2_owner)

---

<a id="kbd_reset_for_shell"></a>

### `kbd_reset_for_shell`

`function` | [drivers/kbd.c:515](../../drivers/kbd.c#L515)

```c
void kbd_reset_for_shell(void)
```

*Calls:* [`modifiers_init`](headers.drivers.modifiers.h.md#modifiers_init)

---

## Macros

<a id="kbd_shift"></a>

### `kbd_shift`

`macro` | [drivers/kbd.c:116](../../drivers/kbd.c#L116)

```c
#define kbd_shift
```

---

<a id="kbd_ctrl"></a>

### `kbd_ctrl`

`macro` | [drivers/kbd.c:117](../../drivers/kbd.c#L117)

```c
#define kbd_ctrl
```

---

<a id="kbd_alt"></a>

### `kbd_alt`

`macro` | [drivers/kbd.c:118](../../drivers/kbd.c#L118)

```c
#define kbd_alt
```

---

<a id="kbd_super"></a>

### `kbd_super`

`macro` | [drivers/kbd.c:119](../../drivers/kbd.c#L119)

```c
#define kbd_super
```

---

<a id="kbd_altgr"></a>

### `kbd_altgr`

`macro` | [drivers/kbd.c:120](../../drivers/kbd.c#L120)

```c
#define kbd_altgr
```

---

<a id="kbd_queue_len"></a>

### `KBD_QUEUE_LEN`

`macro` | [drivers/kbd.c:122](../../drivers/kbd.c#L122)

```c
#define KBD_QUEUE_LEN
```

---

<a id="kbd_scan_esc"></a>

### `KBD_SCAN_ESC`

`macro` | [drivers/kbd.c:123](../../drivers/kbd.c#L123)

```c
#define KBD_SCAN_ESC
```

---

<a id="kbd_scan_del"></a>

### `KBD_SCAN_DEL`

`macro` | [drivers/kbd.c:124](../../drivers/kbd.c#L124)

```c
#define KBD_SCAN_DEL
```

---

<a id="kbd_raw_len"></a>

### `KBD_RAW_LEN`

`macro` | [drivers/kbd.c:143](../../drivers/kbd.c#L143)

```c
#define KBD_RAW_LEN
```

---

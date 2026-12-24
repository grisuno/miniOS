# headers: vga_fb

*Community 3 | 39 files | cohesion 0.60*

## Definition

This community groups 39 file(s) rooted at `headers` with dominant language h (cohesion 0.60). Central symbols: `AVATAR_DATA_H`, `AVATAR_SIZE`, `BOCHS_VBE_H`, `CHECK`, `CURSOR_H`, `CURSOR_TIP_X`, `CURSOR_TIP_Y`, `CURSOR_W`. Core file: `kernel/vga_fb.c` (314 symbols). Documented purpose: Docstring: bochs_vbe.c - mode setting for the emulated display..

## Files

### `headers` (19 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/avatar_data.h` | h | data_access | 2 | yes |
| `headers/desktop_icons.h` | h | utility | 3 | yes |
| `headers/desktop_shortcuts.h` | h | utility | 27 | yes |
| `headers/startmenu.h` | h | utility | 12 | yes |
| `headers/startmenu_model.h` | h | business_logic | 26 | yes |

### `tests` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_blur.c` | c | testing | 4 | yes |
| `tests/test_chrome.c` | c | testing | 2 | yes |
| `tests/test_dock.c` | c | testing | 2 | yes |
| `tests/test_fx.c` | c | testing | 2 | yes |

### `kernel` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel/startmenu.c` | c | utility | 31 | yes |
| `kernel/ui_font.c` | c | presentation | 11 | yes |
| `kernel/vga_cursor.c` | c | utility | 14 | yes |
| `kernel/vga_fb.c` | c | utility | 314 | no |

### `headers/drivers` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/drivers/bochs_vbe.h` | h | infrastructure | 3 | yes |
| `headers/drivers/modifiers.h` | h | infrastructure | 11 | yes |

### `arch/x86` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/x86/bochs_vbe.c` | c | utility | 17 | yes |

### `drivers` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `drivers/kbd.c` | c | infrastructure | 38 | yes |

### `headers/kernel` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/kernel/vga_cursor.h` | h | utility | 10 | yes |

### `progs` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/font_ext.h` | h | utility | 3 | yes |

### `progs/nuklear` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/nuklear/font8x8.c` | c | utility | 1 | yes |

*... and 19 more files in this community.*


## Key Symbols

- `DISPI_INDEX_PORT` (macro, `arch/x86/bochs_vbe.c:10`) `#define DISPI_INDEX_PORT`
- `DISPI_DATA_PORT` (macro, `arch/x86/bochs_vbe.c:11`) `#define DISPI_DATA_PORT`
- `DISPI_REG_ID` (macro, `arch/x86/bochs_vbe.c:12`) `#define DISPI_REG_ID`
- `DISPI_REG_XRES` (macro, `arch/x86/bochs_vbe.c:13`) `#define DISPI_REG_XRES`
- `DISPI_REG_YRES` (macro, `arch/x86/bochs_vbe.c:14`) `#define DISPI_REG_YRES`
- `DISPI_REG_BPP` (macro, `arch/x86/bochs_vbe.c:15`) `#define DISPI_REG_BPP`
- `DISPI_REG_ENABLE` (macro, `arch/x86/bochs_vbe.c:16`) `#define DISPI_REG_ENABLE`
- `DISPI_REG_VIRT_W` (macro, `arch/x86/bochs_vbe.c:17`) `#define DISPI_REG_VIRT_W`
- `DISPI_ID_BASE` (macro, `arch/x86/bochs_vbe.c:18`) `#define DISPI_ID_BASE`
- `DISPI_ID_MASK` (macro, `arch/x86/bochs_vbe.c:19`) `#define DISPI_ID_MASK`
- `DISPI_OFF` (macro, `arch/x86/bochs_vbe.c:20`) `#define DISPI_OFF`
- `DISPI_ON_LINEAR` (macro, `arch/x86/bochs_vbe.c:21`) `#define DISPI_ON_LINEAR`
- `DISPI_BPP` (macro, `arch/x86/bochs_vbe.c:22`) `#define DISPI_BPP`
- `dispi_read` (function, `arch/x86/bochs_vbe.c:29`) `static unsigned short dispi_read(unsigned short reg)`
- `bochs_vbe_present` (function, `arch/x86/bochs_vbe.c:34`) `int bochs_vbe_present(void)`
- `dispi_try` (function, `arch/x86/bochs_vbe.c:39`) `static int dispi_try(unsigned short w, unsigned short h, unsigned short bpp)` - hal_outw(DISPI_INDEX_PORT, reg); hal_outw(DISPI_DATA_PORT, v); } static unsigned short dispi_read(un
- `bochs_vbe_set` (function, `arch/x86/bochs_vbe.c:49`) `int bochs_vbe_set(int w, int h, int *pitch)`
- `kbd_get_layout` (function, `drivers/kbd.c:101`) `int kbd_get_layout(void)`
- `kbd_set_layout` (function, `drivers/kbd.c:102`) `void kbd_set_layout(int layout)`
- `kbd_toggle_layout` (function, `drivers/kbd.c:106`) `void kbd_toggle_layout(void)`
- `kbd_shift` (macro, `drivers/kbd.c:116`) `#define kbd_shift`
- `kbd_ctrl` (macro, `drivers/kbd.c:117`) `#define kbd_ctrl`
- `kbd_alt` (macro, `drivers/kbd.c:118`) `#define kbd_alt`
- `kbd_super` (macro, `drivers/kbd.c:119`) `#define kbd_super`
- `kbd_altgr` (macro, `drivers/kbd.c:120`) `#define kbd_altgr`
- `KBD_QUEUE_LEN` (macro, `drivers/kbd.c:122`) `#define KBD_QUEUE_LEN`
- `KBD_SCAN_ESC` (macro, `drivers/kbd.c:123`) `#define KBD_SCAN_ESC`
- `KBD_SCAN_DEL` (macro, `drivers/kbd.c:124`) `#define KBD_SCAN_DEL`
- `kbd_drop_counts` (function, `drivers/kbd.c:134`) `void kbd_drop_counts(unsigned long *cooked, unsigned long *raw)` - #define kbd_altgr (kbd_mods.altgr) #define KBD_QUEUE_LEN 8 #define KBD_SCAN_ESC 0x01 #define KBD_SCA
- `KBD_RAW_LEN` (macro, `drivers/kbd.c:143`) `#define KBD_RAW_LEN`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 53
- Cross-boundary resolved imports (EXTRACTED): 35

## Connections

- [EXTRACTED] depends_on community 0 <-> 3 (strength 0.9): Extracted import edge crosses communities: arch/arm64/absent.c imports headers/drivers/bochs_vbe.h.
- [EXTRACTED] depends_on community 3 <-> 1 (strength 0.9): Extracted import edge crosses communities: kernel/ui_font.c imports progs/utf8.h.

## Risks

- [layer strict] `tests/test_startmenu.c` (testing) -> `headers/ui_font.h` (presentation)
- [layer strict] `tests/test_wm.c` (testing) -> `headers/wm_render.h` (presentation)
- [layer strict] `tests/test_wm.c` (testing) -> `headers/wm_layout.h` (presentation)
- [dataflow DEAD_STORE] `kernel/vga_fb.c:3868` `line` `rows_before`: `rows_before` assigned at line 3868 but never read afterwards.
- [dataflow DEAD_STORE] `kernel/vga_fb.c:4875` `wallpaper_ensure` `d`: `d` assigned at line 4875 but never read afterwards.
- [dataflow DEAD_STORE] `kernel/vga_fb.c:5032` `icon_decode` `dst`: `dst` assigned at line 5032 but never read afterwards.
- [dataflow DEAD_STORE] `kernel/vga_fb.c:5053` `icon_embedded_rgba` `dst`: `dst` assigned at line 5053 but never read afterwards.
- [dataflow DEAD_STORE] `kernel/vga_fb.c:5826` `vga_fb_mouse_tick` `gcfg`: `gcfg` assigned at line 5826 but never read afterwards.
- [dataflow DEAD_STORE] `kernel/vga_fb.c:5827` `vga_fb_mouse_tick` `ecfg`: `ecfg` assigned at line 5827 but never read afterwards.
- [dataflow DEAD_STORE] `kernel/vga_fb.c:5829` `vga_fb_mouse_tick` `win_w`: `win_w` assigned at line 5829 but never read afterwards.

## Open Questions

- Why do 1 file(s) lack file-level docs (e.g. `kernel/vga_fb.c`)? What purpose do they serve?
- What would break if the most connected file in headers: vga_fb changed?
- Should headers: vga_fb be split, given cohesion 0.60?

## Sources

- `arch/x86/bochs_vbe.c`
- `drivers/kbd.c`
- `headers/avatar_data.h`
- `headers/desktop_icons.h`
- `headers/desktop_shortcuts.h`
- `headers/drivers/bochs_vbe.h`
- `headers/drivers/modifiers.h`
- `headers/kernel/vga_cursor.h`
- `headers/startmenu.h`
- `headers/startmenu_model.h`
- `headers/ui_font.h`
- `headers/vga_fx.h`
- `headers/wm_blur.h`
- `headers/wm_chrome.h`
- `headers/wm_dock.h`
- `headers/wm_events.h`
- `headers/wm_focus.h`
- `headers/wm_geom.h`
- `headers/wm_gfxview.h`
- `headers/wm_jelly.h`
- *... and 19 more*

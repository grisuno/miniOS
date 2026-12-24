#ifndef VGA_FB_H
#define VGA_FB_H

#include <stdint.h>
#include "minios_abi.h"
#include "wm_notify.h"

/* Framebuffer geometry. The boot loader probes VESA BIOS Extensions for a
 * high-resolution linear framebuffer (32-bit true color first, then the
 * 8-bit-palette modes) and records width, height, pitch, physical base and
 * bits per pixel in the fixed VBE_INFO_ADDR struct; vga_fb_boot_config loads
 * them into the globals below before the kernel maps the framebuffer.
 * Without VBE the values are the Mode 13h defaults (320x200x8, phys 0xA0000).
 * In a true-color mode the kernel's palette-index drawing is expanded to RGB
 * on write, so desktop, icons and wallpaper are no longer quantized to the
 * 256-entry VGA DAC; in 8-bit mode the DAC path is used unchanged.
 * FB_ADDR is the fixed virtual address in the user window that both the kernel
 * desktop and graphics programs write through. It sits in the reserved tail
 * above DOOM_BACKBUF_ADDR (which is also the brk cap), so a program's heap can
 * never grow over the framebuffer. All three pinned addresses derive from
 * progs/minios_abi.h (single source of truth for the kernel-ABI layout). */
extern volatile uint8_t *fb_va;
#define FB_ADDR    fb_va
/* Ring 3 sees at most this much of the framebuffer, from its first row, at
 * MINIOS_FB_ADDR; the kernel's own view (fb_va) covers all of it. */
#define FB_USER_MAX_BYTES (MINIOS_NK_BACKBUF_ADDR - MINIOS_FB_ADDR)
/* The 320x200 VGA window sits in the first megabyte, and only its 64 KB may
 * be shown to ring 3: what follows it is ordinary memory. */
#define FB_LEGACY_END     0x100000UL
#define FB_LEGACY_BYTES   0x10000UL
unsigned long fb_user_bytes(void);
/** Docstring: Change the mode before the desktop starts. 0, or -1 keeping
 * the firmware's mode when the display cannot be programmed. */
int vga_fb_set_resolution(int w, int h);
/** Docstring: Cut the mode to what the kernel view and the terminal grid
 * can hold. */
void vga_fb_clamp_mode(void);
extern int fb_width;
extern int fb_height;
extern int fb_pitch;
extern int fb_bpp;
extern unsigned long fb_phys_base;
/* Bytes per framebuffer pixel derived from fb_bpp (1 for 8-bit, 3 for 24,
 * 4 for 32). */
int fb_bytes_per_pixel(void);
/* Read one desktop pixel as packed 0x00RRGGBB (palette-resolved in 8-bit
 * mode, native in true color). Backstop for `gfx pixel`/`gfx shot`, which
 * must report colors instead of DAC indices once the DAC is gone. */
unsigned long vga_fb_read_rgb(int x, int y);
/* Store the graphics program's 768-byte palette (SYS_PALETTE). In 8-bit mode
 * it is also programmed into the DAC; in true color it is only kept so the
 * DOOM/Nuklear blits can expand their indexed back-buffers to RGB. */
void vga_fb_set_gfx_palette(const unsigned char *pal);

void vga_fb_boot_config(void);

/* Graphics-window compositing. A ring-3 program (DOOM) renders into a
 * kernel-backed back-buffer mapped into the user window at DOOM_BACKBUF_ADDR
 * and calls SYS_DOOM_FRAME (211) to have the kernel composite it onto the
 * desktop at its native resolution, so the shell window stays visible. */
#define DOOM_W            MINIOS_DOOM_W
#define DOOM_H            MINIOS_DOOM_H
#define DOOM_BACKBUF_ADDR MINIOS_DOOM_BACKBUF_ADDR
void vga_fb_blit_gfx_window(void);
extern const char *gfx_win_title;
/** Docstring: Default graphics window title before SYS_GFX_SET_TITLE. */
#define GFX_TITLE_DEFAULT "DOOM"

/* Number of frames a ring-3 graphics program (DOOM, Quake 2, Nuklear) has
 * composited through SYS_DOOM_FRAME / SYS_NK_FRAME since boot. The shell's
 * `gfx frames` builtin reports it over the serial console, so the BDD suite
 * can prove a game actually rendered frames -- not merely launched -- by
 * running a demo and checking the counter climbed. */
extern unsigned long gfx_frames_composited;

/* Nuklear UI back-buffer. A ring-3 program (the node editor) renders a UI
 * into a kernel-heap back-buffer mapped into the user window and calls
 * SYS_NK_FRAME (220); the kernel composites it as a titled window on the
 * desktop exactly like the DOOM window, so the shell stays visible. It sits
 * in the reserved tail with the framebuffer, above DOOM_BACKBUF_ADDR (the brk
 * cap), so neither a growing heap nor the mmap zone can ever reach it. */
#define NK_W            MINIOS_NK_W
#define NK_H            MINIOS_NK_H
#define NK_BACKBUF_ADDR MINIOS_NK_BACKBUF_ADDR
/* RGB companion buffer (3 bytes per pixel, R,G,B order, NK_W x NK_H).
 * Mapped by mm_setup_protections like the indexed buffers; presented with
 * GFX_PRESENT + MINIOS_GFX_BUF_NK_RGB through vga_fb_blit_nk_rgb_window. */
#define NK_RGB_ADDR   MINIOS_NK_RGB_ADDR
#define NK_RGB_BYTES  MINIOS_NK_RGB_BYTES
/* Caller-sized XRGB8888 surface (GFX_PRESENT id 3). The kernel backs one
 * screenful, never more than the ABI window; gfx_xrgb_bytes is that size in
 * bytes, 0 until mm_setup_protections mapped it. */
#define GFX_XRGB_ADDR      MINIOS_GFX_XRGB_ADDR
#define GFX_XRGB_MAX_BYTES MINIOS_GFX_XRGB_MAX_BYTES
extern unsigned long gfx_xrgb_bytes;
/** Docstring: Capacity the surface needs for the live framebuffer mode:
 * width x height x 4 rounded up to a page, capped at the ABI window. */
unsigned long vga_fb_xrgb_want(void);
/** Docstring: Present a w x h XRGB frame. Returns 1 when composited, 0 when
 * the size is degenerate or larger than the backed surface. */
int vga_fb_blit_xrgb_window(long w, long h);
/** Docstring: Content area the WM gives the graphics window: the tiled cell
 * or the whole display, 0 x 0 while floating (the app chooses). */
void vga_fb_gfx_area(int *w, int *h);
/** Docstring: 1 when a page-directory index holds one of the shared
 * graphics buffers (framebuffer excluded). Every page-table path that must
 * share, skip or free those slots asks here. */
static inline int gfx_buf_slot(unsigned long pd_idx, unsigned shift)
{
    unsigned long xrgb = GFX_XRGB_ADDR >> shift;
    unsigned long xrgb_last = (GFX_XRGB_ADDR + GFX_XRGB_MAX_BYTES - 1) >> shift;
    return pd_idx == ((unsigned long)MINIOS_DOOM_BACKBUF_ADDR >> shift) ||
           pd_idx == ((unsigned long)MINIOS_NK_BACKBUF_ADDR >> shift) ||
           pd_idx == ((unsigned long)MINIOS_NK_RGB_ADDR >> shift) ||
           (pd_idx >= xrgb && pd_idx <= xrgb_last);
}
void vga_fb_blit_nk_window(void);
void vga_fb_blit_nk_rgb_window(void);
/* Window origin of the last Nuklear composite, so SYS_NK_FRAME can report
 * where the UI landed for mouse-coordinate translation. */
extern int nk_win_x, nk_win_y;

/* Palette indices */
#define COL_BLACK       0
#define COL_BG          1
#define COL_TASKBAR     2
#define COL_TASKBAR_TXT 3
#define COL_TITLEBAR    4
#define COL_TITLE_TXT   5
#define COL_TERMINAL    6
#define COL_TERM_TXT    7
#define COL_TERM_CUR    8
#define COL_BORDER      9
#define COL_WHITE       10
#define COL_SHADOW      11
#define COL_HIGHLIGHT   12
#define COL_SCROLLBAR   13
#define COL_SCROLL_THUMB 14

/* Wallpaper: a photographic background on the 8-bit desktop. The image
 * file below (800x600 RGB PNG on the ramdisk, produced by
 * tools/gen_desktop_pngs.py) is decoded once per boot via stbi_load_file,
 * stretched to the framebuffer and mapped to a fixed 6x6x6 websafe cube
 * at DAC 16-231, clear of the desktop (0-14) and icon (240-255) ranges. */
#define WALLPAPER_DIR  "wall/"
#define WALLPAPER_NAME "wallpaper.png"
#define THEME_DIR      "etc/themes/"
#define WALL_PAL_BASE  16
#define WALL_PAL_SIZE  216

#define FONT_W  8
#define FONT_H  8
/* Window title bar, a whole number of character rows. */
#define TITLE_H (2 * FONT_H)
#define TITLE_PAD 6

/* Upper bound on the terminal's size, used to size the live-screen buffer and
 * the scrollback ring. The framebuffer dimensions are clamped to these before
 * any buffer is indexed, so a very large display never overruns them. */
#define TERM_MAX_COLS 256
#define TERM_MAX_ROWS 256

/* Taskbar geometry (drawn at the bottom, height = one font row). */
#define TASKBAR_H         (3 * FONT_H)
/* Rows a window can never use: its own title bar and the taskbar. */
#define DESK_RESERVED_H   (TITLE_H + TASKBAR_H)
#define TASKBAR_LOGO      14
#define TASKBAR_START_PAD 8
#define TASKBAR_START_TEXT "Start"
#define TASKBAR_PAD        8
#define TASKBAR_CLOCK_CH   11     /* "HH:MM:SS PM" */
#define TASKBAR_VOL_CH     5      /* "NNN%" */
#define TASKBAR_VOL_STEP   10
#define TASKBAR_ICON_W     8
#define TASKBAR_BTN_W      8
/* Keyboard-layout widget: two-letter "EN"/"ES" label, click toggles. */
#define TASKBAR_KBD_CH     2      /* "EN" / "ES" */
#define TASKBAR_KBD_W      (TASKBAR_KBD_CH * FONT_W)
/* Theme widget: active theme name (clamped to 6 chars), click cycles. */
#define TASKBAR_THEME_CH   6
#define TASKBAR_THEME_W    (TASKBAR_THEME_CH * FONT_W)

/* Tiling snap zones (Alt is the WM modifier). */
#define TILING_LEFT          0
#define TILING_RIGHT         1
#define TILING_TOP           2
#define TILING_BOTTOM        3
#define TILING_TOP_LEFT      4
#define TILING_TOP_RIGHT     5
#define TILING_BOTTOM_LEFT   6
#define TILING_BOTTOM_RIGHT  7

/* Scrollbar geometry */
#define SCROLLBAR_W     8
#define SCROLLBAR_PAD   1

/* Title-bar window controls (minimize, maximize, close). Drawn as a strip of
 * three FONT_W-wide glyph buttons at the right end of any titled window
 * (terminal, DOOM, Nuklear); the mouse tick hit-tests them before drag. */
#define WM_BTN_W       14
#define WM_BTN_H       TITLE_H
#define WM_BTN_PAD     2
/* Diameter of the coloured dots and side of the 8-bit glyphs. */
#define WM_BTN_DOT     10
#define WM_BTN_GLYPH   8
#define WM_BTN_MIN     1
#define WM_BTN_MAX     2
#define WM_BTN_CLOSE   3

/* Terminal geometry (set by vga_fb layout engine) */
extern int term_x, term_y, term_cols, term_rows;

/* ---- Mouse state (updated by IRQ12 handler in sched.c) ---- */
typedef struct {
    int x, y;
    int buttons;
    int dx, dy;
    int wheel;
    int present;
} mouse_state_t;

extern mouse_state_t mouse_state;

/* ---- Scrollback ---- */
/* A scrollback line can be up to the widest terminal (TERM_MAX_COLS), and a
 * long logical line that wrapped across several screen rows is stored whole,
 * so the ring must not truncate it or a re-rendered line would be cut short. */
#define SB_MAX_LINES 256
#define SB_LINE_MAX  TERM_MAX_COLS

/* ---- Public API ---- */
void     vga_fb_init(void);
/* Feed one completed console line into the terminal history (the text-mode
 * console has no other history) and page that history by one screen
 * (dir -1 up, +1 down). The page keys drive the paging when the
 * framebuffer terminal is up. */
void     vga_fb_term_ring_init(void);
void     vga_fb_term_feed(const char *line, int len);
void     vga_fb_history_page(int dir);
void     vga_fb_clear(void);
void     vga_fb_pixel(int x, int y, uint8_t color);
void     vga_fb_rect(int x, int y, int w, int h, uint8_t color);
/* Direct RGB primitives: full depth in 32/24-bit, quantized in 8-bit. */
void     vga_fb_pixel_rgb(int x, int y, uint8_t r, uint8_t g, uint8_t b);
void     vga_fb_rect_rgb(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);
void     vga_fb_char(int col, int row, char c, uint8_t fg, uint8_t bg);
void     vga_fb_str(int col, int row, const char *s, uint8_t fg, uint8_t bg);
void     vga_fb_putc_term(char c);
/* Fast output is recorded at once and painted a little later. stale: text is
 * waiting to be painted (now 0: and it is time to). flush: paint it. Outside
 * vga_fb.c use console_flush, which takes the console lock. */
int      vga_fb_term_stale(int now);
void     vga_fb_term_flush(void);
void     vga_fb_puts_term(const char *s);
void     term_clear(void);
void     vga_fb_text_cursor(int col);
void     vga_fb_hide_text_cursor(void);
/* Packed-pixel primitives (0x00RRGGBB): the cursor layer draws through
 * these so it never touches raw framebuffer memory itself. */
unsigned long fb_read_packed(int x, int y);
void     fb_write_packed(int x, int y, unsigned long rgb);
void     vga_fb_draw_desktop(void);
void     vga_fb_toggle_fullscreen(void);
void     vga_fb_move_terminal(int dx, int dy);
void     vga_fb_snap_window(int zone);
void     vga_fb_resize(int dcols, int drows);
void     vga_fb_reset_default(void);
void     vga_fb_toggle_minimize(void);
int      vga_fb_is_minimized(void);
int      vga_fb_is_fullscreen(void);
/* Graphics window view (headers/wm_gfxview.h owns the math). Fullscreen
 * scales the app to the whole display with the aspect kept and takes the
 * keyboard; hidden minimizes it to its taskbar button while it keeps
 * running. Both glide between frames and return -1 without a program.
 * The origin is the content top-left an app subtracts from SYS_MOUSE
 * coordinates, and map_mouse converts a desktop pointer into the app's
 * back-buffer space when its view is scaled (1:1 views pass through). */
int      vga_fb_gfx_set_fullscreen(int on);
int      vga_fb_gfx_set_hidden(int hide);
const char *vga_fb_gfx_view_name(void);
void     vga_fb_gfx_origin(int *x, int *y);
void     vga_fb_gfx_map_mouse(int *x, int *y);
/* Row fast paths of the packed-pixel primitives (clipped once per row). */
void     fb_write_row_packed(int x, int y, const unsigned int *src, int n);
void     fb_read_row_packed(int x, int y, unsigned int *dst, int n);
int      vga_fb_close_active(void);
/* Multi-window manager: Alt-Tab focus cycle, Super-Tab tiling, second
 * terminal. Focus ids 0/1 = terminals, 2 = graphics window. */
#define WM_FOCUS_GFX 2
void     vga_fb_focus_next(void);
int      vga_fb_focus_id(int id);
int      vga_fb_focus_get(void);
/* Focus event bus (wm_notify.h): last move for serial-observable state,
 * plus programmatic reporting for focus moves owned by other units. */
const wm_notify_event_t *vga_fb_focus_event(void);
void     vga_fb_focus_report(int before, int source);
int      vga_fb_theme_name(char *dst, int cap);
/* PS/2 ownership for pid: 1 when pid may consume the keyboard port. One
 * keyboard feeds every window, so the focused window owns it: a background
 * gfx job reads only while the gfx window is focused, the shell only while
 * a terminal is. A legacy foreground program owns everything (its shell is
 * blocked, so there is nobody to steal from). Serial stays shell-only. */
int      vga_fb_ps2_owner(int pid);
int      vga_fb_nterms_get(void);
int      vga_fb_term_split(void);
int      vga_fb_term_close_focused(void);
void     vga_fb_tile_all(void);
int      vga_fb_layout_set(int mode);
void     vga_fb_layout_cycle(void);
int      vga_fb_layout_get(void);
const char *vga_fb_layout_name(void);
void     vga_fb_list_windows(void);
int      wm_close_pending(void);
void     wm_clear_close(void);
int      wm_gfx_mode_active(void);
void vga_fb_mouse_tick(void);
/* Desktop tick for a kernel wait loop (foreground process wait, mrun):
 * runs vga_fb_mouse_tick at DESKTOP_TICK_INTERVAL unless the exec frame's
 * timer ISR already owns it. */
void vga_fb_wait_tick(void);
/* The same whoever owns the desktop, for a port whose timer interrupt does
 * not run it. */
void vga_fb_poll_tick(void);
void vga_fb_mouse_init(void);
/* Dock click bounce (Mac style): arm count and strip repaints while live,
 * for the serial-observable proof (`wm state` reports both). */
void dock_bounce_counts(unsigned long *kicks, unsigned long *paints);
void dock_click_count(unsigned long *edges);
int dock_pending_active(void);
/* Fluid dock magnification (headers/wm_dock.h): live bell level
 * (0..WM_DOCK_LEVEL_ONE) and the strip repaints that drew a swollen icon. */
void dock_mag_counts(int *level, unsigned long *paints);
/* Frosted glass (headers/wm_blur.h): whether translucent panels blur their
 * backdrop right now and how many have since boot. */
void chrome_blur_counts(int *active, unsigned long *panels);

/* Desktop effects (DOOM melt, kernel/vga_fx.c). The framebuffer must show
 * the old pixels on melt entry and shows the new pixels on return; snapshots
 * are heap buffers of packed pixels (fb_read_packed order), 0 on OOM or a
 * degenerate rect. A disabled effect or a failed snapshot leaves the new
 * frame in place, so every entry fails closed to a plain redraw. */
void vga_fx_set_enabled(int on);
int vga_fx_enabled(void);
unsigned int *vga_fx_snap_rect(int x, int y, int w, int h);
void vga_fx_restore_rect(int x, int y, int w, int h, const unsigned int *buf);
void vga_fx_free(unsigned int *buf);
void vga_fx_melt_rect(int x, int y, int w, int h,
    const unsigned int *oldb, const unsigned int *newb);
void vga_fx_melt_from_black(int x, int y, int w, int h, const unsigned int *newb);
void vga_fx_burn_rect(int x, int y, int w, int h,
    const unsigned int *oldb, const unsigned int *newb, int stride);
void vga_fx_genie_rect(int wx, int wy, int ww, int wh, int tx, int ty,
    const unsigned int *bgb, const unsigned int *winb, int reverse);
/* Melt transitions completed since boot (boot melt counts, so a fresh shell
 * already reports 1 with the effect on). Serial-observable proof the melts
 * ran, in the same spirit as `gfx frames`. */
extern unsigned long fx_melts_completed;
extern unsigned long fx_burns_completed;
extern unsigned long fx_genies_completed;

/* Graphics-mode pointer. SYS_VGA_MODE toggles vga_fb_set_gfx_mode; while a
 * ring-3 graphics program owns the display the kernel idle loop (and with it
 * vga_fb_mouse_tick) never runs, so the frame-composite functions restore the
 * previous frame's pointer before the blit and redraw it after, keeping the
 * desktop pointer visible over the whole display without leaving trails. */
void vga_fb_set_gfx_mode(int on);

extern int vga_fb_active;

/** Docstring: 8-row bitmap glyph of a code point (never null). */
const unsigned char *vga_fb_glyph(unsigned long cp);
/** Docstring: Decode an image into a heap 32x32 RGBA icon, null when it is
 * missing or undecodable. */
const unsigned char *vga_fb_icon(const char *path);
/** Docstring: Repaint one rect off screen through paint() and present it in
 * one copy, keeping the pointer's saved background honest. */
void vga_fb_overlay_paint(int x, int y, int w, int h, void (*paint)(void));

/** Docstring: Settings hooks: dock visibility, wallpaper file under
 * WALLPAPER_DIR and theme under THEME_DIR. The setters return 0, or -1
 * leaving the previous choice when the file is missing or undecodable. */
int vga_fb_dock_shown(void);
void vga_fb_dock_show(int on);
/** Docstring: The profile card, the terminal text colour (by its place in the
 * terminal_color setting), whether it uses the small font, and the size terminals open with. */
int vga_fb_card_shown(void);
void vga_fb_card_show(int on);
int vga_fb_term_color_get(void);
void vga_fb_term_color(int choice);
void vga_fb_term_default(int cols, int rows);
int vga_fb_term_font_get(void);
void vga_fb_term_font(int small);
const char *vga_fb_wallpaper_name(void);
int vga_fb_wallpaper_set(const char *name);
int vga_fb_theme_set(const char *name);

#endif

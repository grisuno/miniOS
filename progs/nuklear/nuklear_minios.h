#ifndef NUKLEAR_MINIOS_H
#define NUKLEAR_MINIOS_H

/* nuklear_minios.h — MiniOS platform layer for Nuklear.
 *
 * A ring-3 static ELF app (the node editor) drives Nuklear over this layer:
 * it renders into the 8-bit kernel-heap back-buffer at NK_BACKBUF_ADDR and
 * calls SYS_NK_FRAME (220) so the kernel composites it as a titled window on
 * the desktop, exactly like the DOOM window. The layer owns the hybrid
 * palette (indices 0-14 keep the desktop colors, 15-255 are the UI ramp),
 * the 8x8 bitmap font, the software command rasterizer and the input
 * translation (raw PS/2 scancodes -> Nuklear keys/unicode, mouse state).
 */

#include <stdint.h>
#include "minios_abi.h"

/* Forward declarations so this header is self-contained when included
 * without nuklear.h first (font8x8.c does exactly that). */
struct nk_context;
struct nk_user_font;
struct nk_command_buffer;

#define NK_W           MINIOS_NK_W
#define NK_H           MINIOS_NK_H
#define NK_BACKBUF      ((volatile uint8_t *)MINIOS_NK_BACKBUF_ADDR)
/* RGB companion buffer (R,G,B byte order, NK_W x NK_H). Mapped only by
 * ABI-v7 kernels; nk_rgb_available() probes it once via the fb_info 4th
 * word, so old kernels keep the indexed path without ever faulting. */
#define NK_RGB_BUF      ((volatile uint8_t *)MINIOS_NK_RGB_ADDR)

/* 1 when the kernel maps NK_RGB_BUF (cached probe, 0 on old kernels). */
int nk_rgb_available(void);
/* Resolve one hybrid palette index to its exact RGB triple (canvas and
 * preview mirrors that own indexed pixels reuse the same table the
 * rasterizer draws through, so both buffers agree pixel for pixel). */
void nk_idx_to_rgb(int idx, unsigned char *r, unsigned char *g,
                   unsigned char *b);

/* Alignment of the memory handed to nk_init_fixed. Nuklear places its
 * commands at aligned addresses but walks them by offset from the start of
 * the block, so an unaligned block draws an empty window. */
#define NK_MINIOS_MEMORY __attribute__((aligned(16)))

/* MiniOS syscalls used by the platform. */
long nk_sys_time_ms(void);
long nk_sys_kbd(void);
long nk_sys_palette(const unsigned char *pal768);
long nk_sys_kbd_raw(int on);
long nk_sys_vga_mode(int on);
long nk_sys_fb_info(int *w, int *h, int *pitch);
long nk_sys_mouse(int *xybw);          /* int[4]: x, y, buttons, wheel */
/* Call SYS_MOUSE with a pointer that is NOT in the user window; the kernel
 * must reject it with -EFAULT. Used by --selftest to prove the pointer
 * validation, so a mutant that drops the bounds check is killed. */
long nk_sys_mouse_badptr(void);
long nk_sys_nk_frame(int *origin);     /* int[2]: window content origin */
long nk_sys_gfx_set_title(const char *t); /* taskbar title + icon match */

/* Hybrid palette: indices 0-14 are the desktop colors (kept so the desktop
 * behind the window never recolors); 15-255 are the UI ramp. */
void nk_build_palette(unsigned char *pal768);

/* 8x8 bitmap font (ASCII 32..127), shared with the rasterizer. */
extern const uint8_t nk_font8x8[96][8];

/* Resolve one code point to its 8-row glyph: ASCII from nk_font8x8, the
 * extended set (font_ext.h) for UTF-8 text, '?' for the rest. */
const uint8_t *nk_glyph_cp(unsigned long cp);

/* The nk_user_font for this backend: 8x8 monospace. */
struct nk_user_font nk_minios_font(void);
/* The desktop's antialiased proportional face (etc/ui.fnt), or the 8x8 one
 * when the file is missing or damaged. For apps with no character grid. */
struct nk_user_font nk_ui_font(void);

/* Rasterize the Nuklear command list into the back-buffer. */
void nk_rasterize(struct nk_context *ctx);

/* Caller-owned image for NK_COMMAND_IMAGE: palette-indexed pixels plus a
 * 0/1 alpha mask (mask 0 skips the pixel, so icons keep transparency).
 * The app keeps the buffers alive while the image is used; the backend
 * only reads. Bounds are fail closed: a null descriptor, a null plane or
 * a non-positive/excessive extent draws nothing. */
#define NK_MINIOS_IMG_MAX 64
struct nk_minios_img {
    const unsigned char *px;
    const unsigned char *mask;
    int w;
    int h;
};

/* Feed raw keyboard scancodes and mouse state into the Nuklear context.
 * Call between nk_input_begin/nk_input_end of the application loop.
 * The mouse position is translated from desktop coordinates into the UI
 * window's local coordinates using the last origin returned by
 * SYS_NK_FRAME (nk_set_window_origin). */
void nk_set_window_origin(int x, int y);
void nk_poll_input(struct nk_context *ctx);

/* WM quit gesture: ESC or Alt+F4 since the last poll (1 once, then
 * clears). Every NK app checks this per frame so closing never depends
 * on the title-bar X alone. */
int nk_quit_requested(void);

/* Raw scancode hook: piano-style apps need note on/off with break events,
 * which the Nuklear key/unicode translation discards. When set, the hook
 * fires for every PS/2 set-1 scancode drained by nk_poll_input, after E0
 * decoding: code is the 7-bit code, make is 1 on press and 0 on release,
 * e0 is 1 for extended keys. The hook must never block; it runs in the
 * app's input poll. */
typedef void (*nk_scancode_cb)(int code, int make, int e0, void *ud);
void nk_set_scancode_hook(nk_scancode_cb cb, void *ud);

#endif
/** Docstring: ui_font.c -- interface text for the desktop (ui_font.h).
 *
 * The font file is read once, on the first text drawn after the ramdisk is
 * up, into a heap buffer that lives as long as the desktop. */
#include "kernel.h"
#include "vga_fb.h"
#include "wm_chrome.h"
#include "ui_font.h"
#include "../progs/utf8.h"

static ui_font_t ui_font;
static ui_font_t term_font;
static int ui_font_state;
static int term_font_state;

#define UI_FONT_UNTRIED 0
#define UI_FONT_READY   1
#define UI_FONT_ABSENT  2

/** Docstring: Load a font on first use; a missing or refused file is reported
 * once and the 8x8 font takes over. */
static int font_ready(const char *path, ui_font_t *font, int *state) {
    KFILE *f;
    unsigned char *blob;
    unsigned long n = 0;
    int c;
    if (*state != UI_FONT_UNTRIED) return *state == UI_FONT_READY;
    *state = UI_FONT_ABSENT;
    f = kfopen(path, "r");
    if (!f) return 0;
    blob = (unsigned char *)kmalloc(UI_FONT_MAX_BYTES);
    while (blob && n < UI_FONT_MAX_BYTES && (c = kfgetc(f)) != EOF) blob[n++] = (unsigned char)c;
    kfclose(f);
    if (blob && ui_font_parse(blob, n, font)) {
        *state = UI_FONT_READY;
        return 1;
    }
    if (blob) kfree(blob);
    serial_puts("ui: ");
    serial_puts(path);
    serial_puts(" refused, using the bitmap font\n");
    return 0;
}

static int ui_font_ready(void) {
    return font_ready(UI_FONT_PATH, &ui_font, &ui_font_state);
}

const unsigned char *term_font_glyph(unsigned long cp) {
    unsigned adv;
    if (term_font_state == UI_FONT_UNTRIED && font_ready(TERM_FONT_PATH, &term_font, &term_font_state) &&
        !ui_font_is_cell(&term_font, TERM_FONT_W, TERM_FONT_H)) term_font_state = UI_FONT_ABSENT;
    if (term_font_state != UI_FONT_READY) return 0;
    if (cp - UI_FONT_ASCII_FIRST >= term_font.ascii_count && cp - UI_FONT_LATIN_FIRST >= term_font.latin_count)
        return 0;
    return ui_font_glyph(&term_font, cp, &adv);
}

int ui_text_height(void) {
    return ui_font_ready() ? (int)ui_font.height : FONT_H;
}

int ui_text_width(const char *s) {
    int len = (int)kstrlen(s), k = 0, w = 0;
    int have = ui_font_ready();
    while (k < len) {
        unsigned long cp = 0;
        unsigned adv = FONT_W;
        int used = utf8_next((const unsigned char *)s + k, len - k, &cp);
        if (used <= 0) break;
        if (have) (void)ui_font_glyph(&ui_font, cp, &adv);
        w += (int)adv;
        k += used;
    }
    return w;
}

/** Docstring: Blend one glyph's coverage onto the render target. */
static void ui_glyph_blend(int x, int y, const unsigned char *rows, unsigned adv, unsigned long rgb) {
    unsigned i, j;
    for (j = 0; j < ui_font.height; j++)
        for (i = 0; i < adv; i++) {
            int a = rows[j * adv + i];
            if (a == 0) continue;
            fb_write_packed(x + (int)i, y + (int)j,
                            a == WM_CHROME_ALPHA_OPAQUE ? rgb :
                            wm_chrome_blend(fb_read_packed(x + (int)i, y + (int)j), rgb, a));
        }
}

/** Docstring: Draw one 8x8 bitmap glyph, the fallback face. */
static void ui_glyph_bitmap(int x, int y, unsigned long cp, unsigned long rgb) {
    const unsigned char *g = vga_fb_glyph(cp);
    int i, j;
    for (j = 0; j < FONT_H; j++)
        for (i = 0; i < FONT_W; i++)
            if (g[j] & (0x80 >> i)) fb_write_packed(x + i, y + j, rgb);
}

int ui_text(int x, int y, int max_w, const char *s, unsigned long rgb) {
    int len = (int)kstrlen(s), k = 0, w = 0;
    int have = ui_font_ready();
    while (k < len) {
        unsigned long cp = 0;
        unsigned adv = FONT_W;
        const unsigned char *rows = 0;
        int used = utf8_next((const unsigned char *)s + k, len - k, &cp);
        if (used <= 0) break;
        if (have) rows = ui_font_glyph(&ui_font, cp, &adv);
        if (max_w > 0 && w + (int)adv > max_w) break;
        if (rows) ui_glyph_blend(x + w, y, rows, adv, rgb);
        else if (!have) ui_glyph_bitmap(x + w, y, cp, rgb);
        w += (int)adv;
        k += used;
    }
    return w;
}

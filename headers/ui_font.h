/** Docstring: ui_font.h -- antialiased interface font (docs/spec/desktop.md,
 * "Interface font").
 *
 * The desktop's own text (taskbar, start menu) is drawn from etc/ui.fnt, a
 * file tools/mk_ui_font.py bakes from a TrueType face. The parser below is
 * pure and host-tested (tests/test_startmenu.c): a file it refuses leaves
 * the desktop on the 8x8 bitmap font, never with a half-read table. */
#ifndef UI_FONT_H
#define UI_FONT_H

#define UI_FONT_PATH       "etc/ui.fnt"
/** Docstring: Terminal text: the same format with every glyph one cell. */
#define TERM_FONT_PATH     "etc/term.fnt"
#define TERM_FONT_W        8u
#define TERM_FONT_H        16u
#define UI_FONT_MAX_BYTES  65536UL
#define UI_FONT_HEADER     12u
#define UI_FONT_GLYPH_REC  6u
#define UI_FONT_MAX_CELL   32u
#define UI_FONT_ASCII_FIRST 0x20u
#define UI_FONT_LATIN_FIRST 0xA0u

/** Docstring: A validated view of a font file in memory. */
typedef struct {
    const unsigned char *blob;
    unsigned height;
    unsigned baseline;
    unsigned ascii_count;
    unsigned latin_count;
} ui_font_t;

/** Docstring: Little-endian field reads, alignment free. */
static inline unsigned ui_font_u16(const unsigned char *p) {
    return (unsigned)p[0] | ((unsigned)p[1] << 8);
}
static inline unsigned ui_font_u32(const unsigned char *p) {
    return ui_font_u16(p) | (ui_font_u16(p + 2) << 16);
}

/** Docstring: Validate a whole font file: magic, bounds of the glyph table
 * and of every glyph's rows. Returns 1 and fills f, or 0 leaving it alone. */
static inline int ui_font_parse(const unsigned char *blob, unsigned long len, ui_font_t *f) {
    unsigned h, n, i;
    if (!blob || !f || len < UI_FONT_HEADER || len > UI_FONT_MAX_BYTES) return 0;
    if (blob[0] != 'M' || blob[1] != 'U' || blob[2] != 'F' || blob[3] != '1') return 0;
    h = blob[4];
    if (h == 0 || h > UI_FONT_MAX_CELL || blob[5] > h) return 0;
    n = ui_font_u16(blob + 6) + ui_font_u16(blob + 8);
    if (n == 0 || UI_FONT_HEADER + (unsigned long)n * UI_FONT_GLYPH_REC > len) return 0;
    for (i = 0; i < n; i++) {
        const unsigned char *g = blob + UI_FONT_HEADER + i * UI_FONT_GLYPH_REC;
        unsigned adv = g[0];
        unsigned long off = ui_font_u32(g + 2);
        if (adv == 0 || adv > UI_FONT_MAX_CELL) return 0;
        if (off > len || (unsigned long)adv * h > len - off) return 0;
    }
    f->blob = blob;
    f->height = h;
    f->baseline = blob[5];
    f->ascii_count = ui_font_u16(blob + 6);
    f->latin_count = ui_font_u16(blob + 8);
    return 1;
}

/** Docstring: Coverage rows and advance of a code point; an unknown one
 * answers the question mark. Returns 0 when even that is missing. */
static inline const unsigned char *ui_font_glyph(const ui_font_t *f, unsigned long cp, unsigned *adv) {
    unsigned long i;
    const unsigned char *g;
    if (cp >= UI_FONT_ASCII_FIRST && cp - UI_FONT_ASCII_FIRST < f->ascii_count)
        i = cp - UI_FONT_ASCII_FIRST;
    else if (cp >= UI_FONT_LATIN_FIRST && cp - UI_FONT_LATIN_FIRST < f->latin_count)
        i = f->ascii_count + (cp - UI_FONT_LATIN_FIRST);
    else if ('?' - UI_FONT_ASCII_FIRST < f->ascii_count)
        i = '?' - UI_FONT_ASCII_FIRST;
    else
        return 0;
    g = f->blob + UI_FONT_HEADER + i * UI_FONT_GLYPH_REC;
    *adv = g[0];
    return f->blob + ui_font_u32(g + 2);
}

/** Docstring: 1 when every glyph fills a w by h cell, 1 only then: terminal
 * cells are painted without asking each glyph for its width. */
static inline int ui_font_is_cell(const ui_font_t *f, unsigned w, unsigned h) {
    unsigned i;
    if (f->height != h || f->ascii_count < '?' - UI_FONT_ASCII_FIRST + 1u) return 0;
    for (i = 0; i < f->ascii_count + f->latin_count; i++)
        if (f->blob[UI_FONT_HEADER + i * UI_FONT_GLYPH_REC] != w) return 0;
    return 1;
}

/** Docstring: Coverage of a code point in the terminal font, TERM_FONT_W by
 * TERM_FONT_H bytes; 0 when the font lacks it or is not installed. */
const unsigned char *term_font_glyph(unsigned long cp);

/** Docstring: Line height of interface text in pixels. */
int ui_text_height(void);
/** Docstring: Width of a UTF-8 string in pixels. */
int ui_text_width(const char *s);
/** Docstring: Draw UTF-8 text over whatever is there, cut at max_w pixels
 * (0 means no limit). rgb is 0xRRGGBB. Returns the width drawn. */
int ui_text(int x, int y, int max_w, const char *s, unsigned long rgb);

#endif

/** Docstring: test_startmenu.c -- host proof of the start menu's decisions
 * and of the interface font parser. */
#include <stdio.h>
#include <string.h>
#include "startmenu_model.h"
#include "ui_font.h"

static int failures;
#define CHECK(c, m) do { if (!(c)) { printf("FAIL %s\n", m); failures++; } } while (0)

/** Docstring: Catalogue lines, good and hostile. */
static void test_parse(void) {
    sm_entry_t e;
    char big[256];
    CHECK(sm_parse("Games|Quake 2|icons/q.png|run q +set basedir .\n", &e), "a full line parses");
    CHECK(strcmp(e.group, "Games") == 0 && strcmp(e.name, "Quake 2") == 0, "names keep inner blanks");
    CHECK(strcmp(e.cmd, "run q +set basedir .") == 0, "the command keeps its arguments");
    CHECK(sm_parse(" A | B |c| d | e \r\n", &e) && strcmp(e.cmd, "d | e") == 0 &&
          strcmp(e.name, "B") == 0, "blanks trimmed, a pipe belongs to the command");
    CHECK(!sm_parse("# note|x|y|z", &e), "comments skipped");
    CHECK(!sm_parse("", &e) && !sm_parse("\n", &e), "blank lines skipped");
    CHECK(!sm_parse("a|b|c", &e) && !sm_parse("a||c|d", &e) && !sm_parse("a|b|c|", &e), "a missing field refuses");
    memset(big, 'x', sizeof(big) - 1);
    memcpy(big, "a|b|c|", 6);
    big[sizeof(big) - 1] = '\0';
    CHECK(!sm_parse(big, &e), "an overlong command refuses instead of truncating");
    big[6 + SM_CMD_LEN - 1] = '\0';
    CHECK(sm_parse(big, &e) && strlen(e.cmd) == SM_CMD_LEN - 1, "the longest command fits");
}

/** Docstring: Search over name, group and command. */
static void test_filter(void) {
    sm_entry_t all[3] = {
        { "Games", "DOOM", "i", "doomgeneric.elf" },
        { "System", "Files", "i", "file" },
        { "Develop", "Level Editor", "i", "doomedit" }
    };
    unsigned char out[SM_MAX_ENTRIES];
    CHECK(sm_filter(all, 3, "", out) == 3 && out[2] == 2, "an empty query shows all in order");
    CHECK(sm_filter(all, 3, "dOOm", out) == 2 && out[0] == 0 && out[1] == 2, "case blind, command included");
    CHECK(sm_filter(all, 3, "sys", out) == 1 && out[0] == 1, "group matches");
    CHECK(sm_filter(all, 3, "filesx", out) == 0, "a longer query does not match a prefix");
}

/** Docstring: Placement, hit test and selection. */
static void test_geometry(void) {
    sm_layout_t l;
    int idx = -1, sel, top;
    CHECK(sm_layout(1024, 768, 24, &l) && l.rows == SM_MAX_ROWS, "full list at 1024x768");
    CHECK(l.y >= 0 && l.y + l.h <= 768 - 24, "the menu sits above the taskbar");
    CHECK(sm_layout(640, 480, 24, &l) && l.rows > 5 && l.y >= 0, "it shrinks at 640x480");
    CHECK(!sm_layout(320, 200, 24, &l), "a display it cannot fit refuses");
    sm_layout(1024, 768, 24, &l);
    CHECK(sm_hit(&l, l.x - 1, l.y, &idx) == SM_HIT_OUTSIDE, "left of the panel is outside");
    CHECK(sm_hit(&l, l.x + l.w, l.y + 5, &idx) == SM_HIT_OUTSIDE, "right edge excluded");
    CHECK(sm_hit(&l, l.x + 20, l.y + 5, &idx) == SM_HIT_PANEL, "the search box is panel");
    CHECK(sm_hit(&l, l.x + 20, sm_rows_y(&l) + SM_ROW_H, &idx) == SM_HIT_ROW && idx == 1, "second row");
    CHECK(sm_hit(&l, l.x + l.w - SM_PAD - 1, l.y + l.h - 3, &idx) == SM_HIT_FOOTER &&
          idx == SM_FOOTER_BTNS - 1, "last footer button");
    sel = 99; top = 0;
    sm_clamp(20, 5, &sel, &top);
    CHECK(sel == 19 && top == 15, "past the end lands on the last, in view");
    sel = -3;
    sm_clamp(20, 5, &sel, &top);
    CHECK(sel == 0 && top == 0, "before the start lands on the first");
    sel = 4; top = 7;
    sm_clamp(0, 5, &sel, &top);
    CHECK(sel == 0 && top == 0, "an empty list keeps zero");
}

/** Docstring: The terminal font fills its cell exactly. */
static void test_term_font(const char *path) {
    static unsigned char blob[UI_FONT_MAX_BYTES + 1];
    ui_font_t f;
    unsigned long n;
    FILE *fh = fopen(path, "rb");
    CHECK(fh != 0, "terminal font opens");
    if (!fh) return;
    n = fread(blob, 1, sizeof(blob), fh);
    fclose(fh);
    CHECK(ui_font_parse(blob, n, &f) && ui_font_is_cell(&f, TERM_FONT_W, TERM_FONT_H), "every terminal glyph is one cell");
    CHECK(!ui_font_is_cell(&f, TERM_FONT_W, TERM_FONT_H - 1), "another height is refused");
    blob[UI_FONT_HEADER + 40 * UI_FONT_GLYPH_REC]--;
    CHECK(!ui_font_is_cell(&f, TERM_FONT_W, TERM_FONT_H), "one narrower glyph is refused");
}

/** Docstring: The shipped font parses and damaged copies are refused. */
static void test_font(const char *path) {
    static unsigned char blob[UI_FONT_MAX_BYTES + 1];
    ui_font_t f;
    unsigned adv = 0, q = 0;
    unsigned long n;
    FILE *fh = fopen(path, "rb");
    CHECK(fh != 0, "font file opens");
    if (!fh) return;
    n = fread(blob, 1, sizeof(blob), fh);
    fclose(fh);
    CHECK(ui_font_parse(blob, n, &f), "the shipped font parses");
    CHECK(ui_font_glyph(&f, 'W', &adv) && adv > 8, "W is wider than a bitmap cell");
    CHECK(ui_font_glyph(&f, 'i', &q) && q < adv, "the face is proportional");
    CHECK(ui_font_glyph(&f, 0xF1, &adv) != ui_font_glyph(&f, '?', &q), "Latin-1 letters are present");
    CHECK(ui_font_glyph(&f, 0x4E2D, &adv) == ui_font_glyph(&f, '?', &q), "an unknown one is a question mark");
    CHECK(!ui_font_is_cell(&f, 8, f.height), "a proportional face is no terminal font");
    CHECK(!ui_font_parse(blob, n - 1, &f), "a truncated file refuses");
    CHECK(!ui_font_parse(blob, 10, &f), "a bare header refuses");
    blob[UI_FONT_HEADER + 4] = 0xFF;
    CHECK(!ui_font_parse(blob, n, &f), "a glyph pointing outside refuses");
    blob[0] = 'X';
    CHECK(!ui_font_parse(blob, n, &f), "a foreign magic refuses");
}

int main(int argc, char **argv) {
    test_parse();
    test_filter();
    test_geometry();
    test_font(argc > 1 ? argv[1] : "progs/etc/ui.fnt");
    test_term_font(argc > 2 ? argv[2] : "progs/etc/term.fnt");
    printf(failures ? "startmenu: %d failures\n" : "startmenu: ok\n", failures);
    return failures != 0;
}

/** Docstring: startmenu_model.h -- the start menu without pixels
 * (docs/spec/desktop.md, "Start menu").
 *
 * Catalogue parsing, search, selection, scrolling and geometry as pure
 * integer code, host-tested by tests/test_startmenu.c. kernel/startmenu.c
 * draws what this decides. */
#ifndef STARTMENU_MODEL_H
#define STARTMENU_MODEL_H

#define SM_MAX_ENTRIES 64
#define SM_GROUP_LEN   14
#define SM_NAME_LEN    28
#define SM_ICON_LEN    40
#define SM_CMD_LEN     64
#define SM_QUERY_LEN   24

/** Docstring: One launchable application: etc/startmenu, one per line. */
typedef struct {
    char group[SM_GROUP_LEN];
    char name[SM_NAME_LEN];
    char icon[SM_ICON_LEN];
    char cmd[SM_CMD_LEN];
} sm_entry_t;

/** Docstring: Fixed metrics in pixels. */
#define SM_W          360
#define SM_PAD        10
#define SM_SEARCH_H   30
#define SM_ROW_H      30
#define SM_FOOTER_H   34
#define SM_MARGIN     6
#define SM_MAX_ROWS   14
#define SM_FOOTER_BTNS 3

/** Docstring: What a point on the menu means. */
enum {
    SM_HIT_OUTSIDE = -1,
    SM_HIT_PANEL = 0,
    SM_HIT_ROW = 1,
    SM_HIT_FOOTER = 2
};

/** Docstring: Placed menu: panel rect and visible row count. */
typedef struct {
    int x, y, w, h;
    int rows;
} sm_layout_t;

/** Docstring: Copy one |-separated field with surrounding blanks dropped.
 * Returns the next field's start, or 0 when the field is empty or does not
 * fit: a truncated command must never be launched. */
static inline const char *sm_field(const char *s, char *dst, int cap, int last) {
    int n = 0, end = 0;
    while (*s == ' ' || *s == '\t') s++;
    while (*s && *s != '\n' && *s != '\r' && (last || *s != '|')) {
        if (n >= cap - 1) return 0;
        dst[n++] = *s;
        if (*s != ' ' && *s != '\t') end = n;
        s++;
    }
    dst[end] = '\0';
    if (end == 0) return 0;
    if (!last) return *s == '|' ? s + 1 : 0;
    return s;
}

/** Docstring: Parse "group|name|icon|command". Comments, blank lines and
 * malformed ones answer 0. */
static inline int sm_parse(const char *line, sm_entry_t *e) {
    const char *s = line;
    if (!line || !e || *line == '#') return 0;
    if (!(s = sm_field(s, e->group, SM_GROUP_LEN, 0))) return 0;
    if (!(s = sm_field(s, e->name, SM_NAME_LEN, 0))) return 0;
    if (!(s = sm_field(s, e->icon, SM_ICON_LEN, 0))) return 0;
    return sm_field(s, e->cmd, SM_CMD_LEN, 1) != 0;
}

/** Docstring: ASCII lower case. */
static inline char sm_lower(char c) {
    return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
}

/** Docstring: Case-insensitive substring test. */
static inline int sm_contains(const char *hay, const char *needle) {
    int i, k;
    for (i = 0;; i++) {
        for (k = 0; needle[k] && sm_lower(hay[i + k]) == sm_lower(needle[k]); k++)
            if (!hay[i + k]) return 0;
        if (!needle[k]) return 1;
        if (!hay[i]) return 0;
    }
}

/** Docstring: Entries matching a query by name, group or command, in
 * catalogue order. Returns how many indices were written. */
static inline int sm_filter(const sm_entry_t *all, int n, const char *query, unsigned char *out) {
    int i, m = 0;
    for (i = 0; i < n && i < SM_MAX_ENTRIES; i++)
        if (!query[0] || sm_contains(all[i].name, query) ||
            sm_contains(all[i].group, query) || sm_contains(all[i].cmd, query))
            out[m++] = (unsigned char)i;
    return m;
}

/** Docstring: Place the menu above a taskbar of height bar on a w x h
 * display, with as many rows as fit. Returns 0 when nothing usable fits. */
static inline int sm_layout(int w, int h, int bar, sm_layout_t *l) {
    int room = h - bar - 2 * SM_MARGIN - 2 * SM_PAD - SM_SEARCH_H - SM_FOOTER_H;
    int rows = room / SM_ROW_H;
    if (rows > SM_MAX_ROWS) rows = SM_MAX_ROWS;
    if (rows < 1 || w < SM_W + 2 * SM_MARGIN) return 0;
    l->rows = rows;
    l->w = SM_W;
    l->h = 2 * SM_PAD + SM_SEARCH_H + rows * SM_ROW_H + SM_FOOTER_H;
    l->x = SM_MARGIN;
    l->y = h - bar - SM_MARGIN - l->h;
    return 1;
}

/** Docstring: Top edge of the row list. */
static inline int sm_rows_y(const sm_layout_t *l) {
    return l->y + SM_PAD + SM_SEARCH_H;
}

/** Docstring: Classify a point; idx receives the visible row or the footer
 * button. */
static inline int sm_hit(const sm_layout_t *l, int px, int py, int *idx) {
    int ry = sm_rows_y(l);
    int fy = ry + l->rows * SM_ROW_H;
    if (px < l->x || py < l->y || px >= l->x + l->w || py >= l->y + l->h) return SM_HIT_OUTSIDE;
    if (py >= ry && py < fy) {
        *idx = (py - ry) / SM_ROW_H;
        return SM_HIT_ROW;
    }
    if (py >= fy && px >= l->x + SM_PAD && px < l->x + l->w - SM_PAD) {
        *idx = ((px - l->x - SM_PAD) * SM_FOOTER_BTNS) / (l->w - 2 * SM_PAD);
        return SM_HIT_FOOTER;
    }
    return SM_HIT_PANEL;
}

/** Docstring: Keep a selection inside [0, count) and scrolled into view. */
static inline void sm_clamp(int count, int rows, int *sel, int *top) {
    if (*sel >= count) *sel = count - 1;
    if (*sel < 0) *sel = 0;
    if (*sel < *top) *top = *sel;
    if (*sel >= *top + rows) *top = *sel - rows + 1;
    if (*top > count - rows) *top = count - rows;
    if (*top < 0) *top = 0;
}

#endif

/** Docstring: startmenu.c -- draws and drives the start menu
 * (docs/spec/desktop.md, "Start menu"; the decisions are in
 * startmenu_model.h).
 *
 * The menu floats above every window, graphics ones included. While it is
 * open terminals and graphics programs keep running and keep their frames,
 * but only a desktop composition paints them, so nothing ever draws over
 * the menu. A choice is only recorded here: launching runs a program, which
 * the keyboard path must not do, so the desktop tick collects it. */
#include "kernel.h"
#include "vga_fb.h"
#include "ui_font.h"
#include "startmenu.h"
#include "startmenu_model.h"

#define SM_CATALOGUE   "etc/startmenu"
#define SM_LINE_LEN    160
#define SM_ICON_PX     24
#define SM_ICON_SRC    32
#define SM_RGB_PANEL   0x1B1E27UL
#define SM_RGB_FIELD   0x2A2F3CUL
#define SM_RGB_EDGE    0x3E4558UL
#define SM_RGB_SELECT  0x35507EUL
#define SM_RGB_TEXT    0xF2F4F8UL
#define SM_RGB_DIM     0x98A1B3UL
#define SM_WHEEL_ROWS  3

_Static_assert(SM_CMD_LEN == STARTMENU_CMD_MAX, "startmenu_take buffer");

static sm_entry_t *sm_all;
static const unsigned char **sm_icons;
static int sm_count;
static unsigned char sm_vis[SM_MAX_ENTRIES];
static int sm_nvis, sm_sel, sm_top;
static char sm_query[SM_QUERY_LEN];
static int sm_qlen;
static volatile int sm_open;
static int sm_foot = -1;
static int sm_px = -1, sm_py = -1;
static char sm_launch[SM_CMD_LEN];
static volatile int sm_launch_ready;

/** Docstring: Footer buttons, left to right. */
static const char *const sm_foot_label[SM_FOOTER_BTNS] = { "Settings", "Restart", "Shut down" };
static const char *const sm_foot_cmd[SM_FOOTER_BTNS] = { "settings", "reboot", "poweroff" };

int startmenu_is_open(void) { return sm_open; }

/** Docstring: Read the catalogue once. A missing file or no memory leaves an
 * empty list; the footer still works. */
void startmenu_init(void) {
    char line[SM_LINE_LEN];
    KFILE *f;
    if (sm_all) return;
    sm_all = (sm_entry_t *)kmalloc(SM_MAX_ENTRIES * sizeof(sm_entry_t));
    sm_icons = (const unsigned char **)kmalloc(SM_MAX_ENTRIES * sizeof(*sm_icons));
    if (!sm_all || !sm_icons) {
        if (sm_all) kfree(sm_all);
        if (sm_icons) kfree(sm_icons);
        sm_all = 0;
        sm_icons = 0;
        return;
    }
    f = kfopen(SM_CATALOGUE, "r");
    if (!f) return;
    while (sm_count < SM_MAX_ENTRIES && kfgets(line, sizeof(line), f)) {
        if (!sm_parse(line, &sm_all[sm_count])) continue;
        sm_icons[sm_count] = vga_fb_icon(sm_all[sm_count].icon);
        sm_count++;
    }
    kfclose(f);
}

const unsigned char *startmenu_icon(const char *name) {
    int i;
    for (i = 0; name && i < sm_count; i++)
        if (kstrcmp(sm_all[i].name, name) == 0) return sm_icons[i];
    return 0;
}

static void sm_refilter(void) {
    sm_nvis = sm_all ? sm_filter(sm_all, sm_count, sm_query, sm_vis) : 0;
    sm_sel = 0;
    sm_top = 0;
}

static int sm_place(sm_layout_t *l) {
    return sm_layout(fb_width, fb_height, TASKBAR_H, l);
}

/** Docstring: Fill a rect with one 0xRRGGBB colour. */
static void sm_fill(int x, int y, int w, int h, unsigned long rgb) {
    vga_fb_rect_rgb(x, y, w, h, (uint8_t)(rgb >> 16), (uint8_t)(rgb >> 8), (uint8_t)rgb);
}

/** Docstring: Draw a 32x32 RGBA icon at SM_ICON_PX, nearest neighbour, cut
 * at half alpha. */
static void sm_icon(int x, int y, const unsigned char *px) {
    int i, j;
    if (!px) return;
    for (j = 0; j < SM_ICON_PX; j++)
        for (i = 0; i < SM_ICON_PX; i++) {
            const unsigned char *s = px +
                (unsigned long)((j * SM_ICON_SRC / SM_ICON_PX) * SM_ICON_SRC +
                                i * SM_ICON_SRC / SM_ICON_PX) * 4UL;
            if (s[3] >= 128)
                fb_write_packed(x + i, y + j, ((unsigned long)s[0] << 16) |
                                ((unsigned long)s[1] << 8) | (unsigned long)s[2]);
        }
}

static void sm_draw_search(const sm_layout_t *l, int th) {
    int x = l->x + SM_PAD, y = l->y + SM_PAD, h = SM_SEARCH_H - 6;
    int tx = x + 8, ty = y + (h - th) / 2, w;
    sm_fill(x, y, l->w - 2 * SM_PAD, h, SM_RGB_FIELD);
    if (sm_qlen == 0) {
        ui_text(tx + 4, ty, 0, "Type to search programs", SM_RGB_DIM);
        w = 0;
    } else {
        w = ui_text(tx, ty, l->w - 2 * SM_PAD - 20, sm_query, SM_RGB_TEXT);
    }
    sm_fill(tx + w + 1, ty, 1, th, SM_RGB_TEXT);
}

static void sm_draw_rows(const sm_layout_t *l, int th) {
    int r;
    int right = l->x + l->w - SM_PAD;
    for (r = 0; r < l->rows && sm_top + r < sm_nvis; r++) {
        const sm_entry_t *e = &sm_all[sm_vis[sm_top + r]];
        int y = sm_rows_y(l) + r * SM_ROW_H;
        int ty = y + (SM_ROW_H - th) / 2;
        int gw = ui_text_width(e->group);
        if (sm_top + r == sm_sel)
            sm_fill(l->x + SM_PAD / 2, y, l->w - SM_PAD, SM_ROW_H, SM_RGB_SELECT);
        sm_icon(l->x + SM_PAD, y + (SM_ROW_H - SM_ICON_PX) / 2, sm_icons[sm_vis[sm_top + r]]);
        ui_text(l->x + SM_PAD + SM_ICON_PX + 10, ty,
                l->w - 2 * SM_PAD - SM_ICON_PX - 26 - gw, e->name, SM_RGB_TEXT);
        ui_text(right - gw - 4, ty, 0, e->group, SM_RGB_DIM);
    }
    if (sm_nvis == 0)
        ui_text(l->x + SM_PAD + 8, sm_rows_y(l) + 8, 0, "No program matches", SM_RGB_DIM);
    if (sm_nvis > l->rows) {
        int track = l->rows * SM_ROW_H;
        int len = track * l->rows / sm_nvis;
        sm_fill(l->x + l->w - 4, sm_rows_y(l) + track * sm_top / sm_nvis, 2, len, SM_RGB_DIM);
    }
}

static void sm_draw_footer(const sm_layout_t *l, int th) {
    int y = sm_rows_y(l) + l->rows * SM_ROW_H + 6;
    int cell = (l->w - 2 * SM_PAD) / SM_FOOTER_BTNS;
    int i;
    sm_fill(l->x + SM_PAD, y, l->w - 2 * SM_PAD, 1, SM_RGB_EDGE);
    for (i = 0; i < SM_FOOTER_BTNS; i++) {
        int x = l->x + SM_PAD + i * cell;
        int w = ui_text_width(sm_foot_label[i]);
        if (i == sm_foot) sm_fill(x + 1, y + 5, cell - 2, th + 8, SM_RGB_SELECT);
        ui_text(x + (cell - w) / 2, y + 9, 0, sm_foot_label[i], SM_RGB_TEXT);
    }
}

void startmenu_draw(void) {
    sm_layout_t l;
    int th = ui_text_height();
    if (!sm_open || !sm_place(&l)) return;
    sm_fill(l.x, l.y, l.w, l.h, SM_RGB_EDGE);
    sm_fill(l.x + 1, l.y + 1, l.w - 2, l.h - 2, SM_RGB_PANEL);
    sm_draw_search(&l, th);
    sm_draw_rows(&l, th);
    sm_draw_footer(&l, th);
}

/** Docstring: Repaint only the menu's own rect, composed off screen. */
static void sm_repaint(void) {
    sm_layout_t l;
    if (!sm_open || !sm_place(&l)) return;
    vga_fb_overlay_paint(l.x, l.y, l.w, l.h, startmenu_draw);
}

void startmenu_close(void) {
    if (!sm_open) return;
    sm_open = 0;
    vga_fb_draw_desktop();
}

void startmenu_toggle(void) {
    sm_layout_t l;
    if (!vga_fb_active) return;
    if (sm_open) {
        startmenu_close();
        return;
    }
    if (!sm_place(&l)) return;
    sm_query[0] = '\0';
    sm_qlen = 0;
    sm_foot = -1;
    sm_px = -1;
    sm_refilter();
    sm_open = 1;
    vga_fb_draw_desktop();
}

/** Docstring: Record a command for the tick and leave the screen. */
static void sm_choose(const char *cmd) {
    int i = 0;
    while (cmd[i] && i < SM_CMD_LEN - 1) {
        sm_launch[i] = cmd[i];
        i++;
    }
    sm_launch[i] = '\0';
    startmenu_close();
    sm_launch_ready = 1;
}

int startmenu_take(char *out, int cap) {
    int i;
    if (!sm_launch_ready || cap < SM_CMD_LEN) return 0;
    for (i = 0; i < SM_CMD_LEN; i++) out[i] = sm_launch[i];
    sm_launch_ready = 0;
    return 1;
}

static void sm_move(int delta, int rows) {
    sm_sel += delta;
    sm_clamp(sm_nvis, rows, &sm_sel, &sm_top);
}

void startmenu_key(int key) {
    sm_layout_t l;
    if (!sm_open || !sm_place(&l)) return;
    sm_foot = -1;
    switch (key) {
    case SM_KEY_ESC: startmenu_close(); return;
    case SM_KEY_ENTER:
        if (sm_nvis > 0) sm_choose(sm_all[sm_vis[sm_sel]].cmd);
        return;
    case SM_KEY_UP: sm_move(-1, l.rows); break;
    case SM_KEY_DOWN: sm_move(1, l.rows); break;
    case SM_KEY_PGUP: sm_move(-l.rows, l.rows); break;
    case SM_KEY_PGDN: sm_move(l.rows, l.rows); break;
    case SM_KEY_BACKSPACE:
        if (sm_qlen == 0) return;
        sm_query[--sm_qlen] = '\0';
        sm_refilter();
        break;
    default:
        if (key < 0x20 || key > 0x7E || sm_qlen >= SM_QUERY_LEN - 1) return;
        sm_query[sm_qlen++] = (char)key;
        sm_query[sm_qlen] = '\0';
        sm_refilter();
        break;
    }
    sm_repaint();
}

void startmenu_pointer(int x, int y, int wheel, int click) {
    sm_layout_t l;
    int idx = 0, hit, sel = sm_sel, foot = sm_foot, top = sm_top;
    int moved = x != sm_px || y != sm_py;
    if (!sm_open || !sm_place(&l)) return;
    sm_px = x;
    sm_py = y;
    if (wheel) {
        sm_top += wheel > 0 ? SM_WHEEL_ROWS : -SM_WHEEL_ROWS;
        if (sm_top > sm_nvis - l.rows) sm_top = sm_nvis - l.rows;
        if (sm_top < 0) sm_top = 0;
        moved = 1;
    }
    hit = sm_hit(&l, x, y, &idx);
    if (hit == SM_HIT_OUTSIDE && click) {
        startmenu_close();
        return;
    }
    if (moved || click) {
        sm_foot = hit == SM_HIT_FOOTER ? idx : -1;
        if (hit == SM_HIT_ROW && sm_top + idx < sm_nvis) sm_sel = sm_top + idx;
        else if (wheel) sm_sel = sm_top;
    }
    if (click && hit == SM_HIT_ROW && sm_top + idx < sm_nvis) {
        sm_choose(sm_all[sm_vis[sm_sel]].cmd);
        return;
    }
    if (click && hit == SM_HIT_FOOTER) {
        sm_choose(sm_foot_cmd[idx]);
        return;
    }
    if (sel != sm_sel || foot != sm_foot || top != sm_top) sm_repaint();
}

void startmenu_report(void) {
    char b[SM_LINE_LEN];
    ksprintf(b, "menu %s entries=%d shown=%d query='%s' sel=%s\n", sm_open ? "open" : "closed",
             sm_count, sm_nvis, sm_query, sm_nvis > 0 ? sm_all[sm_vis[sm_sel]].name : "-");
    serial_puts(b);
}

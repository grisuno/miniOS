/** Docstring: MiniOS Settings (Nuklear ring-3 app, MiniFS: bin/settings).
 *
 * The window holds no list of settings of its own: every row, its limits
 * and its label come from the kernel's table through MINIOS_SYS_SETTING,
 * and a change is validated, applied and saved by the kernel at once. A new
 * setting therefore shows up here without touching this file.
 *
 * Usage: settings             window
 *        settings --selftest  read every row and write it back unchanged
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/utsname.h>
#include "minios_abi.h"
#include "minios_call.h"
#include "nuklear.h"
#include "nuklear_minios.h"
#include "nuklear_theme.h"

/** Central configuration. */
#define APP_TITLE       "Settings"
#define APP_UI_MEMORY   (4 * 1024 * 1024)
#define APP_FRAME_US    16000
#define ROWS_MAX        32
#define ROW_TEXT_MAX    192
#define FIELDS          9
#define SECTIONS_MAX    12
#define CHOICES_MAX     32
#define CHOICE_LEN      32
#define DIR_LIST_CAP    8192
#define SIDEBAR_RATIO   0.24f
#define LINE_H          26
#define COMBO_H         220
#define STATUS_MAX      96
#define ABOUT_NAME      "About"
#define THEME_KEY       "theme"
#define THEME_ACTIVE    "current"
#define KIND_BOOL       0
#define KIND_ENUM       1
#define KIND_INT        2
#define KIND_NAME       3
#define KIB             1024UL
#define BLOCKS_PER_MIB  256UL

typedef struct {
    char text[ROW_TEXT_MAX];
    char *field[FIELDS];
    int kind, min, max, step, value;
    char choice[CHOICES_MAX][CHOICE_LEN];
    int choices;
} row_t;

enum { F_SECTION, F_KEY, F_LABEL, F_KIND, F_SPEC, F_MIN, F_MAX, F_STEP, F_VALUE };

static row_t rows[ROWS_MAX];
static int row_count;
static const char *sections[SECTIONS_MAX];
static int section_count, section_now;
static char status[STATUS_MAX];
static char ui_memory[APP_UI_MEMORY] NK_MINIOS_MEMORY;

/** Docstring: Add one choice to a row, dropped when full or too long. */
static void add_choice(row_t *r, const char *s, size_t n) {
    if (r->choices >= CHOICES_MAX || n == 0 || n >= CHOICE_LEN) return;
    memcpy(r->choice[r->choices], s, n);
    r->choice[r->choices++][n] = '\0';
}

/** Docstring: Files of a name row's directory, without the marker that
 * holds the active theme. */
static void load_names(row_t *r) {
    static char names[DIR_LIST_CAP];
    char path[ROW_TEXT_MAX + 1];
    long n, i;
    const char *p = names;
    snprintf(path, sizeof(path), "/%s", r->field[F_SPEC]);
    n = minios_call3(MINIOS_SYS_DIR_LIST, path, names, (long)sizeof(names));
    for (i = 0; i < n; i++) {
        size_t len = strlen(p);
        if (len && p[len - 1] != '/' && strcmp(p, THEME_ACTIVE) != 0) add_choice(r, p, len);
        p += len + 1;
    }
}

/** Docstring: Read row id from the kernel. Returns 0 past the last one. */
static int load_row(int id, row_t *r) {
    char *p;
    int i;
    memset(r, 0, sizeof(*r));
    if (minios_call4(MINIOS_SYS_SETTING, (long)MINIOS_SETTING_ROW, (long)id, r->text,
                (long)sizeof(r->text)) <= 0) return 0;
    for (p = r->text, i = 0; i < FIELDS; i++) {
        if (!p) return 0;
        r->field[i] = p;
        p = strchr(p, '\t');
        if (p) *p++ = '\0';
    }
    r->kind = atoi(r->field[F_KIND]);
    r->min = atoi(r->field[F_MIN]);
    r->max = atoi(r->field[F_MAX]);
    r->step = atoi(r->field[F_STEP]);
    if (r->kind == KIND_BOOL) r->value = strcmp(r->field[F_VALUE], "on") == 0;
    if (r->kind == KIND_INT) r->value = atoi(r->field[F_VALUE]);
    if (r->kind == KIND_NAME) load_names(r);
    if (r->kind == KIND_ENUM) {
        const char *s = r->field[F_SPEC];
        while (*s) {
            size_t n = strcspn(s, "|");
            add_choice(r, s, n);
            s += n;
            if (*s) s++;
        }
    }
    if (r->kind == KIND_ENUM || r->kind == KIND_NAME) {
        r->value = -1;
        for (i = 0; i < r->choices; i++)
            if (strcmp(r->choice[i], r->field[F_VALUE]) == 0) r->value = i;
    }
    return 1;
}

static void load_all(void) {
    int i, k;
    section_count = 0;
    for (row_count = 0; row_count < ROWS_MAX && load_row(row_count, &rows[row_count]); row_count++) { }
    for (i = 0; i < row_count; i++) {
        for (k = 0; k < section_count; k++)
            if (strcmp(sections[k], rows[i].field[F_SECTION]) == 0) break;
        if (k == section_count && section_count < SECTIONS_MAX - 1)
            sections[section_count++] = rows[i].field[F_SECTION];
    }
    sections[section_count++] = ABOUT_NAME;
}

/** Docstring: Apply a value and re-read the row, so the window always shows
 * what the system really has. */
static long apply(int id, const char *value) {
    char key[CHOICE_LEN], asked[CHOICE_LEN];
    long rc;
    snprintf(key, sizeof(key), "%s", rows[id].field[F_KEY]);
    snprintf(asked, sizeof(asked), "%s", value);
    rc = minios_call3(MINIOS_SYS_SETTING, (long)MINIOS_SETTING_SET, key, asked);
    if (rc < 0) snprintf(status, sizeof(status), "%s: cannot use %s", key, asked);
    else snprintf(status, sizeof(status), "%s set to %s", key, asked);
    load_all();
    return rc;
}

/** Docstring: Load the active theme. The section list keeps the window's
 * own background except for the chosen one, which themes alone would paint
 * all alike. */
static void use_theme(struct nk_context *ctx) {
    nk_theme_apply(ctx, 0);
    ctx->style.selectable.normal = ctx->style.window.fixed_background;
}

/** Docstring: One setting: its label and the control its kind asks for. */
static void draw_row(struct nk_context *ctx, int id) {
    row_t *r = &rows[id];
    char text[CHOICE_LEN];
    nk_layout_row_dynamic(ctx, LINE_H, 2);
    nk_label(ctx, r->field[F_LABEL], NK_TEXT_LEFT);
    if (r->kind == KIND_BOOL) {
        nk_bool on = r->value;
        if (nk_checkbox_label(ctx, on ? "On" : "Off", &on)) apply(id, on ? "on" : "off");
    } else if (r->kind == KIND_INT) {
        int v = r->value;
        nk_property_int(ctx, "#", r->min, &v, r->max, r->step, (float)r->step);
        if (v != r->value) {
            snprintf(text, sizeof(text), "%d", v);
            apply(id, text);
        }
    } else if (nk_combo_begin_label(ctx, r->field[F_VALUE], nk_vec2(nk_widget_width(ctx), COMBO_H))) {
        int i, pick = -1;
        nk_layout_row_dynamic(ctx, LINE_H, 1);
        for (i = 0; i < r->choices; i++)
            if (nk_combo_item_label(ctx, r->choice[i], NK_TEXT_LEFT)) pick = i;
        nk_combo_end(ctx);
        if (pick >= 0 && pick != r->value) {
            int theme = strcmp(r->field[F_KEY], THEME_KEY) == 0;
            if (apply(id, r->choice[pick]) == 0 && theme) use_theme(ctx);
        }
    }
}

static void about_line(struct nk_context *ctx, const char *name, const char *value) {
    nk_layout_row_dynamic(ctx, LINE_H, 2);
    nk_label(ctx, name, NK_TEXT_LEFT);
    nk_label(ctx, value, NK_TEXT_LEFT);
}

/** Docstring: Machine summary, read live. */
static void draw_about(struct nk_context *ctx) {
    struct utsname u;
    char text[STATUS_MAX];
    unsigned long a = 0, b = 0;
    int w = 0, h = 0, pitch = 0;
    if (uname(&u) == 0) {
        snprintf(text, sizeof(text), "%.30s %.40s", u.sysname, u.release);
        about_line(ctx, "System", text);
        about_line(ctx, "Architecture", u.machine);
    }
    if (minios_call3(MINIOS_SYS_MINFO, 4L, &a, &b) == 0) {
        snprintf(text, sizeof(text), "%lu", a);
        about_line(ctx, "Processors", text);
        snprintf(text, sizeof(text), "%lu h %lu min", b / 3600, b / 60 % 60);
        about_line(ctx, "Running for", text);
    }
    if (minios_call3(MINIOS_SYS_MINFO, 0L, &a, &b) == 0) {
        snprintf(text, sizeof(text), "%lu of %lu MiB in use", a / KIB, (a + b) / KIB);
        about_line(ctx, "Kernel memory", text);
    }
    if (minios_call3(MINIOS_SYS_MINFO, 2L, &a, &b) == 0 && b) {
        snprintf(text, sizeof(text), "%lu of %lu MiB free", a / BLOCKS_PER_MIB, b / BLOCKS_PER_MIB);
        about_line(ctx, "Disk", text);
    }
    if (nk_sys_fb_info(&w, &h, &pitch) == 0) {
        snprintf(text, sizeof(text), "%d x %d", w, h);
        about_line(ctx, "Display", text);
    }
}

static void draw_window(struct nk_context *ctx) {
    float body;
    int i;
    if (nk_begin(ctx, APP_TITLE, nk_rect(0, 0, NK_W, NK_H), NK_WINDOW_NO_SCROLLBAR)) {
        body = nk_window_get_content_region(ctx).h - LINE_H - 3 * ctx->style.window.spacing.y;
        nk_layout_row_begin(ctx, NK_DYNAMIC, body, 2);
        nk_layout_row_push(ctx, SIDEBAR_RATIO);
        if (nk_group_begin(ctx, "sections", NK_WINDOW_BORDER)) {
            nk_layout_row_dynamic(ctx, LINE_H, 1);
            for (i = 0; i < section_count; i++)
                if (nk_select_label(ctx, sections[i], NK_TEXT_LEFT, section_now == i)) section_now = i;
            nk_group_end(ctx);
        }
        nk_layout_row_push(ctx, 1.0f - SIDEBAR_RATIO);
        if (nk_group_begin(ctx, "rows", NK_WINDOW_BORDER)) {
            const char *now = sections[section_now];
            if (section_now == section_count - 1) draw_about(ctx);
            else
                for (i = 0; i < row_count; i++)
                    if (strcmp(rows[i].field[F_SECTION], now) == 0) draw_row(ctx, i);
            nk_group_end(ctx);
        }
        nk_layout_row_end(ctx);
        nk_layout_row_dynamic(ctx, LINE_H, 1);
        nk_label(ctx, status, NK_TEXT_LEFT);
    }
    nk_end(ctx);
}

/** Docstring: Every row writes back its own value, a bad key, a bad value
 * and a bad pointer are refused. */
static int selftest(void) {
    int i, bad = 0;
    load_all();
    if (row_count == 0) bad++;
    for (i = 0; i < row_count; i++) {
        char value[CHOICE_LEN];
        snprintf(value, sizeof(value), "%s", rows[i].field[F_VALUE]);
        printf("settings: %s=%s\n", rows[i].field[F_KEY], value);
        if (apply(i, value) != 0) { printf("settings: write back failed\n"); bad++; }
    }
    if (minios_call3(MINIOS_SYS_SETTING, (long)MINIOS_SETTING_SET, "nosuchkey", "1") >= 0) bad++;
    if (minios_call3(MINIOS_SYS_SETTING, (long)MINIOS_SETTING_SET, "volume", "101") >= 0) bad++;
    if (minios_call3(MINIOS_SYS_SETTING, (long)MINIOS_SETTING_SET, "wallpaper", "../etc/shadow") >= 0) bad++;
    if (minios_call4(MINIOS_SYS_SETTING, (long)MINIOS_SETTING_ROW, 0L, 0x100000L, 64L) >= 0) bad++;
    printf(bad ? "SETTINGS FAIL %d\n" : "SETTINGS PASS\n", bad);
    return bad != 0;
}

int main(int argc, char **argv) {
    struct nk_user_font font;
    struct nk_context ctx;
    unsigned char pal[768];
    int origin[2] = { 0, 0 };
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0) return selftest();
    font = nk_ui_font();
    nk_sys_vga_mode(1);
    nk_sys_kbd_raw(1);
    nk_build_palette(pal);
    nk_sys_palette(pal);
    nk_sys_gfx_set_title(APP_TITLE);
    if (nk_init_fixed(&ctx, ui_memory, sizeof(ui_memory), &font)) {
        use_theme(&ctx);
        load_all();
        snprintf(status, sizeof(status), "Changes apply and are saved at once");
        while (!nk_quit_requested()) {
            nk_input_begin(&ctx);
            nk_poll_input(&ctx);
            nk_input_end(&ctx);
            draw_window(&ctx);
            nk_rasterize(&ctx);
            if (nk_sys_nk_frame(origin) == 0) nk_set_window_origin(origin[0], origin[1]);
            nk_clear(&ctx);
            usleep(APP_FRAME_US);
        }
        nk_free(&ctx);
    }
    nk_sys_kbd_raw(0);
    nk_sys_vga_mode(0);
    return 0;
}

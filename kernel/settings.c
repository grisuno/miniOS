/** Docstring: settings.c - live system settings (docs/spec/desktop.md). */
#include "kernel.h"
#include "sched.h"
#include "vga_fb.h"
#include "minifs.h"
#include "wm_layout.h"
#include "drivers/kbd.h"
#include "pcspk.h"
#include "rtc.h"
#include "settings_model.h"
#include "settings.h"
#include "net/net_config.h"

/** Docstring: Configuration: file bound, save cadence and pointer base. */
#define SETTINGS_FILE_MAX   (SET_COUNT * SET_LINE_MAX + 1)
#define SETTINGS_POLL_TICKS 100
#define POINTER_BASE        2
#define PERCENT             100
#define BUTTON_LEFT         1
#define BUTTON_RIGHT        2
#define CLOCK_TIME_CHARS    5
#define CLOCK_SECONDS_CHARS 3
#define CLOCK_HALF_CHARS    3
#define CLOCK_DATE_CHARS    11

static int clock_24h = 1;
static int utc_offset;
static int mouse_speed = PERCENT;
static char *saved_text;
static int settings_ready;
static int resolution;
static int clock_seconds = 1;
static int clock_date;
static int left_handed;
static int natural_scroll;
static int terminal_size;
static int name_server;

static int get_resolution(void) { return resolution; }
static void set_resolution(int v) { resolution = v; }

static int get_effects(void) { return vga_fx_enabled(); }
static int get_volume(void) { return (int)pcspk_get_volume(); }
static void set_volume(int v) { pcspk_set_volume((unsigned)v); }
static int get_clock(void) { return clock_24h; }
static void set_clock(int v) { clock_24h = v; }
static int get_offset(void) { return utc_offset; }
static void set_offset(int v) { utc_offset = v; }
static int get_speed(void) { return mouse_speed; }
static void set_speed(int v) { mouse_speed = v; }
static int get_keyboard(void) { return kbd_get_layout() == KBD_LAYOUT_ES; }
static void set_keyboard(int v) { kbd_set_layout(v ? KBD_LAYOUT_ES : KBD_LAYOUT_EN); }
static void set_layout(int v) { vga_fb_layout_set(v); }
/** Docstring: The fullscreen mode is a temporary state, not a preference. */
static int get_layout(void) {
    int v = vga_fb_layout_get();
    return v > set_defs[SET_LAYOUT].max ? WM_LAYOUT_TILE : v;
}

static int get_seconds(void) { return clock_seconds; }
static void set_seconds(int v) { clock_seconds = v; }
static int get_date(void) { return clock_date; }
static void set_date(int v) { clock_date = v; }
static int get_left(void) { return left_handed; }
static void set_left(int v) { left_handed = v; }
static int get_natural(void) { return natural_scroll; }
static void set_natural(int v) { natural_scroll = v; }
static int get_terminal_size(void) { return terminal_size; }
static void set_terminal_size(int v) {
    char word[SET_VALUE_MAX];
    int cols, rows;
    set_format_value(SET_TERMINAL_SIZE, v, word);
    if (!set_parse_size(word, &cols, &rows)) return;
    terminal_size = v;
    vga_fb_term_default(cols, rows);
}
static int get_name_server(void) { return name_server; }
/** Docstring: "auto" is not an address: it prefers none. */
static void set_name_server(int v) {
    char word[SET_VALUE_MAX];
    unsigned char ip[4];
    set_format_value(SET_NAME_SERVER, v, word);
    if (!set_parse_address(word, ip)) kmemset(ip, 0, sizeof(ip));
    name_server = v;
    net_config_prefer_dns(ip);
}

/** Docstring: Owner of every numeric row; name rows stay null here. */
static const struct {
    int (*get)(void);
    void (*set)(int v);
} set_ops[SET_COUNT] = {
    [SET_RESOLUTION] = { get_resolution, set_resolution },
    [SET_EFFECTS] = { get_effects, vga_fx_set_enabled },
    [SET_DOCK] = { vga_fb_dock_shown, vga_fb_dock_show },
    [SET_PROFILE_CARD] = { vga_fb_card_shown, vga_fb_card_show },
    [SET_TERMINAL_FONT] = { vga_fb_term_font_get, vga_fb_term_font },
    [SET_TERMINAL_COLOR] = { vga_fb_term_color_get, vga_fb_term_color },
    [SET_TERMINAL_SIZE] = { get_terminal_size, set_terminal_size },
    [SET_LEFT_HANDED] = { get_left, set_left },
    [SET_NATURAL_SCROLL] = { get_natural, set_natural },
    [SET_NAME_SERVER] = { get_name_server, set_name_server },
    [SET_CLOCK_SECONDS] = { get_seconds, set_seconds },
    [SET_CLOCK_DATE] = { get_date, set_date },
    [SET_LAYOUT] = { get_layout, set_layout },
    [SET_KEYBOARD] = { get_keyboard, set_keyboard },
    [SET_MOUSE_SPEED] = { get_speed, set_speed },
    [SET_VOLUME] = { get_volume, set_volume },
    [SET_CLOCK_24H] = { get_clock, set_clock },
    [SET_UTC_OFFSET] = { get_offset, set_offset }
};

int settings_clock_chars(void) {
    return CLOCK_TIME_CHARS + (clock_seconds ? CLOCK_SECONDS_CHARS : 0) + (clock_24h ? 0 : CLOCK_HALF_CHARS) +
           (clock_date ? CLOCK_DATE_CHARS : 0);
}

int settings_clock_text(char *out) {
    int h, m, s, days, pm, year, month, day;
    if (!rtc_read_tod(&h, &m, &s)) return 0;
    days = set_shift_clock(&h, &m, utc_offset);
    if (clock_date && rtc_read_date(&year, &month, &day)) {
        set_shift_date(&year, &month, &day, days);
        ksprintf(out, "%d-%02d-%02d ", year, month, day);
        out += kstrlen(out);
    }
    pm = h >= 12;
    if (clock_24h) ksprintf(out, "%02d:%02d", h, m);
    else ksprintf(out, "%d:%02d", h % 12 ? h % 12 : 12, m);
    out += kstrlen(out);
    if (clock_seconds) ksprintf(out, ":%02d", s);
    out += kstrlen(out);
    if (!clock_24h) ksprintf(out, " %s", pm ? "PM" : "AM");
    return 1;
}

int settings_pointer_buttons(int buttons) {
    if (!left_handed) return buttons;
    return (buttons & ~(BUTTON_LEFT | BUTTON_RIGHT)) | (buttons & BUTTON_LEFT ? BUTTON_RIGHT : 0) |
           (buttons & BUTTON_RIGHT ? BUTTON_LEFT : 0);
}

int settings_pointer_wheel(int ticks) {
    return natural_scroll ? -ticks : ticks;
}

int settings_pointer_scale(int axis, int delta) {
    static int carry[2];
    int sum = delta * POINTER_BASE * mouse_speed + carry[axis & 1];
    carry[axis & 1] = sum % PERCENT;
    return sum / PERCENT;
}

int settings_describe(int id, char *out) {
    char value[SET_VALUE_MAX];
    const set_def_t *d;
    if (settings_get(id, value) != 0) return -2;
    d = &set_defs[id];
    ksprintf(out, "%s\t%s\t%s\t%d\t%s\t%d\t%d\t%d\t%s", d->section, d->key, d->label, d->kind,
             d->spec[0] ? d->spec : "-", d->min, d->max, d->step, value);
    return (int)kstrlen(out);
}

int settings_get(int id, char *value) {
    if (id < 0 || id >= SET_COUNT) return -2;
    if (id == SET_THEME) vga_fb_theme_name(value, SET_VALUE_MAX);
    else if (id == SET_WALLPAPER) kmemcpy(value, vga_fb_wallpaper_name(), SET_VALUE_MAX);
    else set_format_value(id, set_ops[id].get(), value);
    return 0;
}

int settings_set(const char *key, const char *value) {
    int id = set_find(key);
    int v = 0;
    if (id < 0) return -2;
    if (set_defs[id].kind == SET_NAME) {
        if (!set_name_ok(value)) return -22;
        return (id == SET_THEME ? vga_fb_theme_set(value) : vga_fb_wallpaper_set(value)) ? -22 : 0;
    }
    if (!set_parse_value(id, value, &v)) return -22;
    if (set_ops[id].get() != v) set_ops[id].set(v);
    return 0;
}

/** Docstring: The whole configuration as text. Returns its length. */
static unsigned settings_render(char *out) {
    char value[SET_VALUE_MAX];
    unsigned n = 0;
    int i;
    for (i = 0; i < SET_COUNT; i++) {
        settings_get(i, value);
        ksprintf(out + n, "%s=%s\n", set_defs[i].key, value);
        n += kstrlen(out + n);
    }
    return n;
}

void settings_init(void) {
    char *text = kmalloc(SETTINGS_FILE_MAX);
    char mode[SET_VALUE_MAX];
    char *p, *key, *value;
    int n, w, h;
    saved_text = kmalloc(SETTINGS_FILE_MAX);
    if (!text || !saved_text) {
        if (text) kfree(text);
        if (saved_text) kfree(saved_text);
        saved_text = 0;
        return;
    }
    n = kfile_load_persistent(SETTINGS_PATH, text, SETTINGS_FILE_MAX - 1);
    if (n < 0) n = kfile_load_persistent(SETTINGS_PATH_TMP, text, SETTINGS_FILE_MAX - 1);
    text[n > 0 ? n : 0] = '\0';
    for (p = text; *p;) {
        char *line = p;
        while (*p && *p != '\n') p++;
        if (*p) *p++ = '\0';
        if (set_split_line(line, &key, &value) && settings_set(key, value) != 0)
            kprintf("settings: ignored %s=%s\n", key, value);
    }
    settings_render(saved_text);
    set_format_value(SET_RESOLUTION, resolution, mode);
    if (set_parse_size(mode, &w, &h) && vga_fb_set_resolution(w, h) != 0)
        kprintf("settings: display keeps %dx%d, %s refused\n", fb_width, fb_height, mode);
    settings_ready = 1;
    kfree(text);
}

void settings_poll(int now) {
    static unsigned long last;
    char *text;
    unsigned n;
    if (!settings_ready || !minifs_is_mounted()) return;
    if (!now && (unsigned long)sys_ticks - last < SETTINGS_POLL_TICKS) return;
    last = (unsigned long)sys_ticks;
    text = kmalloc(SETTINGS_FILE_MAX);
    if (!text) return;
    n = settings_render(text);
    if (kstrcmp(text, saved_text) != 0) {
        if (kfile_save_persistent(SETTINGS_PATH, SETTINGS_PATH_TMP, text, n) == 0)
            kmemcpy(saved_text, text, n + 1);
        else
            kprintf("settings: cannot write %s\n", SETTINGS_PATH);
    }
    kfree(text);
}

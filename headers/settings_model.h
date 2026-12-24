/** Docstring: settings_model.h - pure rules of the system settings.
 *
 * One table describes every setting: its section, key, label, kind and
 * limits. The kernel validates against it, the Settings application draws
 * itself from it, and the host test includes it, so a new setting is one
 * row plus its getter and setter. Integers only, no kernel dependency.
 */
#ifndef SETTINGS_MODEL_H
#define SETTINGS_MODEL_H

#define SET_KEY_MAX    20
#define SET_VALUE_MAX  32
#define SET_LINE_MAX   (SET_KEY_MAX + SET_VALUE_MAX + 4)

/** Docstring: Kinds. BOOL is on/off; ENUM picks one word of spec
 * ("a|b|c"); INT is min..max in steps; NAME is the bare name of a file in
 * directory spec. */
#define SET_BOOL 0
#define SET_ENUM 1
#define SET_INT  2
#define SET_NAME 3

typedef struct {
    const char *section;
    const char *key;
    const char *label;
    int kind;
    const char *spec;
    int min;
    int max;
    int step;
} set_def_t;

/** Docstring: Identifiers, in table order. */
enum {
    SET_RESOLUTION, SET_THEME, SET_WALLPAPER, SET_EFFECTS, SET_DOCK, SET_PROFILE_CARD, SET_LAYOUT,
    SET_TERMINAL_FONT, SET_TERMINAL_COLOR, SET_TERMINAL_SIZE, SET_KEYBOARD, SET_MOUSE_SPEED, SET_LEFT_HANDED,
    SET_NATURAL_SCROLL, SET_VOLUME, SET_NAME_SERVER, SET_CLOCK_24H, SET_CLOCK_SECONDS, SET_CLOCK_DATE,
    SET_UTC_OFFSET, SET_COUNT
};

static const set_def_t set_defs[SET_COUNT] = {
    { "Display", "resolution", "Resolution (after a restart)", SET_ENUM,
      "auto|1024x768|1280x720|1280x800|1366x768|1440x900|1600x900|1920x1080|1920x1200", 0, 8, 1 },
    { "Appearance", "theme", "Application theme", SET_NAME, "etc/themes", 0, 0, 0 },
    { "Appearance", "wallpaper", "Wallpaper", SET_NAME, "wall", 0, 0, 0 },
    { "Appearance", "effects", "Window animations", SET_BOOL, "", 0, 1, 1 },
    { "Appearance", "dock", "Show the dock", SET_BOOL, "", 0, 1, 1 },
    { "Appearance", "profile_card", "Show the profile card", SET_BOOL, "", 0, 1, 1 },
    { "Windows", "layout", "Tiling layout", SET_ENUM, "tile|bsp|cascade|fibonacci", 0, 3, 1 },
    { "Terminal", "terminal_font", "Text size", SET_ENUM, "large|small", 0, 1, 1 },
    { "Terminal", "terminal_color", "Text color", SET_ENUM, "green|white|amber|blue", 0, 3, 1 },
    { "Terminal", "terminal_size", "Size (columns x rows)", SET_ENUM, "74x28|80x25|100x32|120x40", 0, 3, 1 },
    { "Input", "keyboard", "Keyboard layout", SET_ENUM, "en|es", 0, 1, 1 },
    { "Input", "mouse_speed", "Pointer speed (%)", SET_INT, "", 25, 400, 25 },
    { "Input", "left_handed", "Swap the mouse buttons", SET_BOOL, "", 0, 1, 1 },
    { "Input", "natural_scroll", "Reverse the wheel", SET_BOOL, "", 0, 1, 1 },
    { "Sound", "volume", "Volume (%)", SET_INT, "", 0, 100, 5 },
    { "Network", "name_server", "Name server (DNS)", SET_ENUM, "auto|1.1.1.1|8.8.8.8|9.9.9.9", 0, 3, 1 },
    { "Date and time", "clock_24h", "24-hour clock", SET_BOOL, "", 0, 1, 1 },
    { "Date and time", "clock_seconds", "Show the seconds", SET_BOOL, "", 0, 1, 1 },
    { "Date and time", "clock_date", "Show the date", SET_BOOL, "", 0, 1, 1 },
    { "Date and time", "utc_offset", "Offset from the hardware clock (min)", SET_INT, "", -720, 840, 15 }
};

static inline int set_streq(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

/** Docstring: Row of a key, -1 when unknown. */
static inline int set_find(const char *key) {
    int i;
    for (i = 0; i < SET_COUNT; i++)
        if (set_streq(set_defs[i].key, key)) return i;
    return -1;
}

/** Docstring: Decimal with an optional sign, whole string, bounded so it
 * cannot overflow. Returns 0 on anything else. */
static inline int set_parse_int(const char *s, int *out) {
    int neg = 0, v = 0, n = 0;
    if (*s == '-') { neg = 1; s++; }
    for (; *s >= '0' && *s <= '9'; s++) {
        if (++n > 6) return 0;
        v = v * 10 + (*s - '0');
    }
    if (*s || !n) return 0;
    *out = neg ? -v : v;
    return 1;
}

/** Docstring: Copy word idx of an "a|b|c" spec. Returns its length, 0 past
 * the last one or when it does not fit. */
static inline int set_enum_word(const char *spec, int idx, char *out, int cap) {
    int n = 0;
    while (idx > 0 && *spec) if (*spec++ == '|') idx--;
    if (idx > 0) return 0;
    while (*spec && *spec != '|') {
        if (n + 1 >= cap) return 0;
        out[n++] = *spec++;
    }
    out[n] = '\0';
    return n;
}

/** Docstring: Split a "WxH" word. Returns 0 for anything else ("auto"). */
static inline int set_parse_size(const char *s, int *w, int *h) {
    int *part[2];
    int i;
    part[0] = w;
    part[1] = h;
    for (i = 0; i < 2; i++) {
        int n = 0, v = 0;
        for (; *s >= '0' && *s <= '9' && n < 5; s++, n++) v = v * 10 + (*s - '0');
        if (!v || *s != (i ? '\0' : 'x')) return 0;
        *part[i] = v;
        if (!i) s++;
    }
    return 1;
}

/** Docstring: A name setting never carries a path: letters, digits, dot,
 * dash and underscore, not starting with a dot. */
static inline int set_name_ok(const char *s) {
    int n = 0;
    if (*s == '.') return 0;
    for (; s[n]; n++) {
        char c = s[n];
        if (n + 1 >= SET_VALUE_MAX) return 0;
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
              c == '.' || c == '-' || c == '_')) return 0;
    }
    return n > 0;
}

/** Docstring: Validate text for a numeric kind and produce its value.
 * Returns 0 when it is out of range, unknown or the setting is a name. */
static inline int set_parse_value(int id, const char *text, int *out) {
    const set_def_t *d;
    char word[SET_VALUE_MAX];
    int i;
    if (id < 0 || id >= SET_COUNT) return 0;
    d = &set_defs[id];
    if (d->kind == SET_BOOL) {
        if (set_streq(text, "on")) { *out = 1; return 1; }
        if (set_streq(text, "off")) { *out = 0; return 1; }
        return 0;
    }
    if (d->kind == SET_ENUM) {
        for (i = d->min; i <= d->max; i++)
            if (set_enum_word(d->spec, i, word, sizeof(word)) && set_streq(word, text)) {
                *out = i;
                return 1;
            }
        return 0;
    }
    if (d->kind == SET_INT)
        return set_parse_int(text, out) && *out >= d->min && *out <= d->max;
    return 0;
}

/** Docstring: Text of a numeric kind's value, the inverse of
 * set_parse_value. out holds SET_VALUE_MAX bytes. */
static inline void set_format_value(int id, int v, char *out) {
    const set_def_t *d = &set_defs[id];
    char tmp[12];
    int n = 0, k = 0;
    unsigned u = v < 0 ? 0u - (unsigned)v : (unsigned)v;
    if (d->kind == SET_BOOL) {
        out[k++] = 'o';
        if (v) out[k++] = 'n';
        else { out[k++] = 'f'; out[k++] = 'f'; }
        out[k] = '\0';
        return;
    }
    if (d->kind == SET_ENUM) {
        if (!set_enum_word(d->spec, v, out, SET_VALUE_MAX)) out[0] = '\0';
        return;
    }
    do { tmp[n++] = (char)('0' + u % 10); u /= 10; } while (u);
    if (v < 0) out[k++] = '-';
    while (n) out[k++] = tmp[--n];
    out[k] = '\0';
}

/** Docstring: Split a "key=value" configuration line in place. Blank lines,
 * comments and lines without a key or a value return 0. */
static inline int set_split_line(char *line, char **key, char **value) {
    char *p = line, *eq = 0, *end;
    while (*p == ' ' || *p == '\t') p++;
    if (!*p || *p == '#' || *p == '\n' || *p == '\r') return 0;
    *key = p;
    for (end = p; *end && *end != '\n' && *end != '\r'; end++)
        if (*end == '=' && !eq) eq = end;
    *end = '\0';
    if (!eq || eq == p || eq + 1 == end) return 0;
    *eq = '\0';
    *value = eq + 1;
    return 1;
}

/** Docstring: Move a wall-clock hour and minute by a signed number of
 * minutes, wrapping around midnight. Returns the days crossed: -1, 0 or 1 for
 * offsets of up to a day. */
static inline int set_shift_clock(int *h, int *m, int offset) {
    int t = *h * 60 + *m + offset, days = 0;
    while (t < 0) { t += 1440; days--; }
    while (t >= 1440) { t -= 1440; days++; }
    *h = t / 60;
    *m = t % 60;
    return days;
}

static inline int set_month_days(int year, int month) {
    int leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    if (month == 2) return 28 + leap;
    return month == 4 || month == 6 || month == 9 || month == 11 ? 30 : 31;
}

/** Docstring: Move a date to the day before, itself or the day after. */
static inline void set_shift_date(int *year, int *month, int *day, int days) {
    *day += days;
    if (*day < 1) {
        if (--*month < 1) { *month = 12; --*year; }
        *day = set_month_days(*year, *month);
    } else if (*day > set_month_days(*year, *month)) {
        *day = 1;
        if (++*month > 12) { *month = 1; ++*year; }
    }
}

/** Docstring: The four numbers of a dotted address. Returns 0 for other text. */
static inline int set_parse_address(const char *s, unsigned char out[4]) {
    int i;
    for (i = 0; i < 4; i++) {
        int n = 0, v = 0;
        for (; *s >= '0' && *s <= '9' && n < 3; s++, n++) v = v * 10 + (*s - '0');
        if (!n || v > 255 || *s != (i == 3 ? '\0' : '.')) return 0;
        out[i] = (unsigned char)v;
        if (i < 3) s++;
    }
    return 1;
}

#endif

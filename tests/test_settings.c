/** Docstring: test_settings.c -- host proof of the settings rules. */
#include <stdio.h>
#include <string.h>
#include "settings_model.h"

static int failures;
#define CHECK(c, m) do { if (!(c)) { printf("FAIL %s\n", m); failures++; } } while (0)

int main(void) {
    char out[SET_VALUE_MAX], line[64], *k, *val;
    int i, v = 0, h, m;
    for (i = 0; i < SET_COUNT; i++) {
        const set_def_t *d = &set_defs[i];
        CHECK(set_find(d->key) == i, "every key finds its own row");
        CHECK(strlen(d->key) < SET_KEY_MAX, "every key fits");
        if (d->kind == SET_NAME) continue;
        set_format_value(i, d->min, out);
        CHECK(set_parse_value(i, out, &v) && v == d->min, "the minimum survives a round trip");
        set_format_value(i, d->max, out);
        CHECK(set_parse_value(i, out, &v) && v == d->max, "the maximum survives a round trip");
    }
    CHECK(set_find("nope") == -1, "an unknown key");
    CHECK(!set_parse_value(SET_VOLUME, "101", &v) && !set_parse_value(SET_VOLUME, "-1", &v), "range enforced");
    CHECK(!set_parse_value(SET_VOLUME, "5x", &v) && !set_parse_value(SET_VOLUME, "", &v) &&
          !set_parse_value(SET_VOLUME, "-", &v) && !set_parse_value(SET_VOLUME, "99999999999", &v), "junk refused");
    CHECK(set_parse_value(SET_UTC_OFFSET, "-180", &v) && v == -180, "negative offset");
    CHECK(!set_parse_value(SET_LAYOUT, "tile|bsp", &v) && !set_parse_value(SET_LAYOUT, "til", &v), "whole words only");
    CHECK(!set_parse_value(SET_DOCK, "1", &v), "a switch is on or off");
    CHECK(!set_parse_value(SET_THEME, "dark", &v), "names are not numbers");
    CHECK(set_parse_size("1920x1080", &h, &m) && h == 1920 && m == 1080, "a size splits");
    CHECK(!set_parse_size("auto", &h, &m) && !set_parse_size("1920x", &h, &m) && !set_parse_size("x10", &h, &m) &&
          !set_parse_size("10x10x", &h, &m) && !set_parse_size("999999x1", &h, &m), "other words are not sizes");
    CHECK(set_name_ok("wallpaper.png") && !set_name_ok("../x") && !set_name_ok("a/b") && !set_name_ok("") &&
          !set_name_ok(".hidden"), "names carry no path");
    memset(line, 'a', SET_VALUE_MAX); line[SET_VALUE_MAX] = '\0';
    CHECK(!set_name_ok(line), "an overlong name refused");
    line[SET_VALUE_MAX - 1] = '\0';
    CHECK(set_name_ok(line), "the longest name fits");
    strcpy(line, "  volume=70\r\n");
    CHECK(set_split_line(line, &k, &val) && !strcmp(k, "volume") && !strcmp(val, "70"), "a line splits");
    strcpy(line, "# volume=70"); CHECK(!set_split_line(line, &k, &val), "comment");
    strcpy(line, "=70"); CHECK(!set_split_line(line, &k, &val), "no key");
    strcpy(line, "volume="); CHECK(!set_split_line(line, &k, &val), "no value");
    h = 1; m = 30; set_shift_clock(&h, &m, -180);
    CHECK(h == 22 && m == 30, "before midnight wraps back");
    h = 23; m = 50; set_shift_clock(&h, &m, 345);
    CHECK(h == 5 && m == 35, "past midnight wraps forward");
    h = 1; m = 0; CHECK(set_shift_clock(&h, &m, -90) == -1 && set_shift_clock(&h, &m, 90) == 1 &&
          set_shift_clock(&h, &m, 60) == 0, "the days crossed");
    {
        static const int days[][7] = { { 2027, 1, 1, -1, 2026, 12, 31 }, { 2026, 12, 31, 1, 2027, 1, 1 },
            { 2028, 2, 28, 1, 2028, 2, 29 }, { 2027, 2, 28, 1, 2027, 3, 1 }, { 2100, 3, 1, -1, 2100, 2, 28 },
            { 2000, 3, 1, -1, 2000, 2, 29 }, { 2026, 5, 1, -1, 2026, 4, 30 }, { 2026, 7, 9, 0, 2026, 7, 9 } };
        unsigned k2;
        for (k2 = 0; k2 < sizeof(days) / sizeof(days[0]); k2++) {
            int y = days[k2][0], mo = days[k2][1], d = days[k2][2];
            set_shift_date(&y, &mo, &d, days[k2][3]);
            CHECK(y == days[k2][4] && mo == days[k2][5] && d == days[k2][6], "a date moves by a day");
        }
    }
    {
        unsigned char ip[4];
        CHECK(set_parse_address("9.8.255.0", ip) && ip[0] == 9 && ip[1] == 8 && ip[2] == 255 && ip[3] == 0, "an address");
        CHECK(!set_parse_address("auto", ip) && !set_parse_address("1.2.3", ip) && !set_parse_address("1.2.3.256", ip) &&
              !set_parse_address("1.2.3.4.5", ip) && !set_parse_address("1..2.3", ip) && !set_parse_address("", ip),
              "other text is not an address");
    }
    for (i = 0; i < SET_COUNT; i++) {
        unsigned char ip[4];
        int w;
        if (set_defs[i].kind != SET_ENUM) continue;
        for (v = 0; v <= set_defs[i].max; v++) {
            CHECK(set_enum_word(set_defs[i].spec, v, out, sizeof(out)), "every choice has its word");
            if (i == SET_TERMINAL_SIZE) CHECK(set_parse_size(out, &w, &h), "every terminal size reads");
            if (i == SET_NAME_SERVER && v) CHECK(set_parse_address(out, ip), "every name server reads");
        }
        CHECK(!set_enum_word(set_defs[i].spec, v, out, sizeof(out)), "no choice is out of reach");
    }
    printf(failures ? "settings: %d failures\n" : "settings: ok\n", failures);
    return failures != 0;
}

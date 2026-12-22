/** Docstring: Host test for headers/utf8.h (make test-utf8).
 *
 * Covers the decoder contract: ASCII and Latin-1 fallbacks consume one
 * byte, valid two/three/four-byte sequences decode to their code point
 * and full length, overlong forms, surrogates, values past U+10FFFF,
 * bad continuation bytes and truncated tails all fall back to the first
 * byte as Latin-1, mixed Latin-1 and UTF-8 input never loses a glyph,
 * and degenerate input reports zero bytes.
 */

#include <stdio.h>

#include "progs/utf8.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        failures++; \
        fprintf(stderr, "FAIL: %s (line %d)\n", (msg), __LINE__); \
    } \
} while (0)

static int dec(const unsigned char *s, int len, unsigned long *cp)
{
    return utf8_next(s, len, cp);
}

int main(void)
{
    unsigned long cp = 0;
    int n;

    CHECK(dec(0, 4, &cp) == 0, "null input consumes nothing");
    CHECK(dec((const unsigned char *)"a", 0, &cp) == 0, "empty input consumes nothing");

    CHECK(dec((const unsigned char *)"A", 1, &cp) == 1 && cp == 'A', "ASCII one byte");
    CHECK(dec((const unsigned char *)"\x7F", 1, &cp) == 1 && cp == 0x7F, "DEL one byte");
    CHECK(dec((const unsigned char *)"\xA1", 1, &cp) == 1 && cp == 0xA1, "lone Latin-1 byte");
    CHECK(dec((const unsigned char *)"\xF1", 1, &cp) == 1 && cp == 0xF1, "Latin-1 n-tilde");

    CHECK(dec((const unsigned char *)"\xC3\xA1", 2, &cp) == 2 && cp == 0xE1,
          "two-byte a-acute");
    CHECK(dec((const unsigned char *)"\xC3\xA9", 2, &cp) == 2 && cp == 0xE9,
          "two-byte e-acute");
    CHECK(dec((const unsigned char *)"\xE2\x94\x80", 3, &cp) == 3 && cp == 0x2500,
          "three-byte box drawing");
    CHECK(dec((const unsigned char *)"\xE2\x9C\x93", 3, &cp) == 3 && cp == 0x2713,
          "three-byte check mark");
    CHECK(dec((const unsigned char *)"\xF0\x9F\x98\x80", 4, &cp) == 4 && cp == 0x1F600,
          "four-byte emoji");
    CHECK(dec((const unsigned char *)"\xF4\x8F\xBF\xBF", 4, &cp) == 4 && cp == UTF8_CP_MAX,
          "largest code point");

    CHECK(dec((const unsigned char *)"\xC0\xAF", 2, &cp) == 1 && cp == 0xC0,
          "overlong two-byte rejected");
    CHECK(dec((const unsigned char *)"\xE0\x80\x80", 3, &cp) == 1 && cp == 0xE0,
          "overlong three-byte rejected");
    CHECK(dec((const unsigned char *)"\xED\xA0\x80", 3, &cp) == 1 && cp == 0xED,
          "surrogate rejected");
    CHECK(dec((const unsigned char *)"\xF4\x90\x80\x80", 4, &cp) == 1 && cp == 0xF4,
          "beyond U+10FFFF rejected");
    CHECK(dec((const unsigned char *)"\xF5\x80\x80\x80", 4, &cp) == 1 && cp == 0xF5,
          "invalid lead byte");
    CHECK(dec((const unsigned char *)"\x80", 1, &cp) == 1 && cp == 0x80,
          "bare continuation byte");
    CHECK(dec((const unsigned char *)"\xC3" "A", 2, &cp) == 1 && cp == 0xC3,
          "bad continuation falls back");
    CHECK(dec((const unsigned char *)"\xE2\x94", 2, &cp) == 1 && cp == 0xE2,
          "truncated sequence falls back");
    CHECK(dec((const unsigned char *)"\xE2\x94\x80", 2, &cp) == 1 && cp == 0xE2,
          "truncated by length falls back");

    {
        const unsigned char mixed[] = { 0xF1, 0xC3, 0xA1, 'x', 0xE2, 0x94, 0x80 };
        const unsigned long want[] = { 0xF1, 0xE1, 'x', 0x2500 };
        int off = 0;
        int k = 0;
        while (off < (int)sizeof(mixed) && k < 4) {
            n = dec(mixed + off, (int)sizeof(mixed) - off, &cp);
            CHECK(n > 0 && cp == want[k], "mixed stream keeps every glyph");
            off += n;
            k++;
        }
        CHECK(off == (int)sizeof(mixed) && k == 4, "mixed stream consumed");
    }

    CHECK(utf8_len('A') == 1, "len ASCII");
    CHECK(utf8_len(0xF1) == 2, "len Latin-1 range is canonical two-byte");
    CHECK(utf8_len(0x2500) == 3, "len box drawing");
    CHECK(utf8_len(0x1F600) == 4, "len emoji");

    if (failures == 0)
        printf("utf8: ok\n");
    return failures != 0;
}

/** Docstring: UTF-8 decoding with a Latin-1 fallback, shared by the kernel
 * text renderer and the ring-3 graphics backends.
 *
 * One decoder for the whole system: a well-formed UTF-8 sequence yields its
 * code point, and any byte that cannot start one (a legacy Latin-1 byte from
 * the keyboard, a truncated sequence, an overlong form, a surrogate or a
 * value past U+10FFFF) yields itself as a Latin-1 code point consuming one
 * byte. Mixed input therefore never loses a glyph: the Spanish keyboard's
 * single-byte accents and a program's UTF-8 output both decode to the code
 * point a glyph table expects. Header-only, integer-only and host-testable;
 * every function fails closed on degenerate input.
 */
#ifndef UTF8_H
#define UTF8_H

/** Docstring: Largest code point Unicode defines. */
#define UTF8_CP_MAX 0x10FFFFUL

/** Docstring: First code point of the two-byte form (below is overlong). */
#define UTF8_2_MIN 0x80UL

/** Docstring: First code point of the three-byte form. */
#define UTF8_3_MIN 0x800UL

/** Docstring: First code point of the four-byte form. */
#define UTF8_4_MIN 0x10000UL

/** Docstring: Surrogate range, never a valid scalar value. */
#define UTF8_SURR_MIN 0xD800UL
#define UTF8_SURR_MAX 0xDFFFUL

/** Docstring: Continuation byte marker: 10xxxxxx. */
#define UTF8_CONT_MASK 0xC0
#define UTF8_CONT_BITS 0x80

/** Docstring: Decode the next code point of s (len bytes available).
 *
 * Returns the bytes consumed, always at least 1 for len at least 1 and 0
 * for an empty input, and stores the code point in *cp when cp is non-null.
 * A valid sequence consumes its full length; anything else consumes one
 * byte and reports it as a Latin-1 code point.
 */
static inline int utf8_next(const unsigned char *s, int len, unsigned long *cp)
{
    unsigned long v;
    int need;
    int i;
    if (s == 0 || len <= 0) {
        return 0;
    }
    if (s[0] < 0x80) {
        if (cp) {
            *cp = s[0];
        }
        return 1;
    }
    if (s[0] >= 0xC2 && s[0] <= 0xDF) {
        need = 1;
        v = (unsigned long)(s[0] & 0x1F);
    } else if (s[0] >= 0xE0 && s[0] <= 0xEF) {
        need = 2;
        v = (unsigned long)(s[0] & 0x0F);
    } else if (s[0] >= 0xF0 && s[0] <= 0xF4) {
        need = 3;
        v = (unsigned long)(s[0] & 0x07);
    } else {
        if (cp) {
            *cp = s[0];
        }
        return 1;
    }
    if (len < need + 1) {
        if (cp) {
            *cp = s[0];
        }
        return 1;
    }
    for (i = 1; i <= need; i++) {
        if ((s[i] & UTF8_CONT_MASK) != UTF8_CONT_BITS) {
            if (cp) {
                *cp = s[0];
            }
            return 1;
        }
        v = (v << 6) | (unsigned long)(s[i] & 0x3F);
    }
    if ((need == 1 && v < UTF8_2_MIN) || (need == 2 && v < UTF8_3_MIN) ||
        (need == 3 && v < UTF8_4_MIN) || v > UTF8_CP_MAX ||
        (v >= UTF8_SURR_MIN && v <= UTF8_SURR_MAX)) {
        if (cp) {
            *cp = s[0];
        }
        return 1;
    }
    if (cp) {
        *cp = v;
    }
    return need + 1;
}

/** Docstring: Bytes the code point occupies in canonical UTF-8: 1 for
 * ASCII and Latin-1 fallbacks that a decoder would re-read as one byte,
 * 2..4 for the larger values. Used to advance a cell grid.
 */
static inline int utf8_len(unsigned long cp)
{
    if (cp < UTF8_2_MIN) {
        return 1;
    }
    if (cp < UTF8_3_MIN) {
        return 2;
    }
    if (cp < UTF8_4_MIN) {
        return 3;
    }
    return 4;
}

#endif

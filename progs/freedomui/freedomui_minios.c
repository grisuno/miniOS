/** freedomui_minios - Real FreeDom browser on MiniOS, DOOM/Q2G pattern.
 *
 * A ring-3 static ELF that runs the real FreeDom engine core (url, link_nav,
 * html_parse over Lexbor, ui_layout) on MiniOS. It owns the same intermediate
 * role doomgeneric_minios and q2generic_minios own: every Wayland and Cairo
 * call the desktop engine would make is replaced by a MiniOS syscall through
 * this file. The NK back-buffer window (MINIOS_NK_W x MINIOS_NK_H) is the
 * surface, GFX_PRESENT with BUF_NK presents, GFX_SET_TITLE titles, SYS_MOUSE
 * and SYS_KBD feed input, SYS_PALETTE uploads the hybrid palette, SYS_TIME
 * paces the loop, VGA_MODE claims the display. Network runs over the socket
 * syscalls with DNS from syscall 200 and https through the shared ring-3 TLS
 * engine, so no key material crosses ring 0. Remote pages are hostile data:
 * every byte passes a gate before the back-buffer.
 *
 * Scope of this version: fetch plus parse plus text layout plus scroll. JS,
 * images, video, sandbox confinement and persistence stay out; each is a
 * follow-up file behind its own ADR. The parser still strips scripts and
 * event handlers exactly as on hosted builds.
 *
 * Build guest as static ELF on MiniFS with the FreeDom sources. Build host
 * test with FREEDOMUI_HOST_TEST for pure logic without syscalls.
 *
 * Usage guest: freedomui --selftest parses built-in HTML through the real
 * engine, presents one frame and verifies the composite origin, mirroring
 * the Nuklear selftest contract. Usage guest: freedomui [--once]
 * <url-or-query> fetches, renders and presents; without --once an input
 * loop drives scroll until q or ESC quits.
 */
#include "minios_abi.h"
#include "minios_call.h"
#include "bsdsec.h"
#include "nk_palette.h"
#include "ps2_keymap.h"

#include "url.h"
#include "link_nav.h"
#include "html_parse.h"
#include "ui.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <time.h>

int net_dns_resolve(const char *host);
int tls_handshake(int fd, char *host);
int tls_send(int fd, char *buf, int len);
int tls_recv(int fd, char *buf, int len);
void tls_close(int fd);

/** Named limits for the browser. */
#define FUI_COLS 100L
#define FUI_TEXT_ROWS 44L
#define FUI_BODY_CAP 262144L
#define FUI_HDR_MAX 16384L
#define FUI_NET_BUF 768L
#define FUI_REQ_MAX 768L
#define FUI_HOST_MAX 64L
#define FUI_PATH_MAX 128L
#define FUI_URL_MAX 512L
#define FUI_HOPS_MAX 3L
#define FUI_FONT_W 8L
#define FUI_FONT_H 8L
#define FUI_TITLE_MAX 31L
#define FUI_NOTE_MAX 100L
#define FUI_IDLE_NS 10000000L
#define FUI_SYM_BACKSPACE 0xff08u
#define FUI_SYM_ENTER 0xff0du
#define FUI_SYM_ESCAPE 0xff1bu
#define FUI_SYM_HOME 0xff50u
#define FUI_SYM_UP 0xff52u
#define FUI_SYM_DOWN 0xff54u
#define FUI_SYM_PAGE_UP 0xff55u
#define FUI_SYM_PAGE_DOWN 0xff56u
#define FUI_SYM_END 0xff57u
#define FUI_SYM_KP_ENTER 0xff8du

/** Page shown without an address. */
#define FUI_HOME_HTML \
    "<title>FreeDom Lite</title><p>FreeDom Lite: the FreeDom engine in a text window.</p>" \
    "<p>Press Enter and type an address, for example https://example.com</p>" \
    "<p>Arrows, Page Up, Page Down and the wheel scroll. Esc or Q closes.</p>"

/** Shared 8x8 bitmap font, one copy in progs/nuklear/font8x8.c. */
extern const uint8_t nk_font8x8[96][8];

/** Centralized configuration for the MiniOS backend. */
typedef struct FreedomUiConfig {
    long present_buf;
    long surface_w;
    long surface_h;
    long title_max;
    long scroll_step;
    long key_esc;
    long cols;
    long text_rows;
    long body_cap;
    long hdr_max;
    long net_buf;
    long req_max;
    long host_max;
    long path_max;
    long url_max;
    long hops_max;
    long font_w;
    long font_h;
    long port_http;
    long port_https;
    long ink_bg;
    long ink_fg;
    long bar_bg;
    long bar_fg;
} FreedomUiConfig;

/** Default configuration derived from the ABI header. */
static FreedomUiConfig freedomui_default(void) {
    FreedomUiConfig c;
    c.present_buf = (long)MINIOS_GFX_BUF_NK;
    c.surface_w = (long)MINIOS_NK_W;
    c.surface_h = (long)MINIOS_NK_H;
    c.title_max = FUI_TITLE_MAX;
    c.scroll_step = 3L;
    c.key_esc = 27L;
    c.cols = FUI_COLS;
    c.text_rows = FUI_TEXT_ROWS;
    c.body_cap = FUI_BODY_CAP;
    c.hdr_max = FUI_HDR_MAX;
    c.net_buf = FUI_NET_BUF;
    c.req_max = FUI_REQ_MAX;
    c.host_max = FUI_HOST_MAX;
    c.path_max = FUI_PATH_MAX;
    c.url_max = FUI_URL_MAX;
    c.hops_max = FUI_HOPS_MAX;
    c.font_w = FUI_FONT_W;
    c.font_h = FUI_FONT_H;
    c.port_http = 80L;
    c.port_https = 443L;
    c.ink_bg = 6L;
    c.ink_fg = 7L;
    c.bar_bg = 4L;
    c.bar_fg = 5L;
    return c;
}

/** Shared hybrid palette, one table for every NK-window app
 * (progs/nk_palette.h); this wrapper keeps the historic name and
 * fail-closed contract the host suite pins.
 */
static long freedomui_build_palette(unsigned char *pal, long cap) {
    if (nk_palette_build(pal, cap) != NK_PAL_ERR_OK) {
        return -1L;
    }
    return 0L;
}

/** Parse a fetched body through the real engine into owned title and text.
 *
 * Runs hp_parse with secure defaults (scripts stripped, handlers stripped)
 * then hp_get_title and hp_extract_text. Both out pointers are owned buffers
 * the caller releases with hp_free; either may be NULL when the document
 * carries no title or no text. Returns element count, or -1 on parse
 * failure. Fail-closed on every bound.
 */
static long freedomui_engine_text(char *body, long n, char **title, char **text) {
    hp_document *doc;
    hp_status st;
    char *ti;
    char *tx;
    long elems;
    if (!body || n <= 0L || !title || !text) {
        return -1L;
    }
    doc = 0;
    st = hp_parse(body, (size_t)n, 0, &doc);
    if (st != HP_OK || !doc) {
        return -1L;
    }
    elems = (long)hp_element_count(doc);
    ti = hp_get_title(doc, 0);
    tx = hp_extract_text(doc, 0);
    hp_document_free(doc);
    if (!tx) {
        if (ti) {
            hp_free(ti);
        }
        return -1L;
    }
    *title = ti;
    *text = tx;
    return elems;
}

/** Make extracted text fit for a plain window, in place: tabs and other blanks
 * become spaces, indentation goes, and runs of empty lines shrink to one. */
static void fui_tidy(char *text) {
    char *out = text;
    const char *in = text;
    int newlines = 2;
    if (!text) return;
    while (*in) {
        char ch = *in++;
        if (ch == '\n') {
            while (out > text && out[-1] == ' ') out--;
            if (newlines < 2) *out++ = '\n';
            if (newlines < 2) newlines++;
        } else if (ch == '\t' || ch == '\r' || ch == '\v' || ch == '\f' || ch == ' ') {
            if (newlines == 0 && out[-1] != ' ') *out++ = ' ';
        } else {
            *out++ = ch;
            newlines = 0;
        }
    }
    while (out > text && (out[-1] == '\n' || out[-1] == ' ')) out--;
    *out = 0;
}

/** Target of the last redirect, empty when there was none. */
static char f_loc[FUI_URL_MAX];

/** Value of a header line when its name is exactly the lower-case name, past
 * the colon and blanks; NULL for another header. Names match in any case. */
static const char *fui_header_value(const char *line, const char *name) {
    size_t k;
    for (k = 0; name[k]; k++) {
        char ch = line[k];
        if (ch >= 'A' && ch <= 'Z') ch = (char)(ch + ('a' - 'A'));
        if (ch != name[k]) return NULL;
    }
    if (line[k] != ':') return NULL;
    k++;
    while (line[k] == ' ' || line[k] == '\t') k++;
    return line + k;
}

/** Parse response headers into status, length, encoding and routing. */
static long fui_parse_headers(FreedomUiConfig *c, char *hdr, long *status, long *clen, long *hasclen, long *chunked, long *redir, long *istext) {
    long i;
    long line;
    long v;
    if (!c || !hdr || !status || !clen || !hasclen || !chunked || !redir || !istext) {
        return -1L;
    }
    *status = 0L;
    *clen = 0L;
    *hasclen = 0L;
    *chunked = 0L;
    *redir = 0L;
    *istext = 1L;
    if (hdr[0] != 'H' || hdr[1] != 'T' || hdr[2] != 'T' || hdr[3] != 'P' || hdr[4] != '/') {
        return -1L;
    }
    i = 0L;
    while (hdr[i] && hdr[i] != ' ' && hdr[i] != '\r') {
        i++;
    }
    if (hdr[i] != ' ') {
        return -1L;
    }
    i++;
    if (hdr[i] < '0' || hdr[i] > '9' || hdr[i + 1L] < '0' || hdr[i + 1L] > '9' || hdr[i + 2L] < '0' || hdr[i + 2L] > '9') {
        return -1L;
    }
    *status = (hdr[i] - '0') * 100L + (hdr[i + 1L] - '0') * 10L + (hdr[i + 2L] - '0');
    line = 0L;
    i = 0L;
    while (hdr[i]) {
        long ls;
        ls = i;
        while (hdr[i] && hdr[i] != '\r' && hdr[i] != '\n') {
            i++;
        }
        if (line > 0L) {
            const char *val;
            if ((val = fui_header_value(hdr + ls, "location")) != NULL) {
                long o = 0L;
                while (*val && *val != '\r' && *val != '\n' && o + 1L < c->url_max) f_loc[o++] = *val++;
                f_loc[o] = 0;
                *redir = 1L;
            } else if ((val = fui_header_value(hdr + ls, "content-length")) != NULL) {
                if (*val >= '0' && *val <= '9') {
                    v = 0L;
                    while (*val >= '0' && *val <= '9' && v <= c->body_cap) v = v * 10L + (*val++ - '0');
                    *clen = v > c->body_cap ? c->body_cap : v;
                    *hasclen = 1L;
                }
            } else if ((val = fui_header_value(hdr + ls, "content-type")) != NULL) {
                if (*val != 't' && *val != 'T') *istext = 0L;
            } else if ((val = fui_header_value(hdr + ls, "transfer-encoding")) != NULL) {
                if (*val == 'c' || *val == 'C') *chunked = 1L;
            }
        }
        line++;
        while (hdr[i] == '\r' || hdr[i] == '\n') {
            i++;
        }
    }
    return 0L;
}

/** Host harness probe lives in the FREEDOMUI_HOST_TEST block below. */

#ifndef FREEDOMUI_HOST_TEST
/** Runtime page state. */
static char f_host[FUI_HOST_MAX];
static char f_path[FUI_PATH_MAX];
static char f_hdr[FUI_HDR_MAX];
static char f_body[FUI_BODY_CAP];
static char *f_text;
/** Status bar text in place of the host and size: a prompt or an error. */
static char f_note[FUI_NOTE_MAX];
static ui_layout f_lay;
static long f_elems;
static long f_nbytes;
static long f_secure;
static long f_port;
static long f_status;
static long f_truncated;

/** Present syscall wrapper for the NK buffer path. */
static long freedomui_sys_present(long buf, long origin) {
    long ret;
    ret = minios_call2(MINIOS_SYS_GFX_PRESENT, buf, origin);
    return ret;
}

/** Set window title through the generic title syscall. */
static long freedomui_sys_title(char *t) {
    long ret;
    ret = minios_call1(MINIOS_SYS_GFX_SET_TITLE, t);
    return ret;
}

/** Upload the 768-byte graphics palette before presenting indexed pixels. */
static long freedomui_sys_palette(unsigned char *pal) {
    long ret;
    ret = minios_call1(MINIOS_SYS_PALETTE, pal);
    return ret;
}

/** Read desktop mouse state into a four word buffer. */
static long freedomui_sys_mouse(long *m) {
    long ret;
    ret = minios_call1(MINIOS_SYS_MOUSE, m);
    return ret;
}

/** Poll one raw keyboard scancode, negative when idle. */
static long freedomui_sys_kbd(void) {
    long ret;
    ret = minios_call1(MINIOS_SYS_KBD, 0);
    return ret;
}

/** Tell the kernel a graphics program owns the display. */
static long freedomui_sys_vga_mode(long on) {
    long ret;
    ret = minios_call1(MINIOS_SYS_VGA_MODE, on);
    return ret;
}

/** Switch the console into raw scancode mode. */
static long freedomui_sys_kbd_raw(long on) {
    long ret;
    ret = minios_call1(MINIOS_SYS_KBD_RAW, on);
    return ret;
}

/** Bounded append of src at dst[pos]. */
static long fui_append(char *dst, long pos, char *src, long cap) {
    long i;
    if (!dst || !src || pos < 0L || cap <= 0L) {
        return -1L;
    }
    i = 0L;
    while (src[i] != 0) {
        if (pos + i + 1L >= cap) {
            return -1L;
        }
        dst[pos + i] = src[i];
        i++;
    }
    dst[pos + i] = 0;
    return pos + i;
}

/** Bounded string length. */
static long fui_strlen(char *s, long cap) {
    long i;
    if (!s || cap <= 0L) {
        return -1L;
    }
    i = 0L;
    while (i < cap && s[i] != 0) {
        i++;
    }
    if (i >= cap) {
        return -1L;
    }
    return i;
}

/** Nonzero when the target starts with the given scheme
 * (case-insensitive). RFC 3986 says the scheme is case-insensitive, so
 * "HTTP://host" and "http://host" are the same target. */
static int fui_has_scheme(const char *s, const char *scheme) {
    int i;
    char a;
    char b;
    if (!s || !scheme) {
        return 0;
    }
    for (i = 0; scheme[i] != 0; i++) {
        a = s[i];
        b = scheme[i];
        if (a >= 'A' && a <= 'Z') {
            a = (char)(a - 'A' + 'a');
        }
        if (a != b) {
            return 0;
        }
    }
    return 1;
}

/** Nonzero when the target starts with the explicit "http://" scheme
 * (case-insensitive). The FreeDom omnibox upgrades every http:// target
 * to https; the MiniOS contract keeps an explicit http:// on http, so
 * the browser has to tell the two apart before the omnibox sees it. */
static int fui_is_http_scheme(const char *s) {
    return fui_has_scheme(s, "http://");
}

/** Split an http(s) URL into host, path, port and secure flag. */
static long fui_split_url(FreedomUiConfig *c, char *url, char *host, char *path, long *port, long *secure) {
    char *p;
    long hl;
    long k;
    long v;
    if (!c || !url || !host || !path || !port || !secure) {
        return 0L;
    }
    if (fui_has_scheme(url, "https://")) {
        *secure = 1L;
        *port = c->port_https;
        p = url + 8L;
    } else if (fui_has_scheme(url, "http://")) {
        *secure = 0L;
        *port = c->port_http;
        p = url + 7L;
    } else {
        return 0L;
    }
    hl = 0L;
    while (p[hl] && p[hl] != ':' && p[hl] != '/' && hl < c->host_max) {
        hl++;
    }
    if (hl < 1L || hl >= c->host_max) {
        return 0L;
    }
    k = 0L;
    while (k < hl) {
        host[k] = p[k];
        k++;
    }
    host[hl] = 0;
    if (p[hl] == ':') {
        k = hl + 1L;
        v = 0L;
        while (p[k] >= '0' && p[k] <= '9') {
            v = v * 10L + (p[k] - '0');
            k++;
        }
        if (v <= 0L || v > 65535L) {
            return 0L;
        }
        if (p[k] != '/' && p[k] != 0) {
            return 0L;
        }
        *port = v;
        hl = k;
    }
    if (p[hl] == '/') {
        if (fui_strlen(p + hl, c->path_max) < 0L) {
            return 0L;
        }
        k = 0L;
        while (p[hl + k]) {
            if (k + 1L >= c->path_max) {
                return 0L;
            }
            path[k] = p[hl + k];
            k++;
        }
        path[k] = 0;
    } else {
        path[0] = '/';
        path[1] = 0;
    }
    return 1L;
}


/** Fetch one response body into the page buffer. */
static long fui_fetch_raw(FreedomUiConfig *c, char *host, char *path, long port, long secure) {
    char sa[16];
    char net[FUI_NET_BUF];
    char req[FUI_REQ_MAX];
    long fd;
    long ip;
    long n;
    long i;
    long pos;
    long stage;
    long got;
    long hdrlen;
    long status;
    long clen;
    long hasclen;
    long chunked;
    long redir;
    long istext;
    long cstage;
    long csize;
    long crem;
    long cline;
    long done;
    char cbuf[16];
    ip = net_dns_resolve(host);
    if (ip == 0 || ip == -1) {
        printf("freedomui: cannot resolve %s\n", host);
        return -1L;
    }
    fd = socket(2, 1, 0);
    if (fd < 0) {
        printf("freedomui: socket failed\n");
        return -1L;
    }
    sa[0] = 2;
    sa[1] = 0;
    sa[2] = (char)((port >> 8L) & 255L);
    sa[3] = (char)(port & 255L);
    sa[4] = (char)((ip >> 24L) & 255L);
    sa[5] = (char)((ip >> 16L) & 255L);
    sa[6] = (char)((ip >> 8L) & 255L);
    sa[7] = (char)(ip & 255L);
    sa[8] = 0;
    sa[9] = 0;
    sa[10] = 0;
    sa[11] = 0;
    sa[12] = 0;
    sa[13] = 0;
    sa[14] = 0;
    sa[15] = 0;
    if (connect((int)fd, (void *)sa, 16) < 0) {
        printf("freedomui: connect to %s failed\n", host);
        tls_close((int)fd);
        return -1L;
    }
    if (secure) {
        if (tls_handshake((int)fd, host) < 0) {
            printf("freedomui: https handshake with %s failed\n", host);
            tls_close((int)fd);
            return -1L;
        }
    }
    pos = 0L;
    pos = fui_append(req, pos, "GET ", c->req_max);
    pos = fui_append(req, pos, path, c->req_max);
    pos = fui_append(req, pos, " HTTP/1.0\r\nHost: ", c->req_max);
    pos = fui_append(req, pos, host, c->req_max);
    pos = fui_append(req, pos, "\r\nUser-Agent: freedomui/1.0 (MiniOS)", c->req_max);
    pos = fui_append(req, pos, "\r\nAccept: text/html", c->req_max);
    pos = fui_append(req, pos, "\r\nConnection: close\r\n\r\n", c->req_max);
    if (pos < 0L) {
        printf("freedomui: request overflow\n");
        tls_close((int)fd);
        return -1L;
    }
    if (secure) {
        if (tls_send((int)fd, req, (int)pos) < 0) {
            printf("freedomui: send to %s failed\n", host);
            tls_close((int)fd);
            return -1L;
        }
    } else if (sendto((int)fd, req, pos, 0, 0, 0) < 0) {
        printf("freedomui: send to %s failed\n", host);
        tls_close((int)fd);
        return -1L;
    }
    stage = 0L;
    got = 0L;
    hdrlen = 0L;
    f_loc[0] = 0;
    status = 0L;
    clen = 0L;
    hasclen = 0L;
    chunked = 0L;
    redir = 0L;
    istext = 1L;
    cstage = 0L;
    csize = 0L;
    crem = 0L;
    cline = 0L;
    done = 0L;
    f_truncated = 0L;
    for (;;) {
        if (done) {
            break;
        }
        if (stage == 1L && !chunked && hasclen && got >= clen) {
            break;
        }
        if (secure) {
            n = tls_recv((int)fd, net, (int)c->net_buf);
        } else {
            n = recvfrom((int)fd, net, (int)c->net_buf, 0, 0, 0);
        }
        if (n <= 0L) {
            break;
        }
        i = 0L;
        while (i < n) {
            long ch;
            ch = (unsigned char)net[i];
            i++;
            if (stage == 0L) {
                if (hdrlen + 1L >= c->hdr_max) {
                    printf("freedomui: header overflow\n");
                    tls_close((int)fd);
                    return -1L;
                }
                f_hdr[hdrlen] = (char)ch;
                hdrlen++;
                f_hdr[hdrlen] = 0;
                if (hdrlen >= 4L && f_hdr[hdrlen - 4L] == '\r' && f_hdr[hdrlen - 3L] == '\n' &&
                    f_hdr[hdrlen - 2L] == '\r' && f_hdr[hdrlen - 1L] == '\n') {
                    if (fui_parse_headers(c, f_hdr, &status, &clen, &hasclen, &chunked, &redir, &istext) < 0L) {
                        printf("freedomui: bad response from %s\n", host);
                        tls_close((int)fd);
                        return -1L;
                    }
                    if (!istext) {
                        printf("freedomui: %s: not text\n", host);
                        tls_close((int)fd);
                        return -1L;
                    }
                    f_status = status;
                    stage = 1L;
                }
                continue;
            }
            if (chunked) {
                if (cstage == 0L) {
                    if (ch == '\r') {
                        continue;
                    }
                    if (ch == '\n') {
                        long k;
                        csize = 0L;
                        k = 0L;
                        while (k < cline) {
                            long d;
                            d = -1L;
                            if (cbuf[k] >= '0' && cbuf[k] <= '9') {
                                d = cbuf[k] - '0';
                            } else if (cbuf[k] >= 'a' && cbuf[k] <= 'f') {
                                d = cbuf[k] - 'a' + 10L;
                            } else if (cbuf[k] >= 'A' && cbuf[k] <= 'F') {
                                d = cbuf[k] - 'A' + 10L;
                            } else {
                                break;
                            }
                            csize = csize * 16L + d;
                            k++;
                        }
                        cline = 0L;
                        if (csize == 0L) {
                            done = 1L;
                            break;
                        }
                        crem = csize;
                        cstage = 1L;
                        continue;
                    }
                    if (cline < 15L) {
                        cbuf[cline] = (char)ch;
                        cline++;
                    }
                    continue;
                }
                if (cstage == 1L) {
                    crem--;
                    if (got < c->body_cap) {
                        f_body[got] = (char)ch;
                        got++;
                    } else {
                        f_truncated = 1L;
                    }
                    if (crem == 0L) {
                        cstage = 2L;
                        cline = 2L;
                    }
                    continue;
                }
                if (cstage == 2L) {
                    if (cline > 0L) {
                        cline--;
                    }
                    if (cline == 0L) {
                        cstage = 0L;
                    }
                    continue;
                }
            } else {
                if (hasclen && got >= clen) {
                    break;
                }
                if (got < c->body_cap) {
                    f_body[got] = (char)ch;
                    got++;
                } else {
                    f_truncated = 1L;
                }
            }
        }
    }
    tls_close((int)fd);
    return got;
}

/** Render the engine text window at the given scroll offset. */
static long fui_render(FreedomUiConfig *c, size_t off) {
    volatile unsigned char *fb;
    unsigned char pal[768];
    long total;
    long i;
    size_t r;
    long col;
    long row;
    char status[128];
    long sp;
    if (!c) {
        return -1L;
    }
    if (freedomui_build_palette(pal, 768L) == 0L) {
        freedomui_sys_palette(pal);
    }
    fb = (volatile unsigned char *)MINIOS_NK_BACKBUF_ADDR;
    total = c->surface_w * c->surface_h;
    for (i = 0L; i < total; i++) {
        fb[i] = (unsigned char)c->ink_bg;
    }
    for (r = 0; r < (size_t)c->text_rows; r++) {
        size_t src;
        src = off + r;
        for (col = 0L; col < c->cols; col++) {
            long ch;
            ch = 32L;
            if (f_text && src < f_lay.count) {
                size_t o;
                o = f_lay.lines[src].offset + (size_t)col;
                if ((size_t)col < f_lay.lines[src].len) {
                    ch = (unsigned char)f_text[o];
                }
                if (ch == 0L) {
                    ch = 32L;
                }
            }
            if (ch < 32L || ch > 126L) {
                ch = '?';
            }
            for (row = 0L; row < c->font_h; row++) {
                unsigned char bits;
                long px;
                bits = nk_font8x8[ch - 32L][row];
                for (px = 0L; px < c->font_w; px++) {
                    long ink;
                    if (bits & (0x80 >> px)) {
                        ink = c->ink_fg;
                    } else {
                        ink = c->ink_bg;
                    }
                    fb[(r * (size_t)c->font_h + (size_t)row) * (size_t)c->surface_w + (size_t)col * (size_t)c->font_w + (size_t)px] = (unsigned char)ink;
                }
            }
        }
    }
    for (col = 0L; col < c->surface_w; col++) {
        for (row = 0L; row < c->font_h; row++) {
            fb[((size_t)c->text_rows * (size_t)c->font_h + (size_t)row) * (size_t)c->surface_w + (size_t)col] = (unsigned char)c->bar_bg;
        }
    }
    sp = 0L;
    sp = fui_append(status, sp, f_note[0] ? f_note : f_host, 128L);
    if (!f_note[0]) {
        sp = fui_append(status, sp, " (", 128L);
        char num[24];
        long v;
        long div;
        long ni;
        v = f_nbytes;
        div = 1L;
        while (v / div >= 10L) {
            div = div * 10L;
        }
        ni = 0L;
        while (div > 0L) {
            long dg;
            dg = v / div;
            if (ni == 0L && dg == 0L && div != 1L) {
                div = div / 10L;
                continue;
            }
            num[ni] = (char)('0' + dg);
            ni++;
            v = v - dg * div;
            div = div / 10L;
        }
        num[ni] = 0;
        sp = fui_append(status, sp, num, 128L);
        sp = fui_append(status, sp, " bytes)", 128L);
    }
    if (sp < 0L) {
        return -1L;
    }
    for (col = 0L; col < c->cols && status[col]; col++) {
        long ch;
        ch = status[col];
        if (ch < 32L || ch > 126L) {
            ch = '?';
        }
        for (row = 0L; row < c->font_h; row++) {
            unsigned char bits;
            long px;
            bits = nk_font8x8[ch - 32L][row];
            for (px = 0L; px < c->font_w; px++) {
                long ink;
                if (bits & (0x80 >> px)) {
                    ink = c->bar_fg;
                } else {
                    ink = c->bar_bg;
                }
                fb[((size_t)c->text_rows * (size_t)c->font_h + (size_t)row) * (size_t)c->surface_w + (size_t)col * (size_t)c->font_w + (size_t)px] = (unsigned char)ink;
            }
        }
    }
    return freedomui_sys_present(c->present_buf, 0L);
}

/** Take a parsed page as the one on screen. Returns 0, or -1 and keeps the
 * page before it. */
static int fui_show(FreedomUiConfig *c, char *body, long n, const char *name) {
    char title[FUI_TITLE_MAX + 1L];
    char *ti = 0;
    char *tx = 0;
    ui_layout lay;
    long elems = freedomui_engine_text(body, n, &ti, &tx);
    if (elems < 0L || !tx) {
        if (ti) hp_free(ti);
        return -1;
    }
    fui_tidy(tx);
    if (ui_wrap_text(tx, strlen(tx), (size_t)c->cols, &lay) != 0) {
        if (ti) hp_free(ti);
        hp_free(tx);
        return -1;
    }
    snprintf(title, sizeof(title), "%s", ti && ti[0] ? ti : name);
    if (ti) hp_free(ti);
    if (f_text) {
        ui_layout_free(&f_lay);
        hp_free(f_text);
    }
    f_text = tx;
    f_lay = lay;
    f_elems = elems;
    f_nbytes = n;
    freedomui_sys_title(title);
    return 0;
}

/** Record why an address did not open: on the terminal and in the window. */
static int fui_fail(int code, const char *why, const char *what) {
    printf("freedomui: %s %s\n", why, what);
    snprintf(f_note, sizeof(f_note), "%.40s %.56s", why, what);
    return code;
}

/** Fetch and show an address typed by the user. Returns 0 or the exit code
 * of a run that was given it on the command line.
 *
 * The MiniOS contract keeps an explicit http:// target on http (the host dev
 * loop serves the BDD fixtures over plain HTTP), so the FreeDom omnibox HTTPS
 * upgrade is bypassed for that scheme only: a bare host is fetched as https
 * and anything else would be a search. */
static int fui_open(FreedomUiConfig *c, const char *input) {
    char nav[FUI_URL_MAX];
    url_omni_kind kind;
    long hops = 0L;
    long n;
    f_note[0] = 0;
    if (fui_is_http_scheme(input)) {
        snprintf(nav, sizeof(nav), "%s", input);
    } else {
        if (url_omnibox(input, &kind, nav, sizeof(nav)) != 0) return fui_fail(3, "cannot parse", input);
        if (kind == 1) return fui_fail(3, "search not yet in v1:", input);
    }
    if (!fui_split_url(c, nav, f_host, f_path, &f_port, &f_secure)) return fui_fail(3, "cannot parse", nav);
    for (;;) {
        n = fui_fetch_raw(c, f_host, f_path, f_port, f_secure);
        if (n < 0L) return fui_fail(1, "could not load", f_host);
        if (f_status < 300L || f_status >= 400L || f_loc[0] == 0) break;
        if (hops >= c->hops_max) return fui_fail(1, "too many redirects from", f_host);
        hops++;
        if (f_loc[0] == '/' && f_loc[1] != '/') snprintf(f_path, sizeof(f_path), "%s", f_loc);
        else if (!fui_split_url(c, f_loc, f_host, f_path, &f_port, &f_secure))
            return fui_fail(1, "redirect refused", f_loc);
    }
    if (fui_show(c, f_body, n, f_host) != 0) return fui_fail(1, "engine parse failed for", f_host);
    printf("freedomui: %s (%ld bytes, %ld elems)%s\n", f_host, n, f_elems, f_truncated ? " (truncated)" : "");
    return 0;
}

/** Edit the address line with one key press. Returns 1 when it is complete,
 * -1 when it was given up, 0 to go on. */
static int fui_address_key(char *address, size_t cap, const ps2_key *k) {
    size_t len = strlen(address);
    if (k->sym == FUI_SYM_ESCAPE) return -1;
    if (k->sym == FUI_SYM_ENTER || k->sym == FUI_SYM_KP_ENTER) return len ? 1 : -1;
    if (k->sym == FUI_SYM_BACKSPACE) {
        if (len) address[len - 1] = 0;
    } else if (k->text_len == 1 && k->text[0] > ' ' && k->text[0] <= '~' && len + 1 < cap) {
        address[len] = k->text[0];
        address[len + 1] = 0;
    }
    return 0;
}

/** Interactive loop: scroll, Enter for an address, q or ESC to quit. */
static long fui_browse(FreedomUiConfig *c) {
    static char address[FUI_URL_MAX];
    const struct timespec idle = { 0, FUI_IDLE_NS };
    ps2_state keys;
    ps2_key k;
    long off = 0L;
    int typing = 0;
    int m[4];
    if (!c) return 1L;
    ps2_init(&keys);
    for (;;) {
        long sc, was = off;
        int changed = 0;
        while ((sc = freedomui_sys_kbd()) >= 0L) {
            if (ps2_feed(&keys, (uint8_t)sc, &k) != PS2_EV_PRESS) continue;
            if (typing) {
                int done = fui_address_key(address, sizeof(address), &k);
                size_t len = strlen(address), room = sizeof(f_note) - 12;
                snprintf(f_note, sizeof(f_note), "Address: %.*s_", (int)room, address + (len > room ? len - room : 0));
                changed = 1;
                if (done < 0) f_note[0] = 0;
                if (done > 0) {
                    snprintf(f_note, sizeof(f_note), "Loading...");
                    if (fui_render(c, (size_t)off) < 0L) return 1L;
                    if (fui_open(c, address) == 0) off = 0L;
                }
                if (done) typing = 0;
                continue;
            }
            switch (k.sym) {
            case FUI_SYM_UP: off--; break;
            case FUI_SYM_DOWN: off++; break;
            case FUI_SYM_PAGE_UP: off -= c->text_rows; break;
            case FUI_SYM_PAGE_DOWN: off += c->text_rows; break;
            case FUI_SYM_HOME: off = 0L; break;
            case FUI_SYM_END: off = (long)f_lay.count; break;
            case FUI_SYM_ESCAPE:
            case 'q': return 0L;
            case FUI_SYM_ENTER:
            case FUI_SYM_KP_ENTER:
                typing = 1;
                address[0] = 0;
                snprintf(f_note, sizeof(f_note), "Address: _");
                changed = 1;
                break;
            default: break;
            }
        }
        if (freedomui_sys_mouse((long *)m) == 0L) off += (long)m[3] * c->scroll_step;
        if (off < 0L) off = 0L;
        off = (long)ui_clamp_scroll((size_t)off, f_lay.count, (size_t)c->text_rows);
        if ((changed || off != was) && fui_render(c, (size_t)off) < 0L) return 1L;
        nanosleep(&idle, NULL);
    }
}

/** Guest selftest entry mirroring the Nuklear frame contract. */
static long freedomui_selftest(void) {
    FreedomUiConfig c;
    volatile unsigned char *fb;
    unsigned char pal[768];
    long i;
    long total;
    int origin[2];
    char *title;
    char *text;
    char html[64];
    long elems;
    c = freedomui_default();
    if (freedomui_build_palette(pal, 768L) != 0L) {
        printf("freedomui: palette failed\n");
        return 1L;
    }
    if (pal[6 * 3] != 15 || pal[6 * 3 + 1] != 15 || pal[6 * 3 + 2] != 15) {
        printf("freedomui: palette bg failed\n");
        return 1L;
    }
    html[0] = '<';
    html[1] = 't';
    html[2] = 'i';
    html[3] = 't';
    html[4] = 'l';
    html[5] = 'e';
    html[6] = '>';
    html[7] = 'H';
    html[8] = 'i';
    html[9] = '<';
    html[10] = '/';
    html[11] = 't';
    html[12] = 'i';
    html[13] = 't';
    html[14] = 'l';
    html[15] = 'e';
    html[16] = '>';
    html[17] = '<';
    html[18] = 'p';
    html[19] = '>';
    html[20] = 'o';
    html[21] = 'k';
    html[22] = '<';
    html[23] = '/';
    html[24] = 'p';
    html[25] = '>';
    html[26] = 0;
    title = 0;
    text = 0;
    elems = freedomui_engine_text(html, 26L, &title, &text);
    if (elems < 0L || !text) {
        printf("freedomui: engine parse failed\n");
        if (title) {
            hp_free(title);
        }
        return 1L;
    }
    hp_free(text);
    if (title) {
        hp_free(title);
    }
    freedomui_sys_palette(pal);
    fb = (volatile unsigned char *)MINIOS_NK_BACKBUF_ADDR;
    total = c.surface_w * c.surface_h;
    for (i = 0L; i < total; i++) {
        fb[i] = (unsigned char)(i & 0xFFL);
    }
    fb[0] = 14L;
    if (freedomui_sys_present(c.present_buf, (long)origin) != 0L) {
        printf("freedomui: present failed\n");
        return 1L;
    }
    if (freedomui_sys_mouse((long *)0) == 0L) {
        printf("freedomui: mouse accepted null pointer\n");
        return 1L;
    }
    if (freedomui_sys_kbd() > 0x7FFFFFFFL) {
        printf("freedomui: kbd out of range\n");
        return 1L;
    }
    freedomui_sys_title("FreeDom");
    printf("freedomui: frame ok (%ldx%ld)\n", c.surface_w, c.surface_h);
    return 0L;
}
#endif

#ifdef FREEDOMUI_HOST_TEST
/** Host harness probe for pure backend logic plus engine linkage. */
static long freedomui_host_probe(FreedomUiConfig *c) {
    char nav[512];
    url_omni_kind kind;
    char *title;
    char *text;
    char html[128];
    ui_layout lay;
    long elems;
    if (!c) {
        return -1L;
    }
    if (c->surface_w != 800L || c->surface_h != 360L) {
        return -1L;
    }
    if (c->present_buf != 1L) {
        return -1L;
    }
    if (url_omnibox("example.com", &kind, nav, sizeof(nav)) != 0) {
        return -1L;
    }
    if (kind != 0) {
        return -1L;
    }
    if (url_omnibox("hello world", &kind, nav, sizeof(nav)) != 0) {
        return -1L;
    }
    if (kind != 1) {
        return -1L;
    }
    html[0] = '<';
    html[1] = 't';
    html[2] = 'i';
    html[3] = 't';
    html[4] = 'l';
    html[5] = 'e';
    html[6] = '>';
    html[7] = 'H';
    html[8] = 'i';
    html[9] = '<';
    html[10] = '/';
    html[11] = 't';
    html[12] = 'i';
    html[13] = 't';
    html[14] = 'l';
    html[15] = 'e';
    html[16] = '>';
    html[17] = '<';
    html[18] = 'p';
    html[19] = '>';
    html[20] = 'b';
    html[21] = 'o';
    html[22] = 'd';
    html[23] = 'y';
    html[24] = '<';
    html[25] = '/';
    html[26] = 'p';
    html[27] = '>';
    html[28] = 0;
    title = 0;
    text = 0;
    elems = freedomui_engine_text(html, 28L, &title, &text);
    if (elems < 0L || !text) {
        if (title) {
            hp_free(title);
        }
        return -1L;
    }
    if (ui_wrap_text(text, strlen(text), (size_t)c->cols, &lay) != 0) {
        hp_free(text);
        if (title) {
            hp_free(title);
        }
        return -1L;
    }
    ui_layout_free(&lay);
    hp_free(text);
    if (title) {
        hp_free(title);
    }
    return 0L;
}

/** Host harness entry for pure backend logic plus engine linkage. */
int freedomui_host_entry(FreedomUiConfig *c) {
    return (int)freedomui_host_probe(c);
}
#else
/** Guest entry point shared by the MiniFS binary. */
int main(int argc, char **argv) {
    static char home[] = FUI_HOME_HTML;
    FreedomUiConfig c = freedomui_default();
    int once = 0;
    int qi = 1;
    int rc;
    if (argc == 2 && strcmp(argv[1], "--selftest") == 0) return (int)freedomui_selftest();
    if (argc > 2 && strcmp(argv[1], "--once") == 0) {
        once = 1;
        qi = 2;
    }
    if (argc > qi && argv[qi][0] == '-' && argv[qi][1] == '-') {
        printf("freedomui: unknown flag %s\nusage: freedomui [--once] [address]\n", argv[qi]);
        return 2;
    }
    /* Pages come from strangers and are parsed in this process, so it keeps
     * the network and its window and gives up every file. */
    if (pledge("stdio inet dns video", 0) != 0) {
        printf("freedomui: pledge refused\n");
        return 1;
    }
    freedomui_sys_vga_mode(1L);
    freedomui_sys_kbd_raw(1L);
    if (argc > qi) {
        rc = fui_open(&c, argv[qi]);
        if (rc != 0) return rc;
    } else if (fui_show(&c, home, (long)sizeof(home) - 1L, "FreeDom Lite") != 0) {
        return 1;
    } else {
        snprintf(f_note, sizeof(f_note), "Enter: address   Esc: close");
    }
    if (fui_render(&c, 0) < 0L) {
        printf("freedomui: render failed\n");
        return 1;
    }
    return once ? 0 : (int)fui_browse(&c);
}
#endif

/* bx3d.h - BX3D pre-rendered tile-view engine for MiniOS CVM games.
 *
 * Extracted from the shared idea behind fake3d128 and Trench Run: scenes
 * are rendered offline, cut into 8x8 cells, and every cell becomes one
 * shared glyph code plus one attribute (ink colour, inverted bit, glyph
 * page). A view is a 40x25 cell map, so playback is a tile copy instead of
 * real-time 3D. The CVM host natives (bx_*) bridge graphics, input, time
 * and the PC speaker to the kernel.
 *
 * Pack file layout (little endian):
 *   0  "BX3D"           4 bytes
 *   4  version (1=8x8, 2=4x4)
 *   5  cells across (40 / 80)
 *   6  cells down (25 / 50)
 *   7  reserved         1 byte
 *   8  num_views        u32
 *   12 num_libs         u32
 *   16 views_per_lib    u32
 *   20 glyphs_per_lib   u32 (512)
 *   24 num_sprites      u32
 *   28 reserved         u32
 *   32 palette          768 bytes (256 RGB triples)
 *   ... libs            num_libs * 512 * 8 bytes glyph bitmaps
 *   ... views           num_views * (1000 codes + 1000 attrs)
 *   ... sprites         num_sprites * (u16 w, u16 h, w*h palette indices)
 */
#ifndef BX3D_H
#define BX3D_H

#define BX_W 320
#define BX_H 200
#define BX_CW 40
#define BX_CH 25
#define BX_CELLS 1000
#define BX_VIEW_BYTES 2000
#define BX_GLYPHS 512
#define BX_GLYPH_BYTES 8
#define BX_LIB_BYTES 4096
#define BX_PAL_BYTES 768
#define BX_HDR_BYTES 32
#define BX_ATTR_REV 64
#define BX_ATTR_ALT 128
#define BX_TRANSPARENT 255

#define BX_KEY_ESC 1
#define BX_KEY_W 17
#define BX_KEY_A 30
#define BX_KEY_S 31
#define BX_KEY_D 32
#define BX_KEY_Q 16
#define BX_KEY_E 18
#define BX_KEY_R 19
#define BX_KEY_F 33
#define BX_KEY_SPACE 57
#define BX_KEY_ENTER 28
#define BX_KEY_UP 200
#define BX_KEY_DOWN 208
#define BX_KEY_LEFT 203
#define BX_KEY_RIGHT 205
#define BX_KEY_1 2
#define BX_KEY_2 3
#define BX_KEY_3 4
#define BX_KEY_4 5
#define BX_KEY_5 6

long bx_kbd(void);
long bx_kbd_raw(long on);
long bx_time(void);
long bx_wait(long deadline_ms);
long bx_vga_mode(long on);
long bx_gfx_present(void);
long bx_gfx_zoom(long v);
long bx_gfx_palette(unsigned char *pal);
long bx_gfx_blit(unsigned char *fb);
long bx_gfx_title(char *t);
long bx_pcspk_init(void);
long bx_pcspk_tone(long f);
long bx_pcspk_vol(long v);

void *fopen();
int fclose();
int fread();
int fseek();
long ftell();
void rewind();
void *malloc();
void free();
void *memcpy();
void *memset();
int memcmp();

#include "bxfont.h"

static unsigned char *bx_pack;
static long bx_pack_size;
static unsigned char *bx_lib_base;
static unsigned char *bx_view_base;
static unsigned char *bx_spr_base;
static unsigned char *bx_spr_end;
static int bx_nviews;
static int bx_nlibs;
static int bx_vpl;
static int bx_nspr;
static unsigned char *bx_fb_buf;
static unsigned char *bx_palette_ptr;
static int bx_meta_off;
static int bx_cell_px = 8;
static int bx_cells_w = 40;
static int bx_cells_h = 25;
static int bx_cell_count = 1000;
static int bx_view_bytes = 2000;
static int bx_glyph_bytes = 8;
static int bx_lib_bytes = 4096;
static unsigned char *bx_frame;
static unsigned char bx_held[256];
static unsigned char bx_newpress[256];
static int bx_ext_pending;
static int bx_sfx_until;

void bx_sfx_stop(void);

unsigned int bx_rd32(unsigned char *p) {
    return (unsigned int)p[0] | ((unsigned int)p[1] << 8) |
           ((unsigned int)p[2] << 16) | ((unsigned int)p[3] << 24);
}

int bx_rd16(unsigned char *p) {
    return (int)p[0] | ((int)p[1] << 8);
}

int bx_init(char *path) {
    void *f;
    long sz;
    unsigned char *buf;
    long n;
    int nv, nl, vpl, ng, ns;
    if (!path || !path[0]) return -1;
    f = fopen(path, "rb");
    if (!f) return -1;
    fseek(f, 0, 2);
    sz = ftell(f);
    rewind(f);
    if (sz < BX_HDR_BYTES + BX_PAL_BYTES || sz > 16 * 1024 * 1024) {
        fclose(f);
        return -1;
    }
    buf = (unsigned char *)malloc(sz);
    if (!buf) { fclose(f); return -1; }
    n = (long)fread(buf, 1, sz, f);
    fclose(f);
    if (n != sz) { free(buf); return -1; }
    if (buf[0] != 'B' || buf[1] != 'X' || buf[2] != '3' || buf[3] != 'D') {
        free(buf);
        return -1;
    }
    {
        int px, cw, ch, gb, lb, vb;
        if (buf[4] == 1) { px = 8; cw = 40; ch = 25; }
        else if (buf[4] == 2) { px = 4; cw = 80; ch = 50; }
        else { free(buf); return -1; }
        if ((int)buf[5] != cw || (int)buf[6] != ch) {
            free(buf);
            return -1;
        }
        gb = (px * px + 7) / 8;
        lb = BX_GLYPHS * gb;
        vb = 2 * cw * ch;
        nv = (int)bx_rd32(buf + 8);
        nl = (int)bx_rd32(buf + 12);
        vpl = (int)bx_rd32(buf + 16);
        ng = (int)bx_rd32(buf + 20);
        ns = (int)bx_rd32(buf + 24);
        if (nv <= 0 || nl <= 0 || vpl <= 0 || ng != BX_GLYPHS ||
            nv > 100000 || nl > 1000 || ns > 1000) {
            free(buf);
            return -1;
        }
        if ((long)nl * lb + (long)nv * vb +
            BX_HDR_BYTES + BX_PAL_BYTES > sz) {
            free(buf);
            return -1;
        }
        bx_cell_px = px;
        bx_cells_w = cw;
        bx_cells_h = ch;
        bx_cell_count = cw * ch;
        bx_view_bytes = vb;
        bx_glyph_bytes = gb;
        bx_lib_bytes = lb;
        bx_pack = buf;
        bx_pack_size = sz;
        bx_palette_ptr = buf + BX_HDR_BYTES;
        bx_lib_base = buf + BX_HDR_BYTES + BX_PAL_BYTES;
        bx_view_base = bx_lib_base + (long)nl * lb;
        bx_spr_base = bx_view_base + (long)nv * vb;
        bx_spr_end = buf + sz;
    }
    bx_nviews = nv;
    bx_nlibs = nl;
    bx_vpl = vpl;
    bx_nspr = ns;
    bx_meta_off = (int)bx_rd32(buf + 28);
    if (bx_meta_off < 0 || bx_meta_off > sz) bx_meta_off = 0;
    bx_fb_buf = (unsigned char *)malloc(BX_W * BX_H);
    if (!bx_fb_buf) return -1;
    bx_frame = bx_fb_buf;
    return 0;
}

int bx_views(void) { return bx_nviews; }
int bx_libs(void) { return bx_nlibs; }
int bx_views_per_lib(void) { return bx_vpl; }
int bx_sprites(void) { return bx_nspr; }
unsigned char *bx_framebuffer(void) { return bx_fb_buf; }
unsigned char *bx_palette(void) { return bx_palette_ptr; }
unsigned char *bx_meta(void) {
    if (bx_meta_off <= 0 || bx_meta_off + 4 > bx_pack_size) return 0;
    return bx_pack + bx_meta_off;
}

void bx_start(char *title) {
    int i;
    bx_vga_mode(1);
    bx_kbd_raw(1);
    bx_gfx_zoom(2);
    if (title) bx_gfx_title(title);
    if (bx_palette_ptr) bx_gfx_palette(bx_palette_ptr);
    bx_pcspk_init();
    bx_sfx_until = 0;
    for (i = 0; i < 256; i++) { bx_held[i] = 0; bx_newpress[i] = 0; }
    bx_ext_pending = 0;
    for (i = 0; i < 256; i++) {
        long sc = bx_kbd();
        if (sc < 0) break;
    }
}

void bx_stop(void) {
    bx_sfx_stop();
    bx_gfx_zoom(3);
    bx_kbd_raw(0);
}

void bx_sfx_stop(void) {
    bx_sfx_until = 0;
    bx_pcspk_tone(0);
}

void bx_sfx(long freq, long ms) {
    if (freq <= 0 || ms <= 0) {
        bx_sfx_stop();
        return;
    }
    bx_pcspk_tone(freq);
    bx_sfx_until = (int)bx_now() + (int)ms;
}

void bx_sfx_poll(void) {
    if (bx_sfx_until > 0 && (int)(bx_now() - (long)bx_sfx_until) >= 0)
        bx_sfx_stop();
}

int bx_sfx_active(void) { return bx_sfx_until > 0; }

int bx_quit(void) {
    if (bx_hit(BX_KEY_Q) || bx_hit(BX_KEY_ESC)) return 1;
    return 0;
}

void bx_present(void) {
    bx_gfx_blit(bx_fb_buf);
    bx_gfx_present();
}

long bx_now(void) { return bx_time(); }
long bx_wait_until(long deadline_ms) { return bx_wait(deadline_ms); }

void bx_drain_keys(void) {
    int guard = 256;
    while (guard > 0) {
        long sc = bx_kbd();
        guard = guard - 1;
        if (sc < 0) break;
    }
}

void bx_poll(void) {
    int guard = 256;
    while (guard > 0) {
        long sc = bx_kbd();
        guard = guard - 1;
        int code;
        int press;
        if (sc < 0 || sc > 0xFFFF) break;
        if (sc == 0xE0) {
            long sc2 = -1;
            int spins;
            for (spins = 0; spins < 20000; spins++) {
                sc2 = bx_kbd();
                if (sc2 >= 0) break;
            }
            if (sc2 < 0) continue;
            code = 128 + ((int)sc2 & 0x7F);
            press = (((int)sc2 & 0x80) == 0);
            if (press) {
                bx_held[code] = 1;
                bx_newpress[code] = 1;
            } else {
                bx_held[code] = 0;
            }
            continue;
        }
        code = (int)sc & 0x7F;
        press = (((int)sc & 0x80) == 0);
        if (press) {
            bx_held[code] = 1;
            bx_newpress[code] = 1;
        } else {
            bx_held[code] = 0;
        }
    }
}

int bx_down(long code) {
    if (code < 0 || code >= 256) return 0;
    return bx_held[code] ? 1 : 0;
}

int bx_hit(long code) {
    if (code < 0 || code >= 256) return 0;
    if (bx_newpress[code]) { bx_newpress[code] = 0; return 1; }
    return 0;
}

void bx_flush_hits(void) {
    int i;
    for (i = 0; i < 256; i++) bx_newpress[i] = 0;
}

void bx_clear(int col) {
    memset(bx_fb_buf, col & 15, BX_W * BX_H);
}

void bx_fill(int x0, int y0, int w, int h, int col) {
    int x, y;
    unsigned char c = (unsigned char)(col & 15);
    if (x0 < 0) { w += x0; x0 = 0; }
    if (y0 < 0) { h += y0; y0 = 0; }
    if (x0 + w > BX_W) w = BX_W - x0;
    if (y0 + h > BX_H) h = BX_H - y0;
    for (y = 0; y < h; y++) {
        unsigned char *p = bx_fb_buf + (y0 + y) * BX_W + x0;
        for (x = 0; x < w; x++) p[x] = c;
    }
}

void bx_render_view(int view) {
    int lib;
    unsigned char *libp;
    unsigned char *vp;
    unsigned char *codes;
    unsigned char *attrs;
    int cy, cx, gy;
    int px = bx_cell_px;
    int cw = bx_cells_w;
    int ch = bx_cells_h;
    int gb = bx_glyph_bytes;
    if (view < 0 || view >= bx_nviews) return;
    lib = view / bx_vpl;
    if (lib >= bx_nlibs) lib = bx_nlibs - 1;
    libp = bx_lib_base + (long)lib * bx_lib_bytes;
    vp = bx_view_base + (long)view * bx_view_bytes;
    codes = vp;
    attrs = vp + bx_cell_count;
    for (cy = 0; cy < ch; cy++) {
        for (cx = 0; cx < cw; cx++) {
            int code = (int)*codes;
            int attr = (int)*attrs;
            codes = codes + 1;
            attrs = attrs + 1;
            int col = attr & 15;
            int gi = code;
            unsigned char *gp;
            unsigned char *dp;
            if (attr & BX_ATTR_ALT) gi += 256;
            gp = libp + gi * gb;
            dp = bx_fb_buf + (cy * px) * BX_W + cx * px;
            if (px == 8) {
                for (gy = 0; gy < 8; gy++) {
                    int bits = (int)gp[gy];
                    unsigned char *q = dp + gy * BX_W;
                    if (attr & BX_ATTR_REV) bits = (~bits) & 255;
                    if (col == 0) {
                        q[0] = 0; q[1] = 0; q[2] = 0; q[3] = 0;
                        q[4] = 0; q[5] = 0; q[6] = 0; q[7] = 0;
                    } else {
                        q[0] = (bits & 128) ? (unsigned char)col : 0;
                        q[1] = (bits & 64) ? (unsigned char)col : 0;
                        q[2] = (bits & 32) ? (unsigned char)col : 0;
                        q[3] = (bits & 16) ? (unsigned char)col : 0;
                        q[4] = (bits & 8) ? (unsigned char)col : 0;
                        q[5] = (bits & 4) ? (unsigned char)col : 0;
                        q[6] = (bits & 2) ? (unsigned char)col : 0;
                        q[7] = (bits & 1) ? (unsigned char)col : 0;
                    }
                }
            } else {
                for (gy = 0; gy < 4; gy++) {
                    int byte = (int)gp[gy >> 1];
                    int nib = (gy & 1) ? (byte & 15) : ((byte >> 4) & 15);
                    unsigned char *q = dp + gy * BX_W;
                    if (attr & BX_ATTR_REV) nib = (~nib) & 15;
                    if (col == 0) {
                        q[0] = 0; q[1] = 0; q[2] = 0; q[3] = 0;
                    } else {
                        q[0] = (nib & 8) ? (unsigned char)col : 0;
                        q[1] = (nib & 4) ? (unsigned char)col : 0;
                        q[2] = (nib & 2) ? (unsigned char)col : 0;
                        q[3] = (nib & 1) ? (unsigned char)col : 0;
                    }
                }
            }
        }
    }
}

unsigned char *bx_sprite_pixels(int id, int *pw, int *ph) {
    int i;
    unsigned char *p = bx_spr_base;
    long left = bx_spr_end - bx_spr_base;
    for (i = 0; i < bx_nspr; i++) {
        long bytes;
        int w, h;
        if (left < 4) return 0;
        w = bx_rd16(p);
        h = bx_rd16(p + 2);
        bytes = (long)w * (long)h;
        if (w <= 0 || h <= 0 || bytes > left - 4) return 0;
        if (i == id) {
            if (pw) *pw = w;
            if (ph) *ph = h;
            return p + 4;
        }
        p += 4 + bytes;
        left -= 4 + bytes;
        if (left < 0) return 0;
    }
    return 0;
}

void bx_draw_sprite(int id, int dx, int dy) {
    int w = 0, h = 0;
    unsigned char *pix = bx_sprite_pixels(id, &w, &h);
    int x, y;
    if (!pix) return;
    for (y = 0; y < h; y++) {
        int fy = dy + y;
        if (fy < 0 || fy >= BX_H) continue;
        for (x = 0; x < w; x++) {
            int fx = dx + x;
            unsigned char c;
            if (fx < 0 || fx >= BX_W) continue;
            c = pix[y * w + x];
            if (c != BX_TRANSPARENT) bx_fb_buf[fy * BX_W + fx] = c & 15;
        }
    }
}

void bx_text(int x, int y, char *s, int col) {
    int i;
    if (!s) return;
    for (i = 0; s[i]; i++) {
        int ch = (int)(unsigned char)s[i];
        unsigned char *g;
        int gy;
        if (ch < 32 || ch > 127) ch = 32;
        g = bx_font + (ch - 32) * 8;
        for (gy = 0; gy < 8; gy++) {
            int fy = y + gy;
            int bits = (int)g[gy];
            int gx;
            if (fy < 0 || fy >= BX_H) continue;
            for (gx = 0; gx < 8; gx++) {
                int fx = x + i * 8 + gx;
                if (fx < 0 || fx >= BX_W) continue;
                if (bits & (128 >> gx))
                    bx_fb_buf[fy * BX_W + fx] = (unsigned char)(col & 15);
            }
        }
    }
}

void bx_text_centered(int y, char *s, int col) {
    int n = 0;
    if (!s) return;
    while (s[n]) n++;
    bx_text((BX_W - n * 8) / 2, y, s, col);
}

int bx_parse_int(char *s) {
    int v = 0;
    int neg = 0;
    if (!s) return 0;
    if (*s == '-') { neg = 1; s++; }
    while (*s >= '0' && *s <= '9') {
        v = v * 10 + (*s - '0');
        s++;
    }
    return neg ? -v : v;
}

#endif

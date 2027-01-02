/* bxplay.c - live BX3D map player for the BXM1 text grids (ring 3, ELF).
 *
 * The editor's Run button snapshots the current grid to /saves/bmapN.txt and
 * spawns this program. It validates the same fail-closed map rules as the
 * offline compiler, then plays a real-time textured raycaster over the grid
 * on the 320x200 game buffer (walls, floor, ceiling, coins, exit pad), so a
 * map is playable without waiting for a pre-rendered .bx3d pack.
 *
 *   bxplay [--check] <grid.txt> [autoframes N]
 *
 * Controls: Arrow Up/Down move, Arrow Left/Right turn, Q/Esc quit.
 * Headless `autoframes N` renders N frames, prints a summary and exits 0.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "minios_abi.h"
#include "minios_call.h"
#include "bxfont.h"

#define BP_W MINIOS_DOOM_W
#define BP_H MINIOS_DOOM_H
#define BP_MAX 16
#define BP_FOCAL 240.0f
#define BP_HORIZON 100.0f
#define BP_EYE 0.5f
#define BP_FOV 0.66f
#define BP_SPEED 0.065f
#define BP_TURN 0.085f
#define BP_RADIUS 0.22f
#define BP_COIN_R 0.42f
#define BP_FRAME_MS 33
#define BP_PAL_BYTES (256 * 3)

#ifdef BXPLAY_HOST_TEST
static unsigned char host_fb[BP_W * BP_H];
#define BACKBUF host_fb
#else
#define BACKBUF ((volatile unsigned char *)MINIOS_DOOM_BACKBUF_ADDR)
#endif

static const unsigned char bp_pal16[16][3] = {
    { 0, 0, 0 }, { 40, 44, 52 }, { 86, 92, 104 }, { 140, 148, 160 },
    { 236, 240, 246 }, { 92, 58, 34 }, { 166, 120, 70 }, { 255, 220, 70 },
    { 255, 150, 40 }, { 220, 50, 50 }, { 70, 220, 230 }, { 120, 180, 240 },
    { 190, 225, 255 }, { 40, 140, 150 }, { 60, 190, 80 }, { 24, 100, 48 }
};

#define C_BLACK 0
#define C_DARK 1
#define C_STONE 2
#define C_LIGHT 3
#define C_WHITE 4
#define C_DBROWN 5
#define C_BROWN 6
#define C_YELLOW 7
#define C_ORANGE 8
#define C_RED 9
#define C_CYAN 10
#define C_BLUE 11
#define C_SKY 12
#define C_TEAL 13
#define C_GREEN 14
#define C_DGREEN 15

static char bp_grid[BP_MAX][BP_MAX];
static int bp_w, bp_h;
static int bp_start_x, bp_start_z;
static int bp_exit_x, bp_exit_z;
static int bp_coins_total, bp_coins_left;
static unsigned char bp_coin[BP_MAX][BP_MAX];
static float bp_px, bp_py, bp_ang;
static int bp_won;
static float bp_depth[BP_W];
static long bp_now_ms;
static long bp_tone_until;
static int bp_held[256];
static int bp_hitk[256];
static int bp_e0;

#ifndef BXPLAY_HOST_TEST
static long bp_time(void) { return minios_call1(MINIOS_SYS_TIME, 0); }
static long bp_kbd(void) { return minios_call1(MINIOS_SYS_KBD, 0); }
static long bp_vga(long on) { return minios_call1(MINIOS_SYS_VGA_MODE, on); }
static long bp_kbd_raw(long on) { return minios_call1(MINIOS_SYS_KBD_RAW, on); }
static long bp_zoom(long v) { return minios_call1(MINIOS_SYS_GFX_ZOOM, v); }
static long bp_title(const char *t) { return minios_call1(MINIOS_SYS_GFX_SET_TITLE, t); }
static long bp_palette(const unsigned char *p) { return minios_call1(MINIOS_SYS_PALETTE, p); }
static long bp_present(void) {
    return minios_call2(MINIOS_SYS_GFX_PRESENT, MINIOS_GFX_BUF_GAME, 0);
}
static long bp_pcspk_init(void) { return minios_call1(MINIOS_SYS_PCSPK_INIT, 0); }
static long bp_pcspk_tone(long f) { return minios_call1(MINIOS_SYS_PCSPK_TONE, f); }
static void bp_spin(void) { __asm__ volatile("pause"); }
#else
static long bp_time(void) { return bp_now_ms; }
static long bp_kbd(void) { return -1; }
static long bp_vga(long on) { (void)on; return 0; }
static long bp_kbd_raw(long on) { (void)on; return 0; }
static long bp_zoom(long v) { (void)v; return 0; }
static long bp_title(const char *t) { (void)t; return 0; }
static long bp_palette(const unsigned char *p) { (void)p; return 0; }
static long bp_present(void) { return 0; }
static long bp_pcspk_init(void) { return 0; }
static long bp_pcspk_tone(long f) { (void)f; return 0; }
static void bp_spin(void) {}
#endif

static int bp_wall(char c) { return c == '#' || c == 'B' || c == 'M' || c == ' '; }
static int bp_blocked(char c) {
    return bp_wall(c) || c == '~';
}

static int bp_load(const char *path) {
    FILE *f = fopen(path, "rb");
    char line[256];
    int n = 0, i, x, z;
    if (!f) return -1;
    memset(bp_grid, ' ', sizeof(bp_grid));
    bp_w = 0;
    while (fgets(line, sizeof(line), f)) {
        int len = (int)strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = 0;
        if (len == 0) continue;
        if (n >= BP_MAX || len > BP_MAX) { fclose(f); return -1; }
        if (bp_w == 0) bp_w = len;
        if (len != bp_w) { fclose(f); return -1; }
        for (i = 0; i < len; i++) bp_grid[n][i] = line[i];
        n++;
    }
    fclose(f);
    if (n < 3 || bp_w < 3) return -1;
    bp_h = n;
    bp_start_x = bp_start_z = bp_exit_x = bp_exit_z = -1;
    bp_coins_total = 0;
    for (z = 0; z < bp_h; z++) {
        for (x = 0; x < bp_w; x++) {
            char c = bp_grid[z][x];
            if (c == 'P') {
                if (bp_start_x >= 0) return -1;
                bp_start_x = x; bp_start_z = z;
            } else if (c == 'E') {
                if (bp_exit_x >= 0) return -1;
                bp_exit_x = x; bp_exit_z = z;
            } else if (c == 'C') {
                bp_coin[z][x] = 1;
                bp_coins_total++;
            } else if (!(c == '#' || c == 'B' || c == 'M' || c == '.' ||
                         c == '~')) {
                return -1;
            }
            if ((x == 0 || z == 0 || x == bp_w - 1 || z == bp_h - 1) &&
                !bp_wall(c))
                return -1;
        }
    }
    if (bp_start_x < 0 || bp_exit_x < 0) return -1;
    {
        unsigned char seen[BP_MAX][BP_MAX];
        int qx[BP_MAX * BP_MAX], qz[BP_MAX * BP_MAX], head = 0, tail = 0;
        static const int dx[4] = { 1, -1, 0, 0 };
        static const int dz[4] = { 0, 0, 1, -1 };
        memset(seen, 0, sizeof(seen));
        qx[tail] = bp_start_x; qz[tail] = bp_start_z; tail++;
        seen[bp_start_z][bp_start_x] = 1;
        while (head < tail) {
            int cx = qx[head], cz = qz[head], k;
            head++;
            for (k = 0; k < 4; k++) {
                int nx = cx + dx[k], nz = cz + dz[k];
                if (nx < 0 || nz < 0 || nx >= bp_w || nz >= bp_h) continue;
                if (seen[nz][nx] || bp_blocked(bp_grid[nz][nx])) continue;
                seen[nz][nx] = 1;
                qx[tail] = nx; qz[tail] = nz; tail++;
            }
        }
        if (!seen[bp_exit_z][bp_exit_x]) return -1;
        for (z = 0; z < bp_h; z++)
            for (x = 0; x < bp_w; x++)
                if (bp_grid[z][x] == 'C' && !seen[z][x]) return -1;
    }
    return 0;
}

static int bp_cell_solid(int gx, int gz) {
    if (gx < 0 || gz < 0 || gx >= bp_w || gz >= bp_h) return 1;
    return bp_blocked(bp_grid[gz][gx]);
}

static int bp_free_pos(float x, float y) {
    float r = BP_RADIUS;
    if (bp_cell_solid((int)floorf(x - r), (int)floorf(y - r))) return 0;
    if (bp_cell_solid((int)floorf(x + r), (int)floorf(y - r))) return 0;
    if (bp_cell_solid((int)floorf(x - r), (int)floorf(y + r))) return 0;
    if (bp_cell_solid((int)floorf(x + r), (int)floorf(y + r))) return 0;
    return 1;
}

static void bp_tone_stop(void) {
    bp_tone_until = 0;
    bp_pcspk_tone(0);
}

static void bp_reset(void) {
    int z, x, k;
    bp_tone_stop();
    static const float angs[4] = { -1.5707963f, 0.0f, 1.5707963f, 3.1415926f };
    static const int ox[4] = { 0, 1, 0, -1 };
    static const int oz[4] = { -1, 0, 1, 0 };
    bp_px = (float)bp_start_x + 0.5f;
    bp_py = (float)bp_start_z + 0.5f;
    bp_ang = -1.5707963f;
    for (k = 0; k < 4; k++) {
        if (!bp_cell_solid(bp_start_x + ox[k], bp_start_z + oz[k])) {
            bp_ang = angs[k];
            break;
        }
    }
    bp_won = 0;
    bp_coins_left = bp_coins_total;
    for (z = 0; z < BP_MAX; z++)
        for (x = 0; x < BP_MAX; x++)
            bp_coin[z][x] = (z < bp_h && x < bp_w && bp_grid[z][x] == 'C');
}

static void bp_tone(long freq, long ms) {
    if (freq <= 0) {
        bp_pcspk_tone(0);
        bp_tone_until = 0;
        return;
    }
    bp_pcspk_tone(freq);
    bp_tone_until = bp_now_ms + ms;
}

static void bp_tone_poll(void) {
    if (bp_tone_until > 0 && bp_now_ms >= bp_tone_until) {
        bp_pcspk_tone(0);
        bp_tone_until = 0;
    }
}

static void bp_set_palette(void) {
    unsigned char pal[BP_PAL_BYTES];
    int i;
    memset(pal, 0, sizeof(pal));
    for (i = 0; i < 16; i++) {
        pal[i * 3 + 0] = bp_pal16[i][0];
        pal[i * 3 + 1] = bp_pal16[i][1];
        pal[i * 3 + 2] = bp_pal16[i][2];
    }
    bp_palette(pal);
}

static void bp_text(int x, int y, const char *s, int col) {
    int i, gy, gx;
    for (i = 0; s[i]; i++) {
        int ch = (unsigned char)s[i];
        unsigned char *g;
        if (ch < 32 || ch > 127) ch = 32;
        g = bx_font + (ch - 32) * 8;
        for (gy = 0; gy < 8; gy++) {
            int bits = g[gy];
            int fy = y + gy;
            if (fy < 0 || fy >= BP_H) continue;
            for (gx = 0; gx < 8; gx++) {
                int fx = x + i * 8 + gx;
                if (fx < 0 || fx >= BP_W) continue;
                if (bits & (128 >> gx)) BACKBUF[fy * BP_W + fx] = (unsigned char)col;
            }
        }
    }
}

static void bp_fill(int x0, int y0, int w, int h, int col) {
    int x, y;
    for (y = y0; y < y0 + h; y++) {
        if (y < 0 || y >= BP_H) continue;
        for (x = x0; x < x0 + w; x++) {
            if (x < 0 || x >= BP_W) continue;
            BACKBUF[y * BP_W + x] = (unsigned char)col;
        }
    }
}

static int bp_cell_char_at(float wx, float wy) {
    int cx = (int)floorf(wx), cz = (int)floorf(wy);
    if (cx < 0 || cz < 0 || cx >= bp_w || cz >= bp_h) return '#';
    return bp_grid[cz][cx];
}

static void bp_draw_scene(void) {
    float dirx = cosf(bp_ang), diry = sinf(bp_ang);
    float planex = -diry * BP_FOV, planey = dirx * BP_FOV;
    int x, y;
    for (y = 0; y < BP_H; y++) {
        int is_ceil = y < (int)BP_HORIZON;
        float dy = (float)y + 0.5f - BP_HORIZON;
        float rowdist;
        if (fabsf(dy) < 0.35f) dy = dy < 0 ? -0.35f : 0.35f;
        rowdist = (BP_FOCAL * BP_EYE) / fabsf(dy);
        for (x = 0; x < BP_W; x++) {
            float cam = 2.0f * (float)x / (float)BP_W - 1.0f;
            float wx = bp_px + (dirx + planex * cam) * rowdist;
            float wy = bp_py + (diry + planey * cam) * rowdist;
            int cxi = (int)floorf(wx), czi = (int)floorf(wy);
            int col;
            float fog = (rowdist - 3.0f) / 13.0f;
            if (fog < 0) fog = 0;
            if (fog > 0.82f) fog = 0.82f;
            if (is_ceil) {
                int p = ((cxi + czi) & 1);
                col = p ? C_DARK : C_STONE;
                if (fog > 0.45f) col = C_DARK;
            } else {
                int p = ((cxi + czi + (((cxi >> 1) ^ (czi >> 1)) & 1)) & 1);
                col = p ? C_STONE : C_LIGHT;
                if (fog > 0.55f) col = C_STONE;
                if (fog > 0.78f) col = C_DARK;
                if (cxi >= 0 && czi >= 0 && cxi < bp_w && czi < bp_h) {
                    char c = bp_grid[czi][cxi];
                    if (c == 'E') col = C_GREEN;
                    else if (c == 'C') col = C_TEAL;
                    else if (c == '~') col = C_BLUE;
                }
            }
            BACKBUF[y * BP_W + x] = (unsigned char)col;
        }
    }
    for (x = 0; x < BP_W; x++) {
        float cam = 2.0f * (float)x / (float)BP_W - 1.0f;
        float rdx = dirx + planex * cam, rdy = diry + planey * cam;
        int mapx = (int)floorf(bp_px), mapz = (int)floorf(bp_py);
        float ddx = fabsf(rdx) < 1e-6f ? 1e6f : fabsf(1.0f / rdx);
        float ddy = fabsf(rdy) < 1e-6f ? 1e6f : fabsf(1.0f / rdy);
        float sdx, sdy, dist;
        int stepx, stepy, side = 0, hit = 0, guard = 0, style = 1;
        int line_h, y0, y1;
        if (rdx < 0) { stepx = -1; sdx = (bp_px - mapx) * ddx; }
        else { stepx = 1; sdx = ((float)mapx + 1.0f - bp_px) * ddx; }
        if (rdy < 0) { stepy = -1; sdy = (bp_py - mapz) * ddy; }
        else { stepy = 1; sdy = ((float)mapz + 1.0f - bp_py) * ddy; }
        while (!hit && guard++ < 128) {
            if (sdx < sdy) { sdx += ddx; mapx += stepx; side = 0; }
            else { sdy += ddy; mapz += stepy; side = 1; }
            if (mapx < 0 || mapz < 0 || mapx >= bp_w || mapz >= bp_h) {
                hit = 1; style = 1;
            } else {
                char c = bp_grid[mapz][mapx];
                if (bp_wall(c)) {
                    hit = 1;
                    style = (c == 'B') ? 2 : (c == 'M') ? 3 : 1;
                }
            }
        }
        dist = (side == 0) ? sdx - ddx : sdy - ddy;
        if (dist < 0.05f) dist = 0.05f;
        bp_depth[x] = dist;
        line_h = (int)(BP_FOCAL / dist);
        y0 = (int)(BP_HORIZON - (float)line_h * 0.5f);
        y1 = y0 + line_h;
        {
            float hitpos = (side == 0) ? (bp_py + rdy * dist)
                                       : (bp_px + rdx * dist);
            float u = hitpos - floorf(hitpos);
            float fog = (dist - 3.0f) / 13.0f;
            if (fog < 0) fog = 0;
            if (fog > 0.82f) fog = 0.82f;
            for (y = (y0 < 0 ? 0 : y0); y < y1 && y < BP_H; y++) {
                float v = ((float)y + 0.5f - (float)y0) / (float)line_h;
                int col;
                if (style == 2) {
                    int row = (int)(v * 8.0f);
                    float uu = u * 4.0f + ((row & 1) ? 0.5f : 0.0f);
                    int cid = (int)uu;
                    int mortar = ((uu - cid) < 0.12f) || ((v * 8.0f - row) < 0.14f);
                    col = mortar ? C_DARK : ((side == 0) ? C_BROWN : C_DBROWN);
                } else if (style == 3) {
                    int row = (int)(v * 6.0f);
                    float uu = u * 6.0f;
                    int cid = (int)uu;
                    int seam = ((uu - cid) < 0.08f) || ((v * 6.0f - row) < 0.08f);
                    int riv = fabsf((uu - cid) - 0.5f) < 0.16f &&
                              fabsf((v * 6.0f - row) - 0.5f) < 0.2f;
                    col = riv ? C_WHITE : (seam ? C_DARK : (side == 0 ? C_TEAL : C_STONE));
                } else {
                    int row = (int)(v * 7.0f);
                    float uu = u * 3.0f + ((row & 1) ? 0.5f : 0.0f);
                    int cid = (int)uu;
                    int seam = ((uu - cid) < 0.06f) || ((v * 7.0f - row) < 0.08f);
                    int grain = (((int)(uu * 4.0f) * 13 + row * 7) & 3) == 0;
                    col = seam ? C_DARK : (side == 0 ? (grain ? C_LIGHT : C_STONE)
                                                      : (grain ? C_STONE : C_DARK));
                }
                if (fog > 0.35f && ((x + y) & 3) == 0) col = C_DARK;
                BACKBUF[y * BP_W + x] = (unsigned char)col;
            }
        }
    }
    {
        int z, cx;
        for (z = 0; z < bp_h; z++) {
            for (cx = 0; cx < bp_w; cx++) {
                if (!bp_coin[z][cx] && !(cx == bp_exit_x && z == bp_exit_z))
                    continue;
                {
                    float ox = (float)cx + 0.5f - bp_px;
                    float oy = (float)z + 0.5f - bp_py;
                    float f = ox * dirx + oy * diry;
                    float r = -ox * diry + oy * dirx;
                    float sx, sy, scale;
                    int sw, sh, px, py, dx, dy, rad;
                    if (f < 0.25f) continue;
                    sx = BP_W * 0.5f + BP_FOCAL * r / f;
                    sy = BP_HORIZON - BP_FOCAL * (0.18f) / f;
                    scale = BP_FOCAL / f;
                    if (bp_coin[z][cx]) {
                        rad = (int)(0.16f * scale);
                        if (rad < 2) rad = 2;
                        if (rad > 24) rad = 24;
                        sw = rad * 2; sh = rad * 3;
                    } else {
                        rad = (int)(0.22f * scale);
                        if (rad < 3) rad = 3;
                        if (rad > 30) rad = 30;
                        sw = rad * 2; sh = rad * 3;
                    }
                    for (dy = 0; dy < sh; dy++) {
                        for (dx = 0; dx < sw; dx++) {
                            int px2 = (int)sx - sw / 2 + dx;
                            int py2 = (int)sy - sh / 2 + dy;
                            int span = bp_coin[z][cx] ? rad : rad;
                            int relx = px2 - ((int)sx - sw / 2);
                            int rely = py2 - ((int)sy - sh / 2);
                            int col = -1;
                            if (px2 < 0 || py2 < 0 || px2 >= BP_W || py2 >= BP_H)
                                continue;
                            if (f >= bp_depth[px2]) continue;
                            if (bp_coin[z][cx]) {
                                float u = (float)(relx - rad) / (float)span;
                                float v = (float)(rely - sh / 2) / (float)span;
                                float rr = u * u + v * v;
                                if (rr < 1.0f) {
                                    if (rr > 0.72f) col = C_ORANGE;
                                    else if (rr < 0.22f) col = C_RED;
                                    else col = C_YELLOW;
                                }
                            } else {
                                float u = (float)(relx - rad) / (float)span;
                                float v = (float)(rely - sh / 2) / (float)span;
                                if (fabsf(u) + fabsf(v) < 1.0f) {
                                    if (fabsf(u) + fabsf(v) < 0.55f) col = C_YELLOW;
                                    else col = C_CYAN;
                                }
                            }
                            if (col >= 0) BACKBUF[py2 * BP_W + px2] = (unsigned char)col;
                            (void)px; (void)py;
                        }
                    }
                }
            }
        }
    }
}

static void bp_hud(void) {
    char buf[32];
    bp_fill(0, 0, BP_W, 16, C_BLACK);
    bp_fill(0, 16, BP_W, 1, C_STONE);
    bp_text(6, 4, "COINS", C_YELLOW);
    snprintf(buf, sizeof(buf), "%d/%d", bp_coins_total - bp_coins_left, bp_coins_total);
    bp_text(52, 4, buf, C_WHITE);
    bp_text(80, 4, "ARROWS MOVE/TURN  Q/ESC QUIT", C_LIGHT);
    if (bp_won) {
        bp_fill(24, 64, BP_W - 48, 68, C_BLACK);
        bp_fill(24, 64, BP_W - 48, 1, C_YELLOW);
        bp_fill(24, 131, BP_W - 48, 1, C_YELLOW);
        bp_fill(24, 64, 1, 68, C_YELLOW);
        bp_fill(BP_W - 25, 64, 1, 68, C_YELLOW);
        bp_text(72, 78, "MAP COMPLETE!", C_YELLOW);
        bp_text(64, 100, "ENTER REPLAY  Q EXIT", C_WHITE);
    }
}

static void bp_input(void) {
    int guard = 256;
    while (guard-- > 0) {
        long sc = bp_kbd();
        int code, press;
        if (sc < 0 || sc > 0xFF) break;
        if (sc == 0xE0) { bp_e0 = 1; continue; }
        if (bp_e0) {
            code = 128 + ((int)sc & 0x7F);
            bp_e0 = 0;
        } else {
            code = (int)sc & 0x7F;
        }
        press = (((int)sc & 0x80) == 0);
        if (press) {
            bp_held[code] = 1;
            bp_hitk[code] = 1;
        } else {
            bp_held[code] = 0;
        }
    }
}

static int bp_down(int code) { return code >= 0 && code < 256 && bp_held[code]; }
static int bp_hit(int code) {
    if (code < 0 || code >= 256) return 0;
    if (bp_hitk[code]) { bp_hitk[code] = 0; return 1; }
    return 0;
}

static int bp_step_frame(void) {
    int z, x;
    float move = 0.0f, turn = 0.0f, strafe = 0.0f;
    bp_input();
    if (bp_hit(0x10) || bp_hit(0x01)) return 1;
    if (bp_won) {
        if (bp_hit(0x1C) || bp_hit(0x39)) bp_reset();
    } else {
        if (bp_down(128 + 0x48)) move += BP_SPEED;
        if (bp_down(128 + 0x50)) move -= BP_SPEED;
        if (bp_down(128 + 0x4B)) turn -= BP_TURN;
        if (bp_down(128 + 0x4D)) turn += BP_TURN;
        if (bp_down(128 + 0x36)) strafe -= BP_SPEED;
        if (bp_down(128 + 0x1D)) strafe += BP_SPEED;
        bp_ang += turn;
        if (move != 0.0f) {
            float nx = bp_px + cosf(bp_ang) * move;
            float ny = bp_py + sinf(bp_ang) * move;
            if (bp_free_pos(nx, bp_py)) bp_px = nx;
            if (bp_free_pos(bp_px, ny)) bp_py = ny;
        }
        if (strafe != 0.0f) {
            float nx = bp_px - sinf(bp_ang) * strafe;
            float ny = bp_py + cosf(bp_ang) * strafe;
            if (bp_free_pos(nx, bp_py)) bp_px = nx;
            if (bp_free_pos(bp_px, ny)) bp_py = ny;
        }
        if (bp_px < 0 || bp_py < 0 || bp_px >= bp_w || bp_py >= bp_h)
            bp_reset();
        for (z = 0; z < bp_h; z++)
            for (x = 0; x < bp_w; x++)
                if (bp_coin[z][x] &&
                    hypotf(bp_px - ((float)x + 0.5f), bp_py - ((float)z + 0.5f)) < BP_COIN_R) {
                    bp_coin[z][x] = 0;
                    bp_coins_left--;
                    bp_tone(660, 55);
                }
        if ((int)floorf(bp_px) == bp_exit_x && (int)floorf(bp_py) == bp_exit_z) {
            bp_won = 1;
            bp_tone(880, 90);
        }
        if (bp_coins_left == 0 && !bp_won) bp_tone(740, 60);
    }
    bp_tone_poll();
    bp_draw_scene();
    bp_hud();
    bp_present();
    return 0;
}

static int bp_check_only(const char *path) {
    if (bp_load(path) != 0) {
        printf("bxplay: %s invalid\n", path);
        return 1;
    }
    printf("bxplay: %s ok %dx%d coins=%d\n", path, bp_w, bp_h, bp_coins_total);
    return 0;
}

int main(int argc, char **argv) {
    const char *path = 0;
    int autoframes = 0, frames = 0, i, check = 0;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--check") == 0) check = 1;
        else if (strcmp(argv[i], "autoframes") == 0 && i + 1 < argc)
            autoframes = atoi(argv[++i]);
        else if (!path) path = argv[i];
    }
    if (!path) {
        printf("usage: bxplay [--check] <grid.txt> [autoframes N]\n");
        return 2;
    }
    if (bp_load(path) != 0) {
        printf("bxplay: %s invalid\n", path);
        return 1;
    }
    if (check) return bp_check_only(path);
    bp_reset();
    bp_fill(0, 0, BP_W, BP_H, C_BLACK);
    bp_draw_scene();
    bp_hud();
#ifdef BXPLAY_HOST_TEST
    if (autoframes > 0) {
        for (i = 0; i < autoframes; i++) {
            bp_now_ms += BP_FRAME_MS;
            if (bp_step_frame()) break;
            frames++;
        }
        printf("bxplay: frames %d coins %d won %d\n", frames,
               bp_coins_total - bp_coins_left, bp_won);
        return 0;
    }
#endif
#ifndef BXPLAY_HOST_TEST
    bp_vga(1);
    bp_kbd_raw(1);
    bp_zoom(MINIOS_GFX_ZOOM_FULLSCREEN);
    bp_title("BX3D Map Run");
    bp_set_palette();
    bp_pcspk_init();
    bp_pcspk_tone(0);
#endif
    bp_reset();
    for (;;) {
        if (bp_step_frame()) break;
        frames++;
        if (autoframes > 0 && frames >= autoframes) break;
#ifndef BXPLAY_HOST_TEST
        {
            long target = bp_now_ms + BP_FRAME_MS;
            for (;;) {
                bp_now_ms = bp_time();
                if (bp_now_ms >= target) break;
                bp_spin();
            }
        }
#endif
    }
#ifndef BXPLAY_HOST_TEST
    bp_pcspk_tone(0);
    bp_zoom(MINIOS_GFX_ZOOM_WINDOWED);
    bp_kbd_raw(0);
    bp_vga(0);
#endif
    printf("bxplay: frames %d coins %d won %d\n", frames,
           bp_coins_total - bp_coins_left, bp_won);
    return 0;
}

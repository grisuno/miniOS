/** bx3dedit.c - BX3D tile-map editor for MiniOS.
 *
 * The DoomEdit-style ring-3 Nuklear authoring tool for the BX3D engine's
 * BXM1 tile maps. It paints the grid legend consumed by
 * tools/bx3d_tilegen.py (`#` stone, `B` brick, `M` metal, `.` floor, `~`
 * hazard, `P` player start, `E` exit pad, `C` coin), validates the same
 * fail-closed rules as the compiler, shows a live first-person DDA preview,
 * and saves/loads `/saves/bmap<N>.txt`. The offline renderer turns a saved
 * grid into the pre-rendered `.bx3d` pack played by `bxexplore.cvm`.
 *
 *     bx3dedit                       -> GUI editor
 *     bx3dedit --demo <out.txt>      -> write a fixed demo grid
 *     bx3dedit --preset <name|N> out -> write a bundled preset grid
 *     bx3dedit --random [seed] out   -> write a connected random grid
 *     bx3dedit --check <grid.txt>    -> validate a grid file
 *     bx3dedit --export <in> <out>   -> validate and copy a grid file
 *     bx3dedit --selftest            -> one UI frame plus editor checks
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "minios_abi.h"
#include "minios_call.h"

#include "nuklear.h"
#include "nuklear_minios.h"
#include "nuklear_theme.h"

#define BMAP_MAX 9
#define BMAP_DEF_W 7
#define BMAP_DEF_H 7
#define BMAP_CELL_PX 26
#define BMAP_CANVAS_W (BMAP_MAX * BMAP_CELL_PX + 8)
#define BMAP_PANEL_MIN_H 286
#define BMAP_PREV_W 360
#define BMAP_PREV_H 140
#define BMAP_UI_MEMORY (2 * 1024 * 1024)
#define BMAP_FNAME_MAX 64
#define BMAP_STATUS_MAX 160
#define BMAP_SLOTS 4
#define BMAP_PRESET_COUNT 4
#define BMAP_HISTORY 16
#define BMAP_FRAME_MS 8
#define BMAP_TURN_STEP 0.26f
#define BMAP_MOVE_STEP 0.45f
#define BMAP_FOV_PLANE 0.73f
#define BMAP_SAVE_TXT "/saves/bmap%d.txt"
#define BMAP_TOOL_PLAY "/bxplay.elf"
#define BMAP_TITLE "BX3D Map Editor"
#define BMAP_TOOL_PAINT 0
#define BMAP_TOOL_LINE 1
#define BMAP_TOOL_RECT 2
#define BMAP_TOOL_FILL 3

enum {
    BMAP_STONE = '#',
    BMAP_BRICK = 'B',
    BMAP_METAL = 'M',
    BMAP_FLOOR = '.',
    BMAP_HAZARD = '~',
    BMAP_START = 'P',
    BMAP_EXIT = 'E',
    BMAP_COIN = 'C'
};

static const int bmap_brush_kinds[] = {
    '#', '.', 'B', 'M', '~', 'P', 'E', 'C'
};
static const char *bmap_brush_labels[] = {
    "Stone #", "Floor .", "Brick B", "Metal M",
    "Water ~", "Start P", "Exit E", "Coin C"
};
#define BMAP_BRUSH_COUNT (sizeof(bmap_brush_kinds) / sizeof(bmap_brush_kinds[0]))
static int bmap_brush_sel = 0;

static const char *bmap_preset_names[BMAP_PRESET_COUNT] = {
    "Stone Halls", "Crossroads", "Vault Run", "Metal Maze"
};
static const char *bmap_presets[BMAP_PRESET_COUNT][BMAP_MAX] = {
    {"#######", "#P....#", "#.###.#", "#.#C#.#", "#.#.#.#", "#C..E.#",
     "#######", 0, 0},
    {"#######", "#..#..#", "#..C..#", "#.###.#", "#..C..#", "#P#.#E#",
     "#######", 0, 0},
    {"#######", "#P..B.#", "#.#.#.#", "#.#C#.#", "#.#...#", "#...#E#",
     "#######", 0, 0},
    {"######", "#P..M#", "#.#..#", "#..C.#", "#.#..#", "#E..M#",
     "######", 0, 0}
};

static char bmap_grid[BMAP_MAX][BMAP_MAX];
static int bmap_w = BMAP_DEF_W;
static int bmap_h = BMAP_DEF_H;
static int bmap_brush = BMAP_STONE;
static int bmap_slot = 0;
static int bmap_preset_sel = 0;
static int bmap_tool = BMAP_TOOL_PAINT;
static int bmap_anchor_active = 0;
static int bmap_anchor_r = 0;
static int bmap_anchor_c = 0;
static int bmap_show_grid = 1;
static int bmap_show_unreach = 0;
static int bmap_quit = 0;
static int bmap_ctrl_held = 0;
static int bmap_undo_requested = 0;
static int bmap_redo_requested = 0;
static int bmap_save_requested = 0;
static int bmap_run_requested = 0;
static char bmap_status[BMAP_STATUS_MAX];
static float bmap_angle = 0.0f;
static float bmap_px = 1.5f;
static float bmap_py = 1.5f;
static unsigned bmap_rng = 0x12345678u;
static char bmap_ui_memory[BMAP_UI_MEMORY] NK_MINIOS_MEMORY;
static char bmap_undo_g[BMAP_HISTORY][BMAP_MAX][BMAP_MAX];
static int bmap_undo_w[BMAP_HISTORY];
static int bmap_undo_h[BMAP_HISTORY];
static int bmap_undo_top = 0;
static char bmap_redo_g[BMAP_HISTORY][BMAP_MAX][BMAP_MAX];
static int bmap_redo_w[BMAP_HISTORY];
static int bmap_redo_h[BMAP_HISTORY];
static int bmap_redo_top = 0;

static int bmap_walkable(int cell);
static int bmap_validate(char *msg, int max);
static void bmap_recenter(void);
static void bmap_new(void);
static void bmap_validate_status(void);

/** Brush metadata and single-cell paint keeping the one-P/one-E rule. */
static void bmap_apply_cell(int r, int c, int brush) {
    int rr, cc;
    if (r < 0 || c < 0 || r >= bmap_h || c >= bmap_w)
        return;
    if (brush == BMAP_START || brush == BMAP_EXIT) {
        for (rr = 0; rr < bmap_h; rr++)
            for (cc = 0; cc < bmap_w; cc++)
                if (bmap_grid[rr][cc] == brush)
                    bmap_grid[rr][cc] = BMAP_FLOOR;
    }
    bmap_grid[r][c] = (char)brush;
    if (brush == BMAP_START) {
        bmap_px = (float)c + 0.5f;
        bmap_py = (float)r + 0.5f;
    }
}

static void bmap_push_history(void) {
    int i;
    if (bmap_undo_top >= BMAP_HISTORY) {
        for (i = 0; i < BMAP_HISTORY - 1; i++) {
            bmap_undo_w[i] = bmap_undo_w[i + 1];
            bmap_undo_h[i] = bmap_undo_h[i + 1];
            memcpy(bmap_undo_g[i], bmap_undo_g[i + 1], sizeof(bmap_undo_g[i]));
        }
        bmap_undo_top = BMAP_HISTORY - 1;
    }
    bmap_undo_w[bmap_undo_top] = bmap_w;
    bmap_undo_h[bmap_undo_top] = bmap_h;
    memcpy(bmap_undo_g[bmap_undo_top], bmap_grid, sizeof(bmap_grid));
    bmap_undo_top++;
    bmap_redo_top = 0;
}

static int bmap_undo(void) {
    if (bmap_undo_top <= 0)
        return -1;
    if (bmap_redo_top < BMAP_HISTORY) {
        bmap_redo_w[bmap_redo_top] = bmap_w;
        bmap_redo_h[bmap_redo_top] = bmap_h;
        memcpy(bmap_redo_g[bmap_redo_top], bmap_grid, sizeof(bmap_grid));
        bmap_redo_top++;
    }
    bmap_undo_top--;
    bmap_w = bmap_undo_w[bmap_undo_top];
    bmap_h = bmap_undo_h[bmap_undo_top];
    memcpy(bmap_grid, bmap_undo_g[bmap_undo_top], sizeof(bmap_grid));
    bmap_anchor_active = 0;
    bmap_recenter();
    return 0;
}

static int bmap_redo(void) {
    if (bmap_redo_top <= 0)
        return -1;
    if (bmap_undo_top < BMAP_HISTORY) {
        bmap_undo_w[bmap_undo_top] = bmap_w;
        bmap_undo_h[bmap_undo_top] = bmap_h;
        memcpy(bmap_undo_g[bmap_undo_top], bmap_grid, sizeof(bmap_grid));
        bmap_undo_top++;
    }
    bmap_redo_top--;
    bmap_w = bmap_redo_w[bmap_redo_top];
    bmap_h = bmap_redo_h[bmap_redo_top];
    memcpy(bmap_grid, bmap_redo_g[bmap_redo_top], sizeof(bmap_grid));
    bmap_anchor_active = 0;
    bmap_recenter();
    return 0;
}

/** Flood fill over the connected same-character region. */
static void bmap_flood_fill(int sr, int sc, int new_cell) {
    static int stack_r[BMAP_MAX * BMAP_MAX];
    static int stack_c[BMAP_MAX * BMAP_MAX];
    static const int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int old_cell, top = 0, k;
    if (sr < 0 || sc < 0 || sr >= bmap_h || sc >= bmap_w)
        return;
    old_cell = bmap_grid[sr][sc];
    if (old_cell == new_cell)
        return;
    if (new_cell == BMAP_START || new_cell == BMAP_EXIT)
        return;
    if (old_cell == BMAP_START || old_cell == BMAP_EXIT)
        return;
    stack_r[top] = sr;
    stack_c[top] = sc;
    top++;
    bmap_grid[sr][sc] = (char)new_cell;
    while (top > 0) {
        int r, c;
        top--;
        r = stack_r[top];
        c = stack_c[top];
        for (k = 0; k < 4; k++) {
            int nr = r + dirs[k][0], nc = c + dirs[k][1];
            if (nr < 0 || nc < 0 || nr >= bmap_h || nc >= bmap_w)
                continue;
            if (bmap_grid[nr][nc] != old_cell)
                continue;
            bmap_grid[nr][nc] = (char)new_cell;
            stack_r[top] = nr;
            stack_c[top] = nc;
            top++;
        }
    }
}

static void bmap_draw_line(int r0, int c0, int r1, int c1, int cell) {
    int dr = r1 > r0 ? r1 - r0 : r0 - r1;
    int dc = c1 > c0 ? c1 - c0 : c0 - c1;
    int sr = r0 < r1 ? 1 : -1, sc = c0 < c1 ? 1 : -1;
    int err = (dr > dc ? dr : -dc) / 2, e2;
    if (cell == BMAP_START || cell == BMAP_EXIT)
        return;
    for (;;) {
        if (r0 >= 0 && r0 < bmap_h && c0 >= 0 && c0 < bmap_w &&
            bmap_grid[r0][c0] != BMAP_START && bmap_grid[r0][c0] != BMAP_EXIT)
            bmap_grid[r0][c0] = (char)cell;
        if (r0 == r1 && c0 == c1)
            break;
        e2 = err;
        if (e2 > -dr) {
            err -= dc;
            r0 += sr;
        }
        if (e2 < dc) {
            err += dr;
            c0 += sc;
        }
    }
}

static void bmap_draw_rect(int r0, int c0, int r1, int c1, int cell) {
    int r, c, rt = r0 < r1 ? r0 : r1, rb = r0 < r1 ? r1 : r0;
    int cl = c0 < c1 ? c0 : c1, cr = c0 < c1 ? c1 : c0;
    if (cell == BMAP_START || cell == BMAP_EXIT)
        return;
    for (c = cl; c <= cr; c++) {
        if (rt >= 0 && rt < bmap_h && c >= 0 && c < bmap_w &&
            bmap_grid[rt][c] != BMAP_START && bmap_grid[rt][c] != BMAP_EXIT)
            bmap_grid[rt][c] = (char)cell;
        if (rb >= 0 && rb < bmap_h && c >= 0 && c < bmap_w &&
            bmap_grid[rb][c] != BMAP_START && bmap_grid[rb][c] != BMAP_EXIT)
            bmap_grid[rb][c] = (char)cell;
    }
    for (r = rt; r <= rb; r++) {
        if (r >= 0 && r < bmap_h && cl >= 0 && cl < bmap_w &&
            bmap_grid[r][cl] != BMAP_START && bmap_grid[r][cl] != BMAP_EXIT)
            bmap_grid[r][cl] = (char)cell;
        if (r >= 0 && r < bmap_h && cr >= 0 && cr < bmap_w &&
            bmap_grid[r][cr] != BMAP_START && bmap_grid[r][cr] != BMAP_EXIT)
            bmap_grid[r][cr] = (char)cell;
    }
}

static int bmap_walkable(int cell) {
    return cell != BMAP_STONE && cell != BMAP_BRICK && cell != BMAP_METAL &&
           cell != BMAP_HAZARD && cell != ' ';
}

/** BFS reachability from the single P start. */
static void bmap_reach_map(int seen[BMAP_MAX][BMAP_MAX]) {
    static const int dirs[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    static int stack_r[BMAP_MAX * BMAP_MAX];
    static int stack_c[BMAP_MAX * BMAP_MAX];
    int r, c, top = 0, sr = -1, sc = -1, k;
    for (r = 0; r < bmap_h; r++)
        for (c = 0; c < bmap_w; c++) {
            seen[r][c] = 0;
            if (bmap_grid[r][c] == BMAP_START) {
                sr = r;
                sc = c;
            }
        }
    if (sr < 0)
        return;
    seen[sr][sc] = 1;
    stack_r[top] = sr;
    stack_c[top] = sc;
    top++;
    while (top > 0) {
        int cr, cc;
        top--;
        cr = stack_r[top];
        cc = stack_c[top];
        for (k = 0; k < 4; k++) {
            int nr = cr + dirs[k][0], nc = cc + dirs[k][1];
            if (nr < 0 || nc < 0 || nr >= bmap_h || nc >= bmap_w)
                continue;
            if (seen[nr][nc] || !bmap_walkable(bmap_grid[nr][nc]))
                continue;
            seen[nr][nc] = 1;
            stack_r[top] = nr;
            stack_c[top] = nc;
            top++;
        }
    }
}

static int bmap_validate(char *msg, int max) {
    int r, c, players = 0, exits = 0, coins = 0;
    int seen[BMAP_MAX][BMAP_MAX];
    int sr = -1, sc = -1, er = -1, ec = -1;
    if (bmap_w < 3 || bmap_h < 3 || bmap_w > BMAP_MAX || bmap_h > BMAP_MAX) {
        snprintf(msg, (size_t)max, "grid must be 3x3..9x9");
        return -1;
    }
    for (r = 0; r < bmap_h; r++)
        for (c = 0; c < bmap_w; c++) {
            char ch = bmap_grid[r][c];
            if (ch == BMAP_START) { players++; sr = r; sc = c; }
            else if (ch == BMAP_EXIT) { exits++; er = r; ec = c; }
            else if (ch == BMAP_COIN) coins++;
            else if (ch != BMAP_STONE && ch != BMAP_BRICK &&
                     ch != BMAP_METAL && ch != BMAP_FLOOR &&
                     ch != BMAP_HAZARD && ch != ' ') {
                snprintf(msg, (size_t)max, "bad tile at %d,%d", c, r);
                return -1;
            }
        }
    if (players != 1) {
        snprintf(msg, (size_t)max, "need exactly one P start");
        return -1;
    }
    if (exits != 1) {
        snprintf(msg, (size_t)max, "need exactly one E exit");
        return -1;
    }
    bmap_reach_map(seen);
    if (er < 0 || !seen[er][ec]) {
        snprintf(msg, (size_t)max, "exit unreachable from start");
        return -1;
    }
    for (r = 0; r < bmap_h; r++)
        for (c = 0; c < bmap_w; c++) {
            if (bmap_grid[r][c] == BMAP_COIN && !seen[r][c]) {
                snprintf(msg, (size_t)max, "coin at %d,%d unreachable", c, r);
                return -1;
            }
            if ((r == 0 || r == bmap_h - 1 || c == 0 || c == bmap_w - 1) &&
                bmap_grid[r][c] != BMAP_STONE && bmap_grid[r][c] != BMAP_BRICK &&
                bmap_grid[r][c] != BMAP_METAL) {
                snprintf(msg, (size_t)max, "perimeter must be closed walls");
                return -1;
            }
        }
    snprintf(msg, (size_t)max, "ok: %dx%d %d coins", bmap_w, bmap_h, coins);
    return 0;
}

static void bmap_recenter(void) {
    int r, c;
    for (r = 0; r < bmap_h; r++)
        for (c = 0; c < bmap_w; c++)
            if (bmap_grid[r][c] == BMAP_START) {
                bmap_px = (float)c + 0.5f;
                bmap_py = (float)r + 0.5f;
                return;
            }
}

static int bmap_load_preset(int idx) {
    int r, c, n = 0;
    if (idx < 0 || idx >= BMAP_PRESET_COUNT)
        return -1;
    while (n < BMAP_MAX && bmap_presets[idx][n]) n++;
    bmap_h = n;
    bmap_w = 0;
    for (r = 0; r < BMAP_MAX; r++)
        for (c = 0; c < BMAP_MAX; c++)
            bmap_grid[r][c] = ' ';
    for (r = 0; r < bmap_h; r++) {
        int len = (int)strlen(bmap_presets[idx][r]);
        if (len > bmap_w) bmap_w = len;
        for (c = 0; c < len && c < BMAP_MAX; c++)
            bmap_grid[r][c] = bmap_presets[idx][r][c];
    }
    bmap_recenter();
    bmap_angle = 0.0f;
    return 0;
}

static void bmap_new(void) {
    bmap_load_preset(0);
    bmap_undo_top = 0;
    bmap_redo_top = 0;
    bmap_tool = BMAP_TOOL_PAINT;
    bmap_anchor_active = 0;
    bmap_validate_status();
}

static void bmap_demo(void) {
    static const char *demo[BMAP_MAX] = {
        "#######", "#P....#", "#.###.#", "#.#C#.#", "#.#...#", "#C..E.#",
        "#######", 0, 0
    };
    int r, c, n = 0;
    while (n < BMAP_MAX && demo[n]) n++;
    bmap_h = n;
    bmap_w = 7;
    for (r = 0; r < BMAP_MAX; r++)
        for (c = 0; c < BMAP_MAX; c++)
            bmap_grid[r][c] = ' ';
    for (r = 0; r < bmap_h; r++)
        for (c = 0; c < bmap_w; c++)
            bmap_grid[r][c] = demo[r][c];
    bmap_recenter();
}

static int bmap_save_txt(const char *path) {
    FILE *fp = fopen(path, "wb");
    int r, c;
    if (!fp)
        return -1;
    for (r = 0; r < bmap_h; r++) {
        for (c = 0; c < bmap_w; c++)
            if (fputc(bmap_grid[r][c], fp) == EOF) {
                fclose(fp);
                return -1;
            }
        if (fputc('\n', fp) == EOF) {
            fclose(fp);
            return -1;
        }
    }
    fclose(fp);
    return 0;
}

static int bmap_load_txt(const char *path) {
    FILE *fp = fopen(path, "rb");
    char line[BMAP_MAX + 2];
    int rows = 0, r, c, w = 0;
    if (!fp)
        return -1;
    for (r = 0; r < BMAP_MAX; r++)
        for (c = 0; c < BMAP_MAX; c++)
            bmap_grid[r][c] = ' ';
    while (rows < BMAP_MAX) {
        int len = 0, ch;
        for (;;) {
            ch = fgetc(fp);
            if (ch == EOF || ch == '\n')
                break;
            if (ch == '\r')
                continue;
            if (len < BMAP_MAX)
                line[len++] = (char)ch;
        }
        if (len == 0) {
            if (ch == EOF) break;
            continue;
        }
        line[len] = 0;
        if (len > w) w = len;
        for (c = 0; c < len; c++)
            bmap_grid[rows][c] = line[c];
        rows++;
        if (ch == EOF) break;
    }
    fclose(fp);
    if (rows < 3 || w < 3)
        return -1;
    bmap_h = rows;
    bmap_w = w;
    bmap_recenter();
    return 0;
}

static void bmap_validate_status(void) {
    bmap_validate(bmap_status, sizeof(bmap_status));
}

static int bmap_save_slot(void) {
    char path[BMAP_FNAME_MAX];
    snprintf(path, sizeof(path), BMAP_SAVE_TXT, bmap_slot);
    if (bmap_save_txt(path) != 0) {
        snprintf(bmap_status, sizeof(bmap_status), "cannot write %s", path);
        return -1;
    }
    if (bmap_validate(bmap_status, sizeof(bmap_status)) == 0) {
        char msg[BMAP_STATUS_MAX];
        snprintf(msg, sizeof(msg), "saved %s (%s)", path, bmap_status);
        snprintf(bmap_status, sizeof(bmap_status), "%s", msg);
    } else {
        char msg[BMAP_STATUS_MAX];
        snprintf(msg, sizeof(msg), "saved %s (invalid: %s)", path, bmap_status);
        snprintf(bmap_status, sizeof(bmap_status), "%s", msg);
    }
    return 0;
}

static int bmap_load_slot(void) {
    char path[BMAP_FNAME_MAX];
    snprintf(path, sizeof(path), BMAP_SAVE_TXT, bmap_slot);
    if (bmap_load_txt(path) != 0) {
        snprintf(bmap_status, sizeof(bmap_status), "cannot load %s", path);
        return -1;
    }
    bmap_undo_top = 0;
    bmap_redo_top = 0;
    bmap_validate(bmap_status, sizeof(bmap_status));
    return 0;
}

static unsigned bmap_next(void) {
    bmap_rng = bmap_rng * 1103515245u + 12345u;
    return (bmap_rng >> 16) & 0x7FFFu;
}

static void bmap_random(unsigned seed) {
    int attempt;
    bmap_rng = seed ? seed : 1u;
    for (attempt = 0; attempt < 64; attempt++) {
        int r, c, w = 7 + (int)(bmap_next() % 3), h = 7 + (int)(bmap_next() % 3);
        bmap_w = w;
        bmap_h = h;
        for (r = 0; r < h; r++)
            for (c = 0; c < w; c++)
                bmap_grid[r][c] = (r == 0 || c == 0 || r == h - 1 || c == w - 1)
                    ? BMAP_STONE : BMAP_FLOOR;
        bmap_grid[1][1] = BMAP_START;
        bmap_grid[h - 2][w - 2] = BMAP_EXIT;
        for (r = 1; r < h - 1; r++)
            for (c = 1; c < w - 1; c++) {
                if ((r == 1 && c == 1) || (r == h - 2 && c == w - 2))
                    continue;
                if (bmap_next() % 10 == 0) {
                    int pick = (int)(bmap_next() % 3);
                    bmap_grid[r][c] = pick == 0 ? BMAP_STONE
                        : (pick == 1 ? BMAP_BRICK : BMAP_METAL);
                }
            }
        {
            int placed = 0, guard = 0;
            while (placed < 2 && guard++ < 200) {
                int rr = 1 + (int)(bmap_next() % (h - 2));
                int cc = 1 + (int)(bmap_next() % (w - 2));
                if (bmap_grid[rr][cc] == BMAP_FLOOR) {
                    bmap_grid[rr][cc] = BMAP_COIN;
                    placed++;
                }
            }
        }
        if (bmap_validate(bmap_status, sizeof(bmap_status)) == 0) {
            bmap_recenter();
            bmap_angle = 0.0f;
            return;
        }
    }
    bmap_new();
}

/** Palette colour for a grid cell on the top-down canvas. */
static struct nk_color bmap_cell_color(unsigned char ch) {
    switch (ch) {
    case BMAP_STONE: return nk_rgb(112, 112, 124);
    case BMAP_BRICK: return nk_rgb(146, 88, 52);
    case BMAP_METAL: return nk_rgb(86, 112, 142);
    case BMAP_HAZARD: return nk_rgb(48, 150, 178);
    case BMAP_START: return nk_rgb(70, 210, 90);
    case BMAP_EXIT: return nk_rgb(240, 210, 60);
    case BMAP_COIN: return nk_rgb(240, 152, 40);
    default: return nk_rgb(34, 44, 38);
    }
}

static void bmap_brush_combo(struct nk_context *ctx) {
    int before = bmap_brush_sel;
    nk_layout_row_dynamic(ctx, 22, 1);
    nk_combobox(ctx, bmap_brush_labels, BMAP_BRUSH_COUNT, &bmap_brush_sel,
        20, nk_vec2(190, 190));
    if (bmap_brush_sel != before)
        bmap_brush = bmap_brush_kinds[bmap_brush_sel];
}

static void bmap_canvas(struct nk_context *ctx) {
    struct nk_command_buffer *canvas;
    struct nk_rect total;
    int row, col;
    if (!nk_widget(&total, ctx))
        return;
    canvas = nk_window_get_canvas(ctx);
    nk_fill_rect(canvas, total, 0.0f, nk_rgb(14, 16, 18));
    for (row = 0; row < bmap_h; row++)
        for (col = 0; col < bmap_w; col++) {
            struct nk_rect cell = nk_rect(
                total.x + 4.0f + (float)(col * BMAP_CELL_PX),
                total.y + 4.0f + (float)(row * BMAP_CELL_PX),
                (float)(BMAP_CELL_PX - 1), (float)(BMAP_CELL_PX - 1));
            unsigned char ch = (unsigned char)bmap_grid[row][col];
            nk_fill_rect(canvas, cell, 0.0f, bmap_cell_color(ch));
            if (ch == BMAP_START || ch == BMAP_EXIT || ch == BMAP_COIN) {
                float cx = cell.x + cell.w / 2.0f;
                float cy = cell.y + cell.h / 2.0f;
                nk_fill_circle(canvas, nk_rect(cx - 4.0f, cy - 4.0f, 8.0f, 8.0f),
                    nk_rgb(16, 16, 20));
                nk_fill_circle(canvas, nk_rect(cx - 2.0f, cy - 2.0f, 4.0f, 4.0f),
                    bmap_cell_color(ch));
            }
        }
    if (bmap_show_unreach) {
        int seen[BMAP_MAX][BMAP_MAX];
        bmap_reach_map(seen);
        for (row = 0; row < bmap_h; row++)
            for (col = 0; col < bmap_w; col++) {
                if (bmap_grid[row][col] == BMAP_STONE ||
                    bmap_grid[row][col] == BMAP_BRICK ||
                    bmap_grid[row][col] == BMAP_METAL || seen[row][col])
                    continue;
                nk_stroke_rect(canvas,
                    nk_rect(total.x + 4.0f + (float)(col * BMAP_CELL_PX),
                        total.y + 4.0f + (float)(row * BMAP_CELL_PX),
                        (float)(BMAP_CELL_PX - 1), (float)(BMAP_CELL_PX - 1)),
                    0.0f, 1.0f, nk_rgb(255, 60, 60));
            }
    }
    if (bmap_show_grid) {
        int k;
        struct nk_color line = nk_rgb(64, 70, 74);
        for (k = 0; k <= bmap_h; k++) {
            float y = total.y + 4.0f + (float)(k * BMAP_CELL_PX) - 0.5f;
            nk_stroke_line(canvas, total.x + 4.0f, y,
                total.x + 4.0f + (float)(bmap_w * BMAP_CELL_PX), y, 1.0f, line);
        }
        for (k = 0; k <= bmap_w; k++) {
            float x = total.x + 4.0f + (float)(k * BMAP_CELL_PX) - 0.5f;
            nk_stroke_line(canvas, x, total.y + 4.0f,
                x, total.y + 4.0f + (float)(bmap_h * BMAP_CELL_PX), 1.0f, line);
        }
    }
    if (bmap_anchor_active)
        nk_stroke_rect(canvas,
            nk_rect(total.x + 4.0f + (float)(bmap_anchor_c * BMAP_CELL_PX),
                total.y + 4.0f + (float)(bmap_anchor_r * BMAP_CELL_PX),
                (float)(BMAP_CELL_PX - 1), (float)(BMAP_CELL_PX - 1)),
            0.0f, 1.0f, nk_rgb(255, 255, 0));
    {
        float fx = total.x + 4.0f + (bmap_px - 0.18f) * (float)BMAP_CELL_PX;
        float fy = total.y + 4.0f + (bmap_py - 0.18f) * (float)BMAP_CELL_PX;
        nk_fill_rect(canvas, nk_rect(fx, fy, (float)BMAP_CELL_PX * 0.36f,
            (float)BMAP_CELL_PX * 0.36f), 0.0f, nk_rgb(255, 255, 255));
    }
    if (nk_input_is_mouse_click_in_rect(&ctx->input, NK_BUTTON_LEFT, total)) {
        struct nk_vec2 m = ctx->input.mouse.pos;
        int c = (int)((m.x - total.x - 4.0f) / (float)BMAP_CELL_PX);
        int r = (int)((m.y - total.y - 4.0f) / (float)BMAP_CELL_PX);
        if (r >= 0 && c >= 0 && r < bmap_h && c < bmap_w) {
            if (bmap_tool == BMAP_TOOL_FILL) {
                bmap_push_history();
                bmap_flood_fill(r, c, bmap_brush);
            } else if (bmap_tool == BMAP_TOOL_LINE || bmap_tool == BMAP_TOOL_RECT) {
                if (!bmap_anchor_active) {
                    bmap_anchor_r = r;
                    bmap_anchor_c = c;
                    bmap_anchor_active = 1;
                } else {
                    bmap_push_history();
                    if (bmap_tool == BMAP_TOOL_LINE)
                        bmap_draw_line(bmap_anchor_r, bmap_anchor_c, r, c,
                            bmap_brush);
                    else
                        bmap_draw_rect(bmap_anchor_r, bmap_anchor_c, r, c,
                            bmap_brush);
                    bmap_anchor_active = 0;
                }
            } else {
                bmap_push_history();
                bmap_apply_cell(r, c, bmap_brush);
            }
        }
    }
}

/** First-person DDA preview matching the stone/brick/metal wall styles. */
static void bmap_preview(struct nk_command_buffer *canvas, struct nk_rect area) {
    float dirx = cosf(bmap_angle), diry = sinf(bmap_angle);
    float planx = -diry * BMAP_FOV_PLANE, plany = dirx * BMAP_FOV_PLANE;
    int col, n = 180;
    float cell = area.w / (float)n;
    float horizon = area.y + area.h * 0.5f;
    nk_fill_rect(canvas, nk_rect(area.x, area.y, area.w, area.h / 2.0f),
        0.0f, nk_rgb(24, 26, 34));
    nk_fill_rect(canvas, nk_rect(area.x, horizon, area.w, area.h / 2.0f),
        0.0f, nk_rgb(54, 42, 30));
    for (col = 0; col < n; col++) {
        float camera = 2.0f * (float)col / (float)n - 1.0f;
        float rdx = dirx + planx * camera;
        float rdy = diry + plany * camera;
        int mapx = (int)bmap_px, mapy = (int)bmap_py;
        float ddx = rdx == 0.0f ? 1e30f : fabsf(1.0f / rdx);
        float ddy = rdy == 0.0f ? 1e30f : fabsf(1.0f / rdy);
        float sdx, sdy;
        int stepx, stepy, hit = 0, side = 0, guard = 0;
        float dist;
        int line_h, y0;
        struct nk_color shade;
        unsigned char ch = BMAP_STONE;
        if (rdx < 0.0f) {
            stepx = -1;
            sdx = (bmap_px - (float)mapx) * ddx;
        } else {
            stepx = 1;
            sdx = ((float)mapx + 1.0f - bmap_px) * ddx;
        }
        if (rdy < 0.0f) {
            stepy = -1;
            sdy = (bmap_py - (float)mapy) * ddy;
        } else {
            stepy = 1;
            sdy = ((float)mapy + 1.0f - bmap_py) * ddy;
        }
        while (!hit && guard++ < 128) {
            if (sdx < sdy) {
                sdx += ddx;
                mapx += stepx;
                side = 0;
            } else {
                sdy += ddy;
                mapy += stepy;
                side = 1;
            }
            if (mapx < 0 || mapy < 0 || mapx >= bmap_w || mapy >= bmap_h) {
                hit = 1;
                ch = BMAP_STONE;
            } else {
                ch = (unsigned char)bmap_grid[mapy][mapx];
                if (ch == BMAP_STONE || ch == BMAP_BRICK ||
                    ch == BMAP_METAL || ch == ' ')
                    hit = 1;
            }
        }
        dist = side == 0 ? sdx - ddx : sdy - ddy;
        if (dist < 0.05f)
            dist = 0.05f;
        line_h = (int)(area.h / dist);
        if (line_h > (int)area.h)
            line_h = (int)area.h;
        y0 = (int)(horizon - (float)line_h / 2.0f);
        if (ch == BMAP_BRICK)
            shade = side == 0 ? nk_rgb(188, 118, 72) : nk_rgb(144, 88, 52);
        else if (ch == BMAP_METAL)
            shade = side == 0 ? nk_rgb(118, 148, 180) : nk_rgb(84, 112, 142);
        else
            shade = side == 0 ? nk_rgb(156, 156, 170) : nk_rgb(116, 116, 132);
        nk_fill_rect(canvas,
            nk_rect(area.x + (float)col * cell, (float)y0, cell + 1.0f,
                (float)line_h), 0.0f, shade);
    }
}

static void bmap_preview_row(struct nk_context *ctx) {
    struct nk_command_buffer *canvas;
    struct nk_rect total;
    nk_layout_row_static(ctx, (float)(BMAP_PREV_H + 8), BMAP_PREV_W + 8, 1);
    if (!nk_widget(&total, ctx))
        return;
    canvas = nk_window_get_canvas(ctx);
    bmap_preview(canvas, nk_rect(total.x + 4.0f, total.y + 4.0f,
        (float)BMAP_PREV_W, (float)BMAP_PREV_H));
    nk_layout_row_dynamic(ctx, 22, 4);
    if (nk_button_label(ctx, "Turn <"))
        bmap_angle -= BMAP_TURN_STEP;
    if (nk_button_label(ctx, "Turn >"))
        bmap_angle += BMAP_TURN_STEP;
    if (nk_button_label(ctx, "Step")) {
        float nx = bmap_px + cosf(bmap_angle) * BMAP_MOVE_STEP;
        float ny = bmap_py + sinf(bmap_angle) * BMAP_MOVE_STEP;
        int cx = (int)nx, cy = (int)ny;
        if (cx >= 0 && cy >= 0 && cx < bmap_w && cy < bmap_h &&
            bmap_walkable(bmap_grid[cy][cx])) {
            bmap_px = nx;
            bmap_py = ny;
        }
    }
    if (nk_button_label(ctx, "Reset")) {
        bmap_recenter();
        bmap_angle = 0.0f;
    }
}

/** Save the grid and spawn the live raycaster player so the current map
 * can be tested with the same flow as DoomEdit's Run button. */
static void bmap_run_map(void) {
    char txt[BMAP_FNAME_MAX];
    const char *args[3];
    if (bmap_validate(bmap_status, sizeof(bmap_status)) != 0) {
        snprintf(bmap_status, sizeof(bmap_status), "fix map before play: %s",
                 bmap_status);
        return;
    }
    snprintf(txt, sizeof(txt), BMAP_SAVE_TXT, bmap_slot);
    if (bmap_save_txt(txt) != 0) {
        snprintf(bmap_status, sizeof(bmap_status), "cannot write %s", txt);
        return;
    }
    nk_sys_vga_mode(0);
    nk_sys_kbd_raw(0);
    args[0] = BMAP_TOOL_PLAY;
    args[1] = txt;
    args[2] = 0;
    minios_call4(MINIOS_SYS_SPAWN, BMAP_TOOL_PLAY, 0, 2, args);
    nk_sys_kbd_raw(1);
    nk_sys_vga_mode(1);
    nk_sys_gfx_set_title(BMAP_TITLE);
    snprintf(bmap_status, sizeof(bmap_status), "played %s", txt);
}

static void bmap_build(struct nk_context *ctx) {
    float canvas_h = (float)(bmap_h * BMAP_CELL_PX + 8);
    float row_h = canvas_h > BMAP_PANEL_MIN_H ? canvas_h : BMAP_PANEL_MIN_H;
    if (!nk_begin(ctx, BMAP_TITLE, nk_rect(0, 0, (float)NK_W, (float)NK_H), 0)) {
        nk_end(ctx);
        return;
    }
    nk_layout_row_dynamic(ctx, 22, 8);
    if (nk_button_label(ctx, "New")) bmap_new();
    if (nk_button_label(ctx, "Save")) bmap_save_slot();
    if (nk_button_label(ctx, "Load")) bmap_load_slot();
    if (nk_button_label(ctx, "Random")) bmap_random((unsigned)nk_sys_time_ms() + 1u);
    if (nk_button_label(ctx, "Run")) bmap_run_map();
    if (nk_button_label(ctx, "Undo")) bmap_undo();
    if (nk_button_label(ctx, "Redo")) bmap_redo();
    if (nk_button_label(ctx, "Quit")) bmap_quit = 1;
    nk_layout_row_dynamic(ctx, 22, 7);
    if (nk_button_label(ctx, bmap_tool == BMAP_TOOL_PAINT ? "[Paint]" : "Paint")) {
        bmap_tool = BMAP_TOOL_PAINT;
        bmap_anchor_active = 0;
    }
    if (nk_button_label(ctx, bmap_tool == BMAP_TOOL_LINE ? "[Line]" : "Line")) {
        bmap_tool = BMAP_TOOL_LINE;
        bmap_anchor_active = 0;
    }
    if (nk_button_label(ctx, bmap_tool == BMAP_TOOL_RECT ? "[Rect]" : "Rect")) {
        bmap_tool = BMAP_TOOL_RECT;
        bmap_anchor_active = 0;
    }
    if (nk_button_label(ctx, bmap_tool == BMAP_TOOL_FILL ? "[Fill]" : "Fill")) {
        bmap_tool = BMAP_TOOL_FILL;
        bmap_anchor_active = 0;
    }
    if (nk_button_label(ctx, bmap_show_grid ? "[Grid]" : "Grid"))
        bmap_show_grid = !bmap_show_grid;
    if (nk_button_label(ctx, bmap_show_unreach ? "[Unreach]" : "Unreach"))
        bmap_show_unreach = !bmap_show_unreach;
    if (nk_button_label(ctx, "Valid")) bmap_validate_status();
    nk_layout_row_dynamic(ctx, 16, 1);
    {
        char line[BMAP_STATUS_MAX + 24];
        snprintf(line, sizeof(line), "slot %d: %s", bmap_slot, bmap_status);
        nk_label(ctx, line, NK_TEXT_LEFT);
    }
    nk_layout_row_begin(ctx, NK_STATIC, row_h, 2);
    nk_layout_row_push(ctx, (float)BMAP_CANVAS_W);
    bmap_canvas(ctx);
    nk_layout_row_push(ctx, (float)NK_W - (float)BMAP_CANVAS_W - 14.0f);
    if (nk_group_begin(ctx, "panel", NK_WINDOW_BORDER)) {
        nk_layout_row_dynamic(ctx, 22, 4);
        if (nk_button_label(ctx, "Slot 0")) bmap_slot = 0;
        if (nk_button_label(ctx, "Slot 1")) bmap_slot = 1;
        if (nk_button_label(ctx, "Slot 2")) bmap_slot = 2;
        if (nk_button_label(ctx, "Slot 3")) bmap_slot = 3;
        nk_layout_row_begin(ctx, NK_STATIC, 22, 2);
        nk_layout_row_push(ctx, 190);
        {
            int before = bmap_brush_sel;
            nk_combobox(ctx, bmap_brush_labels, BMAP_BRUSH_COUNT,
                &bmap_brush_sel, 20, nk_vec2(190, 190));
            if (bmap_brush_sel != before)
                bmap_brush = bmap_brush_kinds[bmap_brush_sel];
        }
        nk_layout_row_push(ctx, 130);
        {
            static const char *items[BMAP_PRESET_COUNT + 1];
            static int items_init = 0;
            int before = bmap_preset_sel, k;
            if (!items_init) {
                items[0] = "Preset...";
                for (k = 0; k < BMAP_PRESET_COUNT; k++)
                    items[k + 1] = bmap_preset_names[k];
                items_init = 1;
            }
            nk_combobox(ctx, items, BMAP_PRESET_COUNT + 1, &bmap_preset_sel, 20,
                nk_vec2(150, 150));
            if (bmap_preset_sel != before && bmap_preset_sel > 0) {
                bmap_push_history();
                bmap_load_preset(bmap_preset_sel - 1);
                bmap_validate_status();
                bmap_preset_sel = 0;
            }
        }
        nk_layout_row_end(ctx);
        nk_layout_row_dynamic(ctx, 14, 1);
        {
            char stats[BMAP_STATUS_MAX];
            snprintf(stats, sizeof(stats), "%dx%d  P start  E exit  C coin  ~ water",
                bmap_w, bmap_h);
            nk_label(ctx, stats, NK_TEXT_LEFT);
        }
        bmap_preview_row(ctx);
        nk_layout_row_dynamic(ctx, 14, 1);
        nk_label(ctx, "Run plays now (Ctrl+R); pack: bx3d_tilegen.py render",
            NK_TEXT_LEFT);
        nk_group_end(ctx);
    }
    nk_layout_row_end(ctx);
    bmap_validate(bmap_status, sizeof(bmap_status));
    nk_end(ctx);
}

static void bmap_scancode(int code, int make, int e0, void *ud) {
    (void)ud;
    if (e0) return;
    if (code == 0x1D) {
        bmap_ctrl_held = make;
        return;
    }
    if (!make || !bmap_ctrl_held) return;
    if (code == 0x13) bmap_run_requested = 1;
    else if (code == 0x1F) bmap_save_requested = 1;
    else if (code == 0x2C) bmap_undo_requested = 1;
    else if (code == 0x15) bmap_redo_requested = 1;
}

static void bmap_gui_run(void) {
    unsigned char pal768[768];
    struct nk_user_font font = nk_minios_font();
    struct nk_context ctx;
    int origin[2] = {0, 0};
    nk_sys_vga_mode(1);
    nk_sys_gfx_set_title(BMAP_TITLE);
    nk_sys_kbd_raw(1);
    nk_build_palette(pal768);
    nk_sys_palette(pal768);
    if (!nk_init_fixed(&ctx, bmap_ui_memory, BMAP_UI_MEMORY, &font)) {
        printf("bx3dedit: init failed\n");
        nk_sys_kbd_raw(0);
        nk_sys_vga_mode(0);
        return;
    }
    nk_theme_apply(&ctx, 0);
    bmap_new();
    nk_set_scancode_hook(bmap_scancode, 0);
    while (!bmap_quit) {
        nk_input_begin(&ctx);
        nk_poll_input(&ctx);
        nk_input_end(&ctx);
        if (nk_quit_requested()) bmap_quit = 1;
        if (bmap_run_requested) {
            bmap_run_requested = 0;
            bmap_run_map();
        }
        if (bmap_save_requested) {
            bmap_save_requested = 0;
            bmap_save_slot();
        }
        if (bmap_undo_requested) {
            bmap_undo_requested = 0;
            bmap_undo();
        }
        if (bmap_redo_requested) {
            bmap_redo_requested = 0;
            bmap_redo();
        }
        bmap_build(&ctx);
        nk_rasterize(&ctx);
        if (nk_sys_nk_frame(origin) == 0)
            nk_set_window_origin(origin[0], origin[1]);
        nk_clear(&ctx);
        {
            unsigned t0 = (unsigned)nk_sys_time_ms();
            while ((unsigned)nk_sys_time_ms() - t0 < BMAP_FRAME_MS)
                __asm__ volatile("pause");
        }
    }
    nk_free(&ctx);
    nk_sys_kbd_raw(0);
    nk_sys_vga_mode(0);
    printf("bx3dedit: quit\n");
}

static int bmap_selftest(void) {
    unsigned char pal768[768];
    struct nk_user_font font = nk_minios_font();
    struct nk_context ctx;
    int origin[2] = {0, 0};
    int k;
    nk_sys_vga_mode(1);
    nk_sys_kbd_raw(1);
    nk_build_palette(pal768);
    nk_sys_palette(pal768);
    if (!nk_init_fixed(&ctx, bmap_ui_memory, BMAP_UI_MEMORY, &font)) {
        printf("bx3dedit: init failed\n");
        return 1;
    }
    nk_input_begin(&ctx);
    nk_input_end(&ctx);
    bmap_new();
    bmap_build(&ctx);
    nk_rasterize(&ctx);
    NK_BACKBUF[0] = 0xF0;
    if (nk_sys_nk_frame(origin) != 0) {
        printf("bx3dedit: frame syscall failed\n");
        return 1;
    }
    for (k = 0; k < BMAP_PRESET_COUNT; k++) {
        if (bmap_load_preset(k) != 0) {
            printf("bx3dedit: preset %d failed to load\n", k);
            return 1;
        }
        if (bmap_validate(bmap_status, sizeof(bmap_status)) != 0) {
            printf("bx3dedit: preset %d invalid: %s\n", k, bmap_status);
            return 1;
        }
    }
    bmap_demo();
    if (bmap_validate(bmap_status, sizeof(bmap_status)) != 0) {
        printf("bx3dedit: demo invalid: %s\n", bmap_status);
        return 1;
    }
    bmap_push_history();
    bmap_flood_fill(3, 3, BMAP_HAZARD);
    if (bmap_grid[3][3] != BMAP_HAZARD || bmap_grid[1][1] != BMAP_START) {
        printf("bx3dedit: flood fill broke markers\n");
        return 1;
    }
    bmap_push_history();
    bmap_draw_line(2, 1, 2, 5, BMAP_BRICK);
    if (bmap_grid[2][3] != BMAP_BRICK) {
        printf("bx3dedit: line tool broke\n");
        return 1;
    }
    if (bmap_undo() != 0 || bmap_grid[2][3] == BMAP_BRICK) {
        printf("bx3dedit: undo broke\n");
        return 1;
    }
    if (bmap_redo() != 0 || bmap_grid[2][3] != BMAP_BRICK) {
        printf("bx3dedit: redo broke\n");
        return 1;
    }
    bmap_undo();
    bmap_undo();
    bmap_random(0xC0FFEEu);
    if (bmap_validate(bmap_status, sizeof(bmap_status)) != 0) {
        printf("bx3dedit: random map invalid: %s\n", bmap_status);
        return 1;
    }
    nk_free(&ctx);
    nk_sys_kbd_raw(0);
    nk_sys_vga_mode(0);
    printf("bx3dedit: frame ok (%dx%d)\n", NK_W, NK_H);
    printf("bx3dedit: selftest ok (%d presets)\n", BMAP_PRESET_COUNT);
    return 0;
}

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--selftest") == 0)
        return bmap_selftest();
    if (argc > 1 && strcmp(argv[1], "--demo") == 0) {
        if (argc < 3) {
            printf("usage: bx3dedit --demo <out.txt>\n");
            return 2;
        }
        bmap_demo();
        if (bmap_save_txt(argv[2]) != 0)
            return 1;
        printf("bx3dedit: wrote %s\n", argv[2]);
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "--preset") == 0) {
        int idx = -1, k;
        if (argc < 4) {
            printf("usage: bx3dedit --preset <name|0-3> <out.txt>\n");
            return 2;
        }
        for (k = 0; k < BMAP_PRESET_COUNT; k++)
            if (strcmp(argv[2], bmap_preset_names[k]) == 0) idx = k;
        if (idx < 0) idx = atoi(argv[2]);
        if (bmap_load_preset(idx) != 0) {
            printf("bx3dedit: bad preset %s\n", argv[2]);
            return 1;
        }
        if (bmap_validate(bmap_status, sizeof(bmap_status)) != 0) {
            printf("bx3dedit: preset invalid: %s\n", bmap_status);
            return 1;
        }
        if (bmap_save_txt(argv[3]) != 0)
            return 1;
        printf("bx3dedit: wrote %s (%s)\n", argv[3], bmap_status);
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "--random") == 0) {
        unsigned seed = 1u;
        const char *out;
        if (argc < 3) {
            printf("usage: bx3dedit --random [seed] <out.txt>\n");
            return 2;
        }
        if (argc >= 4) {
            seed = (unsigned)strtoul(argv[2], 0, 0);
            out = argv[3];
        } else {
            out = argv[2];
        }
        bmap_random(seed);
        if (bmap_save_txt(out) != 0)
            return 1;
        printf("bx3dedit: wrote %s (%s)\n", out, bmap_status);
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "--check") == 0) {
        if (argc < 3) {
            printf("usage: bx3dedit --check <grid.txt>\n");
            return 2;
        }
        if (bmap_load_txt(argv[2]) != 0) {
            printf("bx3dedit: cannot load %s\n", argv[2]);
            return 1;
        }
        if (bmap_validate(bmap_status, sizeof(bmap_status)) != 0) {
            printf("bx3dedit: %s invalid: %s\n", argv[2], bmap_status);
            return 1;
        }
        printf("bx3dedit: %s %s\n", argv[2], bmap_status);
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "--export") == 0) {
        if (argc < 4) {
            printf("usage: bx3dedit --export <in.txt> <out.txt>\n");
            return 2;
        }
        if (bmap_load_txt(argv[2]) != 0 ||
            bmap_validate(bmap_status, sizeof(bmap_status)) != 0) {
            printf("bx3dedit: %s invalid\n", argv[2]);
            return 1;
        }
        if (bmap_save_txt(argv[3]) != 0)
            return 1;
        printf("bx3dedit: wrote %s\n", argv[3]);
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "--help") == 0) {
        printf("bx3dedit: BX3D BXM1 tile-map editor\n");
        printf("  (no args)                  GUI editor\n");
        printf("  --demo out.txt             write a fixed demo grid\n");
        printf("  --preset <name|N> out.txt  write bundled preset\n");
        printf("  --random [seed] out.txt    write a connected random grid\n");
        printf("  --check grid.txt           validate a grid file\n");
        printf("  --export in.txt out.txt    validate and copy a grid\n");
        printf("  --selftest                 one frame plus editor checks\n");
        printf("  GUI: Run (Ctrl+R) saves the slot and spawns bxplay.elf\n");
        return 0;
    }
    bmap_gui_run();
    return 0;
}

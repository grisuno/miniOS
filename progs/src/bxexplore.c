/* bxexplore.c - generic BX3D tile-map level player (CVM module).
 *
 * Reads any level pack built by tools/bx3d_tilegen.py (BXM1 metadata
 * trailer): a grid of cells, four pre-rendered headings per cell, coins
 * and an exit pad. Walk with Arrow Up/Down, turn with Arrow Left/Right,
 * collect the coins, step on the green exit pad. Esc quits.
 * "autoframes N" renders N frames headlessly and exits.
 */
#include "bx3d.h"

#define EX_FOCAL 240
#define EX_HORIZON 95
#define EX_EYE 50
#define EX_CELL 100
#define EX_MAX 256
#define EX_SLOTS 257
#define EX_SPR_COIN 0
#define EX_SPR_STAR 2
#define EX_MOVE_CD 9
#define EX_FRAME_MS 50

int ex_w;
int ex_h;
int ex_cell;
int ex_heading;
int ex_start;
int ex_coins_total;
int ex_coins_left;
int ex_won;
int ex_move_cd;
int ex_msg_t;
int ex_cells[EX_MAX];
int ex_coin[EX_MAX];
int ex_autoframes;
char *ex_pack;

void ex_hud(void) {
    char buf[24];
    bx_fill(0, 0, BX_W, 16, 0);
    bx_fill(0, 16, BX_W, 1, 2);
    bx_text(6, 4, "COINS", 7);
    buf[0] = (char)('0' + (ex_coins_total - ex_coins_left) / 10);
    buf[1] = (char)('0' + (ex_coins_total - ex_coins_left) % 10);
    buf[2] = '/';
    buf[3] = (char)('0' + ex_coins_total / 10);
    buf[4] = (char)('0' + ex_coins_total % 10);
    buf[5] = 0;
    bx_text(52, 4, buf, 12);
    bx_text(120, 4, "ARROWS MOVE/TURN  ESC QUIT", 11);
    if (ex_msg_t > 0) {
        bx_fill(120, 130, 80, 14, 0);
        bx_text_centered(133, "COIN!", 7);
        ex_msg_t = ex_msg_t - 1;
    }
    if (ex_won) {
        bx_fill(24, 66, BX_W - 48, 60, 0);
        bx_fill(24, 66, BX_W - 48, 1, 7);
        bx_fill(24, 125, BX_W - 48, 1, 7);
        bx_fill(24, 66, 1, 60, 7);
        bx_fill(BX_W - 25, 66, 1, 60, 7);
        bx_text_centered(80, "LEVEL COMPLETE!", 7);
        bx_text_centered(102, "ESC TO EXIT", 12);
    }
}

int ex_world_x(int cell) {
    int gx = cell % ex_w;
    return gx * EX_CELL + EX_CELL / 2;
}

int ex_world_z(int cell) {
    int gz = cell / ex_w;
    return gz * EX_CELL + EX_CELL / 2;
}

void ex_project(int ex, int ez, int ey, int *sx, int *sy, int *sf) {
    int camx = (ex_cell % ex_w) * EX_CELL + EX_CELL / 2;
    int camz = (ex_cell / ex_w) * EX_CELL + EX_CELL / 2;
    int fx;
    int fz;
    int dx = ex - camx;
    int dz = ez - camz;
    int f;
    int r;
    if (ex_heading == 0) { fx = 0; fz = -1; }
    else if (ex_heading == 1) { fx = 1; fz = 0; }
    else if (ex_heading == 2) { fx = 0; fz = 1; }
    else { fx = -1; fz = 0; }
    f = dx * fx + dz * fz;
    r = dx * (-fz) + dz * fx;
    *sf = f;
    if (f < 30) return;
    *sx = 160 + (EX_FOCAL * r) / f;
    *sy = EX_HORIZON - (EX_FOCAL * (ey - EX_EYE)) / f;
}

void ex_draw_sprites(void) {
    int ids[EX_SLOTS];
    int kinds[EX_SLOTS];
    int fv[EX_SLOTS];
    int xv[EX_SLOTS];
    int yv[EX_SLOTS];
    int n = 0;
    int i;
    int j;
    int sx = 0;
    int sy = 0;
    int f = 0;
    int tier;
    int w;
    int h;
    int spr;
    for (i = 0; i < ex_w * ex_h; i++) {
        int flags = ex_cells[i];
        if (!ex_coin[i]) continue;
        ex_project(ex_world_x(i), ex_world_z(i), 55 + ((ex_msg_t * 3 + i) % 3),
                   &sx, &sy, &f);
        if (f < 30 || f > 700) continue;
        kinds[n] = 0;
        ids[n] = i;
        fv[n] = f; xv[n] = sx; yv[n] = sy;
        n++;
    }
    for (i = 0; i < ex_w * ex_h; i++) {
        if (!(ex_cells[i] & 32)) continue;
        ex_project(ex_world_x(i), ex_world_z(i), 58 + ((ex_msg_t * 2) % 4),
                   &sx, &sy, &f);
        if (f < 30 || f > 700) continue;
        kinds[n] = 1;
        ids[n] = i;
        fv[n] = f; xv[n] = sx; yv[n] = sy;
        n++;
    }
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (fv[j] > fv[i]) {
                int t;
                t = fv[i]; fv[i] = fv[j]; fv[j] = t;
                t = xv[i]; xv[i] = xv[j]; xv[j] = t;
                t = yv[i]; yv[i] = yv[j]; yv[j] = t;
                t = kinds[i]; kinds[i] = kinds[j]; kinds[j] = t;
                t = ids[i]; ids[i] = ids[j]; ids[j] = t;
            }
        }
    }
    for (i = 0; i < n; i++) {
        tier = (fv[i] < 150) ? 1 : 0;
        if (kinds[i] == 0) spr = EX_SPR_COIN + tier;
        else spr = EX_SPR_STAR + tier;
        bx_sprite_pixels(spr, &w, &h);
        bx_draw_sprite(spr, xv[i] - w / 2, yv[i] - h / 2);
    }
}

int ex_blocked(int cell) {
    int k;
    if (cell < 0 || cell >= ex_w * ex_h) return 1;
    k = ex_cells[cell] & 15;
    return k != 0;
}

void ex_step(int dir) {
    int gx = ex_cell % ex_w;
    int gz = ex_cell / ex_w;
    int nx = gx;
    int nz = gz;
    int ncell;
    if (dir > 0) {
        if (ex_heading == 0) nz = nz - 1;
        else if (ex_heading == 1) nx = nx + 1;
        else if (ex_heading == 2) nz = nz + 1;
        else nx = nx - 1;
    } else {
        if (ex_heading == 0) nz = nz + 1;
        else if (ex_heading == 1) nx = nx - 1;
        else if (ex_heading == 2) nz = nz - 1;
        else nx = nx + 1;
    }
    if (nx < 0 || nx >= ex_w || nz < 0 || nz >= ex_h) return;
    ncell = nz * ex_w + nx;
    if (ex_blocked(ncell)) return;
    ex_cell = ncell;
    ex_move_cd = EX_MOVE_CD;
    if (ex_coin[ncell]) {
        ex_coin[ncell] = 0;
        ex_coins_left = ex_coins_left - 1;
        ex_msg_t = 8;
        bx_sfx(660, 55);
    }
    if (ex_cells[ncell] & 32) {
        ex_won = 1;
        bx_sfx(880, 90);
    }
}

int ex_parse_args(int argc, char **argv) {
    int i;
    ex_autoframes = 0;
    ex_pack = 0;
    for (i = 1; i < argc; i++) {
        if (argv[i][0] >= '0' && argv[i][0] <= '9')
            ex_autoframes = bx_parse_int(argv[i]);
        else if (argv[i][0] == 'a' && i + 1 < argc) {
            i = i + 1;
            ex_autoframes = bx_parse_int(argv[i]);
        }
        else if (!ex_pack)
            ex_pack = argv[i];
    }
    return 0;
}

int main(int argc, char **argv) {
    unsigned char *meta;
    int i;
    int frames = 0;
    int last_time;
    int target_time;
    char *path = "bx3d_level.bx3d";
    int autoframes = 0;
    ex_pack = 0;
    ex_autoframes = 0;
    ex_parse_args(argc, argv);
    if (ex_pack) path = ex_pack;
    autoframes = ex_autoframes;
    if (bx_init(path) != 0) {
        printf("bxexplore: cannot open %s\n", path);
        return 1;
    }
    meta = bx_meta();
    if (!meta || meta[0] != 'B' || meta[1] != 'X' || meta[2] != 'M' || meta[3] != '1') {
        printf("bxexplore: %s has no BXM1 map metadata\n", path);
        return 1;
    }
    ex_w = (int)bx_rd32(meta + 4);
    ex_h = (int)bx_rd32(meta + 8);
    ex_start = (int)bx_rd32(meta + 12);
    ex_heading = (int)bx_rd32(meta + 16);
    ex_coins_total = (int)bx_rd32(meta + 20);
    if (ex_w < 3 || ex_h < 3 || ex_w > 16 || ex_h > 16 ||
        ex_start < 0 || ex_start >= ex_w * ex_h || ex_coins_total < 0 ||
        ex_coins_total > EX_MAX) {
        printf("bxexplore: bad map metadata\n");
        return 1;
    }
    for (i = 0; i < ex_w * ex_h; i++) {
        ex_cells[i] = (int)meta[32 + i];
        ex_coin[i] = (ex_cells[i] & 64) ? 1 : 0;
    }
    ex_cell = ex_start;
    ex_coins_left = ex_coins_total;
    ex_won = 0;
    ex_move_cd = 0;
    ex_msg_t = 0;
    bx_start("BX3D Explorer");
    last_time = (int)bx_now();
    target_time = last_time;
    for (;;) {
        int view;
        bx_poll();
        bx_sfx_poll();
        if (bx_quit()) break;
        if (ex_move_cd > 0) ex_move_cd = ex_move_cd - 1;
        if (autoframes > 0) {
            if ((frames % 30) == 0) ex_heading = (ex_heading + 1) % 4;
            if ((frames % 17) == 3 && ex_move_cd <= 0) ex_step(1);
        } else if (!ex_won) {
            if (bx_hit(BX_KEY_LEFT)) ex_heading = (ex_heading + 3) % 4;
            if (bx_hit(BX_KEY_RIGHT)) ex_heading = (ex_heading + 1) % 4;
            if (ex_move_cd <= 0) {
                if (bx_down(BX_KEY_UP)) ex_step(1);
                else if (bx_down(BX_KEY_DOWN)) ex_step(-1);
            }
        } else if (bx_hit(BX_KEY_ENTER) || bx_hit(BX_KEY_SPACE)) {
            bx_sfx_stop();
            ex_won = 0;
            ex_cell = ex_start;
            ex_heading = (int)bx_rd32(meta + 16);
            for (i = 0; i < ex_w * ex_h; i++) ex_coin[i] = (ex_cells[i] & 64) ? 1 : 0;
            ex_coins_left = ex_coins_total;
        }
        view = ex_cell * 4 + ex_heading;
        bx_render_view(view);
        ex_draw_sprites();
        ex_hud();
        bx_present();
        frames++;
        if (autoframes > 0) {
            if (frames >= autoframes) break;
        } else {
            target_time = target_time + EX_FRAME_MS;
            target_time = (int)bx_wait_until(target_time);
        }
    }
    bx_stop();
    printf("bxexplore: frames %d coins %d won %d\n", frames,
           ex_coins_total - ex_coins_left, ex_won);
    return 0;
}

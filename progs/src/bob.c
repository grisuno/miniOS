/* bob.c - Mario 64: Bob-omb Battlefield port for MiniOS (CVM/BX3D).
 *
 * A Mario 64-style first level on the BX3D pre-rendered tile engine: 11x11
 * camera cells x 4 headings rendered into bx3d_bob.bx3d. Collect eight
 * Red Coins for a Power Star, free the Chain Chomp by ground-pounding its
 * post, and throw King Bob-omb three times on the summit for the third
 * Power Star. Sound effects are timed and always stop; Q/Esc exits cleanly.
 * Controls: Arrow Up/Down step, Arrow Left/Right turn, Space/F/Enter
 * action, Q/Esc quit. "autoframes N" renders N frames headlessly and exits.
 */
#include "bx3d.h"
#include "bobmap.h"

#define BOB_SPR_MARIO 0
#define BOB_MARIO_FRAMES 4
#define BOB_COIN_BASE 4
#define BOB_COIN_FRAMES 4
#define BOB_COIN_TIERS 2
#define BOB_CHOMP_BASE 12
#define BOB_CHOMP_FRAMES 2
#define BOB_CHOMP_TIERS 3
#define BOB_KING_BASE 18
#define BOB_KING_TIERS 3
#define BOB_STAR_BASE 21
#define BOB_STAR_TIERS 3
#define BOB_SPR_COUNT 24
#define BOB_MOVE_COOLDOWN 9
#define BOB_FOCAL_PX 220
#define BOB_HORIZON_Y 95
#define BOB_NEAR_F 150
#define BOB_MID_F 320
#define BOB_ACT_COOLDOWN 14

int bob_cell;
int bob_heading;
int bob_coins_left;
int bob_stars;
int bob_coin_on[BOB_CELLS];
int bob_star1;
int bob_star2;
int bob_coin_star;
int bob_king_throws;
int bob_king_gone;
int bob_king_hop;
int bob_chomp_freed;
int bob_chomp_lunge;
int bob_move_cd;
int bob_act_cd;
int bob_frame;
int bob_msg;
int bob_msg_t;
int bob_won;

int bob_cell_x(int cell) {
    return (cell % BOB_N) * BOB_CELL;
}

int bob_cell_z(int cell) {
    return (cell / BOB_N) * BOB_CELL;
}

int bob_world_x(int cell) {
    return ((cell % BOB_N) - (BOB_N - 1) / 2) * BOB_CELL;
}

int bob_world_z(int cell) {
    return ((cell / BOB_N) - (BOB_N - 1) / 2) * BOB_CELL;
}

void bob_set_msg(int id, int t) {
    bob_msg = id;
    bob_msg_t = t;
}

int bob_visible(int from, int to) {
    if (from < 0 || from >= BOB_CELLS || to < 0 || to >= BOB_CELLS) return 1;
    return (bob_vis[from * BOB_VIS_STRIDE + (to >> 3)] >> (to & 7)) & 1;
}

int bob_heading_ok(int h, int cell, int target) {
    int gx = cell % BOB_N;
    int gz = cell / BOB_N;
    int tx = target % BOB_N;
    int tz = target / BOB_N;
    if (h == 0) return tx == gx && tz == gz - 1;
    if (h == 1) return tx == gx + 1 && tz == gz;
    if (h == 2) return tx == gx && tz == gz + 1;
    return tx == gx - 1 && tz == gz;
}

void bob_pickups(void) {
    if (bob_cell >= 0 && bob_cell < BOB_CELLS && bob_coin_on[bob_cell]) {
        bob_coin_on[bob_cell] = 0;
        bob_coins_left = bob_coins_left - 1;
        bob_set_msg(3, 10);
        bx_sfx(660, 55);
        if (bob_coins_left == 0 && !bob_coin_star) {
            bob_coin_star = 1;
            bob_set_msg(7, 22);
            bx_sfx(740, 70);
        }
    }
    if (bob_coin_star && bob_cell == BOB_COIN_STAR_CELL) {
        bob_coin_star = 0;
        bob_stars = bob_stars + 1;
        bob_set_msg(4, 18);
        bx_sfx(880, 80);
    }
    if (bob_star1 && bob_cell == BOB_KING_CELL) {
        bob_star1 = 0;
        bob_stars = bob_stars + 1;
        if (bob_msg != 2) bob_set_msg(4, 18);
        bx_sfx(880, 80);
    }
    if (bob_star2 && bob_cell == BOB_CHOMP_CELL) {
        bob_star2 = 0;
        bob_stars = bob_stars + 1;
        bob_set_msg(4, 18);
        bx_sfx(880, 80);
    }
    if (bob_stars >= 3 && !bob_won) {
        bob_won = 1;
        bob_set_msg(5, 999999);
        bx_sfx(990, 110);
    }
}

void bob_reset(void) {
    int i;
    bx_sfx_stop();
    bob_cell = BOB_START_CELL;
    bob_heading = BOB_START_HEADING;
    bob_coins_left = BOB_COINS;
    bob_stars = 0;
    for (i = 0; i < BOB_CELLS; i++) bob_coin_on[i] = 0;
    for (i = 0; i < BOB_COINS; i++) bob_coin_on[bob_coins[i]] = 1;
    bob_star1 = 0;
    bob_star2 = 0;
    bob_coin_star = 0;
    bob_king_throws = 0;
    bob_king_gone = 0;
    bob_king_hop = 0;
    bob_chomp_freed = 0;
    bob_chomp_lunge = 0;
    bob_move_cd = 0;
    bob_act_cd = 0;
    bob_msg = 0;
    bob_msg_t = 0;
    bob_won = 0;
    bob_frame = 0;
    bob_blocked[BOB_CHOMP_CELL] = 1;
}

void bob_step_move(int dir) {
    int gx = bob_cell % BOB_N;
    int gz = bob_cell / BOB_N;
    int nx = gx;
    int nz = gz;
    if (bob_heading == 0) nz = nz - 1;
    else if (bob_heading == 1) nx = nx + 1;
    else if (bob_heading == 2) nz = nz + 1;
    else nx = nx - 1;
    if (dir < 0) {
        if (bob_heading == 0) nz = gz + 1;
        else if (bob_heading == 1) nx = gx - 1;
        else if (bob_heading == 2) nz = gz - 1;
        else nx = gx + 1;
    }
    if (nx < 0 || nx >= BOB_N || nz < 0 || nz >= BOB_N) return;
    if (bob_blocked[nz * BOB_N + nx]) return;
    bob_cell = nz * BOB_N + nx;
    bob_move_cd = BOB_MOVE_COOLDOWN;
    bob_pickups();
}

void bob_action(void) {
    if (bob_act_cd > 0) return;
    bob_act_cd = BOB_ACT_COOLDOWN;
    if (!bob_king_gone && bob_cell == BOB_KING_CELL) {
        bob_king_throws = bob_king_throws + 1;
        bob_king_hop = 12;
        bx_sfx(260, 45);
        if (bob_king_throws >= 3) {
            bob_king_gone = 1;
            bob_star1 = 1;
            bob_set_msg(2, 24);
            bx_sfx(880, 80);
            bob_pickups();
        } else {
            bob_set_msg(1, 14);
        }
        return;
    }
    if (!bob_chomp_freed) {
        if ((bob_cell == BOB_CHOMP_WORK1 && bob_heading == 2) ||
            (bob_cell == BOB_CHOMP_WORK2 && bob_heading == 1)) {
            bob_chomp_freed = 1;
            bob_chomp_lunge = 20;
            bob_star2 = 1;
            bob_blocked[BOB_CHOMP_CELL] = 0;
            bob_set_msg(6, 24);
            bx_sfx(520, 65);
            return;
        }
    }
    bob_set_msg(0, 0);
}

void bob_project(int ex, int ez, int ey, int *sx, int *sy, int *sf) {
    int camx = bob_world_x(bob_cell);
    int camz = bob_world_z(bob_cell);
    int eye = bob_height[bob_cell] + 28;
    int fx;
    int fz;
    int dx = ex - camx;
    int dz = ez - camz;
    int f;
    int r;
    if (bob_heading == 0) { fx = 0; fz = -1; }
    else if (bob_heading == 1) { fx = 1; fz = 0; }
    else if (bob_heading == 2) { fx = 0; fz = 1; }
    else { fx = -1; fz = 0; }
    f = dx * fx + dz * fz;
    r = dx * (-fz) + dz * fx;
    *sf = f;
    if (f < 30) return;
    *sx = 160 + (BOB_FOCAL_PX * r) / f;
    *sy = BOB_HORIZON_Y - (BOB_FOCAL_PX * (ey - eye)) / f;
}

int bob_tier(int f) {
    if (f < BOB_NEAR_F) return 2;
    if (f < BOB_MID_F) return 1;
    return 0;
}

void bob_draw_entities(void) {
    int ids[16];
    int kinds[16];
    int fvals[16];
    int sxs[16];
    int sys[16];
    int n = 0;
    int i;
    int j;
    int sx;
    int sy;
    int f;
    int tier;
    int w;
    int h;
    int ex;
    int ez;
    int ey;
    int cell;
    for (i = 0; i < BOB_COINS; i++) {
        cell = bob_coins[i];
        if (!bob_coin_on[cell]) continue;
        if (cell < 0 || cell >= BOB_CELLS) continue;
        if (!bob_visible(bob_cell, cell)) continue;
        ex = bob_world_x(cell);
        ez = bob_world_z(cell);
        ey = bob_height[cell] + 13 + ((bob_frame / 6) % 3);
        bob_project(ex, ez, ey, &sx, &sy, &f);
        if (f < 30 || f > 520) continue;
        kinds[n] = 1; ids[n] = cell; fvals[n] = f; sxs[n] = sx; sys[n] = sy; n++;
    }
    if ((!bob_chomp_freed || bob_chomp_lunge > 0) &&
        bob_visible(bob_cell, BOB_CHOMP_CELL)) {
        ex = bob_world_x(BOB_CHOMP_CELL);
        ez = bob_world_z(BOB_CHOMP_CELL);
        if (bob_chomp_lunge > 0) {
            ex = ex - (bob_chomp_lunge * 4);
            ez = ez - (bob_chomp_lunge * 2);
        } else {
            ex = ex + ((bob_frame / 10) % 5) * 8 - 16;
        }
        ey = bob_height[BOB_CHOMP_CELL] + 14;
        bob_project(ex, ez, ey, &sx, &sy, &f);
        if (f >= 30 && f <= 620) {
            kinds[n] = 2; ids[n] = BOB_CHOMP_CELL; fvals[n] = f; sxs[n] = sx; sys[n] = sy; n++;
        }
    }
    if (!bob_king_gone && bob_visible(bob_cell, BOB_KING_CELL)) {
        ex = bob_world_x(BOB_KING_CELL);
        ez = bob_world_z(BOB_KING_CELL);
        ey = bob_height[BOB_KING_CELL] + 22 + bob_king_hop;
        bob_project(ex, ez, ey, &sx, &sy, &f);
        if (f >= 20 && f <= 620) {
            kinds[n] = 3; ids[n] = BOB_KING_CELL; fvals[n] = f; sxs[n] = sx; sys[n] = sy; n++;
        }
    }
    if (bob_coin_star && bob_visible(bob_cell, BOB_COIN_STAR_CELL)) {
        ex = bob_world_x(BOB_COIN_STAR_CELL);
        ez = bob_world_z(BOB_COIN_STAR_CELL);
        ey = bob_height[BOB_COIN_STAR_CELL] + 18 + ((bob_frame / 5) % 4);
        bob_project(ex, ez, ey, &sx, &sy, &f);
        if (f >= 20 && f <= 620) {
            kinds[n] = 4; ids[n] = BOB_COIN_STAR_CELL; fvals[n] = f;
            sxs[n] = sx; sys[n] = sy; n++;
        }
    }
    if (bob_star1 && bob_visible(bob_cell, BOB_KING_CELL)) {
        ex = bob_world_x(BOB_KING_CELL);
        ez = bob_world_z(BOB_KING_CELL);
        ey = bob_height[BOB_KING_CELL] + 18 + ((bob_frame / 5) % 4);
        bob_project(ex, ez, ey, &sx, &sy, &f);
        if (f >= 20 && f <= 620) {
            kinds[n] = 4; ids[n] = BOB_KING_CELL; fvals[n] = f; sxs[n] = sx; sys[n] = sy; n++;
        }
    }
    if (bob_star2 && bob_visible(bob_cell, BOB_CHOMP_CELL)) {
        ex = bob_world_x(BOB_CHOMP_CELL);
        ez = bob_world_z(BOB_CHOMP_CELL);
        ey = bob_height[BOB_CHOMP_CELL] + 18 + ((bob_frame / 5) % 4);
        bob_project(ex, ez, ey, &sx, &sy, &f);
        if (f >= 30 && f <= 620) {
            kinds[n] = 4; ids[n] = BOB_CHOMP_CELL; fvals[n] = f; sxs[n] = sx; sys[n] = sy; n++;
        }
    }
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (fvals[j] > fvals[i]) {
                int t;
                t = fvals[i]; fvals[i] = fvals[j]; fvals[j] = t;
                t = sxs[i]; sxs[i] = sxs[j]; sxs[j] = t;
                t = sys[i]; sys[i] = sys[j]; sys[j] = t;
                t = kinds[i]; kinds[i] = kinds[j]; kinds[j] = t;
                t = ids[i]; ids[i] = ids[j]; ids[j] = t;
            }
        }
    }
    for (i = 0; i < n; i++) {
        int spr = 0;
        tier = bob_tier(fvals[i]);
        if (kinds[i] == 1) {
            int frame = (bob_frame / 5) % BOB_COIN_FRAMES;
            int size_tier = tier == 2 ? 1 : 0;
            spr = BOB_COIN_BASE + frame * BOB_COIN_TIERS + size_tier;
        } else if (kinds[i] == 2) {
            int mouth = (bob_frame / 8) % BOB_CHOMP_FRAMES;
            spr = BOB_CHOMP_BASE + tier * BOB_CHOMP_FRAMES + mouth;
        } else if (kinds[i] == 3) {
            spr = BOB_KING_BASE + tier;
        } else {
            spr = BOB_STAR_BASE + tier;
        }
        bx_sprite_pixels(spr, &w, &h);
        bx_draw_sprite(spr, sxs[i] - w / 2, sys[i] - h / 2);
    }
}

void bob_hud(void) {
    char buf[32];
    int i;
    int x = 0;
    bx_fill(0, 0, BX_W, 16, 0);
    bx_fill(0, 16, BX_W, 1, 2);
    bx_text(6, 4, "RED COINS", 7);
    buf[0] = (char)('0' + (BOB_COINS - bob_coins_left));
    buf[1] = '/'; buf[2] = '0' + BOB_COINS; buf[3] = 0;
    bx_text(86, 4, buf, 12);
    bx_text(124, 4, "STARS", 7);
    buf[0] = (char)('0' + bob_stars);
    buf[1] = '/'; buf[2] = '3'; buf[3] = 0;
    bx_text(172, 4, buf, 12);
    if (bob_cell == BOB_KING_CELL && !bob_king_gone) {
        bx_text(208, 4, "FIRE: THROW", 8);
    } else if (!bob_chomp_freed &&
               ((bob_cell == BOB_CHOMP_WORK1 && bob_heading == 2) ||
                (bob_cell == BOB_CHOMP_WORK2 && bob_heading == 1))) {
        bx_text(208, 4, "FIRE: POUND", 8);
    } else if (bob_coin_star) {
        bx_text(208, 4, "GET THE STAR", 12);
    } else {
        bx_text(208, 4, "FIND COINS", 11);
    }
    if (bob_msg_t > 0 && bob_msg != 0) {
        char *m = 0;
        if (bob_msg == 1) {
            buf[0] = (char)('0' + bob_king_throws);
            buf[1] = '/'; buf[2] = '3'; buf[3] = 0;
            bx_fill(96, 132, 128, 13, 0);
            bx_text(100, 135, "KING THROW", 12);
            bx_text(196, 135, buf, 7);
            for (i = 0; i < 1; i++) { }
            m = 0;
        } else if (bob_msg == 2) m = "KING BOB-OMB DEFEATED";
        else if (bob_msg == 3) m = "COIN!";
        else if (bob_msg == 4) m = "POWER STAR!";
        else if (bob_msg == 6) m = "CHAIN CHOMP FREED!";
        else if (bob_msg == 7) m = "RED COIN STAR!";
        if (m) {
            int len = 0;
            while (m[len]) len++;
            bx_fill((BX_W - len * 8) / 2 - 4, 132, len * 8 + 8, 14, 0);
            bx_text_centered(135, m, 7);
        }
    }
    if (bob_won) {
        bx_fill(16, 60, BX_W - 32, 68, 0);
        bx_fill(16, 60, BX_W - 32, 1, 7);
        bx_fill(16, 127, BX_W - 32, 1, 7);
        bx_fill(16, 60, 1, 68, 7);
        bx_fill(BX_W - 17, 60, 1, 68, 7);
        bx_text_centered(72, "BOB-OMB BATTLEFIELD", 7);
        bx_text_centered(88, "LEVEL COMPLETE!", 12);
        bx_text_centered(108, "Q/ESC EXIT  FIRE REPLAY", 10);
    }
}

int bob_selftest(void) {
    int i;
    bob_reset();
    if (bob_coins_left != BOB_COINS || bob_stars != 0) return 1;
    for (i = 0; i < BOB_COINS; i++) {
        bob_cell = bob_coins[i];
        bob_pickups();
    }
    if (bob_coins_left != 0 || !bob_coin_star) return 2;
    bob_cell = BOB_COIN_STAR_CELL;
    bob_pickups();
    if (bob_stars != 1 || bob_coin_star) return 3;
    bob_cell = BOB_KING_CELL;
    bob_act_cd = 0; bob_action();
    bob_act_cd = 0; bob_action();
    if (bob_king_gone) return 4;
    bob_act_cd = 0; bob_action();
    if (!bob_king_gone || bob_stars != 2) return 5;
    bob_cell = BOB_CHOMP_WORK1;
    bob_heading = 2;
    bob_act_cd = 0;
    bob_action();
    if (!bob_chomp_freed || !bob_star2 || bob_blocked[BOB_CHOMP_CELL]) return 6;
    bob_cell = BOB_CHOMP_CELL;
    bob_pickups();
    if (bob_stars != 3 || !bob_won) return 7;
    bx_sfx(660, 20);
    if (!bx_sfx_active()) return 8;
    bx_sfx_stop();
    if (bx_sfx_active()) return 9;
    bx_sfx(660, 20);
    bx_wait_until(bx_now() + 35);
    bx_sfx_poll();
    if (bx_sfx_active()) return 10;
    return 0;
}

int main(int argc, char **argv) {
    int autoframes = 0;
    int frame = 0;
    int last_time;
    int target_time;
    int hero_w = 0;
    int hero_h = 0;
    if (argc > 1) {
        if (argv[1][0] >= '0' && argv[1][0] <= '9') autoframes = bx_parse_int(argv[1]);
        if (argv[1][0] == 'a' && argc > 2) autoframes = bx_parse_int(argv[2]);
    }
    if (bx_init("bx3d_bob.bx3d") != 0) {
        printf("bob: cannot open bx3d_bob.bx3d\n");
        return 1;
    }
    bob_reset();
    if (argc > 1 && argv[1][0] == 's' && argv[1][1] == 'e') {
        int rc = bob_selftest();
        printf("bob: selftest %s (%d)\n", rc == 0 ? "ok" : "fail", rc);
        return rc == 0 ? 0 : 1;
    }
    bx_start("Mario 64");
    last_time = (int)bx_now();
    target_time = last_time;
    bx_sprite_pixels(BOB_SPR_MARIO, &hero_w, &hero_h);
    for (;;) {
        int view;
        int move_x;
        int move_y;
        bx_poll();
        bx_sfx_poll();
        if (bx_quit()) break;
        if (bob_msg_t > 0) bob_msg_t = bob_msg_t - 1;
        if (bob_move_cd > 0) bob_move_cd = bob_move_cd - 1;
        if (bob_act_cd > 0) bob_act_cd = bob_act_cd - 1;
        if (bob_king_hop > 0) bob_king_hop = bob_king_hop - 1;
        if (bob_chomp_lunge > 0) bob_chomp_lunge = bob_chomp_lunge - 1;
        if (autoframes > 0) {
            if ((frame % 40) == 0) bob_heading = (bob_heading + 1) % 4;
            if ((frame % 20) == 5) bob_step_move(1);
            if ((frame % 73) == 0) bob_action();
        } else if (!bob_won) {
            if (bx_hit(BX_KEY_LEFT)) bob_heading = (bob_heading + 3) % 4;
            if (bx_hit(BX_KEY_RIGHT)) bob_heading = (bob_heading + 1) % 4;
            if (bob_move_cd <= 0) {
                if (bx_down(BX_KEY_UP)) bob_step_move(1);
                else if (bx_down(BX_KEY_DOWN)) bob_step_move(-1);
            }
            if (bx_hit(BX_KEY_SPACE) || bx_hit(BX_KEY_F) || bx_hit(BX_KEY_ENTER)) bob_action();
        } else {
            if (bx_hit(BX_KEY_SPACE) || bx_hit(BX_KEY_ENTER)) {
                bob_reset();
            }
        }
        view = bob_cell * 4 + bob_heading;
        bx_render_view(view);
        bob_draw_entities();
        move_x = (BX_W - hero_w) / 2;
        move_y = BX_H - hero_h - 4 + ((bob_frame / 5) % 2);
        {
            int hero_frame = 0;
            if (bob_won) {
                hero_frame = 0;
            } else if (bob_act_cd > BOB_ACT_COOLDOWN - 6) {
                hero_frame = 3;
                move_y = move_y - 6;
            } else if (bob_move_cd > 4) {
                hero_frame = 1 + ((frame / 4) % 2);
            }
            bx_draw_sprite(BOB_SPR_MARIO + hero_frame, move_x, move_y);
        }
        bob_hud();
        bx_present();
        frame++;
        bob_frame = frame;
        if (autoframes > 0) {
            if (frame >= autoframes) break;
        } else {
            target_time = target_time + 60;
            target_time = (int)bx_wait_until(target_time);
        }
    }
    bx_stop();
    printf("bob: frames %d coins %d stars %d\n", frame, BOB_COINS - bob_coins_left, bob_stars);
    return 0;
}

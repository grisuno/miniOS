/* ride.c - Fake3D Ride port for MiniOS (CVM module, BX3D tile views).
 *
 * 196 pre-rendered camera positions around a closed track, built by
 * tools/bx3d_render_ride.py into bx3d_ride.bx3d. Arrow Up/Down change
 * speed, Arrow Left/Right steer, Q or Esc quits. The car is a sprite
 * drawn over the view. Run with "autoframes N" for a headless render
 * check that exits after N frames.
 */
#include "bx3d.h"

#define RIDE_COLS 40
#define RIDE_CAR_W 96
#define RIDE_CAR_H 32
#define RIDE_CAR_Y 156
#define RIDE_CAR_MIN 12
#define RIDE_CAR_MAX 212
#define RIDE_SPEED_MAX 256
#define RIDE_SPEED_ACC 2
#define RIDE_STEP_MS 17
#define RIDE_FRAME_MS 16

int main(int argc, char **argv) {
    int autoframes = 0;
    int i;
    int position = 0;
    int speed = 128;
    int car_x = 112;
    int turn = 0;
    int frame = 0;
    int last_time;
    int target_time;
    if (argc > 1) {
        if (argv[1][0] >= '0' && argv[1][0] <= '9')
            autoframes = bx_parse_int(argv[1]);
    }
    if (argc > 2 && argv[1][0] == 'a') autoframes = bx_parse_int(argv[2]);
    if (bx_init("bx3d_ride.bx3d") != 0) {
        printf("ride: cannot open bx3d_ride.bx3d\n");
        return 1;
    }
    bx_start("Fake3D Ride");
    last_time = (int)bx_now();
    target_time = last_time;
    for (;;) {
        int now;
        int steps;
        int step;
        int view;
        int sy = RIDE_CAR_Y;
        bx_poll();
        if (bx_quit()) break;
        if (autoframes > 0) {
            if ((frame % 120) < 60) { turn = 1; car_x = RIDE_CAR_MIN; }
            else { turn = 2; car_x = RIDE_CAR_MAX; }
            if (frame > 0 && (frame % 40) == 0) {
                if ((frame / 40) % 2) speed = RIDE_SPEED_MAX;
                else speed = 160;
            }
        } else {
            if (bx_down(BX_KEY_UP)) {
                if (speed < RIDE_SPEED_MAX) speed += RIDE_SPEED_ACC;
            }
            if (bx_down(BX_KEY_DOWN)) {
                if (speed > 0) speed -= RIDE_SPEED_ACC;
            }
            turn = 0;
            if (bx_down(BX_KEY_LEFT)) {
                if (car_x > RIDE_CAR_MIN) car_x -= 3;
                turn = 1;
            }
            if (bx_down(BX_KEY_RIGHT)) {
                if (car_x < RIDE_CAR_MAX) car_x += 3;
                turn = 2;
            }
        }
        now = (int)bx_now();
        if (autoframes > 0) steps = 1;
        else {
            steps = (now - last_time) / RIDE_STEP_MS;
            if (steps < 1) steps = 1;
            if (steps > 8) steps = 8;
            last_time += steps * RIDE_STEP_MS;
            if (now - last_time > 200) last_time = now;
        }
        if (autoframes > 0) steps = 2;
        for (step = 0; step < steps; step++) {
            position += speed;
            if (position < 0) position = 0;
            if (position >= bx_views() * 256) position -= bx_views() * 256;
        }
        view = position / 256;
        bx_render_view(view);
        bx_draw_sprite(turn, car_x, sy);
        bx_fill(8, 8, 104, 12, 0);
        bx_text(10, 10, "SPEED", 15);
        bx_fill(58, 12, (speed * 48) / RIDE_SPEED_MAX, 4, 14);
        bx_fill(0, 188, BX_W, 12, 0);
        bx_text_centered(190, "ARROWS DRIVE  Q/ESC QUIT", 14);
        bx_present();
        if (bx_quit()) break;
        frame++;
        if (autoframes > 0) {
            if (frame >= autoframes) break;
        } else {
            target_time = target_time + RIDE_FRAME_MS;
            target_time = (int)bx_wait_until(target_time);
        }
    }
    bx_stop();
    printf("ride: frames %d\n", frame);
    return 0;
}

#include "bx3d.h"

int main(int argc, char **argv) {
    int frames = 2;
    int i;
    if (argc > 1) frames = bx_parse_int(argv[1]);
    if (bx_init("bx3d_test.bx3d") != 0) {
        printf("bxprobe: pack open failed\n");
        return 1;
    }
    bx_start("BX3D Probe");
    for (i = 0; i < frames; i++) {
        bx_render_view(i % bx_views());
        bx_text(8, 8, "BX3D PROBE OK", 15);
        bx_present();
    }
    printf("bxprobe: frames=%d views=%d libs=%d sprites=%d\n",
           frames, bx_views(), bx_libs(), bx_sprites());
    bx_stop();
    return 0;
}

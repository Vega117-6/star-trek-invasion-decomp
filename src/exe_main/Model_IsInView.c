#include "common.h"
/** Model_IsInView @ 0x8001BFF4 (SLUS_009.24) [confirmed]
 * true if max(|x|,|y|,|z|)<=0x5DB; otherwise z>=-(r+r/4) (r minimum 500) and |x|-r<=(z+r)*8000>>12,
 * |y|-r<=(z+r)*K>>12, with K=0x1000 if the camera zoom cam+0xAC==0x1000, otherwise X test with 10000 and Y with
 * 0x15DC.
 */

extern void *g_CurrentCamera;

s32 Model_IsInView(s32 radius, s32 unused, s32 *pos) {
    s32 x, y, z;
    s32 ax, ay;
    s32 depth;
    s32 kx, ky;
    s32 hx, hy;

    x = pos[0];
    y = pos[1];
    z = pos[2];
    ax = __builtin_abs(x);
    ay = __builtin_abs(y);
    if ((ax | ay | __builtin_abs(z)) < 0x5DC) {
        return 1;
    }
    if (radius < 0x1F4) {
        radius = 0x1F4;
    }
    hx = ax;
    hy = ay;
    if (z < -(radius + (radius >> 2))) return 0;
    depth = z + radius;
    if (*(s16 *)((u8 *)g_CurrentCamera + 0xAC) == 0x1000) {
        kx = 0x1F40;
        ky = 0x1000;
    } else {
        kx = 0x2710;
        ky = 0x15DC;
    }
    if (((depth * kx) >> 12) < hx - radius) return 0;
    if (((depth * ky) >> 12) < hy - radius) return 0;
    return 1;
}

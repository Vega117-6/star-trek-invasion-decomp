#include "common.h"
/** Snd_GetListenerDistance @ 0x800CC1C8 (GAME.OVL) [confirmed]
 * Read: minimum distance of the point from the viewport cameras (0x8005B540, 0x8005B5F0 in two-player),
 * difference vector in param_2; 0x249F1 (150001) if beyond; called by Snd_PlayAtPosition and Snd_SetVoice3D.
 */

#define abs(v) ((v) < 0 ? -(v) : (v))
typedef struct { s32 x, y, z; } Vec3;
extern s16 D_80058DCA;
extern s32 D_8005B540, D_8005B544, D_8005B548;
extern s32 D_8005B5F0, D_8005B5F4, D_8005B5F8;
s32 Math_ApproxDistance3(s32, s32, s32);

#define DIST(dst, X, Y, Z, res) \
    dst->x = src->x - X; \
    dst->y = src->y - Y; \
    z = src->z - Z; \
    dst->z = z; \
    if (abs(dst->x) > 0x249F0 || abs(dst->y) > 0x249F0 || abs(z) > 0x249F0) \
        res = 0x249F1; \
    else \
        res = Math_ApproxDistance3(dst->x, dst->y, z);

s32 Snd_GetListenerDistance(Vec3 *src, Vec3 *dst) {
    s32 z;
    s32 d0;
    s32 d1;
    s32 ret;

    switch (D_80058DCA) {
    case 1:
        DIST(dst, D_8005B540, D_8005B544, D_8005B548, ret);
        break;
    case 2:
        DIST(dst, D_8005B540, D_8005B544, D_8005B548, d0);
        DIST(dst, D_8005B5F0, D_8005B5F4, D_8005B5F8, d1);
        ret = d0;
        if (d1 < d0) ret = d1;
        break;
    default:
        ret = 0x249F1;
        break;
    }
    return ret;
}

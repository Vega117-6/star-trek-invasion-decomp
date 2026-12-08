#include "common.h"
/** Cam_ProjectObjectToScreen @ 0x800F6324 (GAME.OVL) [confirmed]
 * Projects obj+0x14..0x1C relative to the camera (0x80058C98+8..0x10) with matrix 0x8005B400 and RotTransPers,
 * clamps to 16 px from the edges (0x8005C368/C) and returns true only if it was inside; used by HUD, reticle and
 * mod_widescreen_hooks.
 */

typedef struct Mat { s32 w[8]; } Mat;
typedef struct Cam {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
} Cam;
typedef struct Obj {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} Obj;
extern Cam *D_80058C98;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s16 D_8005C368;
extern s16 D_8005C36C;
void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
void RotTransPers(s16 *v, s16 *out, s32 *a, s32 *b);

s32 Cam_ProjectObjectToScreen(Obj *obj, s16 *out) {
    s32 dx, dy, dz;
    s32 ax, ay, az;
    s32 shift;
    s32 oz, cz;
    s32 result;
    s32 v[3];
    s16 sv[4];
    s32 tmp[2];
    Cam *cam = D_80058C98;
    s32 *mat; s32 *tr;

    dx = obj->x - cam->x;
    v[0] = dx;
    result = 1;
    shift = 0;
    dy = obj->y - cam->y;
    v[1] = dy;
    oz = obj->z;
    cz = cam->z;
    dx = __builtin_abs(dx);
    dy = __builtin_abs(dy);
    dx |= dy;
    dz = oz - cz;
    az = dz;
    az = __builtin_abs(dz);
    dx |= az;
    ax = dx >> 14;
    v[2] = dz;
    while (ax != 0) {
        ax >>= 1;
        shift++;
    }
    tr = D_8005B414; mat = tr - 5;
    tr[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    ax = v[0]; dy = v[1]; cam = (Cam *)v[2]; ax >>= shift; sv[0] = ax;
    dy >>= shift; sv[1] = dy;
    cam = (Cam *)((s32)cam >> shift); sv[2] = (s32)cam;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    RotTransPers(sv, out, tmp, tmp);
    if (out[0] >= D_8005C368 - 0x10) {
        out[0] = D_8005C368 - 0x10;
        result = 0;
    }
    if (out[1] >= D_8005C36C - 0x10) {
        out[1] = D_8005C36C - 0x10;
        result = 0;
    }
    if (out[0] < 0x10) {
        out[0] = 0x10;
        result = 0;
    }
    if (out[1] < 0x10) {
        out[1] = 0x10;
        result = 0;
    }
    return result;
}

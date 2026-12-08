#include "common.h"
/** Ai_MoveToWaypoint @ 0x80105048 (GAME.OVL) [confirmed]
 * Called from Ai_UpdateMoveTo with obj+0x104&0x8000000 (order 64): advances obj+0x14..0x1C toward obj+0xAC..0xB4
 * by ext+0x2C>>8 per axis (stops each axis when within one step), writes 8011B408/40C/410 and returns true on
 * arrival on all three axes. Ai_UpdateMoveTo then cancels the displacement of Ai_MoveShip.
 */

typedef struct WpSpec { u8 pad[0x2C]; s32 speed; } WpSpec;
typedef struct WpObject {
    WpSpec *spec;
    u8 pad04[0x10];
    s32 pos[3];
    u8 pad20[0x8C];
    s32 target[3];
    u8 padB8[0x56];
    s16 rot0;
    u8 pad110[4];
    s16 rot1;
    u8 pad116[4];
    s16 rot2;
} WpObject;

extern void Vec3_Sub(s32 *out, s32 *a, s32 *b);
extern void Math_NormalizeVector(s32 *out, s32 *in);
extern void Math_LookAtMatrix(s32 *dir, s32 *up, s32 *mat);
extern void ApplyTransposeMatrixLV(s32 *mat, s32 *in, s32 *out);
extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern s32 ratan2(s32 y, s32 x);
extern s32 D_8011B408;
extern s32 D_8011B40C;
extern s32 D_8011B410;

s32 Ai_MoveToWaypoint(WpObject *o) {
    s32 dir[3];
    s32 up[3];
    s32 delta[3];
    s32 out[3];
    s32 mat[8];
    s32 count;
    s32 step;
    s32 d; s32 d1; s32 d2;
    s32 py;
    s32 pz;

    Vec3_Sub(dir, o->target, o->pos);
    Math_NormalizeVector(dir, dir);

    d = o->pos[0] - o->target[0];
    d = __builtin_abs(d);
    step = o->spec->speed >> 8;
    count = 0;
    if (d >= step) {
        o->pos[0] += (dir[0] * step) >> 12;
    } else {
        count = 1;
    }
    d1 = o->pos[1] - o->target[1];
    d1 = __builtin_abs(d1);
    step = o->spec->speed >> 8;
    if (d1 >= step) {
        o->pos[1] += (dir[1] * step) >> 12;
    } else {
        count++;
    }
    d2 = o->pos[2] - o->target[2];
    d2 = __builtin_abs(d2);
    step = o->spec->speed >> 8;
    if (d2 >= step) {
        o->pos[2] += (dir[2] * step) >> 12;
    } else {
        count++;
    }

    delta[0] = o->target[0] - o->pos[0];
    delta[1] = o->target[1] - o->pos[1];
    delta[2] = o->target[2] - o->pos[2];
    up[0] = -o->rot0;
    up[1] = -o->rot1;
    up[2] = -o->rot2;
    Math_LookAtMatrix(dir, up, mat);
    ApplyTransposeMatrixLV(mat, delta, out);
    D_8011B408 = Math_ApproxDistance3(delta[0], delta[1], delta[2]);
    D_8011B40C = ratan2(out[0], out[2]);
    D_8011B410 = ratan2(-out[1], __builtin_abs(out[2]));
    return count == 3;
}

#include "common.h"
/** Ai_ComputeBearing @ 0x8007E1D8 (GAME.OVL) [confirmed]
 * Read in the decompile: (point - obj+0x14) in the transposed matrix obj+0x10C; writes 8011B408 distance
 * (Math_ApproxDistance3), 8011B40C yaw ratan2(x,z), 8011B410 pitch ratan2(-y,|z|); with param_3 also 8011B414/18
 * from the target's viewpoint. Also used by Player_UpdateLockMode and Reticle (not only AI).
 */

extern s32 ApplyTransposeMatrixLV(void *, s32 *, s32 *);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern s32 ratan2(s32, s32);
extern s32 D_8011B408;
extern s32 D_8011B40C;
extern s32 D_8011B410;
extern s32 D_8011B414;
extern s32 D_8011B418;

void Ai_ComputeBearing(u8 *ship, s32 *target, void *otherMatrix) {
    s32 d[3];
    s32 l[3];

    d[0] = target[0] - *(s32 *)(ship + 0x14);
    d[1] = target[1] - *(s32 *)(ship + 0x18);
    d[2] = target[2] - *(s32 *)(ship + 0x1C);
    ApplyTransposeMatrixLV(ship + 0x10C, d, l);
    D_8011B408 = Math_ApproxDistance3(d[0], d[1], d[2]);
    D_8011B40C = ratan2(l[0], l[2]);
    {
        s32 y = l[1];
        s32 z = l[2];
        D_8011B410 = ratan2(-y, __builtin_abs(z));
    }
    if (otherMatrix != 0) {
        d[0] = -d[0];
        d[1] = -d[1];
        d[2] = -d[2];
        ApplyTransposeMatrixLV(otherMatrix, d, l);
        D_8011B414 = ratan2(l[0], l[2]);
        {
            s32 y = l[1];
            s32 z = l[2];
            D_8011B418 = ratan2(-y, __builtin_abs(z));
        }
    }
}

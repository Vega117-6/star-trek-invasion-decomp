#include "common.h"
/** Path_EvalPoint @ 0x80093598 (GAME.OVL) [confirmed]
 * Evaluates point param_3 (0..31) of the Hermite segment using the precomputed tables
 * 0x8011c048/0x8011c0c8/0x8011c148.
 */

extern s32 D_8011BFC8[];
extern s32 D_8011C048[];
extern s32 D_8011C0C8[];
extern s32 D_8011C148[];

void Path_EvalPoint(s32 *p, s32 *out, s32 idx) {
    s32 zero[3];
    s32 pad;
    s32 d[3];
    s32 *t1, *t0, *a3, *a2;

    zero[2] = 0;
    zero[1] = 0;
    zero[0] = 0;
    d[0] = p[4] - p[0];
    d[1] = p[5] - p[1];
    d[2] = p[6] - p[2];
    t1 = &D_8011C048[idx];
    t0 = &D_8011C0C8[idx];
    a3 = &D_8011C148[idx];
    out[0] = (d[0] * *t1 + p[8] * *t0 + p[12] * *a3) >> 13;
    a2 = &D_8011BFC8[idx];
    out[1] = (zero[1] * *a2 + d[1] * *t1 + p[9] * *t0 + p[13] * *a3) >> 13;
    out[2] = (zero[2] * *a2 + d[2] * *t1 + p[10] * *t0 + p[14] * *a3) >> 13;
    out[0] += p[0];
    out[1] += p[1];
    out[2] += p[2];
}

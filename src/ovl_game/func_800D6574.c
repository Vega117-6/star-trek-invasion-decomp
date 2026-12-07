/** Math_MatrixFromDirection @ 0x800D6574 (GAME.OVL) [confirmed]
 * Chooses the reference axis (8011879C or 801187AC) according to the smaller component of |dir|, two
 * OuterProduct12 with Math_NormalizeVector and writes the 3x3 short matrix with the direction in column 2
 * (m[0][2],m[1][2],m[2][2]) and the other two orthogonal; 13 callers of projectiles/weapons/effects.
 */
#include "common.h"

extern s32 D_8011879C[];
extern s32 D_801187AC[];
extern void OuterProduct12(s32 *a, s32 *b, s32 *out);
extern void Math_NormalizeVector(s32 *src, s32 *dst);

void Math_MatrixFromDirection(s16 *mat, s32 *dir) {
    s16 *m;
    s32 right[3];
    s32 up[3];
    s32 ax = dir[0];
    s32 ay = dir[1];
    s32 az;
    s32 *ref = D_8011879C;

    if (ax < 0) ax = -ax;
    if (ay < 0) ay = -ay;
    m = mat;
    if (ax >= ay) {
        az = dir[2];
        if (az < 0) az = -az;
        if (ax >= az) {
            ref = D_801187AC;
        }
    }
    OuterProduct12(dir, ref, right);
    Math_NormalizeVector(right, right);
    OuterProduct12(dir, right, up);
    m[0] = right[0];
    m[3] = right[1];
    m[6] = right[2];
    m[1] = up[0];
    m[4] = up[1];
    m[7] = up[2];
    m[2] = dir[0];
    m[5] = dir[1];
    m[8] = dir[2];
}

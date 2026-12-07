/** Math_RotateMatrixX @ 0x80019534 (SLUS_009.24) [confirmed]
 * builds a rotation matrix around X (m00=0x1000, m11=m22=cos, m21=sin, m12=-sin) and calls MulMatrix0.
 */
#include "common.h"

void MulMatrix0(s32, void *, s32);
s16 rcos(s32);
s16 rsin(s32);

void Math_RotateMatrixX(s32 arg0, s32 arg1, s32 arg2) {
    s16 m[9];
    s32 unused[2];
    s32 angle;
    s16 sine;
    s16 cosine;

    angle = arg2 & 0xFFF;
    sine = rsin(angle);
    cosine = rcos(angle);
    m[7] = sine;
    m[0] = 0x1000;
    m[3] = 0;
    m[6] = 0;
    m[1] = 0;
    m[4] = cosine;
    m[2] = 0;
    m[5] = -sine;
    m[8] = cosine;
    MulMatrix0(arg0, m, arg1);
}

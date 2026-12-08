#include "common.h"
/** Math_RotateMatrixY @ 0x800195C0 (SLUS_009.24) [confirmed]
 * rotation matrix around Y (m11=0x1000, m00=m22=cos, m20=sin, m02=-sin), passed to MulMatrix0.
 */

void MulMatrix0(s32, void *, s32);
s16 rcos(s32);
s16 rsin(s32);

void Math_RotateMatrixY(s32 arg0, s32 arg1, s32 arg2) {
    s16 m[9];
    s32 unused[2];
    s32 angle;
    s16 sine;
    s16 cosine;
    s32 unit;

    angle = arg2 & 0xFFF;
    sine = rsin(angle);
    cosine = rcos(angle);
    unit = 0x1000;
    m[6] = sine;
    m[0] = cosine;
    m[3] = 0;
    m[1] = 0;
    m[4] = unit;
    m[7] = 0;
    m[2] = -sine;
    m[5] = 0;
    m[8] = cosine;
    MulMatrix0(arg0, m, arg1);
}

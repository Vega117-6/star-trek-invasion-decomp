#include "common.h"
/** Math_RotateMatrixZ @ 0x8001964C (SLUS_009.24) [confirmed]
 * rotation matrix around Z (m22=0x1000, m00=m11=cos, m01=sin, m10=-sin), passed to MulMatrix0.
 */

s32 MulMatrix0();
s16 rcos(s32);
s16 rsin(s32);

void Math_RotateMatrixZ(s32 src, s32 dst, s32 angle) {
    s16 m[9];
    s32 a;
    s16 s;
    s16 c;
    s32 pad[2];

    a = angle & 0xFFF;
    s = rsin(a);
    c = rcos(a);
    m[3] = -s;
    m[0] = c;
    m[4] = c;
    m[6] = 0;
    m[1] = s;
    m[7] = 0;
    m[2] = 0;
    m[5] = 0;
    m[8] = 0x1000;
    MulMatrix0(src, m, dst);
}

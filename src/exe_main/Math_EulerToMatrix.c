/** Math_EulerToMatrix @ 0x8001C550 (SLUS_009.24) [confirmed]
 * builds a 3x3 rotation matrix from three angles (rsin/rcos of x, y, z & 0xFFF) and writes it into the 9 shorts
 * of param_1.
 */
#include "common.h"

s32 rsin(s32 a);
s32 rcos(s32 a);

void Math_EulerToMatrix(s16 *m, s32 rx, s32 ry, s32 rz) {
    s32 sx;
    s32 sy;
    s32 sz;
    s32 cx;
    s32 cy;
    s32 cz;
    s32 syCz;
    s32 sySz;

    sx = rsin(rx & 0xFFF);
    cx = rcos(rx & 0xFFF);
    sy = rsin(ry & 0xFFF);
    cy = rcos(ry & 0xFFF);
    sz = rsin(rz & 0xFFF);
    cz = rcos(rz & 0xFFF);

    sySz = (sy * sz) >> 12;
    syCz = (sy * cz) >> 12;
    m[0] = (cy * cz) >> 12;
    m[1] = -((cy * sz) >> 12);
    m[2] = sy;
    m[3] = ((sx * syCz) >> 12) + ((cx * sz) >> 12);
    m[4] = ((cx * cz) >> 12) - ((sx * sySz) >> 12);
    m[5] = -((sx * cy) >> 12);
    m[6] = ((-(cx * syCz)) >> 12) + ((sx * sz) >> 12);
    m[7] = ((sx * cz) >> 12) + ((cx * sySz) >> 12);
    m[8] = (cx * cy) >> 12;
}

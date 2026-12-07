/** Math_MulMatrixTransposeLeft @ 0x8001C438 (SLUS_009.24) [confirmed]
 * transposes the rotation of param_2 into a local MATRIX and calls MulMatrix0(transposed, param_1, param_3).
 */
#include "common.h"

void MulMatrix0(u16 *, s32);

void Math_MulMatrixTransposeLeft(s32 arg0, void *arg1) {
    u16 tmp[9];
    u16 *src;
    s32 unused[2];

    src = arg1;
    tmp[0] = src[0];
    tmp[3] = src[1];
    tmp[6] = src[2];
    tmp[1] = src[3];
    tmp[4] = src[4];
    tmp[7] = src[5];
    tmp[2] = src[6];
    tmp[5] = src[7];
    tmp[8] = src[8];
    MulMatrix0(tmp, arg0);
}

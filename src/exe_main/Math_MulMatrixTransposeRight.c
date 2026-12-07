/** Math_MulMatrixTransposeRight @ 0x8001C4C8 (SLUS_009.24) [confirmed]
 * transposes the rotation of param_2 into a local MATRIX and calls MulMatrix0(param_1, transposed, param_3).
 */
#include "common.h"

void MulMatrix0(s32, void *, s32);

void Math_MulMatrixTransposeRight(s32 arg0, u16 *arg1, s32 arg2) {
    u16 m[9];
    s32 unused[2];

    m[0] = arg1[0];
    m[3] = arg1[1];
    m[6] = arg1[2];
    m[1] = arg1[3];
    m[4] = arg1[4];
    m[7] = arg1[5];
    m[2] = arg1[6];
    m[5] = arg1[7];
    m[8] = arg1[8];
    MulMatrix0(arg0, m, arg2);
}

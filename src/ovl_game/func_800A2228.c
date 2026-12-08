#include "common.h"
/** Script_Cmd_SetSkyOrientation @ 0x800A2228 (GAME.OVL) [confirmed]
 * Cmd 34, 3 args: clears matrix 0x8005d904 if 0x800569bc==0 and applies Math_RotateMatrixYXZ(a0,a1,a2); angles
 * in 4096 turns (2047 = half turn). 4 uses in 4 DSMs (MISS13/14A/16/6).
 */

extern s32 D_800569BC;
extern s32 D_8005D904[];
extern void Math_SetIdentityMatrix(void *matrix);
extern void Math_RotateMatrixYXZ(void *matrix, s32 rx, s32 ry, s32 rz);

s32 Script_Cmd_SetSkyOrientation(void *ctx, s32 *args) {
    s32 *m;
    s32 rx;
    s32 ry;
    s32 rz;
    rx = *args;
    args++;
    ry = args[0];
    rz = args[1];
    if (D_800569BC == 0) {
        m = D_8005D904;
        Math_SetIdentityMatrix(m);
        Math_RotateMatrixYXZ(D_8005D904, rx, ry, rz);
    } else {
        Math_RotateMatrixYXZ(D_8005D904, rx, ry, rz);
    }
    return 1;
}

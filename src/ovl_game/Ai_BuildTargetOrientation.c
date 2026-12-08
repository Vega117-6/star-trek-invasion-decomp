#include "common.h"
/** Ai_BuildTargetOrientation @ 0x80081BB0 (GAME.OVL) [confirmed]
 * RENAMED: param_3 is not a node but the order target slot of the AI order (Ai_StartPathFlight): if +0x1C
 * (object) is null builds the matrix from the angles +0x14/+0x16/+0x18, otherwise uses the Y column
 * (+0x10e/+0x114/+0x11a) of the object, and calls Math_LookAtMatrix with up negated along the given direction.
 */

extern void Math_LookAtMatrix(s32, s32 *, s16 *);
extern void Math_RotateMatrixYXZ(void *, u16, u16, u16);
extern void Math_SetIdentityMatrix(void *);
void Ai_BuildTargetOrientation(s32 arg0, s16 *mtx, u8 *obj) {
    s32 vec[3];
    if (*(u8 **)(obj + 0x1C) != 0) {
        vec[0] = *(s16 *)(*(u8 **)(obj + 0x1C) + 0x10E);
        vec[1] = *(s16 *)(*(u8 **)(obj + 0x1C) + 0x114);
        vec[2] = *(s16 *)(*(u8 **)(obj + 0x1C) + 0x11A);
    } else {
        Math_SetIdentityMatrix(mtx);
        Math_RotateMatrixYXZ(mtx, *(u16 *)(obj + 0x14), *(u16 *)(obj + 0x16), *(u16 *)(obj + 0x18));
        vec[0] = mtx[1];
        vec[1] = mtx[4];
        vec[2] = mtx[7];
    }
    vec[0] = -vec[0];
    vec[1] = -vec[1];
    vec[2] = -vec[2];
    Math_LookAtMatrix(arg0, vec, mtx);
}

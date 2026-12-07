/** Obj_ComposePartMatrix @ 0x801037C0 (GAME.OVL) [confirmed]
 * Euler angles of part param_3 (model table 0x8005C9C8[type+0x160 *0x19]+part*0x30, shorts at +0x18/+0x1A/+0x1C)
 * into Math_EulerToMatrix then MulMatrix0 with the object matrix +0x10C, output at param_1+4; no direct caller.
 */
#include "common.h"

extern s32 D_8005C9C8;
void Math_EulerToMatrix(void *, s16, s16, s16);
void MulMatrix0(void *, void *, s32);

void Obj_ComposePartMatrix(s32 arg0, void **arg1, s32 arg2) {
    s32 mat[8];
    u8 *base;
    u8 *part;

    base = (u8 *)*(void **)((u8 *)&D_8005C9C8 + (*(s16 *)((u8 *)*arg1 + 0x160) * 0x64));
    part = base + (arg2 * 0x30);
    Math_EulerToMatrix(mat, *(s16 *)(part + 0x18), *(s16 *)(part + 0x1A), *(s16 *)(part + 0x1C));
    MulMatrix0(mat, (u8 *)*arg1 + 0x10C, arg0 + 4);
}

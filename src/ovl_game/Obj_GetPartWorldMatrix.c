#include "common.h"
/** Obj_GetPartWorldMatrix @ 0x80103858 (GAME.OVL) [confirmed]
 * Math_EulerToMatrix of the part angles (0x8005C9C8[type+0x160 *0x19]+part*0x30, +0x18..0x1C) then MulMatrix0
 * with the object matrix +0x10C; only caller Obj_TransferPointBetweenParts.
 */

extern u8 D_8005C9C8[];

void Math_EulerToMatrix(void *, s16, s16, s16);
s32 MulMatrix0(void *, void *, void *);

s32 Obj_GetPartWorldMatrix(void *arg0, s32 arg1, void *arg2) {
    u8 *part;

    part = *(u8 **)(D_8005C9C8 + *(s16 *)((u8 *)arg0 + 0x160) * 100);
    part = part + arg1 * 0x30;
    Math_EulerToMatrix(arg2, *(s16 *)(part + 0x18), *(s16 *)(part + 0x1A), *(s16 *)(part + 0x1C));
    return MulMatrix0(arg2, (u8 *)arg0 + 0x10C, arg2);
}

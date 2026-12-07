/** Fx_CreateAttachedGlowPair @ 0x80093ADC (GAME.OVL) [confirmed]
 * Verified: Obj_Create with +0x40=Fx_DrawAttachedGlowPair, +0x54=object, +0x58=matrix, local offset (param_2: 3
 * ints) in +0x5C/+0x60/+0x64, colors +0x6C and +0x70, shorts sizes +0x78 and +0x7A, duration
 * +0x74=+0x76=param_8. Called by Player_UpdateSpecialMode (800DF53C).
 */
#include "common.h"

extern void *Obj_Create(s32, s32, s32, s32, s32);
extern void Fx_DrawAttachedGlowPair();

void Fx_CreateAttachedGlowPair(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u8 *obj;

    obj = Obj_Create(0, 0, 0, 0, 1);
    *(void **)(obj + 0x40) = Fx_DrawAttachedGlowPair;
    *(s32 *)(obj + 0x54) = arg0;
    *(s32 *)(obj + 0x58) = arg2;
    *(s32 *)(obj + 0x5C) = arg1[0];
    *(s32 *)(obj + 0x60) = arg1[1];
    *(s32 *)(obj + 0x64) = arg1[2];
    *(s32 *)(obj + 0x6C) = arg3;
    *(s32 *)(obj + 0x70) = arg4;
    *(s16 *)(obj + 0x78) = arg5;
    *(s16 *)(obj + 0x7A) = arg6;
    *(s16 *)(obj + 0x74) = arg7;
    *(s16 *)(obj + 0x76) = arg7;
}

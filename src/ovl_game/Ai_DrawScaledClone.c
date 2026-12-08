#include "common.h"
/** Ai_DrawScaledClone @ 0x800ADBC8 (GAME.OVL) [confirmed]
 * Clone draw: Obj_CopyTransform from the original ship, copies the 6 colour levels ext+0x08.., flag 0x4000000
 * and the ext pointer, advances the scale obj+0x54 by obj+0x58 and draws with Math_ScaleMatrixRot +
 * Obj_DrawModel; closes if the original ship dies.
 */

extern void Obj_CopyTransform(void *, void *);
extern void Math_ScaleMatrixRot(void *, void *, s32);
extern void Math_CopyMatrixRot(void *, void *);
extern void Obj_DrawModel(void *);
extern u8 D_80059AB8[];

void Ai_DrawScaledClone(void *arg0) {
    u8 *temp_s1;
    s32 i;
    u32 flags;

    temp_s1 = *(u8 **)((u8 *)arg0 + 0xD0);
    if (*(s8 *)(temp_s1 + 0xC) == 0) {
        ((void (*)(void *))(*(void **)((u8 *)arg0 + 0x4C)))(arg0);
        return;
    }
    Obj_CopyTransform(temp_s1, arg0);
    for (i = 0; i < 6; i++) {
        *(u16 *)(*(u8 **)arg0 + i * 2 + 8) = *(u16 *)(*(u8 **)temp_s1 + i * 2 + 8);
    }
    flags = *(u32 *)((u8 *)arg0 + 0x100) & 0xFBFFFFFF;
    *(u32 *)((u8 *)arg0 + 0x100) = flags;
    *(u32 *)((u8 *)arg0 + 0x100) = flags | (*(u32 *)(temp_s1 + 0x100) & 0x04000000);
    **(u32 **)arg0 = **(u32 **)temp_s1;
    if (*(s32 *)((u8 *)arg0 + 0x5C) != 0) {
        *(s32 *)((u8 *)arg0 + 0x54) += *(s32 *)((u8 *)arg0 + 0x58);
        *(s32 *)((u8 *)arg0 + 0x5C) -= 1;
    }
    Math_ScaleMatrixRot((u8 *)arg0 + 0x10C, (u8 *)arg0 + 0x10C, *(s32 *)((u8 *)arg0 + 0x54) >> 8);
    Math_CopyMatrixRot(temp_s1 + 0x10C, D_80059AB8);
    Obj_DrawModel(arg0);
}

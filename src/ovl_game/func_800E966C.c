#include "common.h"
/** Beam_DrawChargeFlicker @ 0x800E966C (GAME.OVL) [guessed]
 * On odd frames appends two semi-transparent POLY_G4 after Beam_ProjectChargeQuad but with no callers and
 * parameters lost in the decompilation: dead code, name not verifiable.
 */

extern void Beam_ProjectChargeQuad(s32, s32, s32, s32, void *, s32 *, s32 *, s32 *);
extern void Gfx_AddPrimByDepth(s32, void *);
extern void SetPolyG4(void *);
extern void *D_80056B18;
extern s32 g_FrameCounter;

void Beam_DrawChargeFlicker(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp20[2];
    s32 sp28;
    s32 sp2C;
    s32 temp_a2;

    temp_a2 = (s32)(arg2 * 0x9C40) >> 0xC;
    if (g_FrameCounter & 1) {
        Beam_ProjectChargeQuad(arg0, arg1, temp_a2, temp_a2 * 3, D_80056B18, sp20, &sp28, &sp2C);
        *(s32 *)((u8 *)D_80056B18 + 0x38) = 0;
        *(s32 *)((u8 *)D_80056B18 + 0x40) = 0;
        *(s32 *)((u8 *)D_80056B18 + 0x48) = arg3;
        *(s32 *)((u8 *)D_80056B18 + 0x50) = arg3;
        SetPolyG4((u8 *)D_80056B18 + 0x34);
        *(u8 *)((u8 *)D_80056B18 + 0x3B) |= 2;
        Gfx_AddPrimByDepth(sp28, (u8 *)D_80056B18 + 0x34);
        *(s32 *)((u8 *)D_80056B18 + 0x5C) = 0;
        *(s32 *)((u8 *)D_80056B18 + 0x64) = 0;
        *(s32 *)((u8 *)D_80056B18 + 0x6C) = arg3;
        *(s32 *)((u8 *)D_80056B18 + 0x74) = arg3;
        SetPolyG4((u8 *)D_80056B18 + 0x58);
        *(u8 *)((u8 *)D_80056B18 + 0x5F) |= 2;
        Gfx_AddPrimByDepth(sp28, (u8 *)D_80056B18 + 0x58);
        D_80056B18 = (u8 *)D_80056B18 + 0x7C;
    }
}

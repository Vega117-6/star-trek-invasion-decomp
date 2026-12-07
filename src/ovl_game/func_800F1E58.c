/** Hud_DrawTriangleF3 @ 0x800F1E58 (GAME.OVL) [confirmed]
 * Writes a POLY_F3 (code 0x20/0x22) with a base vertex and two offsets; direct AddPrim if the depth is -1,
 * otherwise x01d06c for depth.
 */
#include "common.h"

extern void *D_80056B18;
extern s32 D_80056B1C;

s32 AddPrim(s32, void *);
s32 Gfx_AddPrimByDepth(s32, void *);

void Hud_DrawTriangleF3(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    u8 *prim;

    if (arg8 >= -1) {
        prim = D_80056B18;
        D_80056B18 = prim + 0x14;
        *(s16 *)(prim + 0xC) = arg1 + arg3;
        *(s16 *)(prim + 0xE) = arg2 + arg4;
        *(s16 *)(prim + 0x10) = arg1 + arg5;
        *(s16 *)(prim + 0x12) = arg2 + arg6;
        prim[3] = 4;
        *(s16 *)(prim + 0x8) = arg1;
        *(s16 *)(prim + 0xA) = arg2;
        *(s32 *)(prim + 0x4) = arg0;
        prim[7] = 0x20;
        if (arg7 != 0) {
            prim[7] = 0x22;
        }
        if (arg8 == -1) {
            AddPrim(D_80056B1C, prim);
            return;
        }
        Gfx_AddPrimByDepth(arg8, prim);
    }
}

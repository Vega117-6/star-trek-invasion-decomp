#include "common.h"
/** Gfx_DrawLineG2 @ 0x80026AC8 (SLUS_009.24) [confirmed]
 * appends a LINE_G2 (setLineG2, 0x50; 0x52 if semi-transparent when param_6) between two points, with two
 * colours, into OT[param_5] with AddPrim.
 */

extern void *D_80056B18;
extern s32 D_80056B1C;
void AddPrim(s32, void *);

void Gfx_DrawLineG2(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 *prim;
    s32 value;

    prim = D_80056B18;
    D_80056B18 = prim + 0x14;
    *(s32 *)(prim + 4) = arg2;
    *(s32 *)(prim + 0xC) = arg3;
    *(s32 *)(prim + 8) = *arg0;
    value = *arg1;
    prim[3] = 4;
    prim[7] = 0x50;
    *(s32 *)(prim + 0x10) = value;
    if (arg5 != 0) {
        prim[7] = 0x52;
    }
    AddPrim(D_80056B1C + arg4 * 4, prim);
}

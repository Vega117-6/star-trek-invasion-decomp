/** Gfx_AddLineG2 @ 0x800A5214 (GAME.OVL) [confirmed]
 * Takes 0x14 bytes from the primitive buffer 80056b18, writes code 0x50 (setLineG2) with the same colour on both
 * vertices and adds it with AddPrim to the ordering table 80056b1c[param_6].
 */
#include "common.h"

s32 AddPrim(s32 ot, void *prim);
extern void *D_80056B18;
extern s32 D_80056B1C;

void Gfx_AddLineG2(s16 x0, s16 y0, s16 x1, s16 y1, s32 color, s32 ot) {
    void *prim;
    s32 base;
    s32 index;

    prim = D_80056B18;
    D_80056B18 = (u8 *)prim + 0x14;
    *(u8 *)((u8 *)prim + 3) = 4;
    *(s32 *)((u8 *)prim + 4) = color;
    *(s32 *)((u8 *)prim + 0xC) = color;
    *(u8 *)((u8 *)prim + 7) = 0x50;
    base = D_80056B1C;
    index = ot * 4;
    *(s16 *)((u8 *)prim + 0xA) = y0;
    *(s16 *)((u8 *)prim + 8) = x0;
    *(s16 *)((u8 *)prim + 0x10) = x1;
    *(s16 *)((u8 *)prim + 0x12) = y1;
    AddPrim(base + index, prim);
}

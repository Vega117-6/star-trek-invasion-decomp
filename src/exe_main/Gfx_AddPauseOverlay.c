#include "common.h"
/** Gfx_AddPauseOverlay @ 0x80029E0C (SLUS_009.24) [confirmed]
 * appends to the OT (ot+0x3074 and 0x3070, at the end) a DR_MODE (SetDrawMode) and a black TILE (code 0x60|2
 * semi-transparent) the size of the screen (0x8005C368 x 0x8005C36C); only caller Gfx_EndFrame when
 * 0x80058DDA!=0.
 */

extern void AddPrim(void *ot, void *prim);
extern s32 GetTPage(s32, s32, s32, s32);
extern void SetDrawMode(void *prim, s32, s32, s32, s32);
extern s32 D_800569B0;
u8 *D_80056B18;
extern u16 D_8005C368;
extern u16 D_8005C36C;
extern u8 *D_8005C468;

void Gfx_AddPauseOverlay(void) {
    u8 *prim;

    prim = D_80056B18;
    SetDrawMode(prim, 1, D_800569B0, GetTPage(0, 0, 0, 0) & 0xFFFF, 0);
    AddPrim(*(u8 **)(D_8005C468 + 0x70) + 0x3074, prim);
    prim = prim + 0xC;
    D_80056B18 = prim + 0x10;
    prim[3] = 3;
    prim[7] = 0x60;
    prim[4] = 0;
    prim[5] = 0;
    prim[6] = 0;
    *(s16 *)(prim + 8) = 0;
    *(s16 *)(prim + 0xA) = 0;
    *(u16 *)(prim + 0xC) = D_8005C368;
    *(u16 *)(prim + 0xE) = D_8005C36C;
    prim[7] = prim[7] | 2;
    AddPrim(*(u8 **)(D_8005C468 + 0x70) + 0x3070, prim);
}

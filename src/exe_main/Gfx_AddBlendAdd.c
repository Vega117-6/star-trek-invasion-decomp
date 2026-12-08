#include "common.h"
/** Gfx_AddBlendAdd @ 0x8002A368 (SLUS_009.24) [confirmed]
 * Appends a DR_MODE to OT[param_1] with GetTPage(0,1,0,0): semi-transparency mode 1 (additive).
 */

void AddPrim(s32 ot, void *prim);
s32 GetTPage(s32 mode, s32 tp, s32 x, s32 y);
void SetDrawMode(void *prim, s32 a1, s32 a2, s32 tpage, s32 a4);
extern s32 D_800569B0;
s32 D_80056B18;
s32 D_80056B1C;

void Gfx_AddBlendAdd(s32 arg0) {
    s32 prim;
    s32 cur;

    prim = D_80056B18;
    SetDrawMode((void *)prim, 1, D_800569B0, GetTPage(0, 1, 0, 0) & 0xFFFF, 0);
    cur = prim;
    prim += 0xC;
    AddPrim(D_80056B1C + arg0 * 4, (void *)cur);
    D_80056B18 = prim;
}

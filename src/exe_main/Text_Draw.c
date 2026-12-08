#include "common.h"
/** Text_Draw @ 0x8003237C (SLUS_009.24) [confirmed]
 * Font = 0x80056B68+font*0x10 (tpage +0,+2; clut +8,+10): Text_BuildSprites, then GetTPage + SetDrawMode
 * (DR_MODE from 0x80056B18) + AddPrim into OT index 0x80065FC0. Many callers.
 */

extern u8 *D_80056B68;
extern u8 *D_80056B18;
extern u8 *D_80056B1C;
extern s32 D_800569B0;
extern s32 D_80065FB0[];
extern s16 D_80065FC0;

extern s32 Text_BuildSprites(s32 *, s32, s32, s32);
extern s16 GetTPage(s32, s32, s32, s32);
extern void SetDrawMode(void *, s32, s32, s32, s32);
extern void AddPrim(void *, void *);

s32 Text_Draw(s32 arg0, s32 arg1, s32 arg2) {
    u8 *entry;
    s32 v;
    s16 tpage;
    u8 *prim;

    entry = D_80056B68 + D_80065FB0[0] * 0x10;
    v = (arg2 << 16) + arg1;
    v = Text_BuildSprites(D_80065FB0, arg0, v,
                                (*(s16 *)(entry + 0xA) << 6) | ((*(u16 *)(entry + 0x8) >> 4) & 0x3F));
    tpage = GetTPage(0, 1, *(s16 *)(entry + 0) & 0xFFC0, *(s16 *)(entry + 2) & 0xFF00);
    prim = D_80056B18;
    SetDrawMode(prim, 0, D_800569B0, tpage, 0);
    AddPrim(D_80056B1C + D_80065FC0 * 4, prim);
    prim += 0xC;
    D_80056B18 = prim;
    return v & 0xFFFF;
}

/** Gfx_AddSprite @ 0x8008A2B0 (FRONTEND.OVL) [confirmed]
 * Creates an SPRT (SetSprt, GetClut) from a sprite entry and a DR_MODE (GetTPage, SetDrawMode) and adds them
 * with AddPrim to the OT 0x80056B1C
 */
#include "common.h"

typedef struct {
    s32 tag;
    volatile s32 rgbc;
    s32 xy;
    u8 u0;
    u8 v0;
    u16 clut;
    u16 w;
    u16 h;
} SprtPrim;

typedef struct {
    s32 xy;
    s32 rgbc;
} SprtWords;

void SetSprt(void *p);
s32 GetClut(s32 x, s32 y);
void AddPrim(s32 ot, void *prim);
s32 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void SetDrawMode(void *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
extern u8 *D_80056B18;
extern volatile s32 D_80056B1C;
extern s32 D_800569B0;

void Gfx_AddSprite(u16 *tex, s32 x, s32 y, s32 color, s32 otz) {
    SprtPrim *prim;
    SprtWords words;
    u8 *mode;
    s16 tpage;

    prim = (SprtPrim *)D_80056B18;
    D_80056B18 = (u8 *)prim + 0x14;
    SetSprt(prim);
    prim->clut = GetClut(((s16 *)tex)[4], ((s16 *)tex)[5]);
    words.rgbc = color + 0x66000000;
    words.xy = x + (y << 16);
    prim->xy = words.xy;
    prim->w = tex[2] * 4;
    prim->h = tex[3];
    prim->u0 = ((u8 *)tex)[0] * 4;
    prim->v0 = tex[1];
    prim->rgbc = words.rgbc;
    AddPrim(D_80056B1C + otz * 4, prim);
    tpage = GetTPage(0, 1, ((s16 *)tex)[0] & 0xFFC0, ((s16 *)tex)[1] & 0xFF00);
    mode = D_80056B18;
    SetDrawMode(mode, 0, D_800569B0, tpage, 0);
    AddPrim(D_80056B1C + otz * 4, mode);
    mode += 0xC;
    D_80056B18 = mode;
}

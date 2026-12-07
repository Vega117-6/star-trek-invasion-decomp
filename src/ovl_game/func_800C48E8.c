/** Gfx_DrawSpriteFT4 @ 0x800C48E8 (GAME.OVL) [confirmed]
 * Sole caller PauseMenu_DrawBackground: POLY_FT4 (len 9, code 0x2c or 0x2e semi-transparent if param_10) from a
 * 16-byte entry of 80056b68 (UV, CLUT, tpage) with flip param_6/param_7, written to 80056b18 (+0x28) and AddPrim
 * into ordering table 80056b1c+param_9*4.
 */
#include "common.h"

typedef struct SpriteDef {
    u16 tex;
    u8 v;
    u8 flags;
    s16 width;
    s16 height;
    u16 clutX;
    u16 clutY;
    u16 padC;
    u16 padE;
} SpriteDef;

typedef struct PolyFT4 {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} PolyFT4;

void AddPrim(void *ot, void *prim);
extern PolyFT4 *D_80056B18;
extern u32 *D_80056B1C;
extern SpriteDef *D_80056B68;

void Gfx_DrawSpriteFT4(s32 idx, s32 x, s32 y, s32 w, s32 h, s32 flipX, s32 flipY, s32 color, s32 depth, s32 semi) {
    PolyFT4 *prim;
    SpriteDef *spr;
    s32 u1, v0, v1;
    s32 top;
    u16 f;
    u16 t;
    s32 tp;
    s32 tb;

    prim = D_80056B18;
    spr = &D_80056B68[idx];
    D_80056B18 = prim + 1;
    idx = (spr->tex & 0x3F) * 4;
    u1 = idx + spr->width * 4 - 1;
    top = spr->v;
    if (flipX) {
        idx ^= u1;
        u1 ^= idx;
        idx ^= u1;
    }
    v0 = top;
    v1 = v0 + spr->height - 1;
    if (v1 >= 0x100) {
        v1 = 0xFF;
    }
    if (flipY) {
        v0 ^= v1;
        v1 ^= v0;
        v0 ^= v1;
    }
    prim->uv0 = idx + (v0 << 8);
    prim->uv1 = u1 + (v0 << 8);
    prim->uv2 = idx + (v1 << 8);
    prim->uv3 = u1 + (v1 << 8);
    prim->x0 = x;
    prim->y0 = y;
    prim->x1 = x + w;
    prim->y1 = y;
    prim->x2 = x;
    prim->y2 = y + h;
    prim->x3 = x + w;
    prim->y3 = y + h;
    *(s32 *)&prim->r0 = color;
    prim->clut = (spr->clutY << 6) | ((spr->clutX >> 4) & 0x3F);
    f = *(u16 *)&spr->v;
    t = spr->tex;
    *((u8 *)prim + 3) = 9;
    prim->code = 0x2C;
    tp = (f >> 4) & 0x10;
    tb = ((t & 0x3FF) >> 6) | 0x20;
    prim->tpage = tp | tb | ((f & 0x200) << 2);
    if (semi) {
        prim->code = 0x2E;
    }
    AddPrim(&D_80056B1C[depth], prim);
}

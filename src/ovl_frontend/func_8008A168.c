/** Gfx_AddSpriteRect @ 0x8008A168 (FRONTEND.OVL) [confirmed]
 * Builds a POLY_FT4 (len 9, code 0x2C or 0x2E if param_8 is semi-transparent) from a sprite descriptor
 * (u,v,w,h,clut) at the given x,y,w,h coordinates and appends it with AddPrim to OT 0x80056b1c+param_7*4; no
 * caller in the decompiled code
 */
#include "common.h"

typedef struct SpriteDef {
    u16 w0;
    u16 w2;
    s16 width;
    s16 height;
    u16 w8;
    u16 wA;
} SpriteDef;

typedef struct PrimFT4 {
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
    u16 pad2;
    s16 x3, y3;
    u16 uv3;
    u16 pad3;
} PrimFT4;

void AddPrim(void *ot, void *prim);
extern s32 *D_80056B1C;
extern PrimFT4 *D_80056B18;

void Gfx_AddSpriteRect(SpriteDef *spr, s32 x, s32 y, s32 w, s32 h, s32 color, s32 depth, s32 semi) {
    PrimFT4 *p;
    s32 u, x1;
    s32 v;
    s32 bottom;
    s32 tp;
    s32 tb;


    p = D_80056B18;
    D_80056B18 = p + 1;
    v = ((u8 *)spr)[2];
    bottom = v + spr->height;
    u = (spr->w0 & 0x3F) << 2;
    x1 = u + spr->width * 4 - 1;
    if (bottom >= 0x100) {
        bottom = 0xFF;
    }
    p->uv0 = u + (v << 8);
    p->uv1 = x1 + (v << 8);
    p->uv2 = u + (bottom << 8);
    p->uv3 = x1 + (bottom << 8);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + w;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + h;
    p->x3 = x + w;
    p->y3 = y + h;
    *(s32 *)&p->r0 = color;
    p->clut = (spr->wA << 6) | ((spr->w8 >> 4) & 0x3F);
    tp = (spr->w2 >> 4) & 0x10;
    tb = ((spr->w0 & 0x3FF) >> 6) | 0x20;
    p->tpage = tp | tb | ((spr->w2 & 0x200) << 2);
    ((u8 *)p)[3] = 9;
    p->code = 0x2C;
    if (semi != 0) {
        p->code = 0x2E;
    }
    AddPrim(D_80056B1C + depth, p);
}

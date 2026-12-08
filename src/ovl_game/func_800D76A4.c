#include "common.h"
/** Gfx_SetSpriteFromAtlas @ 0x800D76A4 (GAME.OVL) [confirmed]
 * From a 16-byte atlas entry (DAT_80056B68: x,y,w,h,clutx,cluty) writes into a POLY_FT4 u/v (x*4, y, w*4-1,
 * h-1), clut (cluty<<6 | clutx>>4) and tpage (|0x20), with horizontal mirroring if param_3 != 0; only caller
 * Trail_Init.
 */

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u16 clutX;
    u16 clutY;
} AtlasEntry;

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 clut2;
    u8 u3, v3;
    u16 tpage2;
} SpriteUV;

void Gfx_SetSpriteFromAtlas(SpriteUV *dst, AtlasEntry *src, s32 flip) {
    u16 tpageY;
    u16 texX;
    s32 x;
    s32 u;
    s32 v;
    s32 t;

    dst->clut = (src->clutY << 6) | ((src->clutX >> 4) & 0x3F);
    tpageY = src->y;
    dst->tpage = 0x20 | ((tpageY >> 4) & 0x10) | ((src->x & 0x3FF) >> 6) | ((tpageY & 0x200) << 2);
    dst->clut2 = dst->clut;
    dst->tpage2 = dst->tpage;
    texX = src->x;
    v = *(u8 *)&src->y;
    x = texX & 0x3F;
    if (flip == 0) {
        u = x * 4;
        dst->u0 = u;
        dst->v0 = v;
        dst->u1 = u + *(u8 *)&src->w * 4 - 1;
        dst->v1 = v;
        dst->u2 = u;
        t = *(u8 *)&src->h - 1;
        dst->v2 = v + t;
        u += *(u8 *)&src->w * 4;
        u -= 1;
        dst->u3 = u;
        t = *(u8 *)&src->h - 1;
        dst->v3 = v + t;
    } else {
        u = x * 4;
        dst->u3 = u;
        dst->v3 = v;
        dst->u1 = u + *(u8 *)&src->w * 4 - 1;
        dst->v1 = v;
        dst->u2 = u;
        t = *(u8 *)&src->h - 1;
        dst->v2 = v + t;
        u += *(u8 *)&src->w * 4;
        u -= 1;
        dst->u0 = u;
        t = *(u8 *)&src->h - 1;
        dst->v0 = v + t;
    }
}

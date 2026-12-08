#include "common.h"
/** Gfx_AddSpriteFT4 @ 0x80071CF0 (GAME.OVL) [confirmed]
 * FT4 prim of 0x28 bytes at 80056b18: code 0x2c (0x2e if param_4, semi-transparent), len 9, UVs from the
 * descriptor (param_1[0]&0x3f)*4, param_5!=0 mirrors U, clut from [4]/[5], tpage from [0]/[1]; inserted with
 * Gfx_AddPrimByDepthLen; sole caller Reticle_DrawLeadMarker.
 */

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

void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern PrimFT4 *D_80056B18;

void Gfx_AddSpriteFT4(SpriteDef *spr, s32 *pts, s32 color, s32 semi, s32 flip, s32 depth) {
    PrimFT4 *p;
    s32 x0, x1;
    s32 y;
    s32 t;
    s32 tp;
    s32 tb;
    s32 r0, r1;

    p = D_80056B18;
    D_80056B18 = p + 1;
    t = spr->w0 & 0x3F;
    y = ((u8 *)spr)[2];
    if (flip != 0) {
        x0 = (t << 2) + (spr->width << 2) - 1;
        x1 = t << 2;
    } else {
        x0 = t * 4;
        x1 = x0 + spr->width * 4 - 1;
    }
    r0 = y << 8;
    r1 = (y + spr->height - 1) << 8;
    p->uv0 = x0 + r0;
    p->uv1 = x1 + r0;
    p->uv2 = x0 + r1;
    p->uv3 = x1 + r1;
    p->x0 = pts[0];
    p->y0 = pts[1];
    p->x1 = pts[2];
    p->y1 = pts[3];
    p->x2 = pts[4];
    p->y2 = pts[5];
    p->x3 = pts[6];
    p->y3 = pts[7];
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
    Gfx_AddPrimByDepthLen(depth, p, 0x09000000);
}

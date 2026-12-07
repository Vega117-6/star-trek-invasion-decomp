/** Gfx_DrawSprite @ 0x80025D64 (SLUS_009.24) [confirmed]
 * writes a POLY_FT4 (code 0x2C|2 semi-transparent, 9 words) centred at (param_2,param_3): width 2*param_4,
 * height param_4, UV/clut/tpage from structure param_1 (+0..0x14), colour param_5, depth param_6 via
 * Gfx_AddPrimByDepth; only caller Obj_DrawLightPoints.
 */
#include "common.h"

extern u8 *D_80056B18;
extern void Gfx_AddPrimByDepth(s32 depth, u8 *prim, s32 sortY);

void Gfx_DrawSprite(s32 *src, s32 x, s32 y, s32 size, s32 color, s32 depth) {
    u8 *prim;
    u8 *cur;
    s32 half;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 tag;

    prim = D_80056B18;
    *(s16 *)(prim + 0xC) = (s16)src[2];
    *(s16 *)(prim + 0x14) = (s16)src[3];
    *(s16 *)(prim + 0x1C) = (s16)src[4];
    *(s16 *)(prim + 0x24) = (s16)src[5];
    *(s16 *)(prim + 0xE) = (s16)src[1];
    tag = src[0];
    *(s32 *)(prim + 4) = color;
    prim[3] = 9;
    cur = D_80056B18;
    left = x - size;
    half = size >> 1;
    top = y - half;
    right = x + size;
    bottom = y + half;
    *(s16 *)(prim + 8) = (s16)left;
    *(s16 *)(prim + 0xA) = (s16)top;
    *(s16 *)(prim + 0x10) = (s16)right;
    *(s16 *)(prim + 0x12) = (s16)top;
    *(s16 *)(prim + 0x18) = (s16)left;
    *(s16 *)(prim + 0x1A) = (s16)bottom;
    *(s16 *)(prim + 0x20) = (s16)right;
    *(s16 *)(prim + 0x22) = (s16)bottom;
    *(s16 *)(prim + 0x16) = (s16)tag;
    cur[7] = 0x2C;
    D_80056B18[7] = D_80056B18[7] | 2;
    Gfx_AddPrimByDepth(depth, D_80056B18, bottom);
    D_80056B18 += 0x28;
}

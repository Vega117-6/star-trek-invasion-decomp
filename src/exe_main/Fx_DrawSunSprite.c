/** Fx_DrawSunSprite @ 0x8002406C (SLUS_009.24) [confirmed]
 * sun sprite as 4 POLY_FT4 (0x2C, 0x2E if param_5), one per mirrored quadrant; vertices computed on the CPU with
 * rsin/rcos rotated by angle param_7 around the screen point param_2; texture side = width*param_6>>8; 16-byte
 * descriptor (tpage from word0/1, clut from +8/+0xA, UV from +2/+4/+6) at param_1 = *0x80056B68+0x10 (index 1);
 * AddPrim into OT[param_3] (fixed 0xC17 from Fx_DrawSuns), colour param_4 (0x402525 if fully visible); only
 * caller Fx_DrawSuns.
 */
#include "common.h"

typedef struct SunSprite {
    u16 word0;
    u16 word2;
    s16 width;
    s16 height;
    u16 clutX;
    s16 clutY;
} SunSprite;

typedef struct Pos2 {
    u16 x;
    u16 y;
} Pos2;

typedef struct Prim {
    u8 pad0[3];
    u8 len;
    s32 rgbc;
    s16 x0;
    s16 y0;
    s16 uv0;
    u16 clut;
    s16 x1;
    s16 y1;
    s16 uv1;
    u16 tpage;
    s16 x2;
    s16 y2;
    s16 uv2;
    s16 pad1E;
    s16 x3;
    s16 y3;
    s16 uv3;
    s16 pad26;
} Prim;

void AddPrim(s32 *ot, Prim *prim);
s32 rcos(s32 angle);
s32 rsin(s32 angle);

extern Prim *D_80056B18;
extern s32 *D_80056B1C;

void Fx_DrawSunSprite(SunSprite *sprite, Pos2 *pos, s32 slot, s32 rgbc, s32 semiTrans, s32 scale, s32 angle) {
    s32 corner[4][4];
    s32 i;
    s32 h;
    s32 w;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 u0;
    s32 u1;
    s32 va;
    s32 vb;
    s32 clut;
    s32 tpage;
    s32 tp;
    s32 sinv;
    s32 cosv;
    Prim *prim;
    s32 *c;
    s32 flip;

    w = sprite->width * 4;
    h = sprite->height;
    y0 = (u8)sprite->word2;
    x0 = (sprite->word0 & 0x3F) * 4;
    x1 = x0 + w - 1;
    y1 = y0 + h - 1;
    if (scale != 0) {
        w = (w * scale) >> 8;
    }
    h = w;
    corner[0][0] = 0;
    corner[0][1] = 0;
    corner[0][2] = -h;
    corner[0][3] = -h;
    corner[1][0] = 1;
    corner[1][1] = 0;
    corner[1][2] = 0;
    corner[1][3] = -h;
    corner[2][0] = 0;
    corner[2][1] = 1;
    corner[2][2] = -h;
    corner[2][3] = 0;
    corner[3][0] = 1;
    corner[3][1] = 1;
    corner[3][2] = 0;
    corner[3][3] = 0;
    c = &corner[0][0];
    clut = (sprite->clutY << 6) | ((sprite->clutX >> 4) & 0x3F);
    tp = ((sprite->word2 >> 4) & 0x10); tpage = tp | 0x20 | ((sprite->word0 & 0x3FF) >> 6) | ((sprite->word2 & 0x200) << 2);
    for (i = 0; i < 4; i++) {
        prim = D_80056B18;
        flip = c[0];
        D_80056B18 = prim + 1;
        if (flip != 0) {
            u0 = x1;
            u1 = x0;
        } else {
            u0 = x0;
            u1 = x1;
        }
        if (c[1] != 0) {
            vb = y0;
            va = y1;
        } else {
            va = y0;
            vb = y1;
        }
        prim->uv0 = u0 + (va << 8);
        prim->uv1 = u1 + (va << 8);
        prim->uv2 = u0 + (vb << 8);
        prim->uv3 = u1 + (vb << 8);
        sinv = rsin(angle);
        cosv = rcos(angle);
        prim->x0 = pos->x + ((cosv * c[2]) >> 12) - ((sinv * c[3]) >> 12);
        prim->y0 = pos->y + ((sinv * c[2]) >> 13) + ((cosv * c[3]) >> 13);
        prim->x1 = pos->x + ((cosv * (c[2] + w)) >> 12) - ((sinv * c[3]) >> 12);
        prim->y1 = pos->y + ((sinv * (c[2] + w)) >> 13) + ((cosv * c[3]) >> 13);
        prim->x2 = pos->x + ((cosv * c[2]) >> 12) - ((sinv * (c[3] + h)) >> 12);
        prim->y2 = pos->y + ((sinv * c[2]) >> 13) + ((cosv * (c[3] + h)) >> 13);
        prim->x3 = pos->x + ((cosv * (c[2] + w)) >> 12) - ((sinv * (c[3] + h)) >> 12);
        prim->y3 = pos->y + ((sinv * (c[2] + w)) >> 13) + ((cosv * (c[3] + h)) >> 13);
        prim->rgbc = rgbc;
        prim->clut = clut;
        prim->tpage = tpage;
        prim->len = 9;
        *((u8 *)prim + 7) = 0x2C;
        if (semiTrans != 0) {
            *((u8 *)prim + 7) = 0x2E;
        }
        c += 4;
        AddPrim(D_80056B1C + slot, prim);
    }
}

#include "common.h"
/** Gfx_GetSpriteInfo @ 0x80025C48 (SLUS_009.24) [confirmed]
 * from the 16-byte descriptor of the image table *0x80056B68 [param_2] derives tpage (getTPage), clut (getClut,
 * layout y<<6|x>>4) and the four UV coordinates into param_1[0..5].
 */

typedef struct {
    u16 x;
    u16 y;
    s16 w;
    s16 h;
    u16 cx;
    s16 cy;
    s32 pad;
} SpriteDef;

typedef struct {
    s32 tpage;
    s32 clut;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;
} SpriteInfo;

extern SpriteDef *D_80056B68;
void Gfx_GetSpriteInfo(SpriteInfo *out, s32 index) {
    SpriteDef *s = &D_80056B68[index];
    s32 v = *(u8 *)&s->y;
    s32 x, u, vs, t, tp;
    u16 y;

    x = (s->x & 0x3F) << 2;
    u = x;
    vs = v << 8;
    out->uv0 = x + vs;
    x = u + s->w * 4 - 1;
    out->uv1 = x + vs;
    v -= 1;
    t = v + s->h;
    t <<= 8;
    out->uv2 = u + t;
    u += s->w * 4;
    x = u - 1;
    t = v + s->h;
    t <<= 8;
    out->uv3 = x + t;
    y = s->y;
    tp = (y >> 4) & 0x10;
    tp |= ((s->x & 0x3FF) >> 6) | 0x20;
    tp |= (y & 0x200) << 2;
    out->tpage = tp;
    out->clut = (s->cy << 6) | ((s->cx >> 4) & 0x3F);
}

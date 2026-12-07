/** Fx_DrawScreenLineQuad @ 0x800D6DF0 (GAME.OVL) [confirmed]
 * Thick segment in screen space: args (A xy short[2], B xy short[2], z1, z2, color+code word, scale). Exits if
 * z1<=100 or z2<=100 or the segment is entirely off screen (DAT_8005c368/8005c36c). Emits a POLY_FT4 (9 words,
 * 0x28 bytes, Gfx_AddPrimByDepthLen(z1,..,0x9000000)) with the code supplied by the caller (Trail_DrawAll passes
 * 0x2e = semi-transparent FT4), UV from sprite g8011df40 (atlas DAT_80056b68+0xe30). Width at the two ends =
 * 0x800000/z (max 0x1000)*scale>>8, perpendicular direction from the 32x32 table of short pairs DAT_80056bf0
 * indexed by |dx|,|dy| rescaled below 32: all CPU, no GTE (points arrive already projected). Callers:
 * Trail_DrawAll, Beam_DrawFlares, Proj_DrawClass5/6, Projectile_DrawModel.
 */
#include "common.h"

typedef struct LinePrim {
    u32 tag;
    u32 color;
    s16 x0, y0;
    u32 c0;
    s16 x1, y1;
    u32 c1;
    s16 x2, y2;
    u32 c2;
    s16 x3, y3;
    u32 c3;
} LinePrim;

extern LinePrim *D_80056B18;
extern s16 *D_80056BF0;
extern s16 D_8005C368;
extern s16 D_8005C36C;
extern s32 D_8011DF40[4];
s32 Gfx_AddPrimByDepthLen(s32, void *, s32, s32);

s32 Fx_DrawScreenLineQuad(s16 *p1, s16 *p2, s32 depth1, s32 depth2, s32 color, s32 scale) {
    s32 dx, dy, signX, signY, w1, w2, ta, tb, tc, td;
    s16 *dir;
    LinePrim *p;

    signX = 1;
    signY = 1;
    if (depth1 < 0x65) {
        return 0;
    }
    if (depth2 < 0x65) {
        return 0;
    }
    if (p1[0] < 0 && p2[0] < 0) {
        return 0;
    }
    if (p1[0] > D_8005C368 && p2[0] > D_8005C368) {
        return 0;
    }
    if (p1[1] < 0 && p2[1] < 0) {
        return 0;
    }
    if (p1[1] > D_8005C36C && p2[1] > D_8005C36C) {
        return 0;
    }
    dx = p1[0] - p2[0];
    dy = p1[1] - p2[1];
    if (dx < 0) {
        dx = -dx;
        signX = -1;
    }
    if (dy < 0) {
        dy = -dy;
        signY = -1;
    }
    while ((dx | dy) >= 0x20) {
        dx >>= 1;
        dy >>= 1;
    }
    w1 = 0x800000 / depth1;
    w2 = 0x800000 / depth2;
    dir = D_80056BF0 + ((dx << 5) + dy) * 2;
    if (w1 > 0x1000) {
        w1 = 0x1000;
    }
    if (w2 > 0x1000) {
        w2 = 0x1000;
    }
    ta = (signX * w1 * scale) >> 8;
    tb = (signY * w1 * scale) >> 8;
    tc = (signX * w2 * scale) >> 8;
    td = (signY * w2 * scale) >> 8;
    p = D_80056B18;
    p->c0 = D_8011DF40[0];
    p->c1 = D_8011DF40[1];
    p->c2 = D_8011DF40[2];
    p->c3 = D_8011DF40[3];
    p->x0 = p1[0] + ((dir[0] * ta) >> 17);
    p->y0 = p1[1] + ((dir[1] * tb) >> 18);
    p->x1 = p1[0] + ((-dir[1] * ta) >> 17);
    p->y1 = p1[1] + ((dir[0] * tb) >> 18);
    p->x2 = p2[0] + ((dir[1] * tc) >> 17);
    p->y2 = p2[1] + ((-dir[0] * td) >> 18);
    p->x3 = p2[0] + ((-dir[0] * tc) >> 17);
    p->y3 = p2[1] + ((-dir[1] * td) >> 18);
    p->color = color;
    w1 = Gfx_AddPrimByDepthLen(depth1, p, 0x09000000, w2);
    D_80056B18 = (LinePrim *)((u8 *)D_80056B18 + 0x28);
    return w1;
}

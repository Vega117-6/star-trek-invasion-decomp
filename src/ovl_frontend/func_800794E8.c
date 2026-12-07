/** Tween_ApplyPosition @ 0x800794E8 (FRONTEND.OVL) [confirmed]
 * Tween_Step and writes the 4 vertices of the primitive (POLY_F4 or POLY_FT4 layout depending on bit 4 of the
 * code)
 */
#include "common.h"

struct TweenState {
    s32 x;
    u8 pad4[8];
    s32 y;
    u8 pad10[0xC];
    u16 w;
    u16 h;
};
struct Sprite {
    u8 pad0[7];
    u8 flags;
    s16 s8;
    s16 sA;
    s16 sC;
    s16 sE;
    s16 s10;
    s16 s12;
    s16 s14;
    s16 s16;
    s16 s18;
    s16 s1A;
    s16 s1C;
    s16 s1E;
    s16 s20;
    s16 s22;
};
s32 Tween_Step(struct TweenState *);

s32 Tween_ApplyPosition(struct Sprite *spr, struct TweenState *tw) {
    s32 ret;
    s32 x;
    s32 y;
    s16 v;
    s16 px;
    s16 py;

    ret = Tween_Step(tw);
    x = (tw->x + 0x8000) >> 16;
    px = x;
    y = (tw->y + 0x8000) >> 16;
    py = y;
    if (spr->flags & 4) {
        spr->s18 = px;
        spr->s8 = px;
        v = tw->w + x;
        spr->s12 = py;
        spr->sA = py;
        spr->s20 = v;
        spr->s10 = v;
        v = tw->h + y;
        spr->s22 = v;
        spr->s1A = v;
    } else {
        spr->s10 = px;
        spr->s8 = px;
        v = tw->w + x;
        spr->sE = py;
        spr->sA = py;
        spr->s14 = v;
        spr->sC = v;
        v = tw->h + y;
        spr->s16 = v;
        spr->s12 = v;
    }
    return ret;
}

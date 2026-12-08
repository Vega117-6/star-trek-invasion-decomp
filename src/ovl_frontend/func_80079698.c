#include "common.h"
/** Tween_ApplySize @ 0x80079698 (FRONTEND.OVL) [confirmed]
 * Tween_Step, then for x and for y a switch on 6 modes (+0x1C, +0x20 plus 3 if prim+7 bit 4 is clear) that moves
 * the polygon edges (offsets 8..0x22) from left, right or center; callers WidgetAnim_Size and
 * WidgetAnim_SizeSelectable
 */

typedef struct Tween {
    s32 xAccum;
    s32 pad04[2];
    s32 yAccum;
    s32 pad10[3];
    s16 xMode;
    s16 xBase;
    s16 yMode;
    s16 yBase;
} Tween;

typedef struct V8 { s16 x, y, u, v; } V8;
typedef struct V4 { s16 x, y; } V4;

typedef struct Quad2 {
    u8 pad00[7];
    u8 flags;
    V4 b[4];
} Quad2;

typedef struct Quad {
    u8 pad00[7];
    u8 flags;
    V8 a[4];
} Quad;

s32 Tween_Step(Tween *t);

s32 Tween_ApplySize(Quad *q, Tween *t) {
    s32 ret;
    u16 dx, dy;
    s16 off;
    Quad2 *r;
    s16 v;

    ret = Tween_Step(t);
    r = (Quad2 *)q;
    dx = (u32)(t->xAccum + 0x8000) >> 16;
    dy = (u32)(t->yAccum + 0x8000) >> 16;
    off = (r->flags & 4) ? 0 : 3;

    switch (t->xMode + off) {
    case 0:
        q->a[0].x = q->a[2].x = t->xBase;
        q->a[1].x = q->a[3].x = t->xBase + dx;
        break;
    case 1:
        q->a[1].x = q->a[3].x = t->xBase;
        q->a[0].x = q->a[2].x = t->xBase - dx;
        break;
    case 2:
        q->a[1].x = q->a[3].x = dx + (q->a[0].x = q->a[2].x = t->xBase - ((s16)dx >> 1));
        break;
    case 3:
        r->b[0].x = r->b[2].x = t->xBase;
        r->b[1].x = r->b[3].x = t->xBase + dx;
        break;
    case 4:
        r->b[1].x = r->b[3].x = t->xBase;
        r->b[0].x = r->b[2].x = t->xBase - dx;
        break;
    case 5:
        r->b[1].x = r->b[3].x = dx + (r->b[0].x = r->b[2].x = t->xBase - ((s16)dx >> 1));
        break;
    }

    switch (off + t->yMode) {
    case 0:
        q->a[0].y = q->a[1].y = t->yBase;
        q->a[2].y = q->a[3].y = t->yBase + dy;
        break;
    case 1:
        q->a[2].y = q->a[3].y = t->yBase;
        q->a[0].y = q->a[1].y = t->yBase - dy;
        break;
    case 2:
        q->a[2].y = q->a[3].y = dy + (q->a[0].y = q->a[1].y = t->yBase - ((s16)dy >> 1));
        break;
    case 3:
        r->b[0].y = r->b[1].y = t->yBase;
        r->b[2].y = r->b[3].y = t->yBase + dy;
        break;
    case 4:
        r->b[2].y = r->b[3].y = t->yBase;
        r->b[0].y = r->b[1].y = t->yBase - dy;
        break;
    case 5:
        r->b[2].y = r->b[3].y = dy + (r->b[0].y = r->b[1].y = t->yBase - ((s16)dy >> 1));
        break;
    }
    return ret;
}

#include "common.h"
/** Widget_BuildSprite @ 0x800783BC (FRONTEND.OVL) [confirmed]
 * Builds a POLY_FT4 (SetPolyFT4, SetShadeTex, SetSemiTrans from flags 8/4) from a sprite entry (tpage, clut, uv,
 * w, h) at the widget position and copies it into the second buffer
 */

typedef struct { s32 w[16]; } Blk64;
typedef struct {
    u8 pad0[4];
    s32 color;
    s16 x0; s16 y0; u8 u0; u8 v0; u16 clut;
    s16 x1; s16 y1; u8 u1; u8 v1; u16 tpage;
    s16 x2; s16 y2; u8 u2; u8 v2; u16 pad1;
    s16 x3; s16 y3; u8 u3; u8 v3;
} Prim;
typedef struct {
    u8 pad0[8];
    Prim *prim;
    Blk64 *dst;
    u8 pad1[0xC];
    u16 w; u16 h;
} Obj;
typedef struct {
    u16 flags; u16 pad2;
    u16 x; u16 y;
    u8 pad8[4];
    Obj *obj;
} Widget;
typedef struct {
    u16 tpage; u16 clut;
    u16 w; u16 h;
    u8 u; u8 v;
} SpriteDef;

void SetPolyFT4(void *);
void SetSemiTrans(void *, s32);
void SetShadeTex(void *, s32);

void Widget_BuildSprite(Widget *w, SpriteDef *def) {
    Obj *obj;
    Prim *prim;
    u16 sw, sh;
    s16 u, v;
    u16 x, y;
    s16 x1, y1;
    obj = w->obj;
    prim = obj->prim;
    prim->color = 0x808080;
    SetPolyFT4(prim);
    if (!(w->flags & 8)) SetShadeTex(prim, 1);
    if (w->flags & 4) SetSemiTrans(prim, 1);
    prim->clut = def->clut;
    prim->tpage = def->tpage;
    u = def->u;
    sw = def->w;
    v = def->v;
    sh = def->h;
    prim->u0 = prim->u2 = u;
    prim->v0 = prim->v1 = v;
    u += sw;
    if (u >= 0x100) u = 0xFF;
    v += sh;
    if (v >= 0x100) v = 0xFF;
    prim->u1 = prim->u3 = u;
    prim->v2 = prim->v3 = v;
    x = w->x;
    y = w->y;
    x1 = x + sw;
    y1 = y + sh;
    prim->x2 = x;
    prim->x0 = x;
    prim->y1 = y;
    prim->y0 = y;
    prim->x3 = x1;
    prim->x1 = x1;
    prim->y3 = y1;
    prim->y2 = y1;
    *w->obj->dst = *(Blk64 *)prim;
    obj->w = sw;
    obj->h = sh;
}

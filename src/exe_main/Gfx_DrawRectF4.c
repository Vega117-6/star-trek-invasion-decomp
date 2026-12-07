/** Gfx_DrawRectF4 @ 0x8002A23C (SLUS_009.24) [confirmed]
 * Builds a rectangular POLY_F4 (setPolyF4 0x28, 0x2A semi-transparent) at x,y,w,h with colour param_5 from the
 * 2D buffer in scratchpad 0x1F8001C8, and adds it with AddPrim to param_7.
 */
#include "common.h"

typedef struct {
    u8 pad0[3];
    u8 len;
    s32 rgb;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 x3;
    s16 y3;
} RectPrimF4;

RectPrimF4 *D_80056B18;
extern void AddPrim(s32, void *);

void Gfx_DrawRectF4(s32 x, s32 y, s32 w, s32 h, s32 rgb, s32 semiTrans, s32 ot) {
    RectPrimF4 *prim = D_80056B18;
    D_80056B18 = prim + 1;
    prim->x0 = x;
    prim->y0 = y;
    prim->x1 = x + w;
    prim->y1 = y;
    prim->x2 = x;
    prim->y2 = y + h;
    prim->x3 = x + w;
    prim->y3 = y + h;
    prim->rgb = rgb;
    prim->len = 5;
    ((u8 *)prim)[7] = 0x28;
    if (semiTrans != 0) {
        ((u8 *)prim)[7] = 0x2A;
    }
    AddPrim(ot, prim);
}

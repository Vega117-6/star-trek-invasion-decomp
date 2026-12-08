#include "common.h"
/** Hud_DrawQuadF4 @ 0x800F1DAC (GAME.OVL) [confirmed]
 * Writes a POLY_F4 (code 0x28, 0x2A if semi-transparent) with a base vertex and three offsets into the primitive
 * buffer 0x80056B18 and calls AddPrim on 0x80056B1C.
 */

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
} HudPrimF4;

extern HudPrimF4 *D_80056B18;
extern s32 D_80056B1C;
extern void AddPrim(s32, void *);

void Hud_DrawQuadF4(s32 rgb, s32 x, s32 y, s32 dx1, s32 dy1, s32 dx2, s32 dy2, s32 dx3, s32 dy3, s32 semiTrans) {
    HudPrimF4 *prim = D_80056B18;
    D_80056B18 = prim + 1;
    prim->x0 = x;
    prim->y0 = y;
    prim->x1 = x + dx1;
    prim->y1 = y + dy1;
    prim->x2 = x + dx2;
    prim->y2 = y + dy2;
    prim->x3 = x + dx3;
    prim->y3 = y + dy3;
    prim->rgb = rgb;
    prim->len = 5;
    ((u8 *)prim)[7] = 0x28;
    if (semiTrans != 0) {
        ((u8 *)prim)[7] = 0x2A;
    }
    AddPrim(D_80056B1C, prim);
}

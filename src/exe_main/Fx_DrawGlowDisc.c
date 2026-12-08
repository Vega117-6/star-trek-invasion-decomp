#include "common.h"
/** Fx_DrawGlowDisc @ 0x8002352C (SLUS_009.24) [confirmed]
 * 2D luminous fan disc computed on the CPU (rsin/rcos, y at half radius: 2:1 ellipse): params (screen x,y, OT
 * depth, radius, edge colour param_5, centre colour param_6, semi-transparent param_7); 16 segments (8 if
 * radius<0x1c, 4 if <4); radius<100: one POLY_G3 (0x30, 0x32 if semi-transparent) per segment, centre param_6 /
 * edge param_5; radius>=100: per segment a G3 from centre to an inner ring at half radius (mid colour), plus a
 * POLY_G4 (0x38/0x3A) from inner ring to edge; Gfx_AddPrimByDepth(depth); only caller Proj_UpdateHoming (edge 0
 * = black, coloured centre, semi-transparent, only 7 frames out of 8 for the twinkle).
 */

typedef struct Prim {
    u32 tag;
    u32 c0;
    s16 x0, y0;
    u32 c1;
    s16 x1, y1;
    u32 c2;
    s16 x2, y2;
    u32 c3;
    s16 x3, y3;
} Prim;

extern Prim *D_80056B18;
s32 rsin(s32);
s32 rcos(s32);
void Gfx_AddPrimByDepth(s32, void *);

void Fx_DrawGlowDisc(s32 x, s32 y, s32 depth, s32 radius, s32 colorA, s32 colorB, s32 semi) {
    s32 i, step, dx0, dy0, dx1, dy1;
    s32 inner, sx, sy, innerColor, steps;
    s32 ix0, iy0, angle, ra, ga, ba;
    Prim *p;
    s32 nx, ny, cs;
    s16 oy, ox;

    dx0 = (rsin(0) * radius) >> 12;
    dy0 = (rcos(0) * radius) >> 13;
    ix0 = 0;
    iy0 = 0;
    angle = 0;
    inner = 0;
    innerColor = 0;
    if (radius >= 100) {
        inner = radius >> 1;
        ix0 = (rsin(0) * inner) >> 12;
        iy0 = rcos(0);
        ra = colorA & 0xFF;
        ga = (colorA >> 8) & 0xFF;
        ba = (colorA >> 16) & 0xFF;
        ra = (ra + (colorB & 0xFF)) >> 1;
        ga = (ga + ((colorB >> 8) & 0xFF)) >> 1;
        ba = (ba + ((colorB >> 16) & 0xFF)) >> 1;
        innerColor = ra + (ga << 8) + (ba << 16);
        iy0 = (iy0 * inner) >> 13;
    }
    steps = 16;
    if (radius < 28) {
        steps = 8;
    }
    if (radius < 4) {
        steps >>= 1;
    }
    step = 0x1000 / steps;
    for (i = 0; i < steps; i++) {
        angle += step;
        dx1 = (rsin(angle) * radius) >> 12;
        dy1 = (rcos(angle) * radius) >> 13;
        if (radius < 100) {
            p = D_80056B18;
            p->x0 = x;
            p->y0 = y;
            D_80056B18 = (Prim *)((u8 *)p + 0x1C);
            p->x1 = x + dx0;
            p->y1 = y + dy0;
            p->x2 = x + dx1;
            p->y2 = y + dy1;
            *(volatile u32 *)&p->c0 = colorB;
            p->c1 = colorA;
            p->c2 = colorA;
            ((u8 *)p)[3] = 6;
            ((u8 *)p)[7] = 0x30;
            if (semi != 0) {
                ((u8 *)p)[7] = 0x32;
            }
            Gfx_AddPrimByDepth(depth, p);
        } else {
            sx = (rsin(angle) * inner) >> 12;
            cs = rcos(angle);
            sy = (cs * inner) >> 13;
            p = D_80056B18;
            p->x0 = x;
            p->y0 = y;
            D_80056B18 = (Prim *)((u8 *)p + 0x1C);
            ox = x + ix0;
            p->x1 = ox;
            oy = y + iy0;
            p->y1 = oy;
            nx = x + sx;
            p->x2 = nx;
            *(volatile u32 *)&p->c0 = colorB;
            p->c1 = innerColor;
            p->c2 = innerColor;
            ((u8 *)p)[3] = 6;
            ((u8 *)p)[7] = 0x30;
            ny = y + sy;
            p->y2 = ny;
            if (semi != 0) {
                ((u8 *)p)[7] = 0x32;
            }
            Gfx_AddPrimByDepth(depth, p);
            p = D_80056B18;
            D_80056B18 = (Prim *)((u8 *)p + 0x24);
            p->x0 = x + dx0;
            p->y0 = y + dy0;
            p->x1 = x + dx1;
            p->y1 = y + dy1;
            p->x2 = ox;
            p->y2 = oy;
            p->x3 = nx;
            p->y3 = ny;
            
            *(volatile u32 *)&p->c0 = colorA;
            p->c1 = colorA;
            p->c2 = innerColor;
            p->c3 = innerColor;
            ((u8 *)p)[3] = 8;
            ((u8 *)p)[7] = 0x38;
            if (semi != 0) {
                ((u8 *)p)[7] = 0x3A;
            }
            Gfx_AddPrimByDepth(depth, p);
            ix0 = sx;
            iy0 = sy;
        }
        dx0 = dx1;
        dy0 = dy1;
    }
}

#include "common.h"
/** Reticle_DrawLeadMarker @ 0x800F51C8 (GAME.OVL) [confirmed]
 * With +0x30<1 draws a rotated square sprite with Gfx_AddSpriteFT4 (rsin/rcos on angle and angle+0x400, radius
 * +0x38*param_4) faded with Gfx_ScaleColor and, with param_5, the health bars; with +0x30 active draws 3 copies
 * converging on the point.
 */

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct Target {
    u8 pad0[0x38];
    s32 health;
} Target;

typedef struct Reticle {
    u8 pad0[0x18];
    Target *target;
    u8 pad1C[4];
    s16 rangeX;
    s16 rangeY;
    u8 pad24[4];
    s32 ring[3];
    u8 pad34[4];
    s16 size;
} Reticle;

typedef struct ColorSet {
    s32 c[3];
} ColorSet;

typedef struct Marker {
    s16 c[2];
    s32 pad1C;
    s16 d[2];
    s32 pad24;
    s32 v[8];
    s32 ring[4];
    ColorSet col;
} Marker;

s32 rsin(s32);
s32 rcos(s32);
s32 Gfx_ScaleColor(s32, s32);
void Gfx_AddSpriteFT4(s32 *, s32 *, s32, s32, s32, s32);
void Hud_DrawTargetHealthBars(Reticle *, s32, Marker *);
extern ColorSet D_8006CE1C;
extern s16 D_8005C36A;
extern s16 D_8005C36E;
extern s32 D_80119564;
extern s32 *D_80056B68;

u8 Reticle_DrawLeadMarker(Reticle *r, s16 *pt, s32 angle, s32 scale, s32 flag) {
    s32 i;
    s32 k;
    s32 sc;
    Marker m;
    s32 color;
    s32 a, b, c, d;
    s32 ry;

    k = 0;
    m.col = D_8006CE1C;
    color = 0;
    sc = scale * 16;
    if (sc >= 0x1000) {
        sc = 0xFFF;
    }
    if (r->ring[2] > 0) {
        m.d[0] = (pt[0] - D_8005C36A) / 550000;
        m.d[1] = (pt[1] - D_8005C36E) / 550000;
        m.ring[0] = r->ring[0];
        m.ring[1] = r->ring[1];
        m.ring[2] = r->ring[2];
        for (i = 0; i < 3; i++) {
            if (m.ring[i] >= 1 && m.ring[i] <= 7) {
                m.c[0] = pt[0] - (m.d[0] * m.ring[i]) / 550000;
                m.c[1] = pt[1] - (m.d[1] * m.ring[i]) / 550000;
                color = r->size + m.ring[i] * 18;
                a = (color * rsin(angle) * scale) >> 8;
                b = (color * rcos(angle) * scale) >> 8;
                angle += 0x100; angle += 0x100; angle += 0x100; angle += 0x100;
                c = (color * rsin(angle) * scale) >> 8;
                d = (color * rcos(angle) * scale) >> 8;
                m.v[0] = m.c[0] + ((a - b) >> 12);
                m.v[1] = m.c[1] - ((a + b) >> 13);
                m.v[6] = m.c[0] - ((a - b) >> 12);
                m.v[7] = m.c[1] + ((a + b) >> 13);
                m.v[2] = m.c[0] + ((c - d) >> 12);
                m.v[3] = m.c[1] - ((c + d) >> 13);
                m.v[4] = m.c[0] - ((c - d) >> 12);
                m.v[5] = m.c[1] + ((c + d) >> 13);
                color = Gfx_ScaleColor(m.col.c[k], sc);
                k++;
                Gfx_AddSpriteFT4(D_80056B68 + D_80119564 * 4, m.v, color, 1, 0, 0x1D4C);
            }
        }
        return color;
    }
    m.c[0] = pt[0];
    m.c[1] = pt[1];
    color = r->size;
    a = (color * rsin(angle) * scale) >> 8;
    b = (color * rcos(angle) * scale) >> 8;
    angle += 0x100; angle += 0x100; angle += 0x100; angle += 0x100;
    c = (color * rsin(angle) * scale) >> 8;
    d = (color * rcos(angle) * scale) >> 8;
    m.v[0] = m.c[0] + ((a - b) >> 12);
    m.v[1] = m.c[1] - ((a + b) >> 13);
    m.v[6] = m.c[0] - ((a - b) >> 12);
    m.v[7] = m.c[1] + ((a + b) >> 13);
    m.v[2] = m.c[0] + ((c - d) >> 12);
    m.v[3] = m.c[1] - ((c + d) >> 13);
    m.v[4] = m.c[0] - ((c - d) >> 12);
    m.v[5] = m.c[1] + ((c + d) >> 13);
    color = r->rangeX - ABS(pt[0] - D_8005C36A);
    ry = r->rangeY - ABS(pt[1] - D_8005C36E);
    if (ry < color) {
        color = ry;
    }
    if (color < 0x40) {
        if (color < 0) {
            color = 0;
            i = 0;
        }
        angle = (color << 7) >> 6;
        angle = angle + (angle << 8) + (angle << 16);
    } else {
        angle = 0x808080;
    }
    color = Gfx_ScaleColor(angle, sc);
    Gfx_AddSpriteFT4(D_80056B68 + D_80119564 * 4, m.v, color, 1, 0, 0x1D4C);
    if (flag != 0 && r->target->health <= 0) {
        Hud_DrawTargetHealthBars(r, angle, &m);
    }
    return color;
}

#include "common.h"
/** Fx_UpdateShockwaves @ 0x8010D034 (GAME.OVL) [confirmed]
 * Called by Fx_DrawAll. For the 5 active rings of 0x8012097C: (only DAT_80058DCC == 0) life--, radius +0x14 +=
 * growth +0x18, growth -= growth>>4; projected center with GTE (rtps, stsxy/stszotz, position reduced by one
 * shift if > 0x3FFF), then CPU: outer radius R = radius/(z<<(shift+2)) >> (+0x1C), alpha = life*0x1000/30, inner
 * radius = R - (R*alpha>>13), ellipse (y = rcos>>13 against rsin>>12 of x). 16 segments with angle from 0x100 at
 * stride 0x100, each a POLY_FT4 (0x28 bytes, tag 0x09000000) in Gfx_AddPrimByDepthLen(z), as a strip (shared
 * vertices copied to the next primitive), color Gfx_ScaleColor(+0x20, alpha) with code 0x2E, UV 0x8011DF20
 * (sprite from atlas+0x1210 loaded in Trail_Init). Manual clipping 0xFE00/0xFF00.
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y; } DVECTOR;
typedef struct {
    u32 tag;
    u32 rgbc;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u32 uv2;
    s16 x3, y3;
    u32 uv3;
} PolyFT4;
typedef struct {
    s32 x, y, z, w;
    s16 size;
    s16 life;
    s32 radius;
    s32 speed;
    s32 param;
    s32 color;
} Shockwave;

#define XY(p) (*(s32 *)&(p))

extern s32 Gfx_ScaleColor(s32 color, s32 scale);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern PolyFT4 *D_80056B18;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;
extern Shockwave *D_8012097C;
extern u32 D_8011DF20[4];

void Fx_UpdateShockwaves(void) {
    s32 d[3];
    SVECTOR sv;
    DVECTOR sxy;
    s32 flag;
    s32 otz[1];
    s32 m;
    s32 z;
    s32 shift;
    s32 outer;
    s32 inner;
    s32 scale;
    s32 color;
    s32 i;
    s32 j;
    s32 ang;
    Shockwave *r;

    gte_SetRotMatrix(&D_8005B400);
    gte_SetTransMatrix(&D_8005B400);
    for (j = 0, r = D_8012097C; j < 5; j++, r++) {
        if (r->life != 0) {
        if (D_80058DCC == 0) {
            r->life--;
            r->radius += r->speed;
            r->speed -= r->speed >> 4;
        }
        d[0] = r->x - *(s32 *)(g_CurrentCamera + 8);
        d[1] = r->y - *(s32 *)(g_CurrentCamera + 0xC);
        d[2] = r->z - *(s32 *)(g_CurrentCamera + 0x10);
        shift = 0;
        m = __builtin_abs(d[0]) | __builtin_abs(d[1]) | __builtin_abs(d[2]);
        while (m >= 0x4000) {
            m >>= 1;
            shift++;
        }
        sv.vx = d[0] >> shift;
        sv.vy = d[1] >> shift;
        sv.vz = d[2] >> shift;
        gte_ldv0(&sv);
        gte_rtps();
        gte_stsxy(&sxy);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(otz);
        if (otz[0] > 0) {
        z = otz[0] << (shift + 2);
        outer = (r->radius / z) >> r->param;
        scale = (r->life << 12) / 30;
        inner = outer - ((outer * scale) >> 13);
        otz[0] = z;
        if (inner < 0) {
            inner = i = 0;
        }
        i = r->radius / 30;
        color = Gfx_ScaleColor(r->color, scale);
        D_80056B18->x0 = sxy.x;
        D_80056B18->y0 = sxy.y - (outer >> 1);
        D_80056B18->x2 = sxy.x;
        D_80056B18->y2 = sxy.y - (inner >> 1);
        i = 0;
        ang = 0x100;
        for (; i < 16; i++) {
            PolyFT4 *p;
            ang &= 0xFFF;
            D_80056B18->x1 = sxy.x + ((rsin(ang) * outer) >> 12);
            D_80056B18->y1 = sxy.y - ((rcos(ang) * outer) >> 13);
            D_80056B18->x3 = sxy.x + ((rsin(ang) * inner) >> 12);
            D_80056B18->y3 = sxy.y - ((rcos(ang) * inner) >> 13);
            p = D_80056B18;
            XY(p[1].x0) = XY(p->x1);
            XY(p[1].x2) = XY(p->x3);
            if (!(XY(p->x0) & XY(p->x1) & XY(p->x2) & XY(p->x3) & 0x80008000)
                && (!(p->x0 & 0xFE00) || !(p->x1 & 0xFE00) || !(p->x2 & 0xFE00) || !(p->x3 & 0xFE00))
                && (!(D_80056B18->y0 & 0xFF00) || !(D_80056B18->y1 & 0xFF00) || !(D_80056B18->y2 & 0xFF00) || !(D_80056B18->y3 & 0xFF00))) {
                D_80056B18->rgbc = color;
                D_80056B18->uv0 = D_8011DF20[0];
                D_80056B18->uv1 = D_8011DF20[1];
                D_80056B18->uv2 = D_8011DF20[2];
                D_80056B18->uv3 = D_8011DF20[3];
                Gfx_AddPrimByDepthLen(otz[0], D_80056B18, 0x09000000);
            }
            D_80056B18++;
            ang += 0x100;
        }
        }
        }
    }
}

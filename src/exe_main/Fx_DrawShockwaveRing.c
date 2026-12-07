/** Fx_DrawShockwaveRing @ 0x80028BA0 (SLUS_009.24) [confirmed]
 * draw +0x40: flattened ring (y halved) of 16 POLY_FT4 (Gfx_AddPrimByDepthLen with tag 0x09000000, template code
 * 0x2E, colour Gfx_ScaleColor(template)), with vertices from the CPU (rsin/rcos, step 0x100) around the centre
 * projected with GTE (gte_rtps/stsxy/stszotz); outer radius +0x68/z with speed +0x6C decaying v-=v>>4; inner
 * radius = outer*(1 - life/30/2) (a thick ring that thins); life and radius advance only in viewport 0; discards
 * quads outside 512x256; at life 0 calls +0x4C.
 */
#include "common.h"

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
    u16 uv2, pad2;
    s16 x3, y3;
    u16 uv3, pad3;
} PolyFT4;
typedef struct {
    s32 x, y, z;
    u8 pad0C[6];
    s16 timer;
    s32 radius;
    s32 speed;
    s32 color;
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
} Ring;
typedef struct Shock {
    u8 pad00[0x4C];
    void (*update)(struct Shock *);
    u8 pad50[4];
    Ring ring;
} Shock;

#define XY(p) (*(s32 *)&(p))

extern s32 Gfx_ScaleColor(s32 color, s32 scale);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern PolyFT4 *D_80056B18;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;

void Fx_DrawShockwaveRing(Shock *obj) {
    Ring *r = &obj->ring;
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
    s32 ang;
    PolyFT4 *p;

    gte_SetRotMatrix(&D_8005B400);
    gte_SetTransMatrix(&D_8005B400);
    if (r->timer != 0) {
        p = D_80056B18;
        if (D_80058DCC == 0) {
            r->timer--;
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
            outer = r->radius / z;
            scale = (r->timer << 12) / 30;
            inner = outer - ((outer * scale) >> 13);
            otz[0] = z;
            if (inner < 0) {
                inner = i = 0;
            }
            i = 0;
            color = Gfx_ScaleColor(r->color, scale);
            p->x0 = sxy.x;
            p->y0 = sxy.y - (outer >> 1);
            p->x2 = sxy.x;
            p->y2 = sxy.y - (inner >> 1);
            ang = 0x100;
            for (i = 0; i < 16; i++) {
                ang &= 0xFFF;
                p->x1 = sxy.x + ((rsin(ang) * outer) >> 12);
                p->y1 = sxy.y - ((rcos(ang) * outer) >> 13);
                p->x3 = sxy.x + ((rsin(ang) * inner) >> 12);
                p->y3 = sxy.y - ((rcos(ang) * inner) >> 13);
                XY(p[1].x0) = XY(p->x1);
                XY(p[1].x2) = XY(p->x3);
                if (!(XY(p->x0) & XY(p->x1) & XY(p->x2) & XY(p->x3) & 0x80008000)
                    && (!(p->x0 & 0xFE00) || !(p->x1 & 0xFE00) || !(p->x2 & 0xFE00) || !(p->x3 & 0xFE00))
                    && (!(p->y0 & 0xFF00) || !(p->y1 & 0xFF00) || !(p->y2 & 0xFF00) || !(p->y3 & 0xFF00))) {
                    p->rgbc = color;
                    p->uv0 = r->uv0;
                    p->uv1 = r->uv1;
                    p->uv2 = r->uv2;
                    p->uv3 = r->uv3;
                    Gfx_AddPrimByDepthLen(otz[0], p, 0x09000000);
                    p++;
                }
                ang += 0x100;
            }
        }
        D_80056B18 = p;
    } else {
        obj->update(obj);
    }
}

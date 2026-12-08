#include "common.h"
/** Fx_UpdateDetonationFlash @ 0x8010EA78 (GAME.OVL) [confirmed]
 * Draw callback of the object created by Fx_SpawnDetonationFlash (pointer in obj+0x40, hence no direct callers).
 * Object fields: +0xB8 frame (0..0x14, Obj_Destroy when >0x14), +0x54 size, +0x58 delay (only decrements),
 * +0x5C/+0x60 colors. If delay == 0: projected center with GTE (SetRotMatrix/TransMatrix camera, rtps), radius r
 * = (size + size*frame/80)*DAT_8005C370*2/z, 32 elliptical segments (angle from 0x80, stride 0x80) (y >>13): for
 * each one POLY_G4 (9 words, tag 0x08000000, code 0x3A semi-transparent) for the ring between r/2 and r and a
 * POLY_G3 (7 words, tag 0x06000000, code 0x32) fan for the inner disc, via Gfx_AddPrimByDepthLen(z). Colors: in
 * the first 3 frames opaque white (0x30FFFFFF/0x38FFFFFF), then Gfx_ScaleColor of white and of the two colors
 * +0x5C/+0x60 with factor (0x1000 - frame*0x1000/0x14)/2. Manual clipping 0xFE00/0xFF00.
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y; } DVECTOR;
typedef struct {
    u32 tag;
    u32 c0;
    s16 x0, y0;
    u32 c1;
    s16 x1, y1;
    u32 c2;
    s16 x2, y2;
    u32 c3;
    s16 x3, y3;
    u32 tag3;
    u32 d0;
    s16 u0, v0;
    u32 d1;
    s16 u1, v1;
    u32 d2;
    s16 u2, v2;
} FlashPrim;
typedef struct {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0x54 - 0x20];
    s32 size;
    s32 delay;
    s32 color1;
    s32 color2;
    u8 pad64[0xB8 - 0x64];
    s32 age;
} FlashObj;

#define XY(p) (*(s32 *)&(p))

extern s32 Gfx_ScaleColor(s32 color, s32 scale);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void Obj_Destroy(FlashObj *obj);
extern FlashPrim *D_80056B18;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern s16 D_8005C370;
extern MATRIX D_8005B400;

void Fx_UpdateDetonationFlash(FlashObj *obj) {
    s32 d[3];
    SVECTOR sv;
    DVECTOR sxy;
    s32 col0[4];
    s32 col1[4];
    s32 flag;
    s32 otz[1];
    s32 m;
    s32 z;
    s32 shift;
    s32 outer;
    s32 inner;
    s32 scale;
    s32 i;
    s32 ang;
    FlashPrim *p;
    FlashPrim *q;
    s32 t;

    if (obj->delay != 0) {
        if (D_80058DCC == 0) {
            obj->delay--;
        }
        return;
    }
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    outer = obj->size + (obj->size * obj->age >> 2) / 20;
    if (obj->age - D_80058DCC < 3) {
        col0[0] = 0x30FFFFFF;
        col0[1] = 0x30FFFFFF;
        col0[2] = 0x30FFFFFF;
        col1[0] = 0x38FFFFFF;
        col1[1] = 0x38FFFFFF;
        col1[2] = 0x38FFFFFF;
    } else {
        scale = 0x1000 - (obj->age << 12) / 20;
        if (scale > 0x1000) {
            scale = 0xFFF;
        }
        scale >>= 1;
        col0[0] = Gfx_ScaleColor(0x32FFFFFF, scale);
        col0[1] = Gfx_ScaleColor(obj->color1 | 0x32000000, scale);
        col0[2] = Gfx_ScaleColor(obj->color2 | 0x32000000, scale);
        col1[0] = Gfx_ScaleColor(0x3AFFFFFF, scale);
        col1[1] = Gfx_ScaleColor(obj->color1 | 0x3A000000, scale);
        col1[2] = Gfx_ScaleColor(obj->color2 | 0x3A000000, scale);
    }
    d[0] = obj->x - *(s32 *)(g_CurrentCamera + 8);
    d[1] = obj->y - *(s32 *)(g_CurrentCamera + 0xC);
    d[2] = obj->z - *(s32 *)(g_CurrentCamera + 0x10);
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
        outer = outer * (D_8005C370 << 1) / z;
        D_80056B18->x0 = sxy.x;
        D_80056B18->y0 = sxy.y - (outer >> 2);
        D_80056B18->x2 = sxy.x;
        inner = outer >> 1;
        D_80056B18->y2 = sxy.y - inner;
        D_80056B18->u2 = sxy.x;
        i = 0;
        ang = 0x80;
        otz[0] = z;
        D_80056B18->v2 = sxy.y - (outer >> 2);
        for (; i < 32; i++) {
            ang &= 0xFFF;
            D_80056B18->x1 = sxy.x + ((rsin(ang) * inner) >> 12);
            D_80056B18->y1 = sxy.y - ((rcos(ang) * inner) >> 13);
            D_80056B18->x3 = sxy.x + ((rsin(ang) * outer) >> 12);
            m = rcos(ang);
            p = D_80056B18;
            p->y3 = sxy.y - ((m * outer) >> 13);
            XY(p[1].x0) = XY(p->x1);
            XY(p[1].x2) = XY(p->x3);
            if (!(XY(p->x0) & XY(p->x1) & XY(p->x2) & (t = XY(p->x3) & 0x80008000) & 0x80008000)
                && (!(p->x0 & 0xFE00) || !(p->x1 & 0xFE00) || !(p->x2 & 0xFE00) || !(p->x3 & 0xFE00))
                && (!(D_80056B18->y0 & 0xFF00) || !(D_80056B18->y1 & 0xFF00) || !(D_80056B18->y2 & 0xFF00) || !(D_80056B18->y3 & 0xFF00))) {
                D_80056B18->c0 = col1[1];
                D_80056B18->c1 = col1[1];
                D_80056B18->c2 = col1[2];
                D_80056B18->c3 = col1[2];
                Gfx_AddPrimByDepthLen(otz[0], D_80056B18, 0x08000000);
            }
            q = D_80056B18;
            XY(q[1].u2) = XY(q->u1) = XY(q->x1);
            XY(q->u0) = XY(sxy);
            if (!(XY(q->u0) & XY(q->u1) & XY(q->u2) & 0x80008000)
                && (!(q->u0 & 0xFE00) || !(q->u1 & 0xFE00) || !(q->u2 & 0xFE00))
                && (!(D_80056B18->v0 & 0xFF00) || !(D_80056B18->v1 & 0xFF00) || !(D_80056B18->v2 & 0xFF00))) {
                D_80056B18->d0 = col0[0];
                D_80056B18->d1 = col0[1];
                D_80056B18->d2 = col0[1];
                Gfx_AddPrimByDepthLen(otz[0], &D_80056B18->tag3, 0x06000000);
            }
            D_80056B18++;
            ang += 0x80;
        }
    }
    if (D_80058DCC == 0) {
        if (++obj->age > 20) {
            Obj_Destroy(obj);
        }
    }
}

#include "common.h"
/** WeaponCharge_DrawAll @ 0x800D9A24 (GAME.OVL) [confirmed]
 * Read: from Fx_DrawAll for each active entry: projects with RotTransPers, draws 2 POLY_G4 (rotating halo, +0x16
 * full-charge phase) and up to 32 POLY_FT4 (particles); on the last viewport (DAT_80058DCC==DAT_80058DCA-1)
 * decrements charge level +0x14 by 0x80 if <0x1000 (at 0 it frees) and animates the particles.
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { u8 r, g, b, cd; } CVECTOR;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0; u16 clut;
    s16 x1, y1;
    u16 uv1; u16 tpage;
    s16 x2, y2;
    u16 uv2; u16 pad1;
    s16 x3, y3;
    u16 uv3; u16 pad2;
} POLY_FT4;

typedef struct {
    u8 pad0[0x14];
    s32 x, y, z;
    s32 x2, y2, z2;
    u8 pad2c[0xFC - 0x2C];
    u32 flags;
    u8 pad100[0x10C - 0x100];
    MATRIX mat;
} ChargeObj;

typedef struct {
    s16 life;
    s16 angle;
    s16 speed;
    u8 r, g, b, pad;
} ChargeSpark;

typedef struct {
    ChargeObj *obj;
    VECTOR offset;
    s16 life;
    s16 phase;
    ChargeSpark sparks[32];
} WeaponCharge;

typedef struct {
    u8 pad0[8];
    s32 x, y, z;
    u8 pad14[0x98 - 0x14];
    s16 f98;
} Camera;

extern void *D_80056B18;
extern Camera *g_CurrentCamera;
extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;
extern s16 D_8005BD64;
extern MATRIX D_8005BDC4;
extern MATRIX D_8005BF84;
extern s16 D_8005C368;
extern s16 D_8005C36C;
typedef struct { u16 uv0, clut, uv1, tpage, uv2, pad, uv3; } TexInfo;
extern TexInfo D_8011DF10;
extern WeaponCharge *D_8011E0F0;

void SetTransMatrix(MATRIX *m);
void ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
s32 rsin(s32 a);
s32 rcos(s32 a);
void SetPolyG4(POLY_G4 *p);
void SetPolyFT4(POLY_FT4 *p);
void Gfx_AddPrimByDepth(s32 z, void *p);

void WeaponCharge_DrawAll(void) {
    CVECTOR col;
    DVECTOR sxy;
    VECTOR v;
    SVECTOR sv;
    s32 dummy;
    WeaponCharge *e;
    ChargeSpark *sp;
    POLY_G4 *g4;
    POLY_FT4 *ft;
    s32 i, j;
    s32 near;
    u32 m;
    s32 shift;
    s32 otz;
    s32 scale;
    s32 k, rad, sn, cs, a, b, c;

    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    SetTransMatrix(&D_8005B400);
    e = D_8011E0F0;
    for (i = 2; i > 0; i--, e++) {
        if (e->obj == NULL) continue;
        near = 0;
        if (e->obj->flags & 0x20000) {
            ApplyMatrixLV(&D_8005BDC4, &e->offset, &v);
            if (D_80058DCC == 0) {
                near = g_CurrentCamera->f98 == 0;
            }
        } else if (e->obj->flags & 0x40000) {
            ApplyMatrixLV(&D_8005BF84, &e->offset, &v);
            if (D_80058DCC == 1 && g_CurrentCamera->f98 == 0) {
                near = 1;
            }
        } else {
            ApplyMatrixLV(&e->obj->mat, &e->offset, &v);
        }
        if (near) {
            v.vx += e->obj->x2 - g_CurrentCamera->x;
            v.vy += e->obj->y2 - g_CurrentCamera->y;
            v.vz += e->obj->z2 - g_CurrentCamera->z;
        } else {
            v.vx += e->obj->x - g_CurrentCamera->x;
            v.vy += e->obj->y - g_CurrentCamera->y;
            v.vz += e->obj->z - g_CurrentCamera->z;
        }
        m = __builtin_abs(v.vx) | __builtin_abs(v.vy) | __builtin_abs(v.vz);
        shift = 0;
        while (m >= 0x4000) {
            m >>= 1;
            shift++;
        }
        sv.vx = v.vx >> shift;
        sv.vy = v.vy >> shift;
        sv.vz = v.vz >> shift;
        gte_SetRotMatrix(&D_8005B400);
        otz = RotTransPers(&sv, (s32 *)&sxy, &dummy, &dummy) << (shift + 2);
        if (near) {
            if (D_80058DCA == 2 && D_8005BD64 == 1) {
                sxy.vx = D_8005C368 >> 2;
            } else {
                sxy.vx = D_8005C368 >> 1;
            }
            sxy.vy = D_8005C36C;
        }
        if (otz > 0) {
            scale = 0x35B60 / otz;
            if (scale > 100) {
                scale = 100;
            }
            if (e->phase != 0) {
                if (e->phase < 17) {
                    c = 16 - e->phase;
                } else {
                    c = 0;
                }
                rad = scale + scale * c / 2;
                sn = rsin((e->phase << 7) & 0xF80);
                cs = rcos((e->phase << 7) & 0xF80);
                c = 0x80;
                if (e->phase < 17) {
                    c = e->phase * 8;
                }
                c = c | (c << 8) | (c << 16);
                g4 = D_80056B18;
                g4->x0 = sxy.vx + ((sn * rad) >> 12);
                g4->y0 = sxy.vy - ((cs * rad) >> 13);
                g4->x1 = sxy.vx + ((cs * rad) >> 16);
                g4->y1 = sxy.vy + ((sn * rad) >> 17);
                g4->x2 = sxy.vx - ((cs * rad) >> 16);
                g4->y2 = sxy.vy - ((sn * rad) >> 17);
                g4->x3 = sxy.vx - ((sn * rad) >> 12);
                g4->y3 = sxy.vy + ((cs * rad) >> 13);
                *(s32 *)&g4->r0 = 0;
                *(s32 *)&g4->r1 = c;
                *(s32 *)&g4->r2 = c;
                *(s32 *)&g4->r3 = 0;
                SetPolyG4(g4);
                ((POLY_G4 *)D_80056B18)->code |= 2;
                Gfx_AddPrimByDepth(otz, D_80056B18);
                D_80056B18 = (POLY_G4 *)D_80056B18 + 1;
                g4 = D_80056B18;
                g4->x0 = sxy.vx - ((cs * rad) >> 12);
                g4->y0 = sxy.vy - ((sn * rad) >> 13);
                g4->x1 = sxy.vx - ((sn * rad) >> 16);
                g4->y1 = sxy.vy + ((cs * rad) >> 17);
                g4->x2 = sxy.vx + ((sn * rad) >> 16);
                g4->y2 = sxy.vy - ((cs * rad) >> 17);
                g4->x3 = sxy.vx + ((cs * rad) >> 12);
                g4->y3 = sxy.vy + ((sn * rad) >> 13);
                *(s32 *)&g4->r0 = 0;
                *(s32 *)&g4->r1 = c;
                *(s32 *)&g4->r2 = c;
                *(s32 *)&g4->r3 = 0;
                SetPolyG4(g4);
                ((POLY_G4 *)D_80056B18)->code |= 2;
                Gfx_AddPrimByDepth(otz, D_80056B18);
                D_80056B18 = (POLY_G4 *)D_80056B18 + 1;
            }
            for (j = 32, sp = e->sparks; j > 0; j--, sp++) {
                if (sp->life == 0) continue;
                sn = rsin(sp->angle);
                cs = rcos(sp->angle);
                col.r = (sp->r * (32 - sp->life)) >> 5;
                col.g = (sp->g * (32 - sp->life)) >> 5;
                col.b = (sp->b * (32 - sp->life)) >> 5;
                rad = (scale * sp->life) >> 5;
                b = cs * rad;
                ft = D_80056B18;
                ft->x0 = sxy.vx + ((sn * rad) >> 12);
                ft->y0 = sxy.vy - (b >> 13);
                ft->x1 = sxy.vx + ((sn * rad) >> 12) + (b >> 12);
                ft->y1 = sxy.vy - (b >> 13) + ((sn * rad) >> 13);
                *(s32 *)&ft->x2 = *(s32 *)&sxy;
                ft->x3 = sxy.vx + (b >> 12);
                ft->y3 = sxy.vy + ((sn * rad) >> 13);
                *(s32 *)&ft->r0 = *(s32 *)&col;
                ft->clut = D_8011DF10.clut;
                ft->tpage = D_8011DF10.tpage;
                ft->uv0 = D_8011DF10.uv0;
                ft->uv1 = D_8011DF10.uv1;
                ft->uv2 = D_8011DF10.uv2;
                ft->uv3 = D_8011DF10.uv3;
                SetPolyFT4(ft);
                ((POLY_FT4 *)D_80056B18)->code |= 2;
                Gfx_AddPrimByDepth(otz, D_80056B18);
                D_80056B18 = (POLY_FT4 *)D_80056B18 + 1;
            }
        }
        if (D_80058DCC == D_80058DCA - 1) {
            if (e->life < 0x1000) {
                e->life = (e->life > 0x80) ? e->life - 0x80 : 0;
            } else {
                e->phase++;
            }
            if (e->life == 0) {
                e->obj = NULL;
            }
            for (j = 32, sp = e->sparks; j > 0; j--, sp++) {
                if (sp->life != 0) {
                    sp->life--;
                    sp->angle = (sp->angle + sp->speed) & 0xFFF;
                }
            }
        }
    }
}

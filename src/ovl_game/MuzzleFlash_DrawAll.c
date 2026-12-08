#include "common.h"
/** MuzzleFlash_DrawAll @ 0x800DBAB0 (GAME.OVL) [confirmed]
 * For the 4 active entries: if the ship is dead or the timer +6 is 0 it frees them; (only DAT_80058dcc==0)
 * timer-1, rotation +0xa += 0x28, 4 angles += speed. Does not draw if the camera is locked to the ship itself
 * and DAT_80058c98+0x98==0 (cockpit view). Attachment position -> world with ApplyMatrixLV, relative to camera,
 * single RotTransPers (GTE) -> screen center; then all CPU with rsin/rcos. Radius =
 * (1500000/z)*rsin(timer<<11/20)>>12; full brightness until timer 10 then linear to 0; colors from two triplets
 * g80118828/g8011882c. Emits for 32 angle steps (+0x80 each, full turn 0x1000): 1 POLY_G3 + 2 POLY_G4, all with
 * code|2 (semi-transparent), clipped against DAT_8005c368/8005c36c (height halved if DAT_80058dca==2); finally 4
 * POLY_G3 rays at random angles +0xc..; maximum 100 prims per flash, Gfx_AddPrimByDepth with the depth of the
 * center.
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
} POLY_G3;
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
    u8 pad0[0xC];
    s8 alive;
    u8 pad1[0x14 - 0xD];
    s32 x, y, z;
    u8 pad2[0x10C - 0x20];
    MATRIX mat;
} Object;
typedef struct {
    u8 pad0[4];
    Object *obj;
    s32 x, y, z;
    u8 pad1[0x98 - 0x14];
    s16 f98;
} Camera;
typedef struct {
    Object *owner;
    s16 active;
    s16 timer;
    s16 pad8;
    s16 angle;
    s16 ang[4];
    s16 speed[4];
    VECTOR off;
} MuzzleFlash;

extern void ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern void SetPolyG3(void *p);
extern void SetPolyG4(void *p);
extern void Gfx_AddPrimByDepth(s32 z, void *prim);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern u8 *D_80056B18;
extern Camera *g_CurrentCamera;
extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s16 D_8005C368;
extern s16 D_8005C36C;
extern u8 D_80118828;
extern u8 D_80118829;
extern u8 D_8011882A;
extern u8 D_8011882C;
extern u8 D_8011882D;
extern u8 D_8011882E;
extern MuzzleFlash *D_8011E0FC;

#define G3 ((POLY_G3 *)D_80056B18)
#define G4 ((POLY_G4 *)D_80056B18)
#define XY(v) (*(s32 *)&(v))
#define RGB(v) (*(s32 *)&(v))

void MuzzleFlash_DrawAll(void) {
    DVECTOR sxy;
    DVECTOR a0;
    DVECTOR b0;
    DVECTOR a1;
    DVECTOR b1;
    DVECTOR c0;
    DVECTOR c1;
    DVECTOR d0;
    DVECTOR d1;
    CVECTOR col0;
    CVECTOR col1;
    CVECTOR col2;
    CVECTOR col3;
    CVECTOR col;
    VECTOR d;
    SVECTOR sv;
    VECTOR v;
    s32 flag;
    s32 i;
    s32 cnt;
    s32 r;
    MuzzleFlash *e;
    s32 maxX;
    s32 maxY;
    s32 j;
    s32 a, b, c;
    s32 shift;
    s32 z;
    s32 scale;
    s32 s3;
    s32 s6;
    s32 sC0;
    s32 ang;
    s32 k;
    s32 t;

    e = D_8011E0FC;
    maxX = D_8005C368;
    if (D_80058DCA == 2) {
        maxY = D_8005C36C >> 1;
    } else {
        maxY = D_8005C36C;
    }
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    for (i = 0; i < 4; i++, e++) {
        if (e->active == 0) {
            continue;
        }
        if (e->owner == NULL || e->owner->alive == 0 || e->timer == 0) {
            e->active = 0;
            continue;
        }
        if (D_80058DCC == 0) {
            e->timer--;
            e->angle += 0x28;
            for (j = 0; j < 4; j++) {
                e->ang[j] += e->speed[j];
            }
        }
        if (g_CurrentCamera->obj == e->owner && g_CurrentCamera->f98 == 0) {
            continue;
        }
        ApplyMatrixLV(&e->owner->mat, &e->off, &v);
        v.vx += e->owner->x;
        v.vy += e->owner->y;
        v.vz += e->owner->z;
        gte_SetRotMatrix(&D_8005B400);
        gte_SetTransMatrix(&D_8005B400);
        a = v.vx - g_CurrentCamera->x;
        d.vx = a;
        b = v.vy - g_CurrentCamera->y;
        d.vy = b;
        shift = 0;
        a = __builtin_abs(a);
        b = __builtin_abs(b);
        a |= b;
        t = v.vz - g_CurrentCamera->z;
        c = __builtin_abs(t);
        a |= c;
        d.vz = t;

        while (a >= 0x4000) {
            a >>= 1;
            shift++;
        }
        sv.vx = d.vx >> shift;
        sv.vy = d.vy >> shift;
        sv.vz = d.vz >> shift;
        z = RotTransPers(&sv, (s32 *)&sxy, &flag, &flag) << (shift + 2);
        if (z <= 0) {
            continue;
        }
        scale = 1500000 / z;
        s3 = (scale * rsin((e->timer << 11) / 20)) >> 12;
        if (e->timer < 10) {
            t = (e->timer * 255) / 10;
        } else {
            t = 255;
        }
        RGB(col0) = t | (t << 8) | (t << 16);
        col1.r = (t * D_8011882C) >> 8;
        col1.g = (t * D_8011882D) >> 8;
        col1.b = (t * D_8011882E) >> 8;
        col2.r = (t * D_80118828) >> 8;
        col2.g = (t * D_80118829) >> 8;
        col2.b = (t * D_8011882A) >> 8;
        r = col1.r + (col0.r >> 1);
        if (r < 256) {
            col3.r = r;
        } else {
            col3.r = 255;
        }
        r = col1.g + (col0.g >> 1);
        if (r < 256) {
            col3.g = r;
        } else {
            col3.g = 255;
        }
        r = col1.b + (col0.b >> 1);
        if (r < 256) {
            col3.b = r;
        } else {
            col3.b = 255;
        }
        a0.vx = sxy.vx + ((rsin(e->angle & 0xFFF) * s3) >> 13);
        a0.vy = sxy.vy + ((-rcos(e->angle & 0xFFF) * s3) >> 14);
        b0.vx = sxy.vx + ((rsin(e->angle & 0xFFF) * s3) >> 12);
        b0.vy = sxy.vy + ((-rcos(e->angle & 0xFFF) * s3) >> 13);
        s6 = (scale * e->angle * 3) >> 9;
        sC0 = (s6 * 9) / 8;
        c0.vx = sxy.vx + ((rsin((s16)(e->angle % 0xFFF)) * s6) >> 12);
        c0.vy = sxy.vy + ((-rcos((s16)(e->angle % 0xFFF)) * s6) >> 13);
        c1.vx = sxy.vx + ((rsin((s16)(e->angle % 0xFFF)) * sC0) >> 12);
        c1.vy = sxy.vy + ((-rcos((s16)(e->angle % 0xFFF)) * sC0) >> 13);
        cnt = 0;
        for (ang = e->angle + 0x80; ang < e->angle + 0x1080; ang += 0x80) {
            k = ang;
            k %= 0xFFF;

            a1.vx = sxy.vx + ((rsin(k) * s3) >> 13);
            a1.vy = sxy.vy + ((-rcos(k) * s3) >> 14);
            b1.vx = sxy.vx + ((rsin(k) * s3) >> 12);
            b1.vy = sxy.vy + ((-rcos(k) * s3) >> 13);
            d0.vx = sxy.vx + ((rsin(k) * s6) >> 12);
            d0.vy = sxy.vy + ((-rcos(k) * s6) >> 13);
            d1.vx = sxy.vx + ((rsin(k) * sC0) >> 12);
            d1.vy = sxy.vy + ((-rcos(k) * sC0) >> 13);
            if (cnt++ & 3) {
                RGB(col) = RGB(col1);
            } else {
                RGB(col) = RGB(col3);
            }
            XY(G3->x0) = XY(sxy);
            XY(G3->x1) = XY(a0);
            XY(G3->x2) = XY(a1);
            if ((G3->x0 > 0 || G3->x1 > 0 || G3->x2 > 0) &&
                (G3->y0 > 0 || G3->y1 > 0 || G3->y2 > 0) &&
                (G3->x0 < maxX || G3->x1 < maxX || G3->x2 < maxX) &&
                (G3->y0 < maxY || G3->y1 < maxY || G3->y2 < maxY)) {
                RGB(G3->r0) = RGB(col0);
                RGB(G3->r1) = RGB(col);
                RGB(G3->r2) = RGB(col);
                SetPolyG3(G3);
                G3->code |= 2;
                Gfx_AddPrimByDepth(z, G3);
                D_80056B18 += sizeof(POLY_G3);
            }
            XY(G4->x0) = XY(a0);
            XY(G4->x1) = XY(a1);
            XY(G4->x2) = XY(b0);
            XY(G4->x3) = XY(b1);
            if ((G4->x0 > 0 || G4->x1 > 0 || G4->x2 > 0 || G4->x3 > 0) &&
                (G4->y0 > 0 || G4->y1 > 0 || G4->y2 > 0 || G4->y3 > 0) &&
                (G4->x0 < maxX || G4->x1 < maxX || G4->x2 < maxX || G4->x3 < maxX) &&
                (G4->y0 < maxY || G4->y1 < maxY || G4->y2 < maxY || G4->y3 < maxY)) {
                RGB(G4->r0) = RGB(col);
                RGB(G4->r1) = RGB(col);
                RGB(G4->r2) = RGB(col2);
                RGB(G4->r3) = RGB(col2);
                SetPolyG4(G4);
                G4->code |= 2;
                Gfx_AddPrimByDepth(z, G4);
                D_80056B18 += sizeof(POLY_G4);
            }
            XY(G4->x0) = XY(c0);
            XY(G4->x1) = XY(d0);
            XY(G4->x2) = XY(c1);
            XY(G4->x3) = XY(d1);
            if ((G4->x0 > 0 || G4->x1 > 0 || G4->x2 > 0 || G4->x3 > 0) &&
                (G4->y0 > 0 || G4->y1 > 0 || G4->y2 > 0 || G4->y3 > 0) &&
                (G4->x0 < maxX || G4->x1 < maxX || G4->x2 < maxX || G4->x3 < maxX) &&
                (G4->y0 < maxY || G4->y1 < maxY || G4->y2 < maxY || G4->y3 < maxY)) {
                RGB(G4->r0) = 0;
                RGB(G4->r1) = 0;
                RGB(G4->r2) = RGB(col0);
                RGB(G4->r3) = RGB(col0);
                SetPolyG4(G4);
                G4->code |= 2;
                Gfx_AddPrimByDepth(z, G4);
                D_80056B18 += sizeof(POLY_G4);
            }
            a0 = a1;
            b0 = b1;
            c0 = d0;
            c1 = d1;
        }
        for (j = 0; j < 4; j++) {
            XY(G3->x0) = XY(sxy);
            XY(G3->x1) = XY(sxy);
            XY(G3->x2) = XY(sxy);
            ang = e->ang[j];
            G3->x1 += (s3 * rsin(ang)) >> 12;
            G3->y1 += (s3 * -rcos(ang)) >> 13;
            ang = (ang + 0x80) & 0xFFF;
            G3->x2 += (s3 * rsin(ang)) >> 12;
            G3->y2 += (s3 * -rcos(ang)) >> 13;
            RGB(G3->r0) = RGB(col0);
            RGB(G3->r1) = 0;
            RGB(G3->r2) = 0;
            SetPolyG3(G3);
            G3->code |= 2;
            Gfx_AddPrimByDepth(z, G3);
            D_80056B18 += sizeof(POLY_G3);
        }
    }
}

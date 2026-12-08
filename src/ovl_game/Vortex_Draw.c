#include "common.h"
/** Vortex_Draw @ 0x800FCA5C (GAME.OVL) [confirmed]
 * If visible (Model_IsInView 15000): disc of 16 sectors with SetPolyG3+SetPolyG4 color 0xC09020 with radius
 * 250000/depth (only for state +0x166 values other than 1 and 3), then 6 triangles of 3 particles (brightness
 * rsin(phase)>>6) and 15 groups of 8 vertices color 0x2E601060 scaled; draw pointer +0x40 of
 * Hazard_CreateGravityWell, called from Vortex_UpdateAndDraw.
 */

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 p; s32 unused; } Point8;

typedef struct {
    s32 pad0[2];
    s32 x, y, z;
} Camera;

typedef struct {
    s16 pad0[2];
    s16 active;
    s16 pad6[3];
    SVECTOR ring[6][3];
    SVECTOR quad[15][8];
} VortexData;

typedef struct {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0x9C - 0x20];
    VortexData *data;
    u8 padA0[0x10C - 0xA0];
    s16 rot[1];
    u8 pad10E[0x166 - 0x10E];
    u8 state;
} VortexObj;

void ApplyMatrixLV(void *, VECTOR *, VECTOR *);
s32 Model_IsInView(s32, s32, VECTOR *);
void SetRotMatrix(void *);
void SetTransMatrix(void *);
s32 RotTransPers(SVECTOR *, DVECTOR *, s32 *, s32 *);
s32 RotTransPers3(SVECTOR *, SVECTOR *, SVECTOR *, void *, void *, void *, s32 *, s32 *);
int abs(int);
s32 rsin(s32);
s32 rcos(s32);
s32 Math_RandRange(s32, s32);
void SetPolyG3(void *);
void SetPolyG4(void *);
void Gfx_AddPrimByDepth(s32, void *);
void Gfx_AddPrimByDepthLen(s32, void *, s32);
s32 Cam_ObjectViewMatrix(s32 *, s16 *, MATRIX *);
s32 Gfx_ScaleColor(s32, s32);

extern Camera *D_80058C98;
extern u8 D_8005B400[];
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 D_800569BC;
extern u8 *D_80056B18;
extern s32 D_8011E080[];

void Vortex_Draw(VortexObj *obj) {
    VECTOR v;
    SVECTOR sv;
    DVECTOR scr;
    Point8 pts[4];
    MATRIX mat;
    s32 tmp;
    VortexData *data;
    s32 x, y, z, m;
    s16 shift;
    s32 depth;
    s32 size;
    s32 size2;
    s32 angle;
    s16 i;
    s32 sh;
    SVECTOR *e;
    s32 c;
    s32 c2;
    u8 *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9, *p10, *p11, *p12;

    v.vx = obj->x - D_80058C98->x;
    v.vy = obj->y - D_80058C98->y;
    v.vz = obj->z - D_80058C98->z;
    ApplyMatrixLV(D_8005B400, &v, &v);
    if (Model_IsInView(15000, 0, &v) == 0) {
        return;
    }
    data = obj->data;
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(D_8005B400);
    SetTransMatrix(D_8005B400);
    if (obj->state != 3) if (obj->state != 1) if (data->active != 0) {
        shift = 0;
        x = obj->x - D_80058C98->x;
        v.vx = x;
        y = obj->y - D_80058C98->y;
        v.vy = y;
        z = obj->z - D_80058C98->z;
        m = abs(x) | abs(y) | abs(z);
        v.vz = z;
        while (m >= 0x4000) {
            m >>= 1;
            shift++;
        }
        sv.vx = v.vx >> shift;
        sv.vy = v.vy >> shift;
        sv.vz = v.vz >> shift;
        depth = RotTransPers(&sv, &scr, &tmp, &tmp);
        if (depth >= 2) {
            depth <<= shift + 2;
            size = 250000 / depth;
            size += (size * rsin(D_800569BC << 8)) >> 16;
            size2 = size + ((size * Math_RandRange(900, 1200)) >> 10);
            ((DVECTOR *)&pts[1].p)->vx = scr.vx + ((rsin(0xF00) * size) >> 12);
            ((DVECTOR *)&pts[1].p)->vy = scr.vy - ((rcos(0xF00) * size) >> 13);
            ((DVECTOR *)&pts[3].p)->vx = scr.vx + ((rsin(0xF00) * size2) >> 12);
            ((DVECTOR *)&pts[3].p)->vy = scr.vy - ((rcos(0xF00) * size2) >> 13);
            angle = 0;
            for (i = 0; i < 16; i++) {
                pts[0].p = pts[1].p;
                pts[2].p = pts[3].p;
                ((DVECTOR *)&pts[1].p)->vx = scr.vx + ((rsin(angle) * size) >> 12);
                ((DVECTOR *)&pts[1].p)->vy = scr.vy - ((rcos(angle) * size) >> 13);
                ((DVECTOR *)&pts[3].p)->vx = scr.vx + ((rsin(angle) * size2) >> 12);
                ((DVECTOR *)&pts[3].p)->vy = scr.vy - ((rcos(angle) * size2) >> 13);
                p1 = D_80056B18;
                *(s32 *)(p1 + 0x8) = *(s32 *)&scr;
                *(s32 *)(p1 + 0x10) = pts[0].p;
                *(s32 *)(p1 + 0x18) = pts[1].p;
                *(s32 *)(p1 + 0x4) = 0;
                *(s32 *)(p1 + 0xC) = 0;
                *(s32 *)(p1 + 0x14) = 0;
                SetPolyG3(p1);
                Gfx_AddPrimByDepth(depth, D_80056B18);
                p2 = D_80056B18;
                D_80056B18 = p2 + 0x1C;
                *(s32 *)(p2 + 0x24) = pts[0].p;
                *(s32 *)(p2 + 0x2C) = pts[1].p;
                *(s32 *)(p2 + 0x34) = pts[2].p;
                *(s32 *)(p2 + 0x3C) = pts[3].p;
                *(s32 *)(p2 + 0x20) = 0xC09020;
                *(s32 *)(p2 + 0x28) = 0xC09020;
                *(s32 *)(p2 + 0x30) = 0;
                *(s32 *)(p2 + 0x38) = 0;
                SetPolyG4(p2 + 0x1C);
                D_80056B18[7] |= 2;
                Gfx_AddPrimByDepth(depth, D_80056B18);
                D_80056B18 += 0x24;
                angle = (angle + 0x100) & 0xFFF;
            }
        }
    }
    shift = Cam_ObjectViewMatrix(&obj->x, obj->rot, &mat);
    if (shift < 0) {
        return;
    }
    mat.m[0][0] <<= 1;
    mat.m[0][1] <<= 1;
    mat.m[0][2] <<= 1;
    mat.m[1][0] <<= 1;
    mat.m[1][1] <<= 1;
    mat.m[1][2] <<= 1;
    mat.m[2][0] <<= 1;
    mat.m[2][1] <<= 1;
    mat.m[2][2] <<= 1;
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    if (data == 0) {
        return;
    }
    e = data->ring[0];
    for (i = 0; i < 6; i++, e += 3) {
        if (e[0].pad != 0) {
            p3 = D_80056B18;
            depth = RotTransPers3(&e[0], &e[1], &e[2], p3 + 0x8, p3 + 0x18, p3 + 0x28, &tmp, &tmp) << (shift + 2);
            if (depth > 0) {
                if (e[0].pad != 0) {
                    c = rsin(e[0].pad) >> 6;
                    p4 = D_80056B18;
                    *(s32 *)(p4 + 0x4) = c | (c << 8) | (c << 16) | 0x62000000;
                    *(s16 *)(p4 + 0xC) = 2;
                    *(s16 *)(p4 + 0xE) = 1;
                    Gfx_AddPrimByDepthLen(depth, p4, 0x3000000);
                }
                if (e[1].pad != 0) {
                    c = rsin(e[1].pad) >> 6;
                    p5 = D_80056B18;
                    *(s32 *)(p5 + 0x14) = c | (c << 8) | (c << 16) | 0x62000000;
                    *(s16 *)(p5 + 0x1C) = 2;
                    *(s16 *)(p5 + 0x1E) = 1;
                    Gfx_AddPrimByDepthLen(depth, p5 + 0x10, 0x3000000);
                }
                if (e[2].pad != 0) {
                    c = rsin(e[2].pad) >> 6;
                    p6 = D_80056B18;
                    *(s32 *)(p6 + 0x24) = c | (c << 8) | (c << 16) | 0x62000000;
                    *(s16 *)(p6 + 0x2C) = 2;
                    *(s16 *)(p6 + 0x2E) = 1;
                    Gfx_AddPrimByDepthLen(depth, p6 + 0x20, 0x3000000);
                }
                D_80056B18 += 0x30;
            }
        }
    }
    for (i = 0; i < 15; i++, e += 8) {
        if (e[0].pad != 0) {
            p7 = D_80056B18;
            depth = RotTransPers3(&e[0], &e[1], &e[2], p7 + 0x8, p7 + 0x18, p7 + 0x10, &tmp, &tmp) << (shift + 2);
            if (depth > 0) {
                p8 = D_80056B18;
                RotTransPers3(&e[3], &e[4], &e[5], p8 + 0x20, p8 + 0x38, p8 + 0x48, &tmp, &tmp);
                p9 = D_80056B18;
                RotTransPers3(&e[6], &e[7], &e[7], p9 + 0x60, p9 + 0x70, &tmp, &tmp, &tmp);
                p10 = D_80056B18;
                *(s32 *)(p10 + 0x30) = *(s32 *)(p10 + 0x10);
                *(s32 *)(p10 + 0x40) = *(s32 *)(p10 + 0x20);
                *(s32 *)(p10 + 0x58) = *(s32 *)(p10 + 0x38);
                *(s32 *)(p10 + 0x68) = *(s32 *)(p10 + 0x48);
                c2 = Gfx_ScaleColor(0x2E601060, rsin(e[0].pad) >> 1);
                p11 = D_80056B18;
                *(s32 *)(p11 + 0x4) = c2;
                *(s32 *)(p11 + 0x2C) = c2;
                *(s32 *)(p11 + 0x54) = *(s32 *)(p11 + 0x4);
                Gfx_AddPrimByDepthLen(depth, p11, 0x9000000);
                Gfx_AddPrimByDepthLen(depth, D_80056B18 + 0x28, 0x9000000);
                Gfx_AddPrimByDepthLen(depth, D_80056B18 + 0x50, 0x9000000);
                p12 = D_80056B18;
                *(s32 *)(p12 + 0xC) = D_8011E080[0];
                *(s32 *)(p12 + 0x14) = D_8011E080[1];
                *(s32 *)(p12 + 0x1C) = D_8011E080[2];
                *(s32 *)(p12 + 0x24) = D_8011E080[3];
                *(s32 *)(p12 + 0x34) = D_8011E080[4];
                *(s32 *)(p12 + 0x3C) = D_8011E080[5];
                *(s32 *)(p12 + 0x44) = D_8011E080[6];
                *(s32 *)(p12 + 0x4C) = D_8011E080[7];
                *(s32 *)(p12 + 0x5C) = D_8011E080[8];
                *(s32 *)(p12 + 0x64) = D_8011E080[9];
                *(s32 *)(p12 + 0x6C) = D_8011E080[10];
                *(s32 *)(p12 + 0x74) = D_8011E080[11];
                D_80056B18 = p12 + 0x78;
            }
        }
    }
}

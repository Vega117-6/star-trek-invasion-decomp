#include "common.h"
/** Gfx_DrawWorldQuadSubdivided @ 0x800E1D18 (GAME.OVL) [confirmed]
 * Camera-relative (DAT_80058C98+8) of two edges param_1/param_2 with increments per step derived from
 * param_3/param_4 and param_5 steps, RotTransPers of each pair and appends semi-transparent POLY_F4 (tag 0x2A)
 * or POLY_G4 (0x3A) with Gfx_AddPrimByDepth; callers Tractor_DrawBeam and Tractor_DrawBeamStrip.
 */

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct Camera {
    u8 pad[8];
    VECTOR pos;
} Camera;

typedef struct PolyG4 {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 rgb1;
    s32 xy1;
    s32 rgb2;
    s32 xy2;
    s32 rgb3;
    s32 xy3;
} PolyG4;

typedef struct PolyF4 {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} PolyF4;

int abs(int);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
s32 RotTransPers(SVECTOR *v, DVECTOR *sxy, s32 *p, s32 *flag);
void Gfx_AddPrimByDepth(s32 depth, void *prim);

extern Camera *D_80058C98;
extern MATRIX D_8005B400;
extern u8 *D_80056B18;

void Gfx_DrawWorldQuadSubdivided(VECTOR *p0, VECTOR *p1, VECTOR *p2, VECTOR *p3, s32 steps, s32 color0,
                                 s32 color1, s32 color2, s32 color3, s32 depth, s32 gouraud)
{
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;
    VECTOR da;
    VECTOR db;
    SVECTOR sa;
    SVECTOR sb;
    s32 prevA[2];
    s32 prevB[2];
    s32 xyA[2];
    s32 xyB[2];
    s32 p;
    s32 flag;
    s32 i;
    s32 started;
    s32 x0, x1, x2, x3, x4, x5;
    s32 shift;
    s32 z;
    Camera *cam;

    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    cam = D_80058C98;
    a.vx = p0->vx - cam->pos.vx;
    a.vy = p0->vy - cam->pos.vy;
    a.vz = p0->vz - cam->pos.vz;
    b.vx = p1->vx - cam->pos.vx;
    b.vy = p1->vy - cam->pos.vy;
    b.vz = p1->vz - cam->pos.vz;
    c.vx = p2->vx - cam->pos.vx;
    c.vy = p2->vy - cam->pos.vy;
    c.vz = p2->vz - cam->pos.vz;
    d.vx = p3->vx - cam->pos.vx;
    d.vy = p3->vy - cam->pos.vy;
    d.vz = p3->vz - cam->pos.vz;
    da.vx = (c.vx - a.vx) / (steps - 1);
    da.vy = (c.vy - a.vy) / (steps - 1);
    da.vz = (c.vz - a.vz) / (steps - 1);
    db.vx = (d.vx - b.vx) / (steps - 1);
    db.vy = (d.vy - b.vy) / (steps - 1);
    db.vz = (d.vz - b.vz) / (steps - 1);
    started = 0;
    for (i = 0; i < steps; i++) {
        x0 = abs(a.vx) | abs(a.vy) | abs(a.vz) | abs(b.vx) | abs(b.vy) | abs(b.vz);
        x0 >>= 14;
        for (shift = 0; x0 != 0; shift++) {
            x0 >>= 1;
        }
        sa.vx = a.vx >> shift;
        sa.vy = a.vy >> shift;
        sa.vz = a.vz >> shift;
        sb.vx = b.vx >> shift;
        sb.vy = b.vy >> shift;
        sb.vz = b.vz >> shift;
        z = RotTransPers(&sa, (DVECTOR *)xyA, &p, &flag) << (shift + 2);
        RotTransPers(&sb, (DVECTOR *)xyB, &p, &flag);
        if (z >= 0x1A && !(flag & 0xFFFF0000)) {
            if (started) {
                if (gouraud) {
                    PolyG4 *g4 = (PolyG4 *)D_80056B18;
                    D_80056B18 += sizeof(PolyG4);
                    *(u32 *)&g4->xy0 = prevA[0];
                    g4->xy1 = prevB[0];
                    g4->xy2 = xyA[0];
                    g4->xy3 = xyB[0];
                    *(s32 *)&g4->r0 = color0;
                    g4->rgb1 = color1;
                    g4->rgb2 = color2;
                    g4->rgb3 = color3;
                    ((u8 *)&g4->tag)[3] = 8;
                    g4->code = 0x3A;
                    if (depth) {
                        Gfx_AddPrimByDepth(depth, g4);
                    } else {
                        Gfx_AddPrimByDepth(z, g4);
                    }
                } else {
                    PolyF4 *f4 = (PolyF4 *)D_80056B18;
                    D_80056B18 += sizeof(PolyF4);
                    *(u32 *)&f4->xy0 = prevA[0];
                    f4->xy1 = prevB[0];
                    f4->xy2 = xyA[0];
                    f4->xy3 = xyB[0];
                    *(s32 *)&f4->r0 = color0;
                    ((u8 *)&f4->tag)[3] = 5;
                    f4->code = 0x2A;
                    if (depth) {
                        Gfx_AddPrimByDepth(depth, f4);
                    } else {
                        Gfx_AddPrimByDepth(z, f4);
                    }
                }
            }
            started = 1;
        }
        a.vx += da.vx;
        a.vy += da.vy;
        a.vz += da.vz;
        b.vx += db.vx;
        b.vy += db.vy;
        b.vz += db.vz;
        ((s16 *)prevA)[0] = ((s16 *)xyA)[0];
        ((s16 *)prevA)[1] = ((s16 *)xyA)[1];
        ((s16 *)prevB)[0] = ((s16 *)xyB)[0];
        ((s16 *)prevB)[1] = ((s16 *)xyB)[1];
    }
}

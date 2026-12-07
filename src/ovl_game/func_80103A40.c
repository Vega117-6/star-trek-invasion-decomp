/** Gfx_DrawWorldTriangleG3 @ 0x80103A40 (GAME.OVL) [confirmed]
 * Vec3_Sub of the 3 world points from camera 0x80058C98+8, scale to 14 bits, RotTransPers3 with matrix
 * 0x8005B400 and Gfx_AddPolyG3 with depth (otz<<shift)-param_5 minimum 10; no direct caller (dead code or called
 * via pointer).
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

void Vec3_Sub(VECTOR *out, VECTOR *a, void *b);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
void Gfx_AddPolyG3(s32 a0, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 a4, s32 a5);

extern MATRIX D_8005B400;
extern u8 *g_CurrentCamera[];

void Gfx_DrawWorldTriangleG3(s32 color, VECTOR *p0, VECTOR *p1, VECTOR *p2, s32 maxZ)
{
    VECTOR d0, d1, d2;
    SVECTOR s0, s1, s2;
    s32 sxy0[2], sxy1[2], sxy2[2];
    s32 p, flag;
    s32 shift;
    s32 bits;
    s32 depth;

    Vec3_Sub(&d0, p0, g_CurrentCamera[0] + 8);
    Vec3_Sub(&d1, p1, g_CurrentCamera[0] + 8);
    Vec3_Sub(&d2, p2, g_CurrentCamera[0] + 8);
    bits = (__builtin_abs(d0.vx) | __builtin_abs(d0.vy) | __builtin_abs(d0.vz)) >> 14;
    for (shift = 0; bits != 0; shift++) {
        bits >>= 1;
    }
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    s0.vx = d0.vx >> shift;
    s0.vy = d0.vy >> shift;
    s0.vz = d0.vz >> shift;
    s1.vx = d1.vx >> shift;
    s1.vy = d1.vy >> shift;
    s1.vz = d1.vz >> shift;
    s2.vx = d2.vx >> shift;
    s2.vy = d2.vy >> shift;
    s2.vz = d2.vz >> shift;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    depth = RotTransPers3(&s0, &s1, &s2, sxy0, sxy1, sxy2, &p, &flag);
    depth <<= shift + 2;
    depth -= maxZ;
    if (depth <= 0) {
        depth = 10;
    }
    Gfx_AddPolyG3(color, sxy0, sxy1, sxy2, 1, depth);
}

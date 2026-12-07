/** Gfx_ProjectPoints @ 0x80103C30 (GAME.OVL) [confirmed]
 * For N world points (stride 0x10) subtracts the camera (0x80058C98+8), projects with RotTransPers to screen xy
 * and writes the depth minus a bias.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

extern MATRIX D_8005B400;
extern u8 *g_CurrentCamera;

void Vec3_Sub(VECTOR *out, VECTOR *a, void *b);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);

void Gfx_ProjectPoints(VECTOR *points, s32 *sxy, s32 *out, s32 count, s32 threshold)
{
    VECTOR diff;
    SVECTOR sv;
    s32 p;
    s32 flag;
    u16 i;
    s32 shift;
    s32 bits;
    s32 depth;

    for (i = 0; i < count; i++) {
        Vec3_Sub(&diff, points, g_CurrentCamera + 8);
        bits = (__builtin_abs(diff.vx) | __builtin_abs(diff.vy) | __builtin_abs(diff.vz)) >> 14;
        for (shift = 0; bits != 0; shift++) {
            bits >>= 1;
        }
        D_8005B400.t[0] = 0;
        D_8005B400.t[1] = 0;
        D_8005B400.t[2] = 0;
        sv.vx = diff.vx >> shift;
        sv.vy = diff.vy >> shift;
        sv.vz = diff.vz >> shift;
        SetRotMatrix(&D_8005B400);
        SetTransMatrix(&D_8005B400);
        depth = RotTransPers(&sv, sxy, &p, &flag);
        depth = (depth << (shift + 2)) - threshold;
        if (depth <= 0) {
            depth = 10;
        }
        *out = depth;
        out++;
        points++;
        sxy++;
    }
}

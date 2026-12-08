#include "common.h"
/** Cam_ObjectViewMatrixNear @ 0x800D68E0 (GAME.OVL) [confirmed]
 * Identical to Cam_ObjectViewMatrix (same camera matrix 8005B400, same 3 gte_rtir, translation relative to
 * DAT_80058C98+8 reduced by one shift) but returns -1 if the shift is >= 4 instead of >= 6; callers
 * Proj_DrawClass5/6, Projectile_DrawModel, Fx_DrawAttachedGlow.
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 pad[8]; VECTOR pos; } Camera;
extern MATRIX D_8005B400;
extern Camera *g_CurrentCamera;

s32 Cam_ObjectViewMatrixNear(VECTOR *pos, MATRIX *src, MATRIX *dst)
{
    VECTOR d;
    SVECTOR s;
    s32 shift;
    s32 m;

    gte_MulMatrix0(&D_8005B400, src, dst);
    d.vx = pos->vx - g_CurrentCamera->pos.vx;
    d.vy = pos->vy - g_CurrentCamera->pos.vy;
    d.vz = pos->vz - g_CurrentCamera->pos.vz;
    shift = 0;
    m = (__builtin_abs(d.vx) | __builtin_abs(d.vy) | __builtin_abs(d.vz)) >> 14;
    while (m != 0) {
    m >>= 2;
    shift += 2;
    }
    if (shift >= 4) {
    return -1;
    }
    s.vx = d.vx >> shift;
    s.vy = d.vy >> shift;
    s.vz = d.vz >> shift;
    dst->m[0][0] >>= shift;
    dst->m[0][1] >>= shift;
    dst->m[0][2] >>= shift;
    dst->m[1][0] >>= shift;
    dst->m[1][1] >>= shift;
    dst->m[1][2] >>= shift;
    dst->m[2][0] >>= shift;
    dst->m[2][1] >>= shift;
    dst->m[2][2] >>= shift;
    gte_ApplyMatrix(&D_8005B400, &s, dst->t);
    return shift;
}

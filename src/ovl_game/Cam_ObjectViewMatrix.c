#include "common.h"
/** Cam_ObjectViewMatrix @ 0x800D6B68 (GAME.OVL) [confirmed]
 * Rotates the three columns of matrix param_2 with the camera 8005B400 (gte_ldclmv/rtir/stclmv), computes the
 * translation = object pos - DAT_80058C98+8 reduced by a shift of 2 for every 2 bits above 0x3FFF, transforms it
 * into param_3->t and returns the shift or -1 if >= 6; callers Trail_DrawAll, Flash_DrawAll, ShieldBubble_Draw,
 * Vortex_Draw, Arena_DrawBoundaryWall.
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 pad[8]; VECTOR pos; } Camera;
extern MATRIX D_8005B400;
extern Camera *g_CurrentCamera;

s32 Cam_ObjectViewMatrix(VECTOR *pos, MATRIX *src, MATRIX *dst)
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
    if (shift >= 6) {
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

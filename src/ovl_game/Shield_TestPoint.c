#include "common.h"
/** Shield_TestPoint @ 0x800EE258 (GAME.OVL) [confirmed]
 * Point against the object's ellipsoid (half-axes 8005c9d4+idx*100, reciprocals +8, radius rec+0x18): 1 if d2 <
 * r2-8*t2, 2 if |sqrt(d2)-r| < thickness param_3, 0 outside; writes the world normal to 8011e558/5c/60; callers
 * Collision_UpdateAll, Shield_CheckDomeHit, Shield_UpdateDome.
 */

typedef struct ShieldParams {
    u8 pad0[0x18];
    s16 radius;
} ShieldParams;

typedef struct ShieldModelDef {
    u8 pad0[0x24];
    s16 rad[4];
    s16 scale[3];
    u8 pad32[0x64 - 0x32];
} ShieldModelDef;

typedef struct TestObj {
    u8 pad0[0xD];
    s8 shift;
    u8 padE[6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xEC];
    u8 matrix[0x30];
    u8 pad13C[0x24];
    s16 model;
} TestObj;

extern ShieldModelDef D_8005C9B0[];
extern TestObj *g_PlayerShips;
extern s16 g_TurretMode;
extern s16 D_80118FB4[];
extern s16 D_8011E550[];
extern s32 D_8011E558[];
extern s32 D_8011E55C[];
extern s32 D_8011E560[];

extern ShieldParams *Shield_GetParams(TestObj *obj);
extern void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
extern void ApplyMatrixLV(void *m, s32 *in, s32 *out);
extern void Math_NormalizeVector(s32 *in, s32 *out);
extern s32 Math_Sqrt(s32 v);

s32 Shield_TestPoint(s32 *pt, TestObj *obj, s32 margin) {
    ShieldModelDef *def;
    s16 *rad;
    s16 *scl;
    s32 shift;
    ShieldParams *params;
    s32 d[3];
    s32 out[3];
    s32 sc[3];
    s32 limit;
    s32 v;
    s32 a;
    s32 b;
    s32 c;
    s32 r;
    s32 sumsq;
    s32 sq0;
    s32 sq1;
    s32 sq2;
    s32 marginSq;
    s32 rSq;
    s32 *n;
    s32 amt;
    s32 t;
    s32 k;

    def = &D_8005C9B0[obj->model];
    if (obj == g_PlayerShips && g_TurretMode != 0) {
        shift = 2;
        rad = D_80118FB4;
        scl = D_8011E550;
    } else {
        rad = def->rad;
        scl = def->scale;
        shift = obj->shift;
    }
    params = Shield_GetParams(obj);
    if (shift >= 0) {
        amt = shift;
        d[0] = (pt[0] - obj->x) >> amt;
        d[1] = (pt[1] - obj->y) >> amt;
        d[2] = (pt[2] - obj->z) >> amt;
    } else {
        amt = -shift;
        d[0] = (pt[0] - obj->x) << amt;
        d[1] = (pt[1] - obj->y) << amt;
        d[2] = (pt[2] - obj->z) << amt;
    }
    limit = (rad[3] * params->radius) >> 12;
    if (limit < __builtin_abs(d[0])) return 0;
    if (limit < __builtin_abs(d[1])) return 0;
    if (limit < __builtin_abs(d[2])) return 0;
    ApplyTransposeMatrixLV(obj->matrix, d, out);
    sc[0] = a = (out[0] * scl[0]) >> 12;
    sc[1] = b = (out[1] * scl[1]) >> 12;
    sc[2] = c = (out[2] * scl[2]) >> 12;
    r = params->radius;
    v = __builtin_abs(a) | __builtin_abs(b) | __builtin_abs(c) | r;
    k = 0;
    while (v >= 0x80) {
        v >>= 1;
        k++;
    }
    sc[0] >>= k;
    sq0 = sc[0] * sc[0];
    sc[1] >>= k;
    sq1 = sc[1] * sc[1];
    sc[2] >>= k;
    sq2 = sc[2] * sc[2];
    margin >>= k;
    marginSq = margin * margin;
    r >>= k;
    rSq = r * r;
    sumsq = sq0 + sq1 + sq2;
    if (sumsq < rSq - (marginSq << 3)) {
        n = D_8011E558;
        n[0] = (out[0] << 12) / (((rad[0] * r) >> 12) * ((rad[0] * r) >> 12));
        D_8011E55C[0] = (out[1] << 12) / (((rad[1] * r) >> 12) * ((rad[1] * r) >> 12));
        D_8011E560[0] = (out[2] << 12) / (((rad[2] * r) >> 12) * ((rad[2] * r) >> 12));
        ApplyMatrixLV(obj->matrix, n, n);
        Math_NormalizeVector(n, n);
        return 1;
    }
    if (rSq + (marginSq << 3) < sumsq) {
        return 0;
    }
    if (__builtin_abs(Math_Sqrt(sumsq) - r) < margin) {
    n = D_8011E558;
    n[0] = (out[0] << 12) / (((rad[0] * r) >> 12) * ((rad[0] * r) >> 12));
    D_8011E55C[0] = (out[1] << 12) / (((rad[1] * r) >> 12) * ((rad[1] * r) >> 12));
    D_8011E560[0] = (out[2] << 12) / (((rad[2] * r) >> 12) * ((rad[2] * r) >> 12));
    ApplyMatrixLV(obj->matrix, n, n);
    Math_NormalizeVector(n, n);
    return 2;
    }
    return 0;
}

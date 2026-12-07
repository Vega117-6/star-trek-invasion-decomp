/** Ai_ComputeAvoidPoint @ 0x80083A48 (GAME.OVL) [confirmed]
 * Direction from the obstacle (param_2) toward the ship, rotated by a random angle (&0x1FF, sign per side) with
 * Math_RotateMatrixY, escape point = position + Z*param_6 written to param_5 (ext+0x128); height corrected with
 * type+0x30 for capitals or +-4*radius if the obstacle is a capital. Callers Ai_UpdateCollisionAvoidance,
 * Ai_UpdateAttack, Ai_StartEvade.
 */
#include "common.h"

typedef struct { u8 pad[0xC8]; s16 typeIndex; } ShipModel;
typedef struct { u8 pad[0x30]; s16 avoidScale; } ShipType;
typedef struct {
    ShipModel *model;
    u8 pad4[0x10];
    s32 pos[3];
    u8 pad20[0xDC];
    s32 flags;
    u8 pad100[0xC];
    s16 mat[9];
} Ship;
typedef struct {
    ShipModel *model;
    u8 pad4[0x10];
    s32 pos[3];
    u8 pad20[0xD8];
    s32 offset;
    s32 flags;
    u8 pad100[0xC];
    s16 mat[9];
} Other;

extern s32 D_8005695C;
extern ShipType *D_8011C2FC;

void Vec3_Sub(s32 *, s32 *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
void ApplyTransposeMatrixLV(void *, s32 *, s32 *);
void Math_SetIdentityMatrix(s32 *);
void Math_RotateMatrixY(s32 *, s32 *, s32);
void ApplyMatrixLV(s32 *, s32 *, s32 *);
void Math_LookAtMatrix(s32 *, s32 *, s32 *);
void Math_AddScaledZAxis(s32 *, s32 *, s32);

void Ai_ComputeAvoidPoint(Ship *ship, Other *other, s32 *target, s32 unused, s32 *out, s32 dist) {
    s32 mat[8];
    s32 dir[4];
    s32 tmp[3];
    s32 r;
    s32 rnd;

    if (target == 0) {
        target = other->pos;
    }
    Vec3_Sub(dir, ship->pos, target);
    Math_NormalizeVector(dir, dir);
    ApplyTransposeMatrixLV(&other->mat, dir, tmp);
    r = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
    D_8005695C = r;
    rnd = r & 0x1FF;
    Math_SetIdentityMatrix(mat);
    if (tmp[0] >= 0) {
        Math_RotateMatrixY(mat, mat, rnd);
    } else {
        Math_RotateMatrixY(mat, mat, -rnd);
    }
    ApplyMatrixLV(mat, dir, dir);
    tmp[0] = -ship->mat[1];
    tmp[1] = -ship->mat[4];
    tmp[2] = -ship->mat[7];
    Math_LookAtMatrix(dir, tmp, mat);
    out[0] = ship->pos[0];
    out[1] = ship->pos[1];
    out[2] = ship->pos[2];
    Math_AddScaledZAxis(mat, out, dist);
    if (ship->flags & 0x100000) {
        ShipType *type = (ShipType *)((u8 *)D_8011C2FC + ship->model->typeIndex * 0x44);
        s32 scale = type->avoidScale;
        out[1] = target[1] + (((out[1] - target[1]) * scale) >> 8);
        return;
    }
    if (other->flags & 0x100000) {
        s32 v;
        if (target[1] >= ship->pos[1]) {
            v = -(other->offset * 4);
        } else {
            v = other->offset * 4;
        }
        out[1] = out[1] + v;
    }
}

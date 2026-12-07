/** Collision_BounceOffHull @ 0x800B9BB4 (GAME.OVL) [confirmed]
 * Ship speed (+0x2c..0x34) = (zeroed if opposite to normal g8011d880 with dot<-3000) +
 * normal*(g80116d94*1.5)>>12, extra *0x200 if the other has flag +0x104&0x200000, corrects the position with the
 * other's rotation, sets +0xf4=6000 and inverts angular velocities +0xe0..0xee, zeroes thrust and calls
 * Player_ResetThrust.
 */
#include "common.h"

typedef struct ShipDef {
    u8 pad0[0x2C];
    s32 mass;
} ShipDef;

typedef struct Ship {
    ShipDef *def;
    s16 rot[3];
    u8 pad0A[3];
    s8 shift;
    u8 pad0E[6];
    s32 pos[3];
    u8 pad20[0xC];
    s32 vel[3];
    u8 padCopy[0xA8];
    s16 outMat[9];
    u8 padF2[2];
    s16 hullTimer;
    u8 padF6[10];
    s32 flags100;
    s32 flags104;
    u8 pad108[4];
    s16 mat[9];
} Ship;

s32 Math_DotProduct(s32 *a, s32 *b);
void Math_NormalizeVector(s32 *a, s32 *b);
void Math_SetIdentityMatrix(s32 *m);
void Math_RotateMatrixYXZ(s32 *m, s32 a, s32 b, s32 c);
void ApplyMatrixLV(s32 *m, s32 *v, s32 *out);
void Player_CancelManeuvers(s32 a);

extern s32 D_80116D94;
extern s32 D_8011D880;
extern s32 D_8011D884;
extern s32 D_8011D888;
extern s16 D_8011DAF6;
extern Ship *g_PlayerShips;

void Collision_BounceOffHull(Ship *a, Ship *b) {
    s32 n[3];
    s32 d[3];
    s32 tmp[3];
    s32 v[3];
    s32 mat[8];
    s32 k;
    s32 t;

    k = D_80116D94 + (D_80116D94 >> 1);
    n[0] = D_8011D880;
    n[1] = D_8011D884;
    n[2] = D_8011D888;
    d[0] = (D_8011D880 * k) >> 12;
    d[1] = (D_8011D884 * k) >> 12;
    d[2] = (D_8011D888 * k) >> 12;
    if (b->def != 0 && *(s16 *)((u8 *)b->def + 0x6E) == 7 && *(s8 *)((u8 *)b + 0xD) > 0) {
        d[0] = d[0] + ((a->pos[0] - b->pos[0]) << 2);
        d[1] = d[1] + ((a->pos[1] - b->pos[1]) << 2);
        d[2] = d[2] + ((a->pos[2] - b->pos[2]) << 2);
    }
    if (a->vel[0] != 0) {
        if (a->vel[1] != 0) {
            Math_NormalizeVector(tmp, tmp);
            if (Math_DotProduct(tmp, n) < -0xBB8) {
                a->vel[0] = 0;
                a->vel[1] = 0;
                a->vel[2] = 0;
            }
        }
    }
    a->vel[0] = a->vel[0] + d[0];
    a->vel[1] = a->vel[1] + d[1];
    a->vel[2] = a->vel[2] + d[2];
    if (b->flags104 & 0x200000) {
        a->vel[0] = a->vel[0] + (d[0] << 9);
        a->vel[1] = a->vel[1] + (d[1] << 9);
        a->vel[2] = a->vel[2] + (d[2] << 9);
    }
    if ((*(s32 *)b->rot != 0 || b->rot[2] != 0) && D_8011DAF6 == 0) {
        v[0] = a->pos[0] - b->pos[0];
        v[1] = a->pos[1] - b->pos[1];
        v[2] = a->pos[2] - b->pos[2];
        Math_SetIdentityMatrix(mat);
        Math_RotateMatrixYXZ(mat, b->rot[0] * 2, b->rot[1] * 2, b->rot[2] * 2);
        ApplyMatrixLV(mat, v, v);
        a->pos[0] = b->pos[0] + v[0];
        a->pos[1] = b->pos[1] + v[1];
        a->pos[2] = b->pos[2] + v[2];
    }
    {
    s32 m, mt, v0, v1, mass;
    m = b->mat[2];
    if (m * n[0] + b->mat[5] * n[1] + b->mat[8] * n[2] > 0) {
        if (b->def != 0) {
            a->pos[0] = a->pos[0] + ((m * (b->def->mass >> 6)) >> 12);
            a->pos[1] = a->pos[1] + ((b->mat[5] * (b->def->mass >> 6)) >> 12);
            mass = b->def->mass;
            do { mt = b->mat[8]; v1 = a->vel[1]; v0 = a->vel[0]; } while (0);
            t = mt * (mass >> 6);
            m = a->pos[2];
            a->vel[0] = v0 + (v0 >> 1);
            a->vel[1] = v1 + (v1 >> 1);
            mt = a->vel[2]; mt += mt >> 1; a->vel[2] = mt;
            m += t >> 12; a->pos[2] = m;
        }
    }
    }
    a->hullTimer = 0x1770;
    a->outMat[0] = -a->mat[0];
    a->outMat[3] = -a->mat[3];
    a->outMat[6] = -a->mat[6];
    a->outMat[1] = a->mat[1];
    a->outMat[4] = a->mat[4];
    a->outMat[7] = a->mat[7];
    a->outMat[2] = -a->mat[2];
    a->outMat[5] = -a->mat[5];
    a->outMat[8] = -a->mat[8];
    a->def->mass = 0;
    if (a == g_PlayerShips) {
        Player_CancelManeuvers(0);
    } else {
        Player_CancelManeuvers(1);
    }
}

#include "common.h"
/** Turret_FireLeadShotAtPlayer @ 0x800D0AEC (GAME.OVL) [confirmed]
 * If player 0 is within param_4, shifts the origin with matrix +0x10C and shift +0xD, computes the aim point
 * with Ai_ComputeLeadAim (if it fails uses ship speed +0x110/+0x116/+0x11C and projectile speed 0x9C4), orients
 * with Math_MatrixFromDirection and fires with Projectile_SpawnFromOwner (damage +0x50/+0x52 << param_3), sound
 * 0x1B if frame&7 != 0; callers Ai_TryFireAtPlayer (range 150000) and Borg_UpdateWavePhase.
 */

typedef struct Model {
    u8 pad[0x2C];
    s32 scale;
} Model;

typedef struct Player {
    Model *model;
    u8 pad0[0x10];
    s32 pos[3];
    u8 pad1[0xF0];
    s16 vx;
    u8 pad2[4];
    s16 vy;
    u8 pad3[4];
    s16 vz;
} Player;

typedef struct Turret {
    u8 pad0[0xD];
    s8 shift;
    u8 pad1[6];
    s32 pos[3];
    u8 pad2[0xEC];
    u8 matrix[0x30];
} Turret;

typedef struct Shot {
    u8 pad0[0x18];
    u8 rot[0x14];
    u8 pos[0x24];
    s16 sx;
    s16 sy;
    u8 pad1[0x18];
    void *owner;
} Shot;

extern Player *D_80115ED4;
extern u32 D_800569BC;
extern u8 D_80118958[];
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void ApplyMatrix(void *, void *, void *);
extern s32 Turret_ComputeLeadAim(void *, void *, void *);
extern void Math_NormalizeVector(void *, void *);
extern void Math_MatrixFromDirection(void *, void *);
extern Shot *Projectile_SpawnTurretShot(Turret *, void *, s32, void *);
extern void Math_CopyMatrixRot(void *, void *);
extern void Snd_PlayAtPosition(void *, s32);

void Turret_FireLeadShotAtPlayer(Turret *t, void *mat, s32 shift, s32 range) {
    s32 aim[8];
    s32 diff[4];
    s32 pos[3];
    s32 speed;
    s32 amt;
    s32 sh;
    s32 q;
    Shot *shot;

    diff[0] = D_80115ED4->pos[0] - t->pos[0];
    diff[1] = D_80115ED4->pos[1] - t->pos[1];
    diff[2] = D_80115ED4->pos[2] - t->pos[2];
    if (range < Math_ApproxDistance3(diff[0], diff[1], diff[2])) return;
    pos[0] = t->pos[0];
    pos[1] = t->pos[1];
    pos[2] = t->pos[2];
    if (mat != 0) {
        ApplyMatrix(t->matrix, mat, pos);
        sh = t->shift;
        amt = __builtin_abs(sh);
        if (sh < 0) {
            pos[0] >>= t->shift;
            pos[1] >>= t->shift;
            pos[2] >>= t->shift;
        } else {
            pos[0] <<= amt;
            pos[1] <<= amt;
            pos[2] <<= amt;
        }
        pos[0] += t->pos[0];
        pos[1] += t->pos[1];
        pos[2] += t->pos[2];
    }
    speed = Turret_ComputeLeadAim(pos, D_80115ED4, diff);
    if (speed == 0) {
        q = Math_ApproxDistance3(D_80115ED4->pos[0] - pos[0], D_80115ED4->pos[1] - pos[1], D_80115ED4->pos[2] - pos[2]) / 2000;
        diff[0] = D_80115ED4->pos[0] + (((D_80115ED4->vx * (D_80115ED4->model->scale >> 8)) * q) >> 12) - pos[0];
        diff[1] = D_80115ED4->pos[1] + (((D_80115ED4->vy * (D_80115ED4->model->scale >> 8)) * q) >> 12) - pos[1];
        diff[2] = D_80115ED4->pos[2] + (((D_80115ED4->vz * (D_80115ED4->model->scale >> 8)) * q) >> 12) - pos[2];
        speed = 0x9C4;
        Math_NormalizeVector(diff, diff);
    }
    Math_MatrixFromDirection(aim, diff);
    shot = Projectile_SpawnTurretShot(t, diff, speed, pos);
    if (shot == 0) return;
    Math_CopyMatrixRot(aim, shot->rot);
    shot->owner = D_80118958;
    if (shift != 0) {
        shot->sx <<= shift;
        shot->sy <<= shift;
    }
    if (D_800569BC & 7) {
        Snd_PlayAtPosition(shot->pos, 0x1B);
    }
}

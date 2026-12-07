/** Spine_UpdateTurret @ 0x800C6FD8 (GAME.OVL) [confirmed]
 * Installed in +0x48 by NamedObj_SetupSpine 800C6C48 on 2 turrets (Trk 0x6D, parent in +0xD0): moves along a
 * segment (+0x54/+0x60) with states +0x96 0 wait, 1 aim, 2 fire; fires 20 percent per frame with
 * Projectile_SpawnWithVelocity if the camera ship is within 150000 and aligned (dot>=0xBB9); self-destructs if
 * parent +0xC==0 or +0x169>1.
 */
#include "common.h"

typedef struct Turret {
    s32 from[3];      /* 0x00 */
    s32 to[3];        /* 0x0C */
    s32 target[3];    /* 0x18 */
    s32 offset[3];    /* 0x24 */
    s32 dir[3];       /* 0x30 */
    s16 rot[3];       /* 0x3C */
    s16 state;        /* 0x42 */
    u16 timer;        /* 0x44 */
    u16 spin;         /* 0x46 */
    u16 spinSpeed;  /* 0x48 */
    s16 aimStep;      /* 0x4A */
    s16 speed;        /* 0x4C */
    s16 speedGoal;    /* 0x4E */
} Turret;

typedef struct Parent {
    u8 pad0[0xC];
    s8 active;        /* 0x0C */
    u8 pad1[7];
    s32 pos[3];       /* 0x14 */
    u8 pad2[0xEC];
    s32 mat[8];       /* 0x10C */
    u8 pad3[0x169 - 0x12C];
    u8 mode;          /* 0x169 */
} Parent;

typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x14];
    s32 pos[3];       /* 0x14 */
    u8 pad1[0x50 - 0x20];
    void (*think)(Obj *);   /* 0x50 */
    Turret turret;    /* 0x54 */
    u8 pad3[0xD0 - 0x54 - sizeof(Turret)];
    Parent *parent;   /* 0xD0 */
    u8 pad4[0x10C - 0xD4];
    s32 mat[8];       /* 0x10C */
};

#define AIM(o) (*(s16 *)((u8 *)(o) + 0x9C))
#define AIMGOAL(o) (*(s16 *)((u8 *)(o) + 0x9E))

typedef struct Ref { void *pad; Obj *obj; } Ref;
 typedef struct RefBox { Ref *p; } RefBox;

extern Turret *D_8011DAB8;
extern Ref *D_80058C98;
extern s32 D_8005695C;

s32 Math_RandRange(s32 lo, s32 hi);
s32 Math_RandRangeSigned(s32 lo, s32 hi);
void Math_NormalizeVector(s32 *in, s32 *out);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
s32 Math_DotProduct(s32 *a, s32 *b);
void ApplyMatrixLV(void *m, void *in, void *out);
void Math_CopyMatrixRot(void *src, void *dst);
void Math_RotateMatrixYXZ(void *m, s16 x, s16 y, s16 z);
void Math_RotateMatrixZ(void *in, void *out, s16 z);
void Projectile_SpawnTurretBolt(Obj *o, s32 *dir, s32 speed, s32 *pos, s32 kind);

void Spine_UpdateTurret(Obj *self) {
    Parent *parent = self->parent;
    s32 delta[4];
    s32 vec[4];
    s32 facing[4];
    s32 dist;
    s32 dot;
    s32 r;

    D_8011DAB8 = &self->turret;
    if (parent->active == 0) {
        self->think(self);
        return;
    }
    if (parent->mode >= 2) {
        self->think(self);
        return;
    }

    if (AIMGOAL(self) < AIM(self)) {
        AIM(self) -= 1;
        if (AIM(self) < AIMGOAL(self)) AIM(self) = AIMGOAL(self);
    } else if (AIM(self) < AIMGOAL(self)) {
        AIM(self) += 1;
        if (AIMGOAL(self) < AIM(self)) AIM(self) = AIMGOAL(self);
    }

    if (D_8011DAB8->speedGoal < D_8011DAB8->speed) {
        D_8011DAB8->speed -= 10;
        if (D_8011DAB8->speed < D_8011DAB8->speedGoal) D_8011DAB8->speed = D_8011DAB8->speedGoal;
    } else if (D_8011DAB8->speed < D_8011DAB8->speedGoal) {
        D_8011DAB8->speed += 10;
        if (D_8011DAB8->speedGoal < D_8011DAB8->speed) D_8011DAB8->speed = D_8011DAB8->speedGoal;
    }

    switch (D_8011DAB8->state) {
    case 0:
        D_8011DAB8->timer -= 1;
        if ((s16)D_8011DAB8->timer <= 0) {
            s32 r0 = Math_RandRange(0, 255);
            delta[0] = ((D_8011DAB8->to[0] - D_8011DAB8->from[0]) * r0) >> 8;
            delta[1] = ((D_8011DAB8->to[1] - D_8011DAB8->from[1]) * r0) >> 8;
            delta[2] = ((D_8011DAB8->to[2] - D_8011DAB8->from[2]) * r0) >> 8;
            D_8011DAB8->target[0] = D_8011DAB8->from[0] + delta[0];
            D_8011DAB8->target[1] = D_8011DAB8->from[1] + delta[1];
            D_8011DAB8->target[2] = D_8011DAB8->from[2] + delta[2];
            D_8011DAB8->state = 1;
            D_8011DAB8->speedGoal = Math_RandRange(100, 200);
            D_8011DAB8->aimStep = (D_8011DAB8->speedGoal / 4) * Math_RandRangeSigned(1, 1);
            D_8011DAB8->dir[0] = D_8011DAB8->target[0] - D_8011DAB8->offset[0];
            D_8011DAB8->dir[1] = D_8011DAB8->target[1] - D_8011DAB8->offset[1];
            D_8011DAB8->dir[2] = D_8011DAB8->target[2] - D_8011DAB8->offset[2];
            Math_NormalizeVector(D_8011DAB8->dir, D_8011DAB8->dir);
        }
        break;
    case 1:
        vec[0] = D_8011DAB8->target[0] - D_8011DAB8->offset[0];
        vec[1] = D_8011DAB8->target[1] - D_8011DAB8->offset[1];
        vec[2] = D_8011DAB8->target[2] - D_8011DAB8->offset[2];
        if (Math_ApproxDistance3(vec[0], vec[1], vec[2]) < 1000) {
            facing[0] = -*(s16 *)((u8 *)self + 0x110);
            facing[1] = -*(s16 *)((u8 *)self + 0x116);
            facing[2] = -*(s16 *)((u8 *)self + 0x11C);
            Math_NormalizeVector(facing, facing);
            vec[0] = D_80058C98->obj->pos[0] - self->pos[0];
            vec[1] = D_80058C98->obj->pos[1] - self->pos[1];
            vec[2] = D_80058C98->obj->pos[2] - self->pos[2];
            Math_NormalizeVector(vec, vec);
            dot = Math_DotProduct(vec, facing);
            D_8011DAB8->aimStep = 0;
            D_8011DAB8->speedGoal = 0;
            dist = Math_ApproxDistance3(((RefBox *)&D_80058C98)->p->obj->pos[0] - self->pos[0],
                                        D_80058C98->obj->pos[1] - self->pos[1],
                                        D_80058C98->obj->pos[2] - self->pos[2]);
            if (dist > 0x249EF) {
                goto reset;
            }
            if (dot >= 0xBB9) goto fire;
            if (dot < 0x321) {
                goto reset;
            }
            r = Math_RandRange(0, 100);
            if (r < 0x32) {
                fire:
                D_8011DAB8->state = 2;
                D_8011DAB8->timer = Math_RandRange(30, 90);
            } else {
reset:
                D_8011DAB8->state = 0;
                D_8011DAB8->timer = Math_RandRange(30, 90);
                D_8011DAB8->aimStep = 0;
                D_8011DAB8->speedGoal = 0;
            }
        }
        break;
    case 2:
        if (Math_RandRange(0, 100) < 20) {
            vec[0] = D_80058C98->obj->pos[0] - self->pos[0];
            vec[1] = D_80058C98->obj->pos[1] - self->pos[1];
            vec[2] = D_80058C98->obj->pos[2] - self->pos[2];
            Math_NormalizeVector(vec, vec);
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            vec[0] -= 0x80;
            vec[0] += D_8005695C & 0xFF;
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            vec[1] -= 0x80;
            vec[1] += D_8005695C & 0xFF;
            { s32 z = vec[2];
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            vec[2] = z - 0x80;
            vec[2] += D_8005695C & 0xFF; }
            Projectile_SpawnTurretBolt(self, vec, 0x898, self->pos, 6);
        }
        D_8011DAB8->timer -= 1;
        if ((s16)D_8011DAB8->timer <= 0) {
            D_8011DAB8->state = 0;
            D_8011DAB8->timer = Math_RandRange(1, 30);
        }
        break;
    }

    if (D_8011DAB8->speed != 0) {
        D_8011DAB8->offset[0] += (D_8011DAB8->dir[0] * D_8011DAB8->speed) >> 12;
        D_8011DAB8->offset[1] += (D_8011DAB8->dir[1] * D_8011DAB8->speed) >> 12;
        D_8011DAB8->offset[2] += (D_8011DAB8->dir[2] * D_8011DAB8->speed) >> 12;
    }
    ApplyMatrixLV(parent->mat, D_8011DAB8->offset, self->pos);
    self->pos[0] += parent->pos[0];
    self->pos[1] += parent->pos[1];
    self->pos[2] += parent->pos[2];
    Math_CopyMatrixRot(parent->mat, self->mat);
    Math_RotateMatrixYXZ(self->mat, D_8011DAB8->rot[0], D_8011DAB8->rot[1], D_8011DAB8->rot[2]);
    D_8011DAB8->spin += D_8011DAB8->spinSpeed;
    Math_RotateMatrixZ(self->mat, self->mat, D_8011DAB8->spin);
}

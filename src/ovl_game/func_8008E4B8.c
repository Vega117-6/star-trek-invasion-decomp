/** Fx_UpdateObjectEmitter @ 0x8008E4B8 (GAME.OVL) [confirmed]
 * Verified: counter +0x70 which, at 0, reloads from +0x6C; position/orientation from object +0x54 (+8..+0x10,
 * with angles +0x14..+0x18 if it has no reference +0x1C; otherwise +0x14.. and column +0x110/116/11C of the
 * reference); if the reference is dead (+0xC==0) destroys itself; if +0x60==0
 * Fx_SpawnSparkBurst(pos,n,+0x64,color,+0x68), otherwise Fx_SpawnSparkJet(pos,dir,n,+0x64,color,+0x68,+0x60);
 * +0x74 emissions (0 = infinite), at 0 calls +0x4C.
 */
#include "common.h"

typedef struct EmitSub {
    u8 pad0[0xC];
    s8 alive;
    u8 padD[7];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xF0];
    s16 vx;
    u8 pad112[4];
    s16 vy;
    u8 pad118[4];
    s16 vz;
} EmitSub;

typedef struct EmitTarget {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 ry;
    u16 rz;
    u8 pad1A[2];
    EmitSub *sub;
} EmitTarget;

typedef struct Emitter {
    EmitTarget *target;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 reload;
    s32 timer;
    s32 count;
} Emitter;

typedef struct EmitObj {
    u8 pad0[0x4C];
    void (*onDone)(struct EmitObj *);
    u8 pad50[4];
    Emitter em;
} EmitObj;

void Math_SetIdentityMatrix(s16 *m);
void Math_RotateMatrixYXZ(s16 *m, u16 a, u16 b, u16 c);
void Fx_SpawnSparkBurst(s32 *pos, s32 a, s32 b, s32 c, s32 d);
void Fx_SpawnSparkJet(s32 *pos, s32 *vel, s32 a, s32 b, s32 c, s32 d, s32 e);

void Fx_UpdateObjectEmitter(EmitObj *obj) {
    s32 pos[3];
    s32 vel[3];
    s16 mat[16];
    Emitter *em = &obj->em;

    obj->em.timer--;
    if (obj->em.timer > 0) {
        return;
    }
    obj->em.timer = obj->em.reload;
    if (obj->em.target->sub != 0) {
        if (obj->em.target->sub->alive == 0) {
            obj->onDone(obj);
            return;
        }
        pos[0] = obj->em.target->sub->x;
        pos[1] = obj->em.target->sub->y;
        pos[2] = obj->em.target->sub->z;
        vel[0] = obj->em.target->sub->vx;
        vel[1] = obj->em.target->sub->vy;
        vel[2] = obj->em.target->sub->vz;
    } else {
        pos[0] = obj->em.target->x;
        pos[1] = obj->em.target->y;
        pos[2] = obj->em.target->z;
        Math_SetIdentityMatrix(mat);
        Math_RotateMatrixYXZ(mat, obj->em.target->rx, obj->em.target->ry, obj->em.target->rz);
        vel[0] = mat[2];
        vel[1] = mat[5];
        vel[2] = mat[8];
    }
    if (em->fC == 0) {
        Fx_SpawnSparkBurst(pos, em->f4, em->f10, em->f8, em->f14);
    } else {
        Fx_SpawnSparkJet(pos, vel, em->f4, em->f10, em->f8, em->f14, em->fC);
    }
    if (em->count != 0) {
        em->count--;
        if (em->count <= 0) {
            obj->onDone(obj);
        }
    }
}

#include "common.h"
/** Proj_FireHomingMissile @ 0x800E06DC (GAME.OVL) [confirmed]
 * Read: Snd 0x35, Proj_Alloc(...,10,0x1d), +0x10=player ship, +0x58=Trail_Create with color 0x2b3e3f, +4=3000,
 * flag +8|=0x1000, +0x7C=target (if 0 flies straight at speed arma[+0x5e8], otherwise +0x74/+0x78=vel<<8 and
 * +0x80=duration*30); only caller Player_UpdateSpecialMode.
 */

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Missile {
    u8 pad0[4];
    s16 life;
    s16 f6;
    u16 flags;
    u8 padA[6];
    void *owner;
    s32 ownerId;
    u8 pad18[0x2C - 0x18];
    s32 px, py, pz;
    s32 qx, qy, qz;
    s32 vx, vy, vz;
    u8 pad50[8];
    s32 trail;
    u8 pad5C[0x74 - 0x5C];
    s32 f74;
    s32 f78;
    s32 target;
    s16 f80;
    s16 f82;
    s16 f84;
    s16 f86;
} Missile;

typedef struct Owner {
    struct OwnerInner *inner;
    u8 pad4[0x164 - 4];
    s16 id;
} Owner;

typedef struct OwnerInner {
    u8 pad0[0x50];
    s32 f50;
} OwnerInner;

typedef struct Camera {
    u8 pad0[4];
    Owner *owner;
} Camera;

typedef struct Stats {
    u8 pad0[0x5E8];
    u16 speed;
    u8 pad5EA[0xE];
    u16 turn;
} Stats;

extern void Math_CopyMatrixRot(void *, void *);
extern void Math_NormalizeVector(s32 *, s32 *);
extern Missile *Proj_Alloc(s32, s32, s32);
extern void Snd_PlayAtPosition(void *, s32);
extern s32 Trail_Create(s32, s32, s32, s32, s32, s32);
extern Stats *D_8011C308;
extern Camera *g_CurrentCamera[];

Missile *Proj_FireHomingMissile(Vec3 *pos, s32 target, s16 *mat) {
    s32 v[3];
    Stats *stats;
    Missile *m;

    Snd_PlayAtPosition(pos, 0x35);
    stats = D_8011C308;
    m = Proj_Alloc(g_CurrentCamera[0]->owner->inner->f50, 0xA, 0x1D);
    if (m != 0) {
        m->owner = g_CurrentCamera[0]->owner;
        m->ownerId = g_CurrentCamera[0]->owner->id;
        m->px = m->qx = pos->x;
        m->py = m->qy = pos->y;
        m->pz = m->qz = pos->z;
        m->life = 0xBB8;
        m->trail = Trail_Create(0, 0, 0xE, 0x2B3E3F, 0, 7);
        m->target = target;
        m->flags |= 0x1000;
        m->f80 = stats->turn * 0x1E;
        m->f86 = 0;
        m->f6 = 0;
        Math_CopyMatrixRot(mat, (u8 *)m + 0x18);
        if (target != 0) {
            m->f74 = stats->speed << 8;
            m->f78 = stats->speed << 8;
            m->f84 = 0x1E;
            m->f82 = 3;
        } else {
            v[0] = mat[2];
            v[1] = mat[5];
            v[2] = mat[8];
            Math_NormalizeVector(v, v);
            m->vx = (v[0] * stats->speed) >> 12;
            m->vy = (v[1] * stats->speed) >> 12;
            m->vz = (v[2] * stats->speed) >> 12;
        }
    }
    return m;
}

#include "common.h"
/** Weapon_UpdateDeployedTorpedo @ 0x800B24F8 (GAME.OVL) [confirmed]
 * Read and verified: installed as +0x48 by Weapon_DeployTorpedo (800b22a4); initial thrust +0x54 (decreases by
 * +0x58) along the Z column, acceleration +0x64 (+0x60 up to +0x62) along column +0x10E/+0x114/+0x11A, at
 * +0x5C<=0 calls +0x50.
 */

typedef struct TorpedoThrust {
    s32 boost;
    s32 decay;
    s32 counter;
    u16 step;
    s16 max;
    s16 cur;
} TorpedoThrust;

typedef struct Torpedo {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0x30];
    void (*onExpire)(struct Torpedo *);
    TorpedoThrust thrust;
    u8 pad68[0x94];
    u32 flags;
    u8 pad100[0xE];
    s16 vx0;
    s16 vx1;
    s16 padVx;
    s16 vy0;
    s16 vy1;
    s16 padVy;
    s16 vz0;
    s16 vz1;
} Torpedo;

void Weapon_UpdateDeployedTorpedo(Torpedo *t) {
    TorpedoThrust *th = &t->thrust;
    s32 boost;

    t->flags |= 0x200;
    boost = th->boost;
    if (boost != 0) {
        boost -= th->decay;
        th->boost = boost;
        if (boost <= 0) {
            th->boost = 0;
        } else {
            t->x += (t->vx1 * boost) >> 12;
            t->y += (t->vy1 * th->boost) >> 12;
            t->z += (t->vz1 * th->boost) >> 12;
        }
    }
    if (th->cur < th->max) {
        th->cur = th->cur + th->step;
    }
    t->x += (t->vx0 * th->cur) >> 12;
    t->y += (t->vy0 * th->cur) >> 12;
    t->z += (t->vz0 * th->cur) >> 12;
    th->counter--;
    if (th->counter <= 0) {
        t->onExpire(t);
    }
}

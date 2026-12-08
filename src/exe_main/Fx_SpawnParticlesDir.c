#include "common.h"
/** Fx_SpawnParticlesDir @ 0x80033590 (SLUS_009.24) [confirmed]
 * Verified: like Fx_SpawnParticlesRandom (same pool and 0x1C records, life 10..60, size
 * 0x8005C370+(rand&99)-0x20), but the velocity is param_2 (3-int direction, 12-bit) * (param_5 +
 * Math_RandRange(100,400)) >> 12 plus noise -0x20+(rand&0x3F) per axis; param_3=colour, param_4=count. Callers:
 * BorgTube_UpdateDisabledSpinner, Ship_UpdateHullEmitters, Tractor_PlayContactEffect.
 */

typedef struct Particle {
    s32 pos[3];
    s32 owner;
    s16 vel[3];
    s16 alive;
    s16 life;
    s16 spin;
} Particle;

s32 D_80056B78;
s32 D_80056B7C;
Particle *D_80056B70;
extern s16 D_8005905E;
extern s32 D_8005695C;
extern u16 D_8005C370[];

s32 Math_RandRange(s32 lo, s32 hi);
#define RND() (D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5))
void Fx_SpawnParticlesDir(s32 *pos, s32 *dir, s32 owner, s32 count, s32 speed) {
    s32 i;
    Particle *p;
    s32 r;

    D_80056B78 = 1;
    for (i = 0; i < count; i++) {
        p = &D_80056B70[D_80056B7C++];
        if (D_80056B7C >= D_8005905E) {
            D_80056B7C = 0;
        }
        p->alive = 1;
        p->pos[0] = pos[0];
        p->pos[1] = pos[1];
        p->pos[2] = pos[2];
        r = speed + Math_RandRange(100, 400);
        p->vel[0] = (dir[0] * r) >> 12;
        p->vel[1] = (dir[1] * r) >> 12;
        p->vel[2] = (dir[2] * r) >> 12;
        p->vel[0] += (RND() & 0x3F) - 0x20;
        p->owner = owner;
        p->vel[1] += (RND() & 0x3F) - 0x20;
        p->vel[2] += (RND() & 0x3F) - 0x20;
        p->life = (RND() & 0x63) + D_8005C370[0] - 0x20;
        p->spin = Math_RandRange(10, 60);
    }
}

/** Fx_SpawnParticlesRandom @ 0x80033434 (SLUS_009.24) [confirmed]
 * Verified: param_1=position (3 ints), param_2=RGB colour, param_3=count, param_4/param_5=per-axis velocity
 * range (Math_RandRangeSigned). Circular pool: slot 0x80056B70 + cursor 0x80056B7C*0x1C; cursor reset at
 * 0x8005905E (overwrites the oldest particles). Record 0x1C: +0..8 position, +0xC colour, +0x10/12/14 velocity
 * (shorts), +0x16 active=1, +0x18 size = 0x8005C370 + (rand&99) - 0x20, +0x1A life = Math_RandRange(10,0x3C)
 * frames. Sets 0x80056B78=1. Callers: Ai_UpdateWeakSpot, BorgTube_OnElementShipDestroyed, Model_DrawNode,
 * Ship_OnDestroyed, Ship_UpdateHullEmitters (all GAME).
 */
#include "common.h"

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
s32 Math_RandRangeSigned(s32 lo, s32 hi);

void Fx_SpawnParticlesRandom(s32 *pos, s32 owner, s32 count, s32 lo, s32 hi) {
    s32 i;
    Particle *p;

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
        p->vel[0] = Math_RandRangeSigned(lo, hi);
        p->vel[1] = Math_RandRangeSigned(lo, hi);
        p->vel[2] = Math_RandRangeSigned(lo, hi);
        p->owner = owner;
        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        p->life = (D_8005695C & 0x63) + D_8005C370[0] - 0x20;
        p->spin = Math_RandRange(10, 60);
    }
}

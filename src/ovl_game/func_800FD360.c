#include "common.h"
/** Vortex_UpdateParticles @ 0x800FD360 (GAME.OVL) [confirmed]
 * For the 0x8A particles: the first 18 spawn 1 per frame on a ring of radius 8000+rand(0,4000), the other 120
 * (15 groups of 8) one group every 8 frames with radius 4000+rand(0,8000)+-500..1000; the live ones use
 * Vortex_SwirlParticle (s=4), pos += vel>>5, vel -= vel>>4 and phase +0x1E up to 0x800 then they die; update
 * +0x48 of Hazard_CreateGravityWell and called from 800FDB4C in states 1-2.
 */

typedef struct VortexParticle {
    s16 x, y, z;
    s16 life;
} VortexParticle;

typedef struct VortexVel {
    s16 x, y;
} VortexVel;

typedef struct VortexData {
    u8 pad0[2];
    s16 count;
    u8 pad4[8];
    VortexParticle particles[1];
} VortexData;

extern s32 g_FrameCounter;
s32 Math_RandRange(s32, s32);
s32 rsin(s32);
s32 rcos(s32);
void Vortex_SwirlParticle(VortexParticle *p, VortexVel *v, s32 n);

void Vortex_UpdateParticles(void *arg0) {
    s32 i;
    VortexParticle *p;
    VortexData *d;
    VortexVel *v;

    s32 ang, rad, a2, r2, k;
    s32 spawned = 0;
    s32 bursts = 0;

    d = *(VortexData **)((u8 *)arg0 + 0x9C);
    p = d->particles;
    v = (VortexVel *)((u8 *)d + 0x45C);

    for (i = 0; i < d->count; i++, p++, v++) {
        if (p->life != 0) {
            Vortex_SwirlParticle(p, v, 4);
            p->x += v->x >> 5;
            p->y += v->y >> 5;
            v->x -= v->x >> 4;
            v->y -= v->y >> 4;
            p->life += 30;
            if (p->life > 0x800) {
                p->life = 0;
            }
        } else if (i < 18) {
            if (spawned <= 0) {
                ang = Math_RandRange(0, 0xFFF);
                rad = Math_RandRange(0, 0xFA0) + 0x1F40;
                p->x = (rsin(ang) * rad) >> 12;
                p->y = (-rcos(ang) * rad) >> 12;
                spawned++;
                p->z = 0;
                p->life = 1;
                v->x = 0;
                v->y = 0;
            }
        } else if (bursts <= 0 && !(g_FrameCounter & 7)) {
            ang = Math_RandRange(0, 0xFFF);
            rad = Math_RandRange(0, 0x1F40) + 0xFA0;
            for (k = 0; k < 8; k++) {
                a2 = ang + Math_RandRange(0, 0x50);
                r2 = 0;
                if (k & 1) {
                    r2 = rad - Math_RandRange(0x1F4, 0x3E8);
                } else {
                    r2 = rad + Math_RandRange(0x1F4, 0x3E8);
                }
                p[k].x = (rsin(a2) * r2) >> 12;
                p[k].y = (-rcos(a2) * r2) >> 12;
                p[k].z = 0;
                p[k].life = 1;
                v[k].x = 0;
                v[k].y = 0;
                if (k & 1) {
                    ang += Math_RandRange(0xC8, 0x1F4); ang &= 0xFFF;
                }
            }
            bursts++;
        }
    }
}

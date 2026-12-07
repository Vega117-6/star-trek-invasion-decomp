/** Fx_SpawnImpactFlash @ 0x8010DFC0 (GAME.OVL) [confirmed]
 * Param (pos*, vel* or NULL, color A, color B, ?, damage). Ring of 25 at 0x80120978 (index 0x80121168, wraps at
 * >0x18): +0 pos, +0x10 vel (0 if NULL), +0x20 life 0xF, +0x22 size A = 400*d with d = min(damage,0x28), +0x24
 * size B = d*0xFA, +0x26/+0x28 random angles (xorshift 0x8005695C & 0xFFF), +0x2A random angular speed
 * (Rand(0,+75) or Rand(0,-75) depending on index parity and DAT_800569BC), +0x2C/+0x30 colors A/B with high byte
 * 0x2E (at +0x2F/+0x33), activity flag 0x801206EC = 1. Callers: Ship_ApplyDamage (0x800BADC8, 0x800BB25C,
 * 0x800BB2A8, colors from 0x80116B5C[class]+weapon*0x10 +4/+8), Fx_ProjectileImpact (0x800B77A8),
 * Borg_CollidePartWithProjectiles, Borg_BlockProjectilesBehind, Arena_DestroyProjectilesOutside.
 */
#include "common.h"

typedef struct ImpactFlash {
    s32 pos[3];
    s32 pad;
    s32 vel[3];
    s32 pad2;
    s16 life;
    s16 f22;
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2A;
    s32 col0;
    s32 col1;
} ImpactFlash;

extern s32 D_80121168;
extern ImpactFlash *D_80120978;
extern s32 g_RandomSeed;
extern s32 g_FrameCounter;
extern s32 D_801206EC;
s32 Math_RandRange(s32 a, s32 b);

void Fx_SpawnImpactFlash(s32 *pos, s32 *vel, s32 c0, s32 c1, s32 arg4, s32 size) {
    ImpactFlash *f;
    s32 mode;
    s32 idx;
    s32 seed;
    s32 seed2;
    s32 r;

    mode = 1;
    idx = D_80121168;
    f = D_80120978 + idx;
    D_80121168 = idx + 1;
    if (idx + 1 >= 25) {
        D_80121168 = 0;
    }
    f->life = 15;
    f->pos[0] = pos[0];
    f->pos[1] = pos[1];
    f->pos[2] = pos[2];
    if (vel != 0) {
        f->vel[0] = vel[0];
        f->vel[1] = vel[1];
        f->vel[2] = vel[2];
    } else {
        f->vel[0] = 0;
        f->vel[1] = 0;
        f->vel[2] = 0;
    }
    switch (mode) {
    case 0:
        f->col0 = 0xA0A0A0;
        f->col1 = c0;
        ((u8 *)f)[0x2F] = 0x2E;
        ((u8 *)f)[0x33] = 0x2E;
        break;
    case 1:
        f->col0 = c0;
        f->col1 = c1;
        ((u8 *)f)[0x2F] = 0x2E;
        ((u8 *)f)[0x33] = 0x2E;
        break;
    }
    if (size >= 41) {
        size = 40;
    }
    f->f22 = size * 400;
    f->f24 = size * 250;
    seed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
    f->f26 = seed & 0xFFF;
    *(volatile s32 *)&g_RandomSeed = seed;
    seed2 = (-seed >> 3) ^ (seed << 5);
    *(volatile s32 *)&g_RandomSeed = seed2;
    f->f28 = seed2 & 0xFFF;
    if ((D_80121168 ^ g_FrameCounter) & 1) {
        r = Math_RandRange(0, 0x4B);
    } else {
        r = Math_RandRange(0, -0x4B);
    }
    f->f2A = r;
    D_801206EC = 1;
}

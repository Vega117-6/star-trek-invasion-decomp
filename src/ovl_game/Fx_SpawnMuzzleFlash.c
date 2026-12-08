#include "common.h"
/** Fx_SpawnMuzzleFlash @ 0x8010F960 (GAME.OVL) [confirmed]
 * Param (obj, pos4*, color A, color B). Callers: Projectile_SpawnTinted (0x800B1D10),
 * Weapon_FireProjectilePrimary (0x800B3664), Ship_UpdateHotspotTurrets (0x800C7D24),
 * Weapon_FirePlasmaBurstVolley (0x800FAC30), Carrier_Update (0x80111B08). Takes the next slot of the ring of 10
 * (0x80121164): flag +0 = 1, life +2 = 4, random angle +4, viewport +6 = 0 (obj == player 1 0x80115ED4), 1
 * (player 2 0x80115ED8) or -1, object +0x28, matrix +0x2C = 0x8005BDC4 / 0x8005BF84 / obj+0x10C, offset +0x30 (4
 * words), colors +0xC/+0x10 with high byte 0x2E. Returns the slot.
 */

typedef struct Quad {
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
} Quad;

typedef struct MuzzleFlash {
    s16 active;
    s16 frameStep;
    s16 seedBits;
    s16 dir;
    s32 unk08;
    s32 arg2;
    s32 arg3;
    s32 unk14[5];
    s32 owner;
    void *texture;
    Quad pos;
} MuzzleFlash;

extern s32 g_RandomSeed;
extern s32 g_PlayerShips;
extern s32 D_80115ED8;
extern MuzzleFlash D_801206F8[];
extern s32 D_80121164;
extern s32 D_8005BDC4;
extern s32 D_8005BF84;

MuzzleFlash *Fx_SpawnMuzzleFlash(s32 owner, Quad *src, s32 arg2, s32 arg3) {
    MuzzleFlash *flash;
    s32 index;
    s32 next;
    s32 seed;
    s32 nextSeed;

    index = D_80121164;
    next = index + 1;
    D_80121164 = next;
    flash = &D_801206F8[index];
    if (next >= 10) {
        D_80121164 = 0;
    }
    flash->active = 1;
    flash->pos = *src;
    flash->arg2 = arg2;
    ((u8 *)flash)[0xF] = 0x2E;
    flash->arg3 = arg3;
    ((u8 *)flash)[0x13] = 0x2E;
    flash->owner = owner;
    seed = g_RandomSeed;
    nextSeed = ((s32) -seed >> 3) ^ (seed << 5);
    g_RandomSeed = nextSeed;
    flash->seedBits = nextSeed & 0xFFF;
    if (owner == g_PlayerShips) {
        flash->texture = &D_8005BDC4;
    } else if (owner == D_80115ED8) {
        flash->texture = &D_8005BF84;
    } else {
        flash->texture = (void *) (owner + 0x10C);
    }
    flash->frameStep = 4;
    if (owner == g_PlayerShips) {
        flash->dir = 0;
    } else if (owner == D_80115ED8) {
        flash->dir = 1;
    } else {
        flash->dir = -1;
    }
    return flash;
}

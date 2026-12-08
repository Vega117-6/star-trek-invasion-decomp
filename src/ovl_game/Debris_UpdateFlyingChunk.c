#include "common.h"
/** Debris_UpdateFlyingChunk @ 0x80089130 (GAME.OVL) [confirmed]
 * Verified: timer +0xB8 (set by Ship_BreakApart to Math_RandRange(900,3000) frames); each frame adds
 * +0x60/+0x64/+0x68 to angles +0xE/+0x10/+0x12 and +0x54/+0x58/+0x5C to position +0x14..+0x1C; at timer<=0
 * explodes: 2 x (Snd_PickExplosionLarge+Snd_PlayAtPosition), Fx_SpawnShipExplosion, then +0x4C. Installed in
 * +0x48 by Ship_BreakApart (r.293)
 */

typedef struct DebrisChunk {
    s32 unk00[3];
    s16 unk0C;
    u16 angleA;
    u16 angleB;
    u16 angleC;
    s32 posA;
    s32 posB;
    s32 posC;
    s32 unk20[11];
    void (*onExpire)(void *);
    s32 unk50;
    s32 posDeltaA;
    s32 posDeltaB;
    s32 posDeltaC;
    s32 angleDeltaA;
    s32 angleDeltaB;
    s32 angleDeltaC;
    s32 unk6C[19];
    s32 life;
} DebrisChunk;

s32 Snd_PickExplosionLarge(void);
void Snd_PlayAtPosition(void *pos, s32 sound);
void Fx_SpawnShipExplosion(DebrisChunk *chunk);

void Debris_UpdateFlyingChunk(DebrisChunk *chunk) {
    chunk->angleA += chunk->angleDeltaA;
    chunk->angleB += chunk->angleDeltaB;
    chunk->angleC += chunk->angleDeltaC;
    chunk->posA += chunk->posDeltaA;
    chunk->posB += chunk->posDeltaB;
    chunk->posC += chunk->posDeltaC;
    chunk->life--;
    if (chunk->life > 0) {
        return;
    }
    Snd_PlayAtPosition(&chunk->posA, Snd_PickExplosionLarge());
    Snd_PlayAtPosition(&chunk->posA, Snd_PickExplosionLarge());
    Fx_SpawnShipExplosion(chunk);
    chunk->onExpire(chunk);
}

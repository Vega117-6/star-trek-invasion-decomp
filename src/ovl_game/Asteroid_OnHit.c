#include "common.h"
/** Asteroid_OnHit @ 0x800C657C (GAME.OVL) [confirmed]
 * Always sparks via Fx_SpawnSparkBurst; only if the node model +0x5A == da86 (large rock): 1/64 (rand&0x3F) or
 * One Hit Kill 8005BD9A breaks it (if da84<200: 10..25 fragments if scale>=-2, Fx_SpawnShipBreakup,
 * Asteroid_FreeNode), otherwise every >10 frames Snd_PlayExplosion and 50 percent a fragment; callers also
 * Beam_HitTestObjects.
 */

typedef struct Asteroid {
    s32 x, y, z;
    u8 pad0[0x28];
    s16 dx, dy, dz;
    u8 pad1[0x0C];
    s16 size;
    u8 pad2[0x12];
    s16 kind;
} Asteroid;

void Asteroid_FreeNode(Asteroid *);
void Asteroid_SpawnFragments(void *, s16, s32, s32, s32);
void Fx_SpawnModelBreakup(Asteroid *, void *, s16, s16, s32, void *);
void Fx_SpawnSparkBurst(void *, s32, s32, s32, s32);
s16 Math_RandRange(s32, s32);
void Snd_PlayExplosion(void *, s32);
extern s16 D_8005BD9A;
extern s16 D_8011DA84;
extern s16 D_8011DA86;
extern s32 D_8011DAB0;
extern s32 g_FrameCounter;
extern s32 g_RandomSeed;

void Asteroid_OnHit(Asteroid *a, void *player) {
    s32 pos[3];
    s32 seed;
    s32 old;

    Fx_SpawnSparkBurst(player, 0x10, 0, -4, 0xF);
    if (a->kind == D_8011DA86) {
        old = g_RandomSeed;
        seed = (-old >> 3) ^ (old << 5);
        g_RandomSeed = seed;
        if ((seed & 0x3F) == 0 || D_8005BD9A != 0) {
            if (D_8011DA84 < 0xC8) {
                pos[0] = a->x - a->dx;
                pos[1] = a->y - a->dy;
                pos[2] = a->z - a->dz;
                if (a->size >= -2) {
                    Asteroid_SpawnFragments(a, Math_RandRange(0xA, 0x19), 0x12C, 0x3C, 0x129);
                }
                Fx_SpawnModelBreakup(a, (u8 *)a + 0x14, a->kind, a->size, 0, player);
                Asteroid_FreeNode(a);
            }
        } else if (g_FrameCounter - D_8011DAB0 >= 0xB) {
            Snd_PlayExplosion(player, a->size - 3);
            old = g_RandomSeed;
        seed = (-old >> 3) ^ (old << 5);
            g_RandomSeed = seed;
            if ((seed & 1) == 0) {
                Asteroid_SpawnFragments(player, 1, 0x12C, 0x3C, 0x129);
                D_8011DAB0 = g_FrameCounter;
            }
        }
    }
}

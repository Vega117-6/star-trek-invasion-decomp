#include "common.h"
/** Ship_OnDestroyed @ 0x800C0FD8 (GAME.OVL) [confirmed]
 * Snd_PlayExplosion; ship scale +0xd<2 only Fx_SpawnShipExplosion, otherwise sparks, screen flash (0xa0,0,0x40)
 * and Ship_SpawnWreck; spawns N wreckage pieces (Fx_SpawnWreckageChunk) with N = short +0x22 of the class table
 * (8011c2fc step 0x44); then callback +0x4c.
 */

#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern void *g_ShipTypes;
extern s16 g_TurretMode;
extern s16 D_8011A190;

extern void Snd_PlayExplosion(void *pos, s32 kind);
extern void Fx_SpawnShipExplosion(void *ship);
extern void Fx_SpawnSparkBurst(void *pos, s32 a, s32 b, s32 c, s32 d);
extern void Fx_AddScreenFlash(s32 a, s32 b, s32 c);
extern s32 Ship_SpawnWreck(void *ship);
extern void Fx_SpawnParticlesRandom(void *pos, s32 color, s32 a, s32 b, s32 c);
extern void Fx_SpawnWreckageChunk(void *pos, s32 a, s16 chunk, s32 c, s32 d);

void Ship_OnDestroyed(void *arg0) {
    void *pos;
    void *types;
    s8 kind;
    s32 small;
    u8 *shipType;
    s16 i;

    kind = FIELD(arg0, s8, 0xD);
    small = kind < 2;
    pos = (u8 *)arg0 + 0x14;
    shipType = (u8 *)g_ShipTypes + FIELD(FIELD(arg0, void *, 0), s16, 0xC8) * 0x44;
    Snd_PlayExplosion(pos, kind);
    if (small) {
        Fx_SpawnShipExplosion(arg0);
    } else {
        Fx_SpawnSparkBurst(pos, 0x32, 0x80, 0xFFFF, 0xF);
        Fx_AddScreenFlash(0xA0, 0, 0x40);
        if (Ship_SpawnWreck(arg0) == 0) {
            Fx_SpawnShipExplosion(arg0);
            Fx_SpawnParticlesRandom(pos, 0x808080, 0x28, 0x14, 0x186);
        }
    }
    if (FIELD(shipType, u16, 0x22) != 0 && g_TurretMode == 0) {
        for (i = 0; i < (s32)FIELD(shipType, u16, 0x22); i++) {
            Fx_SpawnWreckageChunk((u8 *)arg0 + 0x14, 0x168, D_8011A190, 1, -3);
        }
    }
    ((void (*)(void *))FIELD(arg0, void *, 0x4C))(arg0);
}

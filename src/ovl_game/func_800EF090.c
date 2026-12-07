/** Shield_UpdateDomeFx @ 0x800EF090 (GAME.OVL) [confirmed]
 * If the dome is dead (+0xc==0) zeroes 8011e540, otherwise updates the turrets (Ship_UpdateHotspotTurrets if
 * *(+0x144)&1==0), decrements 8011e548 and generates Shield_SpawnHit hits: every 16 frames at the Z pole +-4000
 * (color 100,150,200 written to 80119248) and at frame&7==4 at a random point (color 10,50,100); from
 * Shield_UpdateDome.
 */
#include "common.h"

extern void Ship_UpdateHotspotTurrets(void *ship);
extern void Shield_SpawnHit(void *ship, s32 *position, s32 kind);
extern s32 Math_RandRange(s32 min, s32 max);

typedef struct DomeShip {
    u8 unk0[0xC];
    s8 domeActive;
    u8 unk1[7];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 unk2[0x144 - 0x20];
    u32 *hotspotFlags;
} DomeShip;

extern DomeShip *D_8011E544;
extern s32 D_8011E540;
extern s32 D_8011E548;
extern s32 g_FrameCounter;
extern u8 D_80119248;
extern u8 D_80119249;
extern u8 D_8011924A;

void Shield_UpdateDomeFx(void) {
    DomeShip *ship = D_8011E544;
    s32 spawnPos[3];
    s32 frame;
    s32 randomZ;

    if (ship == NULL) {
        return;
    }
    if (ship->domeActive == 0) {
        D_8011E540 = 0;
        return;
    }
    if ((*ship->hotspotFlags & 1) == 0) {
        Ship_UpdateHotspotTurrets(ship);
    }
    if (D_8011E540 == 0) {
        return;
    }
    if (D_8011E548 != 0) {
        D_8011E548 = D_8011E548 - 1;
    }
    {
        frame = g_FrameCounter;
        if ((frame & 0xF) == 0) {
            D_80119248 = 100;
            D_80119249 = 150;
            D_8011924A = 200;
            if ((frame & 0x1F) != 0) {
                spawnPos[0] = ship->posX;
                spawnPos[1] = ship->posY;
                spawnPos[2] = ship->posZ + 0xFA0;
            } else {
                spawnPos[0] = ship->posX;
                spawnPos[1] = ship->posY;
                spawnPos[2] = ship->posZ - 0xFA0;
            }
            Shield_SpawnHit(ship, spawnPos, 0);
        }
    }
    if ((g_FrameCounter & 7) != 4) {
        return;
    }
    spawnPos[0] = Math_RandRange(-1000, 1000) + ship->posX;
    spawnPos[1] = Math_RandRange(-1000, 1000) + ship->posY;
    randomZ = Math_RandRange(-0xFA0, 0xFA0);
    D_80119248 = 10;
    D_80119249 = 50;
    D_8011924A = 100;
    spawnPos[2] = randomZ + ship->posZ;
    Shield_SpawnHit(ship, spawnPos, 0);
}

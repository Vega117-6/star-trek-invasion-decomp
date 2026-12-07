/** Script_WarpInObject @ 0x800A0A20 (GAME.OVL) [confirmed]
 * Command 7 callback on (ship, args[nav,stop,flash]): creates the ship if missing (Mission_SpawnShip), zeroes
 * thrust if it is the player, Ship_StartWarpIn(entity, nav, speed = ship type +0x10 if args[1]==0 otherwise 0,
 * args[2]); Ship_StartWarpIn 800a0b18 uses args[2]!=0 for Fx_AddScreenFlash(0x50).
 */
#include "common.h"

void Mission_NopPreSpawnHook(void *, s32);
void *Mission_SpawnShip(void *);
void Player_CancelManeuvers(s32);
void Ship_StartWarpIn(void *, s32, s32, s32);
extern u8 *D_8011C2FC;
extern u8 *D_8011C29C;
s32 Script_WarpInObject(void *arg0, s32 *args) {
    u8 *ship;
    u8 *entry;
    u8 *row;
    s32 field0;
    s32 field1;
    s32 field2;
    s32 spawnTime;

    ship = *(u8 **)((u8 *)arg0 + 0x1C);
    field0 = *args;
    args++;
    field1 = *args;
    field2 = args[1];
    if (ship == NULL) {
        Mission_NopPreSpawnHook(arg0, 0);
        ship = Mission_SpawnShip(arg0);
    }
    row = D_8011C2FC + *(s16 *)(*(u8 **)ship + 0xC8) * 0x44;
    if (field1 != 0) {
        spawnTime = 0;
    } else {
        spawnTime = *(s32 *)(row + 0x10);
    }
    entry = D_8011C29C + *(u16 *)arg0 * 8;
    if (entry[4] & 1) {
        Player_CancelManeuvers(0);
    }
    *(s32 *)(ship + 0x44) = *(s32 *)(ship + 0x40);
    Ship_StartWarpIn(ship, field0, spawnTime, field2);
    return 1;
}

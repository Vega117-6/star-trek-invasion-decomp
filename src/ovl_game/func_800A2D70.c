/** Mission_SpawnDerelict @ 0x800A2D70 (GAME.OVL) [confirmed]
 * Mission_SpawnShip, then constant rotation +4/+6/+8 = 0x3c/-0x1d/-0x11, +0xfc|0x2000 and &~0x8000 (no radar),
 * +0x100|0x4000; callers Script_Cmd_SpawnDerelict and BorgTube_SpawnNodeShip (0x80104ed4).
 */
#include "common.h"

s32 Mission_NopPreSpawnHook(s32, s32);
void *Mission_SpawnShip(s32);

void Mission_SpawnDerelict(s32 arg0) {
    u8 *ship;
    s32 flagsA;
    s32 flagsB;
    s32 maskA = 0xFFFF7FFF;
    s32 maskB = 0x7FFFFFFF;

    Mission_NopPreSpawnHook(arg0, 0xE);
    ship = Mission_SpawnShip(arg0);
    flagsA = *(s32 *)(ship + 0xFC);
    flagsB = *(s32 *)(ship + 0x100);
    *(s32 *)(ship + 0xFC) = flagsA | 0x2000;
    *(s16 *)(ship + 4) = 0x3C;
    *(s16 *)(ship + 6) = -0x1D;
    *(s16 *)(ship + 8) = -0x11;
    *(s32 *)(ship + 0x100) = flagsB | 0x4000;
    *(s32 *)(ship + 0xFC) = *(s32 *)(ship + 0xFC) & maskA & maskB;
}

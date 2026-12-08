#include "common.h"
/** Asteroid_InitFieldRandomModels @ 0x8008EE08 (GAME.OVL) [confirmed]
 * Wrapper of Asteroid_InitField 800C4BC0 with type0=0, speed=0, direction=0, fixed resource 0x12A (branch with 4
 * random rock models Trk 0x77+rand) and 0x104; only caller Script_Cmd_SpawnAsteroidField 800A2C68 (opcode 53
 * SpawnAsteroidBackdrop).
 */

extern void Asteroid_InitField(s32, s32, s32, s32, s32, s32, s32, s32);

void Asteroid_InitFieldRandomModels(s32 a0, s32 a1, s32 a2, s32 a3) {
    Asteroid_InitField(a0, 0, a1, 0, 0, 0x12A, 0x104, a3);
}

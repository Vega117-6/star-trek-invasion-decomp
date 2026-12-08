#include "common.h"
/** Script_Cmd_SetCollisionProbeScale @ 0x800A4620 (GAME.OVL) [confirmed]
 * Cmd: 1 arg: writes 0x80116d94 (default 4000 in Game_ResetGlobals, Borg_BeginCorePhase 2500);
 * Collision_GetProbePoints 0x800b7198 multiplies probe points by scale>>12 (4096=1.0) and
 * Collision_BounceOffHull uses 1.5x. 1 use: MISS1 StartUp 2000.
 */

/* identical to Script_Cmd_SetWeaponsEnabled (matched), with its names changed by decomp.wtf */
extern u8 D_80116B82[];

s32 Script_Cmd_SetCollisionProbeScale(void *thread, s32 *args) {
    *(s32 *)(D_80116B82 + 0x212) = args[0];
    return 1;
}

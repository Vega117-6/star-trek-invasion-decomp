#include "common.h"
/** Script_Cmd_ForceSpawn @ 0x800A4D64 (GAME.OVL) [confirmed]
 * Cmd: 1 arg (target): Script_ApplyToTargetReset(arg0, 0, Script_ForceSpawnNow); returns 1. 13 uses in 8 files
 * (obj 6, grp 4, comp 3), in ABORT/Sequence aborted functions.
 */

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Script_ForceSpawnNow();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_ForceSpawn(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_ForceSpawnNow);
    return 1;
}

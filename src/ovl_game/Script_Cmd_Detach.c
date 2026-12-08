#include "common.h"
/** Script_Cmd_Detach @ 0x800A1E10 (GAME.OVL) [confirmed]
 * Command 26 (1 arg target): callback Script_DetachShip. 242 uses/35 files; mirror of command 16 (used in pairs
 * for the cameras).
 */

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Script_DetachShip();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_Detach(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_DetachShip);
    return 1;
}

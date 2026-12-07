/** Script_Cmd_SetShipHidden @ 0x800A4C3C (GAME.OVL) [confirmed]
 * Cmd: 2 args (target, on/off): Script_ApplyToTargetReset(arg0,&arg1,Script_SetShipHidden); returns 1. 18 uses
 * in 8 files (obj 11, grp 7), values 1 x10 / 0 x8; used for scripted Cloak/Uncloak in MISS12.
 */
#include "common.h"

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Script_SetShipHidden();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_SetShipHidden(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_SetShipHidden);
    return 1;
}

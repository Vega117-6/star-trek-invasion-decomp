/** Script_Cmd_ShowShipLabel @ 0x800A44C0 (GAME.OVL) [confirmed]
 * Cmd: 2 args (target, on/off): Script_ApplyToTargetReset(arg0,&arg1,Script_SetShipLabelVisible); returns 1. 88
 * uses in 12 files (obj 77, grp 7, comp 4), values 1 x52 / 0 x36.
 */
#include "common.h"

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Script_SetShipLabelVisible();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_ShowShipLabel(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_SetShipLabelVisible);
    return 1;
}

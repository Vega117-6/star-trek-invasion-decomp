#include "common.h"
/** Script_Cmd_HideFromRadar @ 0x800A43B8 (GAME.OVL) [confirmed]
 * Cmd: 2 args (target, mode): Script_ApplyToTargetReset(arg0, &arg1, Script_SetRadarVisibility); returns 1. 12
 * uses in 2 files (DMISS4/DMISS5, comp/grp targets), modes 0/1/2 all present.
 */

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Script_SetRadarVisibility();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_HideFromRadar(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_SetRadarVisibility);
    return 1;
}

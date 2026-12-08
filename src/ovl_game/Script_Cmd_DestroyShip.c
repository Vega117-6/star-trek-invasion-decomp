#include "common.h"
/** Script_Cmd_DestroyShip @ 0x800A2348 (GAME.OVL) [confirmed]
 * Cmd 36, 3 args: Script_ApplyToTargetReset(a0, &a1, 800a2374) on obj/group/component; a1=mode, a2=notify. 705
 * uses in 38 DSMs (a1=0 x573, a1=1 x132; a2=1 x393). Always returns 1.
 */

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Script_ExplodeOrRemoveShip();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_DestroyShip(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_ExplodeOrRemoveShip);
    return 1;
}

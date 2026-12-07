/** Script_Cmd_SetLeash @ 0x800A2BE8 (GAME.OVL) [confirmed]
 * Cmd 52, 3 args: Script_ApplyToTargetReset(a0, &a1, 800a2c14): a0 ships/group/component, a1 anchor object, a2
 * radius. 72 uses in 15 DSMs (a2: 500 x17, 90 x17, 40 x12).
 */
#include "common.h"

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Script_SetShipLeash();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_SetLeash(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_SetShipLeash);
    return 1;
}

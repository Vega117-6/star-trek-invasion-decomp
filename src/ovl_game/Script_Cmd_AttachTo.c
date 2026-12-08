#include "common.h"
/** Script_Cmd_AttachTo @ 0x800A16C8 (GAME.OVL) [confirmed]
 * Command 16 (3 args): arg0 child target, arg1 parent object, arg2 mode (1: also records the relative
 * orientation; 0: position offset only). Callback Script_AttachShipTo. 499 uses/38 files (arg2: 1 x408, 0 x91).
 */

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Script_AttachShipTo();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_AttachTo(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_AttachShipTo);
    return 1;
}

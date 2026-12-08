#include "common.h"
/** Script_Cmd_ActivateObject @ 0x800A0D1C (GAME.OVL) [confirmed]
 * Command 8 (1 arg target: object 703, group 234, composite 62 uses): Script_ApplyToTargetReset with callback
 * Mission_ActivateObject. 1003 uses/42 files: this is the command that 'creates' the ships in the DSMs.
 */

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Mission_ActivateObject();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_ActivateObject(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Mission_ActivateObject);
    return 1;
}

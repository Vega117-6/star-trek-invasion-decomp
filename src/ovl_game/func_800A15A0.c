#include "common.h"
/** Script_Cmd_SkipOrder @ 0x800A15A0 (GAME.OVL) [confirmed]
 * Command 76 (1 arg target): callback Ai_FinishOrderIfQueued 800a15cc: if the ship is alive and has queued
 * orders (entity+0x70 != 0) calls Ai_FinishOrder (moves to the next one). 53 uses/16 files.
 */

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Ai_FinishOrderIfQueued();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_SkipOrder(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Ai_FinishOrderIfQueued);
    return 1;
}

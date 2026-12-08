#include "common.h"
/** Script_Cmd_ClearOrders @ 0x800A1384 (GAME.OVL) [confirmed]
 * Command 15 (1 arg target): callback Ai_ClearOrders 800a13b0 (clears the queue of 14 orders of 0x24 bytes,
 * counters +0x70/+0x72/+0x74 and frees the lists). 404 uses/35 files.
 */

/* identical to Script_Cmd_WarpIn (matched), with its names changed by decomp.wtf */
void Ai_ClearOrders();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_ClearOrders(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Ai_ClearOrders);
    return 1;
}

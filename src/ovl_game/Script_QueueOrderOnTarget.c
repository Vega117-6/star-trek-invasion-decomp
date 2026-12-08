#include "common.h"
/** Script_QueueOrderOnTarget @ 0x800A0150 (GAME.OVL) [confirmed]
 * Handler of the order opcode (Script_Op_IssueOrder 8009de78, jal ~8009df18): sets 8011d55c=order type,
 * 8011d574=priority and calls Script_ApplyToTargetReset(args[0]=target, args+1, callback 0): each ship receives
 * Ai_PushOrder.
 */

extern u8 D_8011D55C, D_8011D574;
void Script_ApplyToTargetReset(s32, s32 *, s32);
s32 Script_QueueOrderOnTarget(void *self, s32 *args, s32 order, s32 param) {
    s32 a;
    D_8011D55C = order;
    D_8011D574 = param;
    a = *args;
    args++;
    Script_ApplyToTargetReset(a, args, 0);
    return 1;
}

#include "common.h"
/** Script_ApplyToTargetReset @ 0x8009FAF0 (GAME.OVL) [confirmed]
 * Zeroes 8011d598 (first object touched) and 8011d590 (count) and calls Script_ApplyToTarget; entry point of 14
 * callers (commands 7,8,15,16,26,76,... and Script_QueueOrderOnTarget). The two counters have no reader in
 * GAME.OVL: dead state.
 */

extern s32 D_8011D598;
extern u8 D_8011D590;
void Script_ApplyToTarget(s32, s32, s32, s32);
void Script_ApplyToTargetReset(s32 a0, s32 a1, s32 a2) {
    D_8011D598 = 0;
    D_8011D590 = 0;
    Script_ApplyToTarget(a0, a1, a2, 0);
}

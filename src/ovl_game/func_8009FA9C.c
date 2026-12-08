#include "common.h"
/** Script_ApplyToTargetDirect @ 0x8009FA9C (GAME.OVL) [confirmed]
 * Zeroes the counters and calls Script_ApplyToTarget with 8011d55c (queued order type) forced to 0xff, so
 * Script_ApplyToShip invokes the callback directly without Ai_PushOrder; restores the value. Only caller
 * Ai_AttackTargetInGroup 800a6c78. Nothing to do with groups.
 */

void Script_ApplyToTarget(s32 a, s32 b, s32 c, s32 d);
extern u8 D_8011D55C;
extern s8 D_8011D590;
extern s32 D_8011D598;

void Script_ApplyToTargetDirect(s32 a, s32 b, s32 c) {
    u8 temp_s0;

    temp_s0 = D_8011D55C;
    D_8011D598 = 0;
    D_8011D590 = 0;
    D_8011D55C = 0xFF;
    Script_ApplyToTarget(a, b, c, 0);
    D_8011D55C = temp_s0;
}

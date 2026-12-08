#include "common.h"
/** Ai_FireAtTargetAnyRange @ 0x80081A50 (GAME.OVL) [confirmed]
 * One-line wrapper: Ai_TryFireAtTarget(ship, 9999999, 1000, target) = infinite range, probability 1000 out of
 * 1000. Called by Ai_UpdateAttack (state 1, pass mode) and Ai_UpdateStrafeTargetOrder state 3.
 */

s32 Ai_TryFireAtTarget(void *, s32, s32, void *);
void Ai_FireAtTargetAnyRange(void *ship, void *target) {
    Ai_TryFireAtTarget(ship, 9999999, 1000, target);
}

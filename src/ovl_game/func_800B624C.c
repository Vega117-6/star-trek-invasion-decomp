/** Mission_CountRefAlive @ 0x800B624C (GAME.OVL) [confirmed]
 * Dispatches the reference: object (Ai_IsOrderTargetAlive -> 0/1), set (CountSetAlive) or group
 * (CountGroupAlive); sole caller Script_UpdateReinforcementTrigger.
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(s32 ref);
s32 Mission_CountGroupAlive(s32 ref);
s32 Mission_CountSetAlive(s32 ref);
s32 Mission_IsObjectRef(void);
s32 Mission_IsSetRef(s32 ref);

s32 Mission_CountRefAlive(s32 ref) {
    if (Mission_IsObjectRef() != 0) {
        return Ai_IsPlacedObjectAlive(ref) != 0;
    }
    if (Mission_IsSetRef(ref) == 0) {
        return Mission_CountGroupAlive(ref);
    }
    return Mission_CountSetAlive(ref);
}

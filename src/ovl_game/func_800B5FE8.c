#include "common.h"
/** Mission_CollectRefAlive @ 0x800B5FE8 (GAME.OVL) [confirmed]
 * (reference, array): set -> CollectSetAlive, group -> CollectGroupAlive; for a living single object writes 0
 * (NOT the pointer) and returns 1 (verified in the disassembly at 0x800b6024; the caller
 * Tractor_UpdateShipBeamTrigger handles the object first).
 */

s32 Ai_IsPlacedObjectAlive(s32);
s32 Mission_CollectGroupAlive(s32, s32 *);
s32 Mission_CollectSetAlive(s32, s32 *);
s32 Mission_IsObjectRef();
s32 Mission_IsSetRef(s32);

s32 Mission_CollectRefAlive(s32 arg0, s32 *arg1) {
    s32 result;

    result = 0;
    if (Mission_IsObjectRef() != 0) {
        if (Ai_IsPlacedObjectAlive(arg0) != 0) {
            *arg1 = 0;
            result = 1;
        }
    } else {
        if (Mission_IsSetRef(arg0) != 0) {
            result = Mission_CollectSetAlive(arg0, arg1);
        } else {
            result = Mission_CollectGroupAlive(arg0, arg1);
        }
    }
    return result;
}

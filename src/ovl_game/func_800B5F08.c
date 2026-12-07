/** Mission_PickRefTargetInRange @ 0x800B5F08 (GAME.OVL) [confirmed]
 * (ship, reference, radius): single object -> itself if alive, within distance <= radius and not hidden (0x10);
 * set -> Mission_PickSetMemberInRange; otherwise group -> Mission_PickGroupMemberInRange. Sole caller
 * Ai_UpdateScriptedFire.
 */
#include "common.h"

typedef struct ObjData {
    u8 pad0[0xFC];
    s32 flags;
} ObjData;

typedef struct Ref {
    u8 pad0[0x1C];
    ObjData *obj;
} Ref;

s32 Ai_IsPlacedObjectAlive(Ref *);
s32 Mission_IsObjectRef(Ref *);
s32 Mission_IsSetRef(Ref *);
Ref *Mission_PickGroupMemberInRange(Ref *, void *, s32);
Ref *Mission_PickSetMemberInRange(Ref *, void *, s32);
s32 Ship_GetDistance(void *, ObjData *);

Ref *Mission_PickRefTargetInRange(void *ship, Ref *ref, s32 range) {
    Ref *result = 0;

    if (Mission_IsObjectRef(ref)) {
        if (Ai_IsPlacedObjectAlive(ref)) {
            result = ref;
            if (range < Ship_GetDistance(ship, ref->obj) || (result->obj->flags & 0x10)) {
                result = 0;
            }
        }
    } else if (Mission_IsSetRef(ref)) {
        result = Mission_PickSetMemberInRange(ref, ship, range);
    } else {
        result = Mission_PickGroupMemberInRange(ref, ship, range);
    }
    return result;
}

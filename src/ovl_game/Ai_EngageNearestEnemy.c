#include "common.h"
/** Ai_EngageNearestEnemy @ 0x800A99CC (GAME.OVL) [confirmed]
 * Renamed: it does not receive a target but searches Ship_FindNearestEnemy(ship, filter 0/1/2) and assigns the
 * nearest enemy (opposite side, bit +0xFC&0x4000) with Ai_AssignLargeTarget (capital) or Ai_AssignTarget; if
 * none, Ai_FinishOrder and returns 0. Callers Ai_OrderEngage and Ai_TryRetargetFromOrder.
 */

typedef struct { u8 pad[0xFC]; s32 flags; } Ship;
typedef struct { u8 pad[0x1C]; Ship *ship; } PlacedObject;
s32 Ai_IsPlacedObjectAlive(PlacedObject *o);
Ship *Ship_FindNearestEnemy(Ship *s, s32 mode);
void Ai_AssignLargeTarget(Ship *s, Ship *t);
void Ai_AssignTarget(Ship *s, Ship *t);
void Ai_FinishOrder(Ship *s);
s32 Ai_EngageNearestEnemy(PlacedObject *o, s32 mode) {
    Ship *s;
    Ship *t;
    if (Ai_IsPlacedObjectAlive(o)) {
        s = o->ship;
        t = Ship_FindNearestEnemy(s, mode);
        if (t != NULL) {
            if (t->flags & 0x100000) {
                Ai_AssignLargeTarget(s, t);
            } else {
                Ai_AssignTarget(s, t);
            }
            return 1;
        }
        Ai_FinishOrder(s);
        return 0;
    }
    return 1;
}

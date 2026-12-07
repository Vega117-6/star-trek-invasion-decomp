/** Script_RaiseEventWithPair @ 0x800AD874 (GAME.OVL) [confirmed]
 * (record A, record B, event): arguments {A, B} (2), Script_RaiseEvent(*A,0xff,event,...) and
 * Script_DispatchEvent to the group. Callers: Tractor_* (events 0x1A/0x1B), Ship_Destroy, Ai_OrderSetAutoTarget.
 */
#include "common.h"

void Script_RaiseEvent(s32 a, s32 b, s32 ev, void *args, s32 n);
void Script_DispatchEvent(s32 *obj, s32 ev, s32 n, void *args, s32 d);
void Script_RaiseEventWithPair(s32 *obj, s32 b, u8 ev) {
    s32 pair[2];
    pair[0] = (s32)obj;
    pair[1] = b;
    Script_RaiseEvent(*obj, 0xFF, ev, pair, 2);
    Script_DispatchEvent(obj, ev, 2, pair, 0xFF);
}

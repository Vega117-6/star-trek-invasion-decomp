/** Ai_OrderFireWeapon @ 0x800AA65C (GAME.OVL) [confirmed]
 * Renamed (name swapped with order 27): order 41 writes obj+0x54 = arg1 and obj+0x58 = -1; with mode -1
 * Ai_UpdateScriptedFireObject calls Ai_ExecuteAction on the weapon at index arg1 (table 8011C308, step 0x34);
 * arg2 = shots, arg3 = period, arg4 = forced target.
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(void *);
void *Obj_Create(s32, s32, s32, s32, s32);
void Ai_InitScriptedFireObject(void *, void *, void *, void *);

void Ai_OrderFireWeapon(s32 *order) {
    u8 *ship;
    u8 *owner;
    u8 *obj;

    ship = (u8 *)order[1];
    if (Ai_IsPlacedObjectAlive(ship) != 0) {
        owner = *(u8 **)(ship + 0x1C);
        obj = Obj_Create(0, 0, 0, 0, 1);
        *(s32 *)(obj + 0x54) = order[2];
        *(s32 *)(obj + 0x58) = -1;
        Ai_InitScriptedFireObject(order, owner, obj, obj + 0x54);
    }
}

/** Ai_IsCurrentOrder @ 0x800A2088 (GAME.OVL) [confirmed]
 * Called by Script_Cmd_IsCurrentOrder 800A2060: compares the type of the current slot (ext+0x5C +
 * (ext+0x60)*0x24) with param_2; 1 if equal, -1 otherwise (and if the object is not alive).
 */
#include "common.h"

typedef struct OrderTable { u8 pad[0x5C]; u8 *entries; u8 index; } OrderTable;
typedef struct OrderOwner { OrderTable *table; } OrderOwner;
typedef struct AiObject { u8 pad[0x1C]; OrderOwner *owner; } AiObject;
extern s32 Ai_IsPlacedObjectAlive(AiObject *obj);

s32 Ai_IsCurrentOrder(AiObject *obj, s32 order) {
    s32 result = -1;
    if (Ai_IsPlacedObjectAlive(obj)) {
        OrderTable *t = obj->owner->table;
        s32 idx = t->index;
        s16 *p = (s16 *)(t->entries + idx * 36);
        if (*p == order) {
            result++;
            result++;
        }
    }
    return result;
}

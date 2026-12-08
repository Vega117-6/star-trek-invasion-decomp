#include "common.h"
/** Mission_GetHullDamagePercent @ 0x800B4890 (GAME.OVL) [confirmed]
 * If the object is alive: maximum = descriptor +400 (if +0xfc bit 0x80000) or class table
 * 0x8011c2fc[class+200]*0x44+0xe; hull +0x3c clamped to [0,max]; returns 100 - hull*100/max. Callers
 * Mission_OnShipHit and Mission_AccumulateDamagePercent.
 */

s32 Ai_IsPlacedObjectAlive(void *);
extern u8 *D_8011C2FC;

s32 Mission_GetHullDamagePercent(void *arg0) {
    s32 result;
    s32 total;
    s32 damage;
    s32 typeIndex;
    s32 flags;
    u8 *placed;
    u8 *ship;
    u8 *type;

    result = 0;
    if ((Ai_IsPlacedObjectAlive(arg0) << 16) != 0) {
        placed = *(u8 **)((u8 *)arg0 + 0x1C);
        ship = *(u8 **)placed;
        typeIndex = *(s16 *)(ship + 0xC8) * 17;
        flags = *(s32 *)(placed + 0xFC);
        type = D_8011C2FC + typeIndex * 4;
        if (flags & 0x80000) {
            total = *(s32 *)(ship + 0x190);
        } else {
            total = *(s16 *)(type + 0xE);
        }
        damage = *(s32 *)(placed + 0x3C);
        if (damage <= 0) {
            damage = 0;
        } else if (total < damage) {
            damage = total;
        }
        result = 100 - (damage * 100) / total;
    }
    return result;
}

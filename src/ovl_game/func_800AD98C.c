/** Ai_OrderAllowSpecialWeapons @ 0x800AD98C (GAME.OVL) [confirmed]
 * Order 57: arg1 == 0 sets obj+0x104&0x10, otherwise clears it; Ai_FireWeapon 800BF520 (line 21) with the bit
 * replaces weapons 0x11 and 0x14 with Ai_GetAdjacentWeapon.
 */
#include "common.h"

extern s32 Ai_IsPlacedObjectAlive(void *placed);
extern void Ai_FinishOrder(void *obj);

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void Ai_OrderAllowSpecialWeapons(void *order) {
    void *placed;
    void *obj;
    s32 allow;
    s32 value;

    placed = FIELD(order, void *, 4);
    allow = FIELD(order, s32, 8);
    if (Ai_IsPlacedObjectAlive(placed) != 0) {
        obj = FIELD(placed, void *, 0x1C);
        {
            s32 mask = ~0x10;
            if (allow == 0) {
                value = FIELD(obj, s32, 0x104) | 0x10;
            } else {
                value = FIELD(obj, s32, 0x104) & mask;
            }
        }
        FIELD(obj, s32, 0x104) = value;
        Ai_FinishOrder(obj);
    }
}

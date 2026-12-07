/** Ai_OrderSetNoDraw @ 0x800AB1A4 (GAME.OVL) [guessed]
 * Order that sets or clears bit 1 of obj+0x100 on the receiving object; no reader of the bit found in the
 * decompiled code.
 */
#include "common.h"

extern s32 Ai_IsPlacedObjectAlive(void *placed);
extern void Ai_FinishOrder(void *obj);

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void Ai_OrderSetNoDraw(void *order) {
    void *placed;
    void *obj;
    s32 on;
    s32 value;
    s32 next;

    placed = FIELD(order, void *, 4);
    on = FIELD(order, s32, 8);
    if (Ai_IsPlacedObjectAlive(placed) != 0) {
        obj = FIELD(placed, void *, 0x1C);
        if (on != 0) {
            next = FIELD(obj, s32, 0x100) | 1;
        } else {
            value = FIELD(obj, s32, 0x100);
            if (!(value & 1)) {
                goto finish;
            }
            next = value ^ 1;
        }
        FIELD(obj, s32, 0x100) = next;
finish:
        Ai_FinishOrder(obj);
    }
}

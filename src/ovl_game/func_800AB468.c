#include "common.h"
/** Ai_OrderSetRadarVisible @ 0x800AB468 (GAME.OVL) [confirmed]
 * Order 37: sets/clears obj+0xFC&0x8000; Radar_Draw requires (+0xFC & 0x8010) == 0x8000 to draw the ship
 * (800A5288 line 46).
 */

extern s32 Ai_IsPlacedObjectAlive(void *placed);
extern void Ai_FinishOrder(void *obj);

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void Ai_OrderSetRadarVisible(void *order) {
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
            next = FIELD(obj, s32, 0xFC) | 0x8000;
        } else {
            value = FIELD(obj, s32, 0xFC);
            if (!(value & 0x8000)) {
                goto finish;
            }
            next = value ^ 0x8000;
        }
        FIELD(obj, s32, 0xFC) = next;
finish:
        Ai_FinishOrder(obj);
    }
}

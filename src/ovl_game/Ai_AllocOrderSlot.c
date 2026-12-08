#include "common.h"
/** Ai_AllocOrderSlot @ 0x80097958 (GAME.OVL) [confirmed]
 * First free slot (byte +2 == 0) among 14, marks it used and returns the index; if full returns 13 (overwrites
 * the last one without a check). Only caller Ai_PushOrder.
 */

s32 Ai_AllocOrderSlot(void **arg0) {
    s32 i;
    u8 *slot;

    slot = *(u8 **)((u8 *)*arg0 + 0x5C) + 2;
    for (i = 0; i < 0xE; i++) {
        if (*slot == 0) {
            *slot = 1;
            return i;
        }
        slot += 0x24;
    }
    return 0xD;
}

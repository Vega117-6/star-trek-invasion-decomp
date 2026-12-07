/** Ai_OrderSetGlowLevel @ 0x800ABCEC (GAME.OVL) [confirmed]
 * Order 46 (F039): ext+0x08+2*channel and ext+0x18+2*channel = level arg2 (0..0xFFF), channel arg1 0..5 or 9 =
 * all six.
 */
#include "common.h"

extern void Ai_FinishOrder(s32 *, s32);
extern s32 Ai_IsPlacedObjectAlive(void *);
void Ai_OrderSetGlowLevel(u8 *order) {
    s32 *obj;
    s32 level;
    s32 idx;
    u8 *target;
    s32 off;
    u8 *p;

    target = *(u8 **)(order + 4);
    level = *(s32 *)(order + 0xC);
    if (Ai_IsPlacedObjectAlive(target) != 0) {
        obj = *(s32 **)(target + 0x1C);
        if (level >= 0x1000) {
            level = 0xFFF;
        }
        if (level < 0) {
            idx = 0;
            level = idx;
        }
        idx = *(s32 *)(order + 8);
        if (idx == 9) {
            idx = 0;
            do {
                off = idx * 2;
                *(s16 *)(off + *obj + 8) = level;
                p = (u8 *)(off + *obj);
                idx++;
                *(u16 *)(p + 0x18) = *(u16 *)(p + 8);
            } while (idx < 6);
        } else {            *(s16 *)(idx * 2 + *obj + 8) = level;
            *(u16 *)(*(s32 *)(order + 8) * 2 + *obj + 0x18) = *(u16 *)(*(s32 *)(order + 8) * 2 + *obj + 8);
        }
        Ai_FinishOrder(obj, idx);
    }
}

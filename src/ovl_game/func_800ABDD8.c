/** Ai_OrderSetGlowTarget @ 0x800ABDD8 (GAME.OVL) [confirmed]
 * Order 47 (F039): writes only the target level ext+0x18+2*channel (arg1 0..5 or 9 = all), arg2 clamped to
 * 0..0xFFF; Obj_DrawModels reaches the level in steps of 0x88.
 */
#include "common.h"

extern void Ai_FinishOrder(s32 *, s32);
extern s32 Ai_IsPlacedObjectAlive(void *);
void Ai_OrderSetGlowTarget(u8 *order) {
    s32 *obj;
    s32 level;
    s32 idx;

    level = *(s32 *)(order + 0xC);
    if (Ai_IsPlacedObjectAlive(*(u8 **)(order + 4)) != 0) {
        if (level >= 0x1000) {
            level = 0xFFF;
        }
        if (level < 0) {
            idx = 0;
            level = idx;
        }
        idx = *(s32 *)(order + 8);
        obj = *(s32 **)(*(u8 **)(order + 4) + 0x1C);
        if (idx == 9) {
            idx = 0;
            do {
                *(s16 *)(idx * 2 + *obj + 0x18) = level;
                idx++;
            } while (idx < 6);
        } else {
            *(s16 *)(idx * 2 + *obj + 0x18) = level;
        }
        Ai_FinishOrder(obj, idx);
    }
}

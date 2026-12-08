#include "common.h"
/** Ai_OrderSetInvulnerable @ 0x800A9A68 (GAME.OVL) [confirmed]
 * Order 17: arg1 != 0 sets obj+0xFC 0x800000 (arg2 != 0 also 0x20), arg1 == 0 clears both; Ship_ApplyDamage
 * skips damage if (+0xFC & 0x800020) == 0x800000 (previous line of game_b_r2.md).
 */

typedef struct OrderArgs {
    s32 unused0;
    void *object;
    s32 enable;
    s32 flag;
} OrderArgs;

typedef struct ObjectData {
    u8 pad0[0x1C];
    s32 *data;
} ObjectData;

extern s32 Ai_IsPlacedObjectAlive(void *obj);
extern void Ai_FinishOrder(void *obj);

void Ai_OrderSetInvulnerable(OrderArgs *args) {
    s32 enable;
    void *obj;
    s32 flag;
    s32 *data;

    obj = args->object;
    enable = args->enable;
    flag = args->flag;
    if ((s16) Ai_IsPlacedObjectAlive(obj)) {
        data = ((ObjectData *) obj)->data;
        if ((s16) enable) {
            data[0x3F] |= 0x800000;
            if ((s16) flag) {
                data[0x3F] |= 0x20;
            }
        } else {
            data[0x3F] &= 0xFF7FFFFF;
            data[0x3F] &= ~0x20;
        }
        Ai_FinishOrder((void *) data);
    }
}

#include "common.h"
/** Ai_OrderSetDamageOverTime @ 0x800ABFE8 (GAME.OVL) [confirmed]
 * Order 49: ext+0x170 = period arg2*30 (0 = off), ext+0x16C = 1, ext+0x16E = damage arg1; Player_Update 8006EF74
 * (lines 222-234) decrements ext+0x16C and at zero applies the damage.
 */

typedef struct OrderArgs {
    s32 unused0;
    void *object;
    s32 damage;
    s32 count;
} OrderArgs;

typedef struct ObjectData {
    u8 pad0[0x1C];
    void **data;
} ObjectData;

typedef struct DamageOverTimeState {
    u8 pad0[0x16C];
    s16 active;
    s16 damage;
    s16 duration;
} DamageOverTimeState;

extern s32 Ai_IsPlacedObjectAlive(void *obj);
extern void Ai_FinishOrder(void **data);

void Ai_OrderSetDamageOverTime(OrderArgs *args) {
    void *obj;
    s32 damage;
    s32 count;
    s32 duration;
    s16 shortDuration;

    obj = args->object;
    count = args->count;
    damage = args->damage;
    duration = count * 30;
    shortDuration = (s16) duration;
    if (Ai_IsPlacedObjectAlive(obj)) {
        void **data = ((ObjectData *) obj)->data;
        if (duration == 0) {
            ((DamageOverTimeState *) *data)->duration = 0;
        } else {
            ((DamageOverTimeState *) *data)->duration = shortDuration;
            ((DamageOverTimeState *) *data)->active = 1;
            ((DamageOverTimeState *) *data)->damage = (s16) damage;
        }
        Ai_FinishOrder(data);
    }
}

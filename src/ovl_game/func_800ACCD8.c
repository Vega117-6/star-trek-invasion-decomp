#include "common.h"
/** Ai_OrderAddPartLabel @ 0x800ACCD8 (GAME.OVL) [confirmed]
 * Order 60: creates an object with draw Ai_DrawPartLabel: text arg1 (obj+0x58), part arg2-1 of the model
 * (position from table 8005C9C4 + part*0x3c, scaled by obj+0xD), colour arg3 (obj+0x60); Ai_FinishOrder.
 */

typedef struct Ship { u8 pad0[0xD]; s8 scale; u8 pad1[0x152]; s16 type; } Ship;
typedef struct Placed { u8 pad[0x1C]; Ship *ship; } Placed;
typedef struct Order { u32 pad0; Placed *target; s32 a; s32 b; s32 c; } Order;
typedef struct Entry { u8 pad[8]; s32 x; s32 y; s32 z; u8 pad2[0x2C]; } Entry;
typedef struct Label { u8 pad0[0x40]; void *draw; u8 pad1[0x10]; Ship *ship; s32 a; s32 b; s32 c; s32 x; s32 y; s32 z; } Label;
typedef struct Table { Entry *entries; u8 pad[0x60]; } Table;
s32 Ai_IsPlacedObjectAlive(void *);
Label *Obj_Create(s32, s32, s32, s32, s32);
void Ai_FinishOrder(void *);
extern void Ai_DrawPartLabel(void);
extern Table D_8005C9C4[];

void Ai_OrderAddPartLabel(Order *order) {
    Placed *target = order->target;
    s32 a = order->a;
    s32 b = order->b;
    s32 c = order->c;
    Label *label;
    Entry *entry;
    Entry *base;
    if (Ai_IsPlacedObjectAlive(target)) {
        label = Obj_Create(0, 0, 0, 0, 1);
        label->draw = Ai_DrawPartLabel;
        label->ship = target->ship;
        b = b - 1;
        label->a = a;
        label->c = c;
        label->b = b;
        entry = (Entry *)((u8 *)D_8005C9C4[target->ship->type].entries + b * 60);
        if (target->ship->scale >= 0) {
            label->x = entry->x << target->ship->scale;
            label->y = entry->y << target->ship->scale;
            label->z = entry->z << target->ship->scale;
        } else {
            label->x = entry->x >> -target->ship->scale;
            label->y = entry->y >> -target->ship->scale;
            label->z = entry->z >> -target->ship->scale;
        }
        Ai_FinishOrder(target->ship);
    }
}

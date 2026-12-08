#include "common.h"
/** Ai_OrderAddScaledClone @ 0x800ADA54 (GAME.OVL) [confirmed]
 * Order 66: clones the model with Ship_Create (class 0x6A, obj+0xD0 unused), tint ext+0xC0..0xC6 copied, scale
 * from arg1 to arg2 over arg3 frames (8.8 step in obj+0x58, counter obj+0x5C), draw Ai_DrawScaledClone; the
 * original ship goes to rest (0x80030514).
 */

typedef struct Sub { u8 pad[0xC0]; u16 w0; u16 w1; u16 w2; u16 w3; } Sub;
typedef struct Ship { Sub *sub; u8 pad0[8]; s8 kind; u8 scale; u8 pad1[0x32]; void *draw; u8 pad2[0x10]; s32 start; s32 step; s32 count; void *saved; u8 pad3[0x6C]; struct Ship *src; u8 pad4[0x8C]; s16 type; } Ship;
typedef struct Placed { u8 pad[0x1C]; struct Ship *ship; } Placed;
typedef struct Order { u32 pad0; Placed *target; s32 a; s32 b; s32 c; } Order;
s16 Ai_IsPlacedObjectAlive(void *);
Ship *Ship_Create(s16, s32, s32, s32, s32);
void Ai_FinishOrder(void *, void *);
extern void Ai_DrawScaledClone(void);
extern void Callback_Nop(void);

void Ai_OrderAddScaledClone(Order *order) {
    Placed *target = order->target;
    s32 a = order->a;
    s32 b = order->b;
    s32 c = order->c;
    Ship *src;
    Ship *clone;
    s32 one = 1;
    if (Ai_IsPlacedObjectAlive(target)) {
        src = target->ship;
        clone = Ship_Create(src->type, 0, 0, 0, one);
        clone->draw = Ai_DrawScaledClone;
        clone->scale = src->scale;
        clone->src = src;
        clone->kind = 0x6A;
        clone->sub->w0 = src->sub->w0;
        clone->sub->w1 = src->sub->w1;
        clone->sub->w2 = src->sub->w2;
        clone->sub->w3 = src->sub->w3;
        clone->start = a << 8;
        clone->count = (s16)c;
        if ((s16)c == 0) {
            clone->count = one;
        }
        clone->step = ((b - a) << 8) / clone->count;
        clone->saved = src->draw;
        src->draw = Callback_Nop;
        Ai_FinishOrder(src, clone);
    }
}

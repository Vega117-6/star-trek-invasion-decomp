/** Ai_DispatchOrders @ 0x80098670 (GAME.OVL) [confirmed]
 * While obj+0xFC&0x200000: clears it, sets ext+0x7A = head slot (ext+0x60), ext+0x76 = old opcode, ext+0x78 =
 * opcode, calls the handler PTR[801168F4 + type*4] (indexed by order type); stops when a handler installs an
 * update without closing the order.
 */
#include "common.h"

typedef struct Order {
    u16 id;
    u8 pad[0x22];
} Order;

typedef struct Inner {
    u8 pad0[0x5C];
    Order *orders;
    u8 curOrder;
    u8 pad1[0x0F];
    s16 timer;
    u16 pad2;
    u16 pad3;
    u16 prevPrevId;
    u16 prevId;
    s16 curOrderCopy;
} Inner;

typedef struct Ctx {
    Inner *inner;
    u8 pad[0x8];
    s8 active;
    u8 pad2[0xEF];
    u32 flags;
} Ctx;

extern void (*D_801168F4[])(Order *);

void Ai_DispatchOrders(Ctx *self) {
    Order *order;
    Inner *inner;
    u8 cur;

    do {
        if (self->flags & 0x200000) {
            self->flags ^= 0x200000;
        }
        if (self->active == 0) {
            return;
        }
        if (self->inner->timer < 0) {
            self->inner->timer = 0;
        }
        inner = self->inner;
        cur = inner->curOrder;
        inner->curOrderCopy = cur;
        order = (Order *)((u8 *)inner->orders + cur * 36);
        self->inner->prevPrevId = self->inner->prevId;
        self->inner->prevId = order->id;
        D_801168F4[*(s16 *)order](order);
    } while (self->active != 0 && (self->flags & 0x200000));
}

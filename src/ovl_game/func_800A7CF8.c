/** Ai_OrderDropMines @ 0x800A7CF8 (GAME.OVL) [confirmed]
 * Order 3: arg1 = number of mines (0 = closes the ship's class 'f' objects), arg2*30 = interval, arg3*30 = mine
 * duration; creates an object (class 0x66, update Ai_UpdateMineLayer) with the mine model from type+0x24 (bit
 * 0x20000 -> 8011A188, 0x100000 -> 8011A18A). Ai_FinishOrder immediately: the laying continues in parallel.
 */
#include "common.h"

typedef struct MineOrder {
    s32 pad0;
    u8 *ship;
    s32 count;
    s32 delay;
    s32 interval;
} MineOrder;

typedef struct Owner {
    u8 pad0[0x4C];
    void (*fn)(struct Owner *);
    u8 pad1[0x164 - 0x50];
    s16 id;
} Owner;

typedef struct Obj {
    u8 pad0[0xC];
    s8 kind;
    u8 pad1[0x48 - 0xD];
    void *update;
    u8 pad2[0x54 - 0x4C];
    s32 count;
    s32 delay;
    s32 one;
    s32 value;
    s32 total;
    u8 pad3[0xD0 - 0x68];
    Owner *owner;
    s32 ownerId;
    u8 pad4[0x130 - 0xD8];
    struct Obj *next;
} Obj;

extern s32 Ai_IsPlacedObjectAlive(void *);
extern void Ai_FinishOrder(void *);
extern Obj *Obj_Create(s32, s32, s32, s32, s32);
extern Obj *Obj_GetListHead(s32);
extern void Ai_UpdateMineLayer(void);
extern s16 D_8011A188;
extern s16 D_8011A18A;
extern u8 *D_8011C2FC;

void Ai_OrderDropMines(MineOrder *order) {
    u8 *ship = order->ship;
    s32 count = order->count;
    s32 delay = order->delay;
    s32 total = order->interval * 30;
    Owner *owner;
    u8 *type;
    Obj *o;
    s32 flags;

    if (Ai_IsPlacedObjectAlive(ship)) {
        type = D_8011C2FC + ship[0x1A] * 0x44;
        owner = *(Owner **)(ship + 0x1C);
        if (count == 0) {
            for (o = Obj_GetListHead(1); o != 0; o = o->next) {
                if (o->kind == 0x66 && o->owner == owner) {
                    owner->fn(owner);
                }
            }
        } else {
            o = Obj_Create(0, 0, 0, 0, 1);
            o->update = Ai_UpdateMineLayer;
            o->owner = owner;
            o->ownerId = owner->id;
            o->count = count;
            o->delay = delay * 30;
            o->one = 1;
            o->kind = 0x66;
            flags = *(s32 *)(type + 0x24);
            if (flags & 0x20000) {
                o->value = D_8011A188;
            } else if (flags & 0x100000) {
                o->value = D_8011A18A;
            }
            o->total = total;
        }
    }
    Ai_FinishOrder(*(void **)(ship + 0x1C));
}

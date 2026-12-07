/** Ai_OrderPatrolAround @ 0x800A75D0 (GAME.OVL) [confirmed]
 * Handler for type 8: anchor = slot+8 (none if equal to the ship) in ext+0x54, radius slot+0xC in obj+0x54,
 * speed = current limited to the type's maximum, installs Ai_UpdatePatrolAround.
 */
#include "common.h"

typedef struct ShipType {
    u8 pad0[0x10];
    s32 maxSpeed;
    u8 pad14[0x30];
} ShipType;

typedef struct Obj {
    u8 pad0[0x2C];
    s32 speed;
    u8 pad30[0x24];
    void *target;
    u8 pad58[0x70];
    s16 type;
} Obj;

typedef struct Ship {
    Obj *obj;
    u8 pad4[0x44];
    void (*update)(struct Ship *);
    u8 pad4C[8];
    s32 arg;
    u8 pad58[0x60];
    s32 bB8;
} Ship;

typedef struct Placed {
    u8 pad0[0x1C];
    Ship *ship;
} Placed;

typedef struct Order {
    u8 pad0[4];
    Placed *self;
    void *target;
    s32 arg;
} Order;

s32 Ai_IsPlacedObjectAlive(Placed *);
s32 Obj_GetSpeed(Ship *);
void Ai_UpdatePatrolAround(Ship *);
extern ShipType *g_ShipTypes;

void Ai_OrderPatrolAround(Order *order) {
    Placed *self;
    void *target;
    s32 arg;
    Ship *ship;
    ShipType *st;
    Obj *o;
    s32 type;

    target = order->target;
    self = order->self;
    arg = order->arg;
    if (self == target) {
        target = st = 0;
    }
    if (Ai_IsPlacedObjectAlive(self) != 0) {
        ship = self->ship;
        type = ship->obj->type;
        ship->update = Ai_UpdatePatrolAround;
        ship->obj->target = target;
        ship->bB8 = 1;
        ship->arg = arg;
        st = &g_ShipTypes[type];
        ship->obj->speed = Obj_GetSpeed(ship) << 8;
        o = ship->obj;
        if (st->maxSpeed < o->speed) {
            o->speed = st->maxSpeed;
        }
    }
}

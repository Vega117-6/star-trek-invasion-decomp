#include "common.h"
/** Ai_OrderMoveTo @ 0x800A68D4 (GAME.OVL) [confirmed]
 * Handler for type 0 (script 1): slot+8 = target object (entity position +0x14 or, if not created, placed
 * coordinates +8..+0x10) in obj+0xAC; ext+0x54 = target; slot+0xC = % speed of the type (0 = keep current
 * speed); slot+0x10 = slow-down flag in obj+0x5C; installs Ai_UpdateMoveTo in obj+0x48.
 */

typedef struct ShipType { u8 pad0[0x10]; s32 maxSpeed; u8 pad14[0x30]; } ShipType;
typedef struct Body { u8 pad0[0x28]; s32 speed; s32 speedTarget; u8 pad30[0x24]; void *target; u8 pad58[0x70]; s16 type; } Body;
typedef struct Pos { u8 pad0[8]; s32 x; s32 y; s32 z; u8 pad14[8]; struct Pos *anchor; } Pos;
typedef struct Anchor { u8 pad0[0x14]; s32 x; s32 y; s32 z; } Anchor;
typedef struct Ship { Body *body; u8 pad4[0x44]; void *update; u8 pad4c[0xC]; s32 speedCopy; s32 extra; u8 pad60[0x4C]; s32 dstX; s32 dstY; s32 dstZ; } Ship;
typedef struct Obj { u8 pad0[0x1C]; Ship *ship; } Obj;
typedef struct Order { u8 pad0[4]; Obj *obj; Pos *target; s32 percent; s32 extra; } Order;

s32 Ai_IsPlacedObjectAlive(void *);
s32 Obj_GetSpeed(void *, void *);
extern void Ai_UpdateMoveTo();
extern ShipType *D_8011C2FC;

void Ai_OrderMoveTo(Order *order) {
    Obj *obj = order->obj;
    Pos *target = order->target;
    s32 percent = order->percent;
    s32 extra = order->extra;
    Ship *ship;
    Anchor *anchor;
    ShipType *st;

    if (Ai_IsPlacedObjectAlive(obj)) {
        st = D_8011C2FC;
        ship = obj->ship;
        st = &st[ship->body->type];
        ship->update = Ai_UpdateMoveTo;
        anchor = (Anchor *)target->anchor;
        if (anchor) {
            ship->dstX = anchor->x;
            ship->dstY = ((Anchor *)target->anchor)->y;
            ship->dstZ = ((Anchor *)target->anchor)->z;
        } else {
            ship->dstX = target->x;
            ship->dstY = target->y;
            ship->dstZ = target->z;
        }
        ship->body->target = target;
        if (percent) {
            ship->body->speed = st->maxSpeed * percent / 100;
        } else {
            ship->body->speed = Obj_GetSpeed(ship, anchor) << 8;
            ship->body->speedTarget = ship->body->speed;
        }
        ship->speedCopy = ship->body->speed;
        ship->extra = extra;
    }
}

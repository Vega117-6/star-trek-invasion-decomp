/** Ai_OrderWanderAndPulse @ 0x800AC494 (GAME.OVL) [confirmed]
 * Order 54: anchor arg1 (none if it is the ship) in ext+0x54, radius arg2 in obj+0x54, pulse range arg3*3000 in
 * obj+0x58, probability arg4 in obj+0x5C, state obj+0x60 = 0, rotation 0xC00 in obj+0x6C; installs
 * Ai_UpdateWanderAndPulse and the draw Ai_DrawWanderAndPulse.
 */
#include "common.h"

typedef struct ShipData {
    u8 pad0[0x28];
    s32 curSpeed;
    s32 speed;
    u8 pad30[0x24];
    void *target;
    u8 pad58[0x70];
    s16 type;
} ShipData;
typedef struct Ship {
    ShipData *data;
    u8 pad4[0x3C];
    void (*draw)();
    u8 pad44[4];
    void (*update)();
    u8 pad4C[8];
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[8];
    s32 f6C;
    u8 pad70[0x48];
    s32 fB8;
} Ship;
typedef struct Obj { u8 pad[0x1C]; Ship *ship; } Obj;
typedef struct Order { u8 pad[4]; Obj *obj; Obj *target; s32 a; s32 b; s32 c; } Order;
typedef struct ShipType { u8 pad[0x10]; s32 maxSpeed; u8 pad14[0x30]; } ShipType;

s32 Ai_IsPlacedObjectAlive(Obj *o);
s32 Obj_GetSpeed(Ship *s, s32 type);
void Ai_UpdateWanderAndPulse();
void Ai_DrawWanderAndPulse();
extern ShipType *g_ShipTypes;

void Ai_OrderWanderAndPulse(Order *order) {
    Obj *target;
    Obj *obj;
    s32 a;
    s32 b;
    s32 c;
    Ship *ship;
    ShipType *info;
    s32 type;

    target = order->target;
    obj = order->obj;
    do {
        a = order->a;
    } while (0);
    b = order->b;
    c = order->c;
    if (obj == target) {
        target = info = NULL;
    }
    if (Ai_IsPlacedObjectAlive(obj) != 0) {
        ship = obj->ship;
        type = ship->data->type;
        ship->update = Ai_UpdateWanderAndPulse;
        ship->draw = Ai_DrawWanderAndPulse;
        ship->data->target = target;
        info = &g_ShipTypes[type];
        ship->data->speed = Obj_GetSpeed(ship, type) << 8;
        if (info->maxSpeed < ship->data->speed) {
            ship->data->speed = info->maxSpeed;
        }
        ship->data->curSpeed = ship->data->speed;
        ship->f58 = b * 3000;
        ship->f6C = 0xC00;
        ship->f54 = a;
        ship->f5C = c;
        ship->f60 = 0;
        ship->fB8 = 1;
    }
}

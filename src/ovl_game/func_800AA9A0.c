/** Ai_OrderSetTractorTrigger @ 0x800AA9A0 (GAME.OVL) [confirmed]
 * Renamed (formerly SetAutoTarget): order 30, ext+0xB0 = reference (object or group) arg1, ext+0xB4 = radius
 * arg2*3000, ext+0xBC/0xBE = arg3/arg4; Player_Update 8006EF74 calls Tractor_UpdateShipBeamTrigger 8008BABC
 * which, when a live ship of the reference enters the radius, creates the tractor link (Tractor_CreateShipLink);
 * with radius 0 it clears and raises event 0x1B.
 */
#include "common.h"

typedef struct ShipData {
    u8 pad0[0xB0];
    s32 trigger;
    s32 time;
    s16 active;
    s16 field_BA;
    s16 field_BC;
    s16 field_BE;
} ShipData;
typedef struct Ship { ShipData *data; } Ship;
typedef struct Obj { u8 pad[0x1C]; Ship *ship; } Obj;
typedef struct Order { u8 pad[4]; Obj *obj; s32 trigger; s32 count; s32 a; s32 b; } Order;
s32 Ai_IsPlacedObjectAlive(Obj *o);
void Script_RaiseEventWithPair(s32 a, Obj *o, s32 id);
void Ai_FinishOrder(Ship *s);

void Ai_OrderSetTractorTrigger(Order *order) {
    Obj *obj = order->obj;
    s32 trigger = order->trigger;
    s32 count = order->count;
    s32 a = order->a;
    s32 b = order->b;
    Ship *ship;
    if (Ai_IsPlacedObjectAlive(obj) != 0) {
        ship = obj->ship;
        ship->data->trigger = trigger;
        ship->data->active = 1;
        ship->data->time = count * 3000;
        ship->data->field_BC = a;
        ship->data->field_BE = b;
        if (count == 0) {
            ship->data->field_BA = 0;
            ship->data->trigger = 0;
            Script_RaiseEventWithPair(trigger, obj, 0x1B);
        }
        Ai_FinishOrder(ship);
    }
}

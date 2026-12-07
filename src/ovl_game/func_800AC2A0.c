/** Ai_OrderSuspendShip @ 0x800AC2A0 (GAME.OVL) [confirmed]
 * Order 53: arg1 == 1 saves obj+0x40 and the flags 0x10000/0x8000/0x8000000 of obj+0xFC into ext+0x168 (0x10
 * bytes) and clears them, and installs rest 0x80030514; with 0/2 restores them (Ship_ApplySpawnFlags) and with 2
 * also starts Ship_StartAppear; Ai_CollectAttackCandidate and Ship_FindNearestEnemy ignore ships with ext+0x168
 * != 0.
 */
#include "common.h"

typedef struct Saved { void *cb; s32 f8000; s32 f10000; s32 f8000000; } Saved;
typedef struct ShipData { u8 pad[0x168]; Saved *saved; } ShipData;
typedef struct Ship {
    ShipData *data;
    u8 pad4[0x3C];
    void *cb;
    void *cbPrev;
    u8 pad48[0xFC - 0x48];
    s32 flags;
} Ship;
typedef struct Obj { u8 pad[0x1C]; Ship *ship; } Obj;
typedef struct Order { u8 pad[4]; Obj *obj; s32 mode; } Order;
extern u8 Callback_Nop[];
s32 Ai_IsPlacedObjectAlive(Obj *o);
void *Mem_Alloc(s32 n);
void Mem_Free(void *p);
void Ai_FinishOrder(Ship *s);
void Ship_RestoreSuspendedFlags(Ship *s, Saved *sv);
void Ship_StartAppear(Ship *s);

void Ai_OrderSuspendShip(Order *order) {
    Obj *obj = order->obj;
    s32 mode = order->mode;
    Ship *ship;
    Saved *sv;
    if (Ai_IsPlacedObjectAlive(obj) != 0) {
        ship = obj->ship;
        if (mode == 1) {
            if (ship->data->saved == 0) {
                ship->data->saved = Mem_Alloc(0x10);
                sv = ship->data->saved;
                sv->cb = ship->cb;
                ship->cb = Callback_Nop;
                if (ship->flags & 0x10000) {
                    ship->flags ^= 0x10000;
                    sv->f10000 = mode;
                } else {
                    sv->f10000 = 0;
                }
                if (ship->flags & 0x8000) {
                    ship->flags ^= 0x8000;
                    sv->f8000 = 1;
                } else {
                    sv->f8000 = 0;
                }
                if (ship->flags & 0x8000000) {
                    ship->flags ^= 0x8000000;
                    sv->f8000000 = 1;
                } else {
                    sv->f8000000 = 0;
                }
            }
        } else {
            sv = ship->data->saved;
            if (sv != 0) {
                ship->cb = sv->cb;
                Ship_RestoreSuspendedFlags(ship, sv);
                if (mode == 2) {
                    void *old = ship->cb;
                    ship->cb = Callback_Nop;
                    ship->cbPrev = old;
                    Ship_StartAppear(ship);
                }
                Mem_Free(ship->data->saved);
                ship->data->saved = 0;
            }
        }
        Ai_FinishOrder(ship);
    }
}

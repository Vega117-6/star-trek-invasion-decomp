#include "common.h"
/** Ai_OrderAddWeakSpot @ 0x800AB6F0 (GAME.OVL) [confirmed]
 * Order 42: the receiver (slot+4) becomes the weak spot of ship arg1: obj+0x100|=0x100 and an Ai_UpdateWeakSpot
 * object with the position relative to the matrix of ship arg1 (obj+0x54..0x5C) and the ship in obj+0x64.
 */

typedef struct Ship { u8 pad0[0x14]; s32 x; s32 y; s32 z; u8 pad1[0xE0]; u32 flags; u8 pad2[8]; u8 matrix[1]; } Ship;
typedef struct Placed { u8 pad0[8]; s32 x; s32 y; s32 z; u8 pad1[8]; Ship *ship; } Placed;
typedef struct Order { u32 pad0; Placed *target; Placed *other; } Order;
typedef struct Spot { u8 pad0[0x48]; void *update; u8 pad1[8]; s32 x; s32 y; s32 z; u8 pad2[4]; Ship *ship; } Spot;
s32 Ai_IsPlacedObjectAlive(void *);
Spot *Obj_Create(s32, s32, s32, s32, s32);
void Ai_FinishOrder(void *);
void ApplyTransposeMatrixLV(void *, void *, void *);
extern void Ai_UpdateWeakSpot(void);

void Ai_OrderAddWeakSpot(Order *order) {
    s32 pos[3];
    Placed *target = order->target;
    Placed *other = order->other;
    Ship *ship;
    Spot *spot;
    if (Ai_IsPlacedObjectAlive(target)) {
        ship = target->ship;
        if (Ai_IsPlacedObjectAlive(other)) {
            ship->flags |= 0x100;
            if (target->ship != 0) {
                pos[0] = target->ship->x;
                pos[1] = target->ship->y;
                pos[2] = target->ship->z;
            } else {
                pos[0] = target->x;
                pos[1] = target->y;
                pos[2] = target->z;
            }
            spot = Obj_Create(0, 0, 0, 0, 1);
            spot->update = Ai_UpdateWeakSpot;
            spot->ship = other->ship;
            spot->x = pos[0] - other->ship->x;
            spot->y = pos[1] - other->ship->y;
            spot->z = pos[2] - other->ship->z;
            ApplyTransposeMatrixLV(other->ship->matrix, &spot->x, &spot->x);
        }
        Ai_FinishOrder(ship);
    }
}

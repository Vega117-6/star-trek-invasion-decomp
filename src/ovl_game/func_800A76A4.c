/** Ai_UpdatePatrolAround @ 0x800A76A4 (GAME.OVL) [confirmed]
 * Every 60..210 frames picks a random nearby target (Math_RandRangeSigned 5000..60000 per axis); if the distance
 * from the anchor in radii exceeds the radius obj+0x54 it points to the anchor instead (Ai_ComputeBearing,
 * 120..180 frames); random target speed up to type+0x10 >> 2; Ai_MoveShip.
 */
#include "common.h"

typedef struct Target { u8 pad0[0xC]; s8 state; u8 pad1[0xF]; void *ship; } Target;
typedef struct Body { u8 pad0[0x28]; s32 f28; u8 pad2C[0x14]; s32 f40; s32 f44; s32 f48; u8 pad4C[8]; Target *owner; u8 pad58[0x70]; s16 type; } Body;
typedef struct Ship { Body *body; u8 pad4[0x10]; s32 x; s32 y; s32 z; u8 pad20[0x34]; s32 range; u8 pad58[0x60]; s32 timer; } Ship;
typedef struct ShipType { u8 pad[0x10]; s32 f10; u8 pad14[0x30]; } ShipType;

s32 Ai_ComputeBearing(Ship *, void *, s32);
s32 Ai_MoveShip(Ship *, s32);
s32 Ai_SteerTowards(Ship *, s32 *, s32, s32, s32);
s32 Math_RandRange(s32, s32);
s32 Math_RandRangeSigned(s32, s32);
s32 Ship_GetDistanceInRadii(Ship *, void *);
typedef struct BearingInfo { s32 distance; s32 yaw; s32 pitch; s32 seenYaw; s32 seenPitch; } BearingInfo;
extern BearingInfo g_BearingDistance;
extern ShipType *g_ShipTypes;

void Ai_UpdatePatrolAround(Ship *ship) {
    s32 pos[3];
    ShipType *type;
    Target *owner;
    u8 *tgt;
    s32 found;

    tgt = 0;
    type = &g_ShipTypes[ship->body->type];
    owner = ship->body->owner;
    if (owner != 0) {
        tgt = owner->ship;
        if (tgt != 0 && ((Target *)tgt)->state == 0) {
            owner->ship = 0;
            tgt = 0;
        }
    }
    ship->timer = ship->timer - 1;
    if (ship->timer <= 0) {
        found = 0;
        if (tgt != 0 && ship->range < Ship_GetDistanceInRadii(ship, tgt)) {
            Ai_ComputeBearing(ship, tgt + 0x14, 0);
            ship->timer = Math_RandRange(0x78, 0xB4);
            ship->body->f40 = g_BearingDistance.yaw;
            found = 1;
            ship->body->f44 = g_BearingDistance.pitch;
        }
        if (found == 0) {
            pos[0] = ship->x + Math_RandRangeSigned(0x1388, 0xEA60);
            pos[1] = ship->y + Math_RandRangeSigned(0x1388, 0xEA60);
            pos[2] = ship->z + Math_RandRangeSigned(0x1388, 0xEA60);
            Ai_SteerTowards(ship, pos, 0, 0, 0);
            ship->timer = Math_RandRange(0x3C, 0xD2);
            ship->body->f48 = g_BearingDistance.yaw;
            ship->body->f44 = g_BearingDistance.pitch;
        }
        ship->body->f28 = Math_RandRange(type->f10 >> 2, type->f10);
    }
    Ai_MoveShip(ship, 0);
}

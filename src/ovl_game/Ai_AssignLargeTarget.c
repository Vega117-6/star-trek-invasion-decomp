#include "common.h"
/** Ai_AssignLargeTarget @ 0x800C02D4 (GAME.OVL) [confirmed]
 * obj+0xD8 = capital target, obj+0xDC = serial, obj+0x48 = Ai_UpdateAttackLargeShip, ext+0x90 = 0, obj+0x166 = 0
 * (state). Callers Ai_AttackTargetInGroup, Ai_EngageNearestEnemy, Ai_UpdateAttackLargeShip.
 */

typedef struct { u8 pad[0x90]; s32 f90; } Ext;
typedef struct Ship { Ext *ext; u8 p0[0x44]; void *update; u8 p1[0xD8 - 0x4C]; struct Ship *target; s32 dc; u8 p2[0x164 - 0xE0]; s16 f164; u8 f166; } Ship;
void Ai_UpdateAttackLargeShip(Ship *);
void Ai_AssignLargeTarget(Ship *ship, Ship *target) {
    ship->target = target;
    ship->dc = target->f164;
    ship->update = Ai_UpdateAttackLargeShip;
    ship->ext->f90 = 0;
    ship->f166 = 0;
}

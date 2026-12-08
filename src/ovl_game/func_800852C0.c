#include "common.h"
/** Ai_TryRetargetFromOrder @ 0x800852C0 (GAME.OVL) [confirmed]
 * Reads the current order slot (ext+0x5C + ext+0x7A*0x24): Ai_AttackTargetInGroup(ship, slot+8, slot+0xC), then
 * Ai_EngageTarget(ship, 1); if no target is found, Ai_MoveShip and returns 0. Callers Ai_EndAttack and
 * Ai_UpdateAttackLargeShip.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Ai_AttackTargetInGroup(s32 group, s32 a, s32 b);
s32 Ai_EngageNearestEnemy(s32 group, s32 mode);
void Ai_MoveShip(void **ship, s32 mode);
s32 Ai_TryRetargetFromOrder(void **arg0) {
    u8 *order;
    u8 *table;
    s32 group;
    u8 *entry;

    order = *arg0;
    group = FIELD(order, s32, 0x50);
    table = FIELD(order, u8 *, 0x5C);
    entry = table + FIELD(order, s16, 0x7A) * 0x24;
    if (Ai_AttackTargetInGroup(group, FIELD(entry, s32, 0x8), FIELD(entry, s32, 0xC)) == 0) {
        if (Ai_EngageNearestEnemy(FIELD(*arg0, s32, 0x50), 1) == 0) {
            Ai_MoveShip(arg0, 0);
            return 0;
        }
    }
    return 1;
}

#include "common.h"
/** Ai_AssignTarget @ 0x800BDF6C (GAME.OVL) [confirmed]
 * obj+0xD8 = target, obj+0xDC = its serial (+0x164), obj+0x48 = Ai_UpdateCombat, zeroes ext+0x80..0x87 (combat
 * state), ext+0x90 and ext+0x144. Callers: Ai_AttackTargetInGroup, Ai_EngageNearestEnemy,
 * Ship_LaunchFighterFromBay, Versus_SpawnBotShip.
 */

extern void memset_80042F00(s32, s32, s32);
extern void Ai_UpdateCombat(void);

void Ai_AssignTarget(s8 *self, s8 *target) {
    s32 speed;

    *(s8 **)(self + 0xD8) = target;
    speed = *(s16 *)(target + 0x164);
    *(void **)(self + 0x48) = Ai_UpdateCombat;
    *(s32 *)(self + 0xDC) = speed;
    memset_80042F00(*(s32 *)self + 0x80, 0, 8);
    *(s32 *)(*(s8 **)self + 0x90) = 0;
    *(s16 *)(*(s8 **)self + 0x144) = 0;
}

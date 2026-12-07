/** Ai_OrderAttack @ 0x800A6BBC (GAME.OVL) [confirmed]
 * Handler for type 4: obj+0x104 |= 0x4000000 (after the attack it re-targets from the order, see Ai_EndAttack)
 * and Ai_AttackTargetInGroup(ship, arg1 = target set, arg2 = random choice).
 */
#include "common.h"

typedef struct AiOrderObj {
    s32 unk0;
    void *group; /* 0x04 */
    s32 unk8;
    s32 unkC;
} AiOrderObj;

extern void Ai_AttackTargetInGroup(void *group, s32 a1, s32 a2, void *target);

void Ai_OrderAttack(AiOrderObj *obj) {
    void *group;
    s32 a1;
    s32 a2;
    s32 *target;

    group = obj->group;
    target = *(s32 **)((u8 *)group + 0x1C);
    a1 = obj->unk8;
    a2 = obj->unkC;
    if (target != NULL) {
        target[0x104 / 4] |= 0x04000000;
    }
    Ai_AttackTargetInGroup(group, a1, a2, target);
}

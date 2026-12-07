/** Ai_AttackTargetInGroup @ 0x800A6C08 (GAME.OVL) [confirmed]
 * Collects the ships of the target set with Script_ApplyToTargetNoGroup + Ai_CollectAttackCandidate
 * (8011D5CC..8011D610): the nearest one, or with param_3 != 0 a random one; if capital (+0xFC&0x100000)
 * Ai_AssignLargeTarget, otherwise Ai_AssignTarget; returns 1 if assigned.
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(void *);
s32 Math_RandRange(s32, s32);
s32 Script_ApplyToTargetDirect(s32, s32 *, void *);
void Ai_AssignLargeTarget(s32, void *);
void Ai_AssignTarget(s32, void *);
typedef struct Tgt { u8 pad[0xFC]; u32 flags; } Tgt;
typedef struct Grp { u8 pad[0x1C]; s32 owner; } Grp;
extern u8 Ai_CollectAttackCandidate[];
extern u8 D_80059AD8[];
extern s32 D_8011D5CC;
extern Grp *D_8011D5D0;
extern Tgt *D_8011D5D4;
extern Tgt **D_8011D5D8;
extern s32 D_8011D610;
s32 Ai_AttackTargetInGroup(Grp *g, s32 arg1, s32 arg2) {
    Tgt *t = 0;
    if (Ai_IsPlacedObjectAlive(g)) {
        D_8011D5CC = 0x98967F;
        D_8011D5D4 = 0;
        D_8011D610 = 0;
        D_8011D5D8 = (Tgt **)D_80059AD8;
        D_8011D5D0 = g;
        Script_ApplyToTargetDirect(arg1, &arg2, Ai_CollectAttackCandidate);
        if (arg2 == 0) {
            t = D_8011D5D4;
        } else if (D_8011D610 != 0) {
            t = D_8011D5D8[Math_RandRange(0, D_8011D610 - 1)];
        }
        if (t) {
            if (t->flags & 0x100000) {
                Ai_AssignLargeTarget(g->owner, t);
                return 1;
            }
            Ai_AssignTarget(g->owner, t);
            return 1;
        }
    }
    return 0;
}

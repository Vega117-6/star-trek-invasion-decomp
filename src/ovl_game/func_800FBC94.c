#include "common.h"
/** Weapon_DropFarthestTarget @ 0x800FBC94 (GAME.OVL) [confirmed]
 * Read: finds the pair (ptr,dist) with maximum distance in an array of param_2 pairs of 8 bytes, replaces it
 * with the last one and returns param_2-1; loop in Weapon_SplitClusterMissile up to 5 targets.
 */

typedef struct TargetEntry {
    s32 id;
    u32 score;
} TargetEntry;

s32 Weapon_DropFarthestTarget(TargetEntry *table, s32 count) {
    s32 i;
    s32 bestIndex;
    u32 bestScore;

    if (count != 0) {
        bestIndex = 0;
        bestScore = table[0].score;
        for (i = 1; i < count; i++) {
            if (bestScore < table[i].score) {
                bestIndex = i;
                bestScore = table[i].score;
            }
        }
        table[bestIndex].id = table[count - 1].id;
        table[bestIndex].score = table[count - 1].score;
        return count - 1;
    }
    return 0;
}

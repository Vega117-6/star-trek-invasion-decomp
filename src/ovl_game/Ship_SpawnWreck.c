#include "common.h"
/** Ship_SpawnWreck @ 0x8008A4E0 (GAME.OVL) [confirmed]
 * Read: if +0xc=='h' Ship_ExplodeSimple, otherwise Ship_BreakApart (returns !=0); caller Ship_OnDestroyed.
 */

s32 Ship_ExplodeSimple();
s32 Ship_BreakApart();

s32 Ship_SpawnWreck(s8 *arg0) {
    if (arg0[0xC] != 0x68) {
        return Ship_BreakApart() != 0;
    }
    Ship_ExplodeSimple();
    return 1;
}

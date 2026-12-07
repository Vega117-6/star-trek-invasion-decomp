/** Ship_SpawnWreck @ 0x8008A4E0 (GAME.OVL) [confirmed]
 * Read: if +0xc=='h' Ship_ExplodeSimple, otherwise Ship_BreakApart (returns !=0); caller Ship_OnDestroyed.
 */
#include "common.h"

s32 Ship_ExplodeSimple();
s32 func_800898A8();

s32 Ship_SpawnWreck(s8 *arg0) {
    if (arg0[0xC] != 0x68) {
        return func_800898A8() != 0;
    }
    Ship_ExplodeSimple();
    return 1;
}

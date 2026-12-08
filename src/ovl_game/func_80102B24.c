#include "common.h"
/** BorgTube_TryFireAtPlayerDefault @ 0x80102B24 (GAME.OVL) [confirmed]
 * Renamed: one-line wrapper, Ai_TryFireAtPlayer(a,b,1,1) -> BorgTube_TryFireAtPlayer; only caller
 * BorgTube_UpdateSpinner.
 */

void BorgTube_TryFireAtPlayer(s32, s32, s32, s32);
void BorgTube_TryFireAtPlayerDefault(s32 a, s32 b) {
    BorgTube_TryFireAtPlayer(a, b, 1, 1);
}

#include "common.h"
/** Math_RandomSignedRange @ 0x80107F0C (GAME.OVL) [confirmed]
 * Returns x019390(a,b), negated if a second x019390(0,1) is 0.
 */

extern s32 Math_RandRange(s32 a, s32 b);

s32 Math_RandomSignedRange(s32 a, s32 b) {
    s32 value = Math_RandRange(a, b);

    if (Math_RandRange(0, 1) == 0) {
        value = -value;
    }
    return value;
}

#include "common.h"
/** MissionSelect_DistanceToDualPlay @ 0x8008DBC8 (FRONTEND.OVL) [confirmed]
 * Returns 0x1D-0x800ABF4C (steps to the first Dual Play) or 0
 */

extern s32 D_800ABF4C;
s32 MissionSelect_DistanceToDualPlay(void) {
    if (D_800ABF4C < 30) {
        return 29 - D_800ABF4C;
    }
    return 0;
}

#include "common.h"
/** Pickup_FindPlayerInRange @ 0x800F6D0C (GAME.OVL) [confirmed]
 * Scans the 80058DCA players (80115ED4, 80115ED8) and returns the first with Ship_GetDistance 800B4490 < 16000,
 * otherwise 0; only caller Pickup_UpdateObject.
 */

extern s16 D_80058DCA;
extern s32 D_80115ED4;
extern s32 D_80115ED8;
s32 Ship_GetDistance(s32, s32);

s32 Pickup_FindPlayerInRange(s32 arg0) {
    s32 unused[2];
    s32 i;
    s32 ship;
    s32 dist;

    i = 0;
    if (D_80058DCA > 0) {
        do {
            if (i == 0) {
                ship = D_80115ED4;
            } else {
                ship = D_80115ED8;
            }
            dist = Ship_GetDistance(arg0, ship);
            i += 1;
            if (dist < 0x3E80) {
                return ship;
            }
        } while (i < D_80058DCA);
    }
    return 0;
}

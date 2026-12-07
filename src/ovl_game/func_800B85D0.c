/** Stats_CountPlayerHit @ 0x800B85D0 (GAME.OVL) [confirmed]
 * Read: if 0x80116DA0==0 increments the hit counter of player 1 (0x8005BE4C) or of player 2 (0x8005C00C, only
 * with 2 players) depending on the ship param_2; called by collisions and weapons.
 */
#include "common.h"

extern s32 D_80116DA0;
extern s32 D_80115ED4;
extern s16 D_80058DCA;
extern s32 D_80115ED8;
extern u16 D_8005BE4C;
extern u16 D_8005C00C;

void Stats_CountPlayerHit(s32 arg0, s32 arg1) {
    u16 *counter;

    if (D_80116DA0 != 0) {
        return;
    }
    if (arg1 == D_80115ED4) {
        counter = &D_8005BE4C;
    } else if (D_80058DCA == 2 && arg1 == D_80115ED8) {
        counter = &D_8005C00C;
    } else {
        return;
    }
    *counter += 1;
}

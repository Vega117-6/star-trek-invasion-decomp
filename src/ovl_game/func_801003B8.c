/** Boss_SelectActiveParts @ 0x801003B8 (GAME.OVL) [confirmed]
 * Number = Math_RandRange(3,6) if data+0x44==0 otherwise data+0x45 (script argument); mask in data+0x3B, if non-
 * zero data+0x38=0, data+0x46=7, data+0x22=0 and returns true.
 */
#include "common.h"

s32 Boss_SelectActiveParts(s32 arg0, u8 *arg1) {
    u8 *self = arg1;
    s32 active;
    if (arg1[0x44] == 0) {
        arg1[0x3B] = Boss_PickRandomAliveParts(arg0, Math_RandRange(3, 6));
    } else {
        arg1[0x3B] = Boss_PickRandomAliveParts(arg0, arg1[0x45]);
    }
    active = self[0x3B] != 0;
    if (active) {
        *(s16 *)(self + 0x38) = 0;
        self[0x46] = 7;
        arg1[0x22] = 0;
    }
    return active;
}

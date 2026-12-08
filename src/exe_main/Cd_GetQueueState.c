#include "common.h"
/** Cd_GetQueueState @ 0x800400CC (SLUS_009.24) [confirmed]
 * Read: 0 queue empty, 1 CD busy (0x80056C74), 2/3 according to Cd_ReadStatus of the head. Only caller:
 * Cd_CancelAllAndWait.
 */

s32 D_80056C74;
s32 D_80056C48;
s32 Cd_ReadStatus(s32);

s32 Cd_GetQueueState(void) {
    s32 var_v0;
    s32 status;

    if (D_80056C74 != 0) {
        return 1;
    }
    if (D_80056C48 == 0) {
        return 0;
    }
    status = Cd_ReadStatus(0);
    var_v0 = 2;
    if (status == 3) {
        return var_v0;
    }
    var_v0 = 3;
    return var_v0;
}

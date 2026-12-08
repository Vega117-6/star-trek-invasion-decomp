#include "common.h"
/** Cd_SetResult @ 0x800408B8 (SLUS_009.24) [confirmed]
 * Read: clears the state if the request is null, otherwise stores the error flag (param & 0x10) and
 * increments/clears the error counter +0xA of the request.
 */

s32 D_80056C40;
volatile s32 D_80056C70;
volatile s32 D_80056C74;

void Cd_SetResult(void *arg0, s32 arg1) {
    s32 queueState;

    if (arg0 == 0) {
        D_80056C74 = 0;
        D_80056C40 = D_80056C74;
        return;
    }
    queueState = D_80056C74;
    D_80056C70 = arg1 & 0x10;
    D_80056C40 = queueState;
    if (D_80056C70 != 0) {
        ((u8 *)arg0)[0xA] = 0;
        return;
    }
    ((u8 *)arg0)[0xA]++;
}

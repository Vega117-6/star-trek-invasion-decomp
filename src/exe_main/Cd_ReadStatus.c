#include "common.h"
/** Cd_ReadStatus @ 0x80040128 (SLUS_009.24) [confirmed]
 * Read: returns the state (byte+9 & 7) of the request (2 = none/finished). Polled by Res_Init, Res_Load,
 * Movie_*, Voice_Update.
 */

void *D_80056C48;

void *Pool_FromHandle();

s32 Cd_ReadStatus(s32 arg0) {
    void *disc;

    if (arg0 != 0) {
        disc = Pool_FromHandle();
    } else {
        disc = D_80056C48;
    }
    if (disc == NULL) {
        return 2;
    }
    return *((u8 *)disc + 9) & 7;
}

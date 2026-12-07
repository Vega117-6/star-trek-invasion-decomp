/** Movie_DrvStart @ 0x800428FC (SLUS_009.24) [confirmed]
 * Read: if the request is not cancelled, state 1, 0x80056C74=1, CdControl(0x15 = CdlSeekL) on position +0xC;
 * start of the 'MOVIE' driver.
 */
#include "common.h"

extern volatile s32 D_80056C74;
s32 CdControl(s32 mode, void *param, u8 *result);
void Cd_SetResult(void *ctx, u8 result);

s32 Movie_DrvStart(void *arg0) {
    volatile u8 *ctx = arg0;
    u8 result;

    if (ctx[9] & 8) {
        return 0;
    }
    ctx[9] = 1;
    D_80056C74 = 1;
    if (CdControl(0x15, (u8 *)ctx + 0xC, &result) != 0) {
        return 1;
    }
    Cd_SetResult(arg0, result);
    return 1;
}

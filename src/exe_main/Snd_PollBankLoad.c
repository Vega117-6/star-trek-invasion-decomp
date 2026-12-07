/** Snd_PollBankLoad @ 0x8003F278 (SLUS_009.24) [confirmed]
 * Read: if no bank is loading returns 1; with Cd_ReadStatus==2 frees the buffer 0x80069988 and returns 1.
 */
#include "common.h"

extern s32 Cd_ReadStatus(s32 status);
extern void Mem_Free(s32 ptr);
extern s32 D_80069980[];
extern s32 D_80069988;
extern s32 D_8006998C;

s32 Snd_PollBankLoad(void) {
    s32 *handle;

    handle = D_80069980;
    if (D_8006998C == 0 || handle[0] == 0) {
        return 1;
    }
    if (Cd_ReadStatus(handle[0]) != 2) {
        return 0;
    }
    Mem_Free(D_80069988);
    D_80069988 = 0;
    handle[0] = 0;
    return 1;
}

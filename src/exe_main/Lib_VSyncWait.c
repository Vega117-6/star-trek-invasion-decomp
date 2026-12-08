#include "common.h"
/** Lib_VSyncWait @ 0x80048478 (SLUS_009.24) [confirmed]
 * string 'VSync: timeout' (v_wait of libetc)
 */

s32 puts(const char *);
void ChangeClearPAD(s32);
void ChangeClearRCnt(s32, s32);
extern char D_80018F84[];
extern volatile s32 D_80051160;

void Lib_VSyncWait(s32 count, s32 timeout) {
    volatile s32 cnt = timeout << 15;

    while (D_80051160 < count) {
        if (--cnt == -1) {
            puts(D_80018F84);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

#include "common.h"
/** VSync @ 0x80048300 (SLUS_009.24) [confirmed]
 * returns the counter with -1, reads GPUSTAT and timer 1 (hretrace), calls v_wait ('VSync: timeout')
 */

extern s32 Lib_VSyncWait(s32 count, s32 timeout);
extern volatile s32 *D_80050028;
extern volatile s32 *D_8005002C;
extern volatile s32 D_80050030;
extern s32 D_80050034;
extern volatile s32 D_80051160;

s32 VSync(s32 mode) {
    volatile s32 count;
    s32 status;
    s32 delta;
    s32 target;
    s32 timeout;

    status = *D_80050028;
    do {
        count = *D_8005002C;
    } while (count != *D_8005002C);
    delta = (count - D_80050030) & 0xFFFF;
    if (mode < 0) {
        return D_80051160;
    }
    if (mode == 1) {
        return delta;
    }
    if (mode > 0) {
target = D_80050034 + (mode - 1);
    } else {
        target = D_80050034;
    }
    timeout = 0;
    if (mode > 0) {
        timeout = mode - 1;
    }
    Lib_VSyncWait(target, timeout);
    status = *D_80050028;
    Lib_VSyncWait(D_80051160 + 1, 1);
    if (status & 0x400000) {
        while (!((status ^ *D_80050028) & 0x80000000));
    }
    D_80050034 = D_80051160;
    do {
        D_80050030 = *D_8005002C;
    } while (D_80050030 != *D_8005002C);
    return delta;
}

#include "common.h"
/** sin_1 @ 0x8004906C (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

extern s16 D_800511B0[];

s32 sin_1(s32 a) {
    if (a <= 2048) {
        if (a <= 1024) {
            return D_800511B0[a];
        } else {
            return D_800511B0[2048 - a];
        }
    } else if (a <= 3072) {
        return -D_800511B0[a - 2048];
    } else {
        return -D_800511B0[4096 - a];
    }
}

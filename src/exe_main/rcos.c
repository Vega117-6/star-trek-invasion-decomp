/** rcos @ 0x80049100 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern s16 D_800511B0[];

s32 rcos(s32 a) {
    if (a < 0) {
        a = -a;
    }
    a &= 0xFFF;
    if (a <= 2048) {
        if (a <= 1024) {
            return D_800511B0[1024 - a];
        } else {
            return -D_800511B0[a - 1024];
        }
    } else if (a <= 3072) {
        return -D_800511B0[3072 - a];
    } else {
        return D_800511B0[a - 3072];
    }
}

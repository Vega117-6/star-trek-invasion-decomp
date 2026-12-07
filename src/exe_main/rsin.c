/** rsin @ 0x80049030 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

s32 sin_1(s32);
s32 rsin(s32 arg0) {
    s32 result;
    if (arg0 >= 0) {
        result = sin_1(arg0 & 0xFFF);
    } else {
        result = -sin_1(-arg0 & 0xFFF);
    }
    return result;
}

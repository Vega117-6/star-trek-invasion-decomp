/** Lib_PadIsBusy @ 0x8004D7F0 (SLUS_009.24) [confirmed]
 * Read: returns 1 if +0xE6==0 or +0x46 != -1, otherwise 0; pointer in 0x800563A4.
 */
#include "common.h"

s32 Lib_PadIsBusy(u8 *p) {
    if (*(u16 *)(p + 0xE6) == 0 || *(u8 *)(p + 0x46) != 0xFF) return 1;
    return 0;
}

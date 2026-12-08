#include "common.h"
/** Lib_StClearSlots @ 0x80047690 (SLUS_009.24) [confirmed]
 * Read: zeroes the ring descriptor word count (step 0x20) starting from the given index; called by StClearRing
 * and Lib_StReadyCallback.
 */

extern s32 D_80069B20;
void Lib_StClearSlots(s32 start, u32 count) {
    u32 i = 0;
    if (count != 0) {
        do {
            *(s32 *)(D_80069B20 + ((i + start) << 5)) = 0;
            i++;
        } while (i < count);
    }
}

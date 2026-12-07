/** Model_ClearSlot @ 0x8002A810 (SLUS_009.24) [confirmed]
 * memset(slot, 0, 100): zeroes one 100-byte model slot.
 */
#include "common.h"

void memset_80042F00(void *, s32, s32);
void Model_ClearSlot(void *slot) {
    memset_80042F00(slot, 0, 100);
}

#include "common.h"
/** Lib_SetVSyncCallbackSlot @ 0x80048D04 (SLUS_009.24) [confirmed]
 * Swaps the callback at slot 0x80051140 + 4*index and returns the previous one. Lib_StartIntr installs it in the
 * interrupt table at +0x14.
 */

extern s32 D_80051140[];

void Lib_SetVSyncCallbackSlot(s32 index, s32 value) {
    if (value != D_80051140[index]) {
        D_80051140[index] = value;
    }
}

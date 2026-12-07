/** Script_WakeWaitingThread @ 0x8009F5B8 (GAME.OVL) [confirmed]
 * Scans the 0x18 threads (80116144, step 0x98): if flag 4 (thread from trigger) with +0x8f == trigger index
 * (Script_GetTriggerIndex) and flag 1 (waiting, set by WaitForEvent), clears flag 1 and returns 1; only caller
 * Script_ScanNodeTriggers.
 */
#include "common.h"

s32 Script_GetTriggerIndex(s32);
extern u8 *D_80116144;
extern u8 D_8011D594;

s32 Script_WakeWaitingThread(s32 arg0) {
    u16 count;
    u8 *entry;
    s32 woke;

    count = D_8011D594;
    entry = D_80116144;
    woke = 0;
    while (count != 0) {
        if (*(s32 *)(entry + 0x10) != 0) {
            if (entry[0x8E] & 4) {
                if ((u16)Script_GetTriggerIndex(arg0) == entry[0x8F]) {
                    if (entry[0x8E] & 1) {
                        entry[0x8E] &= 0xFE;
                        woke = 1;
                    }
                }
            }
            count--;
        }
        entry += 0x98;
    }
    return woke;
}

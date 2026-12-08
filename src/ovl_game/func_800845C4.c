#include "common.h"
/** Ship_GetNthHardpointOfType @ 0x800845C4 (GAME.OVL) [confirmed]
 * Read: scans the type masks type+0x28 (stride 0x10, byte count type+0x2c), counts those with bit param_3 and at
 * the param_5-th calls Ship_GetHardpointPosEx; returns the index.
 */

s32 Ship_GetHardpointLocalPosUnscaled(void *owner, s32 index, void *out, s32 flags);

s32 Ship_GetNthHardpointOfType(void *owner, u8 *ship, s32 bit, void *out, s32 nth, u8 flags) {
    s32 *entry;
    u16 index;
    u16 matched;
    s32 mask;

    matched = 0;
    entry = *(s32 **)(ship + 0x28);
    index = 0;
    if (*(u8 *)(ship + 0x2C) != 0) {
        mask = 1 << bit;
        do {
            if (*entry & mask) {
                if (matched++ >= nth) {
                    Ship_GetHardpointLocalPosUnscaled(owner, index, out, flags);
                    return index;
                }
            }
            index++;
            entry += 4;
        } while (index < *(u8 *)(ship + 0x2C));
    }
    return 0xFFFF;
}

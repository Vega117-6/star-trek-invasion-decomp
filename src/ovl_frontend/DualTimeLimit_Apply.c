#include "common.h"
/** DualTimeLimit_Apply @ 0x8007F4F4 (FRONTEND.OVL) [confirmed]
 * Read: from the chosen entry (list 0x80093C5A) takes the value from table 0x80093C64 and writes it to option
 * +0x20.
 */

extern s16 Fx_DrawAttachedGlowPair[];

void DualTimeLimit_Apply(void *arg0, void *arg1) {
    s16 value;
    s16 *base;
    s16 key;
    s32 index;

    value = *(s16 *)((u8 *)arg1 + 0x10);
    base = &Fx_DrawAttachedGlowPair[0x4E];
    index = 1;
    if (Fx_DrawAttachedGlowPair[0x4F] != value) {
        key = value;
        do {
            index++;
        } while (base[index] != key);
    }
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x20) = *(s8 *)((u8 *)Fx_DrawAttachedGlowPair + 0xA8 + index);
}

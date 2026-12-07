/** DualKillLimit_Apply @ 0x800807F4 (FRONTEND.OVL) [confirmed]
 * RENAMED (see DualKillLimit_InitCursor): from the chosen entry (list 0x80093C82) writes the value of table
 * 0x80093C8C to option +0x2C.
 */
#include "common.h"

extern s16 Fx_DrawAttachedGlowPair[];

void DualKillLimit_Apply(void *arg0, void *arg1) {
    s16 value;
    s16 *base;
    s16 key;
    s32 index;

    value = *(s16 *)((u8 *)arg1 + 0x10);
    base = &Fx_DrawAttachedGlowPair[0x62];
    index = 1;
    if (Fx_DrawAttachedGlowPair[0x63] != value) {
        key = value;
        do {
            index++;
        } while (base[index] != key);
    }
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x2C) = *(s8 *)((u8 *)Fx_DrawAttachedGlowPair + 0xD0 + index);
}

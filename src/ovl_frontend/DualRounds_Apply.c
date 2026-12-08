#include "common.h"
/** DualRounds_Apply @ 0x8007F9FC (FRONTEND.OVL) [guessed]
 * RENAMED (see DualRounds_InitCursor): from the chosen entry (list 0x80093C6E) writes the value (table
 * 0x80093C78) to option +0x24.
 */

extern s16 Fx_DrawAttachedGlowPair[];

void DualRounds_Apply(void *arg0, void *arg1) {
    s16 value;
    s16 *base;
    s16 key;
    s32 index;

    value = *(s16 *)((u8 *)arg1 + 0x10);
    base = &Fx_DrawAttachedGlowPair[0x58];
    index = 1;
    if (Fx_DrawAttachedGlowPair[0x59] != value) {
        key = value;
        do {
            index++;
        } while (base[index] != key);
    }
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x24) = *(s8 *)((u8 *)Fx_DrawAttachedGlowPair + 0xBC + index);
}

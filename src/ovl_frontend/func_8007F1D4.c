/** ModelScreen_AnimateIn @ 0x8007F1D4 (FRONTEND.OVL) [confirmed]
 * Read: for each label in list 0x80093C28 Tween_InitPulse with delay and WidgetAnim_Pulse.
 */
#include "common.h"

extern void Tween_InitPulse(s32, s16);
extern s32 WidgetAnim_Pulse;
extern u8 Fx_DrawAttachedGlowPair[];

typedef struct ModelScreenEntry {
    s16 index;
    s16 anim;
    s16 value;
} ModelScreenEntry;

void ModelScreen_AnimateIn(u8 *arg0, u8 *arg1) {
    ModelScreenEntry *entry = (ModelScreenEntry *)(Fx_DrawAttachedGlowPair + 0x6C);
    u16 index = (u16)entry->index;
    u8 *item;

    if (entry->index != -1) {
        do {
            item = *(u8 **)(*(u8 **)(arg0 + 4) + (s16)index * 16 + 0xC);
            Tween_InitPulse(*(s32 *)(item + 0x10), entry->anim);
            *(s32 *)(item + 0x14) = (s32)&WidgetAnim_Pulse;
            arg1[0x12]++;
            entry++;
            index = (u16)entry->index;
        } while (entry->index != -1);
    }
}

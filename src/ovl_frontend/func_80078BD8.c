#include "common.h"
/** WidgetAnim_Brightness @ 0x80078BD8 (FRONTEND.OVL) [confirmed]
 * Same as WidgetAnim_Size but with Tween_ApplyBrightness.
 */

s32 Tween_ApplyBrightness(s32, void *);
void Snd_Play(s32, s32);
void WidgetAnim_Brightness(u8 *widget, u8 *owner, u8 *anim) {
    if (Tween_ApplyBrightness(*(s32 *)(anim + *(s32 *)(widget + 0x4C) * 4 + 8), *(void **)(anim + 0x10)) == 1) {
        owner[0x12]--;
        return;
    }
    if ((*(u16 *)(anim + 4) & 1) && *(s32 *)(*(u8 **)(anim + 0x10) + 0x18) == 0) {
        Snd_Play(0xD5, 0xF);
        *(u16 *)(anim + 4) &= 0xFFFE;
    }
}

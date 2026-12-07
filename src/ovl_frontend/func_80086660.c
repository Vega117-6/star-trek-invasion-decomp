/** WidgetAnim_FadeRect @ 0x80086660 (FRONTEND.OVL) [confirmed]
 * Read: Tween_Step and scales the base color channels (tween+0x1C..0x1E) by the value, saturating at 0xFF;
 * installed by Screen_FadeOutWidgets.
 */
#include "common.h"

extern void Tween_Step(void *tween);

void WidgetAnim_FadeRect(void *widget, s32 unused, void *ctx) {
    s32 spare[6];
    u8 *tween;
    u8 *out;
    u32 level;
    u32 product;
    u32 masked;
    u32 scale;

    tween = *(u8 **)((u8 *)ctx + 0x10);
    Tween_Step(tween);
    level = (u32)(*(s32 *)tween + 0x8000) >> 16;
    scale = tween[0x1C];
    product = scale * (level & 0xFF);
    out = *(u8 **)((u8 *)ctx + *(s32 *)((u8 *)widget + 0x4C) * 4 + 8);
    masked = product & 0xFFFF;
    if ((product >> 15) != 0) {
        out[4] = 0xFF;
    } else {
        out[4] = masked >> 7;
    }
    product = tween[0x1D] * (level & 0xFF);
    masked = product & 0xFFFF;
    if ((product >> 15) != 0) {
        out[5] = 0xFF;
    } else {
        out[5] = masked >> 7;
    }
    product = tween[0x1E] * (level & 0xFF);
    masked = product & 0xFFFF;
    if ((product >> 15) != 0) {
        out[6] = 0xFF;
    } else {
        out[6] = masked >> 7;
    }
}

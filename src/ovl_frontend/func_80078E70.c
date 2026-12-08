#include "common.h"
/** WidgetAnim_SizeSelectable @ 0x80078E70 (FRONTEND.OVL) [confirmed]
 * Same as WidgetAnim_PositionSelectable but with Tween_ApplySize and blink parameters at +0x24.
 */

s32 Tween_ApplySize(s32, void *);
void Tween_FadeToDim(s32, void *);
void Tween_PingPongBrightness(s32, void *);
void Snd_Play(s32, s32);

void WidgetAnim_SizeSelectable(void *arg0, void *arg1, void *arg2) {
    void *temp_s2;
    void *temp_a1;
    s32 temp_s3;

    temp_s2 = *(void **)((u8 *)arg2 + 0x10);
    temp_s3 = *(s32 *)((u8 *)arg2 + *(s32 *)((u8 *)arg0 + 0x4C) * 4 + 8);
    if (Tween_ApplySize(temp_s3, temp_s2) == 1) {
        *(u8 *)((u8 *)arg1 + 0x12) = *(u8 *)((u8 *)arg1 + 0x12) - 1;
    } else if ((*(u16 *)((u8 *)arg2 + 4) & 1) && (*(s32 *)((u8 *)temp_s2 + 0x18) == 0)) {
        Snd_Play(0xD5, 0xF);
        *(u16 *)((u8 *)arg2 + 4) = *(u16 *)((u8 *)arg2 + 4) & 0xFFFE;
    }
    temp_a1 = (u8 *)temp_s2 + 0x24;
    if (arg2 == *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + *(s16 *)((u8 *)arg1 + 0x10) * 0x10 + 0xC)) {
        Tween_PingPongBrightness(temp_s3, temp_a1);
    } else {
        Tween_FadeToDim(temp_s3, temp_a1);
    }
}

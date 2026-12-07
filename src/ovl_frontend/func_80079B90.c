/** WidgetAnim_DimOrHighlight @ 0x80079B90 (FRONTEND.OVL) [confirmed]
 * Tween_PingPongBrightness if the object is the selected entry (desc+0x10), otherwise Tween_FadeToDim.
 */
#include "common.h"

extern void Tween_PingPongBrightness(s32, s32, void *);
extern void Tween_FadeToDim(s32, s32, void *);void WidgetAnim_DimOrHighlight(void *arg0, void *arg1, void *arg2) {
    s32 row = *(s16 *)((u8 *)arg1 + 0x10);
    s32 *table = *(s32 **)((u8 *)arg0 + 4);
    s32 duration = *(s32 *)((u8 *)arg2 + 0x10);
    s32 idx = *(s32 *)((u8 *)arg0 + 0x4C);
    void *slot = *(void **)((u8 *)table + (row * 16) + 0xC);
    s32 tween = *(s32 *)((u8 *)arg2 + (idx * 4) + 8);
    if (arg2 == slot) {
        Tween_PingPongBrightness(tween, duration, arg2);
        return;
    }
    Tween_FadeToDim(tween, duration, arg2);
}

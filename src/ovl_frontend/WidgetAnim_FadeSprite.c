#include "common.h"
/** WidgetAnim_FadeSprite @ 0x800865F0 (FRONTEND.OVL) [confirmed]
 * Read: Tween_Step and writes the value as r=g=b of the primitive (+4/+5/+6); installed by Screen_FadeOutWidgets
 * (0x800864B8).
 */

typedef struct { s32 pad[2]; u8 *sprite[1]; } W;
s32 Tween_Step(s32 *);
void WidgetAnim_FadeSprite(u8 *self, s32 unused, u8 *w) {
    s32 *tw = *(s32 **)(w + 0x10);
    u8 *spr;
    u32 v;
    Tween_Step(tw);
    spr = *(u8 **)(w + 8 + *(s32 *)(self + 0x4C) * 4);
    v = (u32)(*tw + 0x8000) >> 16;
    spr[6] = v; spr[5] = v; spr[4] = v;
}

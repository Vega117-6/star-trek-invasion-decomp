/** WidgetAnim_FadeToMin @ 0x80079AF0 (FRONTEND.OVL) [confirmed]
 * Read: moves the tween brightness toward the minimum 0x200000 with step +8 and writes it to r/g/b (+4/+5/+6) of
 * the primitive; installed on confirm by the Screen_Options/Dual handlers.
 */
#include "common.h"

typedef struct Tween { s32 value; s32 target; s32 step; } Tween;
typedef struct Sprite { u8 pad[4]; u8 r; u8 g; u8 b; } Sprite;
typedef struct Anim { s32 pad0[2]; Sprite *sprites[2]; Tween *tween; } Anim;
typedef struct Widget { u8 pad[0x4C]; s32 index; } Widget;

void WidgetAnim_FadeToMin(Widget *widget, s32 unused, Anim *anim) {
    s32 cur;
    Tween *tween;
    Sprite *sprite;
    u32 v;
    tween = anim->tween;
    cur = tween->value;
    tween->target = 0xF80000;
    if (cur != 0x200000) {
        s32 next = cur - tween->step;
        tween->value = next;
        if (next < 0x200000) {
            tween->value = 0x200000;
        }
    }    sprite = anim->sprites[widget->index];
    v = (u32)(tween->value + 0x8000) >> 16;
    sprite->b = v;
    sprite->g = v;
    sprite->r = v;
}

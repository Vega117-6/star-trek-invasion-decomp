#include "common.h"
/** Screen_FadeOutWidgets @ 0x800864B8 (FRONTEND.OVL) [guessed]
 * Partly read: for each widget of the list sets a brightness tween from 0x80 to 0 in N frames and installs
 * WidgetAnim_FadeSprite/FadeRect; no reference found (dead code?), so the function is not proven in use.
 */

typedef struct FadeParams {
    s32 start;
    s32 unk4;
    s32 step;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 color;
} FadeParams;

typedef struct Widget {
    u8 pad0[0x8];
    void *shadeA;
    void *shadeB;
    FadeParams *fade;
    void *anim;
} Widget;

typedef struct WidgetEntry {
    s16 unk0;
    s16 kind;
    u8 pad4[0x8];
    Widget *widget;
} WidgetEntry;

typedef struct RectColor {
    s32 color;
    s32 unk4;
} RectColor;

typedef struct Screen {
    s32 unk0;
    WidgetEntry *entries;
    s32 unk8;
    RectColor *colors;
} Screen;

extern void SetShadeTex(void *p, s32 v);
extern void WidgetAnim_FadeRect();
extern void WidgetAnim_FadeSprite();

void Screen_FadeOutWidgets(Screen *screen, s16 **list, s16 duration) {
    s16 *ids;
    s32 step;
    WidgetEntry *entry;
    Widget *widget;
    FadeParams *fade;

    ids = *list;
    step = 0x800000 / duration;
    while (*ids != -1) {
        entry = &screen->entries[*ids];
        widget = entry->widget;
        fade = widget->fade;
        fade->unk18 = 0;
        fade->start = 0x800000;
        fade->unk4 = 0;
        fade->step = step;
        fade->unk14 = 0;
        fade->unk10 = 0;
        fade->unkC = 0;
        ids++;
        if (entry->kind < 0) {
            fade->color = screen->colors[-entry->kind].color;
            widget->anim = WidgetAnim_FadeRect;
        } else {
            SetShadeTex(widget->shadeA, 0);
            SetShadeTex(widget->shadeB, 0);
            widget->anim = WidgetAnim_FadeSprite;
        }
    }
}

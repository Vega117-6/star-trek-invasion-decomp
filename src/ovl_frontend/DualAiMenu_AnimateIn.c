#include "common.h"
/** DualAiMenu_AnimateIn @ 0x800810AC (FRONTEND.OVL) [confirmed]
 * Read: for 3 rows of list 0x80093C94 Tween_InitSlideFromBottom/Right with delay 0x80000000 and
 * Widget_AddHighlight.
 */

typedef struct UiData {
    u8 pad0[4];
    s32 field4;
    u8 pad8[8];
    s32 field10;
    u8 pad14[4];
    s32 field18;
    s16 field1C;
    u8 pad1E[2];
    s32 field20;
    s32 field24;
    s32 field28;
} UiData;

typedef struct UiTiming {
    u8 pad0[8];
    s32 field8;
} UiTiming;

typedef struct UiSub {
    u8 pad0[0x10];
    UiTiming *timing;
} UiSub;

typedef struct UiNode {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0xA];
    UiData *data;
    void *anim;
    UiSub *sub;
} UiNode;

typedef struct UiMenu {
    u8 pad0[4];
    u8 *entries;
} UiMenu;

void Tween_InitSlideFromBottom(UiNode *node, UiData *data, s32 frames, s32 distance);
void Tween_InitSlideFromRight(UiNode *node, UiData *data, s32 frames, s32 distance);
void Widget_AddHighlight(UiMenu *menu, u8 *entry);
extern u8 Fx_DrawAttachedGlowPair[];
extern u8 WidgetAnim_Position[];
extern u8 WidgetAnim_PositionSelectable[];

void DualAiMenu_AnimateIn(UiMenu *menu) {
    s32 count;
    u8 *entry;
    UiNode *node;
    UiData *data;
    s16 *slot;

    slot = (s16 *) (Fx_DrawAttachedGlowPair + 0xD8);
    count = 0;
    do {
        entry = menu->entries + slot[0] * 0x10;
        node = *(UiNode **) (entry + 0xC);
        slot++;
        data = node->data;
        Tween_InitSlideFromBottom(node, data, 6, 0x80000000);
        Widget_AddHighlight(menu, entry);
        data->field20 = 0x800000;
        data->field24 = 0xF80000;
        data->field28 = 0x60000;
        node->anim = WidgetAnim_PositionSelectable;

        entry = menu->entries + slot[0] * 0x10;
        node = *(UiNode **) (entry + 0xC);
        Tween_InitSlideFromRight(node, node->data, 6, 0x80000000);
        Widget_AddHighlight(menu, entry);
        count += 1;
        node->sub->timing->field8 = 0x55555;
        node->anim = WidgetAnim_Position;
        slot++;
    } while (count != 3);
}

#include "common.h"
/** DifficultyMenu_Close @ 0x8007EC0C (FRONTEND.OVL) [confirmed]
 * Read: scans list 0x80093C00 with exit animation, then widgets 0x8F-0x91; called from
 * Screen_Difficulty_Handler.
 */

typedef struct UiData {
    u8 pad0[4];
    s32 field4;
    u8 pad8[8];
    s32 field10;
    u8 pad14[4];
    s32 field18;
    s16 field1C;
} UiData;

typedef struct UiNode {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0xA];
    UiData *data;
} UiNode;

typedef struct UiMenu {
    u8 pad0[4];
    u8 *entries;
} UiMenu;

extern u8 Fx_DrawAttachedGlowPair[];

void DifficultyMenu_Close(UiMenu *menu, u8 *arg1) {
    s32 i;
    s16 *slot;
    UiNode *node;
    UiData *data;
    s16 *table;
    s16 *base;

    table = (s16 *) (Fx_DrawAttachedGlowPair + 0x44);
    i = 1;
    if (table[0] > 0) {
        base = table;
        slot = base + 1;
        do {
            node = *(UiNode **)(menu->entries + *slot * 0x10 + 0xC);
            node->flags |= 1;
            data = node->data;
            data->field4 = data->field1C << 16;
            i += 1;
            slot++;
        } while (base[0] >= i);
    }

    node = *(UiNode **)(menu->entries + 0x90C);
    node->flags |= 1;
    data = node->data;
    data->field18 = 0xA;
    data->field4 = 0;
    data->field10 = 0;

    node = *(UiNode **)(menu->entries + 0x8FC);
    node->flags |= 1;
    data = node->data;
    data->field18 = 0x14;
    data->field4 = 0;
    data->field10 = 0;

    node = *(UiNode **)(menu->entries + 0x91C);
    node->flags |= 1;
    data = node->data;
    data->field18 = 0x1E;
    data->field4 = (-data->field1C) << 16;

    *(u8 *)(arg1 + 0x12) = 6;
}

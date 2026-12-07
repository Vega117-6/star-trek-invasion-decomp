/** Screen_Options_Handler @ 0x80077858 (FRONTEND.OVL) [confirmed]
 * Handler (desc+0xC) of screen 2 in table 0x80098220: option list 0x80093908; X on entries 0x3B..0x41/0x8B/0xF0
 * writes screens 3..9/11/12/15 into ctx+0x1C; Triangle returns to 0 or 26.
 */
#include "common.h"

typedef struct Widget {
    u8 pad0[0x14];
    void *anim;
} Widget;

typedef struct Entry {
    u8 pad0[0xC];
    Widget *widget;
} Entry;

typedef struct Menu {
    u8 pad0[4];
    Entry *entries;
    u8 pad1[0xC];
    s32 request;
    u8 pad2[4];
    s32 selection;
    u8 pad3[0x10];
    s32 hasSave;
} Menu;

typedef struct Item {
    u8 pad0[0x10];
    s16 cursor;
} Item;

extern s16 D_8005BD5C[];
extern u16 D_80093908[];
extern s32 D_80093DA0;
extern u8 WidgetAnim_Dim[];
extern u8 WidgetAnim_Highlight[];
extern u8 WidgetAnim_FadeToMin[];

s16 Menu_CycleItem(u16 *table, s32 cur, s32 dir);
s32 Frontend_ReadMenuInput(void);
void Snd_Play(s32 sound, s32 volume);

void Screen_Options_Handler(Menu *menu, Item *item, s32 mode) {
    s32 input;
    s32 next;
    s32 flag = 1;
    u16 *p;

    if (mode == 0) {
        if (D_8005BD5C[0] != 0 && item->cursor == 0x8B) {
            item->cursor = Menu_CycleItem(D_80093908, 0x8B, 1);
        }
        for (p = &D_80093908[1]; (s16) *p != -1; p++) {
            menu->entries[(s16) *p].widget->anim = WidgetAnim_Dim;
        }
        menu->entries[item->cursor].widget->anim = WidgetAnim_Highlight;
    }
    if (D_8005BD5C[0] != 0) {
        menu->entries[0x8B].widget->anim = WidgetAnim_FadeToMin;
    }
    if (mode == 1) {
        input = Frontend_ReadMenuInput();
        if (input & 0x1000) {
            menu->selection = 0;
            if (D_8005BD5C[0] != 0) {
                menu->selection = 0x1A;
            }
            menu->request = mode;
            Snd_Play(0xBB, 0xF);
        } else if (input & 0x4000) {
            switch (item->cursor) {
            case 0x3B:
                next = 3;
                break;
            case 0x3D:
                if (menu->hasSave == 0) {
                    D_80093DA0 = 2;
                    next = 0xC;
                } else {
                    next = 0xB;
                }
                break;
            case 0x3F:
                next = 6;
                break;
            case 0x3C:
                next = 4;
                break;
            case 0x3E:
                next = 5;
                break;
            case 0x40:
                next = 7;
                break;
            case 0x41:
                next = 8;
                break;
            case 0x8B:
                next = 9;
                break;
            case 0xF0:
                next = 0xF;
                break;
            default:
                return;
            }
            for (p = &D_80093908[1]; (s16) *p != -1; p++) {
                menu->entries[(s16) *p].widget->anim = WidgetAnim_FadeToMin;
            }
            menu->entries[item->cursor].widget->anim = WidgetAnim_Dim;
            menu->selection = next;
            *(volatile s32 *)((u8 *)menu + 0x14) = 1;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x10) {
            s16 cur;
            menu->entries[item->cursor].widget->anim = WidgetAnim_Dim;
            cur = Menu_CycleItem(D_80093908, item->cursor, -1);
            item->cursor = cur;
            if (cur == 0x8B && D_8005BD5C[0] != 0) {
                goto upc;
            }
            if (cur == 0x3E) {
                if (flag == 0) {
upc:
                    item->cursor = Menu_CycleItem(D_80093908, item->cursor, -1);
                }
            }
            menu->entries[item->cursor].widget->anim = WidgetAnim_Highlight;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x40) {
            s16 cur;
            menu->entries[item->cursor].widget->anim = WidgetAnim_Dim;
            cur = Menu_CycleItem(D_80093908, item->cursor, 1);
            item->cursor = cur;
            if (cur == 0x8B && D_8005BD5C[0] != 0) {
                goto dnc;
            }
            if (cur == 0x3E) {
                if (flag == 0) {
dnc:
                    item->cursor = Menu_CycleItem(D_80093908, item->cursor, 1);
                }
            }
            menu->entries[item->cursor].widget->anim = WidgetAnim_Highlight;
            Snd_Play(0xD5, 0xF);
        }
        if (item->cursor == 0x3E) {
            if (flag == 0) {
                s16 cur;
                menu->entries[0x3E].widget->anim = WidgetAnim_Dim;
                cur = Menu_CycleItem(D_80093908, item->cursor, 1);
                item->cursor = cur;
                menu->entries[cur].widget->anim = WidgetAnim_Highlight;
                Snd_Play(0xD5, 0xF);
            }
        }
    }
}

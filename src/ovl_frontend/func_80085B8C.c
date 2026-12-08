#include "common.h"
/** Screen_MainMenu_Handler @ 0x80085B8C (FRONTEND.OVL) [confirmed]
 * Handler of screen 0 (descriptor 0x800976E4): entries 0..3 -> 1 (Game_ResetSession, 0x8005BD5C=1), 13, 2, 22
 * (only with 2 pads); idle bit 0x200 -> demo (0x8005BCFC = 0x100 + Math_RandRange(0,2)); MainMenu_SlideInItem.
 */

typedef struct Widget {
    u8 pad0[4];
    u16 flags;
    u8 pad1[0xA];
    u32 *marker;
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
    s32 cdHandle;
    u8 pad3[0xC];
    s32 hasSave;
} Menu;

typedef struct Item {
    u8 pad0[0x10];
    s16 cursor;
    u8 state;
} Item;

extern s32 D_8005BCF8;
extern s32 D_8005BD00;
extern s32 D_8005BCFC;
extern s32 D_8005BD04;
extern s16 D_8005BD5E;
extern s16 D_8005BD5C;
extern s32 D_800ABF4C;
extern s16 D_800ABF2E;
extern s16 D_800ABF1E;
extern s16 D_80094F10;
extern u8 WidgetAnim_Dim[];
extern u8 WidgetAnim_DimOrHighlight[];
extern u8 WidgetAnim_FadeToMin[];

void MainMenu_SlideInItem(Menu *menu, s32 idx, s32 flag, s32 delay);
s32 Cd_ReadStatus(s32 handle);
s32 Math_RandRange(s32 lo, s32 hi);
s32 Frontend_ReadMenuInput(void);
s32 Xa_FadeOut(s32 n);
void Cd_Cancel(s32 n);
void Game_ResetSession(void);
void Snd_Play(s32 sound, s32 volume);

#define RAND_INIT() \
    D_8005BCF8 = 0; \
    D_8005BD00 = 0; \
    D_8005BCFC = 0x100; \
    D_8005BCFC += Math_RandRange(0, 2); \
    D_8005BD04 = 0xCD

void Screen_MainMenu_Handler(Menu *menu, Item *item, s32 mode) {
    s32 input;
    s32 st;
    s32 next;

    if (mode == 1) {
        st = item->state;
        if (st == 6) {
            if (*menu->entries[item->cursor].widget->marker == 0x300000) {
                MainMenu_SlideInItem(menu, 0, 0, 0);
                MainMenu_SlideInItem(menu, 1, 1, 10);
                MainMenu_SlideInItem(menu, 2, 0, 20);
                MainMenu_SlideInItem(menu, 3, 1, 30);
                item->state = 5;
            }
        } else if (st == mode) {
            if (Cd_ReadStatus(menu->cdHandle) == 2) {
                RAND_INIT();
                D_8005BD5E = *(s32 *)((u8 *)menu + 0x1C);
                *(s32 *)((u8 *)menu + 0x1C) = -1;
                *(volatile s32 *)((u8 *)menu + 0x14) = st;
            }
        } else if (st == 0) {
            input = Frontend_ReadMenuInput();
            if (menu->hasSave) {
                menu->entries[3].widget->anim = WidgetAnim_DimOrHighlight;
            } else {
                menu->entries[3].widget->anim = WidgetAnim_FadeToMin;
                if (item->cursor == 3) {
                    item->cursor = 0;
                }
            }
            if (input & 0x200) {
                if (Xa_FadeOut(2) == 0) {
                    Cd_Cancel(0);
                }
                menu->entries[item->cursor].widget->anim = WidgetAnim_Dim;
                menu->entries[0xEC].widget->flags |= 2;
                menu->entries[0xEE].widget->flags |= 2;
                item->state = 6;
                RAND_INIT();
            } else if (input & 0x4000) {
                switch (item->cursor) {
                case 0:
                    D_8005BD5C = 1;
                    Game_ResetSession();
                    D_800ABF4C = 0;
                    next = 1;
                    break;
                case 2:
                    next = 2;
                    break;
                case 1:
                    D_800ABF2E = 10;
                    D_80094F10 = 0;
                    D_800ABF1E = menu->selection;
                    next = 0xD;
                    break;
                case 3:
                    next = 0x16;
                    break;
                default:
                    return;
                }
                menu->selection = next;
                *(volatile s32 *)((u8 *)menu + 0x14) = 1;
                Snd_Play(0xD5, 0xF);
            } else if (input & 0x10) {
                next = item->cursor;
                if (next == 0) {
                    if (menu->hasSave) {
                        next = st = 3;
                    } else {
                        next = 2;
                    }
                } else {
                    next--;
                }
                item->cursor = next;
                Snd_Play(0xD5, 0xF);
            } else if (input & 0x40) {
                next = item->cursor;
                if (next == 3) {
                    next = 0;
                } else if (next == 2 && menu->hasSave == 0) {
                    next = 0;
                } else {
                    next++;
                }
                item->cursor = next;
                Snd_Play(0xD5, 0xF);
            }
        }
    }
}

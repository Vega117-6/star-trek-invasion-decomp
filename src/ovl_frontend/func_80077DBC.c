/** Screen_DualSettings_Handler @ 0x80077DBC (FRONTEND.OVL) [confirmed]
 * Handler of screen 14 (descriptor 0x80097D80): list 0x80093920, switch on entry id 0xF7..0x129 to screens
 * 16..21, Triangle -> 22.
 */
#include "common.h"

typedef struct WidgetAnimObj {
    u8 pad00[0x14];
    void *anim;
} WidgetAnimObj;

typedef struct WidgetSlot {
    u8 pad00[0xC];
    WidgetAnimObj *obj;
} WidgetSlot;

typedef struct DualScreen {
    u8 pad00[4];
    WidgetSlot *slots;
    u8 pad08[0xC];
    volatile s32 state;
    u8 pad18[4];
    s32 next;
    u8 pad20[0x10];
    s32 bAuto;
} DualScreen;

typedef struct DualInput {
    u8 pad00[0x10];
    s16 sel;
} DualInput;

extern s16 D_80093920[];
extern void WidgetAnim_Dim(void);
extern void WidgetAnim_Highlight(void);
extern void WidgetAnim_FadeToMin(void);
extern s32 Frontend_ReadMenuInput(void);
extern void Snd_Play(s32 id, s32 vol);

void Screen_DualSettings_Handler(DualScreen *screen, DualInput *inp, s32 mode)
{
    s32 input;
    s16 *p;
    s32 sel;
    s32 next;

    if (mode == 0) {
        for (p = D_80093920; *p != -1; p++) {
            screen->slots[*p].obj->anim = WidgetAnim_Dim;
        }
        screen->slots[inp->sel].obj->anim = WidgetAnim_Highlight;
    }
    if (mode == 1) {
        input = Frontend_ReadMenuInput();
        if (screen->bAuto == 0 || (input & 0x1000)) {
            screen->next = 0x16;
            screen->state = 1;
            Snd_Play(0xBB, 0xF);
        } else if (input & 0x4000) {
            switch (inp->sel) {
            case 0x129:
                next = 0x10;
                break;
            case 0x116:
                next = 0x11;
                break;
            case 0x112:
                next = 0x12;
                break;
            case 0x11D:
                next = 0x13;
                break;
            case 0x104:
                next = 0x14;
                break;
            case 0xF7:
                next = 0x15;
                break;
            default:
                return;
            }
            for (p = D_80093920; *p != -1; p++) {
                screen->slots[*p].obj->anim = WidgetAnim_FadeToMin;
            }
            screen->slots[inp->sel].obj->anim = WidgetAnim_Dim;
            screen->next = next;
            screen->state = 1;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x10) {
            p = &D_80093920[5];
            while (*p-- != inp->sel) {
            }
            if (p < D_80093920) {
                p = &D_80093920[5];
            }
            sel = *p;
            screen->slots[inp->sel].obj->anim = WidgetAnim_Dim;
            screen->slots[sel].obj->anim = WidgetAnim_Highlight;
            inp->sel = sel;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x40) {
            p = D_80093920;
            while (*p++ != inp->sel) {
            }
            sel = *p;
            if (sel == -1) {
                sel = D_80093920[0];
            }
            screen->slots[inp->sel].obj->anim = WidgetAnim_Dim;
            screen->slots[sel].obj->anim = WidgetAnim_Highlight;
            inp->sel = sel;
            Snd_Play(0xD5, 0xF);
        }
    }
}

/** Screen_DualAi_Handler @ 0x800809A4 (FRONTEND.OVL) [confirmed]
 * Handler of screen 20 (descriptor 0x80097FF0): step machine in 0x800AAAE0/0x800AAAE4 that opens/closes the rows
 * with DualAiMenu_OpenRow/CloseRow/StepAnimA..F; entries 0x106/0x107 = AI off/on (option +0x34), returns to 14.
 */
#include "common.h"

typedef struct DualAiObj {
    u8 pad00[0x34];
    s8 f34;
    s8 f35;
    s8 f36;
} DualAiObj;

typedef struct DualAiScreen {
    u8 pad00[0x10];
    DualAiObj *obj;
    volatile s32 state;
    u8 pad18[4];
    s32 next;
    u8 pad20[0x10];
    s32 bAuto;
} DualAiScreen;

typedef struct DualAiInput {
    u8 pad00[0x10];
    s16 sel;
    u8 f12;
    s8 f13;
} DualAiInput;

extern s32 D_800AAAE0;
extern s32 D_800AAAE4;
extern u16 D_80093CA2[];

extern void DualAiMenu_AnimateIn(void);
extern void DualAiMenu_OpenRow(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_CloseRow(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_Close(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_StepForward1(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_StepForward2(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_StepForward3(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_StepBack1(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_StepBack2(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_StepBack3(DualAiScreen *screen, DualAiInput *inp);
extern void DualAiMenu_Apply(DualAiScreen *screen, DualAiInput *inp, s32 cur);
extern void DualAiMenu_MoveCursor(DualAiScreen *screen, DualAiInput *inp, s32 dir);
extern s32 Frontend_ReadMenuInput(void);
extern void Snd_Play(s32 id, s32 vol);

void Screen_DualAi_Handler(DualAiScreen *screen, DualAiInput *inp, s32 mode)
{
    s32 input;
    s32 cur;
    s32 target;
    s32 now;

    if (mode == 0) {
        DualAiMenu_AnimateIn();
        D_800AAAE0 = 0;
        if (screen->obj->f34 == 0) {
            D_800AAAE4 = 1;
        } else {
            D_800AAAE4 = screen->obj->f36 + 2;
        }
    } else if (inp->f12 == 0) {
        cur = D_800AAAE0;
        target = D_800AAAE4;
        if (cur < target) {
            D_800AAAE0 = cur + 1;
            switch (cur) {
            case 0:
                if (screen->obj->f34 == 1) {
                    inp->sel = 0x107;
                } else {
                    inp->sel = 0x106;
                }
                break;
            case 1:
                DualAiMenu_OpenRow(screen, inp);
                inp->sel = D_80093CA2[screen->obj->f35];
                screen->obj->f34 = 1;
                break;
            case 2:
                DualAiMenu_StepForward1(screen, inp);
                break;
            case 3:
                DualAiMenu_StepForward2(screen, inp);
                break;
            case 4:
                DualAiMenu_StepForward3(screen, inp);
                break;
            }
        } else if (target < cur) {
            cur--;
            D_800AAAE0 = cur;
            switch (cur) {
            case 0:
                if (screen->obj->f36 == 0) {
                    screen->obj->f34 = 0;
                }
                DualAiMenu_Close(screen, inp);
                inp->f13 = 0xE;
                break;
            case 1:
                DualAiMenu_CloseRow(screen, inp);
                inp->sel = 0x107;
                break;
            case 2:
                DualAiMenu_StepBack1(screen, inp);
                break;
            case 3:
                DualAiMenu_StepBack2(screen, inp);
                break;
            case 4:
                DualAiMenu_StepBack3(screen, inp);
                break;
            }
        } else if (inp->f13 != -1) {
            screen->next = inp->f13;
            screen->state = 1;
        } else {
            input = Frontend_ReadMenuInput();
            if (screen->bAuto == 0 || (input & 0x1000)) {
                now = D_800AAAE0;
                if (now == 1) {
                    D_800AAAE4 = 0;
                } else {
                    DualAiMenu_Apply(screen, inp, now);
                    D_800AAAE4 = 1;
                }
                Snd_Play(0xBB, 0xF);
            } else if (input & 0x4000) {
                now = D_800AAAE0;
                if (now != 1) {
                    DualAiMenu_Apply(screen, inp, now);
                }
                if (inp->sel == 0x107) {
                    D_800AAAE4 = screen->obj->f36 + 2;
                } else {
                    D_800AAAE4 = 0;
                }
                Snd_Play(0xD5, 0xF);
            } else if (input & 0x10) {
                if (D_800AAAE0 == 1) {
                    inp->sel ^= 1;
                    if (inp->sel == 0x106) {
                        screen->obj->f34 = 0;
                    } else {
                        screen->obj->f34 = 1;
                    }
                } else {
                    DualAiMenu_MoveCursor(screen, inp, -1);
                }
            } else if (input & 0x40) {
                if (D_800AAAE0 == 1) {
                    inp->sel ^= 1;
                    if (inp->sel == 0x106) {
                        screen->obj->f34 = 0;
                    } else {
                        screen->obj->f34 = 1;
                    }
                } else {
                    DualAiMenu_MoveCursor(screen, inp, 1);
                }
            } else if (input & 0x80) {
                if ((u32)(D_800AAAE0 - 2) < 3) {
                    D_800AAAE4 = D_800AAAE0 + 1;
                }
            } else if (input & 0x20) {
                if (D_800AAAE0 >= 4) {
                    D_800AAAE4 = D_800AAAE0 - 1;
                }
            }
        }
    }
}

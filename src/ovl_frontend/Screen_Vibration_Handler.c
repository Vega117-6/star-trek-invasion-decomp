#include "common.h"
/** Screen_Vibration_Handler @ 0x8007B298 (FRONTEND.OVL) [confirmed]
 * Handler of screen 5 (descriptor 0x80097A40): entries 0x9B/0x9C from options+7 (0x8005BD56), preview with
 * 0x8003812C, VibrationMenu_Apply/Close, returns to 2.
 */

typedef struct VibScreen {
    u8 pad0[0x7];
    s8 mode;
} VibScreen;

typedef struct VibMenu {
    u8 pad0[0x10];
    VibScreen *screen;
    volatile s32 state;
    s32 pad18;
    s32 next;
} VibMenu;

typedef struct VibData {
    u8 pad0[0x10];
    u16 selection;
    u8 busy;
    s8 result;
} VibData;

s32 Frontend_ReadMenuInput();
void Pad_SetVibrationForced(s32, s32, s32, s32);
void Snd_Play(s32, s32);
void VibrationMenu_Apply(void *, void *);
void VibrationMenu_Close(void *, void *);
extern u16 D_8005BD56;

void Screen_Vibration_Handler(VibMenu *menu, VibData *data, s32 arg2) {
    s32 input;
    s32 snd;

    if (arg2 == 0) {
        menu->screen->mode = D_8005BD56;
        if (menu->screen->mode == 1) {
            data->selection = 0x9B;
            goto force;
        }
        data->selection = 0x9C;
        return;
    }
    if (data->busy == 0) {
        s8 res = data->result;
        if (res != -1) {
            menu->next = res;
            menu->state = 1;
            return;
        }
        input = Frontend_ReadMenuInput();
        if (input & 0x1000) {
            VibrationMenu_Close(menu, data);
            data->result = 2;
            snd = 0xBB;
            goto play;
        }
        if (input & 0x4000) {
            VibrationMenu_Apply(menu, data);
            VibrationMenu_Close(menu, data);
            data->result = 2;
            snd = 0xD5;
play:
            Snd_Play(snd, 0xF);
            return;
        }
        if (input & 0x50) {
            data->selection ^= 7;
            Snd_Play(0xD5, 0xF);
            if ((s16)data->selection == 0x9B) {
force:
                Pad_SetVibrationForced(0, 0, 1, 0x20);
                Pad_SetVibrationForced(0, 1, 0xFF, 0x20);
                Pad_SetVibrationForced(1, 0, 1, 0x20);
                Pad_SetVibrationForced(1, 1, 0xFF, 0x20);
            }
        }
    }
}

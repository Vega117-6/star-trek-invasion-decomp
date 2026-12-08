#include "common.h"
/** Screen_Audio_Handler @ 0x8007A41C (FRONTEND.OVL) [confirmed]
 * Handler of screen 3 (descriptor 0x800978A4): music Cd_Cancel input (ctx+0x20) and AudioMenu_Open; then
 * AudioMenu_MoveCursor/AdjustVolume/Apply/Close, returns to 2.
 */

typedef struct AudioMenu {
    u8 pad0[0x14];
    volatile s32 requestFlag;
    u8 pad1[4];
    s32 selection;
    s32 cdHandle;
} AudioMenu;

typedef struct MenuInput {
    u8 pad0[0x12];
    u8 ready;
    s8 choice;
} MenuInput;

extern void Cd_Cancel(s32 handle);
extern void AudioMenu_Open(void *menu, void *input);
extern void AudioMenu_Close(void *menu, void *input);
extern void AudioMenu_Apply(void *menu, void *input);
extern void AudioMenu_MoveCursor(void *menu, void *input, s32 step);
extern void AudioMenu_AdjustVolume(void *menu, void *input, s32 step);
extern s32 Frontend_ReadMenuInput(void);
extern void Snd_Play(s32 soundId, s32 volume);

void Screen_Audio_Handler(AudioMenu *menu, MenuInput *input, s32 mode) {
    s32 buttons;
    s8 choice;

    if (mode == 0) {
        Cd_Cancel(menu->cdHandle);
        menu->cdHandle = 0;
        AudioMenu_Open(menu, input);
        return;
    }
    if (input->ready != 0) {
        return;
    }
    choice = input->choice;
    if (choice != -1) {
        menu->selection = (s32) choice;
        menu->requestFlag = 1;
        return;
    } else {
        buttons = Frontend_ReadMenuInput();
        if (buttons & 0x1000) {
            AudioMenu_Close(menu, input);
            input->choice = 2;
            Snd_Play(0xBB, 0xF);
            return;
        }
        if (buttons & 0x4000) {
            AudioMenu_Apply(menu, input);
            AudioMenu_Close(menu, input);
            input->choice = 2;
            Snd_Play(0xD5, 0xF);
            return;
        }
        if (buttons & 0x80) {
            AudioMenu_MoveCursor(menu, input, -1);
            Snd_Play(0xD5, 0xF);
            return;
        }
        if (buttons & 0x20) {
            AudioMenu_MoveCursor(menu, input, 1);
            Snd_Play(0xD5, 0xF);
            return;
        }
        if (buttons & 0x10) {
            AudioMenu_AdjustVolume(menu, input, -1);
            return;
        }
        if (buttons & 0x40) {
            AudioMenu_AdjustVolume(menu, input, 1);
        }
    }
}

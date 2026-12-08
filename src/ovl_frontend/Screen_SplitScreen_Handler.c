#include "common.h"
/** Screen_SplitScreen_Handler @ 0x80080094 (FRONTEND.OVL) [confirmed]
 * Handler of screen 15 (descriptor 0x80097DE8): entries 0xF5/0xF6 from option +0x1C, left/right toggles,
 * SplitScreenMenu_Apply/Close, returns to 2.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Frontend_ReadMenuInput(void);
void SplitScreenMenu_Apply(void *, void *);
void SplitScreenMenu_Close(void *, void *);
void Snd_Play(s32, s32);

void Screen_SplitScreen_Handler(void *arg0, void *arg1, s32 arg2) {
    s32 input;
    s8 sel;

    if (arg2 == 0) {
        if (FIELD(FIELD(arg0, void *, 0x10), s32, 0x1C) == 0) {
            FIELD(arg1, u16, 0x10) = 0xF5;
            return;
        }
        FIELD(arg1, u16, 0x10) = 0xF6;
        return;
    } else if (arg2 == 1) {
        if (FIELD(arg1, u8, 0x12) == 0) {
            sel = FIELD(arg1, s8, 0x13);
            if (sel != -1) {
                FIELD(arg0, s32, 0x1C) = sel;
                *(volatile s32 *)((u8 *)arg0 + 0x14) = arg2;
            } else {
                input = Frontend_ReadMenuInput();
                if ((FIELD(arg0, s32, 0x30) == 0) || (input & 0x1000)) {
                    SplitScreenMenu_Close(arg0, arg1);
                    FIELD(arg1, s8, 0x13) = 2;
                    Snd_Play(0xBB, 0xF);
                } else if (input & 0x4000) {
                    SplitScreenMenu_Apply(arg0, arg1);
                    SplitScreenMenu_Close(arg0, arg1);
                    FIELD(arg1, s8, 0x13) = 2;
                    Snd_Play(0xD5, 0xF);
                } else if (input & 0xA0) {
                    FIELD(arg1, u16, 0x10) = FIELD(arg1, u16, 0x10) ^ 3;
                    Snd_Play(0xD5, 0xF);
                }
            }
        }
    }
}

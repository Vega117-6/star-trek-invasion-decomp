/** Screen_YesNoPrompt_Handler @ 0x8008A068 (FRONTEND.OVL) [confirmed]
 * Handler of the SELECT LANGUAGE screen (0x8009816C). Widgets 501 and 502 use sprites 280 and 281. In NTSC-U
 * widgets 499 and 500 use the YES/NO crops of sprite 35 assigned by Frontend_LoadSprites. Up and down alternate
 * the choice; X or Triangle update option +0 and open screen 0.
 */
#include "common.h"

extern s32 Frontend_ReadMenuInput(void);
extern void Snd_Play(s32, s32);
extern void YesNoPrompt_Apply(void *, void *);

void Screen_YesNoPrompt_Handler(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 input;
    if (arg2 == 0) {
        if (**(s32 **)(arg0 + 0x10) == 0) {
            *(u16 *)(arg1 + 0x10) = 0x1F3;
            return;
        }
        *(u16 *)(arg1 + 0x10) = 0x1F4;
        return;
    }
    if (arg2 == 1) {
        input = Frontend_ReadMenuInput();
        if (input & 0x5000) {
            YesNoPrompt_Apply(arg0, arg1);
            *(s32 *)(arg0 + 0x1C) = 0;
            *(volatile s32 *)(arg0 + 0x14) = arg2;
            Snd_Play(0xBB, 0xF);
            return;
        }
        if (input & 0x50) {
            *(u16 *)(arg1 + 0x10) ^= 7;
            Snd_Play(0xD5, 0xF);
        }
    }
}

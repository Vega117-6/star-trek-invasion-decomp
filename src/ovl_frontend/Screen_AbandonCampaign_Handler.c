#include "common.h"
/** Screen_AbandonCampaign_Handler @ 0x800862BC (FRONTEND.OVL) [confirmed]
 * Handler of screen 29 (descriptor 0x8009820C): entries 499/500, yes -> 0x8005BD5C = 0, Game_ResetSession and
 * screen 0; no or Triangle -> 26.
 */

extern s32 Frontend_ReadMenuInput(void);
extern void Snd_Play(s32, s32);
extern void Game_ResetSession(void);
extern s16 D_8005BD5A[];
extern s32 D_800ABF4C;

void Screen_AbandonCampaign_Handler(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 input;
    s32 next;

    if (arg2 == 0) {
        *(s16 *)(arg1 + 0x10) = 0x1F4;
    }
    if (arg2 == 1) {
        input = Frontend_ReadMenuInput();
        if (input & 0x1000) {
            next = 0x1A;
            *(s32 *)(arg0 + 0x1C) = next;
            *(volatile s32 *)(arg0 + 0x14) = arg2;
            Snd_Play(0xD5, 0xF);
            return;
        }
        if (input & 0x4000) {
            switch (*(s16 *)(arg1 + 0x10)) {
            case 0x1F3:
                D_8005BD5A[1] = 0;
                Game_ResetSession();
                D_800ABF4C = 0;
                next = 0;
                break;
            case 0x1F4:
                next = 0x1A;
                break;
            default:
                return;
            }
            *(s32 *)(arg0 + 0x1C) = next;
            *(volatile s32 *)(arg0 + 0x14) = 1;
            Snd_Play(0xD5, 0xF);
            return;
        }
        if (input & 0x50) {
            next = 0x1F3;
            if (*(s16 *)(arg1 + 0x10) == 0x1F3) {
                next = 0x1F4;
            }
            *(s16 *)(arg1 + 0x10) = next;
            Snd_Play(0xD5, 0xF);
        }
    }
}

#include "common.h"
/** Screen_DualPlayMenu_Handler @ 0x80077CE8 (FRONTEND.OVL) [confirmed]
 * Handler of screen 22 (descriptor 0x80097C7C): entry 0xA5 -> 25 (ship choice), 0xA6 -> 14 (settings), without a
 * second pad (ctx+0x30) or with Triangle -> 0.
 */

extern s32 Frontend_ReadMenuInput(void);
extern void Snd_Play(s32, s32);

void Screen_DualPlayMenu_Handler(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 input;
    if (arg2 == 1) {
        input = Frontend_ReadMenuInput();
        if (*(s32 *)(arg0 + 0x30) == 0 || (input & 0x1000)) {
            *(s32 *)(arg0 + 0x1C) = 0;
            *(volatile s32 *)(arg0 + 0x14) = arg2;
            Snd_Play(0xBB, 0xF);
            return;
        }
        if (input & 0x4000) {
            if (*(s16 *)(arg1 + 0x10) == 0xA6) {
                *(s32 *)(arg0 + 0x1C) = 0xE;
            } else {
                *(s32 *)(arg0 + 0x1C) = 0x19;
            }
            *(s32 *)(arg0 + 0x14) = 1;
            Snd_Play(0xD5, 0xF);
            return;
        }
        if (input & 0x50) {
            *(u16 *)(arg1 + 0x10) ^= 3;
            Snd_Play(0xD5, 0xF);
        }
    }
}

#include "common.h"
/** Screen_DualBlastUnits_Handler @ 0x8007FD30 (FRONTEND.OVL) [guessed]
 * Handler of the versus option +0x28 (DualBlastUnits_*: with 0 Mission_ActivateObject skips the ships of type
 * 0x14-0x16); name is a guess, on-screen label not seen. Aligned by the coordinator.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Frontend_ReadMenuInput(void);
void DualBlastUnits_Apply(void *, void *);
void DualBlastUnits_Close(void *, void *);
void Snd_Play(s32, s32);

void Screen_DualBlastUnits_Handler(void *arg0, void *arg1, s32 arg2) {
    s32 input;
    s8 sel;

    if (arg2 == 0) {
        if (FIELD(FIELD(arg0, void *, 0x10), s32, 0x28) == 1) {
            FIELD(arg1, u16, 0x10) = 0x114;
            return;
        }
        FIELD(arg1, u16, 0x10) = 0x115;
        return;
    }
    if (FIELD(arg1, u8, 0x12) == 0) {
        sel = FIELD(arg1, s8, 0x13);
        if (sel != -1) {
            FIELD(arg0, s32, 0x1C) = sel;
            *(volatile s32 *)((u8 *)arg0 + 0x14) = 1;
        } else {
            input = Frontend_ReadMenuInput();
            if ((FIELD(arg0, s32, 0x30) == 0) || (input & 0x1000)) {
                DualBlastUnits_Close(arg0, arg1);
                FIELD(arg1, s8, 0x13) = 0xE;
                Snd_Play(0xBB, 0xF);
            } else if (input & 0x4000) {
                DualBlastUnits_Apply(arg0, arg1);
                DualBlastUnits_Close(arg0, arg1);
                FIELD(arg1, s8, 0x13) = 0xE;
                Snd_Play(0xD5, 0xF);
            } else if (input & 0x50) {
                FIELD(arg1, u16, 0x10) = FIELD(arg1, u16, 0x10) ^ 1;
                Snd_Play(0xD5, 0xF);
            }
        }
    }
}

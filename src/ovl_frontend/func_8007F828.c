/** Screen_DualRounds_Handler @ 0x8007F828 (FRONTEND.OVL) [confirmed]
 * Handler of the versus round-count screen (option +0x24, see DualRounds_*; checked in Versus_EndRound). Aligned
 * by the coordinator to the frontend batch.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern u8 D_80093C6C[];

void Ai_RollAccelerate(void);
void DualRounds_AnimateIn(void *menu, void *item);
void DualRounds_Apply(void *menu, void *item);
void DualRounds_Close(void *menu, void *item);
s32 Frontend_ReadMenuInput(void);
s16 Menu_CycleItem(void *table, s16 value, s32 dir);
void Snd_Play(s32 sound, s32 volume);

void Screen_DualRounds_Handler(void *arg0, void *arg1, s32 arg2) {
    s32 input;
    s8 cur;

    if (arg2 == 0) {
        Ai_RollAccelerate();
        DualRounds_AnimateIn(arg0, arg1);
    } else if (FIELD(arg1, u8, 0x12) == 0) {
        cur = FIELD(arg1, s8, 0x13);
        if (cur != -1) {
            FIELD(arg0, s32, 0x1C) = cur;
            FIELD(arg0, volatile s32, 0x14) = 1;
        } else {
        input = Frontend_ReadMenuInput();
        if (FIELD(arg0, s32, 0x30) == 0 || (input & 0x1000)) {
            DualRounds_Close(arg0, arg1);
            FIELD(arg1, s8, 0x13) = 0xE;
            Snd_Play(0xBB, 0xF);
        } else if (input & 0x4000) {
            DualRounds_Apply(arg0, arg1);
            DualRounds_Close(arg0, arg1);
            FIELD(arg1, s8, 0x13) = 0xE;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x10) {
            FIELD(arg1, s16, 0x10) = Menu_CycleItem(D_80093C6C, FIELD(arg1, s16, 0x10), -1);
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x40) {
            FIELD(arg1, s16, 0x10) = Menu_CycleItem(D_80093C6C, FIELD(arg1, s16, 0x10), 1);
            Snd_Play(0xD5, 0xF);
        }
        }
    }
}

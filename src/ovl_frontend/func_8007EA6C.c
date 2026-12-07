/** Screen_Difficulty_Handler @ 0x8007EA6C (FRONTEND.OVL) [confirmed]
 * Handler of screen 9 (descriptor 0x80097B10): initial entry from 0x80093C02[options+4], Menu_CycleItem on
 * 0x80093C00, DifficultyMenu_Apply/Close, returns to 2.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern u16 D_80093C02[];
extern u8 D_80093C00[];

s32 Frontend_ReadMenuInput(void);
void DifficultyMenu_Apply(void *menu, void *item);
void DifficultyMenu_Close(void *menu, void *item);
u16 Menu_CycleItem(void *table, s16 value, s32 dir);
void Snd_Play(s32 sound, s32 volume);

void Screen_Difficulty_Handler(void *arg0, void *arg1, s32 arg2) {
    s32 input;
    s8 cur;

    if (arg2 == 0) {
        FIELD(arg1, u16, 0x10) = D_80093C02[FIELD(FIELD(arg0, void *, 0x10), s8, 4)];
    }
    if (arg2 == 1 && FIELD(arg1, u8, 0x12) == 0) {
        cur = FIELD(arg1, s8, 0x13);
        if (cur != -1) {
            FIELD(arg0, s32, 0x1C) = cur;
            FIELD(arg0, volatile s32, 0x14) = arg2;
            return;
        }
        input = Frontend_ReadMenuInput();
        if (input & 0x1000) {
            DifficultyMenu_Close(arg0, arg1);
            FIELD(arg1, s8, 0x13) = 2;
            Snd_Play(0xBB, 0xF);
        } else if (input & 0x4000) {
            DifficultyMenu_Apply(arg0, arg1);
            DifficultyMenu_Close(arg0, arg1);
            FIELD(arg1, s8, 0x13) = 2;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x10) {
            FIELD(arg1, u16, 0x10) = Menu_CycleItem(D_80093C00, FIELD(arg1, s16, 0x10), -1);
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x40) {
            FIELD(arg1, u16, 0x10) = Menu_CycleItem(D_80093C00, FIELD(arg1, s16, 0x10), 1);
            Snd_Play(0xD5, 0xF);
        }
    }
}

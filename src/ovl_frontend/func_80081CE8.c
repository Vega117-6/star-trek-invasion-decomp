/** Screen_DualArena_Handler @ 0x80081CE8 (FRONTEND.OVL) [confirmed]
 * Handler of screen 21 (descriptor 0x80098064): DualArenaMenu_AnimateIn, entry from 0x80093CAA[option +0x30],
 * Menu_CycleItem on 0x80093CA8, DualArenaMenu_Apply/Close, returns to 14.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern u16 D_80093CAA[];
extern u8 D_80093CA8[];

void DualArenaMenu_AnimateIn(void);
void DualArenaMenu_Apply(void *menu, void *item);
void DualArenaMenu_Close(void *menu, void *item);
s32 Frontend_ReadMenuInput(void);
u16 Menu_CycleItem(void *table, s16 value, s32 dir);
void Snd_Play(s32 sound, s32 volume);

void Screen_DualArena_Handler(void *arg0, void *arg1, s32 arg2) {
    s32 input;
    s8 cur;

    if (arg2 == 0) {
        DualArenaMenu_AnimateIn();
        FIELD(arg1, u16, 0x10) = D_80093CAA[FIELD(FIELD(arg0, void *, 0x10), s32, 0x30)];
        return;
    }
    if (FIELD(arg1, u8, 0x12) == 0) {
        cur = FIELD(arg1, s8, 0x13);
        if (cur != -1) {
            FIELD(arg0, s32, 0x1C) = cur;
            /* volatile store: the j delay slot stays empty */
            FIELD(arg0, volatile s32, 0x14) = 1;
            return;
        }
        input = Frontend_ReadMenuInput();
        if (FIELD(arg0, s32, 0x30) == 0 || (input & 0x1000)) {
            DualArenaMenu_Close(arg0, arg1);
            FIELD(arg1, s8, 0x13) = 0xE;
            Snd_Play(0xBB, 0xF);
        } else if (input & 0x4000) {
            DualArenaMenu_Apply(arg0, arg1);
            DualArenaMenu_Close(arg0, arg1);
            FIELD(arg1, s8, 0x13) = 0xE;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x10) {
            FIELD(arg1, u16, 0x10) = Menu_CycleItem(D_80093CA8, FIELD(arg1, s16, 0x10), -1);
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x40) {
            FIELD(arg1, u16, 0x10) = Menu_CycleItem(D_80093CA8, FIELD(arg1, s16, 0x10), 1);
            Snd_Play(0xD5, 0xF);
        }
    }
}

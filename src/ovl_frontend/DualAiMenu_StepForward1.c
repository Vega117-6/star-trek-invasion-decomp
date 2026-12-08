#include "common.h"
/** DualAiMenu_StepForward1 @ 0x80081414 (FRONTEND.OVL) [guessed]
 * RENAMED from StepAnimA: Screen_DualAi_Handler calls it forward to state 2 (state 0x800AAAE0), moves the frame
 * of the chosen row and widgets 0x10D-0x10F by 0x200000 (0x20 px); B/D/F are the reverse steps. What option
 * +0x36 (state-2, 0..2) counts remains a guess.
 */

#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))

extern s16 D_80093C94[];

void DualAiMenu_StepForward1(void *arg0, void *arg1) {
    s16 *p;
    s16 key;
    s16 idx;
    s32 halfPos;
    void *ent;
    void *obj;
    void *sub;

    void *sub2;
    void *ent2;
    void *ent3;
    s32 pos;

    key = FIELD(s16, arg1, 0x10);
    p = D_80093C94;
    while (*p++ != key) {
    }
    idx = *p;
    ent = (void *)((idx << 4) + (s32)FIELD(void *, arg0, 4));
    obj = FIELD(void *, ent, 0xC);
    halfPos = FIELD(s16, ent, 6);
    FIELD(u16, obj, 4) = FIELD(u16, obj, 4) | 1;
    sub = FIELD(void *, FIELD(void *, obj, 0x18), 0x10);
    FIELD(s32, sub, 4) = FIELD(s32, sub, 0) + 0xFFE00000;
    FIELD(u8, arg1, 0x12)++;
    obj = FIELD(void *, FIELD(void *, arg0, 4), 0x10DC);
    ent2 = FIELD(void *, obj, 0x10);
    FIELD(s32, ent2, 0x18) = 0;
    FIELD(s32, ent2, 4) = 0;
    FIELD(u8, arg1, 0x12)++;
    FIELD(s32, ent2, 0x20) = 0x200000;
    FIELD(s32, ent2, 0x38) = 0;
    FIELD(s32, ent2, 0x24) = 0x800000;
    FIELD(u8, arg1, 0x12)++;
    pos = halfPos << 16;
    sub2 = FIELD(void *, FIELD(void *, obj, 0x18), 0x10);
    FIELD(s32, sub2, 0x10) = pos;
    FIELD(s32, sub2, 0xC) = pos;
    ent3 = FIELD(void *, FIELD(void *, FIELD(void *, arg0, 4), 0x10EC), 0x18);
    ent3 = FIELD(void *, ent3, 0x10);
    FIELD(s32, ent3, 0x10) = pos;
    FIELD(s32, ent3, 0xC) = pos;
    ent3 = FIELD(void *, FIELD(void *, FIELD(void *, arg0, 4), 0x10FC), 0x18);
    ent3 = FIELD(void *, ent3, 0x10);
    FIELD(s32, ent3, 0x10) = pos;
    FIELD(s32, ent3, 0xC) = pos;
}

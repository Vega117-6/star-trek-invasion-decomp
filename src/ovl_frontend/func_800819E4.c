/** DualAiMenu_StepBack3 @ 0x800819E4 (FRONTEND.OVL) [guessed]
 * RENAMED from StepAnimF: reverse step of StepForward3 (state 4 going down, see the lookup in the closing
 * switch).
 */
#include "common.h"

#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))

extern s16 D_80093C94[];

void DualAiMenu_StepBack3(void *arg0, void *arg1) {
    void *obj;
    s16 *p;
    s16 key;
    void *ent;

    key = FIELD(s16, arg1, 0x10);
    p = D_80093C94;
    while (*p++ != key) {
    }
    obj = FIELD(void *, p[0] * 16 + (u8 *)FIELD(void *, arg0, 4), 0xC);
    FIELD(u16, obj, 4) = FIELD(u16, obj, 4) | 1;
    ent = FIELD(void *, FIELD(void *, obj, 0x18), 0x10);
    FIELD(s32, ent, 4) = FIELD(s32, ent, 0) + 0x200000;
    FIELD(u8, arg1, 0x12)++;
    ent = FIELD(void *, FIELD(void *, FIELD(void *, FIELD(void *, arg0, 4), 0x10DC), 0x18), 0x10);
    FIELD(s32, ent, 4) = FIELD(s32, ent, 0) + 0x200000;
    FIELD(u8, arg1, 0x12)++;
    obj = FIELD(void *, FIELD(void *, arg0, 4), 0x10EC);
    FIELD(s32, FIELD(void *, obj, 0x10), 0x24) = 0x800000;
    FIELD(u8, arg1, 0x12)++;
    ent = FIELD(void *, FIELD(void *, obj, 0x18), 0x10);
    FIELD(s32, ent, 4) = FIELD(s32, ent, 0) + 0x200000;
    FIELD(u8, arg1, 0x12)++;
    obj = FIELD(void *, FIELD(void *, arg0, 4), 0x10FC);
    ent = FIELD(void *, obj, 0x10);
    FIELD(s32, ent, 4) = FIELD(s16, obj, 0x1C) << 16;
    FIELD(u8, arg1, 0x12)++;
    FIELD(s32, ent, 0x24) = 0x200000;
    FIELD(u8, arg1, 0x12)++;
}

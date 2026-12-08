#include "common.h"
/** DualAiMenu_StepForward2 @ 0x80081620 (FRONTEND.OVL) [guessed]
 * RENAMED from StepAnimC: forward step of state 3 (frames +-0x200000 on widgets 0x10D-0x10F).
 */

#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))

extern s16 D_80093C94[];

void DualAiMenu_StepForward2(void *arg0, void *arg1) {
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
    obj = FIELD(void *, FIELD(void *, obj, 0x18), 0x10);
    FIELD(s32, obj, 4) = FIELD(s32, obj, 0) + 0xFFE00000;
    FIELD(u8, arg1, 0x12)++;
    obj = FIELD(void *, FIELD(void *, arg0, 4), 0x10DC);
    FIELD(s32, FIELD(void *, obj, 0x10), 0x24) = 0x200000;
    FIELD(u8, arg1, 0x12)++;
    obj = FIELD(void *, FIELD(void *, obj, 0x18), 0x10);
    FIELD(s32, obj, 4) = FIELD(s32, obj, 0) - 0x200000;
    FIELD(u8, arg1, 0x12)++;
    obj = FIELD(void *, FIELD(void *, arg0, 4), 0x10EC);
    ent = FIELD(void *, obj, 0x10);
    FIELD(s32, ent, 0x18) = 0;
    FIELD(s32, ent, 4) = 0;
    FIELD(u8, arg1, 0x12)++;
    FIELD(s32, ent, 0x38) = 0;
    FIELD(s32, ent, 0x20) = 0x200000;
    FIELD(s32, ent, 0x24) = 0x800000;
    FIELD(u8, arg1, 0x12)++;
}

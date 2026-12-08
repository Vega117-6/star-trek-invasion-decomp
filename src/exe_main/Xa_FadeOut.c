#include "common.h"
/** Xa_FadeOut @ 0x800414A4 (SLUS_009.24) [confirmed]
 * Read: on the current request in state 1 with type>1 sets callback +0xC (0x800415E0), step +7 and target +5=0;
 * returns 1 if applied.
 */

typedef struct XaFadeTask {
    u8 pad00[5];
    u8 field05;
    u8 pad06;
    s8 field07;
    u8 pad08[4];
    void (*update)(void);
} XaFadeTask;

typedef struct XaFadeState {
    u8 pad00[8];
    u8 unk08;
    volatile u8 mode;
    u8 pad0A[6];
    XaFadeTask *task;
} XaFadeState;

extern XaFadeState *D_80056C48;
extern void func_800415E0(void);

s32 Xa_FadeOut(s32 arg0) {
    XaFadeState *state;
    XaFadeTask *task;

    state = D_80056C48;
    if (state != 0 && (state->mode & 7) == 1 && state->unk08 >= 2) {
        task = state->task;
        task->update = func_800415E0;
        if ((u8)arg0 == 0) {
            arg0 = 1;
        }
        task->field07 = arg0;
        task->field05 = 0;
        return 1;
    }
    return 0;
}

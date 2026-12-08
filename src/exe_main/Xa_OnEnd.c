#include "common.h"
/** Xa_OnEnd @ 0x80041510 (SLUS_009.24) [confirmed]
 * Read: at track end: with flag 0x10 sends CdControl(9=Pause); with flag 0x40 moves to the next request (+4) and
 * Cd_StartNext. Called from Xa_DrvFinish.
 */

extern s32 D_80056C48;
extern s32 D_80056C74;
extern void *D_80056C78;

s32 CdControl(s32, s32, u8 *);
void Cd_SetResult(void *, u8);
void Cd_StartNext(void);

void Xa_OnEnd(u8 *arg0) {
    u8 sp10;
    void *temp;

    if (*(volatile u8 *)(arg0 + 9) & 8) {
        Cd_StartNext();
        return;
    }
    if (*(volatile u8 *)(arg0 + 9) & 0x40) {
        D_80056C48 = *(s32 *)(arg0 + 4);
        arg0[9] = 0;
        temp = D_80056C78;
        *(s32 *)(arg0 + 4) = 0;
        D_80056C78 = arg0;
        *(void **)((u8 *)temp + 4) = arg0;
        Cd_StartNext();
        return;
    }
    if (*(volatile u8 *)(arg0 + 9) & 0x10) {
        D_80056C74 = 3;
        if (CdControl(9, 0, &sp10) == 0) {
            Cd_SetResult(arg0, sp10);
        }
    }
}

/** Gfx_SubmitFrame @ 0x8003D6B0 (SLUS_009.24) [confirmed]
 * Fills the current entry of the double buffer 0x800697B0 (stride 0x1C; ot at +8, env +0xC, param +0x10),
 * toggles 0x800697A4, sets bit 0 of 0x80069790 (waits if 0x8006978C==0) and returns VSync(1) minus the count
 * saved in +2.
 */
#include "common.h"

extern s32 VSync(s32);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern s32 D_8006978C;
extern s32 D_80069790;
extern s32 D_800697A4[];
extern void *D_800697AC;

s32 Gfx_SubmitFrame(s32 arg0, s32 arg1, s32 arg2) {
    u8 *entry;
    s32 vsyncTime;
    u16 entryTime;
    s32 result;

    entry = (u8 *)D_800697A4 + 0xC + D_800697A4[0] * 0x1C;
    vsyncTime = VSync(1);
    *(s32 *)(entry + 0x10) = arg2;
    *(s32 *)(entry + 0x8) = arg0;
    *(s32 *)(entry + 0xC) = arg1;
    entryTime = *(u16 *)(entry + 0x2);
    result = vsyncTime - entryTime;
    D_800697A4[0] ^= 1;
    if (D_8006978C == 0) {
        while (*(volatile s32 *)((u8 *)D_800697A4 - 0x14) & 1) {
        }
        D_800697AC = entry;
        EnterCriticalSection();
        D_80069790 |= 1;
        ExitCriticalSection();
    } else {
        D_800697AC = entry;
        D_80069790 |= 1;
    }
    return result;
}

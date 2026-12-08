#include "common.h"
/** Gfx_SetSyncMode @ 0x8003D8D8 (SLUS_009.24) [confirmed]
 * Gfx_WaitIdle, then 0x80069788 = Gfx_VSyncTickDefault if param==0, otherwise Gfx_VSyncTickCallback; zeroes
 * 0x80069798 and saves the mode in 0x8006978C. Called from LoadScreen_Start and LoadScreen_Stop.
 */

extern void *D_80069788;
extern s32 D_8006978C;
extern s32 D_80069798;
extern void Gfx_VSyncTickCallback(void);
extern void Gfx_VSyncTickDefault(void);
extern void Gfx_WaitIdle(void);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);

void Gfx_SetSyncMode(s32 mode) {
    Gfx_WaitIdle();
    EnterCriticalSection();
    if (mode == 0) {
        D_80069788 = Gfx_VSyncTickDefault;
    } else {
        D_80069788 = Gfx_VSyncTickCallback;
    }
    D_8006978C = mode;
    D_80069798 = 0;
    ExitCriticalSection();
}

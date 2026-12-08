#include "common.h"
/** Gfx_WaitIdle @ 0x8003DA4C (SLUS_009.24) [confirmed]
 * Like Gfx_WaitPending but waits for state 2 (idle) of 0x80069790, with timeout and ResetGraph(1). Called from
 * Gfx_SetSyncMode, Tim_Upload, Gfx_ClearAllVram and the frontend.
 */

s32 EnterCriticalSection(void);
s32 ExitCriticalSection(void);
s32 ResetGraph(s32);
s32 VSync(s32);
s32 Gfx_DrawSyncHandler(void);

typedef struct GfxSlot {
    u16 time;
    u16 sync;
    u8 pad[0x18];
} GfxSlot;

extern s32 D_80069790[];
extern s32 D_80069794;
extern s32 D_800697A0;
extern s32 D_800697A4[];
extern GfxSlot D_800697B0[];

u16 Gfx_WaitIdle(void) {
    s32 *status;
    s32 limit;

    if (D_80069790[0] != 2) {
        status = &D_80069790[1];
        limit = D_80069794 + D_800697A0 * 5 + 1;
        do {
            if (status[0] >= limit) {
                EnterCriticalSection();
                Gfx_DrawSyncHandler();
                ExitCriticalSection();
                ResetGraph(1);
            }
        } while (status[-1] != 2);
    }
    D_800697B0[D_800697A4[0]].sync = VSync(1);
    return D_800697B0[D_800697A4[0]].time;
}

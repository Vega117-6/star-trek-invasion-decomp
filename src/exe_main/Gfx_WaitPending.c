#include "common.h"
/** Gfx_WaitPending @ 0x8003D948 (SLUS_009.24) [confirmed]
 * Loops while state 0x80069790 is 5 (DrawOTag in progress), calling Gfx_DrawSyncHandler and ResetGraph(1) on
 * timeout (5 vsyncs from 0x800697a0); then registers VSync(1). Called from Gfx_EndFrame and
 * Gfx_SubmitSceneFrame.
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

u16 Gfx_WaitPending(void) {
    s32 *status;
    s32 limit;

    if (D_80069790[0] == 5) {
        status = &D_80069790[1];
        limit = D_80069794 + D_800697A0 * 5 + 1;
        do {
            if (status[0] >= limit) {
                EnterCriticalSection();
                Gfx_DrawSyncHandler();
                ExitCriticalSection();
                ResetGraph(1);
            }
        } while (status[-1] == 5);
    }
    D_800697B0[D_800697A4[0]].sync = VSync(1);
    return D_800697B0[D_800697A4[0]].time;
}

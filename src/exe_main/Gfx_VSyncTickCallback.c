/** Gfx_VSyncTickCallback @ 0x8003DD4C (SLUS_009.24) [confirmed]
 * Vsync handler, mode 1 (Gfx_SetSyncMode): decrements +0x14 and on expiry forces ResetGraph(1), state +8=2,
 * VSync(1) in record +0x20; calls function +4, then Gfx_ApplyFrameEnv and Snd_ServiceUpdates.
 */
#include "common.h"

typedef struct VSyncTimer {
    u16 lastCount;          /* 0x00 */
    u8 pad02[0x14 - 0x02];
    s32 field14;            /* 0x14 */
    s32 field18;            /* 0x18 */
} VSyncTimer;

typedef struct VSyncCtx {
    s32 unk00;
    void (*callback)(void); /* 0x04 */
    volatile s32 state;           /* 0x08 */
    s32 unk0C;
    volatile s32 vsyncCount; /* 0x10 */
    volatile s32 countdown;  /* 0x14 */
    s32 unk18;
    s32 unk1C;
    VSyncTimer *timer;      /* 0x20 */
} VSyncCtx;

extern void ResetGraph(s32 mode);
extern s32 VSync(s32 mode);
extern void Gfx_ApplyFrameEnv(void *ctx);
extern void Snd_ServiceUpdates();

void Gfx_VSyncTickCallback(VSyncCtx *ctx) {
    VSyncTimer *timer;

    ctx->countdown--;
    if (ctx->countdown <= 0) {
        if (ctx->state != 2) {
            ResetGraph(1);
            ctx->state = 2;
            timer = ctx->timer;
            ctx->vsyncCount++;
            timer->lastCount = VSync(1) - timer->lastCount;
            timer->field14 = 0;
            timer->field18 = 0;
        }
        ctx->callback();
        ctx->countdown = 1;
        Gfx_ApplyFrameEnv(ctx);
        Snd_ServiceUpdates();
    }
}

#include "common.h"
/** Gfx_VSyncTickDefault @ 0x8003DE18 (SLUS_009.24) [confirmed]
 * Default vsync handler: decrements +0x14; if state +8==3 (frame ready) reloads +0x18, Gfx_ApplyFrameEnv and
 * Snd_ServiceUpdates; otherwise counts lost vsyncs in +0x10.
 */

typedef struct VSyncCtxDefault {
    s32 unk00;
    s32 unk04;
    volatile s32 state;            /* 0x08 */
    s32 unk0C;
    volatile s32 vsyncCount; /* 0x10 */
    volatile s32 countdown;  /* 0x14 */
    s32 reload;             /* 0x18 */
} VSyncCtxDefault;
extern void Gfx_ApplyFrameEnv(void *ctx);
extern void Snd_ServiceUpdates();

void Gfx_VSyncTickDefault(VSyncCtxDefault *ctx) {
    ctx->countdown--;
    if (ctx->countdown <= 0) {
        if (ctx->state != 3) {
            if (ctx->countdown == 0) {
                ctx->vsyncCount++;
            } else {
                ctx->countdown = 0;
            }
        } else {
            if (ctx->countdown == 0) {
                ctx->vsyncCount = 0;
            }
            ctx->countdown = ctx->reload;
            Gfx_ApplyFrameEnv(ctx);
            Snd_ServiceUpdates();
        }
    }
}

#include "common.h"
/** Gfx_ApplyFrameEnv @ 0x8003DECC (SLUS_009.24) [confirmed]
 * Takes the frame record +0x24: PutDispEnv (record+8) and SetDispMask (0 if -1), then PutDrawEnv (record+0xC)
 * and writes the command 0x5143120/0x5143100 to the queue; state +8 = 4 or 2. Called only from the two vsync
 * ticks.
 */

typedef struct FrameEnv {
    s16 vsyncResult;
    u8 pad02[2];
    s32 control;
    s32 dispId;
    void *drawEnv;
    s32 flagA;
    void *overlay;
    s32 flagB;
} FrameEnv;

typedef struct FrameOverlay {
    u8 pad00[0x14];
    s32 hidden;
} FrameOverlay;

typedef struct FrameState {
    u8 pad00[8];
    s32 state;
    u8 pad0C[0x20 - 0x0C];
    FrameEnv *current;
    FrameEnv *env;
} FrameState;

s32 PutDispEnv(s32);
s32 PutDrawEnv(s32);
s32 SetDispMask(s32);
s16 VSync(s32);

void Gfx_ApplyFrameEnv(FrameState *state) {
    FrameEnv *env;
    FrameOverlay *overlay;
    s32 dispId;
    s32 mask;
    s32 control;

    env = state->env;
    state->state = 0;
    state->current = env;
    dispId = env->dispId;
    if (dispId == -1) {
        dispId = 0;
        goto setMask;
    }
    if (dispId == 0) {
        goto skipMask;
    }
    PutDispEnv(dispId);
    dispId = 1;
setMask:
    SetDispMask(dispId);
skipMask:
    if (env->drawEnv != 0) {
        state->state = 4;
        env->control = 0x05143120;
        if (env->flagB == 0) {
            env->control = 0x05143100;
        }
        if (env->flagA == 0) {
            env->control = env->control & 0xFF0FF0FF;
        }
        overlay = env->overlay;
        if (overlay == 0) {
            env->control &= 0xFF000FFF;
        } else if (overlay->hidden == 0) {
            env->control &= -0xF01;
        } else {
            env->control &= 0xFF0FFFFF;
        }
        env->vsyncResult = VSync(1);
        PutDrawEnv((s32) env->drawEnv);
        return;
    }
    state->state = 2;
    env->vsyncResult = 0;
    env->control = 0;
    env->overlay = 0;
    env->flagB = 0;
}

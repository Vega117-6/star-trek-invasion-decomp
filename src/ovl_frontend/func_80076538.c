#include "common.h"
/** Frontend_SwapDrawEnv @ 0x80076538 (FRONTEND.OVL) [confirmed]
 * Read: toggles ctx+0x4C (double buffer), SetDefDrawEnv 512x512 with isbg=1 and black background,
 * Gfx_SubmitFrame and Gfx_WaitIdle; called from Frontend_Main.
 */

extern s32 D_800569B0;

void SetDefDrawEnv(void *, s32, s32, s32, s32);
void Gfx_SubmitFrame(s32, void *, s32);
void Gfx_WaitIdle(void);

void Frontend_SwapDrawEnv(u8 *arg0) {
    s32 idx;
    u8 *env;
    s32 flag;

    idx = *(s32 *)(arg0 + 0x4C) ^ 1;
    *(s32 *)(arg0 + 0x4C) = idx;
    arg0 = arg0 + idx * 4;
    env = *(u8 **)(arg0 + 0x3C);
    SetDefDrawEnv(env, 0, 0, 0x200, 0x200);
    flag = D_800569B0;
    env[0x18] = 1;
    env[0x19] = 0;
    env[0x1A] = 0;
    env[0x1B] = 0;
    env[0x16] = (u8) flag;
    Gfx_SubmitFrame(-1, env, 0);
    Gfx_WaitIdle();
}

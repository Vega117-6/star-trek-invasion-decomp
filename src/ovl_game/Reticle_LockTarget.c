#include "common.h"
/** Reticle_LockTarget @ 0x800F4B74 (GAME.OVL) [confirmed]
 * Called only from Reticle_SelectNextTarget: +0x18=target, timers +0x28/+0x2C/+0x30=8/10/12, +0x64=1,
 * +0x1C=DAT_800569BC (frame), Snd_Play(0,0xF) and event 0x12 with Mission_PostShipEvent.
 */

extern s32 g_FrameCounter;
extern void *g_CurrentCamera;
s32 Snd_Play(s32, s32, s32);
s32 Mission_PostShipEvent(s32, s32, s32, s32, s32);

void Reticle_LockTarget(void *arg0, void **arg1) {
    u8 *r;
    s32 frame;
    void *cam;
    void *camTarget;

    r = arg0;
    frame = g_FrameCounter;
    *(s32 *)(r + 0x28) = 8;
    *(s32 *)(r + 0x2C) = 0xA;
    *(s32 *)(r + 0x30) = 0xC;
    *(void ***)(r + 0x18) = arg1;
    *(s8 *)(r + 0x64) = 1;
    *(s32 *)(r + 0x1C) = frame;
    Snd_Play(0, 0xF, frame);
    cam = g_CurrentCamera;
    camTarget = *(void **)((u8 *)cam + 4);
    Mission_PostShipEvent(*(s32 *)((u8 *)*arg1 + 0x50), 0x12, *(s32 *)((u8 *)*(void **)camTarget + 0x50), 1, 0);
}

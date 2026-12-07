/** Collision_PlayBumpFeedback @ 0x800C6390 (GAME.OVL) [confirmed]
 * Snd_PlayAtPosition id 0x86 at most every 10 frames (80116EEC) and Cam_StartShake(3,10); callers
 * Asteroid_CollideShip and Collision_ResolveShipImpact 800B94C0, so not only asteroids.
 */
#include "common.h"

void Cam_StartShake(s32, s32);
void Snd_PlayAtPosition(void *, s32);
extern s32 g_FrameCounter;
extern s32 D_80116EEC;
void Collision_PlayBumpFeedback(void *pos) {
    if ((u32)(g_FrameCounter - D_80116EEC) >= 11) {
        Snd_PlayAtPosition(pos, 0x86);
        D_80116EEC = g_FrameCounter;
    }
    Cam_StartShake(3, 10);
}

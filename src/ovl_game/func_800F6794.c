/** Reticle_ReleaseTarget @ 0x800F6794 (GAME.OVL) [confirmed]
 * If target +0x18 is OFF screen (Cam_ProjectObjectToScreen=0) saves its clamped position in +0x7C/+0x7E (from
 * which the markers return), then zeroes +0x18.
 */
#include "common.h"

typedef struct { u8 b[4]; } Bytes4;

extern s32 Cam_ProjectObjectToScreen(s32, void *);

void Reticle_ReleaseTarget(u8 *arg0) {
    Bytes4 tmp;
    s32 target;

    target = *(s32 *)(arg0 + 0x18);
    if (target != 0 && Cam_ProjectObjectToScreen(target, &tmp) == 0) {
        *(Bytes4 *)(arg0 + 0x7C) = tmp;
    }
    *(s32 *)(arg0 + 0x18) = 0;
}

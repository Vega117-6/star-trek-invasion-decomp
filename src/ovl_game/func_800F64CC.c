/** Reticle_IsTargetInRange @ 0x800F64CC (GAME.OVL) [confirmed]
 * Returns 1 if the target is on screen (Cam_ProjectObjectToScreen, skipped with flag 0x100000 and +0xA alive),
 * 8011FC98==0, param_1+0xC!=1 and distance ctx+0x4C <= 68000 (0x20F58 with obj flag 0x100000); called from
 * Player_UpdateTargeting and Reticle_DrawCrosshair.
 */
#include "common.h"

/* The reticle target is in range: distance 0x109A0 (or 0x20F58 if the target has flag 0x100000). */
typedef struct Target {
    u8 pad[0xFC];
    s32 flags;
} Target;

typedef struct Reticle {
    u8 pad[0x18];
    Target *target;
    u8 pad2[0x4C - 0x1C];
    s32 distance;
} Reticle;

typedef struct Owner {
    u8 pad[0xC];
    s16 mode;
} Owner;

extern s32 Cam_ProjectObjectToScreen(void *, s32 *);
extern s16 D_80058DCC;
extern u8 D_8011FC98;

s32 Reticle_IsTargetInRange(Owner *owner, Reticle *ret) {
    s32 range;
    s32 result;
    s32 screen[2];

    range = 0x109A0;
    if (ret->target != NULL && (ret->target->flags & 0x100000)) {
        range = 0x20F58;
    }
    result = 0;
    if (!((ret->target->flags & 0x100000) && *((u8 *)ret->target + D_80058DCC + 0xA) != 0)) {
        if (Cam_ProjectObjectToScreen(ret->target, screen) == 0) {
            goto done;
        }
    }
    if (D_8011FC98 == 0) {
        if (owner->mode != 1) {
            if (range >= ret->distance) {
                result = 1;
            }
        }
    }
done:
    return result;
}

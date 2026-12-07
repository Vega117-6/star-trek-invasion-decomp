/** Ai_GetRollToTarget @ 0x80085214 (GAME.OVL) [confirmed]
 * Brings the ship's -up vector into the target's matrix space (ApplyTransposeMatrixLV on param_2+0x10C),
 * ratan2(x,y) normalized to +-0x800 with sign from x. Caller Ai_InitFaceTargetManeuver.
 */
#include "common.h"

typedef struct RollActor {
    u8 pad0[0x10E];
    s16 vx;
    u8 pad1[0x114 - 0x110];
    s16 vy;
    u8 pad2[0x11A - 0x116];
    s16 vz;
} RollActor;

extern s32 ApplyTransposeMatrixLV(void *matrix, s32 *src, s32 *dst);
extern s32 ratan2(s32 y, s32 x);

s32 Ai_GetRollToTarget(RollActor *actor, void *camera) {
    s32 vec[3];
    s32 angle;
    s32 wrapped;

    vec[0] = -actor->vx;
    vec[1] = -actor->vy;
    vec[2] = -actor->vz;
    ApplyTransposeMatrixLV((u8 *) camera + 0x10C, vec, vec);
    angle = ratan2(vec[0], vec[1]);
    wrapped = 0x800 - __builtin_abs(angle);
    if (wrapped >= 0x800) {
        wrapped -= 0x1000;
    }
    if (wrapped < -0x800) {
        wrapped += 0x1000;
    }
    if (vec[0] < 0) {
        return -wrapped;
    }
    return wrapped;
}

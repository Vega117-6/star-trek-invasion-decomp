/** Ai_ComputePathTurnRates @ 0x800815E4 (GAME.OVL) [confirmed]
 * Called only by Ai_FollowPath: for non-capital ships simulates turns with Ai_TurnAxis toward the point until
 * the distance drops below 0x5DC, reducing obj+0x54+0x24/0x26 by 9/8 up to 31 times; for capitals
 * (obj+0xFC&0x100000) computes angular steps obj+0x54+0x48/0x4C from bearings toward obj+0x54+0x38 and +0x28.
 */
#include "common.h"

#define FLD(t, p, o) (*(t *)((u8 *)(p) + (o)))

typedef struct { u8 pad[0x2C]; s32 speed; u8 pad30[4]; s32 yawRate; s32 pitchRate; u8 pad3C[0x14]; s32 up; } ShipInfo;
typedef struct { ShipInfo *ship; } AiHead;
extern s32 g_BearingDistance;
extern s32 g_BearingYaw[];
extern s32 g_BearingPitch;

extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void Math_LookAtWithShipUp(s16 *out, void *target, void *pos, s32 up);
extern void Ai_ComputeBearing(void *ai, void *a, s32 b);
extern void Ai_TurnAxis(void *ai, s32 *axis, s32 *rate, s32 *tmp, void *p5, void *p6);

void Ai_ComputePathTurnRates(void *ai, u8 *out, void *target, u8 *src) {
    s16 mat[16];
    s32 vec[3];
    s32 pitchAxis;
    s32 axisTmp;
    s32 yawAxis;
    s32 scale;
    s32 n;
    s32 limit;
    s32 step;
    s32 *rates;
    s32 *tmp;
    u16 i;
    s32 r;
    s32 d2;
    u16 t;
    u16 ds;

    scale = FLD(s32, FLD(u8 *, ai, 0), 0x2C) >> 8;
    if (scale == 0) {
        return;
    }
    (void)&yawAxis;
    tmp = &axisTmp;
    if (FLD(s32, ai, 0xFC) & 0x100000) {
        vec[0] = FLD(s16, ai, 0x110) * scale;
        vec[1] = FLD(s16, ai, 0x116) * scale;
        vec[2] = FLD(s16, ai, 0x11C) * scale;
        limit = Math_ApproxDistance3(vec[0], vec[1], vec[2]);
        Math_LookAtWithShipUp(mat, target, (u8 *)ai + 0x14, FLD(s32, FLD(u8 *, ai, 0), 0x50));
        vec[0] = mat[2] * scale;
        vec[1] = mat[5] * scale;
        vec[2] = mat[8] * scale;
        d2 = Math_ApproxDistance3(vec[0], vec[1], vec[2]);
        Ai_ComputeBearing(ai, out + 0x38, 0);
        scale = (limit + d2) >> 13;
        if (scale == 0) scale = 1;
        ds = (g_BearingDistance - 0x5DC) / scale;
        if (ds == 0) ds = 1;
        Ai_ComputeBearing(ai, out + 0x28, 0);
        FLD(s32, out, 0x48) = __builtin_abs((g_BearingYaw[0] << 8) / ds);
        r = (g_BearingPitch << 8) / ds;
        FLD(s32, out, 0x50) = 0;
        FLD(s32, out, 0x54) = 0;
        FLD(s32, out, 0x4C) = __builtin_abs(r);
        return;
    }
    FLD(u16, out, 0x24) = FLD(u16, src, 0x18);
    t = FLD(u16, src, 0x1A);
    do { i = 0; rates = g_BearingYaw; } while (0);
    FLD(u16, out, 0x26) = t;
    do {
        Ai_ComputeBearing(ai, target, 0);
        limit = g_BearingDistance;
        yawAxis = ((AiHead *)ai)->ship->yawRate;
        pitchAxis = ((AiHead *)ai)->ship->pitchRate;
        step = (limit - 0x5DC) >> 2;
        while (limit >= 0x5DD) {
            Ai_TurnAxis(ai, &yawAxis, &rates[0], tmp, src, out);
            Ai_TurnAxis(ai, &pitchAxis, &rates[1], tmp, src, out);
            if (rates[0] == 0 && rates[1] == 0) {
                return;
            }
            limit -= step;
        }
        FLD(s16, out, 0x24) = (FLD(s16, out, 0x24) * 9) >> 3;
        FLD(s16, out, 0x26) = (FLD(s16, out, 0x26) * 9) >> 3;
    } while (i++ != 30);
}

/** Math_LookAtWithShipUp @ 0x80085B84 (GAME.OVL) [confirmed]
 * Direction = Vec3_Sub(param_2,param_3), up = negated Y column (+0x10e/+0x114/+0x11a) of the object in
 * param_4+0x1c, Math_LookAtMatrix toward param_1; sole caller Ai_ComputePathTurnRates.
 */
#include "common.h"

extern void Math_LookAtMatrix(void *eye, s32 *target, s32 up);
extern void Vec3_Sub(void *out, s32 arg1, s32 arg2, void *arg3);

void Math_LookAtWithShipUp(s32 arg0, s32 arg1, s32 arg2, void *arg3) {
    s32 diff[3];
    s32 dir[3];
    u8 *ship;

    Vec3_Sub(diff, arg1, arg2, arg3);
    ship = *(u8 **)((u8 *)arg3 + 0x1C);
    dir[0] = -*(s16 *)(ship + 0x10E);
    dir[1] = -*(s16 *)(ship + 0x114);
    dir[2] = -*(s16 *)(ship + 0x11A);
    Math_LookAtMatrix(diff, dir, arg0);
}

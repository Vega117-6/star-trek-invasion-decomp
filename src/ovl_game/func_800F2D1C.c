/** Hud_StepValueFade @ 0x800F2D1C (GAME.OVL) [confirmed]
 * If flag==0 moves *param_2 by (param_4-param_3)>>4 toward param_4, when reached sets it to param_4, flag=1 and
 * returns 1; with flag==1 moves back toward param_3 and resets the flag: ping-pong between two extremes; callers
 * Hud_StepColorFade, Hud_Draw, Reticle_DrawCrosshair.
 */
#include "common.h"

s32 Hud_StepValueFade(u8 *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 temp;
    u8 notReached;

    if (*arg0 != 0) {
        temp = *arg1 + ((arg2 - arg3) >> 4);
        *arg1 = temp;
        if (arg3 >= arg2) {
            notReached = (arg2 < temp) ^ 1;
        } else {
            notReached = (temp < arg2) ^ 1;
        }
        if (notReached == 0) {
            if (*arg1 >= 0) {
                return 0;
            }
        }
        *arg1 = arg2;
        *arg0 = 0;
        return 1;
    }
    temp = *arg1 + ((arg3 - arg2) >> 4);
    *arg1 = temp;
    if (arg3 >= arg2) {
        notReached = (temp < arg3) ^ 1;
    } else {
        notReached = (arg3 < temp) ^ 1;
    }
    if (notReached == 0) {
        if (*arg1 >= 0) {
            return 0;
        }
    }
    *arg1 = arg3;
    *arg0 = 1;
    return 1;
}

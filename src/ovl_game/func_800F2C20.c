/** Hud_StepColorFade @ 0x800F2C20 (GAME.OVL) [confirmed]
 * Applies Hud_StepValueFade to the R channel and, with a copy of the flag, to G and B between start color
 * param_5..7 and end color param_8..10; when R ends it copies the reached endpoint and returns 1; callers
 * Hud_Draw, Hud_DrawWeapons, Hud_DrawWeaponSelectList, Hud_DrawShipDamage, Reticle_DrawCrosshair.
 */
#include "common.h"

s32 Hud_StepValueFade(u8 *flag, s32 *value, s32 target, s32 start);

s32 Hud_StepColorFade(u8 *flag, s32 *value, s32 *valueA, s32 *valueB, s32 target, s32 targetA, s32 targetB,
                      s32 start, s32 startA, s32 startB) {
    u8 copy;

    if (Hud_StepValueFade(flag, value, target, start) != 0) {
        if (*value == target) {
            *valueA = targetA;
            *valueB = targetB;
        } else {
            *valueA = startA;
            *valueB = startB;
        }
        return 1;
    }
    copy = *flag;
    Hud_StepValueFade(&copy, valueA, targetA, startA);
    copy = *flag;
    Hud_StepValueFade(&copy, valueB, targetB, startB);
    return 0;
}

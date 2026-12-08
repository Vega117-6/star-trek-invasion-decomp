#include "common.h"
/** Fx_TrySpawnHitDebris @ 0x8010E768 (GAME.OVL) [confirmed]
 * Param (ship, pos*, ?, weapon). Sole caller Ship_ApplyDamage (0x800BB148, race branch 3 = local_58 == 3 with
 * 0x8011E164 == 0, after Borg_TryAdaptToWeapon). If Borg_IsAdaptedToWeapon(|weapon|) == 0: calls
 * Fx_SpawnHitDebris, but for weapons 1 and 3 only if more than 8 frames have passed since 0x8012117C (then
 * 0x8012117C = DAT_800569BC); if adapted calls the empty stub Fx_EmptyHitDebrisHook. Returns the result of
 * Borg_IsAdaptedToWeapon (!= 0 = adapted, in which case the caller zeroes param_5), 0 in other cases.
 */

s32 Borg_IsAdaptedToWeapon(s32);
s32 Fx_EmptyHitDebrisHook(s32, s32, s32);
s32 Fx_SpawnHitDebris(s32, s32, s32);
extern s32 D_8012117C;
extern s32 g_FrameCounter;

s32 Fx_TrySpawnHitDebris(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 result;
    result = Borg_IsAdaptedToWeapon(__builtin_abs(arg3));
    if (result != 0) {
        Fx_EmptyHitDebrisHook(arg0, arg1, arg2);
    } else {
        if (arg3 == 3) goto check;
        if (arg3 == 1) {
check:
            if ((g_FrameCounter - D_8012117C) < 9) return 0;
        }
        Fx_SpawnHitDebris(arg0, arg1, arg2);
        D_8012117C = g_FrameCounter;
    }
    return result;
}

#include "common.h"
/** Borg_IsAdaptedToWeapon @ 0x8009D360 (GAME.OVL) [confirmed]
 * True if the weapon's short |n| (<0x20) in 80058dc4 is 2; only caller Fx_TrySpawnHitDebris 8010e768;
 * Borg_InitAdaptation 8009d0a8 allocates 0x80 bytes and sets 9 slots to 3 (immune to adaptation).
 */

extern s16 *D_80058DC4;
s32 Borg_IsAdaptedToWeapon(s32 id) {
    s32 v = __builtin_abs(id);
    if ((u16)v < 0x20) {
        return D_80058DC4[(s16)v] == 2;
    }
    return 0;
}

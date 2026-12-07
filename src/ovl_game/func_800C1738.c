/** Ai_FireRandomSecondary @ 0x800C1738 (GAME.OVL) [confirmed]
 * Renamed (formerly StartRandomClassAction, a vague name): picks a random index in the type's secondary list
 * (8011D8B0 + type*0xC, count at +2) and fires with Ai_FireWeapon(param_3 = 0 = secondary list). Callers
 * Ai_FireBeamAtTarget and Ai_UpdateScriptedFireObject (mode 3).
 */
#include "common.h"

extern u8 *D_8011D8B0;
extern s32 D_8005695C;

s32 Ai_FireWeapon(void **, void *, s32, s32, s32);

void Ai_FireRandomSecondary(void **arg0) {
    u8 *entry;
    s32 seed;
    s32 divisor;

    entry = D_8011D8B0 + *(s16 *)((u8 *)*arg0 + 0xC8) * 12;
    if (*(volatile u16 *)(entry + 2) != 0) {
        divisor = *(u16 *)(entry + 2);
        seed = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
        D_8005695C = seed;
        Ai_FireWeapon(arg0, entry, 0, (seed & 0x7FFFFFFF) % divisor, 0);
    }
}

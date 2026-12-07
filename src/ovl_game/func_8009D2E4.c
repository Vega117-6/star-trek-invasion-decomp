/** Borg_TryAdaptToWeapon @ 0x8009D2E4 (GAME.OVL) [confirmed]
 * Called by Ship_ApplyDamage 800bab88; LCG on 8005695c with 1 chance in 4 ((seed&3)==0) and, if the weapon's
 * short slot n (<0x20) in 80058dc4 is 0, sets it to 1 and writes timer 0xb4 in short[0x20+n].
 */
#include "common.h"

extern s32 D_8005695C;
extern s32 D_80058DC4;

void Borg_TryAdaptToWeapon(s32 weapon) {
    s32 r;
    u32 idx;
    s16 *p;

    r = (-D_8005695C >> 3) ^ (D_8005695C << 5);
    D_8005695C = r;
    if ((r & 3) == 0) {
        idx = (weapon < 0) ? -weapon : weapon;
        if (idx < 0x20) {
            p = (s16 *)(idx * 2 + D_80058DC4);
            if (*p == 0) {
                *p = 1;
                p[0x20] = 0xB4;
            }
        }
    }
}

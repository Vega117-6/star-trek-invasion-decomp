/** Ai_FireAtSmallTarget @ 0x800BF26C (GAME.OVL) [confirmed]
 * Read: with hull obj+0x3C below half of the maximum (type+0xE/2) uses the strongest weapon (index 0) of the
 * primary (3/4) or secondary (1/4) list; otherwise Ai_ChooseWeaponIndex; bit ext+0x14A&1 forces the secondary
 * list; then Ai_FireWeapon. Called only by Ai_TryFireAtTarget.
 */
#include "common.h"

extern s32 Ai_ChooseWeaponIndex(s32, u8 *, void *);
extern void Ai_FireWeapon(void *, s32, u8, s32, s32);
extern s32 g_RandomSeed;

void Ai_FireAtSmallTarget(void *arg0, s32 unusedA1, s32 unusedA2, void *arg3, s32 arg4) {
    u8 sp18;
    s32 temp_v1;
    s32 var_a3;
    s32 limit;
    s32 far;
    u8 *temp_v1_2;

    limit = ((s32) (*(u16 *)((u8 *)arg3 + 0xE) << 0x10) >> 0x11);
    far = *(s32 *)((u8 *)arg0 + 0x3C) < limit;
    sp18 = 1;
    if (far) {
        var_a3 = 0;
        temp_v1 = ((s32) -g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        g_RandomSeed = temp_v1;
        sp18 = temp_v1 & 3;
    } else {
        var_a3 = 0;
        if (*(u8 *)(*(u8 * volatile *)arg0 + 0x14A) & 1) {
            temp_v1_2 = *(u8 **)arg0;
            sp18 = 0;
            *(u8 *)(temp_v1_2 + 0x14A) = (u8) (*(u8 *)(temp_v1_2 + 0x14A) & 0xFE);
        } else {
            var_a3 = Ai_ChooseWeaponIndex(arg4, &sp18, arg0);
        }
    }
    Ai_FireWeapon(arg0, arg4, sp18, var_a3, 0);
}

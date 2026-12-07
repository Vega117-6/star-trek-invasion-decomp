/** Script_Cmd_SetBonusObjective @ 0x800A4B18 (GAME.OVL) [confirmed]
 * 3 args (points, minimum accuracy %, max seconds): writes 0x80059048 (never read), 0x80059050, 0x80059054;
 * difficulty 0x8005bd5a: 0 = minimum*80%, 2 = points*180% and time*150% (mission 0xe2: fixed 382 s); read by
 * Mission_CheckBonusObjective 0x8009d3f0. 15 uses.
 */
#include "common.h"

extern s16 D_8005BD5A;
extern s32 D_8005BCF8;
extern s32 D_80059048[];
extern s16 D_80059050;

s32 Script_Cmd_SetBonusObjective(s32 arg0, s32 *args) {
    s32 temp_a2;
    s32 temp_a0;
    s32 temp_a1;
    s32 mode;

    temp_a2 = *args;
    args++;
    temp_a0 = *args;
    temp_a1 = args[1];
    mode = D_8005BD5A;
    D_80059048[0] = temp_a2;
    D_80059050 = temp_a0;
    ((s16 *)D_80059048)[6] = temp_a1;
    if (mode == 0) {
        D_80059050 = (temp_a0 * 0x50) / 100;
    } else if (mode == 2) {
        D_80059048[0] = (temp_a2 * 0xB4) / 100;
        if (D_8005BCF8 == 0xE2) {
            ((s16 *)D_80059048)[6] = 0x17E;
        } else {
            ((s16 *)D_80059048)[6] = (temp_a1 * 0x96) / 100;
        }
    }
    return 1;
}

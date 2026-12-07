/** Mission_CheckBonusObjective @ 0x8009D3F0 (GAME.OVL) [confirmed]
 * a1 = accuracy %: if 80059050 (arg1 of SetBonusObjective, cmd 116, scaled 80% at difficulty 0) <= a1 and
 * 800569c0/30 (mission seconds) <= 80059054 (arg2), then 8005bd7c |= 1<<(mission-0xd9) and returns 1. No direct
 * caller (docs/missions.md 5.3).
 */
#include "common.h"

extern s32 D_8005BCF8;
extern s32 D_800569C0;
extern s16 D_80059050;
extern s16 D_80059054;
extern s32 D_8005BD7C;
s32 Mission_CheckBonusObjective(s32 unusedArg, s32 arg1) {
    s32 result;
    s32 id;
    s32 limit;
    s32 bit;
    result = 0;
    id = D_8005BCF8;
    if (id != 0) {
        limit = D_800569C0 / 30;
        if (arg1 >= D_80059050) {
            if (D_80059054 >= limit) {
                bit = id - 0xD9;
                D_8005BD7C |= 1 << bit;
                result = 1;
            }
        }
    }
    return result;
}

#include "common.h"
/** DualAiMenu_Apply @ 0x80080DD4 (FRONTEND.OVL) [confirmed]
 * Read: index of the entry in list 0x80093CA2 -> option +0x35 (0x8005BD31); parameter 2 goes to +0x36 (number of
 * bots, 0..?); consistent with Versus_SpawnBotShip.
 */

extern s16 D_80093CA2[];

void DualAiMenu_Apply(void *arg0, void *arg1, s32 arg2) {
    u8 *temp = *(u8 **)((u8 *)arg0 + 0x10);
    s16 *var_a3 = D_80093CA2;
    u8 *cnt;
    s8 v;

    temp[0x35] = 0;
    cnt = temp + 0x34;
    if (*(s16 *)((u8 *)arg1 + 0x10) != *var_a3) {
        do {
            var_a3++;
            cnt[1]++;
        } while (*(s16 *)((u8 *)arg1 + 0x10) != *var_a3);
    }
    v = (s8)(arg2 - 2);
    cnt[2] = v;
    if ((v << 24) == 0) {
        cnt[0] = 0;
    } else {
        cnt[0] = 1;
    }
}

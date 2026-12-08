#include "common.h"
/** CheatMenu_ToggleOneHitKill @ 0x800C1FE8 (GAME.OVL) [confirmed]
 * Callback of the 'One Hit Kill' entry (table 0x80116dcc): toggles DAT_8005bd9a and draws 'YES'/'NO'.
 */

extern s32 D_8004F904;
extern s32 D_8004F908;
extern u16 D_8005BD9A[];
extern void *D_8011D8C0;

void Text_Draw(s32 text, s32 x, s32 y);

void CheatMenu_ToggleOneHitKill(s32 arg0, s32 arg1) {
    s32 text;

    if (arg1 != 0 && (*(s32 *)((u8 *)D_8011D8C0 + 8) & 0x4000)) {
        D_8005BD9A[0] ^= 1;
    }
    if ((s16)D_8005BD9A[0] != 0) {
        text = D_8004F904;
    } else {
        text = D_8004F908;
    }
    Text_Draw(text, 0x168, arg0);
}

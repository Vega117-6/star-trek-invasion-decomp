#include "common.h"
/** Cheat_OnPlayerCantDie @ 0x800C2074 (GAME.OVL) [confirmed]
 * Entry 'Player Can't Die' (index 0x31) of the cheat table 0x80116dd8: inverts 0x80058dee and writes YES/NO.
 */

extern s32 D_8004F904;
extern s32 D_8004F908;
extern u16 D_80058DEE[];
extern void *D_8011D8C0;

void Text_Draw(s32 text, s32 x, s32 y);

void Cheat_OnPlayerCantDie(s32 arg0, s32 arg1) {
    s32 text;

    if (arg1 != 0 && (*(s32 *)((u8 *)D_8011D8C0 + 8) & 0x4000)) {
        D_80058DEE[0] ^= 1;
    }
    if ((s16)D_80058DEE[0] != 0) {
        text = D_8004F904;
    } else {
        text = D_8004F908;
    }
    Text_Draw(text, 0x168, arg0);
}

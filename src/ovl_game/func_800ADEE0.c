#include "common.h"
/** Fx_InitSparkPool @ 0x800ADEE0 (GAME.OVL) [confirmed]
 * Verified: Mem_Alloc(DAT_8005905C*0x24) at 0x8011D61C (DAT_8005905C=0x14A=330 set in 8006eabc;
 * Script_Cmd_ReduceFxPools reduces it to 0x84=132) = 11880 bytes, index 0x80116A08=0, flag 0x8011D618=0, clears
 * the live byte +0x1F of each particle; called by Game_Main.
 */

s32 Mem_Alloc(s32);
extern s16 D_8005905C[];
extern s32 D_8011D61C;
extern s32 D_80116A08;
extern s32 D_8011D618;

void Fx_InitSparkPool(void) {
    s32 unused[2];
    s32 i;
    s32 off;
    s16 *p;
    s16 *q;

    p = D_8005905C;
    D_8011D61C = Mem_Alloc(p[0] * 0x24);
    D_80116A08 = 0;
    D_8011D618 = 0;
    if (p[0] > 0) {
        i = 0;
        q = p;
        off = 0;
        do {
            *(s8 *)(off + D_8011D61C + 0x1F) = 0;
            i += 1;
            off += 0x24;
        } while (i < q[0]);
    }
}

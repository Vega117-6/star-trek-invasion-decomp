/** Path_InitHermiteTables @ 0x80092FDC (GAME.OVL) [confirmed]
 * Called by Game_Main at init: fills 4 tables of 32 entries (0x8011bfc8, 0x8011c048, 0x8011c0c8, 0x8011c148)
 * with the Hermite bases 2t^3-3t^2, 3t^2-2t^3, t^3-2t^2+t, t^3-t^2.
 */
#include "common.h"

extern s32 D_8011BFC8[];
extern s32 D_8011C048[];
extern s32 D_8011C0C8[];
extern s32 D_8011C148[];

void Path_InitHermiteTables(void) {
    s32 index;
    s32 t;
    s32 t2;
    s32 t3;

    for (index = 0; index < 0x20; index++) {
        t = (index << 0xD) / 31;
        t2 = (s32) (t * t) >> 0xD;
        t3 = (t2 * t) >> 0xD;
        D_8011BFC8[index] = (t3 * 2) - (t2 * 3);
        D_8011C048[index] = (t2 * 3) - (t3 * 2);
        D_8011C0C8[index] = (t3 - (t2 * 2)) + t;
        D_8011C148[index] = t3 - t2;
    }
}

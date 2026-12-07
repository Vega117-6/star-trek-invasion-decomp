/** Fx_ShutdownWreckSeams @ 0x800865B0 (GAME.OVL) [confirmed]
 * Verified: scans the 10 entries of 0x5C of pool 0x8011B438 and for those with state != 5 calls
 * Fx_FreeWreckSeam; called by Game_Main at shutdown
 */
#include "common.h"

void Fx_FreeWreckSeam(void *seam);
extern s16 D_8011B438[];

void Fx_ShutdownWreckSeams(void) {
    s32 i;
    s32 kind;
    u8 *seam;
    s32 offset;

    i = 0;
    kind = 5;
    seam = (u8 *)D_8011B438;
    offset = 0;
    do {
        if (*(s16 *)((u8 *)D_8011B438 + offset) != kind) {
            Fx_FreeWreckSeam(seam);
        }
        seam += 0x5C;
        i += 1;
        offset += 0x5C;
    } while (i < 10);
}

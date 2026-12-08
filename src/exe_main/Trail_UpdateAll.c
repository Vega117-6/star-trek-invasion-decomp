#include "common.h"
/** Trail_UpdateAll @ 0x800255AC (SLUS_009.24) [confirmed]
 * calls Trail_Update(pos, chain, matrix) for the 0x80058DE6 entries of 0x8005B708; Game_Main calls it for each
 * viewport in the block 0x80058E0C==0, after Fx_DrawGlows.
 */

s32 Trail_Update(s32, s32, s32);
extern s16 D_80058DE6;
extern s32 D_8005B708[];

void Trail_UpdateAll(void) {
    s32 i;
    s32 *rec = D_8005B708;

    for (i = 0; i < D_80058DE6; i++) {
        Trail_Update(rec[0], rec[1], rec[2]);
        rec += 3;
    }
}

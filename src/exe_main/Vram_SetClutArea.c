/** Vram_SetClutArea @ 0x8002A61C (SLUS_009.24) [confirmed]
 * Writes into the record at 0x800569E4 (allocated as 0xC bytes in Model_ResetSlots) the current and initial x,y
 * (param_1,param_2) and the y limit param_3 (+8). Called from Game_Main, LoadScreen_Start, Databank_Open,
 * DualVessel_Open before loading models.
 */
#include "common.h"

s16 *D_800569E4;
void Vram_SetClutArea(s16 x, s16 y, s16 h) {
    s16 *p;
    p = D_800569E4;
    p[0] = x;
    p[1] = y;
    p[2] = x;
    p[3] = y;
    p[4] = h;
}

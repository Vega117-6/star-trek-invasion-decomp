/** Stars_ComputeBudget @ 0x8003B0E0 (SLUS_009.24) [confirmed]
 * Verified: 0x80056BE8 = star count (0x80056A98)*12+10 and 0x80056BEA = dust count (0x80066EEC)*20+10: primitive
 * buffer bytes needed (12 = one TILE_1 of 3 words, 20 = one LINE_G2 of 5 words), compared in Stars_Draw with
 * Gfx_GetPrimBufferFree. Callers: Stars_Init and Script_Cmd_SetStarfield (GAME 0x800A1F98).
 */
#include "common.h"

s32 D_80056A98;
s16 D_80056BE8;
s16 D_80056BEA;
extern s32 D_80066EEC;
void Stars_ComputeBudget(void) {
    s32 a;
    s32 b;
    a = D_80056A98;
    b = D_80066EEC;
    D_80056BE8 = a * 12 + 10;
    D_80056BEA = b * 20 + 10;
}

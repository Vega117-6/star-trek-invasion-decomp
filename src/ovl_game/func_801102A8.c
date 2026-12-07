/** Fx_ResetBreakupChunks @ 0x801102A8 (GAME.OVL) [confirmed]
 * Renamed (the pool is not of ships, see Fx_SpawnModelBreakup). Sole caller Fx_InitExplosions: zeroes life
 * (short +0x30) of the 36 debris of 0x38 bytes of the static array 0x80120980 (36*0x38 = 0x7E0) and the indices
 * 0x801206F0 (ring) and 0x801206F4 (activity flag).
 */
#include "common.h"

extern u8 D_801209B0[];
extern s32 D_801206F0;
extern s32 D_801206F4;
void Fx_ResetBreakupChunks(void) {
    s32 off;
    for (off = 0x7A8; off >= 0; off -= 0x38) {
        *(s16 *)(D_801209B0 + off) = 0;
    }
    D_801206F0 = 0;
    D_801206F4 = 0;
}

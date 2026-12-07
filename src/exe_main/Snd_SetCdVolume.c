/** Snd_SetCdVolume @ 0x8003E92C (SLUS_009.24) [confirmed]
 * Writes CD_VOL_L/R (0x1F801DB0) with the value clamped to 0x7FFF.
 */
#include "common.h"

extern s16 D_800697EA;
void Snd_SetCdVolume(u32 vol) {
    if ((vol >> 15) & 1) {
        vol = 0x7FFF;
    }
    D_800697EA = vol;
    *(s16 *)0x1F801DB0 = vol;
    *(s16 *)0x1F801DB2 = vol;
}

/** Snd_ApplyPan @ 0x8003EC00 (SLUS_009.24) [confirmed]
 * Read: pan clamped to 0..30 -> L/R volumes (+0x12/+0x13) from two tables (0x8004FA30 and 0x8004FA4E reversed).
 */
#include "common.h"

extern u8 D_8004FA30[];
extern u8 D_8004FA4E[];

void Snd_ApplyPan(u8 *arg0, s32 arg1) {
    s32 idx = arg1;
    s32 inRange;

    inRange = idx < 0x1F;
    if (idx < 0) {
        idx = 0;
    }
    inRange = idx < 0x1F;
    if (!inRange) {
        idx = 0x1E;
    }
    arg0[0x12] = D_8004FA30[idx];
    arg0[0x13] = D_8004FA4E[-idx];
}

#include "common.h"
/** _spu_FsetRXX @ 0x8004E1EC (SLUS_009.24) [confirmed]
 * Read: writes an SPU register by index (*2), with or without address shift (0x80056458); called from _SpuInit.
 */

extern u16 *D_80056430;
extern s32 D_80056458;

void _spu_FsetRXX(s32 offset, u32 value, s32 mode) {
    if (mode == 0) {
        D_80056430[offset] = value;
    } else {
        D_80056430[offset] = value >> D_80056458;
    }
}

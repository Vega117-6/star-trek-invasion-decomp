#include "common.h"
/** _spu_FsetRXXa @ 0x8004E230 (SLUS_009.24) [confirmed]
 * Read: aligns the address to the 0x8005645C step, transforms it (shift 0x80056458) and writes it to the given
 * register; called from SpuSetTransferStartAddr.
 */

extern u16 *D_80056430;
extern s32 D_80056454;
extern s32 D_80056458;
extern u32 D_8005645C;
extern s32 D_80056460;

u32 _spu_FsetRXXa(s32 offset, u32 value) {
    u32 tmp, copy;

    if (D_80056454 != 0 && value % D_8005645C != 0) {
        value += D_8005645C;
        value &= ~D_80056460;
    }
    tmp = value >> D_80056458; copy = tmp + ((u32)value >> 31 >> 1 >> 1);
    switch (offset) {
    case -1: return copy & 0xFFFF;
    case -2: return value;
    default: D_80056430[offset] = tmp; return value;
    }
}

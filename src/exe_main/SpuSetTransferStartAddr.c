/** SpuSetTransferStartAddr @ 0x8004E800 (SLUS_009.24) [confirmed]
 * Range check 0x1010..0x7FFFF, stores the address >>3
 */
#include "common.h"

u16 _spu_FsetRXXa(s32, u32);
extern volatile u16 D_80056448;
extern s32 D_80056458;

u32 SpuSetTransferStartAddr(u32 addr) {
    if (addr < 0x1010 || addr > 0x7FFF8) {
        return 0;
    }
    D_80056448 = _spu_FsetRXXa(-1, addr);
    return D_80056448 << D_80056458;
}

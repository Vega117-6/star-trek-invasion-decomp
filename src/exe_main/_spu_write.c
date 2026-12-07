/** _spu_write @ 0x8004E104 (SLUS_009.24) [confirmed]
 * Read: if 0x8005644C==0 uses _spu_t(2)/(1)/(3) (DMA), otherwise _spu_writeByIO; sole caller SpuWrite.
 */
#include "common.h"

extern u16 D_80056448;
extern s32 D_8005644C;
extern s32 D_80056458;
s32 _spu_t();
void _spu_writeByIO(s32, s32);

s32 _spu_write(s32 addr, s32 size) {
    if (D_8005644C != 0) {
        _spu_writeByIO(addr, size);
        return size;
    }
    _spu_t(2, D_80056448 << D_80056458);
    _spu_t(1);
    _spu_t(3, addr, size);
    return size;
}

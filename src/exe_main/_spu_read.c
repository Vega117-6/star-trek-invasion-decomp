#include "common.h"
/** _spu_read @ 0x8004E188 (SLUS_009.24) [confirmed]
 * Read: _spu_t(2), _spu_t(0), _spu_t(3): SPU read via DMA; sole caller SpuRead.
 */

extern u16 D_80056448;
extern s32 D_80056458;
s32 _spu_t();

s32 _spu_read(s32 addr, s32 size) {
    _spu_t(2, D_80056448 << D_80056458);
    _spu_t(0);
    _spu_t(3, addr, size);
    return size;
}

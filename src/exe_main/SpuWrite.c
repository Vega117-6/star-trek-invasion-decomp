/** SpuWrite @ 0x8004E630 (SLUS_009.24) [confirmed]
 * Clamps the size to 0x7EFF0 and calls _spu_write
 */
#include "common.h"

/* identical to SpuRead (matched), with its names changed by decomp.wtf */
void _spu_write(u8 *addr, u32 size);

extern s32 D_80056464;
extern s32 D_80056468;

u32 SpuWrite(u8 *addr, u32 size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_write(addr, size);
    if (D_80056468 == 0) {
        D_80056464 = 0;
    }
    return size;
}

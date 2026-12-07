/** SpuWrite0 @ 0x8004E690 (SLUS_009.24) [guessed]
 * Writes zeros in 0x400-byte blocks with WaitEvent; called from Snd_LoadBank with 0x80000
 */
#include "common.h"

extern u16 D_80056448;
extern s32 D_8005644C;
extern s32 D_80056458;
extern volatile s32 D_80056468;
extern s32 D_80056498;
extern u8 D_80056520[];
s32 _spu_t();
s32 WaitEvent(s32);

s32 SpuWrite0(u32 size) {
    volatile s32 callback;
    s32 mode;
    s32 restore;
    s32 addr;
    s32 total;
    s32 more;
    u32 n;

    callback = 0;
    mode = D_8005644C;
    restore = 0;
    if (mode == 1) {
        D_8005644C = 0;
        restore = 1;
    }
    more = 1;
    addr = D_80056448 << D_80056458;
    if (D_80056468 != 0) {
        callback = D_80056468;
        D_80056468 = 0;
    }
    total = 0;
    do {
        if (size > 0x400) {
            n = 0x400;
        } else {
            n = (size >> 6) << 6;
            more = 0;
            if (n < size) {
                n += 0x40;
            }
        }
        _spu_t(2, addr);
        _spu_t(1);
        _spu_t(3, D_80056520, n);
        WaitEvent(D_80056498);
        size -= 0x400;
        addr += 0x400;
        total += n;
    } while (more != 0);
    if (restore != 0) {
        D_8005644C = mode;
    }
    if (callback != 0) {
        D_80056468 = callback;
    }
    return total;
}

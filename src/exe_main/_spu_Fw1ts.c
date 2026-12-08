#include "common.h"
/** _spu_Fw1ts @ 0x8004E3B8 (SLUS_009.24) [confirmed]
 * Read: empty loop of 0x3C iterations; called from _spu_init and _spu_writeByIO.
 */

void _spu_Fw1ts(void) {
    volatile s32 i;
    volatile s32 r;

    r = 13;
    for (i = 0; i < 60; i = i + 1) {
        r *= 13;
    }
}

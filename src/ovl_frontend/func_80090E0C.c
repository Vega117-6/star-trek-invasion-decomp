#include "common.h"
/** DecDCTin @ 0x80090E0C (FRONTEND.OVL) [confirmed]
 * PsyQ libpress: sets the mode bits (0x8000000 = 24 bit off, 0x2000000) in the header word and starts MDEC_in
 */

extern void MDEC_in(u32 *p, u32 count);
void DecDCTin(u32 *arg0, s32 arg1) {
    if (arg1 & 1) { *arg0 &= 0xF7FFFFFF; } else { *arg0 |= 0x08000000; }
    if (arg1 & 2) { *arg0 |= 0x02000000; } else { *arg0 &= 0xFDFFFFFF; }
    MDEC_in(arg0, *(u16 *)arg0);
}

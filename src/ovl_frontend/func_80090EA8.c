/** DecDCTinSync @ 0x80090EA8 (FRONTEND.OVL) [confirmed]
 * libpress: mode 0 gives MDEC_in_sync, otherwise bit 29 of MDEC_status (input busy); follows DecDCTin in library
 * order.
 */
#include "common.h"

extern s32 MDEC_in_sync();
extern u32 MDEC_status();

s32 DecDCTinSync(s32 arg0) {
    s32 result;
    if (arg0 == 0) {
        result = MDEC_in_sync();
    } else {
        result = (MDEC_status() >> 29) & 1;
    }
    return result;
}

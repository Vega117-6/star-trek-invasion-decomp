#include "common.h"
/** DecDCToutSync @ 0x80090EE4 (FRONTEND.OVL) [confirmed]
 * libpress: mode 0 gives MDEC_out_sync, otherwise bit 24 of MDEC_status (output busy); follows DecDCTout.
 */

extern s32 MDEC_out_sync();
extern u32 MDEC_status();

s32 DecDCToutSync(s32 arg0) {
    s32 result;
    if (arg0 == 0) {
        result = MDEC_out_sync();
    } else {
        result = (MDEC_status() >> 24) & 1;
    }
    return result;
}

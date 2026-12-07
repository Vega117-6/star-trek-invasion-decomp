/** MDEC_out_sync @ 0x80091208 (FRONTEND.OVL) [confirmed]
 * PsyQ libpress: wait with timeout on the DMA out channel; string 'MDEC_out_sync'
 */
#include "common.h"

extern volatile u32 *D_800998D0;
extern char D_80075D50[];
void MDEC_timeout(char *s);

s32 MDEC_out_sync(s32 mode) {
    volatile s32 cnt = 0x100000;

    while (*D_800998D0 & 0x01000000) {
        if (--cnt == -1) {
            MDEC_timeout(D_80075D50);
            return -1;
        }
    }
    return 0;
}

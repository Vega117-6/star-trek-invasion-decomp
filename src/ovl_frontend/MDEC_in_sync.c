#include "common.h"
/** MDEC_in_sync @ 0x80091174 (FRONTEND.OVL) [confirmed]
 * PsyQ libpress: wait with timeout on bit 29 of MDEC_REG1; string 'MDEC_in_sync'
 */

extern volatile u32 *D_800998F0;
extern char D_80075D40[];
void MDEC_timeout(char *);

/* PsyQ libpress: wait for the MDEC to accept data */
s32 MDEC_in_sync(void) {
    volatile s32 cnt = 0x100000;

    while (*D_800998F0 & 0x20000000) {
        if (--cnt == -1) {
            MDEC_timeout(D_80075D40);
            return -1;
        }
    }
    return 0;
}

#include "common.h"
/** MDEC_reset @ 0x80090F68 (FRONTEND.OVL) [confirmed]
 * PsyQ libpress: resets the MDEC and DMA registers; string 'MDEC_rest:bad option(%d)'
 */

extern volatile u32 *D_800998F0; /* MDEC1 */
extern volatile u32 *D_800998C4; /* DMA chcr0 */
extern volatile u32 *D_800998D0; /* DMA chcr1 */
extern u32 D_800997AC[];
extern u32 D_80099830[];
extern char D_80075D24[];
void MDEC_in(u32 *addr, s32 size);
int printf(const char *, ...);

void MDEC_reset(s32 option) {
    switch (option) {
    case 0:
        *D_800998F0 = 0x80000000;
        *D_800998C4 = 0;
        *D_800998D0 = 0;
        *D_800998F0 = 0x60000000;
        MDEC_in(D_800997AC, 32);
        MDEC_in(D_80099830, 32);
        break;
    case 1:
        *D_800998F0 = 0x80000000;
        *D_800998C4 = 0;
        *D_800998D0 = 0;
        *D_800998D0;
        *D_800998F0 = 0x60000000;
        break;
    default:
        printf(D_80075D24, option);
        break;
    }
}

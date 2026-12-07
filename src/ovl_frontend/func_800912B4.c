/** MDEC_timeout @ 0x800912B4 (FRONTEND.OVL) [confirmed]
 * Read: printf('%s timeout:'), then MDEC_REG1 = 0x80000000 (reset), clears the DMA MDEC in/out CHCRs, MDEC_REG1
 * = 0x60000000; static function of libpress, called by MDEC_in_sync/MDEC_out_sync.
 */
#include "common.h"

extern s32 printf(char *, ...);
extern char D_80075D60[];
extern volatile s32 *D_800998F0;
extern volatile s32 *D_800998C4;
extern volatile s32 *D_800998D0;

s32 MDEC_timeout(char *s) {
    printf(D_80075D60, s);
    *D_800998F0 = 0x80000000;
    *D_800998C4 = 0;
    *D_800998D0 = 0;
    *D_800998D0;
    *D_800998F0 = 0x60000000;
    return 0;
}
